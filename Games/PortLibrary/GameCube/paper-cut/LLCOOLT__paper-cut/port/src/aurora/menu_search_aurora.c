/* Find in the Start menu's Items and Badges lists (port/include/port/menu_search.h): a page of its own over
 * the list, in the game's windows and font, as the badge loadouts' page is (badge_loadouts_aurora.c). The
 * rows: Find (the letters typed, or a first letter picked with left and right), Show (a filter), then the
 * matches, a few at a time. The mouse and touch: the row under the pointer chosen, a tap on the chosen one is
 * its A. Draw and choose only; the one change it makes is the Badges list's own (a badge worn or taken off,
 * BP checked), and on the second screen's menu that goes to the game as its tap does (port/companion.h). */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/text_scale.h"
#include "port/labs.h"
#include "port/badge_favs.h"
#include "port/button_markup.h"
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/item_wheel.h"
#include "port/menu_search.h"
#include "port/menu_tap.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/text_fit.h"
#include "port/tr.h"
#include "data/item_data.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PANEL_X (-252.0f)
#define PANEL_TOP (PORT_PAGE_PANEL_TOP - 6.0f)
#define PANEL_W 522.0f
/* (Large text and a phone's floor: bigger letters, taller rows, fewer a view; port/include/port/text_scale.h) */
#define GROW portUiPageGrow()
#define ROW_STEP (25.0f * GROW)
#define LIST_ROWS ((int)(6.0f / GROW + 0.001f)) /* (the panel ends over the help box: port/pause_forms.h's PORT_PAGE_PANEL_H) */
#define MAX_MATCHES 200
#define MAX_FIND 16

enum { ROW_FIND, ROW_SHOW, ROW_FIRST_MATCH };
enum { SHOW_ALL, SHOW_A, SHOW_B, SHOW_C, SHOW_COUNT };
/* Badge favourites and filters (port/include/port/badge_favs.h): the badges' Show past SHOW_C, while it is on */
enum { SHOW_FAV = SHOW_COUNT, SHOW_JUMP, SHOW_HAMMER, SHOW_PARTNER, SHOW_DEFENCE, SHOW_FP, SHOW_BADGE_COUNT };
#define STAR_W 26.0f /* the star's place at a match row's left: a click or tap there stars the badge */

static int sKind;                  /* PORT_SEARCH_* */
static char sFind[MAX_FIND + 1];   /* the letters (ASCII) */
static int sShow;
static int sRow;                   /* ROW_FIND, ROW_SHOW, or ROW_FIRST_MATCH + a match */
static int sFirst;                 /* the first match shown */
static int sMatch[MAX_MATCHES];    /* the list places matching */
static int sMatches;
static int sTake = -1;             /* portMenuSearchTake */
static const char* sSaid;          /* the last answer (English), in the help box until the row changes */
static char sHelp[512];

static const GXColor kInk = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kDim = {0x70, 0x70, 0x70, 0xFF};
static const GXColor kBlue = {0x20, 0x50, 0xB0, 0xFF};

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    s *= GROW; /* (Large text, a phone's floor) */
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("menu-search", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)},
               c, "%s", t);
    portButtonsGameTextScale(textWas);
}

/* --- the lists --- */

static int listCount(void) {
    return sKind == PORT_SEARCH_BADGES ? pouchGetHaveBadgeCnt()
           : sKind == PORT_SEARCH_ITEMS ? pouchGetHaveItemCnt()
                                        : 0; /* (key items: the window's own list, sKeyList) */
}

static const s16* sKeyList; /* the Important Items list (WindowWork item.skip), while the page is open */
static int sKeyCount;

static int itemAt(int place) {
    if (sKind == PORT_SEARCH_BADGES) {
        return pouchHaveBadge(place);
    }
    if (sKind == PORT_SEARCH_ITEMS) {
        return pouchHaveItem(place);
    }
    return sKeyList != NULL && place < sKeyCount ? sKeyList[place] : 0;
}

static int places(void) {
    return sKind == PORT_SEARCH_KEY_ITEMS ? sKeyCount : listCount();
}

