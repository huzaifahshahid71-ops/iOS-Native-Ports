/* Letters from friends at the Mailbox SP (port/include/port/letters.h): a page of its own over the Important Items
 * list, in the game's windows and font, as the find page is (menu_search_aurora.c). A row each letter kept, the
 * newest first (each its set phrase, and who sent it); new ones in blue until the page is left. A on a letter,
 * twice, throws it away; the last row, "The game's mail", goes on to the Mailbox SP's own list (when it has any).
 * The mouse and touch: the row under the pointer chosen, a tap on the chosen one is its A; B (a right click, the
 * touch controls' B, Esc) goes back. Nothing here touches the game. */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/text_scale.h"
#include "port/labs.h"
#include "port/button_markup.h"
#include "port/letters.h"
#include "port/menu_tap.h"
#include "port/notes.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/text_fit.h"
#include "port/tr.h"
#include "manager/fontmgr.h"
#include "mario/mario_pouch.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define PANEL_X (-250.0f)
#define PANEL_TOP 130.0f
#define PANEL_W 500.0f
#define ROW_STEP (25.0f * GROW)
/* (Large text and a phone's floor: bigger letters, taller rows, fewer a view; port/include/port/text_scale.h) */
#define GROW portUiPageGrow()
#define LIST_ROWS ((int)(8.0f / GROW + 0.001f))
#define KEEP_DAYS 7

static int sRow, sFirst, sConfirm, sToMail;
static const char* sSaid; /* an answer (English), in the help box until the row changes */
static char sHelp[512];

static const GXColor kInk = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kDim = {0x70, 0x70, 0x70, 0xFF};
static const GXColor kBlue = {0x20, 0x50, 0xB0, 0xFF};

static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    s *= GROW; /* (Large text, a phone's floor) */
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("letters", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)},
               c, "%s", t);
    portButtonsGameTextScale(textWas);
}

/* the rows: the letters, then the game's mail (when it has any) */
static int mailRow(void) {
    return pouchReceiveMailCount() > 0 ? portLettersCount() : -1;
}

static int rows(void) {
    return portLettersCount() + (mailRow() >= 0 ? 1 : 0);
}

static f32 rowY(int row) {
    return PANEL_TOP - 40.0f - ROW_STEP * (f32)(row - sFirst) - 8.0f;
}

static void keepInView(void) {
    if (sRow < sFirst) {
        sFirst = sRow;
    } else if (sRow >= sFirst + LIST_ROWS) {
        sFirst = sRow - LIST_ROWS + 1;
    }
}

int portLettersAtMailbox(void) {
    if (!portLabOn("friends")) {
        return 0; /* (a Lab off: the Mailbox SP as before it) */
    }
    portLettersCheck();
    return portLettersCount() > 0;
}

int portLettersPageToMail(void) {
    const int to = sToMail;
    sToMail = 0;
    return to;
}

static void open(int arg) {
    (void)arg;
    sRow = sFirst = sConfirm = sToMail = 0;
    sSaid = NULL;
    printf("[letters] the Mailbox SP's letters: %d kept, %d new\n", portLettersCount(), portLettersUnread());
    fflush(stdout);
}

/* A on the row (or a tap on it): -1 the page left, else 0 */
static int act(void) {
    if (sRow == mailRow()) {
        sToMail = 1;
        portLettersMarkRead();
        return -1;
    }
    if (sRow >= portLettersCount()) {
        return 0;
    }
    if (!sConfirm) {
        sConfirm = 1;
        sSaid = "{A} again throws this letter away.";
        return 0;
    }
    sConfirm = 0;
    portLettersDelete(sRow);
    sSaid = "Thrown away.";
    if (sRow >= rows() && sRow > 0) {
        sRow--;
    }
    keepInView();
    if (rows() == 0) {
        return -1;
    }
    return 0;
}

static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0 || gx < PANEL_X || gx > PANEL_X + PANEL_W) {
        return 0;
    }
    for (i = sFirst; i < rows() && i < sFirst + LIST_ROWS; i++) {
        const f32 y = rowY(i) - 9.0f;
        if (gy <= y + ROW_STEP / 2 && gy > y - ROW_STEP / 2) {
            if (i == sRow) {
                return kind == 1;
            }
            sRow = i;
            sSaid = NULL;
            sConfirm = 0;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

static int pageMain(struct WindowWork* wp) {
    const int n = rows();
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        portLettersMarkRead();
        return -1;
    }
    if (n > 0 && (pointer() || (wp->buttonTrg & PAD_BUTTON_A))) {
        psndSFXOn((const char*)0x20012);
        if (act() < 0) {
            return -1;
        }
    } else if (n > 0 && (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN))) {
        sRow = (sRow + ((wp->dirRep & DEMO_STICK_UP) ? n - 1 : 1)) % n;
        sSaid = NULL;
        sConfirm = 0;
        keepInView();
        psndSFXOn((const char*)0x20005);
    }
    if (sRow >= n) {
        sRow = n > 0 ? n - 1 : 0;
    }
    wp->helpTgtX = PANEL_X + 4.0f;
    wp->helpTgtY = rowY(sRow) - 10.0f;
    return 0;
}

