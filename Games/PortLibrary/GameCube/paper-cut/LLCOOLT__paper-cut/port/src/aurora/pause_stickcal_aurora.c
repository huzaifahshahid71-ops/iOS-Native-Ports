/* Stick calibration's page in the Start menu (Settings, Controls, "Calibrate sticks...": a Lab, "stick_cal";
 * port/include/port/stick_cal.h), in the game's windows and font.
 *
 * Left, the rows: which controller, Calibrate (the guided measuring), the GameCube controller preset, the
 * inner dead zone and the outer range, Reset and Back. Right, the two sticks live: the ring is the game's
 * full range, the blue outline what the controller reaches (once measured or preset), the grey dot the stick
 * itself and the red dot what the game gets; around the stick's picture eight marks, one a direction: green
 * once Mario would run that way, red when pushed that way and only walking.
 *
 * Calibrate: "let go" (the sticks' rest taken once they are still), "roll the stick around the edge twice",
 * the same for the C-stick (or skipped), then a try-out with Save and Cancel. The rolling needs the stick;
 * everything else works from a controller's buttons, the keyboard, the mouse and touch (each row and key
 * under the pointer; a second click or tap on the chosen row is {A}). */
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/button_markup.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/stick_cal.h"
#include "port/text_fit.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SFX_MOVE ((const char*)0x20005)
#define SFX_OK ((const char*)0x20012)
#define SFX_BACK ((const char*)0x20013)
#define SFX_CANT ((const char*)0x20014)

#define PANEL_X (-250.0f)
#define PANEL_W 500.0f
#define TOP 132.0f
#define ROW_X (-222.0f)
#define ROW_Y(i) (TOP - 6.0f - (float)(i) * 29.0f)
#define ROW_H 26.0f
#define ROW_R (-12.0f) /* the rows' right end */
#define PIC 92.0f
#define PIC_X0 6.0f
#define PIC_X1 126.0f
#define PIC_Y (TOP - 2.0f)
#define KEY_Y (TOP - 196.0f)
#define KEY_W 100.0f
#define KEY_H 28.0f

enum { ROW_PAD, ROW_MEASURE, ROW_PRESET, ROW_INNER, ROW_OUTER, ROW_RESET, ROW_BACK, ROWS };

static const char* const kRow[ROWS] = {"Controller",      "Calibrate",   "GameCube controller preset",
                                        "Inner dead zone", "Outer range", "Reset",
                                        "Back"};
static const char* const kRowHelp[ROWS] = {
    "The controller these rows are for. Calibration is kept for each kind of controller.",
    "{A} measures this controller's sticks: where they rest and how far they go in every direction.",
    "{A} sets this controller as a GameCube controller: an eight-cornered gate that reaches about three quarters.",
    "How far the stick moves from rest before it counts. More hides a stick that drifts.",
    "How much of the stick's reach is a full push. Less reaches full speed sooner.",
    "{A} forgets this controller's calibration: it is read as it is again.",
    "Back to the settings.",
};

static int sRow, sPad;
static int sMark[8]; /* a direction's mark: 0 not tried, 1 pushed and walking, 2 running */
static char sHelp[320];

static int padThere(int port) {
    return portStickCalPortGuid(port)[0] != '\0';
}

static int nextPad(int from, int dir) {
    int i;
    for (i = 1; i <= 4; i++) {
        const int p = (from + dir * i + 16) % 4;
        if (padThere(p)) {
            return p;
        }
    }
    return from;
}

static void marksClear(void) {
    memset(sMark, 0, sizeof(sMark));
}

static void pageOpen(int arg) {
    (void)arg;
    portStickCalWizardCancel();
    sRow = ROW_MEASURE;
    sPad = padThere(0) ? 0 : nextPad(0, 1);
    marksClear();
    printf("[stickcal] page open (port %d%s)\n", sPad + 1, padThere(sPad) ? "" : ", no controller");
    fflush(stdout);
}

/* this controller's record as the rows change it: what it has, or a plain one */
static PortStickCal recordNow(void) {
    PortStickCal c;
    const PortStickCal* have = portStickCalFind(portStickCalPortGuid(sPad));
    memset(&c, 0, sizeof(c));
    snprintf(c.guid, sizeof(c.guid), "%s", portStickCalPortGuid(sPad));
    if (have != NULL) {
        c = *have;
    } else {
        portStickCalClear(&c);
    }
    return c;
}