/* a letter folded for matching: lower case, Latin-1's accented letters as their plain ones (the JP release's
 * Shift-JIS is matched byte for byte) */
static unsigned char fold(unsigned char c) {
    static const char kPlain[] = "aaaaaaaceeeeiiiidnooooo/ouuuuyty"; /* 0xE0-0xFF */
    if (c >= 'A' && c <= 'Z') {
        return (unsigned char)(c - 'A' + 'a');
    }
    if (c >= 0xC0 && c <= 0xDE && c != 0xD7) {
        c = (unsigned char)(c + 0x20);
    }
    if (c >= 0xE0) {
        return (unsigned char)kPlain[c - 0xE0];
    }
    return c;
}

/* the JP release's Shift-JIS: a letter two bytes long */
static int sjisLead(unsigned char c) {
    return PORT_GAME_ID[3] == 'J' && ((c >= 0x81 && c <= 0x9F) || (c >= 0xE0 && c <= 0xFC));
}

/* a two-byte letter folded for matching: a katakana as its hiragana (Shift-JIS ァ 8340 .. ン 8393, past 837F) */
static int foldKana(int c) {
    if (c >= 0x8340 && c <= 0x8393 && c != 0x837F) {
        const int k = (c & 0xFF) - 0x40;
        return 0x829F + (k > 0x3F ? k - 1 : k);
    }
    return c;
}

/* the JP release: the name has the letters, letter by letter (a katakana matching its hiragana) */
static int nameHasSjis(const char* name, const char* find) {
    size_t i, k, j;
    if (find[0] == '\0') {
        return 1;
    }
    for (i = 0; name[i] != '\0'; i += sjisLead((unsigned char)name[i]) && name[i + 1] != '\0' ? 2 : 1) {
        for (j = i, k = 0; find[k] != '\0'; ) {
            const int fl = sjisLead((unsigned char)find[k]) && find[k + 1] != '\0';
            const int nl = sjisLead((unsigned char)name[j]) && name[j + 1] != '\0';
            if (name[j] == '\0' || fl != nl) {
                break;
            }
            if (fl) {
                const int a = ((unsigned char)name[j] << 8) | (unsigned char)name[j + 1];
                const int b = ((unsigned char)find[k] << 8) | (unsigned char)find[k + 1];
                if (foldKana(a) != foldKana(b)) {
                    break;
                }
                j += 2;
                k += 2;
            } else {
                if (fold((unsigned char)name[j]) != fold((unsigned char)find[k])) {
                    break;
                }
                j++;
                k++;
            }
        }
        if (find[k] == '\0') {
            return 1;
        }
    }
    return 0;
}

/* the first letter picked with left and right on Find (0 none, or letters typed): 1 A .. 26 Z, or on the JP
 * release a kana row, 1 あ .. 10 わ (ASCII letters begin no name there) */
static int sPick;

#define KANA_ROWS 10

static int pickCount(void) {
    return PORT_GAME_ID[3] == 'J' ? KANA_ROWS : 26;
}

/* the JP release: the kana row a name begins in (1 あ .. 10 わ; a katakana as its hiragana, the voiced and small
 * ones in their row), 0 for none (a kanji, a full-width letter) */
static int kanaRow(const char* name) {
    static const int kRowStart[KANA_ROWS] = {0x829F, 0x82A9, 0x82B3, 0x82BD, 0x82C8,
                                             0x82CD, 0x82DC, 0x82E1, 0x82E7, 0x82EC}; /* ぁ か さ た な は ま ゃ ら ゎ */
    int c, r;
    if (!sjisLead((unsigned char)name[0]) || name[1] == '\0') {
        return 0;
    }
    c = foldKana(((unsigned char)name[0] << 8) | (unsigned char)name[1]);
    if (c == 0x8394) {
        c = 0x82A4; /* (ヴ: う) */
    }
    if (c < 0x829F || c > 0x82F1) {
        return 0;
    }
    for (r = KANA_ROWS - 1; r > 0 && c < kRowStart[r]; r--) {
    }
    return r + 1;
}

