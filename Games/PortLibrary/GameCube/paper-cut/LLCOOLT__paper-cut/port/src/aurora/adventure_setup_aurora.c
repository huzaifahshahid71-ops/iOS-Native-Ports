/* Adventure setup (port/include/port/adventure_setup.h; the 0.6.0 settings plan section 3, step 1).
 *
 * The page a new file opens with, over the file select, in the game's own windows (port/include/port/ui_kit.h):
 *
 *     New adventure - File 3
 *     Style        [Classic] [Classic+] [Remake rules] [Custom...]
 *     Hero         [Mario] [Luigi] [Peach] [Bowser] [Brothers]
 *     Twists       [Randomizer...] [Archipelago...] [Hardcore] ...
 *     Difficulty   [Normal]
 *     This file: Luigi, Original                                [Begin]
 *     (the help of the tile under the cursor)
 *
 * Every tile is a Settings row of today, with today's key and scope. Nothing is kept here but the cursor:
 *   - a control tile is the row's own control, found as the Settings page lists it (portSettingsPlaceByLabel for
 *     where it is now, then that tab's rows by their English label) and changed with portPauseSettingsRowChange:
 *     the same locks and reasons, applied and saved;
 *   - a form tile (Hardcore, Daily seed) is a row of the feature's own Start menu form (port/pause_forms.h), read
 *     with its rows() and changed with its act();
 *   - a page tile ("...": Randomizer, Archipelago, Challenge rules, Custom) opens the full Settings page on its
 *     page of the Adventure tab (portSettingsOpenAt) and waits for it to close;
 *   - a Style tile is a setup's base and rules, the packs kept (port/include/port/presets.h: portPresetUse).
 * The tiles are read again every few frames and before every press, so a Style pick that rewrites many rules, or a
 * rule changed in Settings, shows at once. A tile whose row is not there now (its feature off) is left out; a
 * locked one is grey and says the Settings page's reason.
 *
 * Stick or D-pad: the cursor; {A}: the tile (a choice's next value; left and right on Difficulty); {B}: back to
 * the files, nothing asked. A click or a tap on a tile presses it. The page stands in the 4:3 middle and ends
 * above the touch controls' row; it never moves for them.
 *
 * Begin hands the file's record to the save files' side (portAdventureRecord: what the file's card
 * will show as chips) and let the file select start the file as before. When the randomizer's settings are not
 * the ones this run started with, it asks for Restart now first (port/include/port/restart.h), as Settings does.
 *
 * Draw-only as far as the game goes: its random numbers are put back after the font. */
#include "port/adventure_setup.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/presets.h"
#include "port/replay.h"
#include "port/restart.h"
#include "port/seals.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/tpl_pc.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "mario/mariost.h"
#include "sdk/texPalette.h"
#include "system.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/dvd.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portSettingsOpenAt(const char* tab); /* port/settings/settings_ui.cpp: the full page on a tab or "Tab/Page" */
int portSettingsIsOpen(void);             /* ... and whether it is up */
int portConsoleAccurateLockedValue(unsigned flags, const int* value); /* console_accurate.cpp */
const char* portConsoleAccurateWhy(const char* key, const int* value);

/* --- the tiles: each one's name here and the Settings row it is --------------------------------------------- */

enum { K_PRESET, K_CUSTOM, K_HERO, K_CONTROL, K_FORM, K_PAGE, K_DAILY, K_BEGIN };
enum { SEC_STYLE, SEC_HERO, SEC_TWISTS, SEC_DIFF, SEC_FOOT, SECS };

typedef struct Spec {
    int kind, sec;
    const char* name;    /* on the tile (English) */
    const char* tab;     /* the tab its feature names */
    const char* label;   /* its Settings row's English label (K_PRESET: the preset's name) */
    const char* formRow; /* the row of its Start menu form, by its English label (or NULL) */
    const char* page;    /* K_PAGE, K_CUSTOM: the full page's place */
    const char* chip;    /* its chip's name while it is on (NULL: no chip) */
} Spec;

static const Spec kSpecs[] = {
    {K_PRESET, SEC_STYLE, "Classic", NULL, "Classic", NULL, NULL, NULL},
    {K_PRESET, SEC_STYLE, "Classic+", NULL, "Classic+", NULL, NULL, NULL},
    {K_PRESET, SEC_STYLE, "Remake rules", NULL, "Remake rules", NULL, NULL, NULL},
    {K_CUSTOM, SEC_STYLE, "Custom...", NULL, NULL, NULL, "Adventure", NULL},
    {K_HERO, SEC_HERO, NULL, "Enhancements", "Play as", NULL, NULL, NULL}, /* (a tile for each pick offered now) */
    {K_CONTROL, SEC_HERO, "Brothers", "Multiplayer", "Brothers mode", NULL, NULL, NULL},
    {K_PAGE, SEC_TWISTS, "Randomizer...", "Randomizer", "Built-in randomizer", "Randomize from the next start",
     "Adventure/Randomizer", "Randomizer"},
    {K_PAGE, SEC_TWISTS, "Archipelago...", "Archipelago", "Archipelago", NULL, "Adventure/Randomizer", NULL},
    {K_FORM, SEC_TWISTS, "Hardcore", "Modes", "Hardcore", "Next new file: hardcore", NULL, "Hardcore"},
    {K_CONTROL, SEC_TWISTS, "New Game+", "Enhancements", "New Game+", NULL, NULL, "New Game+"},
    {K_CONTROL, SEC_TWISTS, "Copy from", "Enhancements", "New Game+ from file", NULL, NULL, NULL},
    {K_CONTROL, SEC_TWISTS, "Start in Rogueport", "Enhancements", "Start in Rogueport", NULL, NULL, NULL},
    {K_CONTROL, SEC_TWISTS, "Mirror", "Gameplay", "Mirror mode", NULL, NULL, "Mirror"},
    {K_CONTROL, SEC_TWISTS, "Badge draft", "Adventure", "Badge draft", NULL, NULL, "Badge draft"},
    {K_CONTROL, SEC_TWISTS, "Director's Cut", "Modes", "Director's Cut", NULL, NULL, "Director's Cut"},
    {K_CONTROL, SEC_TWISTS, "Remix", "Modes", "Remix", NULL, NULL, "Remix"},
    {K_PAGE, SEC_TWISTS, "Challenge rules...", "Challenges", "Rule sets", NULL, "Adventure/Challenges",
     "Challenge rules"},
    {K_DAILY, SEC_TWISTS, "Daily seed", "Modes", "Daily seed", "Play today's seed", NULL, "Daily seed"},
    {K_CONTROL, SEC_DIFF, "Difficulty", "Gameplay", "Difficulty", NULL, NULL, NULL},
    {K_BEGIN, SEC_FOOT, "Begin", NULL, NULL, NULL, NULL, NULL},
};
#define SPECS ((int)(sizeof(kSpecs) / sizeof(kSpecs[0])))

/* the challenge rules' own rows (the Challenge rules tile says whether any is on) */
static const char* const kChallengeRows[] = {"One-hit KO", "Guarding", "Attack commands", "No items in battle"};

static const char kSectionName[SECS][16] = {"Style", "Hero", "Twists", "Difficulty", ""};

#define MAX_TILES 40
typedef struct Tile {
    const Spec* spec;
    char name[48];          /* on the tile, English (a hero's: the pick's name) */
    int pick;               /* K_HERO: the Play as value; K_PRESET: the preset */
    int hasC;               /* its Settings control (K_CONTROL, K_HERO) */
    PortSettingsControl c;
    const PortPauseForm* form; /* its form's row (K_FORM, K_DAILY) */
    int rowId;
    unsigned rowFlags;
    int back;               /* K_DAILY: the row is "Put my settings back" (today's seed is set) */
    char value[64];         /* its value, English ("On", "Hard"), "" for none */
    char more[16];          /* after its chip's name, as it is (the randomizer's seed) */
    int on;                 /* drawn chosen: the pick in place, a twist that is on */
    const char* why;        /* not NULL: locked, and why (English) */
    int experimental;
    int nextStart;          /* its change starts with the game's next start */
    const char* note;       /* its help (English) */
    int line;
    float x, y, w, h;       /* its box: left, top (y up), width, height */
} Tile;

