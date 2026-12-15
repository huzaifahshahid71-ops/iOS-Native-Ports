/* The Journal's Notes book, the Tattle Log's other logs and the story recap's switch
 * (port/include/port/journal_notes.h).
 *
 * Notes: the two-page book view (as the Start menu's Modes tab and Settings panels): the left page lists the rows,
 * the right page shows the highlighted one, following the cursor, the mouse's hover and a first tap. What fits the
 * right page is there: the Jukebox's rows, the Paper notes switch, the "where next?" hint. A, a click or a second tap
 * goes into the right page; B, or a tap or click on the left page, comes back. The books and pages too big for a
 * page (the Quests book, the Tracker, the Paper notes page, the Message log's Start menu page) still open in the
 * book's place, run and drawn in here, and the right page says what they are and, when grey, why.
 * Nothing of the game is changed by the page itself; the font's random numbers are put back after each draw. */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/journal_notes.h"
#include "port/journal_hint.h" /* the "where next?" line, on the right page */
#include "port/gameplus.h"
#include "port/journal_quests.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/notes.h"
#include "port/pause_forms.h"
#include "port/pause_notes.h"
#include "port/pause_settings.h"
#include "port/play_together.h" /* the Relay row: a relay playthrough's record */
#include "port/platform.h"
#include "port/pm64_media.h"
#include "port/cards_journey.h"
#include "port/rando_tracker.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "data/item_data.h"
#include "icon_ids.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <string.h>

/* the book's top left, from the Journal's (x, y): where the Tattle Log's is */
#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f
/* the keys down the book's left edge (the Progress book's tabs' places) */
#define TAB_X (-112.0f)
#define TAB_W 106.0f
#define TAB_H 34.0f
#define TAB_STEP 38.0f
#define TAB_TOP (-2.0f)

#define INK 0x201810FFu
#define HEAD 0x902820FFu

/* --- the story recap's switch --- */

static const char* const kRecapName[6] = {"Off",          "After 1 day",   "After 3 days",
                                          "After 7 days", "After 14 days", "After 30 days"};
static const int kRecapDays[6] = {0, 1, 3, 7, 14, 30};

int portJournalRecapChoice(void) {
    const int* on = portSettingsFind("recap_on");
    const int* days = portSettingsFind("recap_days");
    const int d = days != NULL ? *days : 3;
    int i, best = 1;
    if (on == NULL || *on == 0) {
        return 0;
    }
    for (i = 1; i < 6; i++) {
        const int a = kRecapDays[i] > d ? kRecapDays[i] - d : d - kRecapDays[i];
        const int b = kRecapDays[best] > d ? kRecapDays[best] - d : d - kRecapDays[best];
        if (a < b) {
            best = i;
        }
    }
    return best;
}

const char* portJournalRecapChoiceName(int choice) {
    return kRecapName[choice < 0 ? 0 : choice > 5 ? 5 : choice];
}

int portJournalRecapStep(int dir) {
    int* on = portSettingsFind("recap_on");
    int* days = portSettingsFind("recap_days");
    int v = portJournalRecapChoice();
    if (on == NULL || portReplayActive()) {
        return v;
    }
    v = (v + (dir < 0 ? 5 : 1)) % 6;
    *on = v > 0 ? 1 : 0;
    if (days != NULL && v > 0) {
        *days = kRecapDays[v];
    }
    portSettingsApply();
    portSettingsSave();
    printf("[s3] journal: progress: Story recap %s\n", kRecapName[v]);
    fflush(stdout);
    return v;
}

/* --- the Tattle Log's other logs --- */

static const char* const kSisterName[PORT_SISTERS] = {"This game", "Paper Mario 64", "Card players"};
/* the keys as last drawn (left, bottom, right, top; the menu's units), and when */
static f32 sSisterRect[PORT_SISTERS][4];
static u32 sSisterDrawn;
static int sSisterAny;

static int sisterThere(int s) {
    return s == PORT_SISTER_GAME || (s == PORT_SISTER_PM64 ? portPm64JournalEntry() : portCardsJournalEntry());
}

int portJournalSistersShown(void) {
    return gp != NULL && (sisterThere(PORT_SISTER_PM64) || sisterThere(PORT_SISTER_CARDS));
}

int portJournalSistersMain(struct WindowWork* wp, int cur) {
    int to = -1, s;
    f32 gx, gy;
    if (!portJournalSistersShown()) {
        return -1;
    }
    /* (asked with portMenuPoint, as the Notes rows: the tap's peek alone saw none on these pages on a phone) */
    if (portMenuPoint(&gx, &gy) == 1 && sSisterAny && VIGetRetraceCount() - sSisterDrawn < 4u) {
        for (s = 0; s < PORT_SISTERS; s++) {
            if (sisterThere(s) && gx >= sSisterRect[s][0] && gx <= sSisterRect[s][2] && gy >= sSisterRect[s][1] &&
                gy <= sSisterRect[s][3]) {
                portMenuTapTake(); /* (the page under the key never sees it) */
                to = s;
                break;
            }
        }
    }
    if (to < 0 && (wp->buttonTrg & (PAD_BUTTON_X | PAD_BUTTON_Y))) {
        const int step = (wp->buttonTrg & PAD_BUTTON_X) ? 1 : PORT_SISTERS - 1;
        to = cur;
        do {
            to = (to + step) % PORT_SISTERS;
        } while (!sisterThere(to));
        wp->buttonTrg &= ~(PAD_BUTTON_X | PAD_BUTTON_Y);
    }
    if (to < 0 || to == cur) {
        return -1;
    }
    psndSFXOn(SFX_NAME_WORD(0x20035)); /* (a page turned) */
    printf("[s3] journal: Tattle Log page %s\n", kSisterName[to]);
    fflush(stdout);
    return to;
}

