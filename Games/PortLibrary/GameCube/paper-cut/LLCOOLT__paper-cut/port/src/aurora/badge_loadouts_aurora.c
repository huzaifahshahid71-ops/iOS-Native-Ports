/* Badge loadouts on the Start menu's Badges page (port/include/port/badge_loadouts.h): the file's named badge
 * sets (port/include/port/gameplus.h's portLoadout*, "badge_loadouts"), worn, stored and renamed where the
 * badges are worn. A page of its own over the Badges page, in the game's windows and font:
 *
 *   Loadout      the set chosen (left and right: the others; A: the next), its badges and BP
 *   Wear         wears it now in place of the badges worn (Mario's BP checked), as the list's A does
 *   Store worn   the badges worn now become this set (A twice when it has badges)
 *   Rename       types its name (the text page, port/include/port/pause_forms.h)
 *   Share as code  with Loadout codes on (port/include/port/loadout_codes.h): its code copied, and with Codes as
 *                pictures on, shown as a card with a QR code (B back here)
 *   Load code    a code typed or pasted on the text page becomes this set (A twice when it has badges); the
 *                badges Mario's bag hasn't are listed on a page of their own (B back here)
 *
 * With Badge loadouts off, one row turns it on. With the badge builder on (port/include/port/badge_builder.h), a
 * row opens its page. Last, Badge presets: the Settings row of that name (port/settings/features/
 * badge_presets.cpp), changed here through that row's own form (left, right or A: the next one). B goes back to the
 * list. The mouse and touch: a row under
 * the pointer is chosen, a tap on the chosen one is its A. Not online or in a replay: the sets are this
 * device's files (the page says so). */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/gametabs3.h"
#include "port/labs.h"
#include "port/discover.h"
#include "port/loadout_codes.h"
#include "port/badge_builder.h"
#include "port/badge_loadouts.h"
#include "port/button_markup.h"
#include "port/gameplus.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/postgame_extra.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/playbill.h"
#include "port/pm64.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/spm.h"
#include "port/ss_kersti.h"
#include "port/sticker_star.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_root.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ROW_SET, ROW_WEAR, ROW_STORE, ROW_RENAME, ROW_SHARE, ROW_LOAD, ROWS_MOST };
#define ROWS 4 /* (the four always there; Share as code and Load code after them with Loadout codes on) */
#define PANEL_X (-250.0f)
#define PANEL_TOP (PORT_PAGE_PANEL_TOP - 6.0f)
#define PANEL_W 500.0f
/* (Large text and a phone's floor: bigger letters, taller rows; five rows still fit the panel; text_scale.h) */
#define GROW portUiPageGrow()
/* the rows' step: 30 a row at the page's growth; closer when that many rows would run past the panel's foot (the
 * codes', the builder's and the presets' rows after the four: up to eight) */
#define ROW_STEP_FULL 30.0f
#define ROWS_ROOM 196.0f /* from the first row's top to the last's, inside the panel */
static int rows(void);
static f32 rowStep(void) {
    const int n = rows();
    const f32 full = ROW_STEP_FULL * GROW;
    return n > 1 && full * (f32)(n - 1) > ROWS_ROOM ? ROWS_ROOM / (f32)(n - 1) : full;
}
#define ROW_STEP rowStep()

static int sSet;           /* the loadout chosen (0-3) */
static int sRow;           /* the row chosen */
static int sConfirm;       /* Store worn asked once */
static const char* sSaid;  /* the last answer (English), in the help box until the row changes */
static char sAnswer[192];  /* (or a formatted one, in the game's encoding) */
static char sHelp[512];

static const GXColor kInk = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kBlue = {0x20, 0x50, 0xB0, 0xFF};
static const GXColor kGrey = {0x80, 0x80, 0x80, 0xFF}; /* a row that can't change now */

/* the device's own files: not while a game is shared or replayed (every game must do the same) */
static int held(void) {
    return portReplayActive() || portStateSyncOn();
}

static int enabled(void) {
    return portGameplus("badge_loadouts") != 0;
}

/* the loadouts themselves are a Lab (port/include/port/labs.h); the badge builder, a Lab of its own, opens from
 * this page too, so with only the builder's Lab on the page is the builder's one row */
static int loadoutsLab(void) {
    return portLabOn("wardrobe_looks");
}

int portBadgeLoadoutsPageOn(void) {
    /* (0.7.0's setups: the Badges page's key only while loadouts, their codes or the combos are on; Classic has none
       of them, so the game's page as it was) */
    const int* sets = portSettingsFind("badge_loadouts");
    const int* codes = portSettingsFind("loadout_codes");
    const int any = (sets != NULL && *sets != 0) || (codes == NULL || *codes != 0);
    return (loadoutsLab() && any) || portBadgeComboSettingOn();
}

/* the loadouts' own rows: the four, or the one that turns them on (or says why not); none without their Lab */
static int ownRows(void) {
    if (!loadoutsLab()) {
        return 0;
    }
    return held() || !enabled() ? 1 : ROWS + (portLoadoutCodesOn() ? 2 : 0);
}

/* the loadouts' rows themselves are there (not the one that turns them on or says why not) */
static int full(void) {
    return loadoutsLab() && !held() && enabled();
}

/* the badge builder's row after them while it's on, else -1 */
static int builderRow(void) {
    return portBadgeComboSettingOn() ? ownRows() : -1;
}

/* --- a Settings row that is a form's row (port/include/port/pause_forms.h), found as the Settings tab finds it: the
 * form by its section's name, the row by its English label. Its value read and its act called are the row's own. */
#define FORM_ROWS 96 /* (Link your games lists every linked game's rows: it leaves some out of a short list) */
static PortPauseRow sFormRows[FORM_ROWS];

static const PortPauseForm* formBySection(const char* section) {
    int i;
    for (i = 0; i < gPortPauseFormCount; i++) {
        const PortPauseForm* f = gPortPauseForms[i];
        if (f != NULL && f->section != NULL && strcmp(f->section, section) == 0) {
            return f;
        }
    }
    return NULL;
}

/* the form's row with that label as it is now (in sFormRows until the next call), NULL none */
static const PortPauseRow* formRow(const PortPauseForm* f, const char* label) {
    int i, n;
    if (f == NULL || f->rows == NULL) {
        return NULL;
    }
    n = f->rows(sFormRows, FORM_ROWS);
    for (i = 0; i < n; i++) {
        if (sFormRows[i].label != NULL && strcmp(sFormRows[i].label, label) == 0) {
            return &sFormRows[i];
        }
    }
    return NULL;
}

/* Badge presets (port/settings/features/badge_presets.cpp): its form's one row, the last row of this page while
 * Settings shows it */
#define PRESETS_SECTION "Badge presets"
#define PRESETS_TAB "Enhancements" /* (the tab its feature names; its place on the page is settings_layout.cpp's) */

static const PortPauseRow* presetsFormRow(void) {
    return formRow(formBySection(PRESETS_SECTION), PRESETS_SECTION);
}

static int presetsShown(void) {
    /* (asked many times a frame, by every row's place: looked up once a frame) */
    static u32 sAt = 0xFFFFFFFFu;
    static int sShown;
    if (gp->retraceCount != sAt) {
        PortSettingsPlaceInfo place;
        sAt = gp->retraceCount;
        sShown = formBySection(PRESETS_SECTION) != NULL &&
                 !(portSettingsPlace(PRESETS_TAB, PRESETS_SECTION, &place) && portSettingsPlaceHidden(&place));
    }
    return sShown;
}

