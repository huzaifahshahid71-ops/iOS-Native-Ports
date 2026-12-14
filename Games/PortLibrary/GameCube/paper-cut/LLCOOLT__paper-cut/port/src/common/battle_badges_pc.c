/* Badges in battle (port/include/port/battle_aids.h): Tactics' Badges, the list of the badges worn with what each
 * does, and on "Change them" every badge Mario has, put on or taken off as on the Start menu; leaving with a change
 * made uses the turn. Plain C, every build: the list is the kit's window (port/include/port/ui_kit.h) over the
 * battle, read by the battle's own buttons (the stick or the D-pad, A, B), the mouse and a finger. */
#include "port/battle_aids.h"
#include "port/discover.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/rules.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versus.h"
#include "battle/battle.h"
#include "battle/battle_pad.h"
#include "battle/battle_unit.h"
#include "data/item_data.h"
#include "driver/dispdrv.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "icon_ids.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include <dolphin/pad.h>
#include <dolphin/vi.h>

#include <stdio.h>
#include <string.h>

/* the window's layout (2D units, y up): its title tab under all the status bar's rows (Star Power's too: the tab
   stood across its gauge); head, rows, what the cursor's badge does, the buttons' line, Done. Its width keeps inside
   the screen's safe area, and the box of what the badge does grows to hold the text whole (the Start menu's long
   descriptions, other languages' longer words), the foot moving down with it */
#define ROWS 4           /* rows shown at once */
#define ROW_H 28.0f
#define WIN_W_MAX 470.0f
static float sWinW = WIN_W_MAX;  /* (each draw: the safe area's width less a margin, at most WIN_W_MAX) */
static float sWinTop = 112.0f;   /* (each draw: under the status bar's rows, portUiTopClear) */
static float sDescH = 40.0f;     /* (each draw: the description's lines) */
static float sDescScale = 0.6f;
#define WIN_W sWinW
#define WIN_TOP sWinTop
#define LIST_TOP (WIN_TOP - 50.0f) /* the first row's top */
#define DESC_TOP (LIST_TOP - ROW_H * ROWS - 6.0f)
#define DESC_H sDescH
#define DESC_PAD 6.0f /* (the text's room inside the description's box, top and bottom) */
#define HINT_TOP (DESC_TOP - DESC_H - 6.0f)
#define FOOT_H (6.0f + 22.0f + 26.0f + 12.0f) /* under the description: the gap, the hint's line, Done, the margin */
#define WIN_H (50.0f + ROW_H * ROWS + 6.0f + DESC_H + FOOT_H)
#define OPEN_WAIT_FRAMES 3 /* (the press that opened it isn't taken as the list's) */

static struct {
    int up;         /* the list is up */
    int change;     /* every badge listed, A puts on and takes off */
    int rows[MAX_BADGES]; /* the badge list's slots (pouch->badges), worn first */
    int count;
    int cursor;
    int top;        /* the first row shown */
    s16 worn[MAX_BADGES]; /* pouch->equippedBadges as it opened */
    unsigned frames;
    unsigned cantAt; /* a press refused (not enough BP): the BP line flashes */
    PortUiOpen ui;
} s;

/* "Badges in battle": 0 off, 1 see them (the default), 2 change them */
static int mode(void) {
    int* v = portSettingsDeclare("battle_badges", 1, 0, 2);
    return v != NULL ? *v : 0;
}

/* a battle of the story's own where the list may be up (no tutorial's lesson keeps its own menu) */
static int battleOk(void) {
    BattleWork* wp = _battleWorkPointer;
    return gp != NULL && gp->inBattle && wp != NULL && seqGetSeq() == SEQ_BATTLE && !portVersusOn() &&
           !(wp->flags & (BATTLE_FLAG_LECTURE_LOCK_ALL | BATTLE_FLAG_LECTURE_JUMP | BATTLE_FLAG_LECTURE_HAMMER |
                          BATTLE_FLAG_LECTURE_SPECIAL | BATTLE_FLAG_LECTURE_MENU | BATTLE_FLAG_LECTURE_STEP2));
}