static void slide(int row, int dir) {
    PortStickCal c = recordNow();
    int* v = row == ROW_INNER ? &c.inner : &c.outer;
    const int lo = row == ROW_INNER ? 0 : 50, hi = row == ROW_INNER ? 40 : 100;
    const int to = *v + dir * 5 < lo ? lo : *v + dir * 5 > hi ? hi : *v + dir * 5;
    if (to == *v) {
        psndSFXOn(SFX_CANT);
        return;
    }
    *v = to;
    if (c.source == PORT_STICKCAL_NONE) {
        c.source = PORT_STICKCAL_MANUAL;
    }
    c.on = 1;
    portStickCalPut(&c);
    marksClear();
    psndSFXOn(SFX_MOVE);
}

/* A on a row; -1: back */
static int act(int row) {
    if (row == ROW_BACK) {
        psndSFXOn(SFX_BACK);
        return -1;
    }
    if (!padThere(sPad)) {
        psndSFXOn(SFX_CANT);
        return 0;
    }
    switch (row) {
    case ROW_PAD:
        sPad = nextPad(sPad, 1);
        marksClear();
        psndSFXOn(SFX_MOVE);
        break;
    case ROW_MEASURE:
        portStickCalWizardBegin(sPad);
        marksClear();
        psndSFXOn(SFX_OK);
        break;
    case ROW_PRESET: {
        PortStickCal c = recordNow();
        portStickCalPreset(&c);
        portStickCalPut(&c);
        marksClear();
        psndSFXOn(SFX_OK);
        printf("[stickcal] page: GameCube controller preset\n");
        fflush(stdout);
        break;
    }
    case ROW_RESET:
        portStickCalRemove(portStickCalPortGuid(sPad));
        marksClear();
        psndSFXOn(SFX_OK);
        break;
    default:
        psndSFXOn(SFX_CANT); /* (a number: left and right) */
        break;
    }
    return 0;
}

static int inBox(float gx, float gy, float x, float y, float w, float h) {
    return gx >= x && gx <= x + w && gy <= y && gy >= y - h;
}

/* the calibration shown and tried now: the measuring's own, else the controller's */
static const PortStickCal* shown(int* corrects) {
    const int step = portStickCalWizardStep();
    const PortStickCal* c;
    if (step != PORT_STICKCAL_STEP_NONE) {
        *corrects = step == PORT_STICKCAL_STEP_REVIEW;
        return portStickCalWizardDraft();
    }
    c = portStickCalFind(portStickCalPortGuid(sPad));
    *corrects = c != NULL && c->on;
    return c;
}

static void corrected(int stick, int* x, int* y) {
    int corrects = 0;
    const PortStickCal* c = shown(&corrects);
    signed char cx, cy;
    portStickCalRaw(sPad, stick, x, y);
    cx = (signed char)*x;
    cy = (signed char)*y;
    if (c != NULL && corrects) {
        portStickCalMap(c, stick, &cx, &cy);
    }
    *x = cx;
    *y = cy;
}

/* the stick's marks: the direction pushed now runs, or only walks */
static void marksFrame(void) {
    int x, y, e;
    float a;
    corrected(0, &x, &y);
    if (x * x + y * y < 42 * 42) {
        return;
    }
    a = atan2f((float)y, (float)x);
    if (a < 0.0f) {
        a += 6.2831853f;
    }
    e = (int)(a / 6.2831853f * 8.0f + 0.5f) & 7;
    if (portStickCalRuns(x, y)) {
        if (sMark[e] != 2) {
            printf("[stickcal] page: direction %d runs\n", e);
            fflush(stdout);
        }
        sMark[e] = 2;
    } else if (sMark[e] == 0) {
        sMark[e] = 1;
    }
}