/* --- the page's place (the 2D camera's units) --------------------------------------------------------------- */

/* One place for every screen, with touch controls or without: inside what a phone held sideways leaves clear of
 * them (measured on 2532x1170: the stick's gate reaches x -265 from y -15 down, Y's and A's cluster x 280 from
 * y -30 down, C and B x 157 and on from y -125 down, the bottom row y -162 down). */
#define WIN_W 508.0f
#define WIN_X (-WIN_W * 0.5f)
#define WIN_TOP 204.0f      /* (its title tab's top at 218) */
#define WIN_BOTTOM (-120.0f) /* (over C and B, and the row along the bottom) */
#define WIN_H (WIN_TOP - WIN_BOTTOM)
#define LABEL_X (WIN_X + 14.0f)
#define LABEL_W 84.0f
#define TILES_X (WIN_X + 104.0f)
#define TILES_W (WIN_W - 104.0f - 12.0f)
#define BEGIN_W 96.0f
#define TILE_GAP 6.0f
#define SEC_GAP 6.0f
#define TILES_TOP (WIN_TOP - 24.0f)
#define HELP_SCALE 0.5f
#define HELP_LINES 2
#define HELP_TOP (WIN_BOTTOM + 8.0f + 12.0f * HELP_LINES)
#define FOOT_H 30.0f
#define FOOT_TOP (HELP_TOP + 6.0f + FOOT_H)
#define TILES_BOTTOM (FOOT_TOP + 8.0f)
#define STEP_MAX 36.0f
#define CALM_PAD 8    /* frames before the buttons count (the A that opened it is let go) */
#define CALM_POINT 16 /* ... and a click or a tap */
#define REFRESH_EVERY 8

static struct {
    int up;
    int slot;
    int age;
    int cur;          /* the tile under the cursor */
    int calm;         /* frames left in which nothing is taken (back from Settings) */
    int inSettings;   /* the full Settings page was opened from a tile: waiting for it to close */
    int settingsSeen; /* ... and it was seen up */
    int settingsAge;
    int confirm;      /* the tile whose first A asked "again" (-1: none) */
    int restartAsk;   /* Begin's first A asked for Restart now */
    const char* say;  /* a reason or an answer (English), until the cursor moves */
    PortUiOpen ui;
} S;

static Tile sTiles[MAX_TILES];
static int sCount;
static int sLines;
static float sStep, sTileH;
static int sDirty = 1;
static u32 sClosedAt; /* the retrace B closed it at: its tiles fade out with its window for a few frames */
static int sClosing;

/* --- finding the rows --------------------------------------------------------------------------------------- */

static PortSettingsPageRow sPage[512];
static int sPageN;
static char sPageTab[48];
static int sPageStale = 1;

/* the Settings page's rows of a tab as it lists them now (kept for the tiles that share the tab) */
static int pageRows(const char* tab) {
    if (sPageStale || strcmp(sPageTab, tab) != 0) {
        snprintf(sPageTab, sizeof(sPageTab), "%s", tab);
        sPageN = portSettingsPageRows(tab, sPage, (int)(sizeof(sPage) / sizeof(sPage[0])));
        sPageStale = 0;
    }
    return sPageN;
}

/* The row labelled label, of the feature that names tab: 0 not there now (no such row, folded into another, its
 * feature or its mode off); else 1, and 2 more when it is a plain control (*out). *experimental: its E tag. */
static int findRow(const char* tab, const char* label, PortSettingsControl* out, int* experimental) {
    PortSettingsPlaceInfo p;
    int i, n;
    memset(&p, 0, sizeof(p));
    *experimental = 0;
    if (!portSettingsPlaceByLabel(tab, label, &p) || p.folded || p.tab == NULL || portSettingsPlaceHidden(&p)) {
        return 0;
    }
    *experimental = p.experimental;
    n = pageRows(p.tab);
    for (i = 0; i < n; i++) {
        const PortSettingsControl* c = &sPage[i].c;
        if (c->label == NULL || strcmp(c->label, label) != 0) {
            continue;
        }
        if (c->kind >= 0 && c->kind <= 2 && c->value != NULL) {
            *out = *c;
            *experimental = *experimental || c->experimental;
            return 3;
        }
    }
    return 1;
}

static const PortPauseForm* findForm(const char* section) {
    int i;
    for (i = 0; i < gPortPauseFormCount; i++) {
        const PortPauseForm* f = gPortPauseForms[i];
        if (f != NULL && f->section != NULL && f->rows != NULL && strcmp(f->section, section) == 0) {
            return f;
        }
    }
    return NULL;
}

/* a form's row by its English label, as the form lists it now */
static int formRow(const PortPauseForm* f, const char* label, PortPauseRow* out) {
    static PortPauseRow sRows[96];
    int i, n;
    if (f == NULL || label == NULL) {
        return 0;
    }
    n = f->rows(sRows, (int)(sizeof(sRows) / sizeof(sRows[0])));
    for (i = 0; i < n; i++) {
        if (sRows[i].label != NULL && !(sRows[i].flags & PORT_PAUSE_ROW_HEADING) && strcmp(sRows[i].label, label) == 0) {
            *out = sRows[i];
            return 1;
        }
    }
    return 0;
}

/* a form row's value in English ("On"), or as it is (a seed) */
static void rowValue(const PortPauseRow* r, char* out, size_t size) {
    snprintf(out, size, "%s", r->valueTr != NULL ? r->valueTr : r->value);
}

/* a control's value in English, as the Settings row shows it */
static void controlValue(const PortSettingsControl* c, char* out, size_t size) {
    out[0] = '\0';
    if (c->kind == 2) {
        snprintf(out, size, c->format != NULL ? c->format : "%d", *c->value);
    } else if (c->kind == 0 && (c->choices == NULL || c->count < 2)) {
        snprintf(out, size, "%s", *c->value ? "On" : "Off");
    } else {
        const int v = *c->value;
        snprintf(out, size, "%s", v >= 0 && v < c->count && c->choices != NULL && c->choices[v] != NULL ? c->choices[v] : "?");
    }
}

/* the value for the game's font: the choice's name translated, a number through its translated format */
static void controlValueGame(const PortSettingsControl* c, char* out, size_t size) {
    char* p;
    if (c->kind == 2) {
        snprintf(out, size, c->format != NULL ? portUiGameText(c->format) : "%d", *c->value);
    } else {
        char english[64];
        controlValue(c, english, sizeof(english));
        snprintf(out, size, "%s", portUiGameText(english));
    }
    for (p = out; *p != '\0'; p++) { /* ('<' starts a tag in the game's text) */
        *p = *p == '<' ? '(' : *p == '>' ? ')' : *p;
    }
}

static const char* lockedWhy(const PortSettingsControl* c) {
    if (portConsoleAccurateLockedValue(c->flags, c->value)) {
        const char* why = portConsoleAccurateWhy(NULL, c->value);
        return why != NULL ? why : "Console-accurate mode is on: rules that change play stay as the original's.";
    }
    return portSettingWhyLocked(c->value);
}

static int presetNamed(const char* name) {
    int i;
    for (i = 0; i < portPresetCount(); i++) {
        if (strcmp(portPresetName(i), name) == 0) {
            return i;
        }
    }
    return -1;
}

/* --- reading the tiles again -------------------------------------------------------------------------------- */