/* changing is offered now: the setting, Mario's own turn, the game here alone (not online: the room plays the host's
   badges) */
static int changeOk(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* actor = wp != NULL ? BattleGetUnitPtr(wp, wp->activeUnitId) : NULL;
    return mode() >= 2 && battleOk() && !portStateSyncOn() && actor != NULL && actor->currentKind == UNIT_MARIO;
}

/* Tactics extras: Badges, Battle log and The crowd in Tactics at all (each its own setting besides) */
int portTacticsExtrasOn(void) {
    int* v = portSettingsDeclare("tactics_extras", 1, 0, 1);
    const int on = v == NULL || *v != 0;
    portRuleTrace("tactics_extras", on, on ? "Tactics lists Paper Cut's entries (Badges, Battle log, The crowd)"
                                           : "Tactics lists the game's own entries only");
    return on;
}

int portBattleBadgesOffered(void) {
    const int m = portTacticsExtrasOn() ? mode() : 0;
    portRuleTrace("battle_badges", m != 0, m == 0 ? "no Badges in Tactics" : m == 1 ? "Tactics lists Badges (see them)"
                                                                                   : "Tactics lists Badges (change them)");
    if (m == 0 || !battleOk() || pouchGetPtr() == NULL) {
        return 0;
    }
    portDiscoverReady("battle_badges");
    return 1;
}

int portBattleBadgesUp(void) {
    return s.up;
}

/* the order the Start menu's list keeps (its type order), worn ones first */
static int rowBefore(int a, int b) {
    PouchData* p = pouchGetPtr();
    const int wa = p->equippedBadges[a] != 0, wb = p->equippedBadges[b] != 0;
    const int ta = itemDataTable[p->badges[a]].type_sort_order, tb = itemDataTable[p->badges[b]].type_sort_order;
    if (wa != wb) {
        return wa > wb;
    }
    if (ta != tb) {
        return ta < tb;
    }
    return a < b;
}

void portBattleBadgesOpen(void) {
    PouchData* p = pouchGetPtr();
    int i, j;
    if (p == NULL) {
        return;
    }
    s.change = changeOk();
    s.count = 0;
    for (i = 0; i < MAX_BADGES; i++) {
        if (p->badges[i] != ITEM_NULL && (s.change || p->equippedBadges[i] != ITEM_NULL)) {
            s.rows[s.count++] = i;
        }
    }
    for (i = 1; i < s.count; i++) { /* (an insertion sort: two hundred at most) */
        const int v = s.rows[i];
        for (j = i; j > 0 && rowBefore(v, s.rows[j - 1]); j--) {
            s.rows[j] = s.rows[j - 1];
        }
        s.rows[j] = v;
    }
    memcpy(s.worn, p->equippedBadges, sizeof(s.worn));
    s.cursor = 0;
    s.top = 0;
    s.frames = 0;
    s.cantAt = 0;
    s.up = 1;
    s.ui.sound = 1;
    portUiOpenStart(&s.ui, 1);
    printf("[badges] open: %d %s, %s\n", s.count, s.change ? "badges Mario has" : "badges worn",
           s.change ? "change them" : "see them");
    printf("[badges] BP left: %d of %d\n", (int)p->availableBP, (int)p->maximumBP);
    fflush(stdout);
    portDiscoverUsed("battle_badges");
}

static int changedSinceOpen(void) {
    PouchData* p = pouchGetPtr();
    return p != NULL && memcmp(s.worn, p->equippedBadges, sizeof(s.worn)) != 0;
}

/* the change made: Mario's (and the system's) and the partner's counts again from the pouch, as the battle's start
   gives them. HP and FP never rise for it (HP Plus put on raises the most, not HP); taken off, they come down to the
   new most. */