static int main_(WindowWork* wp) {
    const int step = portStickCalWizardStep();
    float gx = 0.0f, gy = 0.0f;
    const int point = portMenuPoint(&gx, &gy);
    const int a = (wp->buttonTrg & PAD_BUTTON_A) != 0, b = (wp->buttonTrg & PAD_BUTTON_B) != 0;
    int i, onRow = 0;
    marksFrame();
    if (step != PORT_STICKCAL_STEP_NONE) {
        /* measuring: the sticks are its own; {B} or Cancel leaves it, {A} skips the C-stick or saves */
        const int clickCancel = point == 1 && inBox(gx, gy, ROW_X, KEY_Y, KEY_W, KEY_H);
        const int clickGo = point == 1 && inBox(gx, gy, ROW_X + KEY_W + 8.0f, KEY_Y, KEY_W, KEY_H);
        portStickCalWizardFrame();
        if (b || clickCancel) {
            portStickCalWizardCancel();
            marksClear();
            psndSFXOn(SFX_BACK);
        } else if ((a || clickGo) && step == PORT_STICKCAL_STEP_ROLL_C) {
            portStickCalWizardSkip();
            psndSFXOn(SFX_MOVE);
        } else if ((a || clickGo) && step == PORT_STICKCAL_STEP_REVIEW) {
            psndSFXOn(portStickCalWizardSave() ? SFX_OK : SFX_CANT);
            marksClear();
        }
        if (portStickCalWizardStep() != step && portStickCalWizardStep() != PORT_STICKCAL_STEP_NONE) {
            marksClear();
            psndSFXOn(SFX_OK); /* (a step measured: on to the next) */
        }
        wp->helpTgtX = ROW_X - 24.0f;
        wp->helpTgtY = KEY_Y - KEY_H / 2.0f;
        return 0;
    }
    if (b) {
        psndSFXOn(SFX_BACK);
        return -1;
    }
    for (i = 0; point != 0 && i < ROWS; i++) {
        if (inBox(gx, gy, ROW_X - 8.0f, ROW_Y(i) + 4.0f, ROW_R - ROW_X + 16.0f, ROW_H + 3.0f)) {
            onRow = 1;
        }
    }
    if (onRow) {
        for (i = 0; i < ROWS; i++) {
            if (!inBox(gx, gy, ROW_X - 8.0f, ROW_Y(i) + 4.0f, ROW_R - ROW_X + 16.0f, ROW_H + 3.0f)) {
                continue;
            }
            if (sRow != i) {
                sRow = i;
                psndSFXOn(SFX_MOVE);
                if (point == 1 && (i == ROW_INNER || i == ROW_OUTER) && gx >= ROW_R - 96.0f) {
                    slide(i, gx < ROW_R - 48.0f ? -1 : 1); /* (its - and + keys, at once) */
                }
            } else if (point == 1) {
                if (i == ROW_INNER || i == ROW_OUTER) {
                    slide(i, gx < ROW_R - 48.0f ? -1 : 1);
                } else if (act(i) < 0) {
                    return -1;
                }
            }
            break;
        }
    } else if (a) {
        if (act(sRow) < 0) {
            return -1;
        }
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? -1 : 1) + ROWS) % ROWS;
        psndSFXOn(SFX_MOVE);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const int dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
        if (sRow == ROW_PAD) {
            const int to = nextPad(sPad, dir);
            if (to != sPad) {
                sPad = to;
                marksClear();
                psndSFXOn(SFX_MOVE);
            }
        } else if ((sRow == ROW_INNER || sRow == ROW_OUTER) && padThere(sPad)) {
            slide(sRow, dir);
        }
    }
    wp->helpTgtX = ROW_X - 24.0f;
    wp->helpTgtY = ROW_Y(sRow) - 9.0f;
    return 0;
}

static const char* help(void) {
    const char* text;
    switch (portStickCalWizardStep()) {
    case PORT_STICKCAL_STEP_REST:
        text = "Let go of both sticks and wait a moment.";
        break;
    case PORT_STICKCAL_STEP_ROLL:
        text = "Push the stick all the way and roll it around the edge twice. {B} cancels.";
        break;
    case PORT_STICKCAL_STEP_ROLL_C:
        text = "Now the C-stick: all the way, around the edge twice. {A} skips it.";
        break;
    case PORT_STICKCAL_STEP_REVIEW:
        text = "Try the stick: a mark turns green when Mario would run that way. {A} saves, {B} cancels.";
        break;
    default:
        text = padThere(sPad) || sRow == ROW_BACK ? kRowHelp[sRow] : "No controller is connected.";
        break;
    }
    portPauseWrap(portTrGame(text), sHelp, sizeof(sHelp));
    return sHelp;
}

/* --- drawing ------------------------------------------------------------------------------------------ */

static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};
static const GXColor kDim = {0xA0, 0xA0, 0xA0, 0xFF};
static const GXColor kGold = {0xB0, 0x5A, 0x00, 0xFF};
static const GXColor kGood = {0x1E, 0x8A, 0x2E, 0xFF};
static const GXColor kRed = {0xD0, 0x20, 0x20, 0xFF};

/* one line at (x, y) (its top left; right: x its right end), narrowed to w */
static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    const f32 textWas = portButtonsGameTextScale(s); /* (a {A} in it: centred on the letters at s, button_markup.h) */
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full * s > w ? w / full : s;
    portTextFit("stickcal-text", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c,
               "%s", t);
    portButtonsGameTextScale(textWas);
}