static Tile* addTile(const Spec* spec, const char* name) {
    Tile* t;
    if (sCount >= MAX_TILES) {
        return NULL;
    }
    t = &sTiles[sCount++];
    memset(t, 0, sizeof(*t));
    t->spec = spec;
    snprintf(t->name, sizeof(t->name), "%s", name != NULL ? name : "");
    return t;
}

static void refresh(void) {
    PortSettingsControl c, brothers;
    char keep[48];
    int i, experimental, found, hasBrothers, brothersOn, newGamePlusOn = 0;
    const int presetNow = portPresetNow(NULL, NULL);
    keep[0] = '\0';
    if (S.cur >= 0 && S.cur < sCount) {
        snprintf(keep, sizeof(keep), "%s", sTiles[S.cur].name); /* (the cursor stays on its tile by name) */
    }
    sPageStale = 1;
    sCount = 0;
    /* (Brothers mode first: with it on, no Play as pick is the one in place, and a pick turns it off) */
    hasBrothers = (findRow("Multiplayer", "Brothers mode", &brothers, &experimental) & 2) != 0;
    brothersOn = hasBrothers && *brothers.value != 0;
    for (i = 0; i < SPECS; i++) {
        const Spec* sp = &kSpecs[i];
        Tile* t;
        switch (sp->kind) {
            case K_PRESET: {
                const int p = presetNamed(sp->label);
                if (p < 0 || (t = addTile(sp, sp->name)) == NULL) {
                    break;
                }
                t->pick = p;
                t->on = presetNow == p;
                t->note = p == 0   ? portSetupBaseLine(PORT_SETUP_CLASSIC)
                          : p == 1 ? portSetupBaseLine(PORT_SETUP_CLASSIC_PLUS)
                                   : portSetupRulesLine(PORT_SETUP_REMAKE);
                t->why = portSetupWhyNot();
                break;
            }
            case K_CUSTOM:
                if ((t = addTile(sp, sp->name)) != NULL) {
                    t->on = presetNow < 0;
                    t->note = "Every rule on its own, in Settings. {B} there comes back here.";
                }
                break;
            case K_HERO: {
                int v;
                if (!(findRow(sp->tab, sp->label, &c, &experimental) & 2) || c.kind != 1 || c.choices == NULL) {
                    break;
                }
                for (v = 0; v < c.count; v++) {
                    if (c.choices[v] == NULL || portSettingChoiceOff(c.value, v) != NULL ||
                        (t = addTile(sp, c.choices[v])) == NULL) {
                        continue;
                    }
                    t->pick = v;
                    t->hasC = 1;
                    t->c = c;
                    t->on = !brothersOn && *c.value == v;
                    t->experimental = experimental;
                    t->note = c.note;
                    /* (Brothers mode's lock is not one here: a pick turns Brothers mode off first) */
                    t->why = brothersOn ? NULL : lockedWhy(&c);
                }
                break;
            }
            case K_CONTROL:
                found = findRow(sp->tab, sp->label, &c, &experimental);
                if (!(found & 2)) {
                    break;
                }
                if (strcmp(sp->label, "New Game+") == 0) {
                    newGamePlusOn = *c.value != 0;
                } else if (strcmp(sp->label, "New Game+ from file") == 0 && !newGamePlusOn) {
                    break; /* (which file it copies from: only with New Game+ on) */
                }
                if ((t = addTile(sp, sp->name)) == NULL) {
                    break;
                }
                t->hasC = 1;
                t->c = c;
                controlValue(&c, t->value, sizeof(t->value));
                t->on = sp->sec != SEC_DIFF && c.kind != 2 && *c.value != 0;
                t->experimental = experimental;
                t->nextStart = (c.flags & PORT_SETTING_NEXT_START) != 0;
                t->note = c.note;
                t->why = lockedWhy(&c);
                break;
            case K_FORM: {
                PortPauseRow r;
                const PortPauseForm* f = findForm(sp->label);
                if (!findRow(sp->tab, sp->label, &c, &experimental) || !formRow(f, sp->formRow, &r) ||
                    (t = addTile(sp, sp->name)) == NULL) {
                    break;
                }
                t->form = f;
                t->rowId = r.id;
                t->rowFlags = r.flags;
                rowValue(&r, t->value, sizeof(t->value));
                t->on = strcmp(t->value, "On") == 0;
                t->experimental = experimental;
                t->note = r.note;
                break;
            }
            case K_PAGE: {
                PortPauseRow r;
                const PortPauseForm* f = findForm(sp->label);
                if (!findRow(sp->tab, sp->label, &c, &experimental) || (t = addTile(sp, sp->name)) == NULL) {
                    break;
                }
                t->experimental = experimental;
                t->note = "Opens its page in Settings. {B} there comes back here.";
                if (sp->formRow != NULL && formRow(f, sp->formRow, &r)) {
                    rowValue(&r, t->value, sizeof(t->value));
                    t->on = strcmp(t->value, "On") == 0;
                    t->nextStart = 1; /* (the randomizer: "from the next start") */
                    if (t->on && formRow(f, "Seed", &r) && r.valueTr == NULL && r.value[0] != '\0') {
                        snprintf(t->more, sizeof(t->more), "%.6s", r.value); /* (its seed's start, on the chip) */
                    }
                } else if (strcmp(sp->label, "Rule sets") == 0) {
                    size_t k;
                    int rules = 0;
                    for (k = 0; k < sizeof(kChallengeRows) / sizeof(kChallengeRows[0]); k++) {
                        int e;
                        if ((findRow(sp->tab, kChallengeRows[k], &c, &e) & 2) && *c.value != 0) {
                            rules++;
                        }
                    }
                    snprintf(t->value, sizeof(t->value), "%s", rules > 0 ? "On" : "Off");
                    t->on = rules > 0;
                }
                break;
            }
            case K_DAILY: {
                PortPauseRow r;
                const PortPauseForm* f = findForm(sp->label);
                if (f == NULL || !findRow(sp->tab, sp->label, &c, &experimental)) {
                    break;
                }
                if (formRow(f, sp->formRow, &r)) {
                    const int set = r.valueTr != NULL && strcmp(r.valueTr, "Set") == 0;
                    PortPauseRow back;
                    if ((t = addTile(sp, sp->name)) == NULL) {
                        break;
                    }
                    t->form = f;
                    t->rowId = r.id;
                    t->rowFlags = r.flags;
                    t->on = set;
                    t->nextStart = 1;
                    snprintf(t->value, sizeof(t->value), "%s", set ? "On" : "Off");
                    t->note = "The day's seed and its two rules, the same for everyone. {A}: set it for this new file.";
                    if (set && formRow(f, "Put my settings back", &back)) {
                        t->back = 1; /* ({A} on it while set: the player's own settings back) */
                        t->rowId = back.id;
                        t->rowFlags = back.flags;
                        t->note = "Today's seed is set. {A}: put your own randomizer and challenge settings back.";
                    }
                } else if (formRow(f, "Today's seed", &r) && (r.flags & PORT_PAUSE_ROW_DIM)) {
                    if ((t = addTile(sp, sp->name)) == NULL) {
                        break;
                    }
                    t->why = r.note != NULL ? r.note : "Not on this version.";
                    t->note = t->why;
                }
                if (sCount > 0 && sTiles[sCount - 1].spec == sp) {
                    sTiles[sCount - 1].experimental = experimental;
                }
                break;
            }
            case K_BEGIN:
                if ((t = addTile(sp, sp->name)) != NULL) {
                    t->note = "Start this file. Every choice here can be changed later in Settings.";
                }
                break;
            default:
                break;
        }
    }
    /* the cursor on the tile it was on (a tile that went: the nearest before it) */
    if (keep[0] != '\0') {
        for (i = 0; i < sCount; i++) {
            if (strcmp(sTiles[i].name, keep) == 0) {
                S.cur = i;
                break;
            }
        }
    }
    if (S.cur >= sCount) {
        S.cur = sCount - 1;
    }
    if (S.cur < 0) {
        S.cur = 0;
    }
    sDirty = 0;
}

