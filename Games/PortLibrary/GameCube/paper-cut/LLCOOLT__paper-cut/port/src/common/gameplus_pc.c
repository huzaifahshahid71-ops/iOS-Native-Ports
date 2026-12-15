/* Enhancements and accessibility options (port/include/port/gameplus.h): every
 * one off by default, so the game plays as the original until a setting says
 * otherwise; any build takes $TTYD_SET_<key> for a run. */
#include "port/alone.h"
#include "port/shared_storage.h"
#include "port/ap_native.h" /* (an Archipelago session: no retry) */
#include "port/play_together.h" /* Relay playthrough */
#include "port/coop_partners.h"
#include "port/labs.h"
#include "port/explore_aids.h" /* Wheel abilities */
#include "port/battle_notes.h"
#include <stdio.h>
#include <stdlib.h>
#include "port/achievements.h"
#include "port/battle_aids.h"
#include "port/gameplus.h"
#include "port/look_hp.h" /* each partner's own HP */
#include "port/brothers.h"
#include "port/area_maps.h"
#include "port/fast_travel.h"
#include "port/rules.h"
#include "port/player_trouble.h"
#include "port/statesync.h"
#include "port/special_places.h"
#include "port/qol.h"
#include "port/online.h"
#include "port/replay.h"
#include "port/pit1000.h"
#include "port/rogue.h"
#include "port/companion.h"
#include "port/pm64.h"
#include "port/superluigi.h"
#include "port/members.h"
#include "port/spm.h" /* the wheel's Pixls (portSpmPixlWheelChoice) */
#include "port/settings.h"
#include "port/toggles.h"
#include "port/one_switch.h"
#include "port/open_world.h"
#include "port/menu_tap.h"
#include "port/pou.h"
#include "port/ui_kit.h"
#include <dolphin/vi.h>
#include "mario/mario_party.h"
#include "mario/mario_pouch.h"
#include "mario/mario.h"
#include "battle/battle_mario.h"
#include "data/item_data.h"
#include "port/savestate.h"
#include "system.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "battle/battle_monosiri.h"
#include "battle/battle.h"
#include "battle/battle_unit.h"
#include "port/dojo.h" /* (no assist while the dojo's battles run: portGameplus) */
#include "battle/battle_weapon_power.h"
#include "driver/seqdrv.h"
#include "mario/mariost.h"
#include "manager/cardmgr.h"
#include "win/win_main.h"
#include <string.h>
#include "manager/evtmgr.h"
#include "manager/evtmgr_cmd.h"
#include "evt/evt_cmd.h"
#include "port/world_npc_clear.h"
#include <dolphin/pad.h>

void portCoopNotice(const char* english); /* second_player_pc.c: a notice over the picture (keeps the pointer) */

/* every Enhancements setting: key, default, range */
static const struct {
    const char* key;
    int def, min, max;
} kSettings[] = {
    {"quick_swap", 0, 0, 1},
    {"bigger_bag", 0, 0, 2}, /* Bag size: 0 original (10), 1 20, 2 the remake's 15 (20 with the Strange Sack) */
    {"partner_revive", 0, 0, 1},
    {"levelup_dpad", 0, 0, 1},
    {"heal_all_partners", 0, 0, 1},
    {"shared_partner_hp", 0, 0, 1}, /* the partners in one place share one HP (port/look_hp.h) */
    {"save_no_prompt", 0, 0, 1},
    {"difficulty", 0, 0, 3},
    {"difficulty_enemy_hp", 100, 25, 300},
    {"difficulty_enemy_attack", 100, 25, 300},
    {"ac_attack_assist", 0, 0, 3}, /* 3: by command type (port/include/port/dojo.h) */
    {"ac_guard_assist", 0, 0, 3},
    {"ac_fast_timing", 0, 0, 1}, /* the team attacks' (and PM64 partners') quicker pace: off, a fair human pace */
    {"remake_balance", 0, 0, 1},
    {"fast_battle_menus", 0, 0, 1},
    {"gameover_retry", 0, 0, 1},
    {"skip_scenes", 0, 0, 2}, /* Skip scenes: 0 off, 1 those seen (the remake's), 2 always (the first time too) */
    {"fast_travel", 0, 0, 1},
    {"new_game_plus", 0, 0, 3},
    {"pit_plus", 0, 0, 1},
    {"glitz_pit_kind", 0, 0, 1},
    {"battle_popups", 0, 0, 1},
    {"free_tattle", 0, 0, 1},
    {"playable_luigi", 0, 0, 6}, /* Play as: 0 Mario, 1 Luigi, 2 Peach, 3 Bowser (4..6, an older build's: Mario, settings_layout.cpp) */
    {"luigi_high_jump", 1, 0, 1}, /* (on: it only acts while Luigi is the pick; luigi_jump_pc.c) */
    {"new_game_plus_from", 1, 1, 4},
    {"start_in_rogueport", 0, 0, 1}, /* (0.5.0's earlier switch: 1 now means rogueport_start Always) */
    {"rogueport_start", 0, 0, 2},    /* Start in Rogueport: 0 off (the original file menu), 1 offered, 2 always */
    {"stat_caps", 0, 0, 2},          /* Stat caps: 0 original (200/200/99), 1 doubled, 2 up to 999 */
    {"luigi_partners", 0, 0, 2},     /* Luigi's partners: 0 off, 1 on (2: an older build's Luigi & his partners: aliased at load, luigi_setting_pc.c) */
};

/* Luigi's partners run in both builds (luigi_partners_pc.c); their face icons are Aurora's (luigi_faces_aurora.c) */
__attribute__((weak)) void portSlFriendIconForce(int friendId) { (void)friendId; }

static int sDeclared;

void portGameplusDeclare(void) {
    size_t i;
    if (sDeclared) {
        return;
    }
    sDeclared = 1;
    for (i = 0; i < sizeof(kSettings) / sizeof(kSettings[0]); i++) {
        portSettingsDeclare(kSettings[i].key, kSettings[i].def, kSettings[i].min, kSettings[i].max);
    }
    portGameplus2Declare();
    portRulesDeclare(); /* rules_pc.c */
}

int portGameplus(const char* key) {
    int* v;
    portGameplusDeclare();
    v = portSettingsFind(key);
    if (key[0] == 'a' && key[1] == 'c' && (strcmp(key, "ac_attack_assist") == 0 || strcmp(key, "ac_guard_assist") == 0)) {
        /* the dojo's battles judge the player's own presses: no assist while they run (the setting itself left
           as it is, so it is the player's again however the dojo ends) */
        if (portDojoRunning()) {
            return 0;
        }
        /* story mode's battles (port/include/port/rules.h): their action commands and guards automatic */
        if (portStoryModeBattle() || portOneSwitchAutoCommands()) {
            return 2; /* (and one-switch play's: port/include/port/one_switch.h) */
        }
    }
    return v != NULL ? *v : 0;
}

/* --- Partner quick-swap --- */

int (*gPortQuickSwapHeld)(void);
int gPortQuickSwapTouch;
int gPortSprintTouch;
int gPortPartnerWheelOwns, gPortPartnerWheelOpen, gPortPartnerWheelPort;
volatile int gPortPartnerWheelSetPresses;
static int sSwapPressed, sSwapHeld, sSwapCoop, sSwapPick;