static int sisterIcon(int s) {
    static const int kItem[PORT_SISTERS] = {ITEM_MAGICAL_MAP, ITEM_STAR_PIECE, ITEM_SPECIAL_CARD};
    return (int)itemDataTable[kItem[s]].icon_id;
}

void portJournalSistersDisp(struct WindowWork* wp, float x, float y, int cur, const float* foot) {
    const u32 seed = portRandState();
    int s, slot = 0, n = 0;
    (void)wp;
    sSisterAny = 0;
    if (!portJournalSistersShown()) {
        return;
    }
    for (s = 0; s < PORT_SISTERS; s++) {
        n += sisterThere(s);
    }
    for (s = 0; s < PORT_SISTERS; s++) {
        const int on = s == cur;
        f32 kx, top, kw, kh;
        if (!sisterThere(s)) {
            continue;
        }
        if (foot != NULL) {
            /* along the book's foot: as many keys as there are logs, side by side */
            const f32 room = foot[1] - foot[0];
            kw = room / (f32)n - 4.0f;
            kw = kw > 96.0f ? 96.0f : kw;
            kh = 22.0f;
            kx = foot[0] + (f32)slot * (kw + 4.0f);
            top = foot[2] + kh / 2.0f;
        } else {
            kw = TAB_W;
            kh = TAB_H;
            kx = x + BOOK_DX + TAB_X - (on ? 6.0f : 0.0f);
            top = y + BOOK_DY + TAB_TOP - (f32)slot * TAB_STEP;
        }
        portUiKey(kx, top, kw, kh, on, 0xFF);
        if (foot == NULL) {
            winIconInit();
            winIconSet(sisterIcon(s), (Vec){kx + 17.0f, top - kh / 2.0f, 0.0f}, (Vec){0.45f, 0.45f, 1.0f},
                       on ? (GXColor){0xFF, 0xFF, 0xFF, 0xFF} : (GXColor){0xB0, 0xB0, 0xB0, 0xFF});
            portUiText(kx + 33.0f, top - 9.0f, 0.55f, on ? INK : PORT_UI_HEAD, PORT_UI_SQUEEZE,
                       on ? kw - 56.0f : kw - 38.0f, /* (the chosen one: clear of the hand on the page's first row) */
                       portTrGame(kSisterName[s]));
        } else {
            portUiText(kx + kw / 2.0f, top - 3.0f, 0.5f, on ? INK : PORT_UI_HEAD, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                       kw - 8.0f, portTrGame(kSisterName[s]));
        }
        /* (a finger's height at least: each key's hit is its whole step) */
        sSisterRect[s][0] = kx - (foot != NULL ? 2.0f : 16.0f);
        sSisterRect[s][2] = kx + kw + (foot != NULL ? 2.0f : 6.0f);
        sSisterRect[s][3] = top + (foot != NULL ? 6.0f : 2.0f);
        sSisterRect[s][1] = top - (foot != NULL ? kh + 6.0f : TAB_STEP - 2.0f);
        slot++;
    }
    if (foot == NULL) {
        /* how the pad turns them, under the last key */
        portUiText(x + BOOK_DX + TAB_X + TAB_W / 2.0f, y + BOOK_DY + TAB_TOP - (f32)slot * TAB_STEP - 2.0f, 0.5f,
                   PORT_UI_HEAD, PORT_UI_CENTRE, TAB_W, "{X} {Y}");
    }
    sSisterAny = 1;
    sSisterDrawn = VIGetRetraceCount();
    portRandSetState(seed);
}

/* --- Notes --- */

enum { N_QUESTS, N_NEXT, N_TRACKER, N_SWITCH, N_YOURS, N_LOG, N_JUKEBOX, N_RELAY, N_ROWS };
static const char* const kRowName[N_ROWS] = {"Quests",        "Where next?", "Tracker", "Paper notes",
                                             "Your notes...", "Message log", "Jukebox", "Relay record"};
/* a row's name as it is drawn: without the dots of one that opens a page (no dots on labels; the
   English name and the 12 languages keep theirs) */
static const char* rowNameDrawn(int r) {
    static char sName[2][96];
    static int sAt;
    const char* t = portTrGame(kRowName[r]);
    const size_t n = strlen(t);
    char* out;
    if (n <= 3 || n - 3 >= sizeof(sName[0]) || strcmp(t + n - 3, "...") != 0) {
        return t;
    }
    out = sName[sAt++ & 1];
    memcpy(out, t, n - 3);
    out[n - 3] = 0;
    return out;
}
/* (the tests' log's names: no dots, no question mark) */
static const char* const kRowLog[N_ROWS] = {"Quests",     "Where next",  "Tracker", "Paper notes",
                                            "Your notes", "Message log", "Jukebox", "Relay"};
