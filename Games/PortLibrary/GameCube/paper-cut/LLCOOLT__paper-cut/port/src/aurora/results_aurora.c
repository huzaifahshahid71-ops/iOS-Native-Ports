/* The results screen (port/include/port/results.h): every mode's end of run, in the game's own UI
 * (port/include/port/ui_kit.h).
 *
 * The game's list window, the mode's name on its blue title tab. As it opens, a red curtain parts across it
 * (the stage's); the outcome is stamped on (Cleared! in gold, Defeated in grey, Left in ink), with the game's
 * success jingle and, for a win, paper confetti; a loss gets the game's comic flop (BGM_FF_ENV_BOKE1).
 * Under it the pages: Summary (time and best, the mode's stats, where the run fell, the code), Rewards, Splits
 * (each stage, its best, new bests in green) and Battles (the run's numbers). L/R, Up/Down or the {L} {R}
 * arrows by the page count turn them; Left/Right move along the buttons at the foot, A presses one, B is
 * Leave. The mouse and touch press the buttons and arrows themselves. The field waits under it (system level 1)
 * when it opened there; shown at once (PORT_RESULTS_NOW) it leaves the game's state alone and only takes the
 * pads. Draw-only otherwise: the game's random numbers are put back after its font takes its own. */
#include "port/results.h"
#include "port/results_data.h"
#include "port/button_markup.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/modes.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_audience.h"
#include "data/item_data.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/fadedrv.h"
#include "driver/msgdrv.h"
#include "driver/icondrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "statuswindow.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the window (2D units: x right of the middle, y up, its top-left) */
#define CARD_W 560.0f
#define CARD_H_MAX 420.0f
#define CARD_TOP_MAX 206.0f
/* the window as tall as its fullest page needs (fitHeight), centred where the full one stood: a level's four rows
   left a band of empty window over the buttons (r62), and at 4:3 the full one's title tab touched the top */
static float sCardH = CARD_H_MAX;
#define CARD_H sCardH
#define CARD_TOP (CARD_TOP_MAX - (CARD_H_MAX - sCardH) * 0.5f)
#define PAD_X 30.0f
#define ROW_H 26.0f
#define ROWS 7       /* rows a page holds */
#define BTN_H 40.0f
#define CURTAIN 22   /* frames the curtain takes to part */

/* --- the pages: rows built once as the screen opens -------------------------------------------- */

/* ROW_WRAP: a label over a sentence wrapped below it (a stat whose value is a sentence: a puzzle's Hint), taking
   its row and the ROW_SKIP rows after it; ROW_SKIP draws nothing */
enum { ROW_PAIR, ROW_ICON, ROW_TEXT, ROW_TWO, ROW_WRAP, ROW_SKIP };
typedef struct Row {
    int kind;
    int icon;
    char left[96];
    char right[160];
    unsigned leftTone, rightTone;
    char note[48]; /* a tone of its own right of the value: "New best!" */
    char mid[40];  /* a split's own note, dim between label and value */
    char left2[64], right2[24]; /* ROW_TWO: the second pair, in the right column */
    int made; /* left already in the game's encoding (a reward's portResultsRewardMade) */
} Row;

#define PAGES 16
#define ALL_ROWS 128
static Row sRows[ALL_ROWS];
static int sRowCount;
static struct {
    char heading[48];
    int first, count;
} sPages[PAGES];
static int sPageCount;

static int sShowing;   /* 1 up */
static int sAge;       /* frames since it opened */
static int sPage;      /* the page shown */
static int sButton;    /* the button chosen */
static int sOwnLevel;  /* it raised the system level */
static int sFieldWait; /* frames the field has been idle while waiting */
static int sClosing = -1; /* frames into its close, -1 not */
static unsigned sPicked;  /* the action its close runs */
static unsigned sSeenSerial;
static unsigned sButtons[4];
static int sButtonCount;

static void clockText(char* out, size_t n, unsigned long long ms) {
    const unsigned long long s = ms / 1000ULL;
    if (s >= 3600ULL) {
        snprintf(out, n, "%llu:%02llu:%02llu.%llu", s / 3600ULL, s / 60ULL % 60ULL, s % 60ULL, ms % 1000ULL / 100ULL);
    } else {
        snprintf(out, n, "%llu:%02llu.%llu", s / 60ULL, s % 60ULL, ms % 1000ULL / 100ULL);
    }
}

static Row* addRow(int kind, const char* left, const char* right) {
    Row* r;
    if (sRowCount >= ALL_ROWS) {
        return NULL;
    }
    r = &sRows[sRowCount++];
    memset(r, 0, sizeof(*r));
    r->kind = kind;
    r->icon = -1;
    r->leftTone = PORT_UI_HEAD;
    r->rightTone = PORT_UI_INK;
    snprintf(r->left, sizeof(r->left), "%s", left != NULL ? left : "");
    snprintf(r->right, sizeof(r->right), "%s", right != NULL ? right : "");
    return r;
}

/* a page from the rows since first, cut into pages of ROWS */
static void addPages(const char* heading, int first) {
    int at = first;
    while (at < sRowCount && sPageCount < PAGES) {
        const int n = sRowCount - at < ROWS ? sRowCount - at : ROWS;
        snprintf(sPages[sPageCount].heading, sizeof(sPages[sPageCount].heading), "%s", heading);
        sPages[sPageCount].first = at;
        sPages[sPageCount].count = n;
        sPageCount++;
        at += n;
    }
}

static void numText(char* out, size_t n, long long v) {
    snprintf(out, n, "%lld", v);
}

/* the window's height for the pages built: the rows from 140 under its top (26 apart, the last one's letters 20
   deep), 16 clear above the buttons (their top 60 over the window's foot); never under 300, never over the full */
