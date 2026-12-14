/* The badge builder on Aurora (port/include/port/badge_builder.h): its page in the Start menu, the combined
 * badges' names, descriptions and icons, and the frame hook. The page, over the Badges page (its loadouts
 * page's last row) or the Settings tab (Enhancements), in the game's windows and font:
 *
 *   First badge      left and right: the game's badges in the bag (A: the next)
 *   Second badge     the same
 *   Pay with         coins or Star Pieces
 *   Combine          A twice: the two become one combined badge (the fee paid)
 *   Combined badge   left and right: the combined badges in the bag
 *   Split            A twice: it becomes its two badges again
 *
 * B goes back. The mouse and touch: a row under the pointer is chosen, a tap on the chosen one is its A (the
 * badges' and the combined badges' rows: the next). Online and on the second screen it says why it's closed.
 *
 * A combined badge's icon is a recipe on the game's own icons, never a picture of its own: its first badge's
 * picture above the diagonal, its second's below, and a paper fold's light line between them, made when it is
 * first drawn (iconGetTexObj's textures, decoded as the HUD's faces are: portDecodeGameIcon). */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/badge_builder.h"
#include "port/battlex.h"
#include "port/settings.h"
#include "port/button_markup.h"
#include "port/companion_menu.h"
#include "port/hook_list.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/postgame_extra.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "driver/icondrv.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

/* --- texts --- */

#define DESC_COLS 30 /* as the game's descriptions (battlex_aurora.c) */

/* English in the menu language, made from the game font's text (UTF-8, for portModsSetMessage): the Japanese
 * release's font has only its own letters (ja_game's), the others Latin-1 */
static const char* trUtf8(const char* english) {
    static char out[4][512];
    static int which;
    char* o = out[which = (which + 1) & 3];
    portTextFromGame(portTrGameNoPlayAs(english), o, sizeof(out[0]));
    return o;
}

/* a game message (an item's name) as UTF-8, its tags left out */
static void gameName(int item, char* out, size_t size) {
    const char* m = item > 0 && item < PORT_ITEM_TABLE_SIZE && itemDataTable[item].name != NULL
                        ? msgSearch(itemDataTable[item].name)
                        : NULL;
    char clean[128];
    size_t n = 0;
    for (; m != NULL && *m != '\0' && n + 1 < sizeof(clean); m++) {
        if (*m == '<') {
            while (*m != '\0' && *m != '>') {
                m++;
            }
            if (*m == '\0') {
                break;
            }
            continue;
        }
        if (*m != '\n') {
            clean[n++] = *m;
        }
    }
    clean[n] = '\0';
    portTextFromGame(clean, out, size);
}

static void setTexts(void) {
    int k;
    char buf[512], a[96], b[96];
    for (k = 0; k < PORT_BADGE_COMBO_COUNT; k++) {
        const int id = PORT_BADGE_COMBO_MIN + k;
        int x, y;
        if (portBadgeComboPair(k, &x, &y)) {
            gameName(x, a, sizeof(a));
            gameName(y, b, sizeof(b));
            snprintf(buf, sizeof(buf), "%s + %s", a, b);
            portModsSetMessage(itemDataTable[id].name, buf);
            snprintf(buf, sizeof(buf), trUtf8("%s and %s in one badge, both at work. Split it back in Fuse badges."),
                     a, b);
        } else {
            portModsSetMessage(itemDataTable[id].name, trUtf8("Combined badge"));
            snprintf(buf, sizeof(buf), "%s",
                     trUtf8("A combined badge whose two badges this save doesn't hold. It does nothing."));
        }
        portModsSetMessage(itemDataTable[id].description, portGameLayout(buf, DESC_COLS, 0));
    }
    snprintf(buf, sizeof(buf), trUtf8("At most %d combined badges can be worn at once."), PORT_BADGE_COMBO_WORN_MAX);
    portModsSetMessage("pc_combo_wear_cap", portGameLayout(buf, DESC_COLS, 0));
    portModsSetMessage("pc_combo_wear_rule",
                       portGameLayout(trUtf8("The No badges rule is on: no badge can be worn."), DESC_COLS, 0));
    portModsSetMessage("pc_combo_wear_twice",
                       portGameLayout(trUtf8("A combined badge worn already has this effect, and it works only once."),
                                      DESC_COLS, 0));
}