static void applyToBattle(void) {
    BattleWork* wp = _battleWorkPointer;
    BattleUnit* mario = BattleGetMarioPtr(wp);
    BattleUnit* party = BattleGetPartyPtr(wp);
    BattleUnit* sys = BattleGetSystemPtr(wp);
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    if (sys != NULL) {
        BtlUnit_EquipItem(sys, EQUIP_MARIO | EQUIP_RESET, ITEM_NULL);
    }
    if (mario != NULL) {
        const s16 hp = mario->currentHp, fp = mario->currentFp;
        BtlUnit_EquipItem(mario, EQUIP_MARIO | EQUIP_RESET, ITEM_NULL); /* (its BtlUnit_ReviseHpFp: the new most) */
        mario->currentHp = hp < mario->maxHp ? hp : mario->maxHp;
        mario->currentFp = fp < mario->maxFp ? fp : mario->maxFp;
        BtlUnit_CheckPinchStatus(mario, FALSE);
        printf("[badges] Mario: HP %d/%d, FP %d/%d\n", mario->currentHp, mario->maxHp, mario->currentFp, mario->maxFp);
    }
    if (party != NULL) {
        const s16 hp = party->currentHp; /* (BtlUnit_ReviseHpFp reads a partner's HP from the pouch: kept here) */
        BtlUnit_EquipItem(party, EQUIP_PARTNER | EQUIP_RESET, ITEM_NULL);
        party->currentHp = hp < party->maxHp ? hp : party->maxHp;
        BtlUnit_CheckPinchStatus(party, FALSE);
        printf("[badges] partner: HP %d/%d\n", party->currentHp, party->maxHp);
    }
    fflush(stdout);
}

/* a put on or a take off on the cursor's row */
static void toggle(void) {
    PouchData* p = pouchGetPtr();
    const int slot = s.rows[s.cursor];
    const int id = p->badges[slot];
    const char* name = itemDataTable[id].name != NULL ? itemDataTable[id].name : "?";
    if (p->equippedBadges[slot] != ITEM_NULL) {
        pouchUnEquipBadgeIndex(slot);
        pouchReviseMarioParam();
        portUiSfx(PORT_UI_SFX_OK);
        printf("[badges] take off: %s (BP %d/%d)\n", name, p->availableBP, p->maximumBP);
    } else if (itemDataTable[id].bp_cost > p->availableBP || !pouchEquipBadgeIndex(slot)) {
        portUiSfx(PORT_UI_SFX_CANT);
        s.cantAt = VIGetRetraceCount() | 1u;
        printf("[badges] can't wear: %s (BP %d, costs %d)\n", name, p->availableBP, itemDataTable[id].bp_cost);
    } else {
        pouchReviseMarioParam();
        portUiSfx(PORT_UI_SFX_OK);
        printf("[badges] wear: %s (BP %d/%d)\n", name, p->availableBP, p->maximumBP);
    }
    fflush(stdout);
}

static void moveTo(int row) {
    if (row < 0 || row >= s.count || row == s.cursor) {
        return;
    }
    s.cursor = row;
    if (s.cursor < s.top) {
        s.top = s.cursor;
    } else if (s.cursor >= s.top + ROWS) {
        s.top = s.cursor - ROWS + 1;
    }
    portUiSfx(PORT_UI_SFX_MOVE);
}

/* the stick or the D-pad (the battle menus' both: battle_seq_command.c btlMenuDir) */
static int dir(s32 stick, int repeat) {
    const s32 dpad = ((stick & BTL_PAD_STICK_UP) ? PAD_BUTTON_UP : 0) | ((stick & BTL_PAD_STICK_DOWN) ? PAD_BUTTON_DOWN : 0) |
                     ((stick & BTL_PAD_STICK_LEFT) ? PAD_BUTTON_LEFT : 0) |
                     ((stick & BTL_PAD_STICK_RIGHT) ? PAD_BUTTON_RIGHT : 0);
    return repeat ? (BattlePadCheckRepeat(stick) || BattlePadCheckRepeat(dpad))
                  : (BattlePadCheckTrigger(stick) || BattlePadCheckTrigger(dpad));
}

