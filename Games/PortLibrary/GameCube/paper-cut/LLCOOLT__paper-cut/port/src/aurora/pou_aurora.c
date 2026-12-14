/* Options where you meet a feature (port/include/port/pou.h; the plan's first rule, "meet it there").
 *
 * A small window of the game's own (port/include/port/ui_kit.h): the feature's name on the blue title tab, one
 * row for each of its settings that exists now, and "All settings" last. Each row IS the settings page's row: it
 * is found the way the page finds it (portSettingsPlace for the tab its feature names, then that tab's rows by
 * their English label: portSettingsPageRows), read again every frame, shown with the page's own words and changed
 * through the same value, portSettingsApply and portSettingsSave. No key is named here.
 *
 * Up, down; A, left and right change the row; B, or a click or a tap outside, closes; a click or a tap on a row
 * acts on it. While it is up the game gets no input (portPouPad empties the pads, as the story recap's), and the
 * field waits under it (system level 1) when it opened there. It stands in the 4:3 middle's upper two thirds and
 * never moves for the touch controls (none of the kit's portUiTouch* placing is asked). Never in a replay.
 *
 * The things themselves (a card, a pop-up, an overlay, a timer) say where they stand each frame (portPouOffer):
 * the Options button, and a click or a tap on them (port/settings/features/pou_pointer.cpp hands those over),
 * open their feature's window. Draw-only otherwise: the game's random numbers are put back after its font. */
#include "port/pou.h"
#include "port/layout.h"
#include "port/menu_buttons.h"
#include "port/menu_tap.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/seqdrv.h"
#include "mario/mario.h"
#include "mario/mariost.h"
#include "win/win_main.h"
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portSettingsOpenAt(const char* tab); /* port/settings/settings_ui.cpp: the full page on one of its tabs */
int portConsoleAccurateLockedValue(unsigned flags, const int* value); /* console_accurate.cpp */
const char* portConsoleAccurateWhy(const char* key, const int* value);

/* --- the features: each one's name and its rows, by the tab its feature names and its English label ---------- */

typedef struct Feature {
    const char* id;
    const char* title;
    PortPouRow rows[5];
    int count;
} Feature;

static const Feature kFeatures[] = {
    {"item_wheel", "Item wheel", {{"Controls", "Item wheel"}}, 1},
    {"partner_wheel",
     "Partner wheel",
     {{"Controls", "Partner wheel"}, {"Enhancements", "Partner quick-swap"}, {"Controls", "Wheel abilities"}},
     3},
    /* (the corner map: a click or a tap on it, port/include/port/explore_aids.h) */
    {"corner_map", "Corner map", {{"Accessibility", "Corner map"}, {"Accessibility", "Signposts"}}, 2},
    /* (met on the battle's end card: the card's own switch first) */
    {"battle_popups",
     "Battle pop-ups",
     {{"Enhancements", "Battle recap"}, {"Enhancements", "Battle grades"}, {"Enhancements", "Battle pop-ups"}},
     3},
    {"story_recap", "Story recap", {{"Interface", "Story recap"}}, 1},
    {"achievements", "Achievements", {{"Achievements", "Achievements"}}, 1},
    {"overlay",
     "Overlays",
     {{"Interface", "Performance overlay"}, {"Interface", "Overlay corner"}, {"Interface", "Input display"}},
     3},
    {"timer",
     "Speedrun timer",
     {{"Practice", "Speedrun timer"},
      {"Practice", "Load removal"},
      {"Practice", "Start with a new file"},
      {"Practice", "Splits"}},
     4},
    {"notes", "Paper notes", {{"Multiplayer", "Paper notes"}}, 1},
    {"echoes", "Paper echoes", {{"Multiplayer", "Paper echoes"}}, 1},
    {"pings", "Co-op pings", {{"Multiplayer", "Co-op pings"}}, 1},
    {"retry", "Retry on Game Over", {{"Enhancements", "Retry on Game Over"}}, 1},
    {"pm64_bosses",
     "Paper Mario 64 bosses",
     {{"Enhancements", "Paper Mario 64 bosses"}, {"Enhancements", "Paper Mario 64 enemies"}},
     2},
    {"specials", "Daily shop specials", {{"Modes", "Daily shop specials"}}, 1},
};

/* --- the window ------------------------------------------------------------------------------------------- */

