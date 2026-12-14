/* Pixls v2 in battle (port/include/port/pixl.h): each Pixl's own four moves in its host's slots (the host's never
 * shown), their names and descriptions registered from the PixlDefs, and the battle scripts' user functions that
 * drive the Pixl's own model (animation overrides, procedural motion, effects, sound) in the host unit's place. */
#include "evt/evt_cmd.h"
#include "port/pixl.h"
#include "port/spm.h"
#include "port/settings.h"
#include "port/tr.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "battle/ac/ac_timing_a.h"
#include "battle/battle.h"
#include "battle/battle_ac.h"
#include "battle/battle_database_common.h"
#include "battle/battle_seq_command.h"
#include "battle/battle_sub.h"
#include "battle/battle_unit.h"
#include "battle/battle_weapon_power.h"
#include "driver/msgdrv.h"
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "mario/mariost.h"
#include "port/ac_cue.h"
#include "icon_ids.h"

s32 battleAcResult_TimingA(BattleWork* work); /* (ac_timing_a.c) */

void pixlLookAnim(int host, int battle, const char* anim, int loop);
int pixlLookEnded(int host, int battle);
void pixlLookFx(int host, int battle, int fx);
void pixlLookRaw(int host, int battle, const float v[9]);
void pixlLookReset(int host, int battle);
void pixlLookDescribe(int host, int battle, char* out, size_t size);

static char sDescTag[PIXL_COUNT][PIXL_MOVES][48];

/* "Pixl moves" (pixl_moves, pixls.cpp): 1 their own (the default), 0 TTYD: each Pixl fights with its partner's TTYD
 * moves (the partner's list, scripts and action commands; the Pixl's look only), its own moves and battle passives
 * off. Its field ability and first strike stay its own either way. */
int pixlOwnMoves(void) {
    static const int* sOn;
    if (sOn == NULL) {
        sOn = portSettingsFind("pixl_moves");
    }
    return sOn == NULL || *sOn != 0;
}

int pixlHasMoves(int which) {
    const PixlDef* d = pixlDef(which);
    int k;
    if (!pixlOwnMoves()) {
        return 0; /* (TTYD: the partner's own list) */
    }
    for (k = 0; d != NULL && k < PIXL_MOVES; k++) {
        if (d->moves[k].weapon != NULL) {
            return 1;
        }
    }
    return 0;
}

int pixlPlayChanged(void) {
    int h;
    for (h = 1; h <= 7; h++) {
        const int which = portSpmPixlInBattle(h);
        const PixlDef* d = pixlDef(which);
        if (d != NULL && (pixlHasMoves(which) || d->gateCount > 0 || d->fieldMode != PIXL_FIELD_NONE)) {
            return 1;
        }
    }
    return 0;
}

/* the battle menu's partner list from index from: slot k is the Pixl's move k (a NULL one left out) */
int pixlMovesV2(int which, struct BattleCommand* cmd, int from, int* num) {
    const PixlDef* d = pixlDef(which);
    int i, o;
    if (d == NULL || !pixlHasMoves(which) || cmd == NULL || num == NULL) {
        return 0;
    }
    for (i = from, o = from; i < *num && i - from < PIXL_MOVES; i++) {
        const PixlMoveDef* m = &d->moves[i - from];
        BattleCommandWeapon w = cmd->weapon[i];
        if (m->weapon == NULL) {
            continue; /* (never the host's move) */
        }
        w.weapon = m->weapon;
        w.enabled = 0;
        w.disableReason = 0;
        if (m->weapon->icon != 0) {
            w.icon = m->weapon->icon;
        }
        w.name = msgSearch(m->weapon->name != NULL ? m->weapon->name : m->tag);
        cmd->weapon[o++] = w;
    }
    for (; i < *num; i++) {
        cmd->weapon[o++] = cmd->weapon[i]; /* (anything after the partner's moves, kept) */
    }
    *num = o;
    return 1;
}

