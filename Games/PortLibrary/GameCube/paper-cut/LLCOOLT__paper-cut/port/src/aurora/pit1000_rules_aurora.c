/* The Pit of 1000's depth and rules (docs/PIT_OF_1000.md): how much stronger its enemies are past the Pit of 100
 * Trials' ceiling, the rule layer each hundredth floor adds, and the card that shows a new one.
 *
 * Every rule is one of the game's or Paper Cut's own, applied in memory for the run only (never the settings):
 *   - the challenge rules (port/src/common/challenge_pc.c) through portChallengeOverride: no items in battle,
 *     Superguards only, no guarding, harder attack commands;
 *   - the mode scaling (portDifficultyOverride, as the endless Glitz Pit's): double damage, double HP;
 *   - starting statuses at a battle's first act, as Master Quest's "start=" gives them (master_quest_aurora.c):
 *     enemies charged, hardened (defense up) or fast, Mario and his partner poisoned.
 * The card is drawn in the game's window and font, over the floor's room before its battle, and goes on with A (a
 * controller or the keyboard), a click or a tap; the floor's script waits for it with the field's controls off. */
#include "pit1000_internal.h"
#include "port/button_markup.h"
#include "port/gameplus.h"
#include "port/text_scale.h"
#include "port/hook_list.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle.h"
#include "battle/battle_status_effect.h"
#include "battle/battle_unit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/windowdrv.h"
#include "manager/fontmgr.h"
#include "system.h"

#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>

/* gameplus_pc.c: a mode's own enemy scaling, in memory only (0, 0: the player's difficulty) */
void portDifficultyOverride(int hpPercent, int attackPercent);

/* --- the rules, in the order they join (floor 100 the first, 1000 the tenth) --- */

enum {
    RULE_CHARGED,       /* every enemy starts charged */
    RULE_NO_ITEMS,      /* challenge_no_battle_items */
    RULE_POISON,        /* Mario and the partner start poisoned */
    RULE_DOUBLE_DAMAGE, /* the enemies' attack x2 */
    RULE_HARDENED,      /* every enemy starts with its defense up */
    RULE_SUPERGUARD,    /* challenge_guard 1 */
    RULE_COMMANDS,      /* challenge_commands 1 */
    RULE_DOUBLE_HP,     /* the enemies' HP x2 */
    RULE_NO_GUARD,      /* challenge_guard 2 */
    RULE_FAST,          /* every enemy starts fast */
};

static const struct {
    const char* name;
    const char* about;
} kRules[PIT1000_RULES] = {
    {"Charged enemies", "Every enemy starts each battle charged: its first attack hits 2 harder."},
    {"No battle items", "The Items command can't be chosen in a battle."},
    {"Poisoned field", "Mario and his partner start each battle poisoned: 1 damage a turn for 3 turns."},
    {"Double damage", "The enemies' attacks do twice the damage."},
    {"Hardened enemies", "Every enemy starts each battle with 1 more defense."},
    {"Superguard or nothing", "A Guard does nothing: only a Superguard stops a hit."},
    {"Tight attack commands", "Attack commands' timing as with two Unsimplifiers."},
    {"Double enemy HP", "Every enemy has twice its HP."},
    {"No guarding", "Neither a Guard nor a Superguard stops a hit."},
    {"Fast enemies", "Every enemy acts twice in its first turn."},
};

int portPit1000RulesAt(int floor) {
    const int n = floor / 100;
    return n < 0 ? 0 : n > PIT1000_RULES ? PIT1000_RULES : n;
}

const char* portPit1000RuleName(int i) {
    return i >= 0 && i < PIT1000_RULES ? kRules[i].name : "";
}

const char* portPit1000RuleAbout(int i) {
    return i >= 0 && i < PIT1000_RULES ? kRules[i].about : "";
}

/* --- the depth --- */

/* Floors 1-99 are the Pit's own (0, 0: the player's difficulty, as the Pit of 100 Trials). From floor 100 on, each
 * ten floors past it add a tenth to the enemies' HP and a twentieth to their attack (floor 1000: 10x and 5.5x), up to
 * the stat caps' ceilings as level sync's (Original 4x and 2.5x, Doubled 8x and 4x, Up to 999 none: a Mario that
 * keeps growing meets enemies that do). A set from an earlier chapter is raised to the depth too: 40% more HP and 30%
 * more attack for each chapter before the Pit's deepest sets (chapter 9), so a Goomba past floor 100 is no pushover.
 * The rules double either after that. */
