/* The Journal's Tracker (port/include/port/rando_tracker.h): the randomizer's checks in a book as the Stats',
 * after the game's own entries. The first pages count the places per area (found of all, and how many can be
 * reached now); then each area's places, one row each: found (grey), reachable now (green) or not yet (red).
 * A switches what is listed (every place, the ones reachable now, the ones not found yet), L and R (or the
 * stick left and right) turn the pages, B goes back. Up and down (or the pointer: a hover, a click or a tap) move
 * the hand over the places: the help box then says why one is reachable, what the seed's logic counted on
 * ("Reachable with: Yoshi, Super Hammer.", a trick as a trick; port/include/port/rando_tracker.h's
 * portTrackerPlaceWhy). The second screen's menu is the game's own pause menu, so it has the same entry.
 *
 * Draw-only: it reads the game's flags and pouch through the tracker, never changes them, and keeps the game's
 * random numbers as they were (the font takes two a letter). Only there while a seed is tracked. */
#include "port/ui_kit.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/menu_tap.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/rando_tracker.h"
#include "port/tr.h"
#include "driver/msgdrv.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

/* the book's top left, from the Journal's (x, y): where the Tattle log's is (and the Stats') */
#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f
/* the air between a place's name and its status ("Shine Sprite 1Can reach": 8 left them touching) */
#define NAME_AIR (14.0f * sGrow)
#define ROW_TOP 22.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: bigger letters, taller rows, fewer a page;
   taken when the book is built) */
static float sGrow = 1.0f;
#define ROW_H (19.0f * sGrow)
#define ROWS 11 /* a page's most rows, its heading's among them */
#define PAGE_ROWS ((int)(11.0f / sGrow + 0.001f))

enum { SHOW_ALL, SHOW_REACHABLE, SHOW_MISSING, SHOW_COUNT };
static int sShow;   /* what is listed */
static int sSpread; /* the spread shown */
static int sOpen;

typedef struct Row {
    char label[80];
    char value[24];
    int heading;
    int state; /* PORT_TRACKER_*, or -1: plain ink */
    int area, place; /* a place's row: its area and index (portTrackerPlace*), else -1 */
} Row;

typedef struct Page {
    Row rows[ROWS];
    int count;
} Page;

#define MAX_PAGES 150 /* (Large text: fewer rows a page, more pages) */
static Page sPages[MAX_PAGES];
static int sPageCount;

static Page* newPage(const char* heading) {
    Page* p;
    if (sPageCount >= MAX_PAGES) {
        return NULL;
    }
    p = &sPages[sPageCount++];
    memset(p, 0, sizeof(*p));
    snprintf(p->rows[0].label, sizeof(p->rows[0].label), "%s", heading);
    p->rows[0].heading = 1;
    p->rows[0].state = -1;
    p->rows[0].area = p->rows[0].place = -1;
    p->count = 1;
    return p;
}

/* an empty page (the right one of a spread with nothing on it) */
static void blankPage(void) {
    Page* p = newPage("");
    if (p != NULL) {
        p->count = 0;
    }
}

/* a row; a full page goes on to a new one with the same heading */
static Page* row(Page* p, const char* heading, const char* label, const char* value, int state) {
    Row* r;
    if (p != NULL && p->count >= PAGE_ROWS) {
        p = newPage(heading);
    }
    if (p == NULL) {
        return NULL;
    }
    r = &p->rows[p->count++];
    snprintf(r->label, sizeof(r->label), "%s", label);
    snprintf(r->value, sizeof(r->value), "%s", value);
    r->state = state;
    r->area = r->place = -1;
    return p;
}

/* a place's row: as row(), knowing its place */
static Page* placeRow(Page* p, const char* heading, int area, int i, const char* value, int state) {
    p = row(p, heading, portTrackerPlaceName(area, i), value, state);
    if (p != NULL) {
        p->rows[p->count - 1].area = area;
        p->rows[p->count - 1].place = i;
    }
    return p;
}