void portPartnerWheelPad(PADStatus* pads) {
    /* the wheel's choosing stick isn't its player's walk (this game's own players,
     * before online's exchange: what goes out is what this game plays); only that
     * player's: player 2 holding it no longer stops Mario */
    static int sXPort = -1; /* the port whose X the wheel took, kept from the game until it is let go */
    unsigned short raw[4]; /* each player's buttons as read (Wheel abilities: the X still held) */
    int p;
    for (p = 0; p < 4; p++) {
        raw[p] = pads[p].button;
    }
    if (gPortPartnerWheelOpen && gPortPartnerWheelPort >= 0 && gPortPartnerWheelPort < 4) {
        pads[gPortPartnerWheelPort].stickX = 0;
        pads[gPortPartnerWheelPort].stickY = 0;
        /* X: the wheel's next game's partners (gameplus.h), never a partner's field move (a Pixl's job, a
           partner's ability) while it is open; its press counted once */
        if (pads[gPortPartnerWheelPort].button & PAD_BUTTON_X) {
            if (sXPort != gPortPartnerWheelPort) {
                gPortPartnerWheelSetPresses++;
                sXPort = gPortPartnerWheelPort;
            }
        }
    }
    if (sXPort >= 0) {
        if (pads[sXPort].button & PAD_BUTTON_X) {
            pads[sXPort].button &= (u16)~PAD_BUTTON_X; /* (held past the wheel's close: still not the game's) */
        } else {
            sXPort = -1;
        }
    }
    /* Wheel abilities (port/include/port/explore_aids.h): the partner picked with X out, their ability pressed */
    portWheelAbilityPad(pads, raw);
}

void portQuickSwapPress(void) {
    sSwapPressed = 1;
}

void portQuickSwapPressCoop(void) {
    sSwapPressed = 1;
    sSwapCoop = 1;
}

void portQuickSwapPickCoop(int member) {
    sSwapPick = member;
}

void portQuickSwapPickWheel(int wheelId) {
    sSwapPick = wheelId;
}

/* the partner menu's order (win_party.c winPartyDt): Goombella, Koops,
 * Flurrie, Yoshi, Vivian, Bobbery, Ms. Mowz */
const int gPortPartnerMenuOrder[PORT_PARTNER_MENU_COUNT] = {1, 2, 5, 4, 6, 3, 7};

static int quickSwapPoll(int current);

/* Mario alone (port/alone.h): the wheel's Alone (or player 1's card's): 0, the switch to nobody, when the partner out
   can rest now; -1 when not (already alone, someone else playing, nobody out) */
static int aloneChoice(int current) {
    if (current > 0 && !portAloneOn() && portAloneOffered()) {
        printf("[alone] partner %d to rest (the wheel)\n", current);
        fflush(stdout);
        return 0;
    }
    if (!portAloneOn()) {
        portCoopNotice("Not now.");
    }
    return -1;
}

int portQuickSwapPoll(int current) {
    const int back = portAloneRecall(); /* (alone where it can't be: the last partner back) */
    if (back > 0) {
        printf("[alone] partner %d back (alone can't be now)\n", back);
        fflush(stdout);
        return back;
    }
    const int to = quickSwapPoll(current);
    if (to < 0 && current > 0 && portMemberRelookWanted(current)) {
        /* a new look on the partner out (the wheel, the Party tab: port/members.h): the switch to itself, so it goes
           in the old look and comes back in the new one (win_main.c 100-102) */
        printf("[pswap] partner %d out and in again\n", current);
        fflush(stdout);
        return current;
    }
    return to;
}

static int quickSwapPoll(int current) {
    /* (with the partner wheel on, the control is the wheel's: a tap there is a press here) */
    const int held = !gPortPartnerWheelOwns && ((gPortQuickSwapHeld != NULL && gPortQuickSwapHeld()) || gPortQuickSwapTouch);
    PouchData* pouch;
    int i, at = -1, coop;
    if (held && !sSwapHeld) {
        sSwapPressed = 1;
    }
    sSwapHeld = held;
    pouch = pouchGetPtr();
    /* a partner tapped on the second screen (companion_pc.c): that one */
    at = portCompanionPartner();
#ifndef TTYD_BACKEND_AURORA
    {
        /* tests: $TTYD_WHEEL_TEST=<id>[,...] with no Partner wheel to hold open (headless: the wheel is Aurora's
           ImGui, port/settings/features/partner_wheel.cpp): the same pick, once, as soon as the field is free */
        static int sTestId = -1, sTestPolls;
        if (sTestId < 0) {
            const char* t = getenv("TTYD_WHEEL_TEST");
            sTestId = t != NULL ? atoi(t) : 0;
        }
        if (sTestId > 0 && ++sTestPolls == 10) {
            at = sTestId;
            sTestId = 0;
            printf("[gameplus] TTYD_WHEEL_TEST: partner %d picked (no wheel)\n", at);
            fflush(stdout);
        }
        if (at <= 0) {
            at = portPartnerStressPoll(current); /* ($TTYD_PARTNER_STRESS: partner_wheel_pc.c) */
        }
    }
#endif
    if (at == PORT_ALONE_WHEEL_ID) { /* Mario alone (port/alone.h): the wheel's Alone */
        return aloneChoice(current);
    }
    if (at > LUIGI_WHEEL_BASE) { /* one of Luigi's partners (superluigi.h; 33..38, past the Pixls' ids) */
        return portLuigiPartnerWheelChoice(at, current);
    }
    if (at > PORT_PIXL_WHEEL_BASE) { /* a Super Paper Mario Pixl from the wheel: on its partner (spm.h) */
        return portSpmPixlWheelChoice(at, current);
    }
    if (at >= PM64_WHEEL_BASE) { /* a Paper Mario 64 partner from the wheel: on their host (pm64.h) */
        return portPm64WheelChoice(at, current);
    }
    if (at > 0 && at <= 7) {
        const u16 flags = pouch->partyData[at].flags;
        if ((flags & POUCH_PARTY_FLAG_JOINED) && !(flags & POUCH_PARTY_FLAG_AWAY)) {
            /* (the TTYD partner themselves: no PM64 partner or Pixl in their place; an unjoined one's left alone) */
            portPartnerLookWear(at, 0);
        }
        if (at != current && (flags & POUCH_PARTY_FLAG_JOINED) && !(flags & POUCH_PARTY_FLAG_AWAY)) {
            printf("[companion] partner %d to %d\n", current, at);
            fflush(stdout);
            return at;
        }
        if (at != current) {
            portCoopNotice("Not now."); /* (not joined, or away: the second screen's tap said, not dropped) */
        }
    }
    at = sSwapPick; /* the player menu's Character strip (player 2's pick, second_player_pc.c) */
    sSwapPick = 0;
    if (at == PORT_ALONE_WHEEL_ID) { /* (Mario alone: player 1's card's Alone) */
        return aloneChoice(current);
    }
    if (at > LUIGI_WHEEL_BASE) { /* Luigi's partners (superluigi.h) */
        return portLuigiPartnerWheelChoice(at, current);
    }
    if (at > PORT_PIXL_WHEEL_BASE) { /* (a Pixl's id: on its partner, never read as a PM64 partner's) */
        return portSpmPixlWheelChoice(at, current);
    }
    if (at >= PM64_WHEEL_BASE) { /* a PM64 partner's "come along" (portQuickSwapPickWheel) */
        return portPm64WheelChoice(at, current);
    }
    if (at > 0 && at <= 7 && (pouch->partyData[at].flags & POUCH_PARTY_FLAG_JOINED) &&
        !(pouch->partyData[at].flags & POUCH_PARTY_FLAG_AWAY)) {
        if (portLuigiPartnersSetting() > 0 && portLuigiPartnerWorn(at)) {
            portLuigiPartnerWear(at, 0);
            if (at == current) {
                return -1;
            }
        }
        if (at != current) {
            printf("[gameplus] player 2's pick: partner %d to %d\n", current, at);
            fflush(stdout);
            return at;
        }
    }
    at = -1;
    if (!sSwapPressed) {
        return -1;
    }
    sSwapPressed = 0;
    coop = sSwapCoop; /* the second player's: whether the Enhancements tab's quick-swap is on or not */
    sSwapCoop = 0;
    if (portBrothersPartnerBack()) {
        return -1; /* Brothers mode's Luigi as the partner: the partner out goes back, Luigi comes again */
    }
    if (!portGameplus("quick_swap") && !coop) {
        return -1;
    }
    for (i = 0; i < PORT_PARTNER_MENU_COUNT; i++) {
        if (gPortPartnerMenuOrder[i] == current) {
            at = i;
        }
    }
    for (i = 1; i <= PORT_PARTNER_MENU_COUNT; i++) {
        const int id = gPortPartnerMenuOrder[(at + i) % PORT_PARTNER_MENU_COUNT];
        const u16 flags = pouch->partyData[id].flags;
        if (id != current && (flags & POUCH_PARTY_FLAG_JOINED) && !(flags & POUCH_PARTY_FLAG_AWAY)) {
            printf("[gameplus] quick-swap: partner %d to %d\n", current, id);
            fflush(stdout);
            return id;
        }
    }
    return -1;
}