/* --- where the tiles stand ---------------------------------------------------------------------------------- */

static void layout(void) {
    int count[SECS], perLine[SECS], firstLine[SECS], seen[SECS];
    int i, s, lines = 0, gaps = 0;
    float y;
    memset(count, 0, sizeof(count));
    memset(seen, 0, sizeof(seen));
    for (i = 0; i < sCount; i++) {
        count[sTiles[i].spec->sec]++;
    }
    for (s = 0; s < SEC_FOOT; s++) {
        perLine[s] = s == SEC_STYLE ? 4 : s == SEC_TWISTS ? 3 : s == SEC_DIFF ? 1 : count[s] <= 6 ? count[s] : (count[s] + 1) / 2;
        if (perLine[s] < 1) {
            perLine[s] = 1;
        }
        firstLine[s] = lines;
        if (count[s] > 0) {
            lines += (count[s] + perLine[s] - 1) / perLine[s];
            gaps++;
        }
    }
    firstLine[SEC_FOOT] = lines;
    perLine[SEC_FOOT] = 1;
    sLines = lines + 1;
    sStep = lines > 0 ? (TILES_TOP - TILES_BOTTOM - SEC_GAP * (float)(gaps > 0 ? gaps - 1 : 0)) / (float)lines : STEP_MAX;
    if (sStep > STEP_MAX) {
        sStep = STEP_MAX;
    }
    sTileH = sStep - 4.0f;
    y = TILES_TOP;
    for (s = 0; s < SEC_FOOT; s++) {
        const float w = s == SEC_DIFF ? 220.0f : (TILES_W - TILE_GAP * (float)(perLine[s] - 1)) / (float)perLine[s];
        int k = 0;
        if (count[s] == 0) {
            continue;
        }
        for (i = 0; i < sCount; i++) {
            Tile* t = &sTiles[i];
            if (t->spec->sec != s) {
                continue;
            }
            t->line = firstLine[s] + k / perLine[s];
            t->x = TILES_X + (float)(k % perLine[s]) * (w + TILE_GAP);
            t->y = y - (float)(k / perLine[s]) * sStep;
            t->w = w;
            t->h = sTileH;
            k++;
        }
        y -= (float)((count[s] + perLine[s] - 1) / perLine[s]) * sStep + SEC_GAP;
    }
    /* the foot: Begin at the right, on the "This file" line */
    for (i = 0; i < sCount; i++) {
        Tile* t = &sTiles[i];
        if (t->spec->sec != SEC_FOOT) {
            continue;
        }
        t->line = firstLine[SEC_FOOT];
        t->w = BEGIN_W;
        t->x = WIN_X + WIN_W - 12.0f - BEGIN_W;
        t->y = FOOT_TOP;
        t->h = FOOT_H;
    }
}

/* the tile under a point of the 2D units (a little past its edges: a finger), -1 none */
static int tileAt(float gx, float gy) {
    int i;
    for (i = 0; i < sCount; i++) {
        const Tile* t = &sTiles[i];
        if (gx >= t->x - 2.0f && gx <= t->x + t->w + 2.0f && gy <= t->y + 2.0f && gy >= t->y - t->h - 2.0f) {
            return i;
        }
    }
    return -1;
}

/* --- what the file's card will say -------------------------------------------------------------------------- */

/* The record's parts in English: the hero ("Mario", a pick's name, "Brothers"), the style (a preset's tile, or
 * "Custom"), the twists that are on ("Randomizer:7F3A,Hardcore") and the difficulty. */
static void recordParts(char* hero, size_t heroSize, char* style, size_t styleSize, char* twists, size_t twistsSize,
                        char* diff, size_t diffSize) {
    int i;
    size_t n = 0;
    snprintf(hero, heroSize, "Mario");
    snprintf(style, styleSize, "Custom");
    twists[0] = '\0';
    diff[0] = '\0';
    for (i = 0; i < sCount; i++) {
        const Tile* t = &sTiles[i];
        switch (t->spec->kind) {
            case K_PRESET:
                if (t->on) {
                    snprintf(style, styleSize, "%s", t->name);
                }
                break;
            case K_HERO:
                if (t->on) {
                    snprintf(hero, heroSize, "%s", t->name);
                }
                break;
            default:
                if (t->spec->sec == SEC_HERO && t->on) {
                    snprintf(hero, heroSize, "Brothers");
                } else if (t->spec->sec == SEC_DIFF) {
                    snprintf(diff, diffSize, "%s", t->value);
                } else if (t->spec->sec == SEC_TWISTS && t->on && t->spec->chip != NULL && n + 1 < twistsSize) {
                    n += (size_t)snprintf(twists + n, twistsSize - n, "%s%s%s%s", n > 0 ? "," : "", t->spec->chip,
                                          t->more[0] != '\0' ? ":" : "", t->more);
                    if (n >= twistsSize) {
                        n = twistsSize - 1;
                    }
                }
                break;
        }
    }
}

/* a record's value: nothing that ends a line or parts the twists */
static void plain(char* text, int keepComma) {
    char* p;
    for (p = text; *p != '\0'; p++) {
        if (*p == '\n' || *p == '\r' || *p == '=' || (!keepComma && (*p == ',' || *p == ':'))) {
            *p = ' ';
        }
    }
}

/* --- acting on a tile --------------------------------------------------------------------------------------- */

static void say(const char* english) {
    S.say = english;
}

static void logChange(const Tile* t, const char* value) {
    printf("[s3] adventure: %s -> %s\n", t->name, value);
    fflush(stdout);
}

/* a control's next value (dir 1) or the one before (-1) through the Settings row's own change; wrap: a number
   at its end starts again at the other (A, a click and a tap reach every value alone). 1 when it changed. */
static int step(PortSettingsControl* c, int dir, int wrap, const char** why) {
    int changed = portPauseSettingsRowChange(c, dir, why);
    if (!changed && wrap && c->kind == 2 && (why == NULL || *why == NULL)) {
        int guard;
        for (guard = 0; guard < 256 && portPauseSettingsRowChange(c, -dir, NULL); guard++) {
            changed = 1;
        }
    }
    return changed;
}

static void actControl(int index, int dir) {
    Tile* t = &sTiles[index];
    const char* why = NULL;
    char value[64];
    if (!t->hasC) {
        return;
    }
    if (!step(&t->c, dir != 0 ? dir : 1, dir == 0, &why)) {
        say(why != NULL ? why : t->why);
        portUiSfx(PORT_UI_SFX_CANT);
        return;
    }
    if (why != NULL) {
        say(why); /* (a choice passed over on this device, and why) */
    }
    portUiSfx(PORT_UI_SFX_OK);
    controlValue(&t->c, value, sizeof(value));
    logChange(t, value);
    sDirty = 1;
}