/* what to press, one per kind of command (the weapons' acHelpMsg: the target choice's help line and the move's own,
 * as the game's msg_ac_* are for its moves), in the game's words where it has them; port/assets/lang/<code>/
 * pixl-ac.txt */
static const char* const kAcHelp[][2] = {
    {"pixl_ac_press", "Press A as the ring closes\nand the A lights up!"},
    {"pixl_ac_hold_a", "Hold A and let go when\nthe light comes on!"},
    {"pixl_ac_hold_r", "Hold R and let go when\nthe light comes on!"},
    {"pixl_ac_left_gauge", "Hold the stick left and let\ngo of it with good timing!"},
    {"pixl_ac_left_lights", "Hold the stick left and let go\nwhen the last light comes on!"},
    {"pixl_ac_mash_a", "Tap A as fast as you can!"},
    {"pixl_ac_buttons", "Press the buttons in order\nas they appear on-screen!"},
    {"pixl_ac_signal", "Press the button that\nappears on-screen!"},
    {"pixl_ac_signal_a", "Press A when the light\ncomes on!"},
    {"pixl_ac_aim", "Line up the two cursors!"},
    {"pixl_ac_fill", "Hold and release A to fill the\ngauge. Don't let it overflow!"},
};

static void acHelpTexts(void) {
    size_t i;
    for (i = 0; i < sizeof(kAcHelp) / sizeof(kAcHelp[0]); i++) {
        pixlMsg(kAcHelp[i][0], kAcHelp[i][1]);
    }
}

void pixlBattleInit(void) {
    int i, k;
    acHelpTexts();
    for (i = 1; i < PIXL_COUNT; i++) {
        const PixlDef* d = pixlDef(i);
        for (k = 0; d != NULL && k < PIXL_MOVES; k++) {
            const PixlMoveDef* m = &d->moves[k];
            if (m->tag == NULL) {
                continue;
            }
            snprintf(sDescTag[i][k], sizeof(sDescTag[i][k]), "%s_desc", m->tag);
            if (m->nameEn != NULL) {
                pixlMsg(m->tag, m->nameEn);
            }
            if (m->descEn != NULL) {
                pixlMsg(sDescTag[i][k], m->descEn);
            }
            if (m->weapon != NULL) {
                if (m->weapon->name == NULL) {
                    m->weapon->name = m->tag;
                }
                if (m->weapon->description == NULL) {
                    m->weapon->description = sDescTag[i][k];
                }
                if (m->weapon->icon == 0) {
                    /* (no icon of its own: the partners' move-slot icon for its slot, as Barry's and Boomer's. An
                       icon 0 is the coin's: Tippi's moves showed coins in the list) */
                    m->weapon->icon = (u16)(ICON_150 + k);
                }
            }
        }
    }
}

/* (messages again when the language changes: the tags keep their texts in tr()'s language) */
static void reTexts(void) {
    static int sLang = -1;
    const int lang = portTrLanguage();
    int i, k;
    if (lang == sLang) {
        return;
    }
    sLang = lang;
    acHelpTexts();
    for (i = 1; i < PIXL_COUNT; i++) {
        const PixlDef* d = pixlDef(i);
        for (k = 0; d != NULL && k < PIXL_MOVES; k++) {
            if (d->moves[k].tag != NULL && d->moves[k].nameEn != NULL) {
                pixlMsg(d->moves[k].tag, d->moves[k].nameEn);
            }
            if (d->moves[k].tag != NULL && d->moves[k].descEn != NULL) {
                pixlMsg(sDescTag[i][k], d->moves[k].descEn);
            }
        }
    }
}

