/* The Start menu's setup page (port/include/port/presets.h): the Presets row (Settings, Adventure, Style and hero)
 * opens it over the tab. The same three steps as the launcher's setup page, in the game's own tiles:
 *
 *     Presets                                         Now: Classic+, Original
 *     Quick picks  [Story] [Party] [Randomizer] [Speedrun] [Everything]
 *     1. Base      [Classic]              [Classic+]
 *     2. Rules     [Original] [Remake] [Story] [Challenge]
 *     3. Packs     [x Tick all (Paper Cut)]
 *                  [x Paper Mario 64] [ Super Paper Mario] [ Sticker Star]
 *                  ...three across...
 *                  [Undo]                     [What differs]
 *
 * Every pick applies at once, like any other setting (0.7.0): a quick pick puts its whole setup in place; a base,
 * rules or pack changes only the settings that differ between the page's setup and the new one, so a setting changed
 * on its own stays (Custom). Undo puts back every setting the page can touch as it was when the page opened; it is
 * grey until something changed. {B} goes back, keeping what was picked.
 *
 * A pack partly on (some of its settings, not all: PM64's partners carried over from 0.6.0) shows the mixed mark, a
 * filled square, until ticked or unticked here; its help says how much is on. Classic+ and the rules say the same in
 * their help. While Custom, the title says what the settings are near and what is partly on, and What differs lists
 * the settings away from it.
 *
 * It opens filled in from the settings now (the setup they match, or the nearest one: Custom). A pack for a game that
 * isn't linked is grey and says to link it first. The title line says the setup in place (or Custom); the help box
 * has the tile's one line. A setting that applies from the next start (Explorer's chalk outline) says so in the help,
 * as on its own row.
 *
 * The stick or the D-pad move (up and down to the next row's nearest tile), {A} picks, {B} goes back. A tap or a
 * click on a tile is its {A}. Large text: the rows that don't fit the panel scroll with the cursor. */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/button_markup.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/presets.h"
#include "port/restart.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>
#include "port/settings.h" /* portSettingsSaveSoon */

#define PANEL_X (-270.0f)
#define PANEL_TOP 144.0f
#define PANEL_W 540.0f
#define PANEL_H 270.0f
#define GROW portUiPageGrow()
#define LABEL_W 92.0f                      /* the step's name at the row's left */
#define GRID_X (PANEL_X + 12.0f + LABEL_W) /* the tiles' left */
#define GRID_W (PANEL_W - 24.0f - LABEL_W)
#define GRID_TOP (PANEL_TOP - 30.0f)
#define ROW_H (28.0f * GROW)
#define ROWS_SHOWN ((int)((PANEL_H - 36.0f) / ROW_H + 0.001f))

static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};
static const GXColor kHeading = {0x5A, 0x46, 0x9C, 0xFF};

/* the page's tiles, in reading order */
enum { T_QUICK, T_BASE, T_RULES, T_ALL, T_PACK, T_UNDO, T_AWAY };
typedef struct Tile {
    int kind, index; /* its kind, and which (quick pick, base, rules, pack) */
    int row, col, cols;
} Tile;
#define MAX_TILES (PORT_SETUP_QUICK + PORT_SETUP_BASES + PORT_SETUP_RULES + 1 + PORT_SETUP_PACKS + 2)
static Tile sTiles[MAX_TILES];
static int sCount, sRows;

static int sAt;           /* the tile the cursor is on */
static PortSetup sChosen; /* the page's setup: what is ticked and picked (in place: each pick applies at once) */
static const char* sSaid; /* an answer for the help box (English), until the cursor moves */
static char sHelp[512];
static int sTopRow; /* the first row in view (Large text) */
static unsigned sTouched; /* the packs ticked or unticked since the page opened (one partly on shows the mixed mark
                           * until then) */

static void addRow(int kind, int n, int cols, int* row) {
    int i;
    for (i = 0; i < n && sCount < MAX_TILES; i++) {
        Tile* t = &sTiles[sCount++];
        t->kind = kind;
        t->index = kind == T_PACK ? portSetupPackAt(i) : i;
        t->row = *row + i / cols;
        t->col = i % cols;
        t->cols = cols;
    }
    *row += (n + cols - 1) / cols;
}