static const char* const kRowNote[N_ROWS] = {
    "Your quests and map pins.",
    "Where the story goes next.",
    "What the randomizer placed, and what you have found.",
    "Notes other players left on the ground, and yours for them.",
    "Leave a note where Mario stands for other players, and rate the ones they left in this room.",
    "The last 200 pages of the message windows, to read again at your own pace: newest at the bottom.",
    "Play the music heard on this file.",
    "Who played each chapter of this file in a relay, their time and their best fight.",
};

enum { SUB_LIST, SUB_QUESTS, SUB_TRACKER, SUB_YOURS, SUB_PAGE };
static int sOpen, sRow, sSub, sHint, sTracker;
/* the two-page view: the hand on the left page's rows (0) or in the right page (1); the row the right page was
 * last logged for (-1: log it again) */
static int sSide, sLogged = -1;
static u32 sOpenedAt; /* the frame the book was opened (listMain: that click is the Journal's) */

#define ROW_TOP 38.0f
#define ROW_H 26.0f /* (29 for seven rows; eight since the Relay row) */
/* the right page's own row (the Paper notes switch) and the hint's line, under the row's description */
#define RIGHT_ROW_Y 132.0f
/* the book's pages for the pointer: the left page's span, the right page's, and the book's height */
#define LEFT_X0 (BOOK_DX)
#define LEFT_X1 (BOOK_DX + kPageX[0] + PAGE_W + 10.0f)
#define RIGHT_X0 (BOOK_DX + kPageX[1] - 10.0f)
#define RIGHT_X1 (BOOK_DX + kPageX[1] + PAGE_W + 10.0f)
#define PAGES_TOP (BOOK_DY + 8.0f)
#define PAGES_BOTTOM (BOOK_DY - 248.0f)

/* the help box: the page's line, its tag changed when the text does (winMsgEntry keeps a tag's text) */
static char sHelp[480];
static unsigned sHelpSerial;

static void help(WindowWork* wp, const char* gameText) {
    static char sTag[40];
    if (strcmp(gameText, sHelp) != 0) {
        snprintf(sHelp, sizeof(sHelp), "%s", gameText);
        sHelpSerial++;
    }
    snprintf(sTag, sizeof(sTag), "pc_menu_notes_%u", sHelpSerial);
    winMsgEntry(wp, 0, sTag, NULL);
}

/* two lines in one help: what it is, and what the buttons do (both English) */
static void help2(WindowWork* wp, const char* saidEnglish, const char* keysEnglish) {
    char both[480], said[320];
    snprintf(said, sizeof(said), "%s", portTrGame(saidEnglish));
    snprintf(both, sizeof(both), "%s\n%s", said, portTrGame(keysEnglish));
    help(wp, both);
}

static const PortPauseForm* formOf(const char* section) {
    int i;
    for (i = 0; i < gPortPauseFormCount; i++) {
        const PortPauseForm* f = gPortPauseForms[i];
        if (f != NULL && f->section != NULL && f->rows != NULL && f->act != NULL && strcmp(f->section, section) == 0) {
            return f;
        }
    }
    return NULL;
}

static int notesSwitchOn(void) {
    const int* on = portSettingsFind("paper_notes");
    return on != NULL && *on != 0;
}

/* why a row can't be used now (English), or NULL */
static const char* rowWhyNot(int r) {
    switch (r) {
    case N_QUESTS:
        if (portQuestJournalEntry()) {
            return NULL;
        }
        return portLabOn("quests") ? "Not available now." : "Quests are off. Turn them on in Settings.";
    case N_TRACKER:
        return sTracker ? NULL : "Only in a randomizer game.";
    case N_SWITCH:
        if (portReplayActive()) {
            return "Not in a replay.";
        }
        return portSettingsFind("paper_notes") != NULL ? NULL : "Not available now.";
    case N_YOURS:
        if (portReplayActive()) {
            return "Not in a replay.";
        }
        if (!notesSwitchOn()) {
            return "Paper notes are off.";
        }
        if (portStateSyncOn() && portStateSyncPhase() != PORT_SYNC_OFF) {
            return "Not in an online room.";
        }
        return portNotesOn() ? NULL : "Not available now.";
    case N_LOG:
        return formOf("Message log") != NULL ? NULL : "Not available now.";
    case N_JUKEBOX:
        if (!portGameplus("jukebox")) {
            return "The Jukebox is off. Turn it on in Settings.";
        }
        return formOf("Tracks") != NULL ? NULL : "Not available now.";
    case N_RELAY: {
        char text[8];
        if (!portRelayOn()) {
            return "Relay playthrough is off. Turn it on in Settings, Saves.";
        }
        return portRelayJournalText(text, (int)sizeof(text)) > 0 ? NULL : "No part of the relay played on this file yet.";
    }
    default:
        return NULL;
    }
}

/* --- the Jukebox: the Settings tab's "Tracks" form's rows, on the right page --- */

