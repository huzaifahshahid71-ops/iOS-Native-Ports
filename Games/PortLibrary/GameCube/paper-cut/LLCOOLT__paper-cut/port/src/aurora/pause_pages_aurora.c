/* Pages any Start menu form can open (port/include/port/pause_forms.h), in
 * the game's windows and font, over the Settings tab's page:
 *
 * - the text page (portPauseTextOpen): what is typed so far over a grid of
 *   letters, then Space, Delete, Paste and Done; the stick or the D-pad move
 *   through the grid, A types, B rubs out a letter (with none, leaves the text
 *   as it was), Start is Done. A tap on a key is its A (port/include/port/menu_tap.h);
 *   on a desktop the keyboard types too (port/include/port/menu_typing.h).
 * - the lines page (portPauseInfoOpen): a feature's lines (a log, a wizard's
 *   step, an address), scrolled with up and down when there are more than
 *   fit, with a QR code beside them when the feature has one; A, X and Y are
 *   the feature's. */
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/button_markup.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/menu_tap.h"
#include "port/menu_typing.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include <SDL3/SDL_clipboard.h>
#include <SDL3/SDL_stdinc.h>
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>

#define PANEL_X (-270.0f)
#define PANEL_TOP 144.0f
#define PANEL_W 540.0f
#define PANEL_H 270.0f

static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};
static const GXColor kHeading = {0x5A, 0x46, 0x9C, 0xFF};
static const GXColor kFrame = {0x30, 0x28, 0x20, 0xFF};