static void fitHeight(void) {
    int i, most = 1;
    float h;
    for (i = 0; i < sPageCount; i++) {
        most = sPages[i].count > most ? sPages[i].count : most;
    }
    h = 140.0f + 20.0f + (float)(most - 1) * ROW_H + 16.0f + 20.0f + BTN_H;
    sCardH = h < 300.0f ? 300.0f : h > CARD_H_MAX ? CARD_H_MAX : h;
}

/* the card's room across for a row (the window less its sides) */
static float cardW(void);
#define WRAP_SCALE 0.65f

/* a stat whose value (in the language shown) is too long for the room a value gets beside its label (a
   sentence: a puzzle's Hint, lab_this_week 03_results, judged cut and squeezed in every language): the label
   on its row and the value wrapped under it across the rows it needs, all on one page. 0: a plain pair. */
static int wrapStat(int first, const char* label, const char* value) {
    const float room = cardW() - 2.0f * PAD_X;
    char copy[256];
    int lines, span, onPage;
    Row* r;
    snprintf(copy, sizeof(copy), "%s", portUiGameText(value));
    if (portUiTextWidth(copy, 0.7f) <= room * 0.55f) {
        return 0;
    }
    lines = portUiTextLines(WRAP_SCALE, room - 12.0f, copy);
    lines = lines < 1 ? 1 : lines;
    span = 1 + (int)((float)lines * 24.0f * WRAP_SCALE / ROW_H + 0.99f);
    span = span > ROWS ? ROWS : span;
    /* not split by a page's end: blank rows to the next page */
    onPage = (sRowCount - first) % ROWS;
    if (onPage != 0 && onPage + span > ROWS) {
        while ((sRowCount - first) % ROWS != 0 && addRow(ROW_SKIP, NULL, NULL) != NULL) {
        }
    }
    r = addRow(ROW_WRAP, label, value);
    if (r == NULL) {
        return 1;
    }
    while (--span > 0 && addRow(ROW_SKIP, NULL, NULL) != NULL) {
    }
    return 1;
}

static void build(void) {
    const PortResultsData* d = &gPortResults;
    char buf[64], best[64];
    int i, first;
    Row* r;
    sRowCount = 0;
    sPageCount = 0;
    /* Summary */
    first = sRowCount;
    if (d->hasTime) {
        clockText(buf, sizeof(buf), d->ms);
        r = addRow(ROW_PAIR, "Time", buf);
        if (r != NULL && d->newBest) {
            snprintf(r->note, sizeof(r->note), "%s", "New best!");
            r->rightTone = PORT_UI_GOOD;
        }
        if (d->bestMs > 0) {
            clockText(best, sizeof(best), d->bestMs);
            r = addRow(ROW_PAIR, d->newBest ? "Previous best" : "Best", best);
            if (r != NULL) {
                r->rightTone = PORT_UI_DIM;
            }
        }
    }
    for (i = 0; i < d->statCount; i++) {
        const PortResultsStat* s = &d->stats[i];
        if (!s->hasBest && !s->newBest && wrapStat(first, s->label, s->value)) {
            continue;
        }
        r = addRow(ROW_PAIR, s->label, s->value);
        if (r != NULL && s->newBest) {
            snprintf(r->note, sizeof(r->note), "%s", "New best!");
            r->rightTone = PORT_UI_GOOD;
        } else if (r != NULL && s->hasBest) {
            numText(best, sizeof(best), s->best);
            snprintf(r->note, sizeof(r->note), "(%s)", best);
        }
    }
    if (d->outcome == PORT_RESULTS_LOST && (d->fellWhere[0] != '\0' || d->fellTo[0] != '\0')) {
        if (d->fellWhere[0] != '\0') {
            r = addRow(ROW_PAIR, "Fell at", d->fellWhere);
            if (r != NULL) {
                r->rightTone = PORT_UI_RED;
            }
        }
        if (d->fellTo[0] != '\0') {
            r = addRow(ROW_PAIR, "Fell to", d->fellTo);
            if (r != NULL) {
                r->rightTone = PORT_UI_RED;
            }
        }
    }
    if (d->code[0] != '\0') {
        r = addRow(ROW_PAIR, d->codeLabel, d->code);
        if (r != NULL) {
            r->rightTone = PORT_UI_BLUE;
        }
    }
    if (d->rewardCount > 0 && d->rewardCount <= 2 && sRowCount - first + d->rewardCount <= ROWS) {
        for (i = 0; i < d->rewardCount; i++) {
            r = addRow(ROW_ICON, d->rewards[i].text, NULL);
            if (r != NULL) {
                r->icon = d->rewards[i].icon;
                r->made = d->rewards[i].made;
                r->leftTone = PORT_UI_GOOD;
            }
        }
    }
    if (sRowCount == first) {
        addRow(ROW_TEXT, d->outcome == PORT_RESULTS_LEFT ? "The run was left." : "The run is over.", NULL);
    }
    addPages("Summary", first);
    /* Rewards (when more than fit the summary) */
    if (d->rewardCount > 2 || (d->rewardCount > 0 && sRowCount > 0 && sRows[sRowCount - 1].kind != ROW_ICON)) {
        first = sRowCount;
        for (i = 0; i < d->rewardCount; i++) {
            r = addRow(ROW_ICON, d->rewards[i].text, NULL);
            if (r != NULL) {
                r->icon = d->rewards[i].icon;
                r->made = d->rewards[i].made;
                r->leftTone = PORT_UI_GOOD;
            }
        }
        addPages("Rewards", first);
    }
    /* Splits (not one alone that the summary already says: a timed run's only split is its Time, or where it
       fell, so a page of one line; r62's Boss Rush 2.0 from the Shadow Queen: three pages for one fight) */
    if (d->splitCount > 1 ||
        (d->splitCount == 1 &&
         !(d->hasTime && (d->splits[0].done ? d->splits[0].ms > 0
                                             : d->fellWhere[0] != '\0' || d->fellTo[0] != '\0')))) {
        first = sRowCount;
        for (i = 0; i < d->splitCount; i++) {
            const PortResultsSplit* s = &d->splits[i];
            buf[0] = '\0';
            if (s->ms > 0) {
                clockText(buf, sizeof(buf), s->ms);
            }
            r = addRow(ROW_PAIR, s->label, s->done ? buf : (d->outcome == PORT_RESULTS_LEFT ? "Left here" : "Fell"));
            if (r == NULL) {
                break;
            }
            r->leftTone = PORT_UI_INK;
            snprintf(r->mid, sizeof(r->mid), "%s", s->note);
            if (!s->done) {
                r->rightTone = PORT_UI_RED;
            } else if (s->newBest) {
                r->rightTone = PORT_UI_GOOD;
                snprintf(r->note, sizeof(r->note), "%s", "New best!");
            } else if (s->bestMs > 0) {
                char d2[32];
                const long long diff = (long long)s->ms - (long long)s->bestMs;
                clockText(d2, sizeof(d2), (unsigned long long)(diff < 0 ? -diff : diff));
                snprintf(r->note, sizeof(r->note), "%c%s", diff < 0 ? '-' : '+', d2);
            }
        }
        addPages("Splits", first);
    }
    /* Battles */
    if (d->hasBattle) {
        const PortRunStats* b = &d->battle;
        first = sRowCount;
        {
            /* two to a row (the battle recap's full card's columns): one page */
            const char* const kLabel[10] = {"Damage dealt", "Damage taken", "Best hit",    "Turns",
                                            "Stylish moves", "Superguards", "Items used", "Star Power used",
                                            "Battles",       "Enemies defeated"};
            const long long kValue[10] = {b->dealt,   b->taken, b->bestHit, b->turns,   b->stylish,
                                          b->superguards, b->items, b->starPower, b->battles, b->enemies};
            int k;
            for (k = 0; k < 10; k += 2) {
                numText(buf, sizeof(buf), kValue[k]);
                r = addRow(ROW_TWO, kLabel[k], buf);
                if (r != NULL) {
                    snprintf(r->left2, sizeof(r->left2), "%s", kLabel[k + 1]);
                    numText(r->right2, sizeof(r->right2), kValue[k + 1]);
                }
            }
        }
        addPages("Battles", first);
    }
    /* the buttons */
    sButtonCount = 0;
    {
        static const unsigned kOrder[4] = {PORT_RESULTS_RETRY, PORT_RESULTS_NEXT, PORT_RESULTS_MODES, PORT_RESULTS_LEAVE};
        for (i = 0; i < 4; i++) {
            if (d->actions & kOrder[i]) {
                sButtons[sButtonCount++] = kOrder[i];
            }
        }
    }
    /* the first button: Next on a win where there is one, else Retry on a loss, else the first */
    sButton = 0;
    for (i = 0; i < sButtonCount; i++) {
        if ((d->outcome == PORT_RESULTS_WON && sButtons[i] == PORT_RESULTS_NEXT) ||
            (d->outcome == PORT_RESULTS_LOST && sButtons[i] == PORT_RESULTS_RETRY)) {
            sButton = i;
            break;
        }
    }
}