void pit1000ScaleFor(int floor, int chapter, int* hpPercent, int* attackPercent) {
    const int rules = portPit1000RulesAt(floor);
    const int scale = portStatCapScale();
    const int c = chapter < 0 ? 0 : chapter > 9 ? 9 : chapter;
    const int d = (floor - 100) / 10;
    int hp, attack;
    if (floor < 100) {
        *hpPercent = *attackPercent = 0;
        return;
    }
    hp = 100 + 10 * d;
    attack = 100 + 5 * d;
    if (scale > 0) {
        hp = hp > 400 * scale ? 400 * scale : hp;
        attack = attack > 100 + 150 * scale ? 100 + 150 * scale : attack;
    }
    hp = hp * (100 + 40 * (9 - c)) / 100;
    attack = attack * (100 + 30 * (9 - c)) / 100;
    if (rules > RULE_DOUBLE_HP) {
        hp *= 2;
    }
    if (rules > RULE_DOUBLE_DAMAGE) {
        attack *= 2;
    }
    *hpPercent = hp;
    *attackPercent = attack;
}

void pit1000RulesApply(int floor, int chapter) {
    const int n = portPit1000RulesAt(floor);
    int hp = 0, attack = 0;
    pit1000ScaleFor(floor, chapter, &hp, &attack);
    portDifficultyOverride(hp, attack);
    portChallengeOverride("challenge_no_battle_items", n > RULE_NO_ITEMS ? 1 : -1);
    portChallengeOverride("challenge_guard", n > RULE_NO_GUARD ? 2 : n > RULE_SUPERGUARD ? 1 : -1);
    portChallengeOverride("challenge_commands", n > RULE_COMMANDS ? 1 : -1);
}

void pit1000RulesClear(void) {
    portDifficultyOverride(0, 0);
    portChallengeOverride("challenge_no_battle_items", -1);
    portChallengeOverride("challenge_guard", -1);
    portChallengeOverride("challenge_commands", -1);
}

/* --- the starting statuses --- */

static int sArmed; /* the floor's battle is starting: its statuses at its first act */

void pit1000RulesArm(void) {
    sArmed = portPit1000Active() && portPit1000RulesAt(portPit1000Floor()) > 0;
}

static int marioSide(const BattleUnit* unit) {
    return unit->alliance == 0 && (unit->currentKind == UNIT_MARIO ||
                                   (unit->currentKind >= TYPE_PARTNER_MIN && unit->currentKind < TYPE_PARTNER_MAX));
}