static void layout(void) {
    int row = 0;
    sCount = 0;
    addRow(T_QUICK, PORT_SETUP_QUICK, PORT_SETUP_QUICK, &row);
    addRow(T_BASE, PORT_SETUP_BASES, PORT_SETUP_BASES, &row);
    addRow(T_RULES, PORT_SETUP_RULES, PORT_SETUP_RULES, &row);
    /* Tick all the packs' first tile, the packs after it three across: with the tenth pack (Luigi's partners) a row
       of its own for Tick all made the page nine rows, one more than the panel shows at 100 %, and Use this setup
       was out of sight below the packs (playtest 3: the pack ticked, then B, and nothing was put in place) */
    {
        int i;
        for (i = 0; i <= PORT_SETUP_PACKS && sCount < MAX_TILES; i++) {
            Tile* t = &sTiles[sCount++];
            t->kind = i == 0 ? T_ALL : T_PACK;
            t->index = i == 0 ? 0 : portSetupPackAt(i - 1);
            t->row = row + i / 3;
            t->col = i % 3;
            t->cols = 3;
        }
        row += (PORT_SETUP_PACKS + 1 + 2) / 3;
    }
    addRow(T_UNDO, 2, 2, &row);
    sTiles[sCount - 1].kind = T_AWAY; /* (beside Undo: what differs, while Custom) */
    sRows = row;
}

static void tileRect(const Tile* t, f32* x, f32* top, f32* w) {
    const f32 cw = GRID_W / (f32)t->cols;
    *x = GRID_X + cw * (f32)t->col;
    *w = cw;
    *top = GRID_TOP - (f32)(t->row - sTopRow) * ROW_H;
}

static int tileShown(const Tile* t) {
    return t->row >= sTopRow && t->row < sTopRow + ROWS_SHOWN;
}

static void rowInView(void) {
    const int row = sTiles[sAt].row;
    if (row < sTopRow) {
        sTopRow = row;
    } else if (row >= sTopRow + ROWS_SHOWN) {
        sTopRow = row - ROWS_SHOWN + 1;
    }
    if (sTopRow > sRows - ROWS_SHOWN) {
        sTopRow = sRows - ROWS_SHOWN;
    }
    if (sTopRow < 0) {
        sTopRow = 0;
    }
}

static int packOn(int p) {
    return portSetupPackAvailable(p) && (sChosen.packs & (1u << p)) != 0;
}

static int allOn(void) {
    const unsigned all = portSetupTickAll();
    return all != 0 && (sChosen.packs & all) == all;
}

/* a tile is chosen now (framed in gold; a pack's box ticked) */
static int tileOn(const Tile* t) {
    switch (t->kind) {
        case T_QUICK:
            return portSetupQuickOf(&sChosen) == t->index;
        case T_BASE:
            return sChosen.base == t->index;
        case T_RULES:
            return sChosen.rules == t->index;
        case T_ALL:
            return allOn();
        case T_PACK:
            return packOn(t->index);
        default:
            return 0;
    }
}

static int tileCan(const Tile* t) {
    if (portSetupWhyNot() != NULL) {
        return 0;
    }
    if (t->kind == T_PACK) {
        return portSetupPackAvailable(t->index);
    }
    if (t->kind == T_UNDO) {
        return portSetupChanged(PORT_SETUP_PAGE_START_MENU) > 0;
    }
    if (t->kind == T_AWAY) {
        PortSetup now;
        return portSetupNow(&now) != 0;
    }
    return 1;
}

/* a pack partly on and not ticked or unticked on the page yet: its box has the mixed mark */
static int packMixed(int p) {
    int total = 0;
    return !packOn(p) && (sTouched & (1u << p)) == 0 && portSetupPartly(2, p, &total) > 0;
}

static const char* tileName(const Tile* t) {
    switch (t->kind) {
        case T_QUICK:
            return portSetupQuickName(t->index);
        case T_BASE:
            return portSetupBaseName(t->index);
        case T_RULES:
            return portSetupRulesName(t->index);
        case T_ALL:
            return "Tick all (Paper Cut)";
        case T_PACK:
            return portSetupPackName(t->index);
        case T_AWAY:
            return "What differs";
        default:
            return "Undo";
    }
}

static const char* tileLine(const Tile* t) {
    switch (t->kind) {
        case T_QUICK:
            return "Fills in all three steps. Change any after.";
        case T_BASE:
            return portSetupBaseLine(t->index);
        case T_RULES:
            return portSetupRulesLine(t->index);
        case T_ALL:
            return "Every pack of things to play that you can tick now. Accessible and the Speedrun timer are yours "
                   "to tick.";
        case T_PACK:
            return portSetupPackLine(t->index);
        case T_AWAY:
            return "Your settings match this setup.";
        default:
            return tileCan(t) ? "Puts back the settings you had when you opened this page." : "Nothing to undo yet.";
    }
}

/* text at (x, y) no wider than w: scaled down from s to fit */
static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("setup-page", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c,
               "%s", t);
    portButtonsGameTextScale(textWas);
}