/* the name has the letters: anywhere, or (a first letter picked) at a word's start; on the JP release a picked
 * kana row: the name begins in it */
static int nameHas(const char* name, const char* find) {
    const size_t n = strlen(find);
    size_t i, k;
    const int wordStart = sPick != 0;
    if (n == 0) {
        return 1;
    }
    if (PORT_GAME_ID[3] == 'J') {
        return sPick != 0 ? kanaRow(name) == sPick : nameHasSjis(name, find);
    }
    for (i = 0; name[i] != '\0'; i++) {
        if (wordStart && i > 0 && name[i - 1] != ' ' && name[i - 1] != '-') {
            continue;
        }
        for (k = 0; k < n && name[i + k] != '\0' && fold((unsigned char)name[i + k]) == fold((unsigned char)find[k]);
             k++) {
        }
        if (k == n) {
            return 1;
        }
    }
    return 0;
}

static int shown(int place) {
    const int id = itemAt(place);
    const ItemData* item;
    if (id <= 0) {
        return 0;
    }
    item = &itemDataTable[id];
    if (!nameHas(portItemNameText(id), sFind)) {
        return 0;
    }
    if (sKind == PORT_SEARCH_BADGES) {
        switch (sShow) {
            case SHOW_A: return pouchEquipCheckBadgeIndex(place) != 0;
            case SHOW_B: return pouchEquipCheckBadgeIndex(place) == 0;
            case SHOW_C: return pouchEquipCheckBadgeIndex(place) || item->bp_cost <= pouchGetPtr()->availableBP;
            case SHOW_FAV: return portBadgeFav(id);
            case SHOW_JUMP: return (portBadgeKinds(id) & PORT_BADGE_KIND_JUMP) != 0;
            case SHOW_HAMMER: return (portBadgeKinds(id) & PORT_BADGE_KIND_HAMMER) != 0;
            case SHOW_PARTNER: return (portBadgeKinds(id) & PORT_BADGE_KIND_PARTNER) != 0;
            case SHOW_DEFENCE: return (portBadgeKinds(id) & PORT_BADGE_KIND_DEFENCE) != 0;
            case SHOW_FP: return (portBadgeKinds(id) & PORT_BADGE_KIND_FP) != 0;
            default: return 1;
        }
    }
    switch (sShow) {
        case SHOW_A: return item->hp_restored > 0;
        case SHOW_B: return item->fp_restored > 0;
        case SHOW_C: return (item->usable_locations & 4) != 0;
        default: return 1;
    }
}

static void build(void) {
    const int n = places();
    int i;
    sMatches = 0;
    for (i = 0; i < n && sMatches < MAX_MATCHES; i++) {
        if (shown(i)) {
            sMatch[sMatches++] = i;
        }
    }
    if (sRow >= ROW_FIRST_MATCH + sMatches) {
        sRow = sMatches > 0 ? ROW_FIRST_MATCH + sMatches - 1 : ROW_SHOW;
    }
    if (sFirst > sMatches - LIST_ROWS) {
        sFirst = sMatches > LIST_ROWS ? sMatches - LIST_ROWS : 0;
    }
}

static int showCount(void) {
    return sKind == PORT_SEARCH_KEY_ITEMS ? 1 : sKind == PORT_SEARCH_BADGES && portBadgeFavsOn() ? SHOW_BADGE_COUNT : SHOW_COUNT;
}

static const char* showName(int show) {
    static const char* const kBadge[SHOW_BADGE_COUNT] = {"All",     "Worn",       "Not worn", "Fits your BP",
                                                         "Favourites", "Jump", "Hammer", "Partner", "Defence", "FP"};
    static const char* const kItem[SHOW_COUNT] = {"All", "Heals HP", "Heals FP", "Usable here"};
    return sKind == PORT_SEARCH_BADGES ? kBadge[show] : kItem[show < SHOW_COUNT ? show : SHOW_ALL];
}

/* --- the page --- */