static int listed(int state) {
    switch (sShow) {
    case SHOW_REACHABLE: return state == PORT_TRACKER_REACHABLE;
    case SHOW_MISSING: return state != PORT_TRACKER_FOUND;
    default: return 1;
    }
}

/* the places' names as the page shows them: the logic's two longest made short (at the spread's one size they
   were still narrowed alone, "Rogueport Sewers Westside Ground" and "Palace of Shadow (Post-Riddle Tower)") */
static const char* shownName(const char* name) {
    static const char* const kShort[][2] = {
        {"Rogueport Sewers Westside Ground", "Sewers: West Ground"},
        {"Rogueport Sewers Westside", "Sewers: Westside"},
        {"Palace of Shadow (Post-Riddle Tower)", "Palace, part 2"},
    };
    size_t i;
    for (i = 0; name != NULL && i < sizeof(kShort) / sizeof(kShort[0]); i++) {
        if (strcmp(name, kShort[i][0]) == 0) {
            return kShort[i][1];
        }
    }
    return name;
}

static void build(void) {
    char buf[96];
    Page* p;
    int a, i, found = 0, reachable = 0, total;
    const char* head = portTrGame("Tracker");
    sPageCount = 0;
    sGrow = portUiPageGrow();
    if (!portTrackerRefresh()) {
        p = newPage(head);
        row(p, head, portTrGame("No seed is being played."), "", -1);
        blankPage();
        return;
    }
    total = portTrackerTotals(&found, &reachable);
    p = newPage(head);
    snprintf(buf, sizeof(buf), "%d/%d", found, total);
    p = row(p, head, portTrGame("Found"), buf, -1);
    if (portTrackerHasLogic()) {
        snprintf(buf, sizeof(buf), "%d", reachable);
        p = row(p, head, portTrGame("Reachable now"), buf, -1);
    }
    for (a = 0; a < portTrackerAreaCount(); a++) {
        const PortTrackerArea* ar = portTrackerArea(a);
        if (portTrackerHasLogic() && ar->reachable > 0) {
            snprintf(buf, sizeof(buf), "%d/%d +%d", ar->found, ar->total, ar->reachable);
        } else {
            snprintf(buf, sizeof(buf), "%d/%d", ar->found, ar->total);
        }
        p = row(p, head, shownName(ar->name), buf,
                ar->found == ar->total ? PORT_TRACKER_FOUND : ar->reachable > 0 ? PORT_TRACKER_REACHABLE : -1);
    }
    if (sPageCount % 2 != 0) {
        blankPage();
    }
    for (a = 0; a < portTrackerAreaCount(); a++) {
        const PortTrackerArea* ar = portTrackerArea(a);
        int any = 0;
        p = NULL;
        for (i = 0; i < portTrackerPlaceCount(a); i++) {
            const int state = portTrackerPlaceState(a, i);
            const char* value = state == PORT_TRACKER_FOUND        ? portTrGame("Found")
                                : state == PORT_TRACKER_REACHABLE ? (portTrackerHasLogic() ? portTrGame("Can reach") : "")
                                                                  : "";
            if (!listed(state)) {
                continue;
            }
            if (!any) {
                p = newPage(shownName(ar->name));
                any = 1;
            }
            p = placeRow(p, shownName(ar->name), a, i, value, state);
        }
    }
    if (sPageCount % 2 != 0) {
        blankPage();
    }
}

static int spreads(void) {
    return (sPageCount + 1) / 2;
}

/* --- the hand: the spread's place rows, left page then right, numbered from 0 --- */
static int sCursor = -1; /* -1: no place row on this spread */
static f32 sBookX, sBookY;
static int sBookSeen;