static void box(f32 x, f32 y, f32 w, f32 h, GXColor c) {
    Mtx m;
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    PSMTXTrans(m, x, y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(0.0f, 0.0f, 0.0f);
    GXPosition3f32(0.0f, -h, 0.0f);
    GXPosition3f32(w, -h, 0.0f);
    GXPosition3f32(w, 0.0f, 0.0f);
}

void portPauseBox(float x, float y, float w, float h, GXColor c) {
    box(x, y, w, h, c);
}

/* text at (x, y) no wider than w: scaled down from s to fit */
static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    /* (Large text and a phone's floor; the keys' letters no taller than their 26-high keys) */
    s *= portUiGameScaleK(0.75f, 0.75f * 1.5f);
    const f32 textWas = portButtonsGameTextScale(s); /* (a {A} in it: centred on the letters at s, button_markup.h) */
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("page-text", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", t);
    portButtonsGameTextScale(textWas);
}

/* '<' starts a tag in the game's text: shown as a look-alike */
static void plain(char* s) {
    for (; *s != '\0'; s++) {
        *s = *s == '<' ? '(' : *s == '>' ? ')' : *s;
    }
}

static char sHelp[512];
static const PortPausePage kTextPage, kInfoPage; /* (below) */
static const PortPausePage* sTextFrom; /* the page that opened the text page: back to it after */
/* why the last Paste typed nothing (English), in the help box while the cursor stays on it, or NULL */
static const char* sPasteSaid;
static int sPasteSaidAt = -1;

/* --- the text page --- */

#define GRID_COLS 12
#define CELL_W 40.0f
#define GRID_ROWS 7 /* (the panel's room at full height: GRID_TOP down to its bottom; the bottom row's Done one of them) */
#define GRID_X (-238.0f)
#define GRID_TOP 70.0f
#define MAX_TEXT 300
enum { KEY_SPACE = -1, KEY_DELETE = -2, KEY_PASTE = -3, KEY_DONE = -4, KEY_PAGE = -5, KEY_VOICED = -6,
       KEY_SEMI = -7 };

typedef struct Key {
    int ch;        /* a letter (a Shift-JIS one: lead << 8 | trail), or KEY_* */
    int col, span; /* its place in its row of the grid */
    int row;
} Key;

static Key sKeys[128];
static int sKeyCount, sKeyAt;
/* the grid's row height: 26, less for a charset with more rows than the panel holds at that (Archipelago's Slot and
 * Password: every printable letter, 8 rows and Done below the panel, where a tap never reached it). The columns stay
 * 12, so every key stays where it was: 16 narrower columns put keys under a phone's on-screen buttons
 * (grad_archipelago_size_phone_land: M under the sprint button) */
static f32 sCellH = 26.0f;
#define CELL_H sCellH
static const char* sTitle;
static char sText[MAX_TEXT + 1];
static int sMax;
static void (*sDone)(const char* text);
static const char* sCharset;
static int sPage, sPages; /* the kana pages (PORT_PAUSE_CHARS_FIND on the JP release): 0 hiragana, 1 katakana, 2
                             the Latin letters; one page elsewhere */

static void addKey(int ch, int row, int col, int span) {
    if (sKeyCount < (int)(sizeof(sKeys) / sizeof(sKeys[0]))) {
        sKeys[sKeyCount].ch = ch;
        sKeys[sKeyCount].row = row;
        sKeys[sKeyCount].col = col;
        sKeys[sKeyCount++].span = span;
    }
}

/* The JP release's kana, as its own name entry has them: the fifty sounds in their rows of five, two rows of them
 * a line, with the small kana and the long-vowel mark beside; ゛ and ゜ voice the letter before (か -> が, は -> ぱ).
 * Shift-JIS, each line ended by 0; KEY_VOICED / KEY_SEMI for the marks. */
#define SJ(a, b) (((a) << 8) | (b))
static const int kHiragana[] = {
    /* あいうえお かきくけこ ゛゜ */
    SJ(0x82, 0xA0), SJ(0x82, 0xA2), SJ(0x82, 0xA4), SJ(0x82, 0xA6), SJ(0x82, 0xA8), SJ(0x82, 0xA9), SJ(0x82, 0xAB),
    SJ(0x82, 0xAD), SJ(0x82, 0xAF), SJ(0x82, 0xB1), KEY_VOICED, KEY_SEMI, 0,
    /* さしすせそ たちつてと ー ん */
    SJ(0x82, 0xB3), SJ(0x82, 0xB5), SJ(0x82, 0xB7), SJ(0x82, 0xB9), SJ(0x82, 0xBB), SJ(0x82, 0xBD), SJ(0x82, 0xBF),
    SJ(0x82, 0xC2), SJ(0x82, 0xC4), SJ(0x82, 0xC6), SJ(0x81, 0x5B), SJ(0x82, 0xF1), 0,
    /* なにぬねの はひふへほ ぁぃ */
    SJ(0x82, 0xC8), SJ(0x82, 0xC9), SJ(0x82, 0xCA), SJ(0x82, 0xCB), SJ(0x82, 0xCC), SJ(0x82, 0xCD), SJ(0x82, 0xD0),
    SJ(0x82, 0xD3), SJ(0x82, 0xD6), SJ(0x82, 0xD9), SJ(0x82, 0x9F), SJ(0x82, 0xA1), 0,
    /* まみむめも やゆよわを ぅぇ */
    SJ(0x82, 0xDC), SJ(0x82, 0xDD), SJ(0x82, 0xDE), SJ(0x82, 0xDF), SJ(0x82, 0xE0), SJ(0x82, 0xE2), SJ(0x82, 0xE4),
    SJ(0x82, 0xE6), SJ(0x82, 0xED), SJ(0x82, 0xF0), SJ(0x82, 0xA3), SJ(0x82, 0xA5), 0,
    /* らりるれろ っゃゅょ ぉ */
    SJ(0x82, 0xE7), SJ(0x82, 0xE8), SJ(0x82, 0xE9), SJ(0x82, 0xEA), SJ(0x82, 0xEB), SJ(0x82, 0xC1), SJ(0x82, 0xE1),
    SJ(0x82, 0xE3), SJ(0x82, 0xE5), SJ(0x82, 0xA7), 0, -100};

/* a hiragana's katakana (Shift-JIS: ぁ 829F .. ん 82F1 run on from ァ 8340, past 837F, which is no letter) */
static int katakana(int c) {
    int k;
    if (c < SJ(0x82, 0x9F) || c > SJ(0x82, 0xF1)) {
        return c;
    }
    k = 0x40 + (c - SJ(0x82, 0x9F));
    return SJ(0x83, k >= 0x7F ? k + 1 : k);
}

/* the letter c voiced by ゛ (semi 0) or ゜ (semi 1), or 0 when it has none */
static int voiced(int c, int semi) {
    static const unsigned short kBase[] = {0x82A9, 0x82AB, 0x82AD, 0x82AF, 0x82B1, 0x82B3, 0x82B5, 0x82B7, 0x82B9,
                                           0x82BB, 0x82BD, 0x82BF, 0x82C2, 0x82C4, 0x82C6, 0x82CD, 0x82D0, 0x82D3,
                                           0x82D6, 0x82D9};
    size_t i;
    int hira = c, kata = 0;
    if (c == SJ(0x83, 0x45)) { /* ウ -> ヴ */
        return semi ? 0 : SJ(0x83, 0x94);
    }
    if (c >= SJ(0x83, 0x40) && c <= SJ(0x83, 0x93)) { /* (a katakana: as its hiragana, then back) */
        const int k = (c & 0xFF) - 0x40;
        hira = SJ(0x82, 0x9F) + (k > 0x3F ? k - 1 : k);
        kata = 1;
    }
    for (i = 0; i < sizeof(kBase) / sizeof(kBase[0]); i++) {
        if (hira == kBase[i] && (!semi || i >= 15)) {
            const int v = hira + (semi ? 2 : 1);
            return kata ? katakana(v) : v;
        }
    }
    return 0;
}

static int kanaRelease(void) {
    return PORT_GAME_ID[3] == 'J';
}

/* the grid for the page: the charset's letters (a space in it: a Space key), or the kana; then the bottom row */
static void layoutKeys(void) {
    int i, n = 0, space = 0, row = 0, col = 0;
    sKeyCount = 0;
    sCellH = 26.0f;
    if (sPage >= 2 || sPages <= 1) {
        int letters = 0;
        for (i = 0; sCharset[i] != '\0'; i++) {
            letters += sCharset[i] != ' ' && sCharset[i] != '\x01';
        }
        {
            const int rows = (letters + GRID_COLS - 1) / GRID_COLS + 1; /* (and the bottom row) */
            if (rows > GRID_ROWS) {
                sCellH = 26.0f * (f32)GRID_ROWS / (f32)rows;
            }
        }
    }
    if (sPage < 2 && sPages > 1) {
        for (i = 0; kHiragana[i] != -100; i++) {
            if (kHiragana[i] == 0) {
                row++;
                col = 0;
                continue;
            }
            addKey(kHiragana[i] > 0 && sPage == 1 ? katakana(kHiragana[i]) : kHiragana[i], row, col++, 1);
        }
        space = 1;
    } else {
        for (i = 0; sCharset[i] != '\0'; i++) {
            if (sCharset[i] == ' ') {
                space = 1;
                continue;
            }
            if (sCharset[i] == '\x01') { /* (PORT_PAUSE_CHARS_FIND's mark) */
                continue;
            }
            addKey((unsigned char)sCharset[i], n / GRID_COLS, n % GRID_COLS, 1);
            n++;
        }
        row = (n + GRID_COLS - 1) / GRID_COLS;
    }
    i = 0;
    if (sPages > 1) { /* Space 2, Delete 2, Paste 2, the page 3, Done 3 */
        addKey(KEY_SPACE, row, 0, 2);
        addKey(KEY_DELETE, row, 2, 2);
        addKey(KEY_PASTE, row, 4, 2);
        addKey(KEY_PAGE, row, 6, 3);
        addKey(KEY_DONE, row, 9, GRID_COLS - 9);
        return;
    }
    if (space) {
        addKey(KEY_SPACE, row, 0, 3);
        i = 3;
    }
    addKey(KEY_DELETE, row, i, 3);
    addKey(KEY_PASTE, row, i + 3, 3);
    addKey(KEY_DONE, row, i + 6, GRID_COLS - i - 6);
}

void portPauseTextOpen(const char* title, const char* start, int max, const char* charset,
                       void (*done)(const char* text)) {
    sTitle = title;
    sMax = max < MAX_TEXT ? max : MAX_TEXT;
    snprintf(sText, sizeof(sText), "%s", start != NULL ? start : "");
    sText[sMax] = '\0';
    sDone = done;
    sCharset = charset;
    sPages = charset[0] == '\x01' && kanaRelease() ? 3 : 1;
    sPage = 0;
    layoutKeys();
    sKeyAt = 0;
    sPasteSaid = NULL;
    sTextFrom = portPausePage() != &kTextPage ? portPausePage() : NULL;
    portPauseOpenPage(&kTextPage, 0);
}

/* the text page done or left: back to the page it was opened from (Find, a loadout's Rename: after Done the
   whole page closed, so Find's "Nothing matches." was never seen and the list stood unfiltered) */
static int textLeave(void) {
    const PortPausePage* from = sTextFrom;
    sTextFrom = NULL;
    if (from != NULL && portPausePage() == &kTextPage) {
        portPauseResumePage(from);
        return 0;
    }
    return portPausePage() == &kTextPage ? -1 : 0; /* (its Done opened another page: that one stays) */
}

static f32 keyX(const Key* k) {
    return GRID_X + k->col * CELL_W;
}

static f32 keyY(const Key* k) {
    return GRID_TOP - k->row * CELL_H;
}

/* the key in the row next to this one's (dir -1 up, +1 down) under its middle */
static int keyAcross(int at, int dir) {
    const int rows = sKeys[sKeyCount - 1].row + 1;
    const int row = (sKeys[at].row + dir + rows) % rows;
    const f32 mid = sKeys[at].col + sKeys[at].span / 2.0f;
    int i, best = at;
    f32 bestD = 1e9f;
    for (i = 0; i < sKeyCount; i++) {
        if (sKeys[i].row == row) {
            const f32 m = sKeys[i].col + sKeys[i].span / 2.0f;
            const f32 d = m > mid ? m - mid : mid - m;
            if (d < bestD) {
                bestD = d;
                best = i;
            }
        }
    }
    return best;
}

/* where the last letter starts (a Shift-JIS one is two bytes, on the JP release) */
static size_t lastLetter(void) {
    size_t i = 0, last = 0;
    while (sText[i] != '\0') {
        const unsigned char c = (unsigned char)sText[i];
        last = i;
        i += kanaRelease() && ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC)) && sText[i + 1] != '\0' ? 2 : 1;
    }
    return last;
}