/* a Pixl in a shelled host's place (Koops: Thoreau, Barry; Thudley and Cudge before the spread) is no shell: never flipped. A foe's
 * stomp that flips Koops put the Pixl on his back for good (STATUS_FLAG_FLIPPED: no more turns; Koops' wake-up
 * pose is his own), pv2 cudge_battle_miss: after a missed Smash he never acted again. Its parts lose the shelled
 * and bomb-flippable marks while it stands in, and a flip that got through anyway is undone. */
static void noFlip(void) {
    BattleWork* wp = _battleWorkPointer;
    int i, host, which;
    if (wp == NULL) {
        return;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        BattleUnitPart* part;
        if (u == NULL || u->alliance != 0 || u->currentKind == UNIT_MARIO) {
            continue;
        }
        host = BattleTransPartyId((BattleUnitType)u->currentKind);
        if (host < 1 || host > 7 || (which = portSpmPixlInBattle(host)) == 0) {
            continue;
        }
        for (part = u->parts; part != NULL; part = part->nextPart) {
            part->attributes &= ~(PART_ATTR_SHELLED | PART_ATTR_BOMB_FLIPPABLE);
        }
        if (u->statusFlags & STATUS_FLAG_FLIPPED) {
            u->statusFlags &= ~STATUS_FLAG_FLIPPED;
            pixlLog(which, "battle: a flip on its host undone (a Pixl has no shell)");
        }
    }
}

void pixlBattleFrame(void) {
    reTexts();
    noFlip();
}

/* ---------------------------------------------------------------- the scripts' user functions */

/* the host (party id) of the battle unit the script names, 0 if it isn't a Pixl's place */
static int unitHost(EventEntry* event, EvtWord arg, int* which) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit;
    int host;
    *which = 0;
    if (wp == NULL) {
        return 0;
    }
    unit = BattleGetUnitPtr(wp, BattleTransID(event, (s32)evtGetValue(event, arg)));
    if (unit == NULL) {
        return 0;
    }
    host = BattleTransPartyId((BattleUnitType)unit->currentKind);
    if (host < 1 || host > 7) {
        return 0;
    }
    *which = portSpmPixlInBattle(host);
    return *which != 0 ? host : 0;
}