static int placeRows(int spread, const Row** rows, int* side, int* at, int max) {
    int n = 0, s, i;
    for (s = 0; s < 2; s++) {
        const int pg = spread * 2 + s;
        if (pg >= sPageCount) {
            break;
        }
        for (i = 0; i < sPages[pg].count; i++) {
            const Row* r = &sPages[pg].rows[i];
            if (r->area < 0 || n >= max) {
                continue;
            }
            if (rows != NULL) {
                rows[n] = r;
            }
            if (side != NULL) {
                side[n] = s;
            }
            if (at != NULL) {
                at[n] = i;
            }
            n++;
        }
    }
    return n;
}

/* the hand on the spread shown: its first place row (last: come back from the next spread), or none */
static void cursorReset(int last) {
    const int n = placeRows(sSpread, NULL, NULL, NULL, ROWS * 2);
    sCursor = n == 0 ? -1 : last ? n - 1 : 0;
}

/* the place under the hand, or NULL */
static const Row* cursorRow(void) {
    const Row* rows[ROWS * 2];
    const int n = placeRows(sSpread, rows, NULL, NULL, ROWS * 2);
    return sCursor >= 0 && sCursor < n ? rows[sCursor] : NULL;
}

/* the pointer over a page's place rows: the row under it gets the hand */
static void pointer(void) {
    const Row* rows[ROWS * 2];
    int side[ROWS * 2], at[ROWS * 2];
    const int n = placeRows(sSpread, rows, side, at, ROWS * 2);
    int s;
    if (!sBookSeen || n == 0) {
        return;
    }
    for (s = 0; s < 2; s++) {
        f32 rowY[ROWS];
        int index[ROWS], count = 0, k, cur = -1, confirm = 0, picked;
        for (k = 0; k < n && count < ROWS; k++) {
            if (side[k] != s) {
                continue;
            }
            if (k == sCursor) {
                cur = count;
            }
            rowY[count] = sBookY - ROW_TOP - ROW_H * (f32)at[k] - 7.0f;
            index[count++] = k;
        }
        if (count == 0) {
            continue;
        }
        picked = portMenuPickRow(count, rowY, sBookX + kPageX[s] - 10.0f, sBookX + kPageX[s] + PAGE_W + 6.0f,
                                 rowY[count - 1] - ROW_H / 2.0f, rowY[0] + ROW_H / 2.0f, cur, &confirm, "tracker");
        if (picked >= 0 && picked < count && index[picked] != sCursor) {
            sCursor = index[picked];
            psndSFXOn(SFX_NAME_WORD(0x20005));
        }
    }
}

/* --- the entry --- */

int portTrackerJournalEntry(void) {
    return portTrackerRefresh();
}

void portTrackerJournalOpen(struct WindowWork* wp) {
    (void)wp;
    sOpen = 1;
    build();
    if (sSpread >= spreads()) {
        sSpread = 0;
    }
    cursorReset(0);
}

static void help(WindowWork* wp) {
    static char sTag[64];
    const Row* r = cursorRow();
    if (r != NULL && portTrackerHasLogic()) {
        /* (why: its text once worked out; the tag changes as it lands, so the box takes it) */
        snprintf(sTag, sizeof(sTag), "pc_menu_tracker_why_%d_%d_%d", r->area, r->place,
                 portTrackerPlaceWhy(r->area, r->place, 1) != NULL);
    } else {
        snprintf(sTag, sizeof(sTag), "pc_menu_tracker_page_%d_%d", sShow, sSpread);
    }
    winMsgEntry(wp, 0, sTag, NULL);
}