#define MAX_ROWS 6
#define WIN_W 420.0f
#define WIN_X (-WIN_W * 0.5f)
#define WIN_TOP 176.0f    /* (its title tab's top at 190) */
#define WIN_H_MAX 256.0f  /* (down to -80 at most: the picture's upper two thirds) */
#define PAD_TOP 26.0f
#define PAD_BOTTOM 14.0f
#define ALL_GAP 6.0f      /* before "All settings" */
#define LABEL_X (WIN_X + 46.0f)
#define VALUE_X (WIN_X + WIN_W - 24.0f)
#define VALUE_W 150.0f
#define SAY_SCALE 0.6f
#define SAY_H (2.0f * 24.0f * SAY_SCALE + 4.0f)
#define CALM_PAD 8      /* frames before the buttons count (what opened it is let go) */
#define CALM_POINT 20   /* ... and a click or a tap (the finger that opened it has lifted) */

static struct {
    int showing;
    int age;
    int cur;      /* the row chosen: 0..shown-1 its settings, shown: All settings */
    int ownLevel; /* it raised the system level (the field waits) */
    char title[64];
    char tab[MAX_ROWS][48], label[MAX_ROWS][80];
    int count;
    const char* say; /* why the row can't change now (English), until the cursor moves */
} sWin;

static PortSettingsControl sShown[MAX_ROWS]; /* the rows that exist now, read again each frame */
static int sShownCount;
static int sDrawing; /* still drawn: up, or closing */
static PortUiOpen sUi;

/* the settings page's control for (tab, label), as the page lists it now; 0: not there now */
static int find(const char* tab, const char* label, PortSettingsControl* out) {
    static PortSettingsPageRow sPage[512];
    PortSettingsPlaceInfo p;
    const char* at;
    int i, n;
    memset(&p, 0, sizeof(p));
    portSettingsPlace(tab, label, &p);
    if (p.folded) {
        return 0;
    }
    at = p.tab != NULL ? p.tab : tab;
    n = portSettingsPageRows(at, sPage, (int)(sizeof(sPage) / sizeof(sPage[0])));
    for (i = 0; i < n; i++) {
        const PortSettingsControl* c = &sPage[i].c;
        if (c->kind >= 0 && c->kind <= 2 && c->value != NULL && c->label != NULL && strcmp(c->label, label) == 0) {
            *out = *c;
            return 1;
        }
    }
    return 0;
}

static void refresh(void) {
    int i;
    sShownCount = 0;
    for (i = 0; i < sWin.count; i++) {
        if (find(sWin.tab[i], sWin.label[i], &sShown[sShownCount])) {
            sShownCount++;
        }
    }
    if (sWin.cur > sShownCount) {
        sWin.cur = sShownCount;
    }
}