/* --- Pouch --- */

int portHeldItemBase(void) {
    /* (with the Strange Sack every size is 20, MAX_HELD_ITEMS: the remake's 15 + 5) */
    const int size = portGameplus("bigger_bag");
    portRuleTrace("bigger_bag", size != 0, "the bag holds %d (Bag size %d)", size == 1 ? MAX_HELD_ITEMS : size == 2 ? 15 : 10,
                  size);
    switch (size) {
        case 1: return MAX_HELD_ITEMS;
        case 2: return 15;
    }
    return 10;
}

int portEvtHeldMax(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    /* (as mario_pouch.c's pouchGetItem: the Strange Sack makes it MAX_HELD_ITEMS whatever the size) */
    evtSetValue(event, event->args[0], pouchCheckItem(ITEM_STRANGE_SACK) ? MAX_HELD_ITEMS : portHeldItemBase());
    return EVT_RETURN_DONE;
}

static int joined(const PouchPartyData* p) {
    return (p->flags & POUCH_PARTY_FLAG_JOINED) != 0;
}

void portPartyReviveAfterBattle(void) {
    PouchData* pouch = pouchGetPtr();
    int i;
    if (!portGameplus("partner_revive")) {
        return;
    }
    for (i = 1; i < 8; i++) {
        if (joined(&pouch->partyData[i]) && pouch->partyData[i].currentHP <= 0) {
            printf("[gameplus] partner revive: partner %d to 1 HP\n", i);
            pouch->partyData[i].currentHP = 1;
        }
    }
    portLookHpRevive(); /* (the looks put away too: port/look_hp.h) */
}

void portHealOtherPartners(int target, int hp) {
    PouchData* pouch = pouchGetPtr();
    int i;
    if (!portGameplus("heal_all_partners") || hp <= 0) {
        return;
    }
    for (i = 1; i < 8; i++) {
        if (i != target && joined(&pouch->partyData[i])) {
            pouchSetPartyHP(i, pouchGetPartyHP(i) + hp);
        }
    }
    portLookHpAddAll(hp); /* (the looks put away too: port/look_hp.h) */
}

void portHealOtherMembers(int target, int hp) {
    PouchData* pouch = pouchGetPtr();
    int i;
    if (!portGameplus("heal_all_partners") || hp <= 0 || pouch == NULL) {
        return;
    }
    for (i = 1; i < 8; i++) {
        /* (each place's pouch record but the target's own: it had its HP already) */
        if (joined(&pouch->partyData[i]) && !(portMemberEngine(target) == i && portLookHpInPouch(target))) {
            pouchSetPartyHP(i, pouchGetPartyHP(i) + hp);
        }
    }
    portLookHpAddAllBut(target, hp); /* (the looks put away, but the target's own) */
}

/* --- Difficulty --- */

/* a mode's own (portDifficultyOverride): in memory only, so no settings save, quit or crash keeps it */
static int sOverride[2];

void portDifficultyOverride(int hpPercent, int attackPercent) {
    sOverride[0] = hpPercent > 0 ? hpPercent : 0;
    sOverride[1] = attackPercent > 0 ? attackPercent : 0;
}

/* the difficulty's percentages: enemy HP (which = 0) or attack (1) */
static int difficultyPercent(int which) {
    static const int kPresets[3][2] = {{100, 100}, {75, 50}, {150, 150}};
    const int d = portGameplus("difficulty");
    if (sOverride[0] > 0 || sOverride[1] > 0) {
        return sOverride[which] > 0 ? sOverride[which] : 100;
    }
    if (d == 3) {
        return portGameplus(which == 0 ? "difficulty_enemy_hp" : "difficulty_enemy_attack");
    }
    return kPresets[d][which];
}

static int scaled(int v, int percent) {
    int r;
    if (percent == 100 || v <= 0) {
        return v;
    }
    r = (v * percent + 50) / 100;
    return r < 1 ? 1 : r;
}

int portEnemyHp(int hp) {
    const int r = scaled(hp, difficultyPercent(0));
    portRuleTrace("difficulty", portGameplus("difficulty") != 0, "difficulty %d: an enemy's HP %d -> %d",
                  portGameplus("difficulty"), hp, r);
    if (r != hp) {
        printf("[gameplus] difficulty: enemy HP %d -> %d\n", hp, r);
        fflush(stdout);
    }
    return r;
}

int portEnemyDamage(int damage) {
    static int sTold;
    const int r = scaled(damage, difficultyPercent(1));
    if (r != damage && !sTold) {
        sTold = 1;
        printf("[gameplus] difficulty: enemy attack %d -> %d\n", damage, r);
    }
    return r;
}

/* --- Remake balance --- */

/* The remake's Star Power by source: the crowd counts for more, the
 * action-command and Stylish bonuses, Danger/Peril and the BINGO boost for
 * less (its exact numbers aren't published: these are judged to its feel) */
int portStarPowerRemake(float* root, float* a, float* b, float* mm, float* pm, float* bingo) {
    portRuleTrace("remake_balance", portGameplus("remake_balance"), "Star Power gained: %s",
                  portGameplus("remake_balance") ? "the remake's shares" : "the game's");
    if (!portGameplus("remake_balance")) {
        return 0;
    }
    *root *= 1.6f;
    *a *= 0.75f;
    *b *= 0.75f;
    *mm = 1.0f + (*mm - 1.0f) * 0.5f; /* Peril x3 -> x2, Danger x2 -> x1.5 */
    *pm = 1.0f + (*pm - 1.0f) * 0.5f;
    *bingo = 1.0f + (*bingo - 1.0f) * 0.5f;
    return 1;
}