/* a Play as pick: Brothers mode off first (it holds Play as), then the pick, by the row's own steps */
static void actHero(int index) {
    PortSettingsControl c, brothers;
    const int want = sTiles[index].pick;
    const char* why = NULL;
    char name[48];
    int experimental, guard;
    snprintf(name, sizeof(name), "%s", sTiles[index].name);
    if ((findRow("Multiplayer", "Brothers mode", &brothers, &experimental) & 2) && *brothers.value != 0) {
        for (guard = 0; guard < 4 && *brothers.value != 0; guard++) {
            if (!portPauseSettingsRowChange(&brothers, *brothers.value == 1 ? -1 : 1, &why)) {
                break;
            }
        }
        if (*brothers.value != 0) {
            say(why != NULL ? why : "Brothers mode can't be turned off now.");
            portUiSfx(PORT_UI_SFX_CANT);
            return;
        }
        printf("[s3] adventure: Brothers -> Off (a hero was picked)\n");
    }
    sPageStale = 1; /* (the row again: its value is a copy of its keys) */
    if (!(findRow(kSpecs[4].tab, kSpecs[4].label, &c, &experimental) & 2) || c.count <= 0) {
        portUiSfx(PORT_UI_SFX_CANT);
        return;
    }
    if (*c.value != want) {
        const int forward = ((want - *c.value) % c.count + c.count) % c.count;
        const int dir = forward <= c.count - forward ? 1 : -1;
        for (guard = 0; guard < c.count && *c.value != want; guard++) {
            if (!portPauseSettingsRowChange(&c, dir, &why)) {
                break;
            }
        }
    }
    if (*c.value != want) {
        say(why != NULL ? why : lockedWhy(&c));
        portUiSfx(PORT_UI_SFX_CANT);
        sDirty = 1;
        return;
    }
    portUiSfx(PORT_UI_SFX_OK);
    printf("[s3] adventure: hero -> %s\n", name);
    fflush(stdout);
    sDirty = 1;
}

/* a row of a feature's own form: its act(), after a second A where the form asks for one */
static void actForm(int index) {
    Tile* t = &sTiles[index];
    const char* answer;
    if (t->form == NULL || t->form->act == NULL) {
        say(t->why);
        portUiSfx(PORT_UI_SFX_CANT);
        return;
    }
    if ((t->rowFlags & PORT_PAUSE_ROW_CONFIRM) && S.confirm != index) {
        S.confirm = index;
        say("Press {A} again to confirm.");
        portUiSfx(PORT_UI_SFX_MOVE);
        return;
    }
    S.confirm = -1;
    answer = t->form->act(t->rowId, 0);
    say(answer);
    if (t->rowFlags & PORT_PAUSE_ROW_DIM) {
        portUiSfx(PORT_UI_SFX_CANT); /* (not available now: its act said why) */
        return;
    }
    portUiSfx(PORT_UI_SFX_OK);
    logChange(t, t->spec->kind == K_DAILY ? (t->back ? "Off (my settings back)" : "On (today's seed set)")
                                          : t->on ? "Off" : "On");
    sDirty = 1;
}

static void openSettings(const Tile* t) {
    portUiSfx(PORT_UI_SFX_OK);
    S.inSettings = 1;
    S.settingsSeen = 0;
    S.settingsAge = 0;
    portSettingsOpenAt(t->spec->page);
    printf("[s3] adventure: %s opened Settings on %s\n", t->name, t->spec->page);
    fflush(stdout);
}

static const char kRestartAsk[] =
    "The randomizer starts with the game's next start. Press {A} again to restart now, then begin the file.";
static const char kRestartApp[] =
    "The randomizer starts with the game's next start. Close and reopen the app, then begin the file.";

/* Begin: 1 when the file starts now */
static int begin(const Tile* t) {
    char hero[48], style[48], twists[120], diff[48], lines[256], chips[200];
    if (portAdventureRandoPending()) {
        /* (the rules shown are not the ones this run plays by: Restart now, as Settings offers it) */
        if (!portRestartSupported()) {
            say(kRestartApp);
            portUiSfx(PORT_UI_SFX_CANT);
            printf("[s3] adventure: begin held: the randomizer's settings need the app closed and reopened\n");
            fflush(stdout);
            return 0;
        }
        if (!S.restartAsk) {
            S.restartAsk = 1;
            say(kRestartAsk);
            portUiSfx(PORT_UI_SFX_CANT);
            printf("[s3] adventure: begin held: Restart now asked (the randomizer's settings changed)\n");
            fflush(stdout);
            return 0;
        }
        printf("[s3] adventure: restart now\n");
        fflush(stdout);
        portUiSfx(PORT_UI_SFX_OK);
        portRestartRequest(0); /* (a fresh start, at the title: as the Daily seed's own Restart now) */
        return 0;
    }
    recordParts(hero, sizeof(hero), style, sizeof(style), twists, sizeof(twists), diff, sizeof(diff));
    plain(hero, 0);
    plain(style, 0);
    plain(twists, 1);
    plain(diff, 0);
    snprintf(lines, sizeof(lines), "adv_style=%s\nadv_hero=%s\nadv_twists=%s\nadv_diff=%s\n", style, hero, twists, diff);
    portAdventureRecord(S.slot, lines);
    snprintf(chips, sizeof(chips), "%s%s%s%s%s", strcmp(hero, "Mario") != 0 ? hero : "",
             strcmp(hero, "Mario") != 0 ? ", " : "", style, twists[0] != '\0' ? ", " : "", twists);
    printf("[s3] adventure: begin file %d by %s with chips %s\n", S.slot + 1, t->name, chips);
    fflush(stdout);
    portUiSfx(PORT_UI_SFX_OK);
    S.up = 0;
    sClosing = 1; /* (the file select keeps calling while its curtain closes: the page fades out with its tiles) */
    sClosedAt = VIGetRetraceCount();
    return 1;
}

/* A (dir 0), or left and right on the Difficulty: 1 when the file starts now */
static int act(int index, int dir) {
    Tile* t;
    refresh(); /* (the rows as they are this frame: a value is the row's own) */
    layout();
    if (index < 0 || index >= sCount) {
        return 0;
    }
    t = &sTiles[index];
    if (t->spec->kind != K_FORM && t->spec->kind != K_DAILY) {
        S.confirm = -1;
    }
    if (t->spec->kind != K_BEGIN) {
        S.restartAsk = 0;
    }
    S.say = NULL;
    if (t->why != NULL && !(t->spec->kind == K_FORM || t->spec->kind == K_DAILY)) {
        say(t->why); /* (locked: grey, and the Settings page's reason) */
        portUiSfx(PORT_UI_SFX_CANT);
        return 0;
    }
    switch (t->spec->kind) {
        case K_PRESET: {
            const char* why = portPresetUse(t->pick);
            if (why != NULL) {
                say(why);
                portUiSfx(PORT_UI_SFX_CANT);
                break;
            }
            portSettingsSave();
            portUiSfx(PORT_UI_SFX_OK);
            printf("[s3] adventure: style -> %s\n", t->name);
            fflush(stdout);
            sDirty = 1;
            break;
        }
        case K_CUSTOM:
        case K_PAGE:
            openSettings(t);
            break;
        case K_HERO:
            actHero(index);
            break;
        case K_CONTROL:
            actControl(index, dir);
            break;
        case K_FORM:
        case K_DAILY:
            actForm(index);
            break;
        case K_BEGIN:
            return begin(t);
        default:
            break;
    }
    return 0;
}

static void moveTo(int index) {
    if (index >= 0 && index < sCount && index != S.cur) {
        S.cur = index;
        S.say = NULL;
        S.confirm = -1;
        S.restartAsk = 0;
        portUiSfx(PORT_UI_SFX_MOVE);
        printf("[s3] adventure: cursor on %s\n", sTiles[index].name);
        fflush(stdout);
    }
}

/* the cursor a tile left or right on its line (round its ends), or to the nearest tile of the line above or below */
static void moveBy(int dx, int dy) {
    const Tile* from;
    int i, best = -1;
    float bestGap = 0.0f;
    if (S.cur < 0 || S.cur >= sCount) {
        return;
    }
    from = &sTiles[S.cur];
    if (dx != 0) {
        int first = -1, last = -1, at = -1, n = 0;
        for (i = 0; i < sCount; i++) {
            if (sTiles[i].line == from->line) {
                first = first < 0 ? i : first;
                last = i;
                at = i == S.cur ? n : at;
                n++;
            }
        }
        if (n > 1 && at >= 0) {
            /* (a line's tiles follow one another in the list) */
            moveTo(dx > 0 ? (S.cur == last ? first : S.cur + 1) : (S.cur == first ? last : S.cur - 1));
        }
        return;
    }
    {
        const int line = from->line + (dy > 0 ? 1 : -1);
        const float mid = from->x + from->w * 0.5f;
        for (i = 0; i < sCount; i++) {
            const Tile* t = &sTiles[i];
            float gap;
            if (t->line != line) {
                continue;
            }
            gap = t->x + t->w * 0.5f - mid;
            gap = gap < 0.0f ? -gap : gap;
            if (best < 0 || gap < bestGap) {
                best = i;
                bestGap = gap;
            }
        }
        moveTo(best);
    }
}