/* the window's left and the keys' boxes along its foot (2D units, y up): Done, and the page arrows */
static float winLeft(void) {
    return -WIN_W * 0.5f;
}
#define KEY_W 120.0f
#define KEY_H 26.0f
#define KEY_Y (HINT_TOP - 22.0f) /* the foot's key's top (Done) */
#define ARROW_W 44.0f

static int inBox(float gx, float gy, float x, float y, float w, float h) {
    return gx >= x && gx <= x + w && gy <= y && gy >= y - h;
}

static void closeList(int changed) {
    s.up = 0;
    portUiSfx(PORT_UI_SFX_CLOSE);
    printf("[badges] close: %s\n", changed ? "a change made, the turn used" : "nothing changed");
    fflush(stdout);
}

int portBattleBadgesMain(void) {
    float rowY[ROWS];
    float gx = 0.0f, gy = 0.0f;
    int point = 0, confirm = 0, i, n, picked;
    if (!s.up) {
        return 1;
    }
    s.frames++;
    if (s.frames <= OPEN_WAIT_FRAMES) {
        return 0;
    }
    /* the mouse and a finger (none in a replay: a pointer isn't recorded) */
    if (!portReplayActive()) {
        point = portMenuPoint(&gx, &gy);
        n = s.count - s.top < ROWS ? s.count - s.top : ROWS;
        for (i = 0; i < n; i++) {
            rowY[i] = LIST_TOP - ROW_H * ((float)i + 0.5f);
        }
        if (n > 0) {
            picked = portMenuPickRow(n, rowY, winLeft() + 8.0f, winLeft() + WIN_W - ARROW_W - 8.0f, LIST_TOP - ROW_H * n,
                                     LIST_TOP, s.cursor - s.top, &confirm, "badges");
            if (picked >= 0 && s.top + picked != s.cursor) {
                moveTo(s.top + picked);
            }
            if (confirm && s.change) {
                toggle();
            }
        }
        if (point == 1) {
            const float ax = winLeft() + WIN_W - ARROW_W - 4.0f;
            if (inBox(gx, gy, -KEY_W * 0.5f, KEY_Y, KEY_W, KEY_H)) { /* Done */
                const int changed = s.change && changedSinceOpen();
                if (changed) {
                    applyToBattle();
                }
                closeList(changed);
                return changed ? 2 : 1;
            }
            if (inBox(gx, gy, ax, LIST_TOP, ARROW_W, ROW_H * 2.0f) && s.top > 0) { /* a page up */
                s.top = s.top > ROWS ? s.top - ROWS : 0;
                s.cursor = s.top;
                portUiSfx(PORT_UI_SFX_MOVE);
            } else if (inBox(gx, gy, ax, LIST_TOP - ROW_H * (ROWS - 2), ARROW_W, ROW_H * 2.0f) &&
                       s.top + ROWS < s.count) { /* a page down */
                s.top += ROWS;
                if (s.top > s.count - ROWS) {
                    s.top = s.count - ROWS;
                }
                s.cursor = s.top;
                portUiSfx(PORT_UI_SFX_MOVE);
            }
        }
    }
    if (dir(BTL_PAD_STICK_DOWN, 1)) {
        if (s.cursor < s.count - 1) {
            moveTo(s.cursor + 1);
        } else if (dir(BTL_PAD_STICK_DOWN, 0)) {
            moveTo(0);
        }
    } else if (dir(BTL_PAD_STICK_UP, 1)) {
        if (s.cursor > 0) {
            moveTo(s.cursor - 1);
        } else if (dir(BTL_PAD_STICK_UP, 0)) {
            moveTo(s.count - 1);
        }
    } else if (dir(BTL_PAD_STICK_RIGHT, 1)) { /* a page on (a finger's swipe too: portMenuSwipe) */
        moveTo(s.cursor + ROWS < s.count ? s.cursor + ROWS : s.count - 1);
    } else if (dir(BTL_PAD_STICK_LEFT, 1)) {
        moveTo(s.cursor - ROWS > 0 ? s.cursor - ROWS : 0);
    }
    if (BattlePadCheckTrigger(PAD_BUTTON_A) && s.count > 0) {
        if (s.change) {
            toggle();
        } else {
            portUiSfx(PORT_UI_SFX_CANT); /* (see them: nothing to choose) */
        }
    } else if (BattlePadCheckTrigger(PAD_BUTTON_B)) {
        const int changed = s.change && changedSinceOpen();
        if (changed) {
            applyToBattle();
        }
        closeList(changed);
        return changed ? 2 : 1;
    }
    return 0;
}