/* a tile's {A}: the pick in place at once */
static void press(const Tile* t) {
    const char* why = portSetupWhyNot();
    PortSetup to = sChosen;
    if (why != NULL) {
        psndSFXOn((const char*)0x20013);
        sSaid = why;
        return;
    }
    switch (t->kind) {
        case T_QUICK:
            to = portSetupQuick(t->index);
            break;
        case T_BASE:
            to.base = t->index;
            break;
        case T_RULES:
            to.rules = t->index;
            break;
        case T_ALL: {
            const unsigned all = portSetupTickAll();
            to.packs = allOn() ? (to.packs & ~all) : (to.packs | all);
            break;
        }
        case T_PACK:
            if (!portSetupPackAvailable(t->index)) {
                psndSFXOn((const char*)0x20013);
                sSaid = portSetupPackLine(t->index);
                return;
            }
            to.packs ^= 1u << t->index;
            sTouched |= 1u << t->index;
            break;
        case T_AWAY: /* (the help box lists them already) */
            if (!tileCan(t)) {
                psndSFXOn((const char*)0x20013);
            }
            return;
        default: /* Undo */
            if (!tileCan(t)) {
                psndSFXOn((const char*)0x20013);
                sSaid = "Nothing to undo yet.";
                printf("[setup] page: Undo is grey: nothing changed\n");
                fflush(stdout);
                return;
            }
            portSetupUndo(PORT_SETUP_PAGE_START_MENU);
            (void)portSetupNow(&sChosen);
            sTouched = 0;
            sSaid = "Done: your settings are as they were.";
            psndSFXOn((const char*)0x20012);
            printf("[setup] page: Undo\n");
            fflush(stdout);
            return;
    }
    if (t->kind == T_QUICK) {
        sSaid = portSetupUse(&to);
        sTouched = 0;
    } else {
        sSaid = portSetupPick(&sChosen, &to);
    }
    sChosen = to;
    psndSFXOn((const char*)0x20012);
    printf("[setup] page: %s %s\n", tileName(t), tileOn(t) ? "on" : "off");
    fflush(stdout);
}