#define JUKE_ROWS 6
#define JUKE_ROW_H 34.0f
static PortPauseRow sJuke[JUKE_ROWS];
static int sJukeCount, sJukePick;
static const char* sJukeSaid; /* the form's answer (English), until the cursor moves */

static int jukePickable(int r) {
    return r >= 0 && r < sJukeCount && !(sJuke[r].flags & PORT_PAUSE_ROW_HEADING);
}

static void jukeBuild(void) {
    const PortPauseForm* f = formOf("Tracks");
    sJukeCount = f != NULL ? f->rows(sJuke, JUKE_ROWS) : 0;
    if (sJukeCount < 0) {
        sJukeCount = 0;
    }
    if (!jukePickable(sJukePick)) {
        int r;
        for (r = 0; r < sJukeCount && !jukePickable(r); r++) {
        }
        sJukePick = r < sJukeCount ? r : 0;
    }
}

/* the rows that can be chosen (the tests' count) */
static int jukeShown(void) {
    int r, n = 0;
    for (r = 0; r < sJukeCount; r++) {
        n += jukePickable(r);
    }
    return n;
}

static f32 jukeRowY(int r) {
    return 34.0f + (f32)r * JUKE_ROW_H;
}

/* the row under the pointer's gy on the right page, or -1 */
static int jukeRowAt(f32 gy) {
    int r;
    for (r = 0; r < sJukeCount; r++) {
        const f32 top = BOOK_DY - jukeRowY(r) + 6.0f;
        if (jukePickable(r) && gy <= top && gy > top - JUKE_ROW_H) {
            return r;
        }
    }
    return -1;
}

static const char* jukeLabel(const PortPauseRow* r) {
    return r->label != NULL ? portTrGame(r->label) : r->text;
}

static const char* jukeValue(const PortPauseRow* r) {
    return r->value[0] != '\0' ? r->value : r->valueTr != NULL ? portTrGame(r->valueTr) : "";
}

/* the hand in the right page's rows: up and down, left and right, A, and the pointer on them (pt, gx, gy:
 * portMenuPoint's this frame). B and the left page are the caller's */
static void jukeMain(WindowWork* wp, int pt, f32 gx, f32 gy) {
    const PortPauseForm* f = formOf("Tracks");
    const int was = sJukePick;
    int press = 0, dir = 0;
    jukeBuild();
    if (f == NULL) {
        return;
    }
    if ((pt == 1 || pt == 2) && gx >= RIGHT_X0 && gx < RIGHT_X1) {
        const int r = jukeRowAt(gy);
        if (r >= 0) {
            if (pt == 1 && r == sJukePick) {
                /* (the chosen row clicked: its left fifth a step back, its right fifth a step on, else A) */
                const f32 at = (gx - (BOOK_DX + kPageX[1])) / PAGE_W;
                if (at < 0.2f) {
                    dir = -1;
                } else if (at > 0.8f) {
                    dir = 1;
                } else {
                    press = 1;
                }
            }
            sJukePick = r;
        }
    }
    if (wp->dirRep & DEMO_STICK_DOWN) {
        int r = sJukePick + 1;
        while (r < sJukeCount && !jukePickable(r)) {
            r++;
        }
        if (r < sJukeCount) {
            sJukePick = r;
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        int r = sJukePick - 1;
        while (r >= 0 && !jukePickable(r)) {
            r--;
        }
        if (r >= 0) {
            sJukePick = r;
        }
    } else if (wp->dirRep & DEMO_STICK_LEFT) {
        dir = -1;
    } else if (wp->dirRep & DEMO_STICK_RIGHT) {
        dir = 1;
    } else if (wp->buttonTrg & PAD_BUTTON_A) {
        press = 1;
    }
    if (sJukePick != was) {
        sJukeSaid = NULL;
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_MOVE));
    }
    if ((press || dir != 0) && jukePickable(sJukePick)) {
        const PortPauseRow* r = &sJuke[sJukePick];
        if (r->flags & PORT_PAUSE_ROW_DIM) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
        } else {
            sJukeSaid = f->act(r->id, press ? 0 : dir);
            psndSFXOn(SFX_NAME_WORD(press ? PORT_UI_SFX_OK : PORT_UI_SFX_MOVE));
            printf("[s3] journal: notes: Jukebox row %d %s\n", r->id, press ? "chosen" : dir < 0 ? "left" : "right");
            fflush(stdout);
            jukeBuild();
        }
    }
    wp->helpTgtX = BOOK_DX + kPageX[1] - 16.0f;
    wp->helpTgtY = BOOK_DY - jukeRowY(sJukePick) - 4.0f;
    if (sJukeSaid != NULL) {
        help(wp, portTrGame(sJukeSaid));
    } else if (jukePickable(sJukePick) && sJuke[sJukePick].note != NULL) {
        help(wp, portTrGame(sJuke[sJukePick].note));
    } else {
        help2(wp, kRowNote[N_JUKEBOX], "{B}: back.");
    }
}