/* --- drawing ------------------------------------------------------------------------------------------------ */

static unsigned tone(unsigned rgba, unsigned char a) {
    return (rgba & 0xFFFFFF00u) | a;
}

/* a tile's name for the game's font (a hero's: the pick's own name, whoever is played now) */
static const char* tileName(const Tile* t) {
    return t->spec->kind == K_HERO ? portTrGameNoPlayAs(t->name) : portUiGameText(t->name);
}

/* a tile that opens a page (the Settings page): no "..." after its name, the game's own small
   right arrow at its right end instead (18 units kept for it). The names and the translations keep their "...";
   the text is cut only where it is drawn */
#define OPENS_W 18.0f

static int tileOpens(const Tile* t) {
    return t->spec->kind == K_PAGE || t->spec->kind == K_CUSTOM;
}

/* text's end as a label that opens something: its length without the "..." (ASCII's three dots, the Japanese
   font's one), or -1 when it has none */
static int dotsCut(const char* text) {
    const size_t n = text != NULL ? strlen(text) : 0;
    if (n > 3 && strcmp(text + n - 3, "...") == 0) {
        return (int)n - 3;
    }
    if (n > 2 && (unsigned char)text[n - 2] == 0x81 && (unsigned char)text[n - 1] == 0x63 &&
        strcmp(PORT_GAME_ID, "G8MJ01") == 0) {
        return (int)n - 2;
    }
    return -1;
}

/* a tile's name as drawn: tileName without its "..." when the tile opens a page */
static const char* tileNameDrawn(const Tile* t) {
    static char sOut[4][96];
    static int sAt;
    const char* name = tileName(t);
    int cut;
    if (!tileOpens(t)) {
        return name;
    }
    cut = dotsCut(name);
    if (cut >= 0 && cut < (int)sizeof(sOut[0])) {
        char* out = sOut[sAt++ & 3];
        memcpy(out, name, (size_t)cut);
        out[cut] = '\0';
        return out;
    }
    return name;
}

/* win.tpl (the Start menu's pictures: the right arrow is 0xBC), read once from the disc into memory of our own,
   as the player menu does (this page is drawn over the file select, which holds a different TPL) */
static TEXPalette* menuTpl(void) {
    static const char* const kLang[] = {"jp", "us", "ge", "fr", "sp", "it"};
    static TEXPalette* sTpl;
    static int sTried;
    DVDFileInfo info;
    char path[96];
    u8* data;
    u32 len;
    int lang;
    if (sTpl != NULL || sTried) {
        return sTpl;
    }
    sTried = 1;
    lang = gp != NULL && gp->language >= 0 && gp->language < 6 ? gp->language : 1;
#if VERSION < VERSION_US
    lang = 0;
#endif
    snprintf(path, sizeof(path), WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), kLang[lang]);
    if (!DVDOpen(path, &info)) {
        return NULL;
    }
    len = (info.length + 31) & ~31u;
    data = (u8*)malloc(len ? len : 32);
    if (data != NULL && DVDReadPrio(&info, data, (s32)len, 0, 2) < 0) {
        free(data);
        data = NULL;
    }
    DVDClose(&info);
    if (data != NULL) {
        sTpl = portTplDecode(data, info.length, "win.tpl");
    }
    return sTpl;
}

/* the arrow's middle at (x, y), alpha a */
static void opensArrow(float x, float y, unsigned char a) {
    TEXPalette* tpl = menuTpl();
    if (tpl == NULL) {
        return;
    }
    winTexInit(tpl);
    winTexSet(0xBC, (Vec){x, y, 0.0f}, (Vec){0.9f, 0.9f, 0.9f}, (GXColor){0x3A, 0x1C, 0x66, a});
}

/* the foot's help: what was just said (a reason, an answer), else the tile's own note, in at most HELP_LINES lines */
static void drawHelp(const Tile* t, unsigned char a) {
    static char sLinesOut[HELP_LINES + 1][PORT_PAUSE_WRAP_LINE];
    char text[700];
    const char* note = S.say != NULL ? S.say : t != NULL ? (t->why != NULL ? t->why : t->note) : NULL;
    const unsigned ink = tone(S.say != NULL ? PORT_UI_RED : t != NULL && t->why != NULL ? PORT_UI_GOLD : PORT_UI_HEAD, a);
    size_t n;
    int lines, i;
    if (note == NULL) {
        return;
    }
    n = (size_t)snprintf(text, sizeof(text), "%s", portUiGameText(note));
    if (n >= sizeof(text)) {
        n = sizeof(text) - 1;
    }
    lines = portPauseWrapLines(text, WIN_W - 32.0f, HELP_SCALE, sLinesOut, HELP_LINES + 1);
    if (lines > HELP_LINES - 1 && S.say == NULL) {
        /* (a long note: its first sentence, so the lines after it have their room) */
        char* dot = text;
        while ((dot = strchr(dot, '.')) != NULL) {
            if ((dot[1] == ' ' || dot[1] == '\0') && !portUiDotInSentence(text, dot)) {
                dot[1] = '\0';
                break;
            }
            dot++;
        }
        n = strlen(text);
    }
    if (S.say == NULL && t != NULL && t->why == NULL) {
        if (t->nextStart && n + 2 < sizeof(text)) {
            n += (size_t)snprintf(text + n, sizeof(text) - n, " %s", portUiGameText("Starts with the game's next start."));
            n = n >= sizeof(text) ? sizeof(text) - 1 : n;
        }
        if (t->experimental && n + 2 < sizeof(text)) {
            snprintf(text + n, sizeof(text) - n, " %s", portUiGameText(PORT_UI_TAG_HELP));
        }
    }
    lines = portPauseWrapLines(text, WIN_W - 32.0f, HELP_SCALE, sLinesOut, HELP_LINES);
    for (i = 0; i < lines && i < HELP_LINES; i++) {
        portUiText(LABEL_X, HELP_TOP - 12.0f * (float)i, HELP_SCALE, ink, PORT_UI_LEFT | PORT_UI_SQUEEZE, WIN_W - 32.0f,
                   sLinesOut[i]);
    }
}