static int presetsRow(void) {
    return presetsShown() ? ownRows() + (portBadgeComboSettingOn() ? 1 : 0) : -1;
}

/* the row's value now, in the game's encoding */
static const char* presetsValue(const PortPauseRow* r) {
    return r == NULL ? "" : r->valueTr != NULL ? portTrGame(r->valueTr) : r->value;
}

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("badge-loadouts", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)},
               c, "%s", t);
    portButtonsGameTextScale(textWas);
}

static f32 rowY(int row) {
    return PANEL_TOP - 40.0f - ROW_STEP * (f32)row;
}

static void renamed(const char* name) {
    portLoadoutRename(sSet, name);
}

static void answer(const char* english) {
    sSaid = english;
    sAnswer[0] = '\0';
}

/* left (-1), right (1) or A (0) on Badge presets: the Settings row's own act; its answer (why it can't change now)
 * in the help box */
static void presetsAct(int dir) {
    const PortPauseForm* f = formBySection(PRESETS_SECTION);
    const PortPauseRow* r = presetsFormRow();
    const char* said;
    if (f == NULL || f->act == NULL || r == NULL) {
        return;
    }
    said = f->act(r->id, dir);
    r = presetsFormRow();
    if (said != NULL) {
        psndSFXOn((const char*)0x20014);
    } else {
        psndSFXOn((const char*)0x20012);
    }
    answer(said);
    printf("[s3] badges tab: badge presets -> %s%s\n", r != NULL && r->valueTr != NULL ? r->valueTr : "?",
           said != NULL ? " (kept: it can't change now)" : "");
    fflush(stdout);
}

/* --- Loadout codes (port/include/port/loadout_codes.h) --- */

/* a page opened from this one (the code's picture, the badges missing): B on it comes back here, not to the list */
static const PortPausePage* sChild;

static int childMain(struct WindowWork* wp) {
    const int r = sChild->main(wp);
    if (r == -1) {
        portPauseResumePage(&gPortBadgeLoadouts);
        return 0;
    }
    return r;
}

static void childDisp(struct WindowWork* wp, float x, float y) {
    sChild->disp(wp, x, y);
}

static const char* childHelp(void) {
    return sChild->help != NULL ? sChild->help() : NULL;
}

static const PortPausePage kChild = {NULL, childMain, childDisp, childHelp};

/* the page just opened over this one (portPauseInfoOpen's) made a child of it */
static void adoptChild(void) {
    const PortPausePage* now = portPausePage();
    if (now != NULL && now != &gPortBadgeLoadouts && now != &kChild) {
        sChild = now;
        portPauseResumePage(&kChild);
    }
}

#define MISSING_MAX 64
static PortLoadoutMissing sMissing[MISSING_MAX];
static int sMissingKinds;

static int missingLines(char (*out)[PORT_PAUSE_LINE], int max) {
    int i;
    for (i = 0; i < sMissingKinds && i < max; i++) {
        portLoadoutMissingLine(&sMissing[i], out[i], PORT_PAUSE_LINE);
    }
    return i;
}

static const char* missingHelp(void) {
    return "Not in Mario's bag yet: the loadout keeps them, worn once he has them. \"A + B\" is two badges fused "
           "into one with Fuse badges.";
}

static const PortPauseInfo kMissing = {"Not in Mario's bag", missingLines, NULL, missingHelp, NULL, NULL, 0};

static void shareCode(void) {
    char code[PORT_LOADOUT_CODE_MAX + 1];
    int leftOut = 0;
    if (portLoadoutCodeMake(sSet, code, sizeof(code), &leftOut) <= 0) {
        psndSFXOn((const char*)0x20013);
        answer(leftOut > 0 ? "Badges made with the badge maker are yours alone: this loadout has nothing else to share."
                           : "This loadout is empty: Store worn fills it.");
        return;
    }
    psndSFXOn((const char*)0x20012);
    portDiscoverUsed("loadout_codes");
    printf("[loadout code] loadout %d shared: %s (%d left out)\n", sSet + 1, code, leftOut);
    fflush(stdout);
    answer(leftOut > 0 ? "Code copied. Badges made with the badge maker stay out of it: they're yours alone."
                       : "Code copied: paste it wherever you share it.");
    if (portLoadoutCodeShare(code)) {
        adoptChild(); /* (the picture's page: B comes back here) */
    }
}

/* the text page's Done on Load code */
static void codeTyped(const char* text) {
    int loaded = 0, missingTotal = 0;
    if (text == NULL || text[0] == '\0') {
        return;
    }
    switch (portLoadoutCodeLoad(sSet, text, &loaded, sMissing, MISSING_MAX, &sMissingKinds, &missingTotal)) {
        case PORT_LCODE_OK:
            portDiscoverUsed("loadout_codes");
            if (missingTotal > 0) {
                psndSFXOn((const char*)0x20012);
                snprintf(sAnswer, sizeof(sAnswer), portTrGame("Loaded. Mario's bag hasn't %d of its badges."),
                         missingTotal);
                sSaid = NULL;
                portPauseInfoOpen(&kMissing);
                adoptChild();
            } else {
                psndSFXOn((const char*)0x20038);
                snprintf(sAnswer, sizeof(sAnswer), portTrGame("Loaded: %d badges, every one in Mario's bag."), loaded);
                sSaid = NULL;
            }
            return;
        case PORT_LCODE_NEWER:
            psndSFXOn((const char*)0x20014);
            answer("This code is from a newer Paper Cut: update to load it.");
            break;
        case PORT_LCODE_NO_GAME:
            psndSFXOn((const char*)0x20013);
            answer("No game is being played.");
            break;
        default:
            psndSFXOn((const char*)0x20014);
            answer("That isn't a badge loadout code. Nothing changed.");
            break;
    }
    printf("[loadout code] loadout %d: code refused\n", sSet + 1);
    fflush(stdout);
}

static void loadCode(void) {
    const char* test = getenv("TTYD_LOADOUT_CODE"); /* (tests: the text page opens with this code typed) */
    if (portLoadoutGet(sSet, NULL, 0) > 0 && !sConfirm) {
        sConfirm = 1;
        psndSFXOn((const char*)0x20012);
        answer("Press {A} again: a code replaces this loadout's badges.");
        return;
    }
    sConfirm = 0;
    psndSFXOn((const char*)0x20012);
    answer(NULL);
    portPauseTextOpen("Badge loadout code", test != NULL ? test : "", PORT_LOADOUT_CODE_MAX, PORT_LOADOUT_CODE_CHARS,
                      codeTyped);
}