/* the rows on the right page (its left at rx, the book's top at by); hand: the hand is in there */
static void jukeDisp(f32 rx, f32 by, int hand) {
    int r;
    for (r = 0; r < sJukeCount; r++) {
        const PortPauseRow* w = &sJuke[r];
        const f32 y = by - jukeRowY(r);
        const int dim = (w->flags & PORT_PAUSE_ROW_DIM) != 0, picked = hand && r == sJukePick;
        if (w->flags & PORT_PAUSE_ROW_HEADING) {
            portUiText(rx, y, 0.5f, PORT_UI_HEAD, PORT_UI_SQUEEZE, PAGE_W, jukeLabel(w));
            continue;
        }
        portUiText(rx + 14.0f, y, 0.56f, dim ? PORT_UI_GREY : picked ? PORT_UI_BLUE : INK,
                   dim ? PORT_UI_LEFT : PORT_UI_SQUEEZE, PAGE_W - 14.0f, jukeLabel(w));
        if (!dim) {
            portUiText(rx + 14.0f, y - 15.0f, 0.5f, PORT_UI_DIM, PORT_UI_SQUEEZE, PAGE_W - 14.0f, jukeValue(w));
        }
        if (picked) {
            portUiCursor(rx - 4.0f, y - 7.0f);
        }
    }
}

/* --- the rows --- */

static f32 rowY(int r) {
    return ROW_TOP + (f32)r * ROW_H;
}

/* the left page's row under the pointer's gy, or -1 */
static int rowAt(f32 gy) {
    int r;
    for (r = 0; r < N_ROWS; r++) {
        const f32 top = BOOK_DY - rowY(r) + 8.0f;
        if (gy <= top && gy > top - ROW_H) {
            return r;
        }
    }
    return -1;
}

int portJournalBooksOn(void) {
    const int* v = portSettingsDeclare("journal_books", 1, 0, 1);
    return v == NULL || *v != 0;
}

int portJournalNotesEntry(void) {
    return gp != NULL;
}

void portJournalNotesOpen(struct WindowWork* wp) {
    (void)wp;
    sOpen = 1;
    sSub = SUB_LIST;
    sSide = 0;
    sLogged = -1;
    sHint = 0;
    sJukeSaid = NULL;
    sTracker = portTrackerJournalEntry(); /* (asked once: it reads the randomizer's state) */
    sOpenedAt = VIGetRetraceCount();
    if (sRow < 0 || sRow >= N_ROWS) {
        sRow = 0;
    }
    printf("[s3] journal: Notes opened\n");
    fflush(stdout);
}

int portJournalNotesFullPage(void) {
    return sOpen && (sSub == SUB_YOURS || sSub == SUB_PAGE);
}

int portJournalNotesPageAt(int side, float* gx, float* gy) {
    if (!sOpen || sSub != SUB_LIST || side < 0 || side > 1) {
        return 0;
    }
    *gx = BOOK_DX + kPageX[side] + PAGE_W / 2.0f; /* (as listMain reads a page: onLeft, onRight) */
    *gy = (PAGES_TOP + PAGES_BOTTOM) / 2.0f;
    return 1;
}

void portJournalNotesClose(void) {
    if (!sOpen) {
        return;
    }
    if (sSub == SUB_YOURS) {
        portPauseNotesClose();
    } else if (sSub == SUB_PAGE) {
        portPauseOpenPage(NULL, 0);
    }
    sOpen = 0;
    sSub = SUB_LIST;
    sSide = 0;
    sHint = 0;
}

static int closed(int r) {
    if (r == -1 || r == -2) {
        portJournalNotesClose();
    }
    return r;
}

/* the right page's rows for row r (the tests' count): the Jukebox's, the switch, else none (a description) */
static int rightRows(int r) {
    if (rowWhyNot(r) != NULL) {
        return 0;
    }
    if (r == N_JUKEBOX) {
        return jukeShown();
    }
    return r == N_SWITCH ? 1 : 0;
}

/* into the right page (its content fits it): the hand there */
static void enterRight(int r) {
    sSide = 1;
    sJukeSaid = NULL;
    printf("[book] entered Notes/%s\n", kRowLog[r]);
    fflush(stdout);
}

/* back to the left page's rows: how 0 the pad's B, 1 the pointer on the left page */
static void backToList(int how) {
    sSide = 0;
    sHint = 0;
    sJukeSaid = NULL;
    psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
    printf("[book] back to the list by %s\n",
           how == 0 ? "pad" : portMenuPointMouse() ? "a click on the left page" : "a tap on the left page");
    fflush(stdout);
}

/* the Paper notes switch: the key "paper_notes", as Settings > Multiplayer's row sets it */
static void switchToggle(void) {
    int* on = portSettingsFind("paper_notes");
    if (on == NULL) {
        return;
    }
    *on = *on != 0 ? 0 : 1;
    portSettingsApply();
    portSettingsSave();
    psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
    printf("[s3] journal: notes: Paper notes %s\n", *on != 0 ? "on" : "off");
    fflush(stdout);
}