const char* portBadgeComboWearMsg(int selected) {
    const int why = portBadgeComboWearWhy(selected);
    return why == PORT_COMBO_WEAR_CAP     ? "pc_combo_wear_cap"
           : why == PORT_COMBO_WEAR_TWICE ? "pc_combo_wear_twice"
           : why == PORT_COMBO_WEAR_RULE  ? "pc_combo_wear_rule"
                                          : NULL;
}

/* the texts again when a pair or the language changed */
static void textsUpdate(void) {
    static int sLang = -1;
    static unsigned sChanges = ~0u;
    const int lang = portTrLanguage();
    const unsigned changes = portBadgeComboRefresh();
    if (lang != sLang || changes != sChanges) {
        sLang = lang;
        sChanges = changes;
        setTexts();
    }
}

/* --- the icons --- */

#define ICON_WH 64 /* the picture made (drawn at its first badge's frame's size, icondrv.c) */
#define SRC_MAX 128
static unsigned char sIcon[PORT_BADGE_COMBO_COUNT + 1][ICON_WH * ICON_WH * 4] __attribute__((aligned(32)));
static struct {
    int a, b;
    const void *texA, *texB;
    int ok; /* 1 made, -1 can't be (the first badge's own picture then) */
} sIconKey[PORT_BADGE_COMBO_COUNT + 1];

/* a badge's icon texture (the game's own) */
static const void* iconTex(int item, GXTexObj* t) {
    iconGetTexObj(t, itemDataTable[item].icon_id);
    return GXGetTexObjData(t);
}

/* that texture's picture as RGBA rows: 1 and its size, or 0 */
static int iconRgba(GXTexObj* t, unsigned char* out, int* w, int* h) {
    *w = GXGetTexObjWidth(t);
    *h = GXGetTexObjHeight(t);
    if (GXGetTexObjData(t) == NULL || *w <= 0 || *h <= 0 || *w > SRC_MAX || *h > SRC_MAX) {
        return 0;
    }
    return portDecodeGameIcon(GXGetTexObjData(t), (int)GXGetTexObjFmt(t), *w, *h, out);
}

/* a point of an RGBA picture, its four neighbours mixed (alpha-weighted: no dark fringe); premultiplied out */
static void sample(const unsigned char* px, int w, int h, float u, float v, float out[4]) {
    const float sx = u * (float)w - 0.5f, sy = v * (float)h - 0.5f;
    const int ix = (int)(sx + 1.0f) - 1, iy = (int)(sy + 1.0f) - 1;
    const float fx = sx - (float)ix, fy = sy - (float)iy;
    int dx, dy, c;
    out[0] = out[1] = out[2] = out[3] = 0.0f;
    for (dy = 0; dy < 2; dy++) {
        for (dx = 0; dx < 2; dx++) {
            const int qx = ix + dx, qy = iy + dy;
            const float wgt = (dx ? fx : 1.0f - fx) * (dy ? fy : 1.0f - fy);
            const unsigned char* p;
            float a;
            if (qx < 0 || qy < 0 || qx >= w || qy >= h) {
                continue;
            }
            p = px + ((size_t)qy * w + qx) * 4;
            a = p[3] / 255.0f * wgt;
            for (c = 0; c < 3; c++) {
                out[c] += p[c] * a;
            }
            out[3] += a;
        }
    }
}