static const char* buttonLabel(unsigned a) {
    switch (a) {
    case PORT_RESULTS_RETRY:
        return gPortResults.retryLabel[0] != '\0' ? gPortResults.retryLabel : "Retry";
    case PORT_RESULTS_NEXT:
        return gPortResults.nextLabel[0] != '\0' ? gPortResults.nextLabel : "Next";
    case PORT_RESULTS_MODES:
        return "Back to Modes";
    default:
        return "Leave";
    }
}

/* --- the layout --------------------------------------------------------------------------------- */

static float cardW(void) {
    const float room = portUiSafeHalfWidth() * 2.0f - 24.0f;
    return CARD_W < room ? CARD_W : room;
}

static float cardLeft(void) {
    return -cardW() / 2.0f;
}

/* button i's box (x, top, w, h) */
/* each button as wide as its own words need (the chosen one's hand and shift included), the room left shared
   evenly: equal widths squeezed es/fr/it's longer labels ("Nouvelle graine", "Torna alle modalità") to tiny type
   beside short ones; only when every label can't fit are they all narrowed alike */
static void buttonBox(int i, float out[4]) {
    /* (the row short of the touch controls at either end on a phone: C sat over Leave, J1 g1a
       lab_pit1000_phone_land 03_result) */
    const float y = CARD_TOP - CARD_H + 20.0f + BTN_H, full = cardW() - PAD_X * 2.0f, gap = 12.0f;
    const float left = portUiTouchLeft(cardLeft() + PAD_X, y, full, BTN_H);
    const float w = portUiTouchRight(cardLeft() + PAD_X, y, full, BTN_H) - left;
    const int n = sButtonCount > 0 ? sButtonCount : 1;
    const float room = w - gap * (float)(n - 1);
    float need[8], total = 0.0f, x = left, extra, fit;
    int k;
    for (k = 0; k < n && k < 8; k++) {
        need[k] = sButtonCount > 0 ? portUiTextWidth(portUiGameText(buttonLabel(sButtons[k])), 0.7f) + 44.0f : room;
        total += need[k];
    }
    extra = total < room ? (room - total) / (float)n : 0.0f;
    fit = total > room ? room / total : 1.0f;
    for (k = 0; k < i && k < 8; k++) {
        x += need[k] * fit + extra + gap;
    }
    out[0] = x;
    out[1] = y;
    out[2] = (i < 8 ? need[i] : room / (float)n) * fit + extra;
    out[3] = BTN_H;
}