static void typeKey(const Key* k) {
    const size_t len = strlen(sText);
    sPasteSaid = NULL;
    if (k->ch == KEY_DELETE) {
        if (len > 0) {
            sText[lastLetter()] = '\0';
        }
    } else if (k->ch == KEY_PAGE) { /* the next page of letters, the hand on the page key still */
        sPage = (sPage + 1) % sPages;
        layoutKeys();
        for (sKeyAt = 0; sKeyAt < sKeyCount - 1 && sKeys[sKeyAt].ch != KEY_PAGE; sKeyAt++) {
        }
    } else if (k->ch == KEY_VOICED || k->ch == KEY_SEMI) { /* the letter before voiced, when it can be */
        const size_t at = lastLetter();
        if (len >= 2 && len - at == 2) {
            const int v = voiced((((unsigned char)sText[at]) << 8) | (unsigned char)sText[at + 1], k->ch == KEY_SEMI);
            if (v != 0) {
                sText[at] = (char)(v >> 8);
                sText[at + 1] = (char)(v & 0xFF);
            }
        }
    } else if (k->ch > 0xFF) { /* a kana: two bytes */
        if (len + 2 <= (size_t)sMax) {
            sText[len] = (char)(k->ch >> 8);
            sText[len + 1] = (char)(k->ch & 0xFF);
            sText[len + 2] = '\0';
        }
    } else if (k->ch == KEY_PASTE) {
        char* clip = SDL_HasClipboardText() ? SDL_GetClipboardText() : NULL;
        if (clip != NULL) {
            size_t i, n = strlen(sText);
            for (i = 0; clip[i] != '\0' && n < (size_t)sMax; i++) {
                const unsigned char c = (unsigned char)clip[i];
                if (c >= 0x20 && c < 0x7F) { /* (the game's font: ASCII is the same in every release) */
                    sText[n++] = (char)c;
                }
            }
            sText[n] = '\0';
        }
        if (strlen(sText) == len) {
            sPasteSaid = clip == NULL || clip[0] == '\0' ? "There's no text on the clipboard."
                         : len >= (size_t)sMax           ? "The text is as long as it can be."
                                                         : "Only plain letters and numbers can be pasted.";
            sPasteSaidAt = sKeyAt;
        }
        if (clip != NULL) {
            SDL_free(clip);
        }
    } else if (len < (size_t)sMax) {
        sText[len] = k->ch == KEY_SPACE ? ' ' : (char)k->ch;
        sText[len + 1] = '\0';
    }
}