static void found(const char* typed) {
    size_t i, n = 0;
    for (i = 0; typed[i] != '\0' && n < MAX_FIND; i++) {
        sFind[n++] = typed[i];
    }
    sFind[n] = '\0';
    sPick = 0; /* (typed: anywhere in the name) */
    sFirst = 0;
    sSaid = NULL;
    build();
    printf("[search] find \"%s\": %d\n", sFind, sMatches);
    fflush(stdout);
}

static void open(int arg) {
    sKind = arg;
    sRow = ROW_FIND;
    sFirst = 0;
    sTake = -1;
    sSaid = NULL;
    if (sShow >= showCount()) {
        sShow = SHOW_ALL;
    }
    build();
    printf("[search] open (%s): %d of %d shown\n",
           sKind == PORT_SEARCH_BADGES ? "badges" : sKind == PORT_SEARCH_KEY_ITEMS ? "important items" : "items",
           sMatches, places());
    fflush(stdout);
}

/* left and right on Find: a first letter, A to Z (on the JP release a kana row, あ to わ), and none */
static void pickLetter(int dir) {
    /* (the rows' first kana, Shift-JIS: あ か さ た な は ま や ら わ) */
    static const char* const kKana[KANA_ROWS] = {"\x82\xA0", "\x82\xA9", "\x82\xB3", "\x82\xBD", "\x82\xC8",
                                                 "\x82\xCD", "\x82\xDC", "\x82\xE2", "\x82\xE7", "\x82\xED"};
    const int n = pickCount() + 1;
    sPick = (sPick + dir + n) % n; /* (letters typed: from none) */
    if (sPick == 0) {
        sFind[0] = '\0';
    } else if (PORT_GAME_ID[3] == 'J') {
        snprintf(sFind, sizeof(sFind), "%s", kKana[sPick - 1]);
    } else {
        sFind[0] = (char)('A' + sPick - 1);
        sFind[1] = '\0';
    }
    sFirst = 0;
    build();
    printf("[search] find \"%s\": %d\n", sFind, sMatches);
    fflush(stdout);
}

static void wear(int place) {
    PouchData* pouch = pouchGetPtr();
    if (gPortCompanionMenu) {
        /* the second screen's menu: the game wears it or takes it off, from a tap (as win_badge.c's) */
        portCompanionTap(PORT_COMPANION_TAP_BADGE, place, 0);
        psndSFXOn((const char*)0x20012);
        return;
    }
    if (pouchEquipCheckBadgeIndex(place)) {
        psndSFXOn((const char*)0x20039);
        pouchUnEquipBadgeIndex(place);
    } else if (pouch->availableBP >= itemDataTable[pouchHaveBadge(place)].bp_cost) {
        psndSFXOn((const char*)0x20038);
        pouchEquipBadgeIndex(place);
    } else {
        psndSFXOn((const char*)0x20014);
        sSaid = "Not enough BP to wear it.";
        return;
    }
    pouchReviseMarioParam();
    pouchRevisePartyParam();
    printf("[search] badge %d (place %d) %s\n", pouchHaveBadge(place), place,
           pouchEquipCheckBadgeIndex(place) ? "worn" : "taken off");
    fflush(stdout);
    build();
}

/* {X}, or a click or tap on its star place: the badge of the match row a favourite, or not */
static void star(void) {
    const int m = sRow - ROW_FIRST_MATCH;
    if (sKind != PORT_SEARCH_BADGES || !portBadgeFavsOn() || m < 0 || m >= sMatches) {
        return;
    }
    psndSFXOn((const char*)(portBadgeFavToggle(itemAt(sMatch[m])) ? 0x20038 : 0x20039));
    sSaid = portBadgeFav(itemAt(sMatch[m])) ? "Starred as a favourite." : "Star taken off.";
    if (sShow == SHOW_FAV) {
        build(); /* (taken off: gone from Favourites) */
    }
}