/* the page arrows ({L} left of the count, {R} right): x, top, w, h. (Their pictures on the heading's line, the
   count's: at 118 down they hung over the page's rule at 128, the line through both, review gc2 23_results,
   r64_adfix19) */
static void arrowBox(int right, float out[4]) {
    const float x1 = cardLeft() + cardW() - PAD_X;
    out[0] = right ? x1 - 34.0f : x1 - 130.0f;
    out[1] = CARD_TOP - 108.0f;
    out[2] = 34.0f;
    out[3] = 30.0f;
}

static int inside(const float b[4], float x, float y, float grow) {
    return x >= b[0] - grow && x <= b[0] + b[2] + grow && y <= b[1] + grow && y >= b[1] - b[3] - grow;
}

/* --- drawing --------------------------------------------------------------------------------------- */

static PortUiOpen sUi;

static unsigned stampColour(void) {
    /* (each a mid tone under the stamp's dark outline: the left run's was the ink's black, and black inside a dark
       edge read as a smeared, soft blot) */
    return gPortResults.outcome == PORT_RESULTS_WON ? 0xE0A000FFu
           : gPortResults.outcome == PORT_RESULTS_LOST ? 0x5A6A80FFu
                                                       : 0x8A7458FFu;
}

static const char* stampWord(void) {
    if (gPortResults.stamp[0] != '\0') {
        return gPortResults.stamp;
    }
    return gPortResults.outcome == PORT_RESULTS_WON ? "Cleared!" : gPortResults.outcome == PORT_RESULTS_LOST ? "Defeated" : "Left the run";
}

static void icon(float x, float y, int id, float scale, unsigned char a) {
    Vec at = {x, y, 0.0f};
    if (id < 0) {
        return;
    }
    iconDispGxAlpha(&at, ICON_DISP_2D, (u16)id, a, scale);
}

/* paper confetti over a win's first seconds: small flats falling and swaying, the same each time */
static void confetti(float x0, float w, float top, float a) {
    static const unsigned kTone[5] = {0xE04040FFu, 0x40A0E0FFu, 0xF0C020FFu, 0x40C060FFu, 0xC060E0FFu};
    int i;
    if (gPortResults.outcome != PORT_RESULTS_WON || sAge > 200) {
        return;
    }
    /* round the stamp only: from under the title tab (top + 14 .. top - 14; from top + 10 they hid the title's end)
       to over the subtitle (top - 72) when there is one, else to over the heading (top - 104); a flat is 9 tall */
    const float start = top - 16.0f;
    const float band = gPortResults.subtitle[0] != 0 ? 47.0f : 79.0f;
    for (i = 0; i < 28; i++) {
        const unsigned h = (unsigned)i * 2654435761u;
        const float fx = x0 + 20.0f + (float)(h % 1000u) / 1000.0f * (w - 40.0f);
        const float speed = 1.6f + (float)((h >> 10) % 100u) / 60.0f;
        const float y = start - fmodf((float)sAge * speed + (float)((h >> 17) % 110u), band);
        const float sway = (float)((int)((sAge + i * 7) % 40) - 20) * 0.35f;
        const float fade = sAge > 140 ? a * (float)(200 - sAge) / 60.0f : a;
        if (y > start || y < start - band) {
            continue;
        }
        portUiFlat(fx + sway, y, 6.0f, 9.0f, portUiFade(kTone[i % 5], fade), 1.0f);
    }
}

/* the stage's red curtain over the window, parting from the middle as it opens */
static void curtain(float x0, float w, float top) {
    float t, half;
    if (sAge >= CURTAIN + 8) {
        return;
    }
    t = sAge < 8 ? 0.0f : (float)(sAge - 8) / (float)CURTAIN;
    t = t * t * (3.0f - 2.0f * t);
    half = w / 2.0f * (1.0f - t);
    if (half < 1.0f) {
        return;
    }
    portUiFlat(x0, top, half, CARD_H, 0xA01818FFu, 18.0f);
    portUiFlat(x0 + w - half, top, half, CARD_H, 0xA01818FFu, 18.0f);
    portUiFlat(x0, top, w, 16.0f, 0xD8A020FFu, 8.0f); /* (the gold valance over it) */
    /* the folds */
    {
        int k;
        for (k = 1; k < 5; k++) {
            const float fx = half * (float)k / 5.0f;
            portUiFlat(x0 + fx, top, 3.0f, CARD_H, 0x701010FFu, 1.0f);
            portUiFlat(x0 + w - fx, top, 3.0f, CARD_H, 0x701010FFu, 1.0f);
        }
    }
}