USER_FUNC(pixlBtlAnim) {
    int which;
    const int host = unitHost(event, event->args[0], &which);
    const char* anim = (const char*)evtGetValue(event, event->args[1]);
    const int loop = (int)evtGetValue(event, event->args[2]);
    (void)isFirstCall;
    if (host != 0) {
        if (anim == NULL || anim[0] == '\0') {
            pixlLookReset(host, 1); /* (the move's end: its look whole, transforms on top included) */
        } else {
            pixlLookAnim(host, 1, anim, loop);
        }
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlAnimWait) {
    int which;
    const int host = unitHost(event, event->args[0], &which);
    if (isFirstCall) {
        event->userdata[0] = 0;
    }
    if (host == 0 || pixlLookEnded(host, 1)) {
        return EVT_RETURN_DONE;
    }
    /* never a battle stuck on a look that does not end (a looping anim, one the model lacks): 2 seconds at most (a move that waits
       on one never holds its command back long) */
    if (++event->userdata[0] >= 120) {
        printf("[pixl] battle: an anim wait on host %d never ended: let go after 120 frames\n", host);
        fflush(stdout);
        return EVT_RETURN_DONE;
    }
    return EVT_RETURN_BLOCK;
}

USER_FUNC(pixlBtlFx) {
    int which;
    const int host = unitHost(event, event->args[0], &which);
    (void)isFirstCall;
    if (host != 0) {
        pixlLookFx(host, 1, (int)evtGetValue(event, event->args[1]));
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlFxSet) {
    int which, i;
    const int host = unitHost(event, event->args[0], &which);
    float v[9];
    (void)isFirstCall;
    for (i = 0; i < 9; i++) {
        v[i] = evtGetFloat(event, event->args[1 + i]);
    }
    if (host != 0) {
        pixlLookRaw(host, 1, v);
    }
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlSfx) {
    const char* spm = (const char*)evtGetValue(event, event->args[1]);
    const char* ttyd = (const char*)evtGetValue(event, event->args[2]);
    (void)isFirstCall;
    pixlSfx(spm, ttyd);
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlFxModel) {
    const char* model = (const char*)evtGetValue(event, event->args[1]);
    const char* anim = (const char*)evtGetValue(event, event->args[2]);
    float xyz[3];
    float scale;
    (void)isFirstCall;
    xyz[0] = evtGetFloat(event, event->args[3]);
    xyz[1] = evtGetFloat(event, event->args[4]);
    xyz[2] = evtGetFloat(event, event->args[5]);
    scale = evtGetFloat(event, event->args[6]);
    pixlFxModel(model, anim, xyz, scale, 0.0f);
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlRank) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self = wp != NULL ? BattleGetUnitPtr(wp, event->unitId) : NULL;
    int which = 0;
    (void)isFirstCall;
    if (self != NULL && self->alliance == 0) {
        /* the script's own unit: the partner's, or a player 3/4 fighter's (another place) */
        const int host = BattleTransPartyId((BattleUnitType)self->currentKind);
        which = host >= 1 && host <= 7 ? portSpmPixlInBattle(host) : 0;
    }
    evtSetValue(event, event->args[0], pixlRank(which != 0 ? which : pixlInBattle()));
    return EVT_RETURN_DONE;
}

USER_FUNC(pixlBtlLog) {
    int which;
    const char* text = (const char*)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    unitHost(event, event->args[0], &which);
    pixlLog(which != 0 ? which : pixlInBattle(), "%s", text != NULL ? text : "");
    return EVT_RETURN_DONE;
}

/* pixlBtlSelfStatus(unit, weapon): the weapon's buffs (Dodgy, Invisible, Defense/Attack up or down, Payback, Hold
 * Fast, Fast, regen) put straight on the Pixl's own unit. A damage check on the acting unit itself ran its damage
 * event in place of the move's script, which ended there (Same Wavelength: no rating, no way back). */
USER_FUNC(pixlBtlSelfStatus) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* u;
    const BattleWeapon* w = (const BattleWeapon*)evtGetValue(event, event->args[1]);
    (void)isFirstCall;
    if (wp == NULL || w == NULL ||
        (u = BattleGetUnitPtr(wp, BattleTransID(event, (s32)evtGetValue(event, event->args[0])))) == NULL) {
        return EVT_RETURN_DONE;
    }
    if (w->dodgyChance > 0 && w->dodgyTime > 0) {
        BtlUnit_SetStatus(u, STATUS_DODGY, w->dodgyTime, w->dodgyTime);
    }
    if (w->invisibleChance > 0 && w->invisibleTime > 0) {
        BtlUnit_SetStatus(u, STATUS_INVISIBLE, w->invisibleTime, w->invisibleTime);
    }
    if (w->defChangeChance > 0 && w->defChangeStrength != 0) {
        BtlUnit_SetStatus(u, w->defChangeStrength > 0 ? STATUS_DEFENSE_UP : STATUS_DEFENSE_DOWN, w->defChangeTime,
                          w->defChangeStrength);
    }
    if (w->atkChangeChance > 0 && w->atkChangeStrength != 0) {
        BtlUnit_SetStatus(u, w->atkChangeStrength > 0 ? STATUS_ATTACK_UP : STATUS_ATTACK_DOWN, w->atkChangeTime,
                          w->atkChangeStrength);
    }
    if (w->paybackTime > 0) {
        BtlUnit_SetStatus(u, STATUS_PAYBACK, w->paybackTime, w->paybackTime);
    }
    if (w->holdFastTime > 0) {
        BtlUnit_SetStatus(u, STATUS_HOLD_FAST, w->holdFastTime, w->holdFastTime);
    }
    if (w->fastChance > 0 && w->fastTime > 0) {
        BtlUnit_SetStatus(u, STATUS_FAST, w->fastTime, w->fastTime);
    }
    if (w->hpRegenTime > 0) {
        BtlUnit_SetStatus(u, STATUS_HP_REGEN, w->hpRegenTime, w->hpRegenStrength);
    }
    if (w->fpRegenTime > 0) {
        BtlUnit_SetStatus(u, STATUS_FP_REGEN, w->fpRegenTime, w->fpRegenStrength);
    }
    return EVT_RETURN_DONE;
}