static int buildIcon(int s, int a, int b) {
    static unsigned char pa[SRC_MAX * SRC_MAX * 4], pb[SRC_MAX * SRC_MAX * 4];
    int wa, ha, wb, hb, x, y, tx, ty;
    GXTexObj oa, ob;
    const void* ta = iconTex(a, &oa);
    const void* tb = iconTex(b, &ob);
    unsigned char* o = sIcon[s];
    if (sIconKey[s].ok != 0 && sIconKey[s].a == a && sIconKey[s].b == b && sIconKey[s].texA == ta &&
        sIconKey[s].texB == tb) {
        return sIconKey[s].ok > 0; /* (made already, or can't be: not tried every frame) */
    }
    sIconKey[s].a = a;
    sIconKey[s].b = b;
    sIconKey[s].texA = ta;
    sIconKey[s].texB = tb;
    sIconKey[s].ok = -1;
    if (!iconRgba(&oa, pa, &wa, &ha) || !iconRgba(&ob, pb, &wb, &hb)) {
        return 0;
    }
    for (ty = 0; ty < ICON_WH; ty += 4) {
        for (tx = 0; tx < ICON_WH; tx += 4, o += 64) {
            for (y = 0; y < 4; y++) {
                for (x = 0; x < 4; x++) {
                    const int px = tx + x, py = ty + y, k = (y * 4 + x) * 2;
                    const float u = ((float)px + 0.5f) / ICON_WH, v = ((float)py + 0.5f) / ICON_WH;
                    /* the diagonal, in texels: above it the first badge, below the second */
                    const float d = ((float)(px + py + 1) - ICON_WH) * 0.7071f;
                    float c[4];
                    int i;
                    if (d < 0.0f) {
                        sample(pa, wa, ha, u, v, c);
                    } else {
                        sample(pb, wb, hb, u, v, c);
                    }
                    for (i = 0; i < 3; i++) {
                        c[i] = c[3] > 0.0f ? c[i] / c[3] : 0.0f;
                    }
                    if (d > -1.0f && d < 1.0f && c[3] > 0.1f) {
                        for (i = 0; i < 3; i++) {
                            c[i] = c[i] * 0.45f + 255.0f * 0.55f; /* (the fold: a light line) */
                        }
                    }
                    o[k] = (unsigned char)(c[3] * 255.0f + 0.5f);
                    o[k + 1] = (unsigned char)(c[0] + 0.5f);
                    o[32 + k] = (unsigned char)(c[1] + 0.5f);
                    o[32 + k + 1] = (unsigned char)(c[2] + 0.5f);
                }
            }
        }
    }
    sIconKey[s].ok = 1;
    return 1;
}

const void* portBadgeComboIcon(unsigned iconId, int* w, int* h) {
    const int s = portBadgeComboIconSlot(iconId);
    int a, b;
    if (s < 0 || !portBadgeComboIconPair(s, &a, &b) || !buildIcon(s, a, b)) {
        return NULL; /* (its first badge's own picture: icondrv.c gave it that frame) */
    }
    *w = ICON_WH;
    *h = ICON_WH;
    return sIcon[s];
}

/* --- the page --- */

enum { ROW_FIRST, ROW_SECOND, ROW_PAY, ROW_COMBINE, ROW_PICK, ROW_SPLIT, ROWS };
#define PANEL_X (-260.0f)
#define PANEL_TOP (PORT_PAGE_PANEL_TOP - 6.0f)
#define PANEL_W 520.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: bigger letters, taller rows; to 1.4, where
   the six rows still end inside the panel) */
#define GROW (portUiPageGrow() < 1.4f ? portUiPageGrow() : 1.4f)
/* (the step stays 27 under taller letters: at Large text 200 % the menu's help box rises to y -75; the sixth row,
   Split back, went under it at 37.8 a row (g1b look_large) and still touched it at 29 (b1117). Six rows of
   0.75 x 1.4 letters, ~23 high, from y 98 at 27 a row end at -60, clear of the box) */
#define ROW_STEP 27.0f
/* the values' column, from the panel's left, least: 190, to 215 at the biggest letters; wider when the language's
   longest label needs it (valueCol), so no label is squeezed a size smaller than the rows round it ("Combined
   badge" at Large text, b1117 look_large) */