int portPowerBounceCount(int count) {
    /* the remake's tighter Power Bounce / Multibonk: the window narrows twice as fast */
    return portGameplus("remake_balance") && count < 50000 ? count * 2 : count;
}

/* the data the remake balance changes, kept as the game had it */
static void remakeData(int on) {
    static int sApplied, sFirstAttackBp;
    static WeaponPowerFn sThrowFn;
    static u32 sThrowWork0;
    if (on == sApplied) {
        return;
    }
    if (on) {
        sFirstAttackBp = itemDataTable[ITEM_FIRST_ATTACK].bp_cost;
        itemDataTable[ITEM_FIRST_ATTACK].bp_cost = 0;
        badgeWeapon_HammerNageru.special |= SPECIAL_PIERCES_DEFENSE;
        /* Hammer Throw: a fixed 2, through defense */
        sThrowFn = badgeWeapon_HammerNageru.hpDamageFn;
        sThrowWork0 = badgeWeapon_HammerNageru.hpDamageWork[0];
        badgeWeapon_HammerNageru.hpDamageFn = weaponGetPowerDefault;
        badgeWeapon_HammerNageru.hpDamageWork[0] = 2;
    } else {
        itemDataTable[ITEM_FIRST_ATTACK].bp_cost = (s8)sFirstAttackBp;
        badgeWeapon_HammerNageru.special &= ~SPECIAL_PIERCES_DEFENSE;
        if (sThrowFn != NULL) {
            badgeWeapon_HammerNageru.hpDamageFn = sThrowFn;
            badgeWeapon_HammerNageru.hpDamageWork[0] = sThrowWork0;
        }
    }
    sApplied = on;
}

static void fastTravelFrame(void);

static void sceneSpeedFrame(void);
static void retryFrame(void);

/* --- Automatic action commands, on and off by a binding (port/include/port/gameplus.h; GitHub #89) --- */

#define AC_AUTO_NOTICE_FRAMES 120 /* two seconds */
static const char* sAcAutoNotice; /* English (portTrGame'd by the kit), NULL: none */
static int sAcAutoNoticeLeft;

static void acAutoNotice(const char* english) {
    sAcAutoNotice = english;
    sAcAutoNoticeLeft = AC_AUTO_NOTICE_FRAMES;
    printf("[ac auto] %s\n", english);
    fflush(stdout);
}

#define AC_DOJO_NOTICE "Automatic action commands are off in the Dojo."

void portAcAssistsDojoNotice(void) {
    const int* a = portSettingsFind("ac_attack_assist");
    const int* g = portSettingsFind("ac_guard_assist");
    /* (only when an assist would have been on: the dojo's battles have none, portGameplus) */
    if ((a != NULL && *a != 0) || (g != NULL && *g != 0) || portStoryMode() || portOneSwitchAutoCommands()) {
        acAutoNotice(AC_DOJO_NOTICE);
    }
}

int portAcAutoToggle(void) {
    static int* sPrev; /* what the two were before the last "on": attack + 4 * guard + 1; 0 none */
    char text[8];
    int attack, guard;
    const SequenceType seq = seqGetSeq();
    if (seq != SEQ_GAME && seq != SEQ_BATTLE) {
        return 0; /* (the title, a load: nothing to show it on) */
    }
    if (sPrev == NULL) {
        sPrev = portSettingsDeclare("ac_auto_toggle_prev", 0, 0, 16);
    }
    if (portStateSyncOn()) {
        acAutoNotice("Not online: action command assists stay as the room set them.");
        return 1;
    }
    if (portReplayActive()) {
        acAutoNotice("Not while a replay records or plays.");
        return 1;
    }
    if (portConsoleAccurate()) {
        acAutoNotice("Console-accurate mode is on: action commands are up to you.");
        return 1;
    }
    if (portDojoRunning()) {
        acAutoNotice(AC_DOJO_NOTICE); /* (the setting left alone: the dojo's battles have no assist anyway) */
        return 1;
    }
    if (portStoryMode() || portOneSwitchAutoCommands()) {
        acAutoNotice("Action commands are automatic in this mode.");
        return 1;
    }
    {
        const int* a = portSettingsFind("ac_attack_assist");
        const int* g = portSettingsFind("ac_guard_assist");
        attack = a != NULL ? *a : 0;
        guard = g != NULL ? *g : 0;
    }
    if (attack == 2 && guard == 2) {
        /* off: what they were before (both off when nothing was kept, or it was automatic already) */
        int pa = 0, pg = 0;
        if (sPrev != NULL && *sPrev > 0) {
            pa = (*sPrev - 1) & 3;
            pg = ((*sPrev - 1) >> 2) & 3;
        }
        if (pa == 2 && pg == 2) {
            pa = pg = 0;
        }
        snprintf(text, sizeof(text), "%d", pa);
        portSettingsSetKey("ac_attack_assist", text);
        snprintf(text, sizeof(text), "%d", pg);
        portSettingsSetKey("ac_guard_assist", text);
        acAutoNotice("Automatic action commands: off");
    } else {
        if (sPrev != NULL) {
            *sPrev = attack + 4 * guard + 1;
        }
        portSettingsSetKey("ac_attack_assist", "2");
        portSettingsSetKey("ac_guard_assist", "2");
        acAutoNotice("Automatic action commands: on");
    }
    portSettingsSave();
    return 1;
}

int portAcAutoOn(void) {
    const int* a = portSettingsFind("ac_attack_assist");
    const int* g = portSettingsFind("ac_guard_assist");
    return a != NULL && g != NULL && *a == 2 && *g == 2;
}

static void acAutoFrame(void) {
    if (sAcAutoNoticeLeft > 0) {
        sAcAutoNoticeLeft--;
        /* (not over the Start menu or Settings: their own rows show the assists; in battle the command menu counts
           as a menu, and the key is pressed at it, so the notice shows there, at the top) */
        if (sAcAutoNotice != NULL && (!portMenuOpen() || seqGetSeq() == SEQ_BATTLE)) {
            portUiPostNotice("ac-auto", PORT_UI_AT_TOP, PORT_UI_ENGLISH, sAcAutoNotice);
        }
    }
}