/* the mouse and touch: the key under the pointer selected; a click on the selected one types it */
static int textPointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0) {
        return 0;
    }
    for (i = 0; i < sKeyCount; i++) {
        const f32 x = keyX(&sKeys[i]), y = keyY(&sKeys[i]);
        if (gx >= x && gx < x + sKeys[i].span * CELL_W - 4.0f && gy <= y && gy > y - CELL_H + 4.0f) {
            if (i == sKeyAt) {
                return kind == 1;
            }
            sKeyAt = i;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

/* the key that types c: itself, else the other case of it (a code's capitals), or -1 */
static int keyFor(char c) {
    int i, pass;
    for (pass = 0; pass < 2; pass++) {
        const int want = c == ' '  ? KEY_SPACE
                         : pass == 0 ? (unsigned char)c
                         : (c >= 'a' && c <= 'z') ? c - 'a' + 'A'
                         : (c >= 'A' && c <= 'Z') ? c - 'A' + 'a'
                                                  : (unsigned char)c;
        for (i = 0; i < sKeyCount; i++) {
            if (sKeys[i].ch == want) {
                return i;
            }
        }
    }
    return -1;
}

/* scripted runs (tests): the text page done, by what, and how long the text is (never the text: a password) */
static void textDoneSaid(const char* how) {
    if (SDL_getenv("TTYD_INPUT") != NULL) {
        printf("[pause] text '%s' done (%s): %d letters\n", sTitle != NULL ? sTitle : "?", how, (int)strlen(sText));
        fflush(stdout);
    }
}

/* the keyboard's typing (port/include/port/menu_typing.h): letters, Backspace,
 * Enter (Done) and Esc (B); 1 when it closed the page */
static int textTyped(void) {
    static const Key kDel = {KEY_DELETE, 0, 0, 0};
    char typed[80];
    int i, n;
    portMenuTypingFrame();
    n = portMenuTyped(typed, sizeof(typed));
    for (i = 0; i < n; i++) {
        if (typed[i] == '\n') {
            psndSFXOn((const char*)0x20012);
            textDoneSaid("Enter");
            if (sDone != NULL) {
                sDone(sText);
            }
            return 1;
        }
        if (typed[i] == '\x1B') {
            psndSFXOn((const char*)0x20013);
            return 1;
        }
        if (typed[i] == '\b') {
            typeKey(&kDel);
            psndSFXOn((const char*)0x20005);
        } else {
            const int k = keyFor(typed[i]);
            if (k >= 0) {
                sKeyAt = k;
                typeKey(&sKeys[k]);
                psndSFXOn((const char*)0x20005);
            } else if (sPages > 1 && typed[i] != '\0' && strchr(sCharset + 1, typed[i]) != NULL) {
                /* (a kana page up: the keyboard's letters still type, as on the Latin page) */
                const Key key = {(unsigned char)typed[i], 0, 0, 0};
                typeKey(&key);
                psndSFXOn((const char*)0x20005);
            }
        }
    }
    return 0;
}

static int textMain(WindowWork* wp) {
    const int click = textPointer();
    if (textTyped()) {
        return textLeave();
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        /* as the game's own name entry and the Online tab's keyboard: a letter
         * rubbed out; with none, back (the text as it was) */
        const size_t len = strlen(sText);
        psndSFXOn((const char*)0x20013);
        if (len == 0) {
            return textLeave();
        }
        sText[len - 1] = '\0';
        return 0;
    }
    if (wp->buttonTrg & PAD_BUTTON_START) { /* Start: Done, as the game's name entry */
        sKeyAt = sKeyCount - 1;
    }
    if (click || (wp->buttonTrg & (PAD_BUTTON_A | PAD_BUTTON_START))) {
        const Key* k = &sKeys[sKeyAt];
        psndSFXOn((const char*)0x20012);
        if (k->ch == KEY_DONE) {
            textDoneSaid(click ? "a click or tap on Done" : "Done");
            if (sDone != NULL) {
                sDone(sText);
            }
            return textLeave();
        }
        typeKey(k);
    } else if (wp->buttonTrg & PAD_BUTTON_X) { /* (as a keyboard's Backspace) */
        const Key del = {KEY_DELETE, 0, 0, 0};
        psndSFXOn((const char*)0x20005);
        typeKey(&del);
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sKeyAt = keyAcross(sKeyAt, (wp->dirRep & DEMO_STICK_UP) ? -1 : 1);
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const int dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
        const int row = sKeys[sKeyAt].row;
        do {
            sKeyAt = (sKeyAt + dir + sKeyCount) % sKeyCount;
        } while (sKeys[sKeyAt].row != row);
        psndSFXOn((const char*)0x20005);
    }
    /* (pointing at the chosen key, as the room code's keyboard: a smaller hand in the gap, the key before it
       still read; at full size it hid that key, and left of the row it pointed at the first key) */
    wp->helpTgtX = keyX(&sKeys[sKeyAt]) - 5.0f; /* (keyX: the key's left edge; 0.55: at 0.7 its cuff still touched the letter before) */
    portPauseHandScale(0.55f);
    wp->helpTgtY = keyY(&sKeys[sKeyAt]) - CELL_H / 2.0f + 2.0f;
    return 0;
}

static const char* keyName(int ch) {
    return ch == KEY_SPACE ? "Space" : ch == KEY_DELETE ? "Delete" : ch == KEY_PASTE ? "Paste" : "Done";
}

/* tests (an input script's "dev click key:K" or "dev finger key:K", port/src/common/flows_pc.c): the middle of the
 * text page's key K (a letter, or Space, Delete, Paste, Done), in the game's 2D units, where textPointer takes it;
 * 0 when the text page isn't up or has no such key */
int portPauseTextKeyAt(const char* name, float* gx, float* gy) {
    int i;
    if (portPausePage() != &kTextPage || name == NULL || name[0] == '\0') {
        return 0;
    }
    for (i = 0; i < sKeyCount; i++) {
        const int ch = sKeys[i].ch;
        const int hit = name[1] == '\0' ? ch == (unsigned char)name[0]
                        : ch < 0 && ch >= KEY_DONE ? strcmp(keyName(ch), name) == 0
                                                   : 0;
        if (hit) {
            *gx = keyX(&sKeys[i]) + sKeys[i].span * CELL_W / 2.0f - 2.0f;
            *gy = keyY(&sKeys[i]) - CELL_H / 2.0f + 2.0f;
            return 1;
        }
    }
    return 0;
}

/* a kana page's own keys' faces (Shift-JIS, the JP release): the voicing keys as a voiced letter (が, ぱ: the
 * game's font has no lone marks), and the page key the page it goes to (hiragana -> katakana -> ABC -> hiragana) */
static const char* kanaFace(int ch) {
    if (ch == KEY_VOICED) {
        return sPage == 1 ? "\x83\x4B" : "\x82\xAA";
    }
    if (ch == KEY_SEMI) {
        return sPage == 1 ? "\x83\x70" : "\x82\xCF";
    }
    return sPage == 0 ? "\x83\x4A\x83\x69" : sPage == 1 ? "ABC" : "\x82\xA9\x82\xC8";
}

static const char* textHelp(void) {
    const Key* k = &sKeys[sKeyAt];
    /* on a keyboard the keys type letters while this page is up (textTyped), so {A} and {B} have no key to
     * show: its own wording */
    const int kb = portMenuTyping() && portButtonsKeyboardShown();
    const char* t = sPasteSaid != NULL && sPasteSaidAt == sKeyAt ? sPasteSaid /* (why Paste typed nothing) */
                    : k->ch == KEY_DONE  ? (kb ? "Enter: keep this text. Esc: leave it as it was."
                                               : "{A}: keep this text. {B}: leave it as it was.")
                    : k->ch == KEY_PASTE ? (kb ? "Ctrl+V: the text you copied, typed here."
                                               : "{A}: the text you copied, typed here.")
                    : kb ? "Type on the keyboard: Enter is Done, Esc goes back."
                         : "{A} types the key, {B} rubs out a letter (on none, it goes back), {START} is Done.";
    portPauseWrap(portTrGame(t), sHelp, sizeof(sHelp));
    return sHelp;
}

static void textDisp(WindowWork* wp, float x, float y) {
    char shown[MAX_TEXT + 2];
    int i;
    winKirinukiGX(wp, 0, x + PANEL_X, y + PANEL_TOP, PANEL_W, PANEL_H);
    text(x + PANEL_X + 20.0f, y + PANEL_TOP - 12.0f, 300.0f, 0.75f, kHeading, portTrGame(sTitle), 0);
    /* what is typed so far, its end in view, and the cursor */
    box(x + PANEL_X + 18.0f, y + 104.0f, PANEL_W - 36.0f, 28.0f, kFrame);
    box(x + PANEL_X + 20.0f, y + 102.0f, PANEL_W - 40.0f, 24.0f, (GXColor){0xF4, 0xEE, 0xDC, 0xFF});
    {
        const size_t len = strlen(sText);
        const size_t from = len > 40 ? len - 40 : 0;
        snprintf(shown, sizeof(shown), "%s%s_", from > 0 ? ".." : "", sText + from);
        plain(shown);
        text(x + PANEL_X + 28.0f, y + 98.0f, PANEL_W - 56.0f, 0.8f, kBlack, shown, 0);
    }
    for (i = 0; i < sKeyCount; i++) {
        const Key* k = &sKeys[i];
        const f32 kx = x + keyX(k), ky = y + keyY(k), w = k->span * CELL_W - 4.0f;
        const int here = i == sKeyAt;
        char c[3] = {(char)k->ch, '\0', '\0'};
        /* the kit's key (port/ui_kit.h): the game's small window, the chosen one cream; ink on every key */
        portUiKey(kx, ky, w, CELL_H - 4.0f, here, 0xFF);
        if (k->ch > 0xFF) { /* a kana */
            c[0] = (char)(k->ch >> 8);
            c[1] = (char)(k->ch & 0xFF);
        }
        if (k->ch == KEY_PAGE || k->ch == KEY_VOICED || k->ch == KEY_SEMI) {
            const char* name = kanaFace(k->ch);
            const f32 tw = (f32)FontGetMessageWidth(name) * 0.7f;
            text(kx + (w - (tw < w - 8.0f ? tw : w - 8.0f)) / 2.0f, ky - 3.0f, w - 8.0f, 0.7f, kBlack, name, 0);
        } else if (k->ch < 0) {
            const char* name = portTrGame(keyName(k->ch));
            const f32 tw = (f32)FontGetMessageWidth(name) * 0.7f;
            text(kx + (w - (tw < w - 8.0f ? tw : w - 8.0f)) / 2.0f, ky - 3.0f, w - 8.0f, 0.7f, kBlack, name, 0);
        } else {
            plain(c);
            text(kx + w / 2.0f - (f32)FontGetMessageWidth(c) * 0.375f, ky - 2.0f, w, 0.75f, kBlack, c, 0);
        }
    }
}

static const PortPausePage kTextPage = {NULL, textMain, textDisp, textHelp};

int portPauseTextUp(void) {
    return portPausePage() == &kTextPage;
}

/* --- the lines page --- */

/* (Large text and a phone's floor: bigger letters, taller lines, fewer a view; port/include/port/text_scale.h) */
#define GROW portUiPageGrow()
#define INFO_VISIBLE ((int)(9.0f / GROW + 0.001f))
#define INFO_STEP (24.0f * GROW)
#define INFO_TOP 104.0f
#define QR_SIDE 210.0f

static const PortPauseInfo* sInfo;
static char sLines[256][PORT_PAUSE_LINE];
static int sLineCount, sFirst;

/* the lines' letters as drawn (text() grows them with Large text) and the room they have beside a QR code or not */
#define INFO_SCALE 0.7f
static f32 infoWidth(void) {
    const int qr = sInfo != NULL && sInfo->qrSize != NULL ? sInfo->qrSize() : 0;
    return qr > 0 ? PANEL_W - QR_SIDE - 60.0f : PANEL_W - 40.0f;
}

/* The features' lines come wrapped for 100 % (PortPauseInfo.lines); with Large text a line now wider than the room
 * is wrapped again here between its words, onto as many lines as it takes, rather than squeezed into one (a log
 * entry's or a wizard step's own lines stay as their producer made them). */
static void infoRead(void) {
    static char sRaw[256][PORT_PAUSE_LINE];
    static char sWrapped[8][PORT_PAUSE_WRAP_LINE];
    /* the lines wrapped last time, kept while the producer's lines, the letters' size and the room are the same:
       every line was measured (and a long one wrapped) every frame before */
    static char sWas[256][PORT_PAUSE_LINE];
    static int sWasN = -1, sWasLang = -1;
    static f32 sWasS, sWasRoom;
    static const PortPauseInfo* sWasInfo;
    const f32 s = INFO_SCALE * portUiGameScaleK(0.75f, 0.75f * 1.5f), room = infoWidth();
    int raw = sInfo != NULL && sInfo->lines != NULL ? sInfo->lines(sRaw, 256) : 0, i;
    raw = raw < 0 ? 0 : raw > 256 ? 256 : raw;
    if (raw == sWasN && s == sWasS && room == sWasRoom && sInfo == sWasInfo && portTrLanguage() == sWasLang &&
        memcmp(sRaw, sWas, (size_t)raw * PORT_PAUSE_LINE) == 0) {
        return;
    }
    memcpy(sWas, sRaw, (size_t)raw * PORT_PAUSE_LINE);
    sWasN = raw;
    sWasS = s;
    sWasRoom = room;
    sWasInfo = sInfo;
    sWasLang = portTrLanguage();
    sLineCount = 0;
    for (i = 0; i < raw && sLineCount < 256; i++) {
        int n, k, indent = 0;
        /* (at 100 % too: a feature's line its producer left too long ran to the panel's edge, This week's
           "- Remix: each field enemy's fight...", J2 lab_this_week_keys; a wrapped line's next lines are indented
           under its words, past its own indent and list mark) */
        if ((f32)FontGetMessageWidth(sRaw[i]) * s <= room) {
            memcpy(sLines[sLineCount++], sRaw[i], PORT_PAUSE_LINE);
            continue;
        }
        while (indent < 12 && sRaw[i][indent] == ' ') {
            indent++;
        }
        if (sRaw[i][indent] == '-' && sRaw[i][indent + 1] == ' ') {
            indent += 2;
        }
        n = portPauseWrapLines(sRaw[i], room - (f32)FontGetMessageWidth("      ") * s, s, sWrapped, 8);
        for (k = 0; k < n && sLineCount < 256; k++) {
            snprintf(sLines[sLineCount++], PORT_PAUSE_LINE, "%*s%s", k == 0 ? 0 : indent, "", sWrapped[k]);
        }
        if (n <= 0) {
            memcpy(sLines[sLineCount++], sRaw[i], PORT_PAUSE_LINE);
        }
    }
}

static int infoMax(void) {
    return sLineCount > INFO_VISIBLE ? sLineCount - INFO_VISIBLE : 0;
}

void portPauseInfoOpen(const PortPauseInfo* info) {
    sInfo = info;
    infoRead();
    sFirst = info->bottom ? infoMax() : 0;
    portPauseOpenPage(&kInfoPage, 0);
    /* (tests: the page a row opened, by its name: a scenario proves the screen it reached, not only the work) */
    printf("[pause] page open: %s\n", info->title != NULL ? info->title : "?");
    fflush(stdout);
}

static int infoMain(WindowWork* wp) {
    const int max0 = infoMax();
    infoRead();
    if (sInfo->bottom && sFirst == max0) { /* (a log: kept at its end as it grows) */
        sFirst = infoMax();
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        return -1;
    }
    if (sInfo->button != NULL && (wp->buttonTrg & (PAD_BUTTON_A | PAD_BUTTON_X | PAD_BUTTON_Y))) {
        const int b = (wp->buttonTrg & PAD_BUTTON_A) ? 'A' : (wp->buttonTrg & PAD_BUTTON_X) ? 'X' : 'Y';
        psndSFXOn((const char*)0x20012);
        {
            const int r = sInfo->button(b);
            if (r < 0) {
                return r < -1 ? -2 : -1; /* (-2: the whole menu closed, as Photo mode closes it) */
            }
        }
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        const int to = sFirst + ((wp->dirRep & DEMO_STICK_UP) ? -1 : 1);
        if (to >= 0 && to <= infoMax()) {
            sFirst = to;
            psndSFXOn((const char*)0x20005);
        }
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) { /* a page at a time */
        const int to = sFirst + ((wp->dirRep & DEMO_STICK_LEFT) ? -INFO_VISIBLE : INFO_VISIBLE);
        sFirst = to < 0 ? 0 : to > infoMax() ? infoMax() : to;
        psndSFXOn((const char*)0x20005);
    }
    if (sFirst > infoMax()) {
        sFirst = infoMax();
    }
    wp->helpTgtX = PANEL_X + 4.0f;
    wp->helpTgtY = PANEL_TOP - 20.0f;
    return 0;
}

static const char* infoHelp(void) {
    const char* t = sInfo != NULL && sInfo->help != NULL ? sInfo->help() : NULL;
    portPauseWrap(portTrGame(t != NULL ? t : "{B}: back."), sHelp, sizeof(sHelp));
    return sHelp;
}

static void infoDisp(WindowWork* wp, float x, float y) {
    const int qr = sInfo != NULL && sInfo->qrSize != NULL ? sInfo->qrSize() : 0;
    const f32 width = qr > 0 ? PANEL_W - QR_SIDE - 60.0f : PANEL_W - 40.0f;
    int i;
    winKirinukiGX(wp, 0, x + PANEL_X, y + PANEL_TOP, PANEL_W, PANEL_H);
    /* (a page of lines has no row to point at: no hand, which stood on the title's first letters; r56 judge,
     * This week, Daily seed, Leaderboards) */
    portPauseHandScale(0.0f);
    if (sInfo == NULL) {
        return;
    }
    text(x + PANEL_X + 20.0f, y + PANEL_TOP - 12.0f, 300.0f, 0.75f, kHeading, portTrGame(sInfo->title), 0);
    for (i = sFirst; i < sLineCount && i < sFirst + INFO_VISIBLE; i++) {
        char line[PORT_PAUSE_LINE];
        snprintf(line, sizeof(line), "%s", sLines[i]);
        plain(line);
        text(x + PANEL_X + 20.0f, y + INFO_TOP - (i - sFirst) * INFO_STEP, width, 0.7f, kBlack, line, 0);
    }
    if (sLineCount > INFO_VISIBLE) {
        char pos[24];
        snprintf(pos, sizeof(pos), "%d-%d/%d", sFirst + 1,
                 sFirst + INFO_VISIBLE < sLineCount ? sFirst + INFO_VISIBLE : sLineCount, sLineCount);
        text(x + PANEL_X + PANEL_W - 20.0f, y + PANEL_TOP - 12.0f, 120.0f, 0.6f, kGrey, pos, 1);
    }
    if (qr > 0 && sInfo->qrModule != NULL) { /* white with its margin, the dark modules on it */
        const f32 module = (f32)(int)(QR_SIDE / (f32)(qr + 8));
        const f32 full = module * (f32)(qr + 8);
        const f32 qx = x + PANEL_X + PANEL_W - 24.0f - full, qy = y + PANEL_TOP - 30.0f;
        int mx, my;
        box(qx, qy, full, full, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        for (my = 0; my < qr; my++) {
            for (mx = 0; mx < qr; mx++) {
                if (sInfo->qrModule(mx, my)) {
                    box(qx + (mx + 4) * module, qy - (my + 4) * module, module, module, kBlack);
                }
            }
        }
    }
}

static const PortPausePage kInfoPage = {NULL, infoMain, infoDisp, infoHelp};