static void disp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    float fade, nameScale;
    unsigned char a;
    int i, s, shownSec[SECS];
    (void)cam;
    (void)param;
    S.ui.sound = 1;
    fade = portUiDialogFade(&S.ui, S.up, WIN_X, WIN_TOP, WIN_W, WIN_H, 0x90);
    if (fade <= 0.0f) {
        portRandSetState(seed);
        return;
    }
    a = (unsigned char)(255.0f * (fade > 1.0f ? 1.0f : fade));
    {
        const char* title = portUiGameFormat("New adventure - File %d", S.slot + 1);
        float tw = portUiTextWidth(title, 0.8f) + 48.0f;
        if (tw > WIN_W - 60.0f) {
            tw = WIN_W - 60.0f;
        }
        portUiTitleTab(0.0f, WIN_TOP + 14.0f, tw, title, a);
    }
    /* two lines of letters in a tile (its name, its value): as tall as the tile lets them, never under the kit's
       smallest */
    nameScale = (sTileH * 0.5f - 1.0f) / 24.0f;
    nameScale = nameScale < PORT_UI_TEXT_MIN ? PORT_UI_TEXT_MIN : nameScale > 0.62f ? 0.62f : nameScale;
    memset(shownSec, 0, sizeof(shownSec));
    for (i = 0; i < sCount; i++) {
        const Tile* t = &sTiles[i];
        const int cursor = i == S.cur && S.up && !S.inSettings;
        const int foot = t->spec->sec == SEC_FOOT;
        const float sc = foot ? 0.7f : nameScale;
        const float lh = 24.0f * sc;
        const unsigned ink = tone(t->why != NULL ? PORT_UI_GREY : PORT_UI_INK, a);
        /* (a Hero tile's E is the Play as row's: drawn once, beside the section's name, not on every pick) */
        const int tagged = t->experimental && t->spec->kind != K_HERO;
        const int opens = tileOpens(t);
        const float arrow = opens ? OPENS_W : 0.0f; /* (a page's tile: its arrow's room at the right end) */
        const float tag = (tagged ? portUiTagWidth(sc) + PORT_UI_TAG_GAP : 0.0f) + arrow;
        const float room = t->w - 12.0f - tag;
        char value[96];
        s = t->spec->sec;
        if (!shownSec[s] && s != SEC_FOOT) {
            const char* section = portUiGameText(kSectionName[s]);
            const int rowTag = t->spec->kind == K_HERO && t->experimental;
            const float labelRoom = LABEL_W - (rowTag ? portUiTagWidth(0.6f) + PORT_UI_TAG_GAP : 0.0f);
            const float labelTop = t->y - (t->h - 24.0f * 0.6f) * 0.5f;
            float labelW = portUiTextWidth(section, 0.6f);
            shownSec[s] = 1; /* (the section's name beside its first line) */
            portUiText(LABEL_X, labelTop, 0.6f, tone(PORT_UI_HEAD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, labelRoom, section);
            if (rowTag) {
                labelW = labelW > labelRoom ? labelRoom : labelW;
                portUiTag(LABEL_X + labelW + PORT_UI_TAG_GAP, labelTop, 0.6f, a);
            }
        }
        if (cursor) {
            portUiFlat(t->x - 2.0f, t->y + 2.0f, t->w + 4.0f, t->h + 4.0f, tone(PORT_UI_TAB, a), 10.0f);
        }
        portUiKey(t->x, t->y, t->w, t->h, t->on, a);
        value[0] = '\0';
        if (t->value[0] != '\0') {
            if (t->hasC) {
                controlValueGame(&t->c, value, sizeof(value));
            } else {
                snprintf(value, sizeof(value), "%s", portUiGameText(t->value));
            }
        }
        if (s == SEC_DIFF || value[0] == '\0') {
            /* one line: the Difficulty's value, or a tile with a name alone */
            const char* text = s == SEC_DIFF ? value : tileNameDrawn(t);
            portUiText(t->x + (t->w - tag) * 0.5f, t->y - (t->h - lh) * 0.5f, sc, ink, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                       room, text);
        } else {
            const float top = t->y - (t->h - 2.0f * lh) * 0.5f;
            portUiText(t->x + (t->w - tag) * 0.5f, top, sc, ink, PORT_UI_CENTRE | PORT_UI_SQUEEZE, room, tileNameDrawn(t));
            portUiText(t->x + (t->w - arrow) * 0.5f, top - lh, sc, tone(t->why != NULL ? PORT_UI_GREY : t->on ? PORT_UI_BLUE : PORT_UI_HEAD, a),
                       PORT_UI_CENTRE | PORT_UI_SQUEEZE, t->w - 12.0f - arrow, value);
        }
        if (tagged) {
            portUiTag(t->x + t->w - 6.0f - arrow - portUiTagWidth(sc), t->y - (t->h - (value[0] != '\0' && s != SEC_DIFF ? 2.0f : 1.0f) * lh) * 0.5f,
                      sc, a);
        }
        if (opens) {
            /* the game's right arrow (win.tpl 0xBC), at the tile's right end, in the middle of its height */
            opensArrow(t->x + t->w - 6.0f - OPENS_W / 2.0f + 2.0f, t->y - t->h * 0.5f, (unsigned char)(ink & 0xFF));
        }
        if (cursor && fade >= 0.99f) {
            portUiCursor(t->x + 4.0f, t->y - t->h * 0.5f); /* the game's hand at the tile chosen */
        }
    }
    /* "This file: Luigi, Original, Hardcore": what its card will show */
    {
        char hero[48], style[48], twists[120], diff[48], chips[320];
        const char* at = twists;
        size_t n = 0;
        float right = WIN_X + WIN_W - 14.0f;
        recordParts(hero, sizeof(hero), style, sizeof(style), twists, sizeof(twists), diff, sizeof(diff));
        chips[0] = '\0';
        if (strcmp(hero, "Mario") != 0) {
            n += (size_t)snprintf(chips + n, sizeof(chips) - n, "%s, ", portTrGameNoPlayAs(hero));
        }
        n += (size_t)snprintf(chips + n, sizeof(chips) - n, "%s", portUiGameText(style));
        while (*at != '\0' && n + 4 < sizeof(chips)) {
            char one[64];
            char* colon;
            const size_t len = strcspn(at, ",");
            snprintf(one, sizeof(one), "%.*s", (int)(len < sizeof(one) - 1 ? len : sizeof(one) - 1), at);
            colon = strchr(one, ':');
            if (colon != NULL) {
                *colon = '\0';
            }
            n += (size_t)snprintf(chips + n, sizeof(chips) - n, ", %s%s%s", portUiGameText(one), colon != NULL ? " " : "",
                                  colon != NULL ? colon + 1 : "");
            at += len + (at[len] == ',' ? 1 : 0);
        }
        for (i = 0; i < sCount; i++) {
            if (sTiles[i].spec->sec == SEC_FOOT && sTiles[i].x < right) {
                right = sTiles[i].x;
            }
        }
        portUiText(LABEL_X, FOOT_TOP - (FOOT_H - 24.0f * 0.6f) * 0.5f, 0.6f, tone(PORT_UI_INK, a),
                   PORT_UI_LEFT | PORT_UI_SQUEEZE, right - 10.0f - LABEL_X, portUiGameFormat("This file: %s", chips));
    }
    drawHelp(S.cur >= 0 && S.cur < sCount ? &sTiles[S.cur] : NULL, a);
    portRandSetState(seed);
}

/* --- the file select's calls -------------------------------------------------------------------------------- */

/* why the page is skipped for this new file (NULL: it is shown) */
static const char* skipped(void) {
    const char* e = getenv("TTYD_ADVENTURE_SETUP");
    if (portReplayActive()) {
        return "a replay";
    }
    if (e != NULL && e[0] != '\0') {
        return atoi(e) != 0 ? NULL : "TTYD_ADVENTURE_SETUP=0";
    }
    if (getenv("TTYD_INPUT") != NULL || portInputActive()) {
        return "an input script runs"; /* (tests that start a file know no page: as the title's menu) */
    }
    if (portStateSyncOn()) {
        return "an online session"; /* (its rules are the session's) */
    }
    return NULL;
}

int portAdventureSetupUp(void) {
    return S.up;
}

int portAdventureSetupOpen(int slot) {
    const char* why = skipped();
    int i;
    portAdventureRecord(slot, NULL); /* (a record of an earlier try at this file: gone) */
    if (slot < 0 || slot > 3 || S.up) {
        return 0;
    }
    if (why != NULL) {
        printf("[s3] adventure: page skipped for file %d (%s)\n", slot + 1, why);
        fflush(stdout);
        return 0;
    }
    memset(&S, 0, sizeof(S));
    sClosing = 0;
    S.up = 1;
    S.slot = slot;
    S.confirm = -1;
    S.cur = -1;
    sCount = 0;
    refresh();
    layout();
    for (i = 0; i < sCount; i++) {
        if (sTiles[i].spec->kind == K_BEGIN) {
            S.cur = i; /* ({A} again starts the file as it is) */
        }
    }
    printf("[s3] adventure: page shown for file %d (%d tiles; touch controls under it: %s)\n", slot + 1, sCount,
           portUiTouchUnder(WIN_X, WIN_TOP, WIN_W, WIN_H) ? "yes" : "no");
    fflush(stdout);
    return 1;
}