static void act(int dir) {
    int cost, found;
    if (sRow == builderRow()) {
        if (dir == 0) {
            psndSFXOn((const char*)0x20012);
            portPauseOpenPage(&gPortBadgeBuilder, 0); /* (in this page's place: B there goes back to the list) */
        }
        return;
    }
    if (sRow == presetsRow()) {
        presetsAct(dir); /* (a setting, not this device's files: online and in a replay as its Settings row) */
        return;
    }
    if (held()) {
        psndSFXOn((const char*)0x20013);
        answer("Not during online play or a replay: the loadouts are this device's.");
        return;
    }
    if (!enabled()) {
        int* on = portSettingsFind("badge_loadouts");
        if (dir == 0 && on != NULL) {
            *on = 1;
            portSettingsSave();
            psndSFXOn((const char*)0x20012);
            answer("Badge loadouts are on.");
        }
        return;
    }
    switch (sRow) {
        case ROW_SET:
            sSet = (sSet + (dir != 0 ? dir : 1) + PORT_LOADOUT_COUNT) % PORT_LOADOUT_COUNT;
            sConfirm = 0;
            psndSFXOn((const char*)0x20005);
            answer(NULL);
            return;
        case ROW_WEAR:
            if (dir != 0) {
                return;
            }
            switch (portLoadoutWearNow(sSet, &cost, &found)) {
                case PORT_LOADOUT_WORN:
                    psndSFXOn((const char*)0x20038);
                    snprintf(sAnswer, sizeof(sAnswer), portTrGame("Wearing %d badges, %d BP."), found, cost);
                    sSaid = NULL;
                    return;
                case PORT_LOADOUT_TOO_MANY_BP:
                    psndSFXOn((const char*)0x20014);
                    snprintf(sAnswer, sizeof(sAnswer), portTrGame("Needs %d BP: more than Mario has. Nothing changed."),
                             cost);
                    sSaid = NULL;
                    return;
                case PORT_LOADOUT_EMPTY:
                    psndSFXOn((const char*)0x20013);
                    answer("This loadout is empty: Store worn fills it.");
                    return;
                default:
                    psndSFXOn((const char*)0x20013);
                    answer("No game is being played.");
                    return;
            }
        case ROW_STORE: {
            int stored;
            if (dir != 0) {
                return;
            }
            if (portLoadoutGet(sSet, NULL, 0) > 0 && !sConfirm) {
                sConfirm = 1;
                psndSFXOn((const char*)0x20012);
                answer("Press {A} again to store the badges worn now in this loadout.");
                return;
            }
            stored = portLoadoutStore(sSet);
            sConfirm = 0;
            psndSFXOn((const char*)0x20012);
            snprintf(sAnswer, sizeof(sAnswer), portTrGame("Stored: %d badges."), stored);
            sSaid = NULL;
            if (stored > 0) { /* the Playbill (port/playbill.h): a loadout saved, the badge features' rank 1 */
                portModeGoal(PB_BADGES, "loadout");
                portModeRank(PB_BADGES, 1);
            }
            return;
        }
        case ROW_RENAME:
            if (dir == 0) {
                char name[PORT_LOADOUT_NAME];
                portLoadoutGet(sSet, name, sizeof(name));
                psndSFXOn((const char*)0x20012);
                portPauseTextOpen("Rename", name, PORT_LOADOUT_NAME - 1, PORT_PAUSE_CHARS_NAME, renamed);
            }
            return;
        case ROW_SHARE:
            if (dir == 0) {
                shareCode();
            }
            return;
        case ROW_LOAD:
            if (dir == 0) {
                loadCode();
            }
            return;
    }
}

static int rows(void) {
    return ownRows() + (builderRow() >= 0) + (presetsRow() >= 0);
}

static void open(int arg) {
    (void)arg;
    sRow = 0;
    sConfirm = 0;
    answer(NULL);
}