/* every foe still frozen in Gulp's hold (damage pattern 2, btldefaultevt_Damage's endless wait for the attacker's
 * script) let go: its hold ended, back on its home spot, upright and shown; how many */
static int releaseHeld(void) {
    BattleWork* wp = _battleWorkPointer;
    int i, n = 0;
    if (wp == NULL) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = wp->units[i];
        float x, y, z;
        if (u == NULL || u->alliance == 0 || u->damagePattern != 2) {
            continue;
        }
        if (u->damageEventId != 0 && evtCheckID(u->damageEventId)) {
            evtDeleteID(u->damageEventId);
        }
        u->damageEventId = 0;
        u->damagePattern = 0;
        u->attributeFlags &= ~UNIT_ATTR_HIDDEN;
        BtlUnit_GetHomePos(u, &x, &y, &z);
        BtlUnit_SetPos(u, x, y, z);
        BtlUnit_SetRotate(u, 0.0f, 0.0f, 0.0f);
        n++;
    }
    return n;
}

/* battle_event_cmd.c (btlevtcmd_CheckDamage, TARGET_PC): attacker's move was cut short (a counter: its script is
 * gone, its end never runs). A Pixl's: its look back to plain, and a foe it held let go (else the battle waits on
 * that foe's hold for good: Thoreau's grab, pv2_r3) */
void pixlBtlMoveCut(BattleUnit* attacker) {
    int host, which, n;
    if (attacker == NULL || _battleWorkPointer == NULL) {
        return;
    }
    host = BattleTransPartyId((BattleUnitType)attacker->currentKind);
    if (host < 1 || host > 7 || (which = portSpmPixlInBattle(host)) == 0) {
        return;
    }
    pixlLookReset(host, 1);
    BtlUnit_SetDispOffset(attacker, 0.0f, 0.0f, 0.0f);
    BtlUnit_SetRotate(attacker, 0.0f, 0.0f, 0.0f);
    BtlUnit_SetScale(attacker, 1.0f, 1.0f, 1.0f);
    n = releaseHeld();
    pixlLog(which, "move cut short by a counter: %d held foe(s) let go", n);
}

/* battle_event_cmd.c (btlevtcmd_StartWaitEvent, TARGET_PC): a unit's turn is over and it waits. A Pixl's: back on
 * its home spot, shown, upright at its own size, its look plain, or a line the rows fail on (a report:
 * "after one of the attacks thoreau disappeared": Air Grab left him rolled 90 degrees, low behind the stage's bush) */
static int sPlanted[8]; /* [host]: out of its home spot on purpose between turns (pixlBtlPlanted) */

USER_FUNC(pixlBtlPlanted) {
    int which;
    const int host = unitHost(event, event->args[0], &which);
    (void)isFirstCall;
    if (host != 0) {
        sPlanted[host] = evtGetValue(event, event->args[1]) != 0;
    }
    return EVT_RETURN_DONE;
}