void portGameplusFrame(void) {
    acAutoFrame(); /* the automatic action commands binding's notice */
    remakeData(portGameplus("remake_balance"));
    portRulesFrame(); /* rules_pc.c: the remake's data and rules, each its own setting */
    portBattleAidsFrame(); /* the damage preview, the crowd's requests (port/include/port/battle_aids.h) */
    portBattleNotesFrame(); /* the crowd's card; Fight preview's field card (port/include/port/battle_notes.h) */
    portFightPreviewFrame();
    portOpenFranklyFrame(); /* (before the trips: a follower left over from a skipped scene goes home first) */
    fastTravelFrame();
    sceneSpeedFrame(); /* (Skip repeated scenes: a boss's intro after a Game Over) */
    portQolFrame(); /* the partner hint (port/include/port/qol.h) */
    portLoadoutFrame(); /* a loadout worn from the Start menu, once it is closed */
    retryFrame();       /* Retry on Game Over turned on in a room: its retry point now */
    portSharedStorageFrame(); /* one item storage for every file, when on (port/include/port/shared_storage.h) */
    portPlayerTroubleFrame(); /* Player Troubles: their requesters, hidden items and goals (port/player_trouble.h) */
    portLookHpSync(0); /* a look changed in a place: its own HP into the pouch (port/look_hp.h) */
    portWorldNpcAuditFrame(); /* our people in the story's rooms: never on its ways out or people (world_npc_clear.h) */
    portRelayFrame(); /* Relay playthrough: who plays which chapter (port/include/port/play_together.h) */
}

/* --- Faster battle menus --- */

int portBattleMenuStep(void) {
    portRuleTrace("fast_battle_menus", portGameplus("fast_battle_menus"), "the battle menu at x%d",
                  portGameplus("fast_battle_menus") ? 2 : 1);
    return portGameplus("fast_battle_menus") ? 2 : 1;
}

/* --- Retry on Game Over --- */

/* port/src/aurora/savestate_aurora.c; the headless build has no save states */
__attribute__((weak)) int portSaveStateHas(int slot) {
    (void)slot;
    return 0;
}
__attribute__((weak)) void portSaveStateNotice(const char* text) {
    (void)text;
}

/* port/src/aurora/remix_aurora.c: a hardcore file (one life) has no retry */
__attribute__((weak)) int portHardcoreActive(void) {
    return 0;
}

/* port/src/aurora/rogue_aurora.c: a roguelike run's Game Over ends it (revives are the run's own), no retry */
__attribute__((weak)) int portRogueNoRetry(void) {
    return 0;
}

/* port/src/aurora/pit1000_aurora.c: a Pit of 1000 run's Game Over ends it (its saves every 10 floors are the run's
   own), no retry */
__attribute__((weak)) int portPit1000NoRetry(void) {
    return 0;
}

/* (an Archipelago session too: the server keeps what was sent and received, so the game never goes back) */
static int modeNoRetry(void) {
    return portRogueNoRetry() || portPit1000NoRetry() || portApSessionOn();
}

static int sRetryLoading; /* frames left for the requested load to happen */

/* Retry on Game Over turned on in a room: the retry point taken there and then (the next free moment in the
 * field), not only at the next room's entry; it also replaces one left from before it was turned off. */
static void retryFrame(void) {
    static int sWas = -1, sPending;
    const int on = portGameplus("gameover_retry") && !portHardcoreActive() && !modeNoRetry();
    if (sWas == 0 && on) {
        sPending = 1;
    }
    if (sWas != on) {
        /* (tests, $TTYD_RULE_TRACE: on as a room's play goes on, or off) */
        portRuleTrace("gameover_retry", on, "a retry point %s", on ? "kept" : "not kept");
    }
    sWas = on;
    if (!on) {
        sPending = 0;
    }
    if (sPending && gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioChkCtrl()) {
        sPending = 0;
        portSaveStateRequest(PORT_SAVE_STATE_RETRY, 0);
        printf("[gameplus] Retry on Game Over: from here, in %s\n", gp->currentMapName);
        fflush(stdout);
    }
}

void portRetryPoint(void) {
    sRetryLoading = 0;
    if ((portGameplus("gameover_retry") || portBowserRetryRoom()) && !portHardcoreActive() && !modeNoRetry()) {
        portSaveStateRequest(PORT_SAVE_STATE_RETRY, 0);
    }
}

int portRetryOffer(void) {
    if (!portGameplus("gameover_retry") || !portSaveStateHas(PORT_SAVE_STATE_RETRY) || portHardcoreActive() ||
        modeNoRetry()) {
        return 0;
    }
    if (sRetryLoading > 0) {
        sRetryLoading--; /* loads at the end of the frame; if it is refused, the screen goes on */
        return 1;
    }
    /* (posted each frame the Game Over offers it, so it closes with the screen: a save state's timed notice stayed
       up over the title after it) */
    portUiPostNotice("retry-offer", PORT_UI_AT_TOP, PORT_UI_ENGLISH, "{Y}: try again from the last room or battle");
    if (keyGetButtonTrg(0) & PAD_BUTTON_Y) {
        sRetryLoading = 30;
        portSaveStateRequest(PORT_SAVE_STATE_RETRY, 1);
        portSaveStateNotice("Trying again."); /* (the retry slot loads quietly: this replaces the {Y} ask) */
        return 1;
    }
    {
        /* The third choice (the plan's "meet it there", port/include/port/pou.h): "don't offer this again" turns
         * Retry on Game Over off, the same value its Settings row changes, after one line asking again. {X}, or a
         * click or a tap on the line itself (the kit's notice under the retry's). The ask lasts ten seconds. */
        static u32 sAskAt;
        static int sAsked;
        const int asking = sAsked && VIGetRetraceCount() - sAskAt < 600u;
        float box[4]; /* (left, bottom, right, top) */
        int pressed = (keyGetButtonTrg(0) & PAD_BUTTON_X) != 0;
        portUiPostNotice("retry-off", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                         asking ? "{X} again: Retry on Game Over goes off. Settings turns it back on."
                                : "{X}: don't offer this again");
        if (portUiNoticeRect("retry-off", box) &&
            portPouBoxTap("retry-off", box[0], box[3], box[2] - box[0], box[3] - box[1])) {
            pressed = 1;
        }
        if (pressed && !asking) {
            sAsked = 1;
            sAskAt = VIGetRetraceCount();
            printf("[s3] retry: don't offer this again? (asked)\n");
            fflush(stdout);
        } else if (pressed) {
            int* on = portSettingsFind("gameover_retry");
            sAsked = 0;
            if (on != NULL) {
                *on = 0;
                portSettingsApply();
                portSettingsSave();
            }
            portSaveStateNotice("Retry on Game Over is off.");
            printf("[s3] retry: Retry on Game Over -> Off (from the Game Over screen)\n");
            fflush(stdout);
        }
    }
    return 0;
}

/* --- Skip repeated scenes --- */

static int crystalStars(void);

static int sceneSeen(int scene) {
    int i, stars = 0;
    switch (scene) {
        case PORT_SCENE_CRYSTAL_STAR:
            for (i = ITEM_DIAMOND_STAR; i <= ITEM_CRYSTAL_STAR; i++) {
                stars += pouchCheckItem(i) != 0;
            }
            return stars >= 2; /* this one is already in the pouch */
        case PORT_SCENE_COOKING:
            return swGet(GSWF_RECIPE_LOG_UNLOCKED); /* set after her first dish */
        case PORT_SCENE_PEDESTAL:
            return crystalStars() >= 2; /* the first star's scene was seen */
        case PORT_SCENE_GLITZ_OPENING:
        case PORT_SCENE_GLITZ_WIN:
            return swGet(GSWF_TOU_LAST_OPPONENT_VALID); /* a match was fought (set when one ends) */
        case PORT_SCENE_TRAIN_TICKET:
            return swStoryPeek() >= STORY_STG6_01_THE_CONDUCTOR;
        case PORT_SCENE_BLIMP_TICKET:
            return swStoryPeek() >= STORY_STG3_00_WELCOME_TO_GLITZVILLE;
    }
    if (scene >= PORT_SCENE_EVER) {
        return portSceneSeenEver(scene - PORT_SCENE_RECORDED, 0);
    }
    if (scene >= PORT_SCENE_RECORDED) {
        return portSceneSeen(scene - PORT_SCENE_RECORDED, 0);
    }
    return 0;
}