/* the same centred on cx */
static void textMid(f32 cx, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    const f32 full = (f32)FontGetMessageWidth(t) * s;
    text(cx - (full < w ? full : w) / 2.0f, y, w, s, c, t, 0);
}

/* several lines broken between words to w; returns the y under them */
static f32 para(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    static char lines[6][PORT_PAUSE_WRAP_LINE];
    const int n = portPauseWrapLines(t, w, s, lines, 6);
    int i;
    for (i = 0; i < n; i++, y -= 26.0f * s) {
        text(x, y, w, s, c, lines[i], 0);
    }
    return y;
}

static void dot(f32 cx, f32 cy, f32 r, unsigned rgba) {
    portUiFlat(cx - r, cy + r, r * 2.0f, r * 2.0f, rgba, r);
}

static f32 within(f32 v, f32 lim) {
    return v < -lim ? -lim : v > lim ? lim : v;
}

/* a stick's picture, its top left at (x, y) */
static void picture(f32 x, f32 y, int stick) {
    const f32 mx = x + PIC / 2.0f, my = y - PIC / 2.0f, k = (PIC / 2.0f - 13.0f) / 127.0f, lim = PIC / 2.0f - 5.0f;
    int corrects = 0, rx, ry, cx, cy, i;
    const PortStickCal* c = shown(&corrects);
    portUiFlat(x, y, PIC, PIC, 0xECE4D4FFu, 10.0f);
    for (i = 0; i < PORT_STICKCAL_SECTORS; i++) {
        /* the game's full range, then what this controller reaches */
        const f32 a = (f32)i * 6.2831853f / (f32)PORT_STICKCAL_SECTORS;
        dot(mx + cosf(a) * 127.0f * k, my + sinf(a) * 127.0f * k, 1.1f, 0x8A8070FFu);
        if (c != NULL && c->stick[stick].reach[i] != 0) {
            const f32 r = (f32)c->stick[stick].reach[i];
            dot(mx + within(((f32)c->stick[stick].cx + cosf(a) * r) * k, lim),
                my + within(((f32)c->stick[stick].cy + sinf(a) * r) * k, lim), 1.6f, PORT_UI_TAB);
        }
    }
    if (stick == 0) {
        for (i = 0; i < 8; i++) {
            static const signed char kDir[8][2] = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
            dot(mx + (f32)kDir[i][0] * (lim - 1.0f), my + (f32)kDir[i][1] * (lim - 1.0f), 3.5f,
                sMark[i] == 2 ? PORT_UI_GOOD : sMark[i] == 1 ? PORT_UI_RED : 0xC4BAA8FFu);
        }
    }
    portStickCalRaw(sPad, stick, &rx, &ry);
    corrected(stick, &cx, &cy);
    dot(mx + within((f32)rx * k, lim), my + within((f32)ry * k, lim), 3.5f, 0x707070FFu);
    dot(mx + within((f32)cx * k, lim), my + within((f32)cy * k, lim), 2.5f, PORT_UI_RED);
}

static void key(f32 x, f32 y, const char* label) {
    portUiKey(x, y, KEY_W, KEY_H, 0, 0xFF);
    textMid(x + KEY_W / 2.0f, y - 5.0f, KEY_W - 12.0f, 0.6f, kBlack, portTrGame(label));
}

static const char* sourceName(const PortStickCal* c) {
    if (c == NULL || !c->on) {
        return "Off";
    }
    return c->source == PORT_STICKCAL_MEASURED ? "Measured" : c->source == PORT_STICKCAL_GAMECUBE ? "GameCube" : "By hand";
}