void pixlBtlAfterMove(BattleUnit* unit) {
    int host, which;
    float x, y, z, hx, hy, hz, d;
    float m[3][4];
    const char* why = NULL;
    if (unit == NULL || _battleWorkPointer == NULL) {
        return;
    }
    host = BattleTransPartyId((BattleUnitType)unit->currentKind);
    if (host < 1 || host > 7 || (which = portSpmPixlInBattle(host)) == 0) {
        return;
    }
    BtlUnit_GetPos(unit, &x, &y, &z);
    BtlUnit_GetHomePos(unit, &hx, &hy, &hz);
    d = fabsf(x - hx) + fabsf(y - hy) + fabsf(z - hz);
    if (sPlanted[host] && d > 2.0f) {
        pixlLog(which, "after the move: planted out on purpose (until it blows)");
        return;
    }
    sPlanted[host] = 0; /* (home again: a battle that ended with it planted leaves nothing behind) */
    if (d > 2.0f) {
        why = "off its home spot";
    } else if (unit->attributeFlags & UNIT_ATTR_HIDDEN) {
        why = "hidden";
    } else if (fabsf(unit->rotation.x) + fabsf(unit->rotation.y) + fabsf(unit->rotation.z) > 0.5f) {
        why = "turned";
    } else if (fabsf(unit->scale.x - 1.0f) + fabsf(unit->scale.y - 1.0f) + fabsf(unit->scale.z - 1.0f) > 0.05f) {
        why = "not its own size";
    } else if (fabsf(unit->displayOffset.x) + fabsf(unit->displayOffset.y) + fabsf(unit->displayOffset.z) > 0.5f) {
        why = "drawn off its spot";
    } else if (pixlLookMtx(host, 1, 0, m)) {
        why = "a look still on top";
    }
    if (why != NULL) {
        char lk[160];
        pixlLookDescribe(host, 1, lk, sizeof(lk));
        pixlLog(which, "after the move: NOT BACK (%s): at %.0f %.0f %.0f, home %.0f %.0f %.0f; look: %s", why, x, y, z,
                hx, hy, hz, lk);
    } else {
        pixlLog(which, "after the move: home and shown");
    }
}

/* battle_event_cmd.c (btlevtcmd_ResultAC, TARGET_PC): 1 when a Pixl's action command has kept the move waiting
 * for 15 seconds: it is ended as a miss (never a stuck battle; the line names its state for the fix) */
int pixlBtlAcStuck(struct BattleWork* wp, int first) {
    static int sFrames;
    BattleUnit* u;
    int host, which;
    if (first) {
        sFrames = 0;
    }
    if (wp == NULL || (u = wp->actionCommands.acUnit) == NULL) {
        return 0;
    }
    host = BattleTransPartyId((BattleUnitType)u->currentKind);
    if (host < 1 || host > 7 || (which = portSpmPixlInBattle(host)) == 0 || ++sFrames < 900) {
        return 0;
    }
    pixlLog(which, "action command never ended (state %d, result %d): ended as a miss", (int)wp->actionCommands.acState,
            (int)wp->actionCommands.result);
    wp->actionCommands.result &= ~1;
    return 1;
}

/* battle_event_cmd.c (btlevtcmd_StartAC, TARGET_PC): a Pixl's script that starts its command in the frame it set it
 * up (the command's first frame, its own numbers, skipped: Megaton Cudge always missed, Stake Drive never ended)
 * waits the 22 frames the game's own moves wait between the two */
int pixlBtlAcStartWait(struct BattleWork* wp, int first) {
    static int sWait;
    BattleUnit* u;
    int host, which;
    if (wp == NULL || (u = wp->actionCommands.acUnit) == NULL) {
        return 0;
    }
    host = BattleTransPartyId((BattleUnitType)u->currentKind);
    if (host < 1 || host > 7 || (which = portSpmPixlInBattle(host)) == 0 || !pixlHasMoves(which)) {
        return 0; /* (TTYD: the partner's own scripts, timed as they are) */
    }
    if (first) {
        sWait = wp->actionCommands.acState == 0 ? 22 : 0;
        if (sWait > 0) {
            pixlLog(which, "action command started with its setup: 22 frames first");
        }
    }
    if (sWait > 0) {
        sWait--;
        return 1;
    }
    return 0;
}