/* the scene is skipped (or cut short): the setting on 1 and the scene seen, or on 2 ("Always"). Every hook
 * leaves what the scene gives (items, flags, the story value) as the played scene does, and keeps the lines
 * that say where to go next (the pedestal's and the Crystal Star's are only waits cut short), so "Always"
 * is safe on a scene never seen. */
static int sceneSkipped(int scene) {
    const int v = portGameplus("skip_scenes");
    return v >= 2 || (v == 1 && sceneSeen(scene));
}

/* a seen scene's time, ms the full one */
static int sceneShortMs(int scene, int ms) {
    switch (scene) {
        case PORT_SCENE_CRYSTAL_STAR: return 2500;
        case PORT_SCENE_PEDESTAL: return 1500;
        case PORT_SCENE_INN_SPOT: return 1000;
        case PORT_SCENE_INN_DARK: return 300;
        case PORT_SCENE_UPGRADE: return 1500;
        case PORT_SCENE_PALACE_STANDS: return ms / 8;
        case PORT_SCENE_PALACE_GLOBE: return ms / 5;
    }
    (void)ms;
    return 0;
}

int portEvtSceneSkip(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int scene = evtGetValue(event, args[0]);
    (void)isFirstCall;
    /* (never on a special place's visit: the scene is what the player went to see; port/special_places.h) */
    evtSetValue(event, args[1], portSpecialLending() == 0 &&
                                    (sceneSkipped(scene) ||
                                     (scene == PORT_SCENE_EXPRESS && portPaceTrims()))); /* (pace trims: every trip) */
    return EVT_RETURN_DONE;
}

/* A boss's intro run again after a Game Over: from the Game Over until a
 * battle on that map, the map's scenes (Mario not in control) play at 4x. */
static char sGameOverMap[16];
static int sGameOverStory = -1;

static void sceneSpeedFrame(void) {
    const s32 seq = (s32)seqGetSeq();
    if (seq == SEQ_GAME_OVER && pouchGetPtr() != NULL) {
        snprintf(sGameOverMap, sizeof(sGameOverMap), "%s", gp->currentMapName);
        sGameOverStory = swStoryPeek();
    } else if (seq == SEQ_BATTLE && sGameOverStory >= 0 && !strcmp(gp->currentMapName, sGameOverMap)) {
        sGameOverStory = -1; /* the fight began: the intro is over */
    }
}

int portSceneSpeedPct(void) {
    if (sGameOverStory < 0 || !portGameplus("skip_scenes") || portStateSyncOn() || seqGetSeq() != SEQ_GAME ||
        pouchGetPtr() == NULL || swStoryPeek() != sGameOverStory || strcmp(gp->currentMapName, sGameOverMap) ||
        marioChkKey()) {
        return 100;
    }
    return 400;
}

int portEvtSceneSeen(struct EventEntry* event, int isFirstCall) {
    const int scene = evtGetValue(event, event->args[0]);
    (void)isFirstCall;
    if (scene >= PORT_SCENE_RECORDED && portSpecialLending() == 0) { /* (a visit's scene isn't the file's) */
        portSceneSeen(scene - PORT_SCENE_RECORDED, 1);
    }
    return EVT_RETURN_DONE;
}

int portEvtSceneMs(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int scene = evtGetValue(event, args[0]);
    int ms = evtGetValue(event, args[1]);
    (void)isFirstCall;
    if (sceneSkipped(scene) && portSpecialLending() == 0) {
        ms = sceneShortMs(scene, ms);
    }
    evtSetValue(event, args[2], ms);
    return EVT_RETURN_DONE;
}

/* --- Start in Rogueport: the whole opening skipped (aaa_00.c evt_prologue) --- */

static int sQuickStart = -1; /* the new file's pick: 1 Rogueport, 0 the beginning, -1 none */

/* the setting (0 off, 1 offered, 2 always); the earlier on/off switch's on is Always, once */
static int quickStartMode(void) {
    int* old;
    int* mode;
    portGameplusDeclare();
    old = portSettingsFind("start_in_rogueport");
    mode = portSettingsFind("rogueport_start");
    if (old != NULL && *old != 0 && mode != NULL) {
        *mode = 2;
        *old = 0;
        portSettingsSave();
    }
    return mode != NULL ? *mode : 0;
}

/* online, the host's game is the world (port/statesync.h): its new file starts in Rogueport as alone, the
   opening's state going to every guest with the rest of the host's; a guest's game never makes its own */
static int quickStartOnlineOk(void) {
    return !portStateSyncOn() || ssNetIsHost();
}

/* (Offer and Always both show the new file's two ways in: Always only swaps which is {A}'s) */
int portQuickStartOffered(void) {
    return quickStartMode() != 0 && !portConsoleAccurate() && quickStartOnlineOk();
}

int portQuickStartDefault(void) {
    return quickStartMode() == 2 && !portConsoleAccurate() && quickStartOnlineOk();
}

void portQuickStartPick(int rogueport) {
    sQuickStart = rogueport;
}

/* What the played opening leaves at the moment the plaza hands Mario control (gor_01.c christine_nakama's end;
 * compared with a played-through save: tools/port/save_diff.py, tests/port/testpass/quickstart_*.json). Its
 * story values, from the letter (aaa_00) to Goombella joining (gor_01), set nothing else than: */
static void quickStartApply(void) {
    PouchData* pouch = pouchGetPtr();
    const int level = pouch->level;
    int sp;
    swSet(GSWF_TELOP_SHOWN_BASE + 0);              /* sys_01: the "Prologue" title card (evt_telop.c) */
    swSet(GSWF_GOR00_GOOMBELLA_ASSAULTED_SEEN);    /* gor_00: Goombella and Lord Crump's X-Nauts */
    swByteSet(GSW_STORY_PROGRESS, STORY_STG0_07_GOOMBELLA_JOINS);
    /* gor_00, the fight with Lord Crump (unit_boss_kanbu1: level 20, no bonus; one enemy): its star points, as
     * BtlUnit_GetExp and the Enhancements' multiplier give them (New Game+'s level: fewer, or none). The
     * battle's level-up is at its end screen, so a total of 100 or more is held at 99 */
    sp = level > 20 ? 0 : (int)(1.0f * (f32)(20 - level) / 2.0f);
    sp = portBattleExp(sp);
    pouch->starPoints = (s16)(pouch->starPoints + sp > 99 ? 99 : pouch->starPoints + sp);
    /* gor_01: she joins (evt_pouch_party_join's way) and is out (as a loaded save's partner: continueGame) */
    if (!portOpenPartyJoin(PARTNER_GOOMBELLA)) {
        partyJoin(PARTNER_GOOMBELLA);
    }
    marioPartyEntry(PARTNER_GOOMBELLA);
    printf("[gameplus] start in Rogueport: story %d, %d star points\n", swByteGet(GSW_STORY_PROGRESS),
           pouch->starPoints);
    fflush(stdout);
}