static void rowAct(WindowWork* wp, int r, int dir) {
    const char* why = rowWhyNot(r);
    if (why != NULL) {
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
        printf("[s3] journal: notes: %s not available (%s)\n", kRowLog[r], why);
        fflush(stdout);
        return;
    }
    if (dir != 0 && r != N_SWITCH) {
        return;
    }
    switch (r) {
    case N_QUESTS:
        portQuestJournalOpen(wp);
        sSub = SUB_QUESTS;
        break;
    case N_NEXT:
        sHint = 1; /* (the Journal tab's Y's line: on the right page, and in the help box) */
        enterRight(r);
        break;
    case N_TRACKER:
        portTrackerJournalOpen(wp);
        sSub = SUB_TRACKER;
        break;
    case N_SWITCH:
        if (dir != 0) {
            switchToggle(); /* (left and right on the list: the switch at once) */
            return;
        }
        enterRight(r);
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
        return;
    case N_YOURS:
        portPauseNotesOpen();
        sSub = SUB_YOURS;
        break;
    case N_LOG: {
        const PortPauseForm* f = formOf("Message log");
        PortPauseRow rows[4];
        const int n = f != NULL ? f->rows(rows, 4) : 0;
        if (n <= 0) {
            return;
        }
        f->act(rows[0].id, 0); /* (its "Read the message log": the Start menu's page of it) */
        if (portPausePage() == NULL) {
            return;
        }
        sSub = SUB_PAGE;
        break;
    }
    case N_JUKEBOX:
        jukeBuild();
        enterRight(r);
        break;
    default:
        return;
    }
    psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
    printf("[s3] journal: notes: %s %s\n", kRowLog[r], r == N_NEXT ? "asked" : "opened");
    fflush(stdout);
}

/* the help box and the hand with the hand on the left page */
static void listHelp(WindowWork* wp) {
    wp->helpTgtX = BOOK_DX + kPageX[0] - 16.0f;
    wp->helpTgtY = BOOK_DY - rowY(sRow) - 4.0f;
    if (rowWhyNot(sRow) != NULL) {
        help2(wp, rowWhyNot(sRow), "{B}: back.");
    } else {
        help2(wp, kRowNote[sRow],
              sRow == N_SWITCH  ? "Left and right, or {A}: on and off."
              : sRow == N_NEXT  ? "{A}: ask. {B}: back."
              : sRow == N_RELAY ? "{B}: back."
                                : "{A}: open. {B}: back.");
    }
}

/* ... and with it in the right page (the Jukebox's is jukeMain's) */
static void rightHelp(WindowWork* wp) {
    wp->helpTgtX = BOOK_DX + kPageX[1] - 16.0f;
    wp->helpTgtY = BOOK_DY - RIGHT_ROW_Y - 4.0f;
    if (sRow == N_NEXT) {
        winMsgEntry(wp, 0, "pc_menu_hint", NULL);
    } else {
        help2(wp, kRowNote[sRow], "Left and right, or {A}: on and off.");
    }
}

/* the hand in the right page: B, or a click or tap on the left page, back to the rows */
static int rightMain(WindowWork* wp, int pt, f32 gx, f32 gy, int onLeft, int onRight) {
    if (wp->buttonTrg & PAD_BUTTON_B) {
        backToList(0);
        listHelp(wp);
        return 0;
    }
    if (pt == 1 && onLeft) {
        const int r = rowAt(gy);
        backToList(1);
        if (r >= 0) {
            sRow = r; /* (on the row it touched) */
        }
        listHelp(wp);
        return 0;
    }
    if (rowWhyNot(sRow) != NULL) {
        sSide = 0; /* (it can't be used any more: the rows again) */
        listHelp(wp);
        return 0;
    }
    switch (sRow) {
    case N_JUKEBOX:
        jukeMain(wp, pt, gx, gy);
        return 0;
    case N_SWITCH: {
        const f32 top = BOOK_DY - RIGHT_ROW_Y + 8.0f;
        const int hit = pt == 1 && onRight && gy <= top && gy > top - ROW_H;
        if (hit || (wp->buttonTrg & PAD_BUTTON_A) || (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT))) {
            switchToggle();
        }
        break;
    }
    default:
        break; /* (where next: a line to read) */
    }
    rightHelp(wp);
    return 0;
}