static void disp(WindowWork* wp, float x, float y) {
    const int step = portStickCalWizardStep();
    const int there = padThere(sPad);
    const PortStickCal* have = portStickCalFind(portStickCalPortGuid(sPad));
    char num[64];
    int i, runs = 0, short_ = 0;
    winKirinukiGX(wp, 0, x + PANEL_X, y + TOP + 12.0f, PANEL_W, 270.0f);
    if (step == PORT_STICKCAL_STEP_NONE) {
        for (i = 0; i < ROWS; i++) {
            const f32 ry = y + ROW_Y(i);
            const int dim = !there && i != ROW_BACK;
            const GXColor c = dim ? kDim : sRow == i ? kBlack : kGrey;
            const int number = i == ROW_INNER || i == ROW_OUTER;
            text(x + ROW_X, ry, number ? 108.0f : i == ROW_PAD ? 84.0f : i == ROW_MEASURE ? 110.0f : ROW_R - ROW_X, 0.7f,
                 c, portTrGame(kRow[i]), 0);
            if (i == ROW_PAD) {
                text(x + ROW_R, ry, 118.0f, 0.7f, c, there ? portStickCalPortName(sPad) : portTrGame("None"), 1);
            } else if (i == ROW_MEASURE) {
                text(x + ROW_R, ry, 92.0f, 0.7f, have != NULL && have->on ? kGood : c, portTrGame(sourceName(have)), 1);
            } else if (number) {
                /* a number between its - and + keys (the pointer's; left and right do the same) */
                const int v = i == ROW_INNER ? (have != NULL ? have->inner : 0) : (have != NULL ? have->outer : 100);
                portUiKey(x + ROW_R - 96.0f, ry + 2.0f, 24.0f, 22.0f, 0, dim ? 0x80 : 0xFF);
                textMid(x + ROW_R - 84.0f, ry - 1.0f, 20.0f, 0.7f, c, "-");
                portUiKey(x + ROW_R - 24.0f, ry + 2.0f, 24.0f, 22.0f, 0, dim ? 0x80 : 0xFF);
                textMid(x + ROW_R - 12.0f, ry - 1.0f, 20.0f, 0.7f, c, "+");
                snprintf(num, sizeof(num), "%d%%", v);
                textMid(x + ROW_R - 48.0f, ry, 44.0f, 0.7f, c, num);
            }
        }
    } else {
        /* measuring: what to do now, how far along, and its keys */
        static const char* const kTitle[] = {"", "Step 1 of 3", "Step 2 of 3", "Step 3 of 3", "Try it"};
        static const char* const kDo[] = {
            "",
            "Let go of both sticks.",
            "Push the stick all the way and roll it around the edge twice.",
            "Now the C-stick: all the way, around the edge twice.",
            "Push the stick every way. Each mark turns green when Mario would run that way.",
        };
        f32 ty = y + TOP - 6.0f;
        text(x + ROW_X, ty, ROW_R - ROW_X, 0.8f, kGold, portTrGame(kTitle[step]), 0);
        ty = para(x + ROW_X, ty - 30.0f, ROW_R - ROW_X, 0.65f, kBlack, portTrGame(kDo[step]));
        if (step == PORT_STICKCAL_STEP_ROLL || step == PORT_STICKCAL_STEP_ROLL_C) {
            const int t = portStickCalWizardTurns();
            portUiBar(x + ROW_X, ty - 10.0f, ROW_R - ROW_X, (f32)t / 200.0f, PORT_UI_TAB, 2, 1.0f);
            snprintf(num, sizeof(num), portTrGame("Turns: %d.%d of 2"), t / 100, t % 100 / 10);
            text(x + ROW_X, ty - 26.0f, ROW_R - ROW_X, 0.6f, kGrey, num, 0);
        }
        key(x + ROW_X, y + KEY_Y, "{B} Cancel");
        if (step == PORT_STICKCAL_STEP_ROLL_C) {
            key(x + ROW_X + KEY_W + 8.0f, y + KEY_Y, "{A} Skip");
        } else if (step == PORT_STICKCAL_STEP_REVIEW) {
            key(x + ROW_X + KEY_W + 8.0f, y + KEY_Y, "{A} Save");
        }
    }
    /* the sticks, live */
    picture(x + PIC_X0, y + PIC_Y, 0);
    picture(x + PIC_X1, y + PIC_Y, 1);
    textMid(x + PIC_X0 + PIC / 2.0f, y + PIC_Y - PIC - 4.0f, PIC, 0.6f, kGrey, portTrGame("Stick"));
    textMid(x + PIC_X1 + PIC / 2.0f, y + PIC_Y - PIC - 4.0f, PIC, 0.6f, kGrey, portTrGame("C-stick"));
    for (i = 0; i < 8; i++) {
        runs += sMark[i] == 2;
        short_ += sMark[i] == 1;
    }
    snprintf(num, sizeof(num), portTrGame("Full run speed: %d of 8 directions"), runs);
    text(x + PIC_X0, y + PIC_Y - PIC - 26.0f, PIC_X1 + PIC - PIC_X0, 0.6f, short_ > 0 ? kRed : runs == 8 ? kGood : kBlack,
         num, 0);
    para(x + PIC_X0, y + PIC_Y - PIC - 46.0f, PIC_X1 + PIC - PIC_X0, 0.5f, kGrey,
         portTrGame(short_ > 0 ? "A red mark: pushed that way, Mario only walks."
                               : "Grey dot: the stick itself. Red dot: what the game gets."));
}

const PortPausePage gPortPauseStickCal = {pageOpen, main_, disp, help};