/* A (dir 0), left or right (-1, +1) on the row */
static int act(int dir) {
    if (sRow == ROW_FIND) {
        if (dir != 0) {
            psndSFXOn((const char*)0x20005);
            pickLetter(dir);
        } else {
            psndSFXOn((const char*)0x20012);
            portPauseTextOpen("Find", sFind, MAX_FIND, PORT_PAUSE_CHARS_FIND, found);
        }
        return 0;
    }
    if (sRow == ROW_SHOW) {
        psndSFXOn((const char*)0x20005);
        sShow = (sShow + (dir < 0 ? showCount() - 1 : 1)) % showCount();
        sFirst = 0;
        build();
        return 0;
    }
    if (dir != 0 || sRow - ROW_FIRST_MATCH >= sMatches) {
        return 0;
    }
    if (sKind == PORT_SEARCH_BADGES) {
        wear(sMatch[sRow - ROW_FIRST_MATCH]);
        return 0;
    }
    /* an item: to it in the list */
    psndSFXOn((const char*)0x20012);
    sTake = sMatch[sRow - ROW_FIRST_MATCH];
    printf("[search] to item %d (place %d)\n", itemAt(sTake), sTake);
    fflush(stdout);
    return -1;
}

static f32 rowY(int row) {
    if (row < ROW_FIRST_MATCH) {
        return PANEL_TOP - 40.0f - ROW_STEP * (f32)row;
    }
    return PANEL_TOP - 40.0f - ROW_STEP * (f32)(ROW_FIRST_MATCH + (row - ROW_FIRST_MATCH - sFirst)) - 8.0f;
}

static int rows(void) {
    return ROW_FIRST_MATCH + sMatches;
}