static void disp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    const float x0 = cardLeft(), w = cardW(), top = CARD_TOP;
    const float left = x0 + PAD_X, right = x0 + w - PAD_X;
    float a = 1.0f;
    unsigned char ab;
    int i;
    (void)cam;
    (void)param;
    if (sClosing >= 0) {
        a = 1.0f - (float)sClosing / (float)PORT_UI_OPEN_FRAMES;
        if (a <= 0.0f) {
            portRandSetState(seed);
            return;
        }
        portUiWindowKind(PORT_UI_WIN_MENU, x0, top, w, CARD_H, PORT_UI_WHITE, a);
    } else {
        sUi.sound = 1;
        if (!portUiDialog(&sUi, x0, top, w, CARD_H, 0x60)) {
            portRandSetState(seed);
            return;
        }
        a = portUiDialogAlpha(&sUi);
    }
    ab = (unsigned char)(255.0f * a);
    if (gPortResults.title[0] != '\0') {
        const char* t = portUiGameText(gPortResults.title);
        float tw = portUiTextWidth(t, 0.8f) + 48.0f;
        tw = tw > w - 80.0f ? w - 80.0f : tw;
        portUiTitleTab(0.0f, top + 14.0f, tw, t, ab);
    }
    /* the stamp: big, then its size, as a grade's letter lands */
    {
        const int t = sAge - CURTAIN / 2;
        float scale = 1.5f;
        unsigned c = stampColour();
        if (t >= 0) {
            float sa = a;
            if (t < 8) {
                scale *= 1.0f + 0.8f * (float)(8 - t) / 8.0f;
                sa *= (float)t / 8.0f;
            }
            portUiText(0.0f, top - 26.0f + (scale - 1.5f) * 12.0f, scale, portUiFade(c, sa), PORT_UI_CENTRE | PORT_UI_EDGE,
                       w - 60.0f, portUiGameText(stampWord()));
        }
    }
    if (gPortResults.subtitleFmt[0] != '\0') {
        /* (the format in the language of the moment, filled in here) */
        char line[128];
        snprintf(line, sizeof(line), portUiGameText(gPortResults.subtitleFmt), gPortResults.subtitleArgs[0],
                 gPortResults.subtitleArgs[1]);
        portUiText(0.0f, top - 72.0f, 0.65f, portUiFade(PORT_UI_HEAD, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 60.0f,
                   line); /* (already the font's form: portUiGameText's) */
    } else if (gPortResults.subtitle[0] != '\0') {
        portUiText(0.0f, top - 72.0f, 0.65f, portUiFade(PORT_UI_HEAD, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 60.0f,
                   portUiGameText(gPortResults.subtitle));
    }
    /* the page's heading and count */
    if (sPageCount > 0) {
        char pos[16];
        const int p = sPage < sPageCount ? sPage : 0;
        float ab4[4];
        portUiText(left, top - 104.0f, 0.75f, portUiFade(PORT_UI_GOLD, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, w * 0.55f,
                   portUiGameText(sPages[p].heading));
        if (sPageCount > 1) {
            snprintf(pos, sizeof(pos), "%d/%d", p + 1, sPageCount);
            arrowBox(0, ab4);
            portUiText(ab4[0] + 48.0f + 17.0f, top - 106.0f, 0.65f, portUiFade(PORT_UI_HEAD, a), PORT_UI_CENTRE, 0.0f, pos);
            icon(ab4[0] + ab4[2] / 2.0f, ab4[1] - ab4[3] / 2.0f - 4.0f, portUiPadIcon(PAD_TRIGGER_L, 0), 0.6f,
                 p > 0 ? ab : (unsigned char)(ab / 3));
            arrowBox(1, ab4);
            icon(ab4[0] + ab4[2] / 2.0f, ab4[1] - ab4[3] / 2.0f - 4.0f, portUiPadIcon(PAD_TRIGGER_R, 0), 0.6f,
                 p + 1 < sPageCount ? ab : (unsigned char)(ab / 3));
        }
        portUiFlat(left, top - 128.0f, right - left, 2.0f, portUiFade(0xD8D0C0FFu, a), 1.0f);
        for (i = 0; i < sPages[p].count; i++) {
            const Row* r = &sRows[sPages[p].first + i];
            const float y = top - 140.0f - (float)i * ROW_H;
            if (r->kind == ROW_ICON) {
                icon(left + 12.0f, y - 18.0f, r->icon, 0.55f, ab);
                portUiText(left + (r->icon >= 0 ? 32.0f : 0.0f), y, 0.7f, portUiFade(r->leftTone, a), PORT_UI_SQUEEZE,
                           right - left - 32.0f, r->made ? r->left : portUiGameText(r->left));
            } else if (r->kind == ROW_TWO) {
                const float col = (right - left - 28.0f) / 2.0f;
                int c;
                for (c = 0; c < 2; c++) {
                    const float cx = left + (float)c * (col + 28.0f);
                    const char* value = portUiGameText(c == 0 ? r->right : r->right2);
                    char valueCopy[32];
                    float vw;
                    snprintf(valueCopy, sizeof(valueCopy), "%s", value);
                    vw = portUiTextWidth(valueCopy, 0.7f);
                    portUiText(cx + col, y, 0.7f, portUiFade(PORT_UI_INK, a), PORT_UI_RIGHT, 0.0f, valueCopy);
                    portUiText(cx, y, 0.7f, portUiFade(PORT_UI_HEAD, a), PORT_UI_SQUEEZE, col - vw - 10.0f,
                               portUiGameText(c == 0 ? r->left : r->left2));
                }
            } else if (r->kind == ROW_SKIP) {
            } else if (r->kind == ROW_WRAP) {
                portUiText(left, y, 0.7f, portUiFade(r->leftTone, a), PORT_UI_SQUEEZE, right - left,
                           portUiGameText(r->left));
                portUiText(left + 12.0f, y - ROW_H, WRAP_SCALE, portUiFade(r->rightTone, a), PORT_UI_LEFT,
                           right - left - 12.0f, portUiGameText(r->right));
            } else if (r->kind == ROW_TEXT) {
                portUiText(0.0f, y, 0.7f, portUiFade(PORT_UI_INK, a), PORT_UI_CENTRE | PORT_UI_SQUEEZE, right - left,
                           portUiGameText(r->left));
            } else {
                float noteW = 0.0f;
                const char* note = r->note[0] != '\0' ? portUiGameText(r->note) : NULL;
                char noteCopy[96];
                const char* value;
                float vw;
                if (note != NULL) {
                    snprintf(noteCopy, sizeof(noteCopy), "%s", note);
                    noteW = portUiTextWidth(noteCopy, 0.6f);
                    noteW = noteW > 150.0f ? 150.0f : noteW;
                    portUiText(right, y - 2.0f, 0.6f, portUiFade(r->rightTone == PORT_UI_GOOD ? PORT_UI_GOOD : PORT_UI_DIM, a),
                               PORT_UI_RIGHT | PORT_UI_SQUEEZE, 150.0f, noteCopy);
                    noteW += 14.0f;
                }
                {
                    /* the value's room: all the row leaves beside its label when there's no mid note, never less
                       than 45% (a puzzle's Hint, a sentence, was squeezed into 45% to the smallest letters on the
                       card beside a short "Hint", lab_this_week_mouse 03_results, r62_adfix14) */
                    char labelCopy[96];
                    float vroom = (right - left) * 0.45f;
                    snprintf(labelCopy, sizeof(labelCopy), "%s", portUiGameText(r->left));
                    if (r->mid[0] == 0) {
                        const float spare = right - left - noteW - portUiTextWidth(labelCopy, 0.7f) - 24.0f;
                        vroom = spare > vroom ? spare : vroom;
                    }
                    value = portUiGameText(r->right);
                    vw = portUiTextWidth(value, 0.7f);
                    vw = vw > vroom ? vroom : vw;
                    portUiText(right - noteW, y, 0.7f, portUiFade(r->rightTone, a), PORT_UI_RIGHT | PORT_UI_SQUEEZE,
                               vroom, value);
                }
                if (r->mid[0] != 0) {
                    const float room = right - left - noteW - vw - 16.0f;
                    portUiText(left, y, 0.7f, portUiFade(r->leftTone, a), PORT_UI_SQUEEZE, room * 0.62f,
                               portUiGameText(r->left));
                    portUiText(left + room * 0.64f, y - 2.0f, 0.6f, portUiFade(PORT_UI_DIM, a), PORT_UI_SQUEEZE,
                               room * 0.36f, portUiGameText(r->mid));
                } else {
                    portUiText(left, y, 0.7f, portUiFade(r->leftTone, a), PORT_UI_SQUEEZE,
                               right - left - noteW - vw - 16.0f, portUiGameText(r->left));
                }
            }
        }
    }
    /* the buttons */
    for (i = 0; i < sButtonCount; i++) {
        float b[4];
        const int chosen = i == sButton;
        buttonBox(i, b);
        portUiKey(b[0], b[1], b[2], b[3], chosen, ab);
        portUiText(b[0] + b[2] / 2.0f + (chosen ? 10.0f : 0.0f), b[1] - 8.0f, 0.7f, portUiFade(chosen ? PORT_UI_BLUE : PORT_UI_INK, a),
                   PORT_UI_CENTRE | PORT_UI_SQUEEZE, b[2] - (chosen ? 40.0f : 16.0f), portUiGameText(buttonLabel(sButtons[i])));
        if (chosen && sClosing < 0) {
            portUiCursor(b[0] + 4.0f, b[1] - b[3] / 2.0f);
        }
    }
    if (sClosing < 0) {
        confetti(x0, w, top, a);
        curtain(x0, w, top);
    }
    portRandSetState(seed);
}

/* --- opening, closing ----------------------------------------------------------------------------- */

static int fieldIdle(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && !seqCheckSeq() && fadeIsFinish() &&
           !portModeHoldingBlack() && marioStGetSystemLevel() == 0 && !winCheck();
}

static void openNow(void) {
    sShowing = 1;
    sAge = 0;
    sPage = 0;
    sClosing = -1;
    build();
    fitHeight();
    memset(&sUi, 0, sizeof(sUi));
    if (gPortResults.when == PORT_RESULTS_IN_FIELD && gp != NULL && !gp->inBattle && marioStGetSystemLevel() == 0) {
        marioStSystemLevel(1); /* (the field waits under it) */
        sOwnLevel = 1;
        statusWinForceClose();
    }
    portResultsSetState(2);
    if (!(gPortResults.flags & PORT_RESULTS_QUIET)) {
        if (gPortResults.outcome == PORT_RESULTS_WON) {
            psndSFXOn("BGM_FF_ENV_SUCCESS1");
            if (gp != NULL && gp->inBattle) {
                BattleAudienceSoundCheer(120, 60); /* (the audience, where there is one) */
            }
        } else if (gPortResults.outcome == PORT_RESULTS_LOST) {
            psndSFXOn("BGM_FF_ENV_BOKE1"); /* (the game's comic flop: its sad trombone) */
        }
    }
    printf("[results] shown: %s (%d pages, %d buttons)\n", gPortResults.modeKey, sPageCount, sButtonCount);
    fflush(stdout);
}

static const char* sPickedBy = "A"; /* how the action was chosen: "A", "B", "pointer", "test" */
int portResultsClosing(void) {
    return sShowing && sClosing >= 0;
}

const char* portResultsPickedBy(void) {
    return sPickedBy;
}

static void closeWith(unsigned action) {
    if (!sShowing || sClosing >= 0) {
        return;
    }
    sPicked = action;
    sClosing = 0;
    portUiSfx(action == PORT_RESULTS_LEAVE ? PORT_UI_SFX_CLOSE : PORT_UI_SFX_OK);
}

static void finishClose(void) {
    sShowing = 0;
    sClosing = -1;
    if (sOwnLevel) {
        marioStSystemLevel(0);
        sOwnLevel = 0;
        statusWinForceCloseClear();
    }
    portResultsClosed(sPicked);
}

static void turnPage(int dir) {
    const int to = sPage + dir;
    if (to < 0 || to >= sPageCount) {
        portUiSfx(PORT_UI_SFX_CANT);
        return;
    }
    sPage = to;
    psndSFXOn((const char*)0x20035); /* (the journal's page turn) */
    printf("[results] page %d (%s)\n", sPage + 1, sPages[sPage].heading);
    fflush(stdout);
}

static void moveButton(int dir) {
    const int to = sButton + dir;
    if (to < 0 || to >= sButtonCount) {
        return;
    }
    sButton = to;
    portUiSfx(PORT_UI_SFX_MOVE);
}

/* tests ($TTYD_RESULTS_DEMO=won|lost|left, from game frame $TTYD_RESULTS_DEMO_FRAME, default 300, in the field):
   a made-up run with every part filled, for the screen's own captures in every size, language and input */
static void demoFrame(void) {
    static int sFrames, sDone;
    const char* demo = getenv("TTYD_RESULTS_DEMO");
    const char* at = getenv("TTYD_RESULTS_DEMO_FRAME");
    static const char* const kBoss[] = {"Blooper", "Gold Fuzzy", "Hooktail", "Magnus von Grapple", "Grubba",
                                        "Doopliss", "Cortez", "Smorg", "Magnus von Grapple 2.0", "Bonetail"};
    PortRunStats st;
    int out, i, n;
    if (sDone && getenv("TTYD_RESULTS_DEMO_REPEAT") != NULL && portResultsUp() == 0 && !sShowing) {
        sDone = 0; /* (tests: again once closed, for the next way out) */
        sFrames = 0;
    }
    if (demo == NULL || demo[0] == '\0' || sDone || !fieldIdle() || ++sFrames < (at != NULL ? atoi(at) : 300)) {
        return;
    }
    sDone = 1;
    out = strcmp(demo, "lost") == 0 ? PORT_RESULTS_LOST : strcmp(demo, "left") == 0 ? PORT_RESULTS_LEFT : PORT_RESULTS_WON;
    n = out == PORT_RESULTS_WON ? 10 : 7;
    portResultsBegin("demo", "Boss rush", out, PORT_RESULTS_NO_RECORDS);
    portResultsTime(out == PORT_RESULTS_WON ? 1834500ULL : 1201200ULL, 1902300ULL);
    for (i = 0; i < n; i++) {
        const int done = out == PORT_RESULTS_WON || i < n - 1;
        portResultsSplit(kBoss[i], done ? 120000ULL + (unsigned long long)i * 13700ULL : 0, done);
        if (i % 3 == 0) {
            portResultsSplitNote("3 turns");
        }
    }
    portResultsStat("Bosses beaten", out == PORT_RESULTS_WON ? "10/10" : "6/10");
    portResultsStat("Loadout", "Mid-game");
    memset(&st, 0, sizeof(st));
    st.battles = n;
    st.won = out == PORT_RESULTS_WON ? n : n - 1;
    st.lost = out == PORT_RESULTS_LOST;
    st.dealt = 1873;
    st.taken = 96;
    st.bestHit = 24;
    st.turns = 61;
    st.stylish = 37;
    st.superguards = 5;
    st.items = 9;
    st.starPower = 6;
    st.enemies = 23;
    portResultsBattleStats(&st);
    if (out == PORT_RESULTS_WON) {
        /* (as the modes make them: in the game's encoding, the item's name the game's own) */
        portResultsRewardMade(itemDataTable[ITEM_COIN].icon_id, portUiGameFormat("+%d coins", 120));
        portResultsRewardMade(itemDataTable[ITEM_POWER_PLUS_P].icon_id,
                              msgSearch(itemDataTable[ITEM_POWER_PLUS_P].name));
        portResultsRewardMade(itemDataTable[ITEM_SHOOTING_STAR].icon_id, portUiGameFormat("Encore %d is open", 2));
    } else if (out == PORT_RESULTS_LOST) {
        portResultsFell("7/10", "Doopliss");
    }
    portResultsCode("Seed", "7KQ2-99XA");
    portResultsActions(PORT_RESULTS_RETRY | PORT_RESULTS_NEXT | PORT_RESULTS_MODES | PORT_RESULTS_LEAVE, NULL);
    if (out == PORT_RESULTS_WON) {
        /* the Playbill's pays for the run (they show as Rewards rows when the Playbill is on) */
        portModePlayed(PB_BOSSES);
        portModeGoal(PB_BOSSES, "rush");
        portModeRank(PB_BOSSES, 1);
    }
    portResultsShow(PORT_RESULTS_IN_FIELD);
}

void portResultsFrame(void) {
    demoFrame();
    if (!sShowing) {
        const int state = portResultsUp();
        if (state == 1 && (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_GAME_OVER)) {
            gPortResults.act = NULL; /* (a result still waiting as the game went back to the title: dropped) */
            portResultsClosed(PORT_RESULTS_LEAVE);
            return;
        }
        if (state == 1 && gPortResults.serial != sSeenSerial) {
            if (gPortResults.when == PORT_RESULTS_NOW) {
                sSeenSerial = gPortResults.serial;
                openNow();
            } else if (fieldIdle()) {
                if (++sFieldWait >= 20) { /* (the room settled first) */
                    sFieldWait = 0;
                    sSeenSerial = gPortResults.serial;
                    openNow();
                }
            } else {
                sFieldWait = 0;
            }
        }
        if (!sShowing) {
            return;
        }
    }
    if (gp == NULL || seqGetSeq() == SEQ_TITLE || seqGetSeq() == SEQ_GAME_OVER) {
        /* (back to the title or a Game Over: gone, and no mode's act runs: nothing of the run is left to act on) */
        sShowing = 0;
        sClosing = -1;
        sOwnLevel = 0;
        gPortResults.act = NULL;
        sPicked = PORT_RESULTS_LEAVE;
        portResultsClosed(PORT_RESULTS_LEAVE);
        return;
    }
    if (gPortResults.serial != sSeenSerial && portResultsUp() == 1) {
        /* (a new result shown over this one: this one gives way) */
        sShowing = 0;
        sClosing = -1;
        return;
    }
    sAge++;
    if (sClosing >= 0) {
        if (++sClosing > PORT_UI_OPEN_FRAMES) {
            finishClose();
            return;
        }
    } else {
        /* the mouse and touch: a button, an arrow */
        float gx, gy, b[4];
        int how, i;
        for (i = 0; i < sButtonCount; i++) {
            /* (a finger on the touch C-stick over a button is the button's: C is nothing here, portResultsPad; on a
               phone held sideways C sat on Leave) */
            buttonBox(i, b);
            portMenuKeyZone(b[0] - 4.0f, b[1] - b[3] - 4.0f, b[0] + b[2] + 4.0f, b[1] + 4.0f);
        }
        how = portMenuPoint(&gx, &gy);
        if (how != 0 && sAge > CURTAIN) {
            for (i = 0; i < sButtonCount; i++) {
                buttonBox(i, b);
                if (inside(b, gx, gy, 4.0f)) {
                    if (how == 1) {
                        sButton = i;
                        sPickedBy = "pointer";
                        closeWith(sButtons[i]);
                    } else if (sButton != i) {
                        sButton = i;
                        portUiSfx(PORT_UI_SFX_MOVE);
                    }
                }
            }
            if (how == 1 && sPageCount > 1) {
                arrowBox(0, b);
                if (inside(b, gx, gy, 10.0f)) {
                    turnPage(-1);
                }
                arrowBox(1, b);
                if (inside(b, gx, gy, 10.0f)) {
                    turnPage(1);
                }
            }
            /* a click or a tap outside the window: Leave, as B (and Esc and a right click, the game's B here) */
            b[0] = cardLeft();
            b[1] = CARD_TOP + 28.0f; /* (its title tab counts as inside) */
            b[2] = cardW();
            b[3] = CARD_H + 28.0f;
            if (how == 1 && sClosing < 0 && !inside(b, gx, gy, 0.0f)) {
                sPickedBy = "pointer";
                closeWith(PORT_RESULTS_LEAVE);
            }
        }
        {
            /* tests: the pick by itself */
            const unsigned pick = portResultsTestPick();
            const char* hold = getenv("TTYD_RESULTS_HOLD");
            if (pick != 0 && sAge >= (hold != NULL ? atoi(hold) : 90)) {
                sPickedBy = "test";
                closeWith((gPortResults.actions & pick) ? pick : PORT_RESULTS_LEAVE);
            }
        }
    }
    dispEntry(CAMERA_2D, 950.0f, 2, disp, NULL);
}

int portResultsButtonAt(const char* label, float* gx, float* gy) {
    int i;
    if (!sShowing || sClosing >= 0 || label == NULL) {
        return 0;
    }
    for (i = 0; i < sButtonCount; i++) {
        if (strcmp(buttonLabel(sButtons[i]), label) == 0) {
            float b[4];
            buttonBox(i, b);
            *gx = b[0] + b[2] / 2.0f;
            *gy = b[1] - b[3] / 2.0f;
            return 1;
        }
    }
    return 0;
}

void portResultsPad(PADStatus* pads) {
    static u16 sHeld = 0xFFFF;
    u16 now = 0, pressed;
    int i;
    if (!sShowing) {
        sHeld = 0xFFFF; /* (what's held as it opens doesn't count until let go) */
        return;
    }
    portMenuMark(0xF); /* (every controller's confirm and back: port/include/port/menu_buttons.h) */
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        if (pads[i].err == PAD_ERR_NONE) {
            now |= pads[i].button;
            if (pads[i].stickX > 48) {
                now |= PAD_BUTTON_RIGHT;
            } else if (pads[i].stickX < -48) {
                now |= PAD_BUTTON_LEFT;
            }
            if (pads[i].stickY > 48) {
                now |= PAD_BUTTON_UP;
            } else if (pads[i].stickY < -48) {
                now |= PAD_BUTTON_DOWN;
            }
            if (pads[i].triggerLeft > 150) {
                now |= PAD_TRIGGER_L;
            }
            if (pads[i].triggerRight > 150) {
                now |= PAD_TRIGGER_R;
            }
        }
    }
    pressed = now & (u16)~sHeld;
    sHeld = now;
    if (pressed != 0 && getenv("TTYD_INPUT") != NULL) {
        printf("[results] pads: pressed 0x%04x\n", (unsigned)pressed); /* (tests: what reached the screen) */
        fflush(stdout);
    }
    if (sAge > CURTAIN && sClosing < 0) {
        if (pressed & PAD_BUTTON_A) {
            sPickedBy = "A";
            closeWith(sButtons[sButton]);
        } else if (pressed & (PAD_BUTTON_B | PAD_BUTTON_X)) {
            /* (X too: a controller's east button is the game's X in the field, and its first press as the screen
               opens can come before the menu layer moves it onto B; X has nothing else to do here) */
            for (i = 0; i < sButtonCount; i++) {
                if (sButtons[i] == PORT_RESULTS_LEAVE) {
                    sButton = i;
                }
            }
            sPickedBy = "B";
            closeWith(PORT_RESULTS_LEAVE);
        } else if (pressed & PAD_BUTTON_LEFT) {
            moveButton(-1);
        } else if (pressed & PAD_BUTTON_RIGHT) {
            moveButton(1);
        } else if (pressed & (PAD_TRIGGER_L | PAD_BUTTON_UP)) {
            turnPage(-1);
        } else if (pressed & (PAD_TRIGGER_R | PAD_BUTTON_DOWN)) {
            turnPage(1);
        }
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
    }
}