int portTrackerJournalMain(struct WindowWork* wp) {
    const int n = spreads();
    if (!sOpen) {
        portTrackerJournalOpen(wp); /* (a save state loaded in here) */
    }
    if (wp->buttonTrg & PAD_BUTTON_START) {
        sOpen = 0;
        return -2;
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn(SFX_NAME_WORD(0x20013));
        sOpen = 0;
        return -1;
    }
    pointer();
    if (wp->buttonTrg & PAD_BUTTON_A) {
        sShow = (sShow + 1) % SHOW_COUNT;
        build();
        if (sSpread >= spreads()) {
            sSpread = spreads() - 1;
        }
        cursorReset(0);
        psndSFXOn(SFX_NAME_WORD(0x20012));
    } else if (((wp->buttonTrg | wp->buttonRep) & PAD_TRIGGER_R) || (wp->dirRep & DEMO_STICK_RIGHT)) {
        if (sSpread + 1 < n) {
            sSpread++;
            cursorReset(0);
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    } else if (((wp->buttonTrg | wp->buttonRep) & PAD_TRIGGER_L) || (wp->dirRep & DEMO_STICK_LEFT)) {
        if (sSpread > 0) {
            sSpread--;
            cursorReset(0);
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        /* the hand down the spread's places, on to the next spread's (up: back to the one before) */
        const int rows = placeRows(sSpread, NULL, NULL, NULL, ROWS * 2);
        const int down = (wp->dirRep & DEMO_STICK_DOWN) != 0;
        if (rows > 0 && (down ? sCursor + 1 < rows : sCursor > 0)) {
            sCursor += down ? 1 : -1;
            psndSFXOn(SFX_NAME_WORD(0x20005));
        } else if (down ? sSpread + 1 < n : sSpread > 0) {
            sSpread += down ? 1 : -1;
            cursorReset(!down);
            psndSFXOn(SFX_NAME_WORD(0x20035));
        }
    }
    wp->helpTgtX = BOOK_DX - 112.0f; /* (whole in a 4:3 picture: at - 128 it hung off the left edge) */
    wp->helpTgtY = BOOK_DY - 208.0f; /* (at the box's short count row: at the name its finger hid the first letter, u13_d) */
    help(wp);
    return 0;
}

/* --- drawing --- */

static void textAt(f32 x, f32 y, f32 scale, f32 room, GXColor c, const char* text) {
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 sx = full * scale > room ? room / full : scale;
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, portTextFitHeight(sx, scale), portTextFitHeight(sx, scale)}, c, "%s", text);
}

static void centredText(f32 cx, f32 y, f32 scale, f32 room, GXColor c, const char* text) {
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 sx = full * scale > room ? room / full : scale;
    textAt(cx - full * sx / 2.0f, y, scale, room, c, text);
}

static GXColor inkOf(int state) {
    switch (state) {
    case PORT_TRACKER_FOUND: return (GXColor){0x80, 0x78, 0x70, 0xFF};
    case PORT_TRACKER_REACHABLE: return (GXColor){0x10, 0x70, 0x28, 0xFF};
    case PORT_TRACKER_LOCKED: return (GXColor){0x90, 0x28, 0x20, 0xFF};
    default: return (GXColor){0x20, 0x18, 0x10, 0xFF};
    }
}

/* the names' one size for a spread: 0.58, or smaller as its longest name needs beside its count, down to 0.48;
   a name longer still is narrowed alone (one by one they came out in many sizes, "Rogueport Sewers Westside
   Ground" tiny beside "Jumps", u14) */
static f32 labelScale(const Page* p, f32 s) {
    int i;
    for (i = 0; i < p->count; i++) {
        const Row* r = &p->rows[i];
        const f32 vw = r->value[0] != '\0' ? (f32)FontGetMessageWidth(r->value) * 0.62f * sGrow : 0.0f;
        const f32 full = (f32)FontGetMessageWidth(r->label);
        if (!r->heading && full > 0.0f && full * s > PAGE_W - vw - NAME_AIR) {
            s = (PAGE_W - vw - NAME_AIR) / full;
        }
    }
    return s < 0.48f ? 0.48f : s;
}