/* the mouse and touch: the tile under the pointer selected; a click on the selected one is its {A} */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int k;
    if (kind == 0) {
        return 0;
    }
    for (k = 0; k < sCount; k++) {
        f32 x, top, w;
        if (!tileShown(&sTiles[k])) {
            continue;
        }
        tileRect(&sTiles[k], &x, &top, &w);
        if (gx >= x && gx < x + w - 4.0f && gy <= top && gy > top - ROW_H + 3.0f) {
            if (k == sAt) {
                return kind == 1;
            }
            sAt = k;
            sSaid = NULL;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

static void pageOpen(int arg) {
    int k;
    (void)arg;
    layout();
    (void)portSetupNow(&sChosen);
    sAt = 0;
    for (k = 0; k < sCount; k++) {
        if (sTiles[k].kind == T_BASE && sTiles[k].index == sChosen.base) {
            sAt = k; /* (on the base in place) */
        }
    }
    sSaid = NULL;
    sTopRow = 0;
    sTouched = 0;
    portSetupMark(PORT_SETUP_PAGE_START_MENU);
    rowInView();
    printf("[setup] page opened\n");
    fflush(stdout);
}

/* up or down: the next row's tile nearest across */
static int nextRow(int dir) {
    const Tile* t = &sTiles[sAt];
    const f32 mid = ((f32)t->col + 0.5f) / (f32)t->cols;
    const int row = (t->row + dir + sRows) % sRows;
    int best = sAt, k;
    f32 bestD = 2.0f;
    for (k = 0; k < sCount; k++) {
        if (sTiles[k].row == row) {
            const f32 m = ((f32)sTiles[k].col + 0.5f) / (f32)sTiles[k].cols;
            const f32 d = m > mid ? m - mid : mid - m;
            if (d < bestD) {
                bestD = d;
                best = k;
            }
        }
    }
    return best;
}

static int pageMain(WindowWork* wp) {
    const int was = sAt;
    const int click = pointer();
    if (wp->buttonTrg & PAD_BUTTON_B) { /* (back, keeping what was picked: it is in place already) */
        psndSFXOn((const char*)0x20013);
        printf("[setup] page closed: %d settings changed here\n", portSetupChanged(PORT_SETUP_PAGE_START_MENU));
        fflush(stdout);
        portSettingsSaveSoon(); /* (settings.txt looked at the next frame: a phone may close the app any moment) */
        return -1;
    }
    if (click || (wp->buttonTrg & PAD_BUTTON_A)) {
        press(&sTiles[sAt]);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const Tile* t = &sTiles[sAt];
        const int right = (wp->dirRep & DEMO_STICK_RIGHT) != 0;
        int cols = 0, j;
        for (j = 0; j < sCount; j++) { /* (the tiles in its row: the packs' last row is short) */
            cols += sTiles[j].row == t->row;
        }
        const int col = (t->col + (right ? 1 : cols - 1)) % cols;
        int k;
        for (k = 0; k < sCount; k++) {
            if (sTiles[k].row == t->row && sTiles[k].col == col) {
                sAt = k;
                break;
            }
        }
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sAt = nextRow((wp->dirRep & DEMO_STICK_UP) ? -1 : 1);
    }
    if (sAt != was) {
        psndSFXOn((const char*)0x20005);
        sSaid = NULL;
        printf("[setup] page cursor: %s\n", tileName(&sTiles[sAt])); /* (tests: the steps to a tile, checked) */
        fflush(stdout);
    }
    rowInView();
    {
        f32 x, top, w;
        tileRect(&sTiles[sAt], &x, &top, &w);
        wp->helpTgtX = x - 4.0f;
        wp->helpTgtY = top - ROW_H / 2.0f + 10.0f;
    }
    return 0;
}

/* a setting the page put in place that applies from the next start: as its own row says (pause_settings_aurora.c) */
static const char* restartLine(void) {
    if (!portSetupRestartWanted()) {
        return "";
    }
    return portTrGame(portRestartSupported() ? "Applies after Restart now." : "Applies when the app reopens.");
}

static const char* pageHelp(void) {
    char both[640];
    const Tile* t = &sTiles[sAt];
    const char* restart = restartLine();
    if (sSaid != NULL) {
        snprintf(both, sizeof(both), "%s%s%s", portTrGame(sSaid), restart[0] != '\0' ? " " : "", restart);
        portPauseWrap(both, sHelp, sizeof(sHelp));
        return sHelp;
    }
    if (t->kind == T_AWAY && tileCan(t)) {
        /* Custom: how many settings differ from the setup nearest, and which (each now, and the setup's) */
        PortSetup now;
        const int differ = portSetupNow(&now);
        char name[96], is[48], want[48], one[240];
        int i, len;
        /* (short, so the list starts on the help box's first page; the title names the setup) */
        if (differ == 1) {
            len = snprintf(both, sizeof(both), "%s", portTrGame("1 setting differs:"));
        } else {
            len = snprintf(both, sizeof(both), portTrGame("%d settings differ:"), differ);
        }
        for (i = 0; i < 4 && portSetupAway(i, name, sizeof(name), is, sizeof(is), want, sizeof(want), 2); i++) {
            snprintf(one, sizeof(one), portTrGame("%s: %s (this setup: %s)"), name, is, want);
            len += snprintf(both + len, len < (int)sizeof(both) ? sizeof(both) - (size_t)len : 0, " %s.", one);
            if (len >= (int)sizeof(both)) {
                break;
            }
        }
        if (i == 4 && differ > 4 && len < (int)sizeof(both)) {
            snprintf(both + len, sizeof(both) - (size_t)len, " %s", portTrGame("And more: the full list is in Settings > Presets."));
        }
        portPauseWrap(both, sHelp, sizeof(sHelp));
        return sHelp;
    }
    {
        /* a choice partly on: how much, and that picking it turns all of it on */
        char part[200] = "";
        const int kind = t->kind == T_BASE ? 0 : t->kind == T_RULES ? 1 : t->kind == T_PACK ? 2 : -1;
        int total = 0;
        const int on = kind >= 0 ? portSetupPartly(kind, t->index, &total) : 0;
        if (on > 0) {
            char how[120];
            if (kind == 2) {
                snprintf(how, sizeof(how), portTrGame("Some of this pack is on: %d of %d."), on, total);
            } else {
                snprintf(how, sizeof(how), portTrGame("%s is partly on: %d of %d."), portTrGame(tileName(t)), on, total);
            }
            if (tileOn(t)) {
                snprintf(part, sizeof(part), "%s ", how);
            } else {
                snprintf(part, sizeof(part), "%s %s ", how,
                         portTrGame(kind == 2 ? "Tick it to turn all of it on." : "Pick it to turn all of it on."));
            }
        }
        snprintf(both, sizeof(both), "%s%s %s%s%s", part, portTrGame(tileLine(t)), restart, restart[0] != '\0' ? " " : "",
                 portTrGame(t->kind == T_UNDO ? (tileCan(t) ? "{A}: undo. {B}: back." : "{B}: back.")
                                              : "{A}: choose. {B}: back."));
    }
    portPauseWrap(both, sHelp, sizeof(sHelp));
    return sHelp;
}

/* a pack's box: ticked, not, or partly on (mixed: a filled square in the empty box) */
static void box(f32 x, f32 top, f32 size, int on, int can, int mixed) {
    portUiFlat(x, top, size, size, can ? 0x3B2A6BFFu : 0x909090FFu, 3.0f);
    portUiFlat(x + 2.0f, top - 2.0f, size - 4.0f, size - 4.0f, on ? 0x6A55B8FFu : 0xFFFBEFFFu, 2.0f);
    if (on) {
        portUiFlat(x + 5.0f, top - 5.0f, size - 10.0f, size - 10.0f, 0xFFF6DCFFu, 1.0f);
    } else if (mixed) {
        portUiFlat(x + 4.0f, top - 4.0f, size - 8.0f, size - 8.0f, 0x6A55B8FFu, 1.0f);
    }
}

static void pageDisp(WindowWork* wp, float x, float y) {
    PortSetup now;
    const int differ = portSetupNow(&now);
    char line[200], summary[160];
    static const char* const kSteps[] = {"Quick picks", "1. Base", "2. Rules", "3. Packs"};
    int k;
    winKirinukiGX(wp, 0, x + PANEL_X, y + PANEL_TOP, PANEL_W, PANEL_H);
    text(x + PANEL_X + 20.0f, y + PANEL_TOP - 8.0f, 150.0f, portUiGameScale(0.72f, 0.92f), kHeading,
         portTrGame("Presets"), 0);
    /* the title line: what is in place (Custom: what it is near, and what is only partly on, "Custom: Classic+,
     * Original, Paper Mario 64 (partly)") */
    {
        if (differ == 0) {
            portSetupSummary(&now, summary, sizeof(summary), 2);
            snprintf(line, sizeof(line), portTrGame("Now: %s"), summary);
        } else {
            portSetupCustomSummary(summary, sizeof(summary), 2);
            snprintf(line, sizeof(line), portTrGame("Custom: %s"), summary);
        }
    }
    text(x + PANEL_X + PANEL_W - 18.0f, y + PANEL_TOP - 11.0f, 340.0f, portUiGameScale(0.58f, 0.76f), kHeading, line,
         1);
    for (k = 0; k < sCount; k++) {
        const Tile* t = &sTiles[k];
        const int here = k == sAt, on = tileOn(t), can = tileCan(t);
        const int step = t->col != 0 ? -1
                         : t->kind == T_QUICK ? 0
                         : t->kind == T_BASE  ? 1
                         : t->kind == T_RULES ? 2
                         : t->kind == T_ALL   ? 3
                                              : -1;
        f32 tx, top, w;
        if (!tileShown(t)) {
            continue;
        }
        tileRect(t, &tx, &top, &w);
        tx += x;
        top += y;
        if (step >= 0) { /* the step's name at the row's left */
            text(x + PANEL_X + 16.0f, top - 4.0f * GROW, LABEL_W - 10.0f, 0.52f * GROW, kHeading, portTrGame(kSteps[step]),
                 0);
        }
        if (on && t->kind != T_PACK && t->kind != T_ALL) { /* chosen: a gold frame */
            portUiFlat(tx + 1.0f, top + 1.0f, w - 4.0f, ROW_H - 1.0f, 0xD8A020FFu, 8.0f);
        }
        portUiKey(tx + 3.0f, top - 1.0f, w - 8.0f, ROW_H - 5.0f, here, 0xFF);
        if (t->kind == T_PACK || t->kind == T_ALL) {
            const f32 bs = 14.0f * GROW;
            box(tx + 9.0f, top - (ROW_H - 5.0f - bs) / 2.0f - 1.0f, bs, on, can,
                t->kind == T_PACK && can && packMixed(t->index));
            text(tx + 15.0f + bs, top - 3.0f * GROW, w - 26.0f - bs, 0.54f * GROW, can ? kBlack : kGrey,
                 portTrGame(tileName(t)), 0);
        } else {
            /* the name in the tile's middle */
            const char* name = portTrGame(tileName(t));
            const f32 s = 0.56f * GROW, fw = (f32)FontGetMessageWidth(name) * s, room = w - 20.0f;
            text(tx + 4.0f + (w - 8.0f - (fw < room ? fw : room)) / 2.0f, top - 3.0f * GROW, room, s,
                 can ? kBlack : kGrey, name, 0);
        }
    }
}

static const PortPausePage kPresetsPage = {pageOpen, pageMain, pageDisp, pageHelp};

void portPresetsPageOpen(void) {
    portPauseOpenPage(&kPresetsPage, 0);
}