/* --- the window -------------------------------------------------------------------------------------------- */

static float sAlpha;

static unsigned fade(unsigned rgba) {
    return portUiFade(rgba, sAlpha);
}

/* what the cursor's badge does, the Start menu's words for it (its short line when it has none), its line breaks
   (made for the Start menu's narrow box) taken out so it fills this box's width */
static const char* descText(PouchData* p) {
    static char sText[512];
    const char* tag;
    const char* q;
    size_t n = 0;
    int id;
    if (p == NULL || s.count <= 0) {
        return NULL;
    }
    id = p->badges[s.rows[s.cursor]];
    tag = itemDataTable[id].menu_description != NULL ? itemDataTable[id].menu_description : itemDataTable[id].description;
    if (tag == NULL || (q = msgSearch(tag)) == NULL) {
        return NULL;
    }
    for (; *q != '\0' && n + 1 < sizeof(sText); q++) {
        const char c = *q == '\n' ? ' ' : *q;
        if (c == ' ' && (n == 0 || sText[n - 1] == ' ')) {
            continue; /* (a break after a space, or a space after a break: one space) */
        }
        sText[n++] = c;
    }
    sText[n] = '\0';
    return sText;
}

/* the description's box sized to its text: the text's lines at 0.6, at the smallest text's 0.5 when that would push
   the window's foot past the screen's safe bottom; the box never less than two lines' room */
static void descLayout(PouchData* p) {
    const char* text = descText(p);
    const float width = WIN_W - 56.0f;
    const float fixed = 50.0f + ROW_H * ROWS + 6.0f + FOOT_H;
    const float room = WIN_TOP - fixed - (portUiSafeBottom() + 8.0f); /* (the most the box may take) */
    float scale = 0.6f, h;
    int lines = text != NULL ? portUiTextLines(scale, width, text) : 1;
    h = 24.0f * scale * (float)lines + 2.0f * DESC_PAD;
    if (h > room && text != NULL) {
        scale = PORT_UI_TEXT_MIN;
        lines = portUiTextLines(scale, width, text);
        h = 24.0f * scale * (float)lines + 2.0f * DESC_PAD;
    }
    if (h < 40.0f) {
        h = 40.0f;
    }
    sDescScale = scale;
    sDescH = h < room || room < 40.0f ? h : room;
}