static int listMain(WindowWork* wp) {
    const int was = sRow;
    int press = 0, dir = 0;
    f32 gx, gy;
    /* (the click on the Journal's entry that opened the book is not one on its rows: it moved the hand to the row
       under it, or pressed it when that was the chosen row; grad_quests_mouse. A tap is read for 10 frames:
       portMenuPoint) */
    const int pt = VIGetRetraceCount() - sOpenedAt <= 10u ? (portMenuPoint(&gx, &gy), 0) : portMenuPoint(&gx, &gy);
    const int inPages = (pt == 1 || pt == 2) && gy <= PAGES_TOP && gy > PAGES_BOTTOM;
    const int onLeft = inPages && gx > LEFT_X0 && gx < LEFT_X1;
    const int onRight = inPages && gx >= RIGHT_X0 && gx < RIGHT_X1;
    if (sSide) {
        return rightMain(wp, pt, gx, gy, onLeft, onRight);
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
        return closed(-1);
    }
    if (onLeft) {
        const int r = rowAt(gy);
        if (r >= 0) {
            if (pt == 1 && r == sRow) {
                press = 1; /* (a click on the chosen row, a second tap: a finger's first tap only moves there) */
            }
            sRow = r;
        }
    } else if (onRight && pt == 1) {
        press = 1; /* (a click or tap on the right page: into it, as A) */
    }
    if (wp->dirRep & DEMO_STICK_DOWN) {
        sRow = (sRow + 1) % N_ROWS;
    } else if (wp->dirRep & DEMO_STICK_UP) {
        sRow = (sRow + N_ROWS - 1) % N_ROWS;
    } else if (wp->buttonTrg & PAD_BUTTON_A) {
        press = 1;
    } else if (sRow == N_SWITCH && (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT))) {
        dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
    }
    if (sRow != was) {
        sHint = 0;
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_MOVE));
    }
    if (sRow == N_JUKEBOX && rowWhyNot(N_JUKEBOX) == NULL) {
        jukeBuild(); /* (the right page shows its rows) */
    }
    if (sRow != sLogged) {
        sLogged = sRow;
        printf("[book] right page: Notes/%s (%d rows)\n", kRowLog[sRow], rightRows(sRow));
        fflush(stdout);
    }
    if (press || dir != 0) {
        rowAct(wp, sRow, dir);
        if (sSub != SUB_LIST) {
            return 0; /* (the page it opened has the help box from its first frame) */
        }
        if (sSide) {
            if (sRow == N_JUKEBOX && onRight && pt == 1) {
                const int r = jukeRowAt(gy);
                if (r >= 0) {
                    sJukePick = r; /* (the row clicked on the right page has the hand) */
                }
            }
            if (sRow == N_JUKEBOX) {
                wp->helpTgtX = BOOK_DX + kPageX[1] - 16.0f;
                wp->helpTgtY = BOOK_DY - jukeRowY(sJukePick) - 4.0f;
                help2(wp, kRowNote[N_JUKEBOX], "{B}: back.");
            } else {
                rightHelp(wp);
            }
            return 0;
        }
    }
    listHelp(wp);
    return 0;
}

int portJournalNotesMain(struct WindowWork* wp) {
    int r;
    if (!sOpen) {
        portJournalNotesOpen(wp); /* (a save state loaded in here) */
    }
    switch (sSub) {
    case SUB_QUESTS:
    case SUB_TRACKER:
        r = sSub == SUB_QUESTS ? portQuestJournalMain(wp) : portTrackerJournalMain(wp);
        if (r == -1) {
            sSub = SUB_LIST;
            return 0;
        }
        return r == -2 ? closed(-2) : 0;
    case SUB_YOURS:
        if (wp->buttonTrg & PAD_BUTTON_START) {
            return closed(-2);
        }
        if (!portPauseNotesMain(wp)) {
            sSub = SUB_LIST;
            return 0;
        }
        help(wp, portTrGame(portPauseNotesHelp()));
        return 0;
    case SUB_PAGE:
        if (wp->buttonTrg & PAD_BUTTON_START) {
            return closed(-2);
        }
        r = portPausePageMain(wp);
        if (portPausePage() == NULL) {
            sSub = SUB_LIST;
            return r == -2 ? closed(-2) : 0;
        }
        return 0;
    default:
        if (wp->buttonTrg & PAD_BUTTON_START) {
            return closed(-2);
        }
        return listMain(wp);
    }
}

static int rowIcon(int r) {
    static const int kItem[N_ROWS] = {ITEM_MAILBOX_SP,   ITEM_MAGICAL_MAP, ITEM_STAR_PIECE,  ITEM_RAGGED_DIARY,
                                      ITEM_RAGGED_DIARY, ITEM_MAILBOX_SP,  ITEM_ATTACK_FX_R, ITEM_TRAIN_TICKET};
    return (int)itemDataTable[kItem[r]].icon_id;
}

/* the right page: the highlighted row, what it holds (the Jukebox's rows, the switch, the hint) or what it is and,
 * grey, why; the hand in it when it has been gone into */