int portEvtQuickStart(struct EventEntry* event, int isFirstCall) {
    EvtWord* args = event->args;
    const int apply = evtGetValue(event, args[0]);
    /* (the pick alone, whatever the setting: the file menu's {A} or {Y} under Offer or Always, or the launcher's New
       adventure, which always offers it) */
    const int on = sQuickStart == 1 && !portConsoleAccurate() && quickStartOnlineOk() &&
                   swByteGet(GSW_STORY_PROGRESS) == 0;
    (void)isFirstCall;
    if (on && apply) {
        sQuickStart = -1;
        quickStartApply();
        portAchievementCounterMax("quick_start", 1); /* (Fast Forward, once chapter 1 is over) */
    }
    evtSetValue(event, args[1], on);
    return EVT_RETURN_DONE;
}

/* --- Journal --- */

int portJournal(PortJournal* out) {
    const s32 seq = (s32)seqGetSeq();
    PouchData* pouch = pouchGetPtr();
    int i, n;
    memset(out, 0, sizeof(*out));
    if ((seq != SEQ_GAME && seq != SEQ_BATTLE) || pouch == NULL) {
        return 0;
    }
    out->story = swStoryPeek();
    out->troublesTotal = 30;
    for (i = 1; i <= 30; i++) {
        if (swGet(GSWF_TROUBLE_SOLVED_BASE + i)) {
            out->troubles++;
        } else {
            n = (int)strlen(out->troublesOpen);
            snprintf(out->troublesOpen + n, sizeof(out->troublesOpen) - n, "%s%d", n ? ", " : "", i);
        }
    }
    /* as the Journal counts them (win_log.c) */
    for (i = BADGE_MIN; i < 0x153; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            out->badgesTotal++;
            out->badges += swGet(i - BADGE_MIN + GSWF_BADGE_FOUND_BASE) != 0;
        }
    }
    for (i = WIN_RECIPE_MIN; i < ITEM_MAX; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            out->recipesTotal++;
            out->recipes += swGet(WIN_RECIPE_COOKED_SW(i - WIN_RECIPE_MIN)) != 0;
        }
    }
    for (i = 1; i < 0xD8; i++) {
        if (!battleGetUnitMonosiriPtr(i)->tattleLogTag || i == UNIT_BELDAM_CHAPTER2 || i == UNIT_MARILYN_CHAPTER2 ||
            i == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || i == UNIT_BOWSER_CHAPTER3) {
            continue;
        }
        out->tattlesTotal++;
        out->tattles += swGet(i + GSWF_TATTLE_BASE) != 0;
    }
    out->starPieces = pouch->starPieceCount;
    out->shineSprites = pouch->shineSpriteCount;
    for (i = ITEM_DIAMOND_STAR; i <= ITEM_CRYSTAL_STAR; i++) {
        out->crystalStars += pouchCheckItem(i) != 0;
    }
    return 1;
}

/* --- Fast travel --- */

static const struct {
    const char* name;
    const char* map;
} kHubs[] = {
    {"Rogueport", "gor_01"},       {"Petalburg", "nok_00"},     {"Boggly Woods", "win_00"},
    {"Glitzville", "tou_01"},      {"Twilight Town", "usu_00"}, {"Keelhaul Key", "muj_01"},
    {"Poshley Heights", "pik_00"}, {"Fahr Outpost", "bom_02"},
};

int portFastTravelCount(void) {
    return (int)(sizeof(kHubs) / sizeof(kHubs[0]));
}

const char* portFastTravelName(int i) {
    return i >= 0 && i < portFastTravelCount() ? kHubs[i].name : "";
}

static int crystalStars(void) {
    int i, n = 0;
    for (i = ITEM_DIAMOND_STAR; i <= ITEM_CRYSTAL_STAR; i++) {
        n += pouchCheckItem(i) != 0;
    }
    return n;
}

/* the hub's first way in Mario knows, or -1 (port/include/port/fast_travel.h's rules) */
static int hubWay(int i) {
    const int room = i >= 0 && i < portFastTravelCount() ? portAreaRoomFind(kHubs[i].map) : -1;
    int k;
    for (k = 0; room >= 0 && k < portAreaExitCount; k++) {
        if (portAreaExits[k].room == room && portTravelWayKnown(k)) {
            return k;
        }
    }
    return -1;
}

/* fast travel's rules (fast_travel_pc.c): Mario may leave, has been there and may arrive */
int portFastTravelUnlocked(int i) {
    return hubWay(i) >= 0 && portTravelDepartRefusal() == NULL &&
           portTravelArriveRefusal(portAreaExits[hubWay(i)].room) == NULL;
}

/* (the Travel to rows' reason: the real one, as the Journal's map says it, not a guess at two) */
const char* portFastTravelWhyNot(int i) {
    const char* why = portTravelDepartRefusal();
    if (why == NULL && hubWay(i) < 0) {
        /* the room's own reason (not been there, no way in known), not a guess at two */
        const int room = i >= 0 && i < portFastTravelCount() ? portAreaRoomFind(kHubs[i].map) : -1;
        why = room >= 0 ? portTravelArriveRefusal(room) : NULL;
        if (why == NULL) {
            why = "Not yet: walk there once (or the story keeps it closed now).";
        }
    }
    if (why == NULL) {
        why = portTravelArriveRefusal(portAreaExits[hubWay(i)].room);
    }
    return why;
}

void portFastTravelRequest(int i) {
    /* (refused or not, through the trip's own checks: a refusal is logged with its reason, never dropped
       silently) */
    portTravelRequest(hubWay(i));
}

static void fastTravelFrame(void) {
    portTravelFrame();
}

/* --- Higher stat caps --- */

int portStatCapScale(void) {
    const int v = portConsoleAccurate() || !portLabOn("stat_caps") ? 0 : portGameplus("stat_caps");
    return v == 1 ? 2 : v == 2 ? 0 : 1;
}

int portStatCap(int stat) {
    /* the original's (battle_seq_end.c, winmgr.c's mario_status_max_table): HP and FP 200, BP 99; doubled they
       stay on the level-up's steps (10 + 5n HP, 5 + 5n FP, 3 + 3n BP: 400, 400, 198); up to 999 the last steps
       under three digits (995, 995, 999) */
    static const int kCap[3][3] = {{200, 200, 99}, {400, 400, 198}, {995, 995, 999}};
    const int scale = portStatCapScale();
    if (stat < 0 || stat > 2) {
        return 0;
    }
    return kCap[scale == 1 ? 0 : scale == 2 ? 1 : 2][stat];
}

int portStatShown(int value) {
    return value > PORT_STATCAP_SHOWN_MAX ? PORT_STATCAP_SHOWN_MAX : value;
}

/* --- New Game+ --- */