#define VALUE_X (190.0f + (GROW > 1.0f ? 25.0f * (GROW - 1.0f) / 0.4f : 0.0f))
/* the most the labels may take: the values keep 230 to the right edge ("2 OP für 20 Münzen" at Large text) */
#define VALUE_X_MAX (PANEL_W - 10.0f - 230.0f)
#define LIST_MAX 120

static int sRow, sFirst, sSecond, sPieces, sPick, sConfirm;
static int sAtStall; /* opened at the badge folder's stall (PORT_BADGE_BUILDER_AT_STALL) */
static const char* sSaid; /* the last answer (English), until the row changes */
static char sAnswer[192]; /* (or a formatted one, in the game's encoding) */
static char sHelp[512];

static const GXColor kInk = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kBlue = {0x20, 0x50, 0xB0, 0xFF};
static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    s *= GROW; /* (Large text: every letter of the page, its rows taller with them) */
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("badge-builder", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)},
               c, "%s", t);
    portButtonsGameTextScale(textWas);
}

static f32 rowY(int row) {
    return PANEL_TOP - 40.0f - ROW_STEP * (f32)row;
}

/* the Lab badge_stall's answer on Combine away from the stall */
static const char kAtStall[] = "Badges are folded at the badge folder's stall, by the fountain in Rogueport's plaza.";

static void answer(const char* english) {
    sSaid = english;
    sAnswer[0] = '\0';
}

/* a game message's text, its tags left out, in the game's encoding (a name drawn in the game's font) */
static void nameOf(int item, char* out, size_t size) {
    const char* m = item > 0 && item < PORT_ITEM_TABLE_SIZE && itemDataTable[item].name != NULL
                        ? msgSearch(itemDataTable[item].name)
                        : NULL;
    size_t n = 0;
    for (; m != NULL && *m != '\0' && n + 1 < size; m++) {
        if (*m == '<') {
            while (*m != '\0' && *m != '>') {
                m++;
            }
            if (*m == '\0') {
                break;
            }
            continue;
        }
        if (*m != '\n') {
            out[n++] = *m;
        }
    }
    out[n] = '\0';
}

/* the badges the builder takes from the bag, each once; or the combined badges in it */
static int listOf(int combined, int* out, int max) {
    const PouchData* p = pouchGetPtr();
    int i, k, n = 0;
    for (i = 0; p != NULL && i < MAX_BADGES && n < max; i++) {
        const int id = p->badges[i];
        int a, b;
        if (id == 0 || (combined ? !portBadgeComboPair(portBadgeComboIs(id), &a, &b) : !portBadgeComboUsable(id))) {
            continue;
        }
        for (k = 0; k < n && out[k] != id; k++) {
        }
        if (k == n) {
            out[n++] = id;
        }
    }
    return n;
}

/* the one after cur in the list (dir -1: before); the first when cur isn't in it */
static int cycle(int cur, int combined, int dir) {
    int list[LIST_MAX], i;
    const int n = listOf(combined, list, LIST_MAX);
    if (n == 0) {
        return 0;
    }
    for (i = 0; i < n && list[i] != cur; i++) {
    }
    if (i == n) {
        return list[0];
    }
    return list[(i + (dir < 0 ? n - 1 : 1)) % n];
}

/* the choices kept to what's in the bag now (a badge combined away, split, sold) */
static void keepChoices(void) {
    int list[LIST_MAX], i, n = listOf(0, list, LIST_MAX);
    for (i = 0; i < n && list[i] != sFirst; i++) {
    }
    if (i == n) {
        sFirst = n > 0 ? list[0] : 0;
    }
    for (i = 0; i < n && list[i] != sSecond; i++) {
    }
    if (i == n) {
        sSecond = n > 1 ? list[sFirst == list[0] ? 1 : 0] : 0;
    }
    n = listOf(1, list, LIST_MAX);
    for (i = 0; i < n && list[i] != sPick; i++) {
    }
    if (i == n) {
        sPick = n > 0 ? list[0] : 0;
    }
    portBadgeComboPreview(sFirst, sSecond);
}