/* the value's words, as the settings page's row shows them (english: for the log) */
static void valueText(const PortSettingsControl* c, int english, char* out, size_t size) {
    char* p;
    out[0] = '\0';
    if (c->kind == 2) {
        snprintf(out, size, c->format != NULL ? (english ? c->format : portUiGameText(c->format)) : "%d", *c->value);
    } else {
        const int v = *c->value;
        const char* name = v >= 0 && v < c->count && c->choices != NULL ? c->choices[v] : NULL;
        snprintf(out, size, "%s", name == NULL ? "?" : english ? name : portUiGameText(name));
    }
    for (p = out; !english && *p != '\0'; p++) { /* ('<' starts a tag in the game's text) */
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

/* the row's next value (dir 1) or the one before (-1), as the Start menu's Settings changes it; wrap: a number
   past its end starts again (A, a click and a tap reach every value alone). 1 when it changed. */
static int change(const PortSettingsControl* c, int dir, int wrap) {
    const char* why = lockedWhy(c);
    char said[96];
    int v;
    if (why != NULL) {
        sWin.say = why;
        portUiSfx(PORT_UI_SFX_CANT);
        return 0;
    }
    if (c->kind == 2) {
        v = *c->value + dir * (c->step > 0 ? c->step : 1);
        if (wrap && v > c->max) {
            v = c->min;
        }
        v = v < c->min ? c->min : v > c->max ? c->max : v;
    } else {
        /* (a phone's memory: the choices above what it can hold are passed over, and said why; and a value this
           build can't use is stepped past) */
        const char* note = NULL;
        const int maxOk = c->kind == 1 ? portSettingChoiceMax(c->value, &note) : -1;
        const int count = maxOk >= 0 && maxOk < c->count - 1 ? maxOk + 1 : c->count;
        int tries = count;
        if (count <= 0) {
            return 0;
        }
        v = *c->value;
        do {
            v = (v + dir + count) % count;
        } while (--tries > 0 && v != *c->value && portSettingChoiceOff(c->value, v) != NULL);
        if (count < c->count && note != NULL) {
            sWin.say = note;
        }
    }
    if (v == *c->value) {
        portUiSfx(PORT_UI_SFX_CANT);
        return 0;
    }
    *c->value = v;
    portSettingsApply();
    portSettingsSave();
    portUiSfx(PORT_UI_SFX_OK);
    valueText(c, 1, said, sizeof(said));
    printf("[s3] options: %s -> %s\n", c->label, said);
    fflush(stdout);
    return 1;
}

/* where the rows stand: the window as tall as they need, never past the upper two thirds */
typedef struct Layout {
    float h, step, scale;
    int rows; /* the settings' rows and All settings */
} Layout;

static Layout layout(void) {
    Layout l;
    const float say = sWin.say != NULL ? SAY_H : 0.0f;
    float room;
    l.rows = sShownCount + 1;
    l.step = 28.0f * portUiPageGrow();
    room = WIN_H_MAX - PAD_TOP - PAD_BOTTOM - ALL_GAP - say;
    if (l.step * (float)l.rows > room) {
        l.step = room / (float)l.rows;
    }
    l.scale = 0.8f * l.step / 28.0f;
    if (l.scale < PORT_UI_TEXT_MIN) {
        l.scale = PORT_UI_TEXT_MIN;
    }
    l.h = PAD_TOP + l.step * (float)l.rows + ALL_GAP + say + PAD_BOTTOM;
    return l;
}

/* row i's top edge */
static float rowTop(const Layout* l, int i) {
    return WIN_TOP - PAD_TOP - l->step * (float)i - (i >= sShownCount ? ALL_GAP : 0.0f);
}

static int rowAt(const Layout* l, float gx, float gy) {
    int i;
    if (gx < WIN_X + 8.0f || gx > WIN_X + WIN_W - 8.0f) {
        return -1;
    }
    for (i = 0; i < l->rows; i++) {
        const float top = rowTop(l, i);
        if (gy <= top && gy > top - l->step) {
            return i;
        }
    }
    return -1;
}

static unsigned tone(unsigned rgba, unsigned char a) {
    return (rgba & 0xFFFFFF00u) | a;
}

static void disp(CameraId cam, void* param) {
    const u32 seed = portRandState();
    const Layout l = layout();
    float fade;
    unsigned char a;
    int i;
    (void)cam;
    (void)param;
    sUi.sound = 1;
    fade = portUiDialogFade(&sUi, sWin.showing, WIN_X, WIN_TOP, WIN_W, l.h, 0x30);
    if (fade <= 0.0f) {
        if (!sWin.showing) {
            sDrawing = 0;
        }
        portRandSetState(seed);
        return;
    }
    a = (unsigned char)(255.0f * (fade > 1.0f ? 1.0f : fade));
    {
        const char* title = portUiGameText(sWin.title);
        float tw = portUiTextWidth(title, 0.8f) + 48.0f;
        if (tw > WIN_W - 60.0f) {
            tw = WIN_W - 60.0f;
        }
        portUiTitleTab(0.0f, WIN_TOP + 14.0f, tw, title, a);
    }
    for (i = 0; i < l.rows; i++) {
        const float s = l.scale;
        const float y = rowTop(&l, i) - (l.step - 24.0f * s) * 0.5f; /* (its letters' top) */
        if (i < sShownCount) {
            const PortSettingsControl* c = &sShown[i];
            const int locked = lockedWhy(c) != NULL;
            const char* name = portUiGameText(c->label);
            char value[96];
            float vw, room, lw;
            valueText(c, 0, value, sizeof(value));
            vw = portUiTextWidth(value, s);
            if (vw > VALUE_W) {
                vw = VALUE_W;
            }
            room = VALUE_X - vw - PORT_UI_TAG_ROOM - LABEL_X -
                   (c->experimental ? portUiTagWidth(s) + PORT_UI_TAG_GAP : 0.0f);
            lw = portUiTextWidth(name, s);
            if (lw > room) {
                lw = room;
            }
            portUiText(LABEL_X, y, s, tone(locked ? PORT_UI_GREY : PORT_UI_INK, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, room,
                       name);
            if (c->experimental) {
                portUiTag(LABEL_X + lw + PORT_UI_TAG_GAP, y, s, a);
            }
            portUiText(VALUE_X, y, s, tone(locked ? PORT_UI_GREY : i == sWin.cur ? PORT_UI_BLUE : PORT_UI_HEAD, a),
                       PORT_UI_RIGHT | PORT_UI_SQUEEZE, VALUE_W, value);
        } else {
            portUiText(LABEL_X, y, s, tone(PORT_UI_INK, a), PORT_UI_LEFT | PORT_UI_SQUEEZE, VALUE_X - LABEL_X,
                       portUiGameText("All settings"));
        }
        if (i == sWin.cur && sWin.showing && fade >= 0.99f) {
            portUiCursor(LABEL_X - 4.0f, y - 12.0f * s); /* the game's hand at the row chosen */
        }
    }
    if (sWin.say != NULL) {
        portUiText(WIN_X + 24.0f, WIN_TOP - l.h + PAD_BOTTOM + SAY_H - 2.0f, SAY_SCALE, tone(PORT_UI_RED, a), PORT_UI_LEFT,
                   WIN_W - 48.0f, portUiGameText(sWin.say));
    }
    portRandSetState(seed);
}

/* --- opening and closing ------------------------------------------------------------------------------------ */

int portPouShowing(void) {
    return sWin.showing;
}

void portPouOpen(const char* title, const PortPouRow* rows, int count) {
    int i;
    if (sWin.showing || title == NULL || rows == NULL || count <= 0 || gp == NULL || portReplayActive()) {
        return;
    }
    memset(&sWin, 0, sizeof(sWin));
    snprintf(sWin.title, sizeof(sWin.title), "%s", title);
    for (i = 0; i < count && sWin.count < MAX_ROWS; i++) {
        if (rows[i].tab == NULL || rows[i].label == NULL) {
            continue;
        }
        snprintf(sWin.tab[sWin.count], sizeof(sWin.tab[0]), "%s", rows[i].tab);
        snprintf(sWin.label[sWin.count], sizeof(sWin.label[0]), "%s", rows[i].label);
        sWin.count++;
    }
    if (sWin.count == 0) {
        return;
    }
    refresh();
    sWin.showing = 1;
    sDrawing = 1;
    if (seqGetSeq() == SEQ_GAME && !gp->inBattle && marioStGetSystemLevel() == 0 && !portStateSyncOn()) {
        marioStSystemLevel(1); /* (the field waits under it) */
        sWin.ownLevel = 1;
    }
    printf("[s3] options: %s opened (%d rows)\n", sWin.title, sShownCount);
    fflush(stdout);
}

int portPouOpenFor(const char* feature) {
    size_t i;
    if (feature == NULL) {
        return 0;
    }
    for (i = 0; i < sizeof(kFeatures) / sizeof(kFeatures[0]); i++) {
        if (strcmp(kFeatures[i].id, feature) == 0) {
            portPouOpen(kFeatures[i].title, kFeatures[i].rows, kFeatures[i].count);
            return 1;
        }
    }
    return 0;
}

static void pouClose(const char* how) {
    if (!sWin.showing) {
        return;
    }
    sWin.showing = 0; /* (disp fades it out with its rows, and makes the window's closing sound) */
    if (sWin.ownLevel) {
        marioStSystemLevel(0);
        sWin.ownLevel = 0;
    }
    printf("[s3] options: %s closed (%s)\n", sWin.title, how);
    fflush(stdout);
}

/* "All settings": the Start menu's Settings on the first row's page and row (the field free, Mario himself: the
   menu opens by itself there, win_main.c's poll); anywhere else (a battle, a scene, Peach or Bowser) the full
   settings page on that tab */
static void allSettings(void) {
    PortSettingsPlaceInfo p;
    const MarioWork* mario = marioGetPtr();
    const int menu = sWin.ownLevel && mario != NULL && mario->characterId == 0;
    const char* tab;
    char path[160];
    memset(&p, 0, sizeof(p));
    portSettingsPlace(sWin.tab[0], sWin.label[0], &p);
    tab = p.tab != NULL ? p.tab : sWin.tab[0];
    snprintf(path, sizeof(path), "%s/%s", tab, sWin.label[0]);
    portUiSfx(PORT_UI_SFX_OK);
    pouClose("all settings");
    if (menu) {
        portPauseSettingsOpenAt(path);
        printf("[s3] options: all settings -> the Start menu's Settings on %s\n", path);
    } else {
        portSettingsOpenAt(tab);
        printf("[s3] options: all settings -> the full settings page on %s\n", tab);
    }
    fflush(stdout);
}

/* A (dir 0: the next value, a number starting again past its end), or left and right, on the row chosen */
static void act(int dir) {
    if (sWin.cur >= sShownCount) {
        if (dir == 0) {
            allSettings();
        }
        return;
    }
    change(&sShown[sWin.cur], dir != 0 ? dir : 1, dir == 0);
}

static void moveTo(int row) {
    if (row != sWin.cur) {
        sWin.cur = row;
        sWin.say = NULL;
        portUiSfx(PORT_UI_SFX_MOVE);
    }
}

/* --- the things' own boxes (portPouOffer, portPouOfferPoints, portPouBoxTap) -------------------------------- */

enum { HOT_OFFER, HOT_POINTS, HOT_BOX };
#define HOTS 16
#define HOT_LIVE 6u /* retraces a box stays after it was last said */

typedef struct Hot {
    char id[24];
    int kind;
    u32 frame;
    int button;   /* PORT_POU_* */
    int pointer;  /* px holds its place */
    int finger;   /* a finger takes it too (no touch control lies under it) */
    float px[4];  /* window points: left, top, right, bottom */
    int tapped;   /* (a box's: pressed since it was last asked) */
} Hot;

static Hot sHots[HOTS];
static char sAsk[24]; /* a feature a click or a tap asked for (pou_pointer.cpp), opened at the next pad read */

static int hotLive(const Hot* h) {
    return h->id[0] != '\0' && VIGetRetraceCount() - h->frame < HOT_LIVE;
}

static Hot* hot(const char* id, int kind) {
    int i;
    for (i = 0; i < HOTS; i++) {
        if (sHots[i].kind == kind && strcmp(sHots[i].id, id) == 0) {
            return &sHots[i];
        }
    }
    for (i = 0; i < HOTS; i++) {
        if (!hotLive(&sHots[i])) {
            memset(&sHots[i], 0, sizeof(sHots[i]));
            snprintf(sHots[i].id, sizeof(sHots[i].id), "%s", id);
            sHots[i].kind = kind;
            return &sHots[i];
        }
    }
    return NULL;
}

/* Mario has his controls in the field (the Options button is the game's Y there, never a battle's) */
static int fieldFree(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && marioStGetSystemLevel() == 0 &&
           !winCheck() && marioChkKey() && marioChkCtrl();
}

static int buttonNow(int button) {
    return button == PORT_POU_HELD || (button == PORT_POU_IN_FIELD && fieldFree());
}

static void hotBox(Hot* h, float x, float y, float w, float h2) {
    h->frame = VIGetRetraceCount();
    h->pointer = w > 0.0f && h2 > 0.0f && portUiHitRect(x, y, w, h2, h->px);
    h->finger = h->pointer && !portUiTouchUnder(x, y, w, h2);
    if (h->finger) {
        /* (a finger there is the box's: handed over as a tap, not the picture's A or a ping) */
        portMenuTapZone(x, y - h2, x + w, y);
    }
}

int portPouOffer(const char* feature, float x, float y, float w, float h, int button) {
    Hot* t;
    if (feature == NULL || sWin.showing || portReplayActive()) {
        return 0;
    }
    t = hot(feature, HOT_OFFER);
    if (t == NULL) {
        return 0;
    }
    hotBox(t, x, y, w, h);
    t->button = button;
    return buttonNow(button);
}

void portPouOfferPoints(const char* feature, float left, float top, float right, float bottom) {
    Hot* t;
    PortLayout l;
    if (feature == NULL || sWin.showing || portReplayActive() || right <= left || bottom <= top) {
        return;
    }
    t = hot(feature, HOT_POINTS);
    if (t == NULL) {
        return;
    }
    t->frame = VIGetRetraceCount();
    t->button = PORT_POU_NO_BUTTON;
    t->pointer = 1;
    t->px[0] = left, t->px[1] = top, t->px[2] = right, t->px[3] = bottom;
    /* a finger too, unless a touch control lies under it (asked in the picture's 2D units) */
    t->finger = !portUiTouchOn();
    if (!t->finger && portLayoutGet(&l) && l.picW > 0.0f && l.picH > 0.0f) {
        const float sx = l.picW / (2.0f * portUiHalfWidth()), sy = l.picH / 480.0f;
        t->finger = !portUiTouchUnder((left - l.picX) / sx - portUiHalfWidth(), 240.0f - (top - l.picY) / sy,
                                      (right - left) / sx, (bottom - top) / sy);
    }
}

int portPouBoxTap(const char* id, float x, float y, float w, float h) {
    Hot* t;
    int was;
    if (id == NULL || sWin.showing || portReplayActive()) {
        return 0;
    }
    t = hot(id, HOT_BOX);
    if (t == NULL) {
        return 0;
    }
    hotBox(t, x, y, w, h);
    was = t->tapped;
    t->tapped = 0;
    return was;
}

int portPouPointerDown(float wx, float wy, int finger) {
    int i;
    if (sWin.showing || portMenuOpen()) {
        /* (its own clicks and taps are the menus': portMenuPoint; and with any menu, list or message up, a click
           or a tap is that one's: a talk's next page under the battle's card never opens Options) */
        return 0;
    }
    for (i = 0; i < HOTS; i++) {
        Hot* h = &sHots[i];
        if (!hotLive(h) || !h->pointer || (finger && !h->finger) || wx < h->px[0] || wx > h->px[2] || wy < h->px[1] ||
            wy > h->px[3]) {
            continue;
        }
        if (h->kind == HOT_BOX) {
            h->tapped = 1;
        } else {
            snprintf(sAsk, sizeof(sAsk), "%s", h->id);
        }
        return 1;
    }
    return 0;
}

const char* portPouPrompt(void) {
    return portUiGameText("{Y} Options");
}

/* --- each frame --------------------------------------------------------------------------------------------- */

void portPouFrame(void) {
    static u32 sAt = 0xFFFFFFFFu;
    const u32 now = VIGetRetraceCount();
    if (now == sAt) {
        return; /* (once a frame) */
    }
    sAt = now;
    if (sWin.showing || sDrawing) {
        dispEntry(CAMERA_2D, 960.0f, 2, disp, NULL); /* (over the story recap's and the results') */
    }
}

/* tests ($TTYD_S3_OPTIONS=<feature>): that feature's window opened once, the field free for a moment */
static void testOpen(void) {
    static int sState = -1, sFree;
    if (sState < 0) {
        const char* want = getenv("TTYD_S3_OPTIONS");
        sState = want != NULL && want[0] != '\0';
    }
    if (sState != 1) {
        return;
    }
    sFree = fieldFree() ? sFree + 1 : 0;
    if (sFree >= 90) {
        sState = 0;
        if (!portPouOpenFor(getenv("TTYD_S3_OPTIONS"))) {
            printf("[s3] options: no feature '%s'\n", getenv("TTYD_S3_OPTIONS"));
            fflush(stdout);
        }
    }
}

#define FACE_BUTTONS (PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y | PAD_BUTTON_START)
#define DIRS (PAD_BUTTON_UP | PAD_BUTTON_DOWN | PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)

void portPouPad(PADStatus* pads) {
    static u16 sHeld = 0xFFFF, sSwallow, sIdleHeld = 0xFFFF, sRepDirs;
    static int sRepAge;
    u16 now = 0, pressed;
    int i;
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
        }
    }
    if (!sWin.showing) {
        const char* ask = NULL;
        int button = 0;
        if (sSwallow != 0) {
            u16 still = 0;
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                if (pads[i].err == PAD_ERR_NONE) {
                    still |= pads[i].button & sSwallow;
                    pads[i].button &= (u16)~sSwallow;
                }
            }
            sSwallow = still; /* (the A or B that closed it isn't the game's too) */
        }
        sHeld = 0xFFFF; /* (what's held as it opens doesn't count until let go) */
        /* a thing's Options button: the game's Y, taken from the game while the thing offers it */
        for (i = 0; i < HOTS; i++) {
            if (sHots[i].kind == HOT_OFFER && hotLive(&sHots[i]) && buttonNow(sHots[i].button)) {
                button = 1;
                if ((now & PAD_BUTTON_Y) && !(sIdleHeld & PAD_BUTTON_Y) && ask == NULL) {
                    ask = sHots[i].id;
                }
            }
        }
        if (button) {
            for (i = 0; i < PAD_MAX_CONTROLLERS; i++) {
                if (pads[i].err == PAD_ERR_NONE) {
                    pads[i].button &= (u16)~PAD_BUTTON_Y;
                }
            }
        }
        sIdleHeld = now;
        if (ask == NULL && sAsk[0] != '\0') {
            ask = sAsk; /* (a click or a tap on the thing) */
        }
        if (ask != NULL && !portReplayActive()) {
            char feature[24];
            snprintf(feature, sizeof(feature), "%s", ask);
            sAsk[0] = '\0';
            portPouOpenFor(feature);
            if (sWin.showing) {
                /* (a menu from this frame on: the click's release is no ping, the finger's tap no A) */
                float gx, gy;
                portMenuPoint(&gx, &gy);
            }
        } else {
            sAsk[0] = '\0';
            testOpen();
        }
        portPouFrame();
        return;
    }
    portMenuMark(0xF); /* (every controller's confirm and back: port/include/port/menu_buttons.h) */
    pressed = now & (u16)~sHeld;
    sHeld = now;
    if ((now & DIRS) != 0 && (now & DIRS) == sRepDirs) { /* (a direction held: again after a moment, then quickly) */
        if (++sRepAge >= 24 && (sRepAge - 24) % 6 == 0) {
            pressed |= sRepDirs;
        }
    } else {
        sRepDirs = now & DIRS;
        sRepAge = 0;
    }
    sWin.age++;
    refresh();
    if (sWin.age > CALM_PAD) {
        const int rows = sShownCount + 1;
        if (pressed & (PAD_BUTTON_B | PAD_BUTTON_START)) {
            portUiSfx(PORT_UI_SFX_BACK);
            pouClose("by B");
        } else if (pressed & PAD_BUTTON_A) {
            act(0);
        } else if (pressed & PAD_BUTTON_UP) {
            moveTo((sWin.cur + rows - 1) % rows);
        } else if (pressed & PAD_BUTTON_DOWN) {
            moveTo((sWin.cur + 1) % rows);
        } else if (pressed & (PAD_BUTTON_LEFT | PAD_BUTTON_RIGHT)) {
            act((pressed & PAD_BUTTON_LEFT) ? -1 : 1);
        }
    }
    if (sWin.showing) {
        /* the mouse and touch: a row under the pointer is chosen, a click or a tap on it acts, one off the window
           closes (read from the start, so the click or tap that opened it is never the window's) */
        const Layout l = layout();
        float gx, gy;
        int kind;
        portMenuTapZone(WIN_X, WIN_TOP - l.h, WIN_X + WIN_W, WIN_TOP + 14.0f);
        kind = portMenuPoint(&gx, &gy);
        if (kind != 0 && sWin.age > CALM_POINT) {
            const int row = rowAt(&l, gx, gy);
            const int inside = gx >= WIN_X && gx <= WIN_X + WIN_W && gy <= WIN_TOP + 14.0f && gy >= WIN_TOP - l.h;
            if (row >= 0 && gy <= WIN_TOP && gy >= WIN_TOP - l.h) {
                moveTo(row);
                if (kind == 1) {
                    printf("[s3] options: row %d pressed by the pointer\n", row);
                    fflush(stdout);
                    act(0);
                }
            } else if (kind == 1 && !inside) {
                portUiSfx(PORT_UI_SFX_BACK);
                pouClose("a click or a tap outside");
            }
        }
        if (kind == 1) {
            portMenuTapTake(); /* (never the thing's beneath too) */
        }
    }
    if (!sWin.showing) {
        sSwallow = now & FACE_BUTTONS;
        sIdleHeld = now;
    }
    for (i = 0; i < PAD_MAX_CONTROLLERS; i++) { /* nothing for the game while it is up */
        pads[i].button = 0;
        pads[i].stickX = pads[i].stickY = 0;
        pads[i].substickX = pads[i].substickY = 0;
        pads[i].triggerLeft = pads[i].triggerRight = 0;
        pads[i].analogA = pads[i].analogB = 0;
        pads[i].extButton = 0;
    }
    portPouFrame();
}