/* the mouse and touch: the row under the pointer chosen; a tap on the chosen one is A */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0 || gx < PANEL_X || gx > PANEL_X + PANEL_W) {
        return 0;
    }
    for (i = 0; i < rows(); i++) {
        const f32 y = rowY(i) - 9.0f;
        if (gy <= y + ROW_STEP / 2 && gy > y - ROW_STEP / 2) {
            if (i == sRow) {
                return kind == 1;
            }
            sRow = i;
            sConfirm = 0;
            answer(NULL);
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

static int pageMain(struct WindowWork* wp) {
    if (portPausePage() != &gPortBadgeLoadouts) {
        return 0; /* (the text page has the pad: Rename) */
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        return -1;
    }
    if (rows() <= 0) {
        return -1; /* (nothing left on it: the builder turned off meanwhile) */
    }
    if (sRow >= rows()) {
        sRow = 0;
    }
    if (pointer() || (wp->buttonTrg & PAD_BUTTON_A)) {
        act(0);
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        const int n = rows();
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? n - 1 : 1)) % n;
        sConfirm = 0;
        answer(NULL);
        psndSFXOn((const char*)0x20005);
    } else if ((wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) &&
               (sRow == presetsRow() || (sRow == ROW_SET && full()))) {
        act((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
    }
    return 0;
}

static const char* rowLabel(int row) {
    static const char* const kLabels[ROWS_MOST] = {"Loadout", "Wear", "Store worn", "Rename", "Share as code", "Load code"};
    if (row == builderRow()) {
        return "Fuse badges";
    }
    if (row == presetsRow()) {
        return PRESETS_SECTION;
    }
    if (held()) {
        return "Not during online play or a replay";
    }
    if (!enabled()) {
        return "Turn on Badge loadouts";
    }
    return kLabels[row];
}

static const char* rowNote(int row) {
    static const char* const kNotes[ROWS_MOST] = {
        "Left and right: the file's four loadouts.",
        "Wears this loadout in place of the badges worn now, when Mario's BP covers it.",
        "This loadout becomes the badges worn now.",
        "{A} types its name.",
        "Copies this loadout as a short code to paste wherever you share it.",
        "{A} types or pastes a friend's code: it becomes this loadout. Badges Mario doesn't have are listed.",
    };
    if (row == builderRow()) {
        return "Combine two badges into one that does both, or split one back.";
    }
    if (row == presetsRow()) {
        /* (the Settings row's own note) */
        const PortPauseRow* r = presetsFormRow();
        return r != NULL && r->note != NULL ? r->note : "Badge presets";
    }
    if (held()) {
        return "The loadouts are this device's: they wait until the online game or the replay is over.";
    }
    if (!enabled()) {
        return "Named sets of badges, worn in one press. Kept beside the save, not in it.";
    }
    return kNotes[row];
}

static void pageDisp(struct WindowWork* wp, float x, float y) {
    int i;
    /* the Start menu's own inset panel, not a flat cream box */
    winKirinukiGX(wp, 0, x - 270.0f, y + PORT_PAGE_PANEL_TOP, 540.0f, PORT_PAGE_PANEL_H);
    /* the hand at the chosen row (it stayed up at the tab) */
    wp->helpTgtX = PANEL_X + 4.0f;
    wp->helpTgtY = rowY(sRow) - 10.0f;
    text(x + PANEL_X + 10.0f, y + PANEL_TOP - 6.0f, PANEL_W - 20.0f, 0.8f * GROW, kBlue,
         portTrGame(loadoutsLab() ? "Badge loadouts" : "Fuse badges"), 0);
    for (i = 0; i < rows(); i++) {
        const f32 ry = y + rowY(i);
        GXColor c = kInk; /* (every available row in ink, as the game's lists: grey is for rows that can't be chosen) */
        if (i == presetsRow()) {
            /* (the preset in place, or Custom, on the right; grey while console-accurate mode keeps it) */
            const PortPauseRow* r = presetsFormRow();
            if (r != NULL && (r->flags & PORT_PAUSE_ROW_DIM)) {
                c = kGrey;
            }
            text(x + PANEL_X + PANEL_W - 10.0f, ry, PANEL_W - 250.0f, 0.75f * GROW, c, presetsValue(r), 1);
        }
        text(x + PANEL_X + 30.0f, ry, 200.0f, 0.75f * GROW, c, portTrGame(rowLabel(i)), 0);
        if (i == ROW_SET && full()) {
            char raw[PORT_LOADOUT_NAME], name[64], value[128];
            int found = 0;
            const int count = portLoadoutGet(sSet, raw, sizeof(raw));
            const int cost = portLoadoutCost(sSet, &found);
            portTextForGame(raw[0] != '\0' ? raw : "-", name, sizeof(name));
            char num[8];
            const size_t nameLen = strlen(name);
            size_t numLen;
            snprintf(num, sizeof(num), "%d", sSet + 1);
            numLen = strlen(num);
            if (count > 0 && nameLen > numLen && strcmp(name + nameLen - numLen, num) == 0) {
                /* (a name that ends in its number, "Loadout 1", no "1." before it: it read "1. Loadout 1") */
                snprintf(value, sizeof(value), portTrGame("%s: %d badges, %d BP"), name, count, cost);
            } else if (count > 0) {
                snprintf(value, sizeof(value), portTrGame("%d. %s: %d badges, %d BP"), sSet + 1, name, count, cost);
            } else {
                snprintf(value, sizeof(value), portTrGame("%d. (empty)"), sSet + 1);
            }
            text(x + PANEL_X + PANEL_W - 10.0f, ry, PANEL_W - 250.0f, 0.75f * GROW, c, value, 1);
        }
    }
}

static const char* pageHelp(void) {
    char buf[256];
    snprintf(buf, sizeof(buf), "%s", sAnswer[0] != '\0' ? sAnswer : portTrGame(sSaid != NULL ? sSaid : rowNote(sRow)));
    portPauseWrap(buf, sHelp, sizeof(sHelp)); /* (the help box's wrap: shorter lines when the R page mark shows) */
    return sHelp;
}

const PortPausePage gPortBadgeLoadouts = {open, pageMain, pageDisp, pageHelp};

/* --- the Badges page's own Loadouts button
 *
 * A button of the page's own (not a hint leading to a submenu): the kit's key (the game's small
 * window, the chosen cream while the hand is on it) with the X button's picture and the word, in the strip over
 * the list's window, from its left edge beside the All Badges tab. Nothing of the game's is there at any BP (the
 * old "{X} Loadouts" hint under the BP panel ran into its pips past 60 BP). Up from All Badges (or down from
 * Equipped Badges) puts the hand on it, A opens the page, X anywhere on the page is its shortcut; the mouse's
 * pointer over it chooses it, a click or a tap opens. */

#define BTN_X_GC (-96.0f) /* left: the list window's edge, 4 in (win_badge.c's winKirinukiGX at x - 100) */
#define BTN_TOP_GC 162.0f /* under the page's top edge; the list window starts at 140 */
/* the place this frame: the game's page's, or the one the remake's page asked for (portBadgeLoadoutsButtonPlace) */
static f32 sBtnX = BTN_X_GC, sBtnTop = BTN_TOP_GC;
#define BTN_X sBtnX
#define BTN_TOP sBtnTop

void portBadgeLoadoutsButtonPlace(int moved, float left, float top) {
    sBtnX = moved ? left : BTN_X_GC;
    sBtnTop = moved ? top : BTN_TOP_GC;
}
#define BTN_H 21.0f
#define BTN_TEXT 0.62f
#define BTN_MAX_W 230.0f

static const char* buttonLabel(void) {
    return portTrGame(loadoutsLab() ? "{X} Loadouts" : "{X} Fuse badges");
}

static f32 buttonW(void) {
    const f32 iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    const f32 textWas = portButtonsGameTextScale(BTN_TEXT);
    f32 w = (f32)FontGetMessageWidth(buttonLabel()) * BTN_TEXT + 20.0f;
    portButtonsGameTextScale(textWas);
    portButtonsGameIconScale(iconWas);
    return w < 96.0f ? 96.0f : w > BTN_MAX_W ? BTN_MAX_W : w;
}

void portBadgeLoadoutsButton(float xo, float yo, int chosen) {
    f32 iconWas, w;
    if (!portBadgeLoadoutsPageOn()) {
        return;
    }
    w = buttonW();
    portUiKey(xo + BTN_X, yo + BTN_TOP, w, BTN_H, chosen, 0xFF);
    iconWas = portButtonsGameIconScale(PORT_UI_KEY_ICON);
    text(xo + BTN_X + 10.0f, yo + BTN_TOP - 2.0f, w - 20.0f, BTN_TEXT, kInk, buttonLabel(), 0);
    portButtonsGameIconScale(iconWas);
}

void portBadgeLoadoutsButtonHand(float* x, float* y) {
    *x = BTN_X - 8.0f; /* (the hand left of the key, its finger at the edge: on the X picture it hid it) */
    *y = BTN_TOP - BTN_H / 2;
}

/* the pointer on the button this frame: 1 moved onto it (choose it), 2 clicked or tapped (open), else 0; the box
 * a little taller than drawn for a finger (to the page's top edge and onto the list window's empty top margin,
 * never its rows) */
int portBadgeLoadoutsButtonPoint(void) {
    f32 gx, gy, w;
    int kind;
    if (!portBadgeLoadoutsPageOn() || (kind = portMenuPoint(&gx, &gy)) == 0) {
        return 0;
    }
    w = buttonW();
    if (gx < BTN_X - 4.0f || gx > BTN_X + w + 4.0f || gy > BTN_TOP + 4.0f || gy < BTN_TOP - BTN_H - 6.0f) {
        return 0;
    }
    return kind == 1 ? 2 : 1;
}

/* tests (flows_pc.c's "prow:NAME" / "btn:loadouts"): a row by its English label, or the Badges page's button, its
 * middle in game units as pointer() and the button's tap read them */
int portBadgeLoadoutsRowAt(const char* want, float* gx, float* gy) {
    int i;
    for (i = 0; i < rows(); i++) {
        if (strcmp(rowLabel(i), want) == 0) {
            *gx = PANEL_X + 100.0f;
            *gy = rowY(i) - 9.0f;
            return 1;
        }
    }
    return 0;
}

int portBadgeLoadoutsButtonAt(float* gx, float* gy) {
    if (!portBadgeLoadoutsPageOn()) {
        return 0;
    }
    *gx = BTN_X + buttonW() / 2;
    *gy = BTN_TOP - BTN_H / 2;
    return 1;
}

/* the help box's line while the hand is on the button: a message of its own (the game's help box shows messages),
 * made again when the language changes */
const char* portBadgeLoadoutsButtonMsg(void) {
    static int sLang = -1, sLab = -1;
    const int lang = portTrLanguage();
    if (lang != sLang || loadoutsLab() != sLab) {
        char utf8[512];
        sLang = lang;
        sLab = loadoutsLab();
        portTextFromGame(portTrGame(sLab ? "Saved sets of badges: wear one in a press, store the badges worn, or "
                                           "rename one."
                                         : "Combine two badges into one that does both, or split one back."),
                         utf8, sizeof(utf8));
        portModsSetMessage("pc_badge_loadouts_btn", portGameLayout(utf8, 30, 0));
    }
    return "pc_badge_loadouts_btn";
}

/* ====================================================================================================================
 * The game's tabs' own keys and lists (port/include/port/gametabs3.h; the 0.6.0 settings plan 2.1, 2.4):
 * the kit's key for a page of the Start menu, and the two short lists a key opens (the Mario tab's Play as, the
 * Party tab's Partner sets). Kept here with the Badges page's own key, whose look and pointer box they share.
 * ================================================================================================================== */

/* --- the tests' taps: each key and list row drawn names its middle (the page unslid) --- */
#define TAB3_TARGETS 20
#define TAB3_TARGET_FRAMES 3u /* a target not drawn for this many frames is gone */
static struct {
    char name[24];
    f32 gx, gy;
    u32 frame;
} sTab3Targets[TAB3_TARGETS];

static void tab3Target(const char* name, f32 gx, f32 gy) {
    int i, at = -1;
    for (i = 0; i < TAB3_TARGETS; i++) {
        if (strcmp(sTab3Targets[i].name, name) == 0) {
            at = i;
            break;
        }
        if (at < 0 && sTab3Targets[i].name[0] == '\0') {
            at = i;
        }
    }
    if (at < 0) {
        return;
    }
    snprintf(sTab3Targets[at].name, sizeof(sTab3Targets[at].name), "%s", name);
    sTab3Targets[at].gx = gx;
    sTab3Targets[at].gy = gy;
    sTab3Targets[at].frame = gp->retraceCount;
}

int portTab3TargetAt(const char* name, float* gx, float* gy) {
    int i;
    for (i = 0; i < TAB3_TARGETS; i++) {
        if (sTab3Targets[i].name[0] != '\0' && strcmp(sTab3Targets[i].name, name) == 0) {
            if (gp->retraceCount - sTab3Targets[i].frame > TAB3_TARGET_FRAMES) {
                return 0;
            }
            *gx = sTab3Targets[i].gx;
            *gy = sTab3Targets[i].gy;
            return 1;
        }
    }
    return 0;
}

/* --- a key --- */

/* a key's words without the "..." of a name that opens a page ("Wardrobe...", no "..." on labels;
 * the names in the code and the 12 languages keep theirs, cut here as they are drawn) */
static const char* tab3KeyWords(const char* t) {
    static char sWords[4][128];
    static int sAt;
    const size_t n = t != NULL ? strlen(t) : 0;
    char* out;
    if (n <= 3 || n - 3 >= sizeof(sWords[0]) || strcmp(t + n - 3, "...") != 0) {
        return t;
    }
    out = sWords[sAt++ & 3];
    memcpy(out, t, n - 3);
    out[n - 3] = '\0';
    return out;
}

float portTab3KeyWidth(const char* t, float least, float most) {
    const f32 iconWas = portButtonsGameIconScale(PORT_TAB3_KEY_ICON);
    const f32 textWas = portButtonsGameTextScale(PORT_TAB3_KEY_TEXT);
    f32 w = (f32)FontGetMessageWidth(tab3KeyWords(t)) * PORT_TAB3_KEY_TEXT + 2.0f * PORT_TAB3_KEY_PAD;
    portButtonsGameTextScale(textWas);
    portButtonsGameIconScale(iconWas);
    return w < least ? least : w > most ? most : w;
}

void portTab3KeyDraw(float xo, float yo, float x, float top, float w, float h, const char* t, int chosen, int dim,
                     const char* name) {
    const f32 iconWas = portButtonsGameIconScale(PORT_TAB3_KEY_ICON);
    portUiKey(xo + x, yo + top, w, h, chosen, 0xFF);
    text(xo + x + PORT_TAB3_KEY_PAD, yo + top - 2.0f, w - 2.0f * PORT_TAB3_KEY_PAD, PORT_TAB3_KEY_TEXT,
         dim ? kGrey : kInk, tab3KeyWords(t), 0);
    portButtonsGameIconScale(iconWas);
    if (name != NULL) {
        tab3Target(name, x + w / 2, top - h / 2);
    }
}

/* (the box a little larger than drawn, for a finger: as the Loadouts key's) */
int portTab3KeyPoint(float x, float top, float w, float h) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    if (kind == 0 || gx < x - 4.0f || gx > x + w + 4.0f || gy > top + 4.0f || gy < top - h - 4.0f) {
        return 0;
    }
    return kind == 1 ? 2 : 1;
}

void portTab3KeyHand(float x, float top, float h, float* hx, float* hy) {
    *hx = x - 8.0f; /* (left of the key, its finger at the edge) */
    *hy = top - h / 2;
}

/* a help message per English text (the help box shows messages by their tag): made the first time it is asked for
 * and again when the language changes */
#define TAB3_MSGS 24
const char* portTab3Msg(const char* tag, const char* english) {
    static struct {
        const char* english;
        int lang;
        char tag[20];
    } sMade[TAB3_MSGS];
    static int sNext;
    const int lang = portTrLanguage();
    int i, at = -1;
    (void)tag; /* (one tag a text: a tag whose text changed under it would keep the help box's old lines) */
    if (english == NULL) {
        english = "";
    }
    for (i = 0; i < TAB3_MSGS; i++) {
        if (sMade[i].english == english) {
            at = i;
            break;
        }
    }
    if (at < 0) {
        at = sNext;
        sNext = (sNext + 1) % TAB3_MSGS;
        sMade[at].english = english;
        sMade[at].lang = -1;
        snprintf(sMade[at].tag, sizeof(sMade[at].tag), "pc_s3_help_%02d", at);
    }
    if (sMade[at].lang != lang) {
        sMade[at].lang = lang;
        /* (portTrMessage: no Play as swap here; msgSearch puts the pick's name in once, as it looks the message up) */
        portModsSetMessage(sMade[at].tag, portGameLayout(portTrMessage(english), 30, 0));
    }
    return sMade[at].tag;
}

/* --- a Settings row that is a choice made of other settings (Play as, Brothers mode, Paper Mario 64 partners): the
 * page's own control for it, found by its copy's address among the controls shown now (NULL: Settings shows no such
 * row now). Changing it is the Settings tab's own way (pause_settings_aurora.c's change): the copy written, then
 * portSettingsApply, which calls the row's setter, and portSettingsSave. --- */
#define TAB3_CONTROLS 1024 /* (pause_settings_aurora.c's MAX_ROWS) */
#define TAB3_CONTROLS_FRAMES 20u /* the list of controls is read again this often while a key asks */
static PortSettingsControl sTab3Controls[TAB3_CONTROLS];
static int sTab3ControlN = -1;
static u32 sTab3ControlFrame;

int portConsoleAccurateLockedValue(unsigned flags, const int* value); /* console_accurate.cpp */
const char* portConsoleAccurateWhy(const char* key, const int* value); /* console_accurate.cpp */

static const PortSettingsControl* tab3Choice(const char* id) {
    const int* v = portSettingsChoiceOfValue(id);
    int i;
    if (v == NULL) {
        return NULL;
    }
    if (sTab3ControlN < 0 || gp->retraceCount - sTab3ControlFrame > TAB3_CONTROLS_FRAMES) {
        sTab3ControlN = portSettingsControls(sTab3Controls, TAB3_CONTROLS);
        sTab3ControlFrame = gp->retraceCount;
    }
    for (i = 0; i < sTab3ControlN; i++) {
        if (sTab3Controls[i].value == v && sTab3Controls[i].kind == 1 && sTab3Controls[i].choices != NULL &&
            sTab3Controls[i].count > 0) {
            return &sTab3Controls[i];
        }
    }
    return NULL;
}

/* why the row can't change now (English), NULL when it can: the Settings tab's two checks, in its order */
static const char* tab3Locked(const PortSettingsControl* c) {
    if (portConsoleAccurateLockedValue(c->flags, c->value)) {
        const char* why = portConsoleAccurateWhy(NULL, c->value);
        return why != NULL ? why : "Console-accurate mode is on: rules that change play stay as the original's.";
    }
    return portSettingWhyLocked(c->value);
}

static void tab3SetChoice(const PortSettingsControl* c, int v) {
    *c->value = v;
    portSettingsApply();
    portSettingsSave();
    sTab3ControlN = -1; /* (what Settings shows may follow it: read again) */
}

static int tab3Key(const char* key) {
    const int* v = portSettingsFind(key);
    return v != NULL ? *v : 0;
}

const char* portTab3PlayAsText(void) {
    static char sText[112];
    const PortSettingsControl* c = tab3Choice("play_as");
    int v;
    if (c == NULL) {
        return NULL;
    }
    v = *c->value < 0 ? 0 : *c->value >= c->count ? c->count - 1 : *c->value;
    snprintf(sText, sizeof(sText), "%s: %s", portTrGameNoPlayAs("Play as"), portTrGameNoPlayAs(c->choices[v]));
    return sText;
}

int portDressUpOn(void) {
    const int* v = portSettingsDeclare("dress_up", 1, 0, 1);
    return v == NULL || *v != 0;
}

int portTab3PlayAsLocked(void) {
    const PortSettingsControl* c = tab3Choice("play_as");
    return c != NULL && tab3Locked(c) != NULL;
}

/* --- the lists --- */
#define TAB3_LIST_W0 300.0f    /* the game's moves window (winWazaGX: its dotted line at 0.75 of the way across) */
#define TAB3_LIST_X0 (-150.0f) /* its left: centred on the page */
#define TAB3_LIST_TOP0 132.0f  /* its top */
/* a game's card on the Party page: in the moves window's own place (win_party.c's winWazaGX, right of the
   partners' wheel, under the HP box), never over the page's keys, the HP box or the wheel */
#define TAB3_CARD_W 260.0f
#define TAB3_CARD_X (-5.0f)
#define TAB3_CARD_TOP 50.0f
#define TAB3_LIST_CARD (sTab3List >= PORT_TAB3_LIST_GAME_TTYD && sTab3List <= PORT_TAB3_LIST_GAME_SS)
#define TAB3_LIST_W (TAB3_LIST_CARD ? TAB3_CARD_W : TAB3_LIST_W0)
#define TAB3_LIST_X (TAB3_LIST_CARD ? TAB3_CARD_X : TAB3_LIST_X0)
#define TAB3_LIST_TOP (TAB3_LIST_CARD ? TAB3_CARD_TOP : TAB3_LIST_TOP0)
#define TAB3_LIST_HEAD 38.0f   /* from its top to the first row's letters (the header strip is 32) */
#define TAB3_LIST_FOOT 20.0f   /* under the last row's step */
#define TAB3_LIST_STEP 26.0f   /* a row (the Party page's moves' step) */
#define TAB3_LIST_ROWS_ROOM 190.0f /* the rows' most: closer rows past this, so the window ends over the help box */
#define TAB3_LIST_TEXT 0.8f
#define TAB3_LIST_MAX 10

enum { T3_PICK, T3_BROTHERS, T3_TTYD, T3_PM64, T3_PIXLS, T3_SS };
typedef struct Tab3Row {
    int kind, arg;
    char label[72], value[40];
    int mark;         /* the one in place (a pick): in red */
    const char* why;  /* why it can't change now (English), NULL */
    const char* note; /* its help (English) */
} Tab3Row;

static int sTab3List;         /* PORT_TAB3_LIST_* */
static int sTab3Row;          /* the row chosen */
static int sTab3Changed;      /* a setting changed since portTab3ListChanged was asked */
static const char* sTab3Said; /* the last answer (English), in the help box until the row changes */
static const char* sTab3GameSaid; /* the last answer of a games' key (portTab3GamePress), of game sTab3GameSaidOf */
static int sTab3GameSaidOf;
static Tab3Row sTab3Rows[TAB3_LIST_MAX];

static const char kTab3Pm64Needs[] = "Needs your own Paper Mario 64: link it under Your games.";
static const char kTab3SpmNeeds[] = "Needs your own Super Paper Mario: link it under Your games."; /* (pixls.cpp's) */
static const char kTab3SsNeeds[] = "Needs your own Sticker Star: link it under Your games.";
static const char kTab3SsLab[] = "Kersti is turned off: Settings, Games and mods, Sticker Star, Kersti.";
static const char kTab3TtydAlways[] = "Thousand-Year Door partners are always here.";
static const char kTab3OwnHeld[] = "This one is this device's own (its files, controllers or screen): it waits until the "
                                   "online game or the replay is over."; /* (pause_settings_aurora.c's kOwnNote) */

static void tab3RowText(Tab3Row* r, const char* label, const char* value) {
    snprintf(r->label, sizeof(r->label), "%s", label);
    snprintf(r->value, sizeof(r->value), "%s", value != NULL ? value : "");
}

/* The Party tab's games (src/window/win_party.c's strip: 0 Thousand-Year Door, 1 Paper Mario 64, 2 Super Paper
 * Mario): the switch of each game's partners, as its tab's key and its card show it. The Thousand-Year Door's are
 * always on (grey, saying so); the others are the Settings rows Paper Mario 64 partners and Pixls, grey with what
 * they need while their game isn't linked. */
static const char* const kTab3GameNames[4] = {"Thousand-Year Door", "Paper Mario 64", "Super Paper Mario",
                                              "Sticker Star"};
static void tab3GameRow(int game, Tab3Row* r) {
    r->arg = 0;
    r->mark = 0;
    if (game == 1) {
        const PortSettingsControl* c = tab3Choice("pm64_partners_join");
        r->kind = T3_PM64;
        r->why = portPm64Linked() == PM64_NONE || c == NULL ? kTab3Pm64Needs : tab3Locked(c);
        r->note = "Goombario, Kooper and the others, each in a partner's place: {Y} on this page puts one on. "
                  "{A} turns them on or off.";
        tab3RowText(r, portTrGame("Partners"),
                    portTrGame((c != NULL ? *c->value > 0 : tab3Key("pm64_partners") != 0) ? "On" : "Off"));
    } else if (game == 2) {
        const int* pixls = portSettingsFind("pixls");
        r->kind = T3_PIXLS;
        r->why = !portSpmLinked() || pixls == NULL ? kTab3SpmNeeds : portSettingWhyLocked(pixls);
        r->note = "Super Paper Mario's Pixls, each in a partner's place: {Y} on this page puts one on. {A} turns "
                  "them on or off.";
        tab3RowText(r, portTrGame("Pixls"), portTrGame(pixls != NULL && *pixls != 0 ? "On" : "Off"));
    } else if (game == 3) {
        /* (Sticker Star's tab: Kersti at Mario's shoulder, the Settings row "ss_kersti" itself) */
        const int* v;
        portSsKerstiDeclare();
        v = portSettingsFind("ss_kersti");
        r->kind = T3_SS;
        r->why = !portSsOn() || v == NULL ? kTab3SsNeeds : !portLabOn("ss_kersti") ? kTab3SsLab : portSettingWhyLocked(v);
        r->note = "Kersti from your own Sticker Star floats at Mario's shoulder: ask her about the room, the people "
                  "and the foes. {A} turns her on or off.";
        tab3RowText(r, portTrGame("Kersti"), portTrGame(v != NULL && *v != 0 ? "On" : "Off"));
    } else {
        r->kind = T3_TTYD;
        r->why = kTab3TtydAlways;
        r->note = kTab3TtydAlways;
        tab3RowText(r, portTrGame("Partners"), portTrGame("On"));
    }
}

/* the list's rows as they are now */
static int tab3Build(void) {
    int n = 0, i;
    if (sTab3List == PORT_TAB3_LIST_PLAY_AS) {
        const PortSettingsControl* c = tab3Choice("play_as");
        const PortSettingsControl* b;
        if (c != NULL) {
            const char* why = tab3Locked(c);
            for (i = 0; i < c->count && n < TAB3_LIST_MAX - 1; i++) {
                Tab3Row* r = &sTab3Rows[n];
                if (portSettingChoiceOff(c->value, i) != NULL) {
                    continue;
                }
                r->kind = T3_PICK;
                r->arg = i;
                r->mark = *c->value == i;
                r->why = why;
                r->note = "{A} plays as this hero from now on.";
                tab3RowText(r, portTrGameNoPlayAs(c->choices[i]), NULL);
                n++;
            }
        }
        b = tab3Choice("brothers_mode_choice");
        if (b != NULL && n < TAB3_LIST_MAX) {
            Tab3Row* r = &sTab3Rows[n++];
            const int v = *b->value < 0 ? 0 : *b->value >= b->count ? b->count - 1 : *b->value;
            r->kind = T3_BROTHERS;
            r->arg = 0;
            r->mark = 0;
            r->why = tab3Locked(b);
            /* (its choice in words: the value's column holds On or Off) */
            r->note = v > 0 ? b->choices[v]
                            : "Luigi joins as a second hero, for player 2 or following along. {A} changes it. Play "
                              "as waits while it is on.";
            tab3RowText(r, portTrGame("Brothers mode"), portTrGame(v > 0 ? "On" : "Off"));
        }
    } else if (sTab3List >= PORT_TAB3_LIST_GAME_TTYD && sTab3List <= PORT_TAB3_LIST_GAME_SS) {
        tab3GameRow(sTab3List - PORT_TAB3_LIST_GAME_TTYD, &sTab3Rows[n++]);
    }
    return n;
}

static f32 tab3Step(int n) {
    return n > 1 && TAB3_LIST_STEP * (f32)n > TAB3_LIST_ROWS_ROOM ? TAB3_LIST_ROWS_ROOM / (f32)n : TAB3_LIST_STEP;
}

/* row i's letters' top (the page unslid) */
static f32 tab3RowTop(int i, int n) {
    return TAB3_LIST_TOP - TAB3_LIST_HEAD - tab3Step(n) * (f32)i;
}

void portTab3ListOpen(int which) {
    sTab3List = which;
    sTab3Row = 0;
    sTab3Said = NULL;
    sTab3GameSaid = NULL;
    sTab3ControlN = -1;
    if (which == PORT_TAB3_LIST_PLAY_AS) {
        /* (the hand starts on the hero in place) */
        int i;
        const int n = tab3Build();
        for (i = 0; i < n; i++) {
            if (sTab3Rows[i].mark) {
                sTab3Row = i;
            }
        }
    }
}

static void tab3Act(int dir);

const char* portTab3GameKey(int game, const char** help, int* grey) {
    static char text[120];
    Tab3Row r;
    if (game < 0 || game > 3) {
        game = 0;
    }
    tab3GameRow(game, &r);
    snprintf(text, sizeof(text), "%s: %s", r.label, r.value);
    if (help != NULL) {
        *help = sTab3GameSaid != NULL && sTab3GameSaidOf == game ? sTab3GameSaid : r.why != NULL ? r.why : r.note;
    }
    if (grey != NULL) {
        *grey = r.why != NULL;
    }
    return text;
}

int portTab3GamePress(int game) {
    const int wasList = sTab3List, wasRow = sTab3Row;
    const char* wasSaid = sTab3Said;
    int changed;
    if (game < 0 || game > 3) {
        return 0;
    }
    /* (the card's own act on the game's one row, the list put back after: a key's press, no card up) */
    sTab3List = PORT_TAB3_LIST_GAME_TTYD + game;
    (void)tab3Build();
    sTab3Row = 0;
    sTab3Said = NULL;
    sTab3Changed = 0;
    tab3Act(0);
    changed = sTab3Changed;
    sTab3Changed = 0;
    sTab3GameSaid = sTab3Said;
    sTab3GameSaidOf = game;
    sTab3List = wasList;
    sTab3Row = wasRow;
    sTab3Said = wasSaid;
    return changed;
}

const char* portTab3GameName(int game) {
    return kTab3GameNames[game >= 0 && game <= 3 ? game : 0];
}

void portTab3TargetSet(const char* name, float gx, float gy) {
    tab3Target(name, gx, gy);
}

int portTab3ListUp(void) {
    return sTab3List;
}

int portTab3ListChanged(void) {
    const int was = sTab3Changed;
    sTab3Changed = 0;
    return was;
}

static void tab3Cant(const char* tabName, const char* what, const char* why) {
    psndSFXOn((const char*)0x20014);
    sTab3Said = why;
    printf("[s3] %s tab: %s kept (%s)\n", tabName, what, why);
    fflush(stdout);
}

/* A (dir 0), left (-1) or right (1) on the chosen row */
static void tab3Act(int dir) {
    const Tab3Row* r = &sTab3Rows[sTab3Row];
    switch (r->kind) {
        case T3_PICK: {
            const PortSettingsControl* c = tab3Choice("play_as");
            if (dir != 0 || c == NULL) {
                return;
            }
            if (r->why != NULL) {
                tab3Cant("mario", "play as", r->why);
                return;
            }
            tab3SetChoice(c, r->arg);
            psndSFXOn((const char*)0x20012);
            printf("[s3] mario tab: play as -> %s (playable_luigi=%d)\n", c->choices[r->arg], tab3Key("playable_luigi"));
            fflush(stdout);
            sTab3Changed = 1;
            sTab3List = PORT_TAB3_LIST_NONE; /* (a pick list: chosen, and it closes) */
            return;
        }
        case T3_BROTHERS: {
            const PortSettingsControl* b = tab3Choice("brothers_mode_choice");
            int v;
            if (b == NULL) {
                return;
            }
            if (r->why != NULL) {
                tab3Cant("mario", "brothers mode", r->why);
                return;
            }
            v = (*b->value + (dir != 0 ? dir : 1) + b->count) % b->count;
            tab3SetChoice(b, v);
            psndSFXOn((const char*)0x20012);
            sTab3Said = v >= 0 && v < b->count ? b->choices[v] : NULL; /* (the choice in words, in the help box) */
            printf("[s3] mario tab: brothers mode -> %d (brothers_mode=%d)\n", v, tab3Key("brothers_mode"));
            fflush(stdout);
            sTab3Changed = 1;
            return;
        }
        case T3_TTYD:
            tab3Cant("party", "thousand-year door", r->why != NULL ? r->why : kTab3TtydAlways);
            return;
        case T3_PM64: {
            const PortSettingsControl* c = tab3Choice("pm64_partners_join");
            int v;
            if (r->why != NULL || c == NULL) {
                tab3Cant("party", "paper mario 64 partners", r->why != NULL ? r->why : kTab3Pm64Needs);
                return;
            }
            /* (the row is a choice of how they join: off, or back on the way they joined before, as its own getter
               reads it from pm64_met_all and pm64_join) */
            v = *c->value > 0 ? 0 : tab3Key("pm64_met_all") != 0 ? 3 : tab3Key("pm64_join") != 0 ? 1 : 2;
            if (v >= c->count) {
                v = c->count - 1;
            }
            tab3SetChoice(c, v);
            psndSFXOn((const char*)0x20012);
            sTab3Said = NULL;
            printf("[s3] party tab: paper mario 64 partners -> %d (pm64_partners=%d)\n", v > 0,
                   tab3Key("pm64_partners"));
            fflush(stdout);
            sTab3Changed = 1;
            return;
        }
        case T3_PIXLS: {
            /* (a row of the Link your games form: that form's own act, which is its setter) */
            const PortPauseForm* f = formBySection("Link your games");
            const PortPauseRow* row;
            const char* said;
            if (r->why != NULL) {
                tab3Cant("party", "pixls", r->why);
                return;
            }
            if (f != NULL && (f->flags & PORT_PAUSE_FORM_OWN) && portReplayActive()) {
                tab3Cant("party", "pixls", kTab3OwnHeld);
                return;
            }
            row = formRow(f, "Pixls");
            if (row == NULL || f->act == NULL) {
                tab3Cant("party", "pixls", kTab3SpmNeeds);
                return;
            }
            said = f->act(row->id, 0);
            if (said != NULL) {
                tab3Cant("party", "pixls", said);
                return;
            }
            psndSFXOn((const char*)0x20012);
            sTab3Said = NULL;
            printf("[s3] party tab: pixls -> %d\n", tab3Key("pixls"));
            fflush(stdout);
            sTab3Changed = 1;
            return;
        }
        case T3_SS: {
            /* (the Settings row's own value: one switch for Kersti, wherever it is turned) */
            int* v = portSettingsFind("ss_kersti");
            if (r->why != NULL || v == NULL) {
                tab3Cant("party", "kersti", r->why != NULL ? r->why : kTab3SsNeeds);
                return;
            }
            *v = *v != 0 ? 0 : 1;
            portSettingsApply();
            portSettingsSave();
            sTab3ControlN = -1;
            psndSFXOn((const char*)0x20012);
            sTab3Said = NULL;
            printf("[s3] party tab: kersti -> %d\n", *v);
            fflush(stdout);
            sTab3Changed = 1;
            return;
        }
    }
}

/* the mouse and touch: the row under the pointer chosen; a click or tap on the chosen one is A */
static int tab3ListPointer(int n) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    const f32 step = tab3Step(n);
    int i;
    if (kind == 0 || gx < TAB3_LIST_X || gx > TAB3_LIST_X + TAB3_LIST_W) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        const f32 y = tab3RowTop(i, n) - 9.0f;
        if (gy <= y + step / 2 && gy > y - step / 2) {
            if (i == sTab3Row) {
                return kind == 1;
            }
            sTab3Row = i;
            sTab3Said = NULL;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

int portTab3ListMain(struct WindowWork* wp) {
    int n;
    if (sTab3List == PORT_TAB3_LIST_NONE) {
        return 0;
    }
    n = tab3Build();
    if (n <= 0 || (wp->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_START))) {
        psndSFXOn((const char*)0x20013);
        sTab3List = PORT_TAB3_LIST_NONE;
        return 1;
    }
    if (sTab3Row >= n) {
        sTab3Row = n - 1;
    }
    if (tab3ListPointer(n) || (wp->buttonTrg & PAD_BUTTON_A)) {
        tab3Act(0);
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sTab3Row = (sTab3Row + ((wp->dirRep & DEMO_STICK_UP) ? n - 1 : 1)) % n;
        sTab3Said = NULL;
        psndSFXOn((const char*)0x20005);
    } else if ((wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) && sTab3Rows[sTab3Row].kind != T3_PICK) {
        tab3Act((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
    }
    if (sTab3List != PORT_TAB3_LIST_NONE) {
        /* the hand at the chosen row; the help box: the last answer, why it can't change, or the row's note */
        const Tab3Row* r;
        n = tab3Build();
        if (sTab3Row >= n) {
            sTab3Row = n > 0 ? n - 1 : 0;
        }
        r = &sTab3Rows[sTab3Row];
        wp->helpTgtX = TAB3_LIST_X + 8.0f;
        wp->helpTgtY = tab3RowTop(sTab3Row, n) - 10.0f;
        if (n > 0) {
            winMsgEntry(wp, 0, portTab3Msg(NULL, sTab3Said != NULL ? sTab3Said : r->why != NULL ? r->why : r->note), 0);
        }
    }
    return 1;
}

void portTab3ListDisp(struct WindowWork* wp, float xo, float yo) {
    static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};
    static const GXColor kMark = {0xD0, 0x10, 0x10, 0xFF}; /* (the Party page's worn look's red) */
    const int n = sTab3List != PORT_TAB3_LIST_NONE ? tab3Build() : 0;
    const f32 step = tab3Step(n);
    const char* title;
    int i;
    if (n <= 0) {
        return;
    }
    winWazaGX(wp, 0, xo + TAB3_LIST_X, yo + TAB3_LIST_TOP, TAB3_LIST_W,
              TAB3_LIST_HEAD + step * (f32)n + TAB3_LIST_FOOT - 6.0f);
    title = sTab3List == PORT_TAB3_LIST_PLAY_AS ? portTrGameNoPlayAs("Play as")
                                                : portTrGame(kTab3GameNames[sTab3List - PORT_TAB3_LIST_GAME_TTYD]);
    winFontInit();
    winFontSetEdge((Vec){xo + TAB3_LIST_X + (0.75f * TAB3_LIST_W - 0.8f * (f32)FontGetMessageWidth(title)) / 2,
                         yo + TAB3_LIST_TOP - 5.0f, 0.0f},
                   (Vec){0.8f, 0.8f, 0.8f}, kWhite, "%s", title);
    for (i = 0; i < n; i++) {
        const Tab3Row* r = &sTab3Rows[i];
        const f32 ry = tab3RowTop(i, n);
        const GXColor c = r->why != NULL ? kGrey : r->mark ? kMark : kInk;
        char name[16];
        text(xo + TAB3_LIST_X + 34.0f, yo + ry, 0.75f * TAB3_LIST_W - 44.0f, TAB3_LIST_TEXT, c, r->label, 0);
        if (r->value[0] != '\0') {
            text(xo + TAB3_LIST_X + TAB3_LIST_W - 14.0f, yo + ry, 0.25f * TAB3_LIST_W - 22.0f, TAB3_LIST_TEXT, c,
                 r->value, 1);
        }
        snprintf(name, sizeof(name), "list_%d", i);
        tab3Target(name, TAB3_LIST_X + 0.4f * TAB3_LIST_W, ry - 9.0f);
    }
}