/* pixlBtlAcPress(unit): a Pixl's timed A press (ac_timing_a, set up and started before), then btlevtcmd_ResultAC.
 * The game's own timed presses are all jumps: the landing tells when (and the Action Command cue reads it from the
 * jump). A Pixl's hit is no jump, and its window came in the middle of an animation, half of it before the A
 * lit and the rest 2-5 frames later: "basically impossible ... no indicator on what to press" (playtest1). So the
 * move holds where the hit lands for a lead-in, the timing ring (the cue's, shown whatever its setting: it is the
 * press's prompt here; shapes, haptics and a test's timed press follow it too) closes on the game's A, and the A
 * stays lit the whole window: as wide as the game's (battleAcTimingA_GetSuccessFrame: the Simplifiers, the
 * Unsimplifiers and Accessibility's wider windows count) and judged on the presses while it is lit. */
#define PIXL_AC_LEAD 30 /* frames held before the window: the ring's 24 and a little */

USER_FUNC(pixlBtlAcPress) {
    BattleWork* wp = _battleWorkPointer;
    BattleActions* ac;
    TimingAWork* tw;
    int which;
    if (wp == NULL || wp->actionCommands.acUnit == NULL || wp->actionCommands.resultcb != battleAcResult_TimingA) {
        return EVT_RETURN_DONE; /* (no timed press running: nothing to hold for) */
    }
    ac = &wp->actionCommands;
    tw = (TimingAWork*)ac->work;
    if (isFirstCall) {
        const int window = battleAcTimingA_GetSuccessFrame(wp);
        event->userdata[0] = 0;
        event->userdata[1] = window;
        tw->flags &= ~1u;
        unitHost(event, event->args[0], &which);
        {
            extern void portAcFramesMark(BattleWork * wp, const char* what);
            portAcFramesMark(wp, "ring");
        }
        if (ac->dispcb != NULL) { /* (a confused unit's: no prompt, as the game's) */
            portAcCueTimedPress(ac->acUnit, PIXL_AC_LEAD + window, window, 1);
        }
        pixlLog(which != 0 ? which : pixlInBattle(), "timed press: held %d frames, then A lit for its %d-frame window",
                PIXL_AC_LEAD, window);
    }
    if (event->userdata[0] == PIXL_AC_LEAD) {
        tw->flags |= 1u; /* the A lit: press now */
    }
    if (event->userdata[0] >= PIXL_AC_LEAD + event->userdata[1]) {
        tw->flags &= ~1u;
        return EVT_RETURN_DONE;
    }
    event->userdata[0]++;
    return EVT_RETURN_BLOCK;
}

/* pixlBtlReleaseHeld(): a move's end (its LABEL(90)): a foe it still holds let go (a throw that missed) */
USER_FUNC(pixlBtlReleaseHeld) {
    int which, n;
    (void)isFirstCall;
    unitHost(event, BTL_UNIT_SELF, &which);
    n = releaseHeld();
    if (n > 0) {
        pixlLog(which != 0 ? which : pixlInBattle(), "%d held foe(s) let go at the move's end", n);
    }
    return EVT_RETURN_DONE;
}

/* ---------------------------------------------------------------- the battle hooks for the Pixls fighting */

/* the n-th Pixl standing on Mario's side (0 first): its unit, *which the Pixl; NULL past the last. Each by its own
   unit, never BattleGetPartyPtr: the partner's and players 3 and 4's fighters (a partner unit of another place, the
   party's own Pixl on it) each hear of the battle as themselves. The partner first (BattleGetPartyPtr: while a
   player 3/4 fighter acts, it). */