static void listDisp(CameraId camId, void* param) {
    PouchData* p = pouchGetPtr();
    const float x0 = winLeft();
    const u32 seed = portRandState(); /* (the font's random numbers kept, as the pop-ups do) */
    char line[160];
    float a;
    int i;
    (void)camId;
    (void)param;
    {
        const float clear = portUiTopClear(8.0f) - 16.0f; /* (the tab stands 14 over the window) */
        const float wide = 2.0f * portUiSafeHalfWidth() - 16.0f;
        sWinTop = clear < 112.0f ? clear : 112.0f;
        sWinW = wide < WIN_W_MAX ? wide : WIN_W_MAX;
    }
    descLayout(p);
    a = portUiDialogFade(&s.ui, s.up, x0, WIN_TOP, WIN_W, WIN_H, 0x60);
    sAlpha = a;
    if (a <= 0.0f || p == NULL) {
        portRandSetState(seed);
        return;
    }
    portUiTitleTab(0.0f, WIN_TOP + 14.0f, 180.0f, portUiGameText("Badges"), (unsigned char)(255.0f * a));
    /* the head: what the list holds, and BP (flashing red a moment after a badge that costs too much) */
    portUiText(x0 + 20.0f, WIN_TOP - 20.0f, 0.65f, fade(PORT_UI_HEAD), PORT_UI_LEFT | PORT_UI_SQUEEZE,
               WIN_W * 0.55f - 28.0f, portUiGameText(s.change ? "Every badge Mario has" : "The badges worn"));
    /* (never under 0 on screen: only a save or a test's badges worn past the most can leave it there) */
    snprintf(line, sizeof(line), "%s",
             portUiGameFormat("BP left: %d of %d", p->availableBP > 0 ? (int)p->availableBP : 0, (int)p->maximumBP));
    portUiText(x0 + WIN_W - 20.0f, WIN_TOP - 20.0f, 0.65f,
               fade(s.cantAt != 0 && VIGetRetraceCount() - s.cantAt < 40u ? PORT_UI_RED : PORT_UI_HEAD),
               PORT_UI_RIGHT | PORT_UI_SQUEEZE, WIN_W * 0.45f - 28.0f, line);
    if (s.count == 0) {
        portUiText(0.0f, LIST_TOP - 40.0f, 0.75f, fade(PORT_UI_DIM), PORT_UI_CENTRE, WIN_W - 40.0f,
                   portUiGameText(s.change ? "Mario has no badges yet." : "No badges are worn."));
    }
    for (i = 0; i < ROWS && s.top + i < s.count; i++) {
        const int slot = s.rows[s.top + i];
        const int id = p->badges[slot];
        const int worn = p->equippedBadges[slot] != ITEM_NULL;
        const float y = LIST_TOP - ROW_H * (float)i;
        const char* name = itemDataTable[id].name != NULL ? msgSearch(itemDataTable[id].name) : "";
        Vec at = {x0 + 52.0f, y - ROW_H * 0.5f - 10.0f, 0.0f}; /* (an icon draws up from its y: 32 * 0.62 high) */
        if (s.change && worn) { /* (worn: the row on the chosen cream, its BP in ink) */
            portUiFlat(x0 + 34.0f, y - 2.0f, WIN_W - ARROW_W - 48.0f, ROW_H - 4.0f, fade(0xFFF0C0FFu), 6.0f);
        }
        iconDispGxAlpha(&at, ICON_DISP_2D, itemDataTable[id].icon_id, (u8)(255.0f * a), 0.62f);
        /* (the name up to the "Worn" tag's place, the tag up to the BP's: none over another) */
        portUiText(x0 + 74.0f, y - 4.0f, 0.7f, fade(!s.change || worn ? PORT_UI_INK : PORT_UI_DIM),
                   PORT_UI_LEFT | PORT_UI_SQUEEZE, WIN_W - ARROW_W - 218.0f, name);
        if (s.change && worn) { /* (a "Worn" tag beside the BP, as plain to read as the cream) */
            const float tagX = x0 + WIN_W - ARROW_W - 136.0f;
            portUiFlat(tagX, y - 5.0f, 62.0f, ROW_H - 10.0f, fade(PORT_UI_BLUE), 6.0f);
            portUiText(tagX + 31.0f, y - 6.0f, 0.55f, fade(PORT_UI_WHITE), PORT_UI_CENTRE | PORT_UI_SQUEEZE, 56.0f,
                       portUiGameText("Worn"));
        }
        snprintf(line, sizeof(line), "%s", portUiGameFormat("%d BP", (int)itemDataTable[id].bp_cost));
        portUiText(x0 + WIN_W - ARROW_W - 20.0f, y - 4.0f, 0.65f, fade(!s.change || worn ? PORT_UI_INK : PORT_UI_DIM),
                   PORT_UI_RIGHT | PORT_UI_SQUEEZE, 50.0f, line);
        if (s.top + i == s.cursor) {
            portUiCursor(x0 + 34.0f, y - ROW_H * 0.5f - 16.0f); /* (the hand draws up from its y: 32 high) */
        }
    }
    /* the page arrows (the game's list arrows' places, a click or a tap pages) */
    if ((VIGetRetraceCount() & 31u) < 20u) { /* (blinking, as winmgr.c's lists' arrows) */
        if (s.top > 0) {
            Vec up = {x0 + WIN_W - ARROW_W * 0.5f - 4.0f, LIST_TOP - ROW_H * 0.6f, 0.0f};
            iconDispGxAlpha(&up, ICON_DISP_2D, ICON_1B5, (u8)(255.0f * a), 0.8f);
        }
        if (s.top + ROWS < s.count) {
            Vec down = {x0 + WIN_W - ARROW_W * 0.5f - 4.0f, LIST_TOP - ROW_H * ((float)ROWS - 0.4f), 0.0f};
            iconDispGxAlpha(&down, ICON_DISP_2D, ICON_1B6, (u8)(255.0f * a), 0.8f);
        }
    }
    /* what the cursor's badge does */
    if (s.count > 0) {
        const char* text = descText(p);
        portUiFlat(x0 + 16.0f, DESC_TOP, WIN_W - 32.0f, DESC_H, fade(0xF0F0F0FFu), 8.0f);
        if (text != NULL) {
            portUiText(x0 + 28.0f, DESC_TOP - DESC_PAD, sDescScale, fade(PORT_UI_INK), PORT_UI_LEFT, WIN_W - 56.0f,
                       text);
        }
    }
    /* the foot: the list's purpose or its A, and the way out on its key (a click or a tap), the game's B as its
       picture there (said once: never a "{B} Back" line over a "Back" key) */
    portUiText(0.0f, HINT_TOP, 0.6f, fade(PORT_UI_GOLD), PORT_UI_CENTRE | PORT_UI_SQUEEZE, WIN_W - 60.0f,
               portUiGameText(s.change ? "{A} Wear or take off. A change uses Mario's turn." : "What each badge does"));
    portUiKey(-KEY_W * 0.5f, KEY_Y, KEY_W, KEY_H, 0, (unsigned char)(255.0f * a));
    portUiText(0.0f, KEY_Y - 4.0f, 0.65f, fade(PORT_UI_INK), PORT_UI_CENTRE | PORT_UI_SQUEEZE, KEY_W - 12.0f,
               portUiGameText(s.change && changedSinceOpen() ? "{B} Done" : "{B} Back"));
    portRandSetState(seed);
}