static const char* why(int r) {
    switch (r) {
        case PORT_COMBO_OFF:
            return "Fuse badges is off: turn it on in the Settings tab's Enhancements.";
        case PORT_COMBO_ONLINE:
            return "Not during online play: a combined badge is each game's own.";
        case PORT_COMBO_NOT_OWNED:
            return "Pick two badges in the bag.";
        case PORT_COMBO_SAME:
            return "Two of the same badge can't be combined.";
        case PORT_COMBO_NOT_ALLOWED:
            return "Only the game's own badges combine: not Paper Cut's, Paper Mario 64's or a combined one.";
        case PORT_COMBO_OPPOSITES:
            return "These two undo each other: they can't be combined.";
        case PORT_COMBO_BAG_FULL:
            return "No room in the badge list for both badges.";
        case PORT_COMBO_EMPTY:
            return "This combined badge's two badges aren't in the save: it can't be split.";
        default:
            return "No game is being played.";
    }
}

/* the answer for a refusal with a number in it, or why() */
static void refused(int r) {
    const int bp = portBadgeComboCost(sFirst, sSecond);
    psndSFXOn((const char*)0x20014);
    if (r == PORT_COMBO_NO_COINS || r == PORT_COMBO_NO_PIECES) {
        snprintf(sAnswer, sizeof(sAnswer),
                 portTrGame(r == PORT_COMBO_NO_COINS ? "Needs %d coins: more than Mario has."
                                                      : "Needs %d Star Pieces: more than Mario has."),
                 r == PORT_COMBO_NO_COINS ? portBadgeComboCoins(bp) : portBadgeComboPieces(bp));
        sSaid = NULL;
    } else if (r == PORT_COMBO_FULL) {
        snprintf(sAnswer, sizeof(sAnswer), portTrGame("All %d combined badges are made: split one first."),
                 PORT_BADGE_COMBO_COUNT);
        sSaid = NULL;
    } else {
        answer(why(r));
    }
}

static void act(int dir) {
    int r, made;
    char a[96], b[96], name[200];
    if (gPortCompanionMenu) {
        psndSFXOn((const char*)0x20013);
        answer("On the game's own screen only.");
        return;
    }
    if (portStateSyncOn()) {
        psndSFXOn((const char*)0x20013);
        answer(why(PORT_COMBO_ONLINE));
        return;
    }
    if (!portBadgeComboSettingOn()) {
        psndSFXOn((const char*)0x20013);
        answer(why(PORT_COMBO_OFF));
        return;
    }
    switch (sRow) {
        case ROW_FIRST:
        case ROW_SECOND:
        case ROW_PICK: {
            int* cur = sRow == ROW_FIRST ? &sFirst : sRow == ROW_SECOND ? &sSecond : &sPick;
            const int was = *cur;
            *cur = cycle(*cur, sRow == ROW_PICK, dir != 0 ? dir : 1);
            sConfirm = 0;
            answer(NULL);
            if (*cur != was) {
                psndSFXOn((const char*)0x20005);
            } else {
                psndSFXOn((const char*)0x20013); /* (nothing else to pick) */
            }
            portBadgeComboPreview(sFirst, sSecond);
            return;
        }
        case ROW_PAY:
            sPieces = !sPieces;
            sConfirm = 0;
            answer(NULL);
            psndSFXOn((const char*)0x20005);
            return;
        case ROW_COMBINE:
            if (dir != 0) {
                return;
            }
            if (portBadgeStallLab() && !sAtStall) {
                /* (the Lab badge_stall: folding is the stall's; this page splits them back) */
                psndSFXOn((const char*)0x20014);
                answer(kAtStall);
                printf("[badges] stall: Combine away from the stall points there\n");
                return;
            }
            if (!sConfirm) {
                const int bp = portBadgeComboCost(sFirst, sSecond);
                if ((r = portBadgeComboCheck(sFirst, sSecond, sPieces)) != PORT_COMBO_OK) {
                    refused(r);
                    return;
                }
                sConfirm = 1;
                psndSFXOn((const char*)0x20012);
                snprintf(sAnswer, sizeof(sAnswer),
                         portTrGame(sPieces ? "Press {A} again to combine them for %d Star Pieces."
                                            : "Press {A} again to combine them for %d coins."),
                         sPieces ? portBadgeComboPieces(bp) : portBadgeComboCoins(bp));
                sSaid = NULL;
                return;
            }
            sConfirm = 0;
            nameOf(sFirst, a, sizeof(a));
            nameOf(sSecond, b, sizeof(b));
            if ((r = portBadgeComboMake(sFirst, sSecond, sPieces, &made)) != PORT_COMBO_OK) {
                refused(r);
                return;
            }
            psndSFXOn((const char*)0x20038);
            textsUpdate();
            snprintf(name, sizeof(name), "%s + %s", a, b);
            snprintf(sAnswer, sizeof(sAnswer), portTrGame("Made %s. It's in the badge list, not worn yet."), name);
            sSaid = NULL;
            sPick = made;
            keepChoices();
            return;
        case ROW_SPLIT: {
            int x, y;
            if (dir != 0) {
                return;
            }
            if (sPick == 0) {
                psndSFXOn((const char*)0x20013);
                answer("No combined badges yet.");
                return;
            }
            if (!sConfirm) {
                sConfirm = 1;
                psndSFXOn((const char*)0x20012);
                answer("Press {A} again to split it back into its two badges.");
                return;
            }
            sConfirm = 0;
            portBadgeComboPair(portBadgeComboIs(sPick), &x, &y);
            nameOf(x, a, sizeof(a));
            nameOf(y, b, sizeof(b));
            if ((r = portBadgeComboSplit(sPick)) != PORT_COMBO_OK) {
                refused(r);
                return;
            }
            psndSFXOn((const char*)0x20039);
            textsUpdate();
            snprintf(sAnswer, sizeof(sAnswer), portTrGame("Split back into %s and %s."), a, b);
            sSaid = NULL;
            sFirst = x;
            sSecond = y;
            keepChoices();
            return;
        }
    }
}