static void keepInView(void) {
    const int m = sRow - ROW_FIRST_MATCH;
    if (m < 0) {
        return;
    }
    if (m < sFirst) {
        sFirst = m;
    } else if (m >= sFirst + LIST_ROWS) {
        sFirst = m - LIST_ROWS + 1;
    }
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
        if (i >= ROW_FIRST_MATCH && (i - ROW_FIRST_MATCH < sFirst || i - ROW_FIRST_MATCH >= sFirst + LIST_ROWS)) {
            continue;
        }
        if (gy <= y + ROW_STEP / 2 && gy > y - ROW_STEP / 2) {
            if (kind == 1 && i >= ROW_FIRST_MATCH && sKind == PORT_SEARCH_BADGES && portBadgeFavsOn() &&
                gx < PANEL_X + STAR_W) {
                sRow = i; /* (the star's place: a click or tap stars it, as {X}) */
                star();
                return 0;
            }
            if (i == sRow) {
                return kind == 1;
            }
            sRow = i;
            sSaid = NULL;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

static int pageMain(struct WindowWork* wp) {
    if (portPausePage() != &gPortMenuSearch) {
        return 0; /* (the text page has the pad: Find) */
    }
    if (sKind == PORT_SEARCH_KEY_ITEMS) {
        sKeyList = wp->item.skip;
        sKeyCount = wp->item.skipCount;
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        if (sRow >= ROW_FIRST_MATCH && sRow - ROW_FIRST_MATCH < sMatches) {
            sTake = sMatch[sRow - ROW_FIRST_MATCH];
        }
        return -1;
    }
    if (pointer() || (wp->buttonTrg & PAD_BUTTON_A)) {
        return act(0);
    }
    if (wp->buttonTrg & PAD_BUTTON_X) {
        star();
    }
    if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        const int n = rows();
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? n - 1 : 1)) % n;
        sSaid = NULL;
        keepInView();
        psndSFXOn((const char*)0x20005);
    } else if ((wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) && sRow < ROW_FIRST_MATCH) {
        act((wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
    } else if ((wp->buttonRep & (PAD_TRIGGER_L | PAD_TRIGGER_R)) && sMatches > 0) {
        /* L and R: a few matches at a time */
        const int m = sRow < ROW_FIRST_MATCH ? 0 : sRow - ROW_FIRST_MATCH;
        int to = m + ((wp->buttonRep & PAD_TRIGGER_L) ? -LIST_ROWS : LIST_ROWS);
        to = to < 0 ? 0 : to >= sMatches ? sMatches - 1 : to;
        sRow = ROW_FIRST_MATCH + to;
        keepInView();
        psndSFXOn((const char*)0x20035);
    }
    wp->helpTgtX = PANEL_X + 4.0f;
    wp->helpTgtY = rowY(sRow) - 10.0f;
    return 0;
}

static void pageDisp(struct WindowWork* wp, float x, float y) {
    char line[160], typed[MAX_FIND + 8];
    int i;
    /* the Start menu's own inset panel, not a flat cream box */
    winKirinukiGX(wp, 0, x - 270.0f, y + PORT_PAGE_PANEL_TOP, 540.0f, PORT_PAGE_PANEL_H);
    text(x + PANEL_X + 10.0f, y + PANEL_TOP - 6.0f, PANEL_W - 140.0f, 0.8f, kBlue,
         portTrGame(sKind == PORT_SEARCH_BADGES ? "Find a badge" : "Find an item"), 0);
    snprintf(line, sizeof(line), portTrGame("%d found"), sMatches);
    text(x + PANEL_X + PANEL_W - 10.0f, y + PANEL_TOP - 6.0f, 120.0f, 0.65f, kDim, line, 1);
    /* Find: the letters, with '<' and '>' as the font can show them */
    snprintf(typed, sizeof(typed), "%s_", sFind);
    for (i = 0; typed[i] != '\0'; i++) {
        typed[i] = typed[i] == '<' ? '(' : typed[i] == '>' ? ')' : typed[i];
    }
    text(x + PANEL_X + 30.0f, y + rowY(ROW_FIND), 200.0f, 0.75f, kInk, portTrGame("Find"), 0);
    text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(ROW_FIND), PANEL_W - 250.0f, 0.75f, kInk,
         typed, 1);
    text(x + PANEL_X + 30.0f, y + rowY(ROW_SHOW), 200.0f, 0.75f, kInk, portTrGame("Show"), 0);
    text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(ROW_SHOW), PANEL_W - 250.0f, 0.75f, kInk,
         portTrGame(showName(sShow)), 1);
    if (sMatches == 0) {
        text(x + PANEL_X + 30.0f, y + rowY(ROW_FIRST_MATCH), PANEL_W - 60.0f, 0.7f, kDim,
             portTrGame("Nothing matches."), 0);
    }
    for (i = sFirst; i < sMatches && i < sFirst + LIST_ROWS; i++) {
        const int place = sMatch[i];
        const int id = itemAt(place);
        const int row = ROW_FIRST_MATCH + i;
        const GXColor c = kInk; /* (every available row in ink, as the game's lists: grey is for rows that can't be chosen) */
        /* the star at the row's left (port/include/port/badge_favs.h): a favourite's bright, the others' faint, so the
         * place a click or tap stars is there to see */
        if (sKind == PORT_SEARCH_BADGES && portBadgeFavsOn()) {
            const u8 a = portBadgeFav(id) ? 0xFF : 0x40;
            winIconInit();
            winIconSet(itemDataTable[ITEM_STAR_PIECE].icon_id, (Vec){x + PANEL_X + 16.0f, y + rowY(row) - 12.0f, 0.0f},
                       (Vec){0.4f, 0.4f, 0.4f}, (GXColor){0xFF, 0xFF, 0xFF, a});
        }
        /* the item's icon before its name, as the game's own lists (0.5) */
        winIconInit();
        winIconSet(itemDataTable[id].icon_id, (Vec){x + PANEL_X + 42.0f, y + rowY(row) - 12.0f, 0.0f},
                   (Vec){0.5f, 0.5f, 0.5f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        text(x + PANEL_X + 58.0f, y + rowY(row), PANEL_W - 188.0f, 0.72f, c, portItemNameText(id), 0);
        if (sKind == PORT_SEARCH_BADGES) {
            char bp[32];
            snprintf(bp, sizeof(bp), portTrGame("%d BP"), itemDataTable[id].bp_cost); /* (OP, PM, PB, PT) */
            snprintf(line, sizeof(line), "%s%s", pouchEquipCheckBadgeIndex(place) ? portTrGame("Worn, ") : "", bp);
            text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(row), 140.0f, 0.65f, c, line, 1);
        }
    }
    if (sMatches > LIST_ROWS) {
        snprintf(line, sizeof(line), "%d-%d/%d", sFirst + 1, sFirst + LIST_ROWS < sMatches ? sFirst + LIST_ROWS : sMatches,
                 sMatches);
        text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(ROW_FIRST_MATCH + sFirst + LIST_ROWS) + 4.0f, 120.0f, 0.55f, kDim,
             line, 1);
    }
}