/* how many days letter i has left (its week from when it was sent) */
static int daysLeft(long long sent) {
    const long long left = sent + KEEP_DAYS * 24 * 3600 - (long long)time(NULL);
    return left <= 0 ? 0 : (int)((left + 24 * 3600 - 1) / (24 * 3600));
}

static void pageDisp(struct WindowWork* wp, float x, float y) {
    char line[160], from[64], name[96];
    const int n = rows();
    int i;
    /* the Start menu's own inset panel, not a flat cream box */
    winKirinukiGX(wp, 0, x + PANEL_X - 6.0f, y + PANEL_TOP + 6.0f, PANEL_W + 12.0f, 52.0f + ROW_STEP * LIST_ROWS + 14.0f);
    text(x + PANEL_X + 10.0f, y + PANEL_TOP - 6.0f, PANEL_W - 160.0f, 0.8f, kBlue, portTrGame("Letters from friends"), 0);
    if (portLettersState() == PORT_LETTERS_CHECKING) {
        text(x + PANEL_X + PANEL_W - 10.0f, y + PANEL_TOP - 6.0f, 150.0f, 0.6f, kDim, portTrGame("Looking..."), 1);
    }
    for (i = sFirst; i < n && i < sFirst + LIST_ROWS; i++) {
        if (i == mailRow()) {
            text(x + PANEL_X + 30.0f, y + rowY(i), PANEL_W - 60.0f, 0.72f, i == sRow ? kInk : kDim,
                 portTrGame("The game's mail"), 0);
            continue;
        }
        {
            int phrase, word, unread;
            long long sent;
            if (!portLettersGet(i, from, sizeof(from), &phrase, &word, &sent, &unread)) {
                continue;
            }
            portNoteText(phrase, word, 1, line, sizeof(line));
            text(x + PANEL_X + 30.0f, y + rowY(i), PANEL_W - 200.0f, 0.72f, unread ? kBlue : i == sRow ? kInk : kDim,
                 line, 0);
            if (from[0] != '\0') {
                portTextForGame(from, name, sizeof(name)); /* (their name as this device's friends list has it) */
            } else {
                snprintf(name, sizeof(name), "%s", portTrGame("A friend"));
            }
            text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(i), 150.0f, 0.62f, i == sRow ? kInk : kDim, name, 1);
        }
    }
    if (n > LIST_ROWS) {
        snprintf(line, sizeof(line), "%d-%d/%d", sFirst + 1, sFirst + LIST_ROWS < n ? sFirst + LIST_ROWS : n, n);
        text(x + PANEL_X + PANEL_W - 10.0f, y + rowY(sFirst + LIST_ROWS) + 4.0f, 120.0f, 0.55f, kDim, line, 1);
    }
}

static const char* pageHelp(void) {
    char buf[320];
    if (sSaid != NULL) {
        snprintf(buf, sizeof(buf), "%s", portTrGame(sSaid));
    } else if (sRow == mailRow()) {
        snprintf(buf, sizeof(buf), "%s", portTrGame("{A}: the Mailbox SP's own mail."));
    } else {
        char from[64], who[96];
        int phrase, word, unread;
        long long sent;
        if (!portLettersGet(sRow, from, sizeof(from), &phrase, &word, &sent, &unread)) {
            snprintf(buf, sizeof(buf), "%s", portTrGame("{B}: back."));
        } else {
            const int days = daysLeft(sent);
            if (from[0] != '\0') {
                portTextForGame(from, who, sizeof(who));
            } else {
                snprintf(who, sizeof(who), "%s", portTrGame("A friend"));
            }
            if (days == 1) {
                snprintf(buf, sizeof(buf), portTrGame("From %s. It's kept 1 more day. {A} twice throws it away."), who);
            } else {
                snprintf(buf, sizeof(buf), portTrGame("From %s. It's kept %d more days. {A} twice throws it away."), who,
                         days);
            }
        }
    }
    portPauseWrap(buf, sHelp, sizeof(sHelp)); /* (the help box's wrap: shorter lines when the R page mark shows) */
    return sHelp;
}

const PortPausePage gPortLettersPage = {open, pageMain, pageDisp, pageHelp};