void portAdventureSetupForget(void) {
    int slot;
    for (slot = 0; slot < 4; slot++) {
        portAdventureRecord(slot, NULL);
    }
}

int portAdventureTileAt(const char* name, float* gx, float* gy) {
    int i;
    if (!S.up || name == NULL) {
        return 0;
    }
    for (i = 0; i < sCount; i++) {
        const Tile* t = &sTiles[i];
        size_t len = strlen(t->name), k;
        if (len > 3 && strcmp(t->name + len - 3, "...") == 0 && strlen(name) == len - 3) {
            len -= 3; /* ("Randomizer" for "Randomizer...") */
        }
        if (strlen(name) != len) {
            continue;
        }
        for (k = 0; k < len; k++) {
            const char x = name[k], y = t->name[k];
            if ((x >= 'A' && x <= 'Z' ? x + 32 : x) != (y >= 'A' && y <= 'Z' ? y + 32 : y)) {
                break;
            }
        }
        if (k == len) {
            *gx = t->x + t->w * 0.5f;
            *gy = t->y - t->h * 0.5f;
            return 1;
        }
    }
    return 0;
}

int portAdventureSetup(unsigned trg, unsigned dir) {
    int started = 0;
    if (!S.up) {
        if (sClosing && VIGetRetraceCount() - sClosedAt < 2u * PORT_UI_OPEN_FRAMES) {
            dispEntry(CAMERA_2D, 960.0f, 1, disp, NULL); /* (closing: its tiles fade out with it) */
        } else {
            sClosing = 0;
        }
        return 0;
    }
    S.age++;
    if (S.age % REFRESH_EVERY == 0 || sDirty) {
        refresh();
    }
    layout();
    dispEntry(CAMERA_2D, 960.0f, 1, disp, NULL);
    if (S.inSettings) {
        /* the full Settings page is up over it (a "..." tile): nothing here until it closes */
        float gx, gy;
        S.settingsAge++;
        if (portSettingsIsOpen()) {
            S.settingsSeen = 1;
        } else if (S.settingsSeen || S.settingsAge > 30) {
            S.inSettings = 0;
            S.calm = 12;
            sDirty = 1;
            printf("[s3] adventure: back from Settings\n");
            fflush(stdout);
        }
        portMenuPoint(&gx, &gy); /* (a click on the Settings page is not the file select's) */
        return 1;
    }
    if (portRestartWaiting()) {
        return 1; /* (restarting once the card is idle) */
    }
    if (S.calm > 0) {
        float gx, gy;
        S.calm--;
        portMenuPoint(&gx, &gy);
        return 1;
    }
    if (S.age > CALM_PAD) {
        if (trg & PAD_BUTTON_B) {
            portUiSfx(PORT_UI_SFX_BACK);
            S.up = 0;
            sClosing = 1;
            sClosedAt = VIGetRetraceCount();
            portAdventureRecord(S.slot, NULL);
            printf("[s3] adventure: back to the file select (B)\n");
            fflush(stdout);
            return 4;
        }
        if (trg & PAD_BUTTON_A) {
            started = act(S.cur, 0);
        } else if (dir & DEMO_STICK_UP) {
            moveBy(0, -1);
        } else if (dir & DEMO_STICK_DOWN) {
            moveBy(0, 1);
        } else if (dir & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
            const int right = (dir & DEMO_STICK_RIGHT) != 0;
            if (S.cur >= 0 && S.cur < sCount && sTiles[S.cur].spec->sec == SEC_DIFF) {
                act(S.cur, right ? 1 : -1); /* (the Difficulty: left and right change it) */
            } else {
                moveBy(right ? 1 : -1, 0);
            }
        }
    }
    if (!started && S.up && trg == 0 && dir == 0) {
        /* the mouse and touch: the tile under the pointer is chosen, a click or a tap presses it */
        float gx, gy;
        const int kind = portMenuPoint(&gx, &gy);
        if (kind != 0 && S.age > CALM_POINT) {
            const int at = tileAt(gx, gy);
            if (at >= 0) {
                if (kind == 1) {
                    const Tile* t = &sTiles[at];
                    int d = 0;
                    if (t->spec->sec == SEC_DIFF) {
                        d = gx < t->x + t->w * 0.5f ? -1 : 1; /* (its left half: the value before) */
                    }
                    S.cur = at;
                    printf("[s3] adventure: %s pressed by the pointer\n", t->name);
                    fflush(stdout);
                    started = act(at, d);
                } else {
                    moveTo(at);
                }
            }
        }
    }
    return started ? 2 : 1;
}

/* --- the chips on a file's card ----------------------------------------------------------------------------- */

#define CHIP_SCALE 0.5f
#define CHIP_H 14.0f
#define CHIP_PAD 5.0f
#define CHIP_GAP 4.0f

int portAdventureChipsDraw(int slot, float cx, float top, float w, int dim) {
    const u32 seed = portRandState();
    const char* names[4];
    const char* rests[4];
    char text[4][96];
    float width[4], total = 0.0f, k, x;
    int i, n, seals;
    n = portAdventureChipParts(slot, NULL, names, rests, 4);
    n = n < 0 ? 0 : n;
    /* the file's challenge seals (port/include/port/seals.h): a chip after the others */
    seals = n < 4 ? portSealsCount(slot) : 0;
    if (seals > 0) {
        names[n] = "Seals";
        rests[n] = "";
        n++;
    }
    if (n <= 0) {
        portRandSetState(seed);
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (seals > 0 && i == n - 1) {
            snprintf(text[i], sizeof(text[i]), "%s", portUiGameFormat("Seals: %d", seals));
        } else {
            /* (a hero's name as it is, whoever is played now: never the Play as swap) */
            snprintf(text[i], sizeof(text[i]), "%s%s%s", portTrGameNoPlayAs(names[i]), rests[i][0] != '\0' ? " " : "",
                     rests[i]);
        }
        width[i] = portUiTextWidth(text[i], CHIP_SCALE) + 2.0f * CHIP_PAD;
        total += width[i] + (i > 0 ? CHIP_GAP : 0.0f);
    }
    k = total > w && total > 0.0f ? w / total : 1.0f; /* (too long for the card: narrowed across, never smaller) */
    x = cx - total * k * 0.5f;
    for (i = 0; i < n; i++) {
        const float bw = width[i] * k;
        portUiFlat(x, top, bw, CHIP_H, dim ? 0x607088E0u : PORT_UI_TAB, CHIP_H * 0.5f);
        portUiText(x + bw * 0.5f, top - 1.0f, CHIP_SCALE, dim ? 0xE0E0E0FFu : 0xFFFFFFFFu, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   bw - 2.0f * CHIP_PAD * k, text[i]);
        x += bw + CHIP_GAP * k;
    }
    if (slot >= 0 && slot < 4) {
        /* (tests: said once for each change of a card's chips) */
        static char sSaid[4][200];
        char now[200];
        snprintf(now, sizeof(now), "%s%s%s%s%s%s%s", names[0], n > 1 ? ", " : "", n > 1 ? names[1] : "", n > 2 ? ", " : "",
                 n > 2 ? names[2] : "", n > 3 ? ", " : "", n > 3 ? names[3] : "");
        if (strcmp(now, sSaid[slot]) != 0) {
            snprintf(sSaid[slot], sizeof(sSaid[slot]), "%s", now);
            printf("[s3] adventure: file %d's card shows chips %s\n", slot + 1, now);
            fflush(stdout);
        }
    }
    portRandSetState(seed);
    return n;
}