static const char* pageHelp(void) {
    const char* t = sSaid;
    char buf[320];
    if (t == NULL) {
        t = sRow == ROW_FIND   ? "{A} types letters. Left and right: a first letter."
            : sRow == ROW_SHOW ? "Left and right: which ones to show."
            : sKind == PORT_SEARCH_BADGES && portBadgeFavsOn()
                ? "{A} wears the badge or takes it off. {X} stars it. {B}: back to the list, on it."
            : sKind == PORT_SEARCH_BADGES ? "{A} wears the badge or takes it off. {B}: back to the list, on it."
                                          : "{A} goes to this item in the list.";
    }
    snprintf(buf, sizeof(buf), "%s", portTrGame(t));
    portPauseWrap(buf, sHelp, sizeof(sHelp)); /* (the help box's wrap: shorter lines when the R page mark shows) */
    return sHelp;
}

const PortPausePage gPortMenuSearch = {open, pageMain, pageDisp, pageHelp};

int portMenuSearchTake(void) {
    const int t = sTake;
    sTake = -1;
    return t;
}

/* --- the lists' hint and its tap --- */

static void hint(float xo, float yo, float dx, float dy, GXColor ink) {
    if (!portLabOn("menu_search")) { /* (a Lab: port/include/port/labs.h) */
        return;
    }
    {
        /* (as the game's own "Sort Methods" hint beside it: letters 0.7, the button's picture 0.6) */
        const f32 iconWas = portButtonsGameIconScale(0.6f);
        text(xo + dx, yo + dy, 110.0f, 0.7f, ink, portTrGame("{Y} Find"), 0);
        portButtonsGameIconScale(iconWas);
    }
}

void portMenuSearchHint(float xo, float yo, float dx, float dy) {
    hint(xo, yo, dx, dy, kInk);
}

void portMenuSearchHintLight(float xo, float yo, float dx, float dy) {
    hint(xo, yo, dx, dy, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
}

static f32 sHintX, sHintY;   /* the hint's middle as its tap last read it (tests: portMenuSearchHintAt) */
static u32 sHintFrame;       /* VIGetRetraceCount then */

int portMenuSearchHintTapped(float dx, float dy) {
    f32 gx, gy;
    sHintX = dx + 54.0f;
    sHintY = dy - 9.0f;
    sHintFrame = VIGetRetraceCount();
    return portMenuPoint(&gx, &gy) == 1 && gx >= dx - 6.0f && gx <= dx + 114.0f && gy <= dy + 4.0f &&
           gy >= dy - 22.0f;
}

int portMenuSearchHintAt(float* gx, float* gy) {
    if (!portLabOn("menu_search") || VIGetRetraceCount() - sHintFrame > 2) {
        return 0;
    }
    *gx = sHintX;
    *gy = sHintY;
    return 1;
}

int portMenuSearchRowAt(const char* want, float* gx, float* gy) {
    /* ("star1": the first match in view's star place, port/include/port/badge_favs.h) */
    const int starPlace = strncmp(want, "star", 4) == 0;
    const int row = strcmp(want, "Find") == 0   ? ROW_FIND
                    : strcmp(want, "Show") == 0 ? ROW_SHOW
                                                : ROW_FIRST_MATCH + sFirst + atoi(want + (starPlace ? 4 : 0)) - 1;
    if (row < 0 || row >= rows() || (row >= ROW_FIRST_MATCH && row - ROW_FIRST_MATCH >= sFirst + LIST_ROWS)) {
        return 0;
    }
    *gx = starPlace ? PANEL_X + STAR_W / 2 : PANEL_X + 100.0f;
    *gy = rowY(row) - 9.0f; /* (as pointer() reads a row) */
    return 1;
}

void portMenuSearchKeys(const short* list, int count) {
    sKeyList = list;
    sKeyCount = count;
}