static BattleUnit* pixlUnitAt(BattleWork* wp, int n, int* which) {
    BattleUnit* first = BattleGetPartyPtr(wp);
    int i, k = 0;
    *which = 0;
    for (i = -1; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = i < 0 ? first : BattleGetUnitPtr(wp, i);
        int host, w;
        if (u == NULL || (i >= 0 && u == first) || u->alliance != 0) {
            continue;
        }
        host = BattleTransPartyId((BattleUnitType)u->currentKind);
        if (host < 1 || host > 7 || (w = portSpmPixlInBattle(host)) == 0) {
            continue;
        }
        if (k++ == n) {
            *which = w;
            return u;
        }
    }
    return NULL;
}

int pixlBtlEnemyAttack(int unitIndex) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* unit;
    BattleUnit* self;
    int n, which;
    if (wp == NULL || (unit = BattleGetUnitPtr(wp, unitIndex)) == NULL || unit->alliance == 0) {
        return 0;
    }
    for (n = 0; (self = pixlUnitAt(wp, n, &which)) != NULL; n++) {
        const PixlDef* d = pixlDef(which);
        if (d == NULL || d->btlEnemyAttack == NULL || !pixlHasMoves(which)) {
            continue;
        }
        if (d->btlEnemyAttack(self, unitIndex)) {
            pixlLog(which, "an enemy's attack (unit %d) stopped (by unit %d)", unitIndex, (int)self->unitId);
            return 1;
        }
    }
    return 0;
}

/* a Pixl's first strike: most Pixls' field weapons run their battle move's own script (Cudge Smash, Slim's slice,
   Dottie's shrink, Fleep's flip, Thudley's thud), which asks the menu for its target and weapon. In the first act no
   menu was used: the target list was empty (GetSelectEnemy -1, the move skipped) and the menu's weapon NULL. Here
   the struck foe is the one target and the field weapon the one picked, for the first act only */
static BattleWeapon* sFirstActW;

void pixlFirstAct(struct BattleWork* wp, struct BattleWeapon* w, struct BattleUnit* target) {
    BattleWorkWeaponTargets* t;
    sFirstActW = NULL;
    if (wp == NULL || w == NULL || target == NULL) {
        return;
    }
    t = &wp->weaponTargets;
    memset(&t->targets[0], 0, sizeof(t->targets[0]));
    t->weapon = w;
    t->targets[0].unitIdx = (s16)target->unitId;
    t->targets[0].partIdx = (s16)BtlUnit_GetBodyPartsId(target);
    t->targetIndices[0] = 0;
    t->numTargets = 1;
    t->currentTarget = 0;
    sFirstActW = w;
    pixlLog(pixlInBattle(), "first strike: %s on unit %d", w->name != NULL ? w->name : "?", (int)target->unitId);
}

struct BattleWeapon* pixlFirstActWeapon(void) {
    const BattleWork* wp = _battleWorkPointer;
    return sFirstActW != NULL && wp != NULL && (wp->flags & BATTLE_FLAG_FIRST_ATTACK) ? sFirstActW : NULL;
}

void pixlBtlDamage(struct BattleUnit* attacker, struct BattleUnit* target, struct BattleWeapon* weapon) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* self;
    int a, t, i, n, which;
    if (wp == NULL || attacker == NULL || target == NULL || weapon == NULL || attacker->alliance == 0 ||
        target->alliance != 0) {
        return;
    }
    if (weapon->counterResistFlags & (COUNTER_RESIST_TOP_SPIKY | COUNTER_RESIST_FRONT_SPIKY)) {
        return; /* (a ranged or spike-proof attack: not contact) */
    }
    a = t = -1;
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* u = BattleGetUnitPtr(wp, i);
        if (u == attacker) {
            a = i;
        }
        if (u == target) {
            t = i;
        }
    }
    if (a < 0 || t < 0) {
        return;
    }
    for (n = 0; (self = pixlUnitAt(wp, n, &which)) != NULL; n++) {
        const PixlDef* d = pixlDef(which);
        if (d != NULL && d->btlContactHit != NULL && pixlHasMoves(which)) {
            d->btlContactHit(self, a, t);
        }
    }
}