void portNewGamePlus(void) {
    const int mode = portGameplus("new_game_plus");
    CardData* card = cardGetFilePtr();
    const CardSaveSlot* from;
    const PouchData* old;
    PouchData* pouch = pouchGetPtr();
    int i;
    portGameplus2NewFile();
    portCoopPartnersNewFile(); /* (co-op's own partners: everyone at level 1 again, port/coop_partners.h) */
    if (mode == 0 || card == NULL || pouch == NULL) {
        return;
    }
    from = &card->saves[portGameplus("new_game_plus_from") - 1];
    if (from->data.flags & (CARD_SAVE_FLAG_EMPTY | CARD_SAVE_FLAG_CORRUPT)) {
        printf("[gameplus] new game+: file %d is empty\n", portGameplus("new_game_plus_from"));
        return;
    }
    old = &from->data.pouch;
    pouch->level = old->level;
    pouch->baseMaxHP = old->baseMaxHP;
    pouch->baseMaxFP = old->baseMaxFP;
    pouch->maximumBP = old->maximumBP;
    pouch->starPoints = old->starPoints;
    /* (a file played with higher stat caps: the new file's caps are this setting's) */
    pouch->baseMaxHP = (s16)(pouch->baseMaxHP > portStatCap(PORT_STATCAP_HP) ? portStatCap(PORT_STATCAP_HP) : pouch->baseMaxHP);
    pouch->baseMaxFP = (s16)(pouch->baseMaxFP > portStatCap(PORT_STATCAP_FP) ? portStatCap(PORT_STATCAP_FP) : pouch->baseMaxFP);
    pouch->maximumBP = (s16)(pouch->maximumBP > portStatCap(PORT_STATCAP_BP) ? portStatCap(PORT_STATCAP_BP) : pouch->maximumBP);
    if (mode >= 2) {
        memcpy(pouch->badges, old->badges, sizeof(pouch->badges));
    }
    if (mode >= 3) {
        for (i = 1; i < 0xD8; i++) {
            const int f = GSWF_TATTLE_BASE + i;
            if (from->data.global.gswf[f / 32] & (1u << (f % 32))) {
                swSet(f);
            }
        }
    }
    pouchReviseMarioParam();
    pouch->currentHP = pouch->maximumHP;
    pouch->currentFP = pouch->maximumFP;
    printf("[gameplus] new game+: level %d from file %d\n", pouch->level, portGameplus("new_game_plus_from"));
    fflush(stdout);
}

/* --- Pit of 100 Trials --- */

int portEvtPitFloorCoins(struct EventEntry* event, int isFirstCall) {
    const int floor = evtGetValue(event, GSW(GSW_JON_FLOOR)); /* 0-based: 9, 19 ... are the rest floors */
    (void)isFirstCall;
    if (floor % 10 != 9) {
        portRuleTrace("pit_plus", portGameplus("pit_plus"), "floor %d cleared: %d coins", floor + 1,
                      portGameplus("pit_plus") ? floor / 10 + 1 : 0);
    }
    if (portGameplus("pit_plus") && floor % 10 != 9) {
        pouchAddCoin(floor / 10 + 1);
    }
    return EVT_RETURN_DONE;
}

int portEvtPitMover(struct EventEntry* event, int isFirstCall) {
    (void)isFirstCall;
    if (evtGetValue(event, GSW(GSW_JON_DEEPEST_FLOOR)) >= 50) {
        portRuleTrace("pit_plus", portGameplus("pit_plus"), "floor %d, floor 50 cleared before: the Mover %s",
                      (int)evtGetValue(event, GSW(GSW_JON_FLOOR)) + 1, portGameplus("pit_plus") ? "comes" : "by chance");
    }
    if (portGameplus("pit_plus") && evtGetValue(event, GSW(GSW_JON_DEEPEST_FLOOR)) >= 50) {
        evtSetValue(event, event->args[0], 0);
    }
    {
        /* tests: no Mover while $TTYD_MODERUN_PITCOOP runs the Pit (port/include/port/moderun.h) */
        const char* t = getenv("TTYD_MODERUN_PITCOOP");
        if (t != NULL && atoi(t) > 0) {
            evtSetValue(event, event->args[0], 1000);
        }
    }
    return EVT_RETURN_DONE;
}

/* --- Tattle without a turn --- */

/* One enemy kind's tattle per pick, like the game's own Tattle: each pick reads the kind after the one read last
   (in the field's order, wrapping), so twin kinds (the Armored Harriers' two Iron Clefts open their tattles with the
   same line) don't read back to back as if the tattle played twice. */
static s32 sTattleLastKind = -1; /* the kind read by the last pick */
static s32 sTattlePending;       /* a pick waiting for its one tattle */

/* the living enemies already tattled, one entry per kind in the field's order; returns how many */
static s32 tattleKinds(BattleUnit** out) {
    BattleWork* wp = _battleWorkPointer;
    s32 i, j, n = 0;
    if (wp == NULL) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* unit = wp->units[i];
        if (unit == NULL || unit->alliance != 1 || unit->currentHp <= 0 ||
            !battleGetUnitMonosiriPtr(unit->currentKind)->tattleBtlTag || !battleCheckUnitMonosiriFlag(unit)) {
            continue;
        }
        for (j = 0; j < n; j++) {
            if (out[j]->currentKind == unit->currentKind) {
                break;
            }
        }
        if (j == n) {
            out[n++] = unit;
        }
    }
    return n;
}

int portTattleFreeAvailable(void) {
    BattleUnit* kinds[BATTLE_UNIT_MAX];
    if (pouchGetPtr()->partyData[1].flags & POUCH_PARTY_FLAG_JOINED) {
        portRuleTrace("free_tattle", portGameplus("free_tattle"), "Mario's menu: %s",
                      portGameplus("free_tattle") ? "a free Tattle offered" : "no free Tattle");
    }
    if (!portGameplus("free_tattle") || !(pouchGetPtr()->partyData[1].flags & POUCH_PARTY_FLAG_JOINED)) {
        return 0;
    }
    return tattleKinds(kinds) > 0;
}

void portTattleFreeBegin(void) {
    sTattlePending = 1;
    printf("[gameplus] free tattle: picked\n");
}

int portEvtTattleFree(struct EventEntry* event, int isFirstCall) {
    BattleWork* wp = _battleWorkPointer;
    (void)isFirstCall;
    evtSetValue(event, event->args[0], wp != NULL && wp->commandMenu.disableReason == PORT_OPERATION_TATTLE);
    return EVT_RETURN_DONE;
}

int portEvtTattleNext(struct EventEntry* event, int isFirstCall) {
    BattleUnit* kinds[BATTLE_UNIT_MAX];
    BattleUnit* unit = NULL;
    s32 n, i;
    (void)isFirstCall;
    if (sTattlePending) {
        sTattlePending = 0;
        n = tattleKinds(kinds);
        if (n > 0) {
            for (i = 0; i < n; i++) {
                if (kinds[i]->currentKind == sTattleLastKind) {
                    break;
                }
            }
            i = i < n ? (i + 1) % n : 0; /* the kind after the last one read; the first if it's gone */
            unit = kinds[i];
            sTattleLastKind = unit->currentKind;
            printf("[gameplus] free tattle: kind %d ('%s') read, %d of %d kinds\n", (int)unit->currentKind,
                   battleGetUnitMonosiriPtr(unit->currentKind)->tattleBtlTag, (int)i + 1, (int)n);
        }
    }
    evtSetValue(event, event->args[0],
                unit != NULL ? (EvtWord)battleGetUnitMonosiriPtr(unit->currentKind)->tattleBtlTag : 0);
    return EVT_RETURN_DONE;
}