static void pageDisp(const Page* p, f32 x, f32 y, f32 ls) {
    const GXColor head = {0x90, 0x28, 0x20, 0xFF};
    int i;
    for (i = 0; i < p->count; i++) {
        const Row* r = &p->rows[i];
        const f32 ry = y - ROW_TOP - ROW_H * (f32)i;
        const GXColor ink = inkOf(r->state);
        if (r->heading) {
            centredText(x + PAGE_W / 2.0f, ry + 6.0f, 0.8f * sGrow, PAGE_W, head, r->label);
            continue;
        }
        {
            const f32 vs = 0.62f * sGrow;
            const f32 vw = r->value[0] != '\0' ? (f32)FontGetMessageWidth(r->value) * vs : 0.0f;
            textAt(x, ry, ls, PAGE_W - vw - NAME_AIR, ink, r->label);
            if (r->value[0] != '\0') {
                textAt(x + PAGE_W - vw, ry, vs, PAGE_W, ink, r->value);
            }
        }
    }
}

void portTrackerJournalDisp(struct WindowWork* wp, float x, float y) {
    static const char* const kShow[SHOW_COUNT] = {"Every place", "Reachable now", "Not found yet"};
    const GXColor black = {0x00, 0x00, 0x00, 0xFF};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const int n = spreads();
    const u32 seed = portRandState(); /* (the font's random numbers: as they were) */
    char buf[32];
    int side;
    sBookX = bx;
    sBookY = by;
    sBookSeen = 1;
    winBookGX(wp, 1, bx, by);
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 100.0f, 70.0f);
    centredText(bx - 60.0f, by - 166.0f, 0.75f, 88.0f, black, portTrGame("Tracker"));
    centredText(bx - 60.0f, by - 184.0f, 0.6f, 88.0f, black, portTrGame(kShow[sShow]));
    snprintf(buf, sizeof(buf), "%d/%d", sSpread + 1, n);
    centredText(bx - 60.0f, by - 202.0f, 0.65f, 88.0f, black, buf);
    {
        f32 ls = 0.58f * sGrow;
        for (side = 0; side < 2; side++) {
            if (sSpread * 2 + side < sPageCount) {
                ls = labelScale(&sPages[sSpread * 2 + side], ls);
            }
        }
        for (side = 0; side < 2; side++) {
            const int at = sSpread * 2 + side;
            if (at < sPageCount) {
                pageDisp(&sPages[at], bx + kPageX[side], by, ls);
            }
        }
    }
    {
        /* the hand at the place row it is on */
        int sides[ROWS * 2], rowAt[ROWS * 2];
        const int rows = placeRows(sSpread, NULL, sides, rowAt, ROWS * 2);
        if (sCursor >= 0 && sCursor < rows) {
            portUiCursor(bx + kPageX[sides[sCursor]] - 10.0f, by - ROW_TOP - ROW_H * (f32)rowAt[sCursor] - 7.0f - ROW_H);
        }
    }
    if (sSpread > 0) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (sSpread < n - 1) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    portRandSetState(seed);
}

/* --- the help box --- */

const char* portTrackerJournalMsg(const char* tag) {
    static char sHelp[320];
    if (strncmp(tag, "pc_menu_tracker", 15) != 0) {
        return NULL;
    }
    if (strncmp(tag, "pc_menu_tracker_why_", 20) == 0) {
        /* the place under the hand: why it can be reached (a moment while that is worked out) */
        int area = -1, place = -1;
        const char* why = NULL;
        if (sscanf(tag + 20, "%d_%d", &area, &place) == 2) {
            why = portTrackerPlaceWhy(area, place, 1);
        }
        portPauseWrap(why != NULL ? why : portTrGame("Working out why..."), sHelp, sizeof(sHelp));
        return sHelp;
    }
    if (strcmp(tag, "pc_menu_tracker") == 0) {
        portPauseWrap(portTrGame("The randomizer's places: found, reachable now, or not yet."), sHelp,
                      sizeof(sHelp));
        return sHelp;
    }
    portPauseWrap(portTrGame("{L}{R}: turn the page. {A}: every place, the ones reachable now, the ones not found yet. "
                             "Up and down: why a place can be reached."),
                  sHelp, sizeof(sHelp));
    return sHelp;
}