/* btlseqFirstAct(wp), before, once a fight: the rules' statuses */
static int firstActPre(BattleWork** wpp) {
    BattleWork* wp = *wpp;
    int n, i, enemies = 0, ours = 0;
    if (!sArmed || wp == NULL) {
        return 0;
    }
    sArmed = 0;
    if (!portPit1000Active()) {
        return 0;
    }
    n = portPit1000RulesAt(portPit1000Floor());
    for (i = 0; i < BATTLE_UNIT_MAX; i++) {
        BattleUnit* unit = wp->units[i];
        if (unit == NULL) {
            continue;
        }
        if (unit->alliance == 1) {
            if (n > RULE_CHARGED) {
                BtlUnit_SetStatus(unit, STATUS_CHARGE, 1, 2);
            }
            if (n > RULE_HARDENED) {
                BtlUnit_SetStatus(unit, STATUS_DEFENSE_UP, 9, 1);
            }
            if (n > RULE_FAST) {
                BtlUnit_SetStatus(unit, STATUS_FAST, 1, 0);
            }
            enemies++;
        } else if (marioSide(unit) && n > RULE_POISON) {
            BtlUnit_SetStatus(unit, STATUS_POISON, 3, 1);
            ours++;
        }
    }
    printf("[pit1000] floor %d: %d rules at the battle's start (%d enemies, %d of Mario's side)\n", portPit1000Floor(),
           n, enemies, ours);
    fflush(stdout);
    return 0;
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

void pit1000RulesInit(void) {
    portModHostAddHook(0, kSlot_btlseqFirstAct, (void*)firstActPre);
}

/* --- the card --- */

#define CARD_W 520.0f
#define CARD_Y0 170.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: every line and step of the card, and its height,
   grow by K, to 1.26, where ten rules' card still ends on the screen) */
#define K portUiGameScaleK(0.65f, 0.82f)

static int sUp, sFloor, sFrames;
static int sAutoClose = -2; /* tests: $TTYD_PIT1000_CARD frames before the card goes on by itself (-1 never) */
static float sCardH = 300.0f; /* as last drawn (the pointer's hit test) */
static PortUiOpen sCardUi;    /* the window opening and closing as the game's, its contents with it (port/ui_kit.h) */

int pit1000CardOpen(int floor) {
    const int n = portPit1000RulesAt(floor);
    if (floor % 100 != 0 || n < 1) {
        return 0;
    }
    sUp = 1;
    sFloor = floor;
    sFrames = 0;
    printf("[pit1000] floor %d: a new rule: %s (%d in play)\n", floor, kRules[n - 1].name, n);
    fflush(stdout);
    return 1;
}

int pit1000CardUp(void) {
    return sUp;
}

void pit1000CardClose(void) {
    sUp = 0;
}

static u8 sCardA = 0xFF; /* (the card's contents' alpha: they fade in and out with its window) */

/* The card as the kit's other cards (the device check's, the results'): the game's menu window with "Floor N" on its
 * blue title tab, every line centred, the new rule's line wrapped at a readable size, the rules in play as one
 * centred list under their heading, and a key with the confirm button's picture to go on. */
#define TEXT_W (CARD_W - 48.0f)
#define S_LEAD (0.75f * K)
#define S_NAME (0.95f * K)
#define S_ABOUT (0.75f * K)
#define S_HEAD (0.7f * K)
#define S_LIST (0.7f * K)
#define KEY_H (30.0f * K)
#define S_KEY (0.75f * K)

/* the rules in play joined into one line for the list (game encoding) */
static void rulesList(int n, char* out, size_t size) {
    size_t len = 0;
    int i;
    out[0] = '\0';
    for (i = 0; i < n && len + 1 < size; i++) {
        const int w = snprintf(out + len, size - len, "%s%s", i > 0 ? ", " : "", portTrGame(kRules[i].name));
        if (w < 0) {
            break;
        }
        len += (size_t)w;
    }
}

static float cardHeight(const char* about, const char* list) {
    const int aboutLines = portUiTextLines(S_ABOUT, TEXT_W, about);
    const int listLines = portUiTextLines(S_LIST, TEXT_W, list);
    return 30.0f * K + 26.0f * K + 32.0f * K + (float)(aboutLines < 1 ? 1 : aboutLines) * 24.0f * S_ABOUT + 14.0f * K +
           24.0f * K + (float)(listLines < 1 ? 1 : listLines) * 24.0f * S_LIST + 16.0f * K + KEY_H + 18.0f * K;
}

static void cardDisp(CameraId cam, void* param) {
    const int n = portPit1000RulesAt(sFloor);
    const float x0 = -CARD_W / 2, y0 = CARD_Y0;
    char title[64], lead[96], name[96], about[256], head[96], list[512], key[64];
    float h, y, a, tw, kw;
    unsigned char ab;
    /* the game's font takes random numbers per letter: the random state as it was (as the draft's) */
    const u32 seed = portRandState();
    (void)cam;
    (void)param;
    /* (each text copied: the translations' buffers are reused) */
    snprintf(title, sizeof(title), portTrGame("Floor %d"), sFloor);
    snprintf(lead, sizeof(lead), "%s", portTrGame("A new rule joins the Pit:"));
    snprintf(name, sizeof(name), "%s", portTrGame(kRules[n - 1].name));
    snprintf(about, sizeof(about), "%s", portTrGame(kRules[n - 1].about));
    snprintf(head, sizeof(head), portTrGame("Rules in play: %d of %d"), n, PIT1000_RULES);
    rulesList(n, list, sizeof(list));
    snprintf(key, sizeof(key), "%s", portTrGame("{A} Go on"));
    h = cardHeight(about, list);
    if (sUp) {
        sCardH = h;
    }
    sCardUi.sound = 1;
    /* (closed: the card fades out where it stood with its floor's rules on it) */
    a = portUiDialogFade(&sCardUi, sUp, x0, y0, CARD_W, h, 0);
    sCardA = (u8)(255.0f * a);
    if (sCardA == 0) {
        portRandSetState(seed);
        return;
    }
    ab = sCardA;
    tw = portUiTextWidth(title, 0.8f) + 48.0f;
    tw = tw < 140.0f ? 140.0f : tw > CARD_W - 80.0f ? CARD_W - 80.0f : tw;
    portUiTitleTab(0.0f, y0 + 14.0f, tw, title, ab);
    y = y0 - 30.0f * K;
    portUiText(0.0f, y, S_LEAD, portUiFade(PORT_UI_HEAD, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, TEXT_W, lead);
    y -= 26.0f * K;
    portUiText(0.0f, y, S_NAME, portUiFade(PORT_UI_RED, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, TEXT_W, name);
    y -= 32.0f * K;
    y -= (float)portUiText(0.0f, y, S_ABOUT, portUiFade(PORT_UI_INK, a), PORT_UI_CENTRE, TEXT_W, about) * 24.0f *
         S_ABOUT;
    y -= 14.0f * K;
    portUiText(0.0f, y, S_HEAD, portUiFade(PORT_UI_HEAD, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, TEXT_W, head);
    y -= 24.0f * K;
    portUiText(0.0f, y, S_LIST, portUiFade(PORT_UI_INK, a), PORT_UI_CENTRE, TEXT_W, list);
    /* the key: {A} Go on (a click or a tap on the card goes on too) */
    {
        const float textWas = portButtonsGameTextScale(S_KEY), iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
        kw = portUiTextWidth(key, S_KEY) + 32.0f;
        portUiKey(-kw * 0.5f, y0 - h + 18.0f * K + KEY_H, kw, KEY_H, 1, ab);
        portUiText(0.0f, y0 - h + 18.0f * K + KEY_H - (KEY_H - 24.0f * S_KEY) * 0.5f, S_KEY,
                   portUiFade(PORT_UI_INK, a), PORT_UI_CENTRE, 0.0f, key);
        portButtonsGameIconScale(iconWas);
        portButtonsGameTextScale(textWas);
    }
    portRandSetState(seed);
}

void pit1000CardFrame(void) {
    u32 trg;
    float gx, gy;
    if (!sUp) {
        if (sCardUi.live || sCardUi.closing) {
            dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL); /* (closing: its rules fade out with it) */
        }
        return;
    }
    if (sAutoClose == -2) {
        const char* e = getenv("TTYD_PIT1000_CARD");
        sAutoClose = e != NULL && *e ? atoi(e) : -1;
    }
    sFrames++;
    if (sAutoClose >= 0 && sFrames >= sAutoClose) {
        sUp = 0;
        printf("[pit1000] floor %d: the card closed (test)\n", sFloor);
        fflush(stdout);
        dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL); /* (its close starts this frame: no gap for the kit) */
        return;
    }
    if (sFrames > 20) { /* (a press still held from before isn't taken) */
        trg = portMenuButtons(0, keyGetButtonTrg(0)); /* (the controller's own confirm: menu_buttons.h) */
        /* the mouse's click or a finger's tap on the card (none in a replay: a pointer isn't recorded) */
        if ((trg & (PAD_BUTTON_A | PAD_BUTTON_B)) ||
            (!portReplayActive() && portMenuPoint(&gx, &gy) == 1 && gy <= CARD_Y0 && gy >= CARD_Y0 - sCardH &&
             gx >= -CARD_W / 2 && gx <= CARD_W / 2)) {
            portUiSfx(PORT_UI_SFX_OK);
            sUp = 0;
            printf("[pit1000] floor %d: the card closed\n", sFloor);
            fflush(stdout);
            dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL); /* (its close starts this frame: no gap for the kit) */
            return;
        }
    }
    dispEntry(CAMERA_2D, 900.0f, 1, cardDisp, NULL);
}