static void open(int arg) {
    sAtStall = arg == PORT_BADGE_BUILDER_AT_STALL;
    sRow = 0;
    sConfirm = 0;
    answer(NULL);
    textsUpdate();
    keepChoices();
}

/* the mouse and touch: the row under the pointer chosen; a tap on the chosen one is A */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0 || gx < PANEL_X || gx > PANEL_X + PANEL_W) {
        return 0;
    }
    for (i = 0; i < ROWS; i++) {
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
    keepChoices();
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        portBadgeComboPreview(0, 0);
        return -1;
    }
    if (pointer() || (wp->buttonTrg & PAD_BUTTON_A)) {
        act(0);
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? ROWS - 1 : 1)) % ROWS;
        sConfirm = 0;
        answer(NULL);
        psndSFXOn((const char*)0x20005);
    } else if ((wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) &&
               (sRow == ROW_FIRST || sRow == ROW_SECOND || sRow == ROW_PAY || sRow == ROW_PICK)) {
        act((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
    }
    return 0;
}

static const char* rowLabel(int row) {
    static const char* const kLabels[ROWS] = {"First badge", "Second badge", "Pay with",
                                              "Combine",     "Combined badge", "Split back"};
    return kLabels[row];
}

/* the values' column from the panel's left: VALUE_X, or as far right as this language's longest label at its size
   needs (to VALUE_X_MAX); the labels' column is it less 40 (text()'s measure: the game font at 0.75 x GROW) */
static f32 valueCol(void) {
    const f32 s = 0.75f * GROW;
    const f32 textWas = portButtonsGameTextScale(s);
    f32 col = VALUE_X;
    int i;
    for (i = 0; i < ROWS; i++) {
        const f32 need = (f32)FontGetMessageWidth(portTrGame(rowLabel(i))) * s + 40.0f + 2.0f;
        if (need > col) {
            col = need;
        }
    }
    portButtonsGameTextScale(textWas);
    return col < VALUE_X_MAX ? col : VALUE_X_MAX;
}

/* tests (flows_pc.c's "prow:NAME"): a row by its English label, its middle in game units as pointer() reads it */
int portBadgeBuilderRowAt(const char* want, float* gx, float* gy) {
    int i;
    for (i = 0; i < ROWS; i++) {
        if (strcmp(rowLabel(i), want) == 0) {
            *gx = PANEL_X + 100.0f;
            *gy = rowY(i) - 9.0f;
            return 1;
        }
    }
    return 0;
}

static const char* rowNote(int row) {
    static const char* const kNotes[ROWS] = {
        "Left and right: the game's badges in the bag. {A}: the next.",
        "The badge whose effects join the first's.",
        "Coins (10 a BP of the result) or Star Pieces (one for every two BP).",
        "One badge that does both: their BP together, a quarter off. {A} twice.",
        "Left and right: the combined badges in the bag. {A}: the next.",
        "Gives back its two badges, free. {A} twice.",
    };
    if (gPortCompanionMenu) {
        return "On the game's own screen only.";
    }
    if (portStateSyncOn()) {
        return why(PORT_COMBO_ONLINE);
    }
    if (row == ROW_COMBINE && portBadgeStallLab() && !sAtStall) {
        return kAtStall;
    }
    return kNotes[row];
}

static void drawIcon(int iconId, f32 x, f32 y) {
    winIconInit();
    winIconSet(iconId, (Vec){x, y, 0.0f}, (Vec){0.5f, 0.5f, 0.5f}, kWhite);
}

static void pageDisp(struct WindowWork* wp, float x, float y) {
    const PouchData* p = pouchGetPtr();
    const f32 col = valueCol();
    const f32 left = x + PANEL_X, valueX = left + col, right = left + PANEL_W - 10.0f;
    char value[200], a[96], b[96];
    int i;
    /* the Start menu's own inset panel (as the Journal's and the Notes page's), not a flat cream box */
    winKirinukiGX(wp, 0, x - 270.0f, y + PORT_PAGE_PANEL_TOP, 540.0f, PORT_PAGE_PANEL_H);
    /* the hand at the chosen row (it stayed up at the tab) */
    wp->helpTgtX = PANEL_X + 4.0f;
    wp->helpTgtY = rowY(sRow) - 10.0f;
    text(left + 10.0f, y + PANEL_TOP - 6.0f, PANEL_W - 20.0f, 0.8f, kBlue, portTrGame(sAtStall ? "The badge folder's stall" : "Fuse badges"), 0);
    for (i = 0; i < ROWS; i++) {
        const f32 ry = y + rowY(i);
        /* (every available row in ink, as the game's lists; the game's grey A0A0A0 for one that can't be used now:
           Combine with no pair that combines, Split back with no combined badge picked) */
        const int off = (i == ROW_COMBINE && !(sFirst != 0 && sSecond != 0 &&
                                               portBadgeComboRule(sFirst, sSecond) == PORT_COMBO_OK)) ||
                        (i == ROW_SPLIT && sPick == 0);
        const GXColor c = off ? (GXColor){0xA0, 0xA0, 0xA0, 0xFF} : kInk;
        int iconId = -1;
        text(left + 30.0f, ry, col - 40.0f, 0.75f, c, portTrGame(rowLabel(i)), 0);
        value[0] = '\0';
        switch (i) {
            case ROW_FIRST:
            case ROW_SECOND: {
                const int id = i == ROW_FIRST ? sFirst : sSecond;
                if (id != 0) {
                    nameOf(id, a, sizeof(a));
                    snprintf(value, sizeof(value), portTrGame("%s, %d BP"), a, itemDataTable[id].bp_cost);
                    iconId = itemDataTable[id].icon_id;
                } else {
                    snprintf(value, sizeof(value), "%s", portTrGame("(none)"));
                }
                break;
            }
            case ROW_PAY:
                snprintf(value, sizeof(value), portTrGame(sPieces ? "Star Pieces (%d held)" : "Coins (%d held)"),
                         p == NULL ? 0 : sPieces ? p->starPieceCount : p->coins);
                break;
            case ROW_COMBINE:
                if (sFirst != 0 && sSecond != 0 && portBadgeComboRule(sFirst, sSecond) == PORT_COMBO_OK) {
                    const int bp = portBadgeComboCost(sFirst, sSecond);
                    snprintf(value, sizeof(value),
                             portTrGame(sPieces ? "%d BP for %d Star Pieces" : "%d BP for %d coins"), bp,
                             sPieces ? portBadgeComboPieces(bp) : portBadgeComboCoins(bp));
                    iconId = PORT_ICON_BADGE_COMBO_PREVIEW;
                } else {
                    snprintf(value, sizeof(value), "%s", portTrGame("(can't combine these)"));
                }
                break;
            case ROW_PICK:
                if (sPick != 0) {
                    int x0, y0;
                    portBadgeComboPair(portBadgeComboIs(sPick), &x0, &y0);
                    nameOf(x0, a, sizeof(a));
                    nameOf(y0, b, sizeof(b));
                    snprintf(value, sizeof(value), "%s + %s", a, b);
                    iconId = itemDataTable[sPick].icon_id;
                } else {
                    snprintf(value, sizeof(value), "%s", portTrGame("(none)"));
                }
                break;
            case ROW_SPLIT:
                if (sPick != 0) {
                    snprintf(value, sizeof(value), portTrGame("%d BP back to the two"), itemDataTable[sPick].bp_cost);
                }
                break;
        }
        if (iconId >= 0) {
            drawIcon(iconId, valueX + 10.0f, ry - 12.0f);
        }
        if (value[0] != '\0') {
            text(right, ry, right - valueX - 28.0f, 0.7f, c, value, 1);
        }
    }
}

static const char* pageHelp(void) {
    char buf[256];
    snprintf(buf, sizeof(buf), "%s", sAnswer[0] != '\0' ? sAnswer : portTrGame(sSaid != NULL ? sSaid : rowNote(sRow)));
    portPauseWrap(buf, sHelp, sizeof(sHelp)); /* (the help box's wrap: shorter lines when the R page mark shows) */
    return sHelp;
}

const PortPausePage gPortBadgeBuilder = {open, pageMain, pageDisp, pageHelp};

/* --- the frame --- */

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* --- the badge folder's stall (Lab badge_stall): his "Fold two badges into one" opens the Start menu on the
 * Badges tab with this page, once his talk is over and Mario is free --- */

static int sStallWant; /* frames left for the request (the Start menu opens a few frames after the talk) */

int portBadgeStallLab(void) {
    /* (no switch since settings merge 12: its on/off is Badge presets' "The badge folder's stall" row) */
    const int* on = portSettingsFind("badge_stall_on");
    return portLabOn("badge_stall") && (on == NULL || *on != 0);
}

int portBadgeStallOn(void) {
    return portBadgeStallLab() && portBadgeComboActive();
}

void portBadgeStallRequest(void) {
    sStallWant = portBadgeStallOn() ? 300 : 0;
    printf("[badges] stall: fold asked (%s)\n", sStallWant > 0 ? "the Badges page next" : "closed");
}

int portBadgeStallPoll(void) {
    return sStallWant > 0 && !gPortCompanionMenu && portBadgeStallOn();
}

int portBadgeStallOpen(void) {
    if (!portBadgeStallPoll()) {
        return 0;
    }
    sStallWant = 0;
    portPauseOpenPage(&gPortBadgeBuilder, PORT_BADGE_BUILDER_AT_STALL);
    printf("[badges] stall: the builder opened at the stall\n");
    return 1;
}

static void frameHook(void) {
    portBadgeComboFrame(); /* (the setting off: all split back; the tests' steps) */
    textsUpdate();
    if (sStallWant > 0 && --sStallWant == 0) {
        printf("[badges] stall: the fold request lapsed\n"); /* (the menu never opened: it stays shut later) */
    }
}

void portBadgeBuilderInit(void) {
    static int sDone;
    if (sDone) {
        return;
    }
    sDone = 1;
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