/* each game frame: the window drawn (and its close, after) and its row read aloud */
static void badgesFrame(void) {
    static char sSaid[400];
    PouchData* p = pouchGetPtr();
    if (!s.up && !s.ui.live && !s.ui.closing) {
        sSaid[0] = 0;
        return;
    }
    if (s.up && (!battleOk() || !(_battleWorkPointer->commandMenu.flags & CMD_MENU_FLAG_OPERATION))) {
        s.up = 0; /* (the battle or its menu went: a retry, the fight's end) */
    }
    /* over the battle's whole HUD (a lower order draws later in the 2D camera's opaque modes): the units' status
       icons (901), the enemies' HP (902, 501), the menus and the status bar (500), the audience (499) */
    dispEntry(CAMERA_2D, PORT_BATTLE_WINDOW_ORDER, 1, listDisp, NULL);
    if (s.up && s.count > 0 && p != NULL) {
        const int id = p->badges[s.rows[s.cursor]];
        const char* tag = descText(p);
        char line[400];
        snprintf(line, sizeof(line), "%s, %d BP%s. %s", itemDataTable[id].name ? msgSearch(itemDataTable[id].name) : "",
                 (int)itemDataTable[id].bp_cost,
                 s.change && p->equippedBadges[s.rows[s.cursor]] != ITEM_NULL ? ", worn" : "",
                 tag != NULL ? tag : "");
        if (strcmp(line, sSaid) != 0) {
            snprintf(sSaid, sizeof(sSaid), "%s", line);
            portSpeechMenu(line);
        }
    }
}

void portBattleBadgesFrame(void) {
    badgesFrame();
}

int portBattleBadgesCanChange(void) {
    return changeOk();
}