static void rightDisp(f32 bx, f32 by) {
    const f32 rx = bx + kPageX[1];
    const char* why = rowWhyNot(sRow);
    int lines;
    winIconInit();
    winIconSet(rowIcon(sRow), (Vec){rx + 12.0f, by - 20.0f, 0.0f}, (Vec){0.55f, 0.55f, 1.0f},
               (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    portUiText(rx + 30.0f, by - 10.0f, 0.62f, HEAD, PORT_UI_SQUEEZE, PAGE_W - 30.0f, rowNameDrawn((int)sRow));
    if (sRow == N_JUKEBOX && why == NULL) {
        jukeDisp(rx, by, sSide);
        return;
    }
    lines = portUiText(rx, by - 42.0f, 0.52f, INK, PORT_UI_LEFT, PAGE_W, portTrGame(kRowNote[sRow]));
    if (why != NULL) {
        portUiText(rx, by - 42.0f - (f32)lines * 13.0f - 12.0f, 0.52f, PORT_UI_RED, PORT_UI_LEFT, PAGE_W,
                   portTrGame(why));
    } else if (sRow == N_SWITCH) {
        const f32 y = by - RIGHT_ROW_Y;
        const int on = notesSwitchOn();
        portUiText(rx + 14.0f, y, 0.58f, sSide ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE, PAGE_W - 70.0f,
                   portTrGame(kRowName[N_SWITCH]));
        portUiText(rx + PAGE_W, y - 1.0f, 0.55f, on ? PORT_UI_GOOD : PORT_UI_DIM, PORT_UI_RIGHT | PORT_UI_SQUEEZE, 50.0f,
                   portTrGame(on ? "On" : "Off"));
        if (sSide) {
            portUiCursor(rx - 4.0f, y - 7.0f);
        }
    } else if (sRow == N_RELAY) {
        /* the relay's record: a line a part, the newest last */
        static char sRelay[1200];
        portRelayJournalText(sRelay, (int)sizeof(sRelay));
        portUiText(rx, by - 42.0f - (f32)lines * 13.0f - 10.0f, 0.48f, INK, PORT_UI_LEFT, PAGE_W, sRelay);
    } else if (sRow == N_NEXT && sSide && sHint) {
        /* the hint, asked: its line (wrapped for the help box) wrapped again to the page */
        const char* said = portJournalHintMsg("pc_menu_hint");
        char flat[400];
        size_t i;
        snprintf(flat, sizeof(flat), "%s", said != NULL ? said : "");
        for (i = 0; flat[i] != '\0'; i++) {
            if (flat[i] == '\n') {
                flat[i] = ' ';
            }
        }
        portUiText(rx, by - RIGHT_ROW_Y, 0.56f, INK, PORT_UI_LEFT, PAGE_W, flat);
        portUiCursor(rx - 18.0f, by - RIGHT_ROW_Y - 7.0f);
    }
}

static void listDisp(WindowWork* wp, f32 bx, f32 by) {
    const f32 lx = bx + kPageX[0];
    int r;
    {
        /* the chosen row's band over the spine into a soft tint behind the right page, as the Settings and Modes
           pages' two-page view joins them (pause_settings_aurora.c pageDisp: the same paint; dimmer on the left
           and a little stronger on the right while the hand is in the right page) */
        const u32 paint = 0xF0B84C00u;
        const f32 rx = bx + kPageX[1];
        portUiFlat(rx - 8.0f, by + 4.0f, PAGE_W + 16.0f, 236.0f, paint | (sSide ? 0x58u : 0x34u), 10.0f);
        portUiFlat(lx + 8.0f, by - rowY(sRow) + 5.0f, rx - lx - 18.0f, 26.0f, paint | (sSide ? 0x80u : 0xE6u), 8.0f);
    }
    portUiText(lx, by - 8.0f, 0.75f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("Notes"));
    for (r = 0; r < N_ROWS; r++) {
        const f32 y = by - rowY(r);
        const int grey = rowWhyNot(r) != NULL, picked = r == sRow;
        const f32 room = r == N_SWITCH ? PAGE_W - 70.0f : PAGE_W - 34.0f;
        const u8 k = grey ? 0x80 : 0xFF;
        winIconInit();
        winIconSet(rowIcon(r), (Vec){lx + 22.0f, y - 10.0f, 0.0f}, (Vec){0.42f, 0.42f, 1.0f}, (GXColor){k, k, k, 0xFF});
        portUiText(lx + 36.0f, y, 0.58f, grey ? PORT_UI_GREY : picked ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE, room,
                   rowNameDrawn(r));
        if (r == N_SWITCH) {
            const int on = notesSwitchOn();
            portUiText(lx + PAGE_W, y - 1.0f, 0.55f, grey ? PORT_UI_GREY : on ? PORT_UI_GOOD : PORT_UI_DIM,
                       PORT_UI_RIGHT | PORT_UI_SQUEEZE, 34.0f, portTrGame(on ? "On" : "Off"));
        }
        if (picked && !sSide) {
            portUiCursor(lx - 4.0f, y - 7.0f); /* (in the right page: the row stays blue, the hand is there) */
        }
    }
    rightDisp(bx, by);
    /* the label beside the book, as the Tattle Log's count's */
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 106.0f, 50.0f);
    portUiText(bx - 57.0f, by - 174.0f, 0.62f, 0x000000FFu, PORT_UI_CENTRE | PORT_UI_SQUEEZE, 92.0f, portTrGame("Notes"));
}

void portJournalNotesDisp(struct WindowWork* wp, float x, float y) {
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    u32 seed;
    switch (sSub) {
    case SUB_QUESTS:
        portQuestJournalDisp(wp, x, y);
        return;
    case SUB_TRACKER:
        portTrackerJournalDisp(wp, x, y);
        return;
    case SUB_YOURS:
        portPauseNotesDisp(wp, x, y);
        return;
    case SUB_PAGE:
        portPausePageDisp(wp, x, y);
        return;
    default:
        break;
    }
    seed = portRandState();
    winBookGX(wp, 1, bx, by);
    listDisp(wp, bx, by);
    portRandSetState(seed);
}


const char* portJournalNotesMsg(const char* tag) {
    static char sOut[640];
    if (strncmp(tag, "pc_menu_notes", 13) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_notes") == 0) {
        portPauseWrap(portTrGame("Quests, hints, paper notes, the message log and the Jukebox."), sOut, sizeof(sOut));
        return sOut;
    }
    portPauseWrap(sHelp, sOut, sizeof(sOut));
    return sOut;
}
