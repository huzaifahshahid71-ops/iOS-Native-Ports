/* The Journal's Progress book (port/include/port/progress_hub.h; the Lab "progress_hub"): the plaques, the
 * Scrapbook's pictures, the numbers and this week's challenges in the Tattle Log's book, a tab each down its left
 * edge. The Scrapbook's pages and the Records book are their own files' (scrapbook_aurora.c,
 * stats_journal_aurora.c), drawn and run in here; the rest is drawn here with the game's book, its icons and the
 * kit's keys, bars and hand (port/include/port/ui_kit.h).
 *
 * Draw and read only (but This week's Play rows, the Modes form's own starts), and the game's random numbers kept
 * as they were (the font takes two a letter). */
#include "port/progress_hub.h"
#include "port/album.h" /* the Album tab (album_aurora.c) */
#include "port/journal_notes.h" /* the Recap page's switch, and the Notes book's help (portProgressHubMsg) */
#include "port/story_recap.h"
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/playbill.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/scrapbook.h"
#include "port/stats.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "battle/battle_monosiri.h"
#include "data/item_data.h"
#include "driver/msgdrv.h"
#include "icon_ids.h"
#include "mario/mario_pouch.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the book's top left, from the Journal's (x, y): where the Tattle Log's is */
#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
static const float kPageX[2] = {20.0f, 250.0f};
#define PAGE_W 186.0f
/* a list's chosen row joined to the right page it shows (the two-page view's "folder tab", as the Settings and
   Modes pages': pause_settings_aurora.c pageDisp, the same paint): its band over the spine into a soft tint behind
   the right page; dimmer on the left and a little stronger on the right while the hand is in the right page */
static void joinBand(float lx, float by, float y, float h, int entered) {
    const unsigned paint = 0xF0B84C00u;
    const float rx = lx - kPageX[0] + kPageX[1];
    portUiFlat(rx - 8.0f, by + 4.0f, PAGE_W + 16.0f, 236.0f, paint | (entered ? 0x58u : 0x34u), 10.0f);
    portUiFlat(lx + 8.0f, y + 5.0f, rx - lx - 18.0f, h, paint | (entered ? 0x80u : 0xE6u), 8.0f);
}
/* the tabs down the book's left edge, over its label */
#define TAB_X (-112.0f) /* from the book's left */
#define TAB_W 106.0f
#define TAB_H_FULL 34.0f
#define TAB_STEP_FULL 38.0f /* four tabs or fewer; more step closer (tabStep), so the label stays over the help */
#define TAB_STEP tabStep()
#define TAB_H (TAB_STEP - 4.0f < TAB_H_FULL ? TAB_STEP - 4.0f : TAB_H_FULL)
static f32 tabStep(void);
#define TAB_TOP (-2.0f)

#define INK 0x201810FFu
#define HEAD 0x902820FFu /* a page's heading: the Scrapbook's red */
#define BAR 0xE8A000FFu  /* a plaque's way there: the Star Points' gold */

/* (the Recap last: "Previously on...", once a Journal entry of its own, and its switch) */
/* (the Album before it: every badge, item and key item, port/include/port/album.h) */
enum { TAB_PLAQUES, TAB_SCRAP, TAB_NUMBERS, TAB_WEEK, TAB_ALBUM, TAB_RECAP, TABS };
static const char* const kTabName[TABS] = {"Plaques", "Scrapbook", "Numbers", "This week", "Album", "Recap"};

static int sOpen, sTab, sDeep; /* sDeep: the Records book open from Numbers */
static char sSaid[200];
static int sSaidFrames;

int portProgressHubOn(void);

/* The book is always the Journal's Progress (one of its eight books). With the feature off (or in a replay) it is
 * the small book: the Scrapbook, Numbers (the Records one A deeper) and the Recap, which had entries of their own */
static int tabShown(int t) {
    if (t == TAB_PLAQUES || t == TAB_WEEK) {
        return portProgressHubOn() && (t != TAB_WEEK || portLabOn("this_week"));
    }
    if (t == TAB_ALBUM) {
        return portAlbumOn();
    }
    return 1;
}

static int firstTab(void) {
    int t;
    for (t = 0; t < TABS && !tabShown(t); t++) {
    }
    return t < TABS ? t : TAB_SCRAP;
}

static int tabsShown(void) {
    int t, n = 0;
    for (t = 0; t < TABS; t++) {
        n += tabShown(t);
    }
    return n;
}

/* the tabs' step down the edge: five step a little closer and six closer still, so the label under them stays
   clear of the help window (with six at the full step it sank under it, its hand half off the pause paper) */
static f32 tabStep(void) {
    const int n = tabsShown();
    return n >= 6 ? 33.0f : n == 5 ? 35.0f : TAB_STEP_FULL;
}

/* the label under the tabs stands lower when more than four show (under the last one) */
static f32 labelDrop(void) {
    const f32 below = (f32)tabsShown() * TAB_STEP - 4.0f * TAB_STEP_FULL - 4.0f;
    return below > 0.0f ? below : 0.0f;
}

int portProgressHubOn(void) {
    return gp != NULL && portLabOn("progress_hub") && !portReplayActive();
}

/* --- the help box: Goombella's line, its tag changed when the text does (winMsgEntry) --- */

static char sHelp[400];
static unsigned sHelpSerial;

static void help(WindowWork* wp, const char* gameText) {
    static char sTag[40];
    if (strcmp(gameText, sHelp) != 0) {
        snprintf(sHelp, sizeof(sHelp), "%s", gameText);
        sHelpSerial++;
    }
    snprintf(sTag, sizeof(sTag), "pc_menu_progress_%u", sHelpSerial);
    /* the hand on the label (its left end on the pause paper: at -114 it hung half off it, and whole in a 4:3 picture) */
    wp->helpTgtX = BOOK_DX - 100.0f;
    wp->helpTgtY = BOOK_DY - 172.0f - labelDrop();
    winMsgEntry(wp, 0, sTag, NULL);
}

/* two lines in one help: Goombella's and what the buttons do */
static void help2(WindowWork* wp, const char* said, const char* keysEnglish) {
    char both[400];
    snprintf(both, sizeof(both), "%s\n%s", said, portTrGame(keysEnglish));
    help(wp, both);
}

/* --- the two-page book view (as the Start menu's Modes tab and Settings panels): each tab's left page a list, the
 * right page the highlighted one's content, following the cursor, the mouse's hover and a first tap; A, a click or
 * a second tap into the right page, B or a click or tap on the left page back. The tests' lines: --- */

static char sLogged[120]; /* the right page last logged ("" to log it again) */

static void bookPreview(const char* entry, int rows) {
    if (strcmp(entry, sLogged) == 0) {
        return;
    }
    snprintf(sLogged, sizeof(sLogged), "%s", entry);
    printf("[book] right page: Progress/%s (%d rows)\n", entry, rows);
    fflush(stdout);
}

static void bookEntered(const char* entry) {
    printf("[book] entered Progress/%s\n", entry);
    fflush(stdout);
}

/* how: 0 the pad, 1 the pointer on the left page */
static void bookBack(int how) {
    printf("[book] back to the list by %s\n",
           how == 0 ? "pad" : portMenuPointMouse() ? "a click on the left page" : "a tap on the left page");
    fflush(stdout);
}

/* the pointer's gy on the book's pages (the arrows' column and the tabs aside) */
#define PAGES_TOP (BOOK_DY + 8.0f)
#define PAGES_BOTTOM (BOOK_DY - 248.0f)
static int onLeftPage(f32 gx, f32 gy) {
    return gx > BOOK_DX && gx < BOOK_DX + kPageX[0] + PAGE_W + 10.0f && gy <= PAGES_TOP && gy > PAGES_BOTTOM;
}
static int onRightPage(f32 gx, f32 gy) {
    return gx >= BOOK_DX + kPageX[1] - 10.0f && gx < BOOK_DX + kPageX[1] + PAGE_W + 10.0f && gy <= PAGES_TOP &&
           gy > PAGES_BOTTOM;
}

/* --- Plaques --- */

#define G_NEAR (-2)
#define G_ALL (-1)
#define MAX_ITEMS 256
#define PLAQUE_ROWS 5
#define NEAR_MAX 5

static int sGroups[16], sGroupCount, sGroupPick;
static int sItems[MAX_ITEMS], sItemCount, sItemPick, sFocus; /* sFocus 0: the groups, 1: the plaques */
static int sShown, sEarned, sNearCount;
static int sGroupAll[16], sGroupEarned[16]; /* each group's counts, made with the groups (plaquesBuild): every
                                               achievement was looked at per group every frame before */

static int shownAt(int i) {
    return !portAchievementHidden(i);
}

static int groupCounts(int g, int* earned) {
    int i, n = 0;
    *earned = 0;
    for (i = 0; i < portAchievementCount(); i++) {
        if (shownAt(i) && (g == G_ALL || portAchievementCategory(i) == g)) {
            n++;
            *earned += portAchievementEarned(i) != NULL ? 1 : 0;
        }
    }
    return n;
}

/* how near (0..1) an unearned, unsecret plaque is; -1 when it can't say */
static float nearness(int i) {
    int goal = 0, have;
    if (portAchievementEarned(i) != NULL || portAchievementSecret(i) || !shownAt(i)) {
        return -1.0f;
    }
    have = portAchievementProgress(i, &goal);
    if (goal <= 0 || have <= 0) {
        return -1.0f;
    }
    return have >= goal ? 0.999f : (float)have / (float)goal;
}

static void groupBuild(void) {
    const int g = sGroupCount > 0 ? sGroups[sGroupPick] : G_ALL;
    int i;
    sItemCount = 0;
    if (g == G_NEAR) {
        float best[NEAR_MAX];
        for (i = 0; i < portAchievementCount(); i++) {
            const float f = nearness(i);
            int j;
            if (f < 0.0f) {
                continue;
            }
            /* (kept best first: the nearest five) */
            for (j = sItemCount; j > 0 && best[j - 1] < f; j--) {
                if (j < NEAR_MAX) {
                    best[j] = best[j - 1];
                    sItems[j] = sItems[j - 1];
                }
            }
            if (j < NEAR_MAX) {
                best[j] = f;
                sItems[j] = i;
                if (sItemCount < NEAR_MAX) {
                    sItemCount++;
                }
            }
        }
    } else {
        for (i = 0; i < portAchievementCount() && sItemCount < MAX_ITEMS; i++) {
            if (shownAt(i) && (g == G_ALL || portAchievementCategory(i) == g)) {
                sItems[sItemCount++] = i;
            }
        }
    }
    if (sItemPick >= sItemCount) {
        sItemPick = sItemCount > 0 ? sItemCount - 1 : 0;
    }
}

static void plaquesBuild(void) {
    int c, e;
    sGroupCount = 0;
    sGroups[sGroupCount++] = G_NEAR;
    sGroups[sGroupCount++] = G_ALL;
    for (c = 0; c < portAchievementCategoryCount() && sGroupCount < 16; c++) {
        const int all = groupCounts(c, &e);
        if (all > 0) {
            sGroupAll[sGroupCount] = all;
            sGroupEarned[sGroupCount] = e;
            sGroups[sGroupCount++] = c;
        }
    }
    sShown = groupCounts(G_ALL, &sEarned);
    sGroupAll[1] = sShown;
    sGroupEarned[1] = sEarned;
    {
        const int was = sGroupPick;
        sGroupPick = 0; /* (Almost there's count, for its row) */
        groupBuild();
        sNearCount = sItemCount;
        sGroupPick = was < sGroupCount ? was : 0;
    }
    groupBuild();
}

static const char* groupName(int g) {
    return g == G_NEAR ? portTrGame("Almost there") : g == G_ALL ? portTrGame("All") : portTrGame(portAchievementCategoryName(g));
}

static void plaquesHelp(WindowWork* wp) {
    if (sFocus == 1 && sItemCount > 0) {
        const int i = sItems[sItemPick];
        if (portAchievementSecret(i) && portAchievementEarned(i) == NULL) {
            help2(wp, portTrGame("This one's a secret. Even I don't know it yet!"), "{L}{R}: turn the page. {B}: back.");
        } else {
            help2(wp, portTrGame(portAchievementNote(i)), "{L}{R}: turn the page. {B}: back.");
        }
        return;
    }
    if (sGroups[sGroupPick] == G_NEAR) {
        help2(wp,
              sItemCount > 0 ? portTrGame("So close! A little more of any of these and they're yours.")
                             : portTrGame("Nothing close yet. Let's go explore!"),
              "{X}{Y}: change the tab. {A}: look closer.");
    } else if (sEarned >= sShown) {
        help2(wp, portTrGame("Every plaque! Professor Frankly would faint. I might, too!"), "{X}{Y}: change the tab. {A}: look closer.");
    } else {
        help2(wp,
              portUiGameFormat("Ooh, plaques! %d to go. Not that I'm counting... OK, I'm counting.", sShown - sEarned),
              "{X}{Y}: change the tab. {A}: look closer.");
    }
}

#define GROUP_TOP 52.0f
#define GROUP_H 17.0f
#define PLAQUE_TOP 30.0f
#define PLAQUE_H 41.0f

/* a group's English name, for the tests' lines */
static const char* groupLog(int g) {
    return g == G_NEAR ? "Almost there" : g == G_ALL ? "All" : portAchievementCategoryName(g);
}

static int plaquesMain(WindowWork* wp) {
    const int wasG = sGroupPick, wasI = sItemPick, wasF = sFocus;
    int backHow = 0, press = 0;
    f32 gx, gy;
    const int pt = portMenuPoint(&gx, &gy);
    if (pt == 1 || pt == 2) {
        if (gx > portUiBookArrowsX(BOOK_DX, BOOK_DY) - 15.0f) {
            if (pt == 1) {
                wp->buttonRep |= gy > BOOK_DY - 120.0f ? PAD_TRIGGER_L : PAD_TRIGGER_R;
            }
        } else if (onLeftPage(gx, gy)) {
            const int row = gy <= BOOK_DY - GROUP_TOP + 4.0f ? (int)((BOOK_DY - GROUP_TOP + 4.0f - gy) / GROUP_H) : -1;
            const int onRow = row >= 0 && row < sGroupCount;
            if (sFocus == 1) {
                /* (the hand in the right page: a click or tap on the left page comes back, onto the group it
                   touched; the pointer only moving there does nothing, so B never closes the book under it:
                   progress_hub_mouse43 / _phone_taps / _es) */
                if (pt == 1) {
                    sFocus = 0;
                    backHow = 1;
                    if (onRow) {
                        sGroupPick = row;
                    }
                }
            } else if (onRow) {
                if (pt == 1 && row == sGroupPick) {
                    press = 1; /* (a click on the chosen group, a second tap: into its plaques) */
                }
                sGroupPick = row; /* (a hover, a first tap: its plaques on the right page) */
            }
        } else if (onRightPage(gx, gy)) {
            const int row = gy <= BOOK_DY - PLAQUE_TOP ? (int)((BOOK_DY - PLAQUE_TOP - gy) / PLAQUE_H) : -1;
            const int at = (sItemPick / PLAQUE_ROWS) * PLAQUE_ROWS + row;
            const int onRow = row >= 0 && row < PLAQUE_ROWS && at < sItemCount;
            if (pt == 1) {
                press = 1; /* (a click or tap on the right page: into it, onto the plaque it touched) */
                if (onRow && sItemCount > 0) {
                    sItemPick = at;
                }
            } else if (sFocus == 1 && onRow) {
                sItemPick = at; /* (the hand in there follows the pointer) */
            }
        }
    }
    if (sFocus == 0) {
        if (wp->dirRep & DEMO_STICK_DOWN) {
            if (sGroupPick + 1 < sGroupCount) {
                sGroupPick++;
            }
        } else if (wp->dirRep & DEMO_STICK_UP) {
            if (sGroupPick > 0) {
                sGroupPick--;
            }
        } else if ((wp->dirRep & DEMO_STICK_RIGHT) || (wp->buttonTrg & PAD_BUTTON_A)) {
            press = 1;
        }
        if (press && wasF == 0) {
            if (sItemCount > 0 && sGroupPick == wasG) {
                sFocus = 1;
            } else if (sGroupPick == wasG) {
                psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
            }
        }
    } else if (backHow == 0) {
        if (wp->buttonTrg & PAD_BUTTON_B) {
            wp->buttonTrg &= ~PAD_BUTTON_B; /* (back to the groups, not out) */
            sFocus = 0;
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
        } else if (wp->dirRep & DEMO_STICK_DOWN) {
            if (sItemPick + 1 < sItemCount) {
                sItemPick++;
            }
        } else if (wp->dirRep & DEMO_STICK_UP) {
            if (sItemPick > 0) {
                sItemPick--;
            }
        } else if (wp->dirRep & DEMO_STICK_LEFT) {
            sFocus = 0;
        }
    } else {
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
    }
    if (sFocus == 1 && wasF == 0) {
        char e[96];
        snprintf(e, sizeof(e), "Plaques/%s", groupLog(sGroups[sGroupPick]));
        bookEntered(e);
    } else if (sFocus == 0 && wasF == 1) {
        bookBack(backHow);
    }
    if (wp->buttonRep & PAD_TRIGGER_R) {
        if ((sItemPick / PLAQUE_ROWS + 1) * PLAQUE_ROWS < sItemCount) {
            sItemPick = (sItemPick / PLAQUE_ROWS + 1) * PLAQUE_ROWS;
        }
    } else if (wp->buttonRep & PAD_TRIGGER_L) {
        if (sItemPick >= PLAQUE_ROWS) {
            sItemPick = (sItemPick / PLAQUE_ROWS - 1) * PLAQUE_ROWS;
        }
    }
    if (sGroupPick != wasG) {
        sItemPick = 0;
        groupBuild();
    }
    if (sGroupPick != wasG || sItemPick != wasI || sFocus != wasF) {
        psndSFXOn(SFX_NAME_WORD(sItemPick / PLAQUE_ROWS != wasI / PLAQUE_ROWS ? 0x20035 : PORT_UI_SFX_MOVE));
    }
    if (sGroupPick != wasG || sFocus != wasF) {
        printf("[progress] plaques: group %d (%d), %d plaques, focus %d\n", sGroupPick, sGroups[sGroupPick], sItemCount,
               sFocus);
        fflush(stdout);
    }
    if (sFocus == 0 && sGroupCount > 0) {
        char e[96];
        snprintf(e, sizeof(e), "Plaques/%s", groupLog(sGroups[sGroupPick]));
        bookPreview(e, sItemCount);
    }
    plaquesHelp(wp);
    return 0;
}

static void plaqueRow(int i, f32 px, f32 y, int picked) {
    const int earned = portAchievementEarned(i) != NULL;
    const int secret = portAchievementSecret(i) && !earned;
    const int icon = portAchievementIcon(i);
    const f32 tx = px + 28.0f, room = PAGE_W - 30.0f;
    if (icon >= 0 && !secret) {
        const u8 k = earned ? 0xFF : 0x90;
        winIconInit();
        winIconSet(icon, (Vec){px + 12.0f, y - 14.0f, 0.0f}, (Vec){0.5f, 0.5f, 1.0f}, (GXColor){k, k, k, 0xFF});
    } else if (secret) {
        portUiText(px + 12.0f, y - 4.0f, 0.7f, PORT_UI_GREY, PORT_UI_CENTRE, 0.0f, "?");
    }
    portUiText(tx, y - 2.0f, 0.58f, secret ? PORT_UI_GREY : INK, PORT_UI_SQUEEZE, room,
               secret ? "???" : portTrGame(portAchievementName(i)));
    if (earned) {
        char shown[32];
        portDateShown(portAchievementEarned(i), shown, sizeof(shown)); /* (the language's date order) */
        portUiText(tx, y - 21.0f, 0.5f, PORT_UI_GOOD, PORT_UI_SQUEEZE, room, portUiGameFormat("Earned %s", shown));
    } else if (secret) {
        portUiText(tx, y - 21.0f, 0.5f, PORT_UI_GREY, PORT_UI_SQUEEZE, room, portTrGame("A secret"));
    } else {
        int goal = 0;
        const int have = portAchievementProgress(i, &goal);
        if (goal > 0) {
            char n[32];
            const f32 fill = have >= goal ? 1.0f : (f32)(have < 0 ? 0 : have) / (f32)goal;
            snprintf(n, sizeof(n), "%d/%d", have < goal ? have : goal, goal);
            portUiBar(tx, y - 24.0f, room - 56.0f, fill, BAR, 0, 1.0f);
            portUiText(px + PAGE_W, y - 19.0f, 0.5f, INK, PORT_UI_RIGHT, 52.0f, n);
        } else {
            portUiText(tx, y - 21.0f, 0.5f, PORT_UI_DIM, PORT_UI_SQUEEZE, room, portTrGame("Not yet"));
        }
    }
    if (picked) {
        portUiCursor(px - 8.0f, y - 14.0f);
    }
}

static void plaquesDisp(f32 bx, f32 by) {
    const f32 lx = bx + kPageX[0], rx = bx + kPageX[1];
    char n[32];
    int k;
    /* the left page: the total and the groups */
    portUiText(lx, by - 8.0f, 0.75f, HEAD, PORT_UI_SQUEEZE, PAGE_W - 64.0f, portTrGame("Plaques"));
    snprintf(n, sizeof(n), "%d/%d", sEarned, sShown);
    portUiText(lx + PAGE_W, by - 10.0f, 0.62f, sEarned >= sShown ? PORT_UI_GOOD : INK, PORT_UI_RIGHT, 64.0f, n);
    portUiBar(lx, by - 34.0f, PAGE_W, sShown > 0 ? (f32)sEarned / (f32)sShown : 0.0f, BAR, 0, 1.0f);
    for (k = 0; k < sGroupCount; k++) {
        const int g = sGroups[k];
        const f32 y = by - GROUP_TOP - (f32)k * GROUP_H;
        const int picked = k == sGroupPick;
        int e = 0, all;
        if (g == G_NEAR) {
            snprintf(n, sizeof(n), "%d", sNearCount);
            all = -1;
        } else {
            all = sGroupAll[k];
            e = sGroupEarned[k];
            snprintf(n, sizeof(n), "%d/%d", e, all);
        }
        if (picked) {
            joinBand(lx, by, y, 22.0f, sFocus != 0);
        }
        portUiText(lx + 14.0f, y, 0.55f, picked ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE, PAGE_W - 70.0f, groupName(g));
        portUiText(lx + PAGE_W, y, 0.52f, all > 0 && e >= all ? PORT_UI_GOOD : INK, PORT_UI_RIGHT, 56.0f, n);
        if (picked && sFocus == 0) {
            portUiCursor(lx - 4.0f, y - 7.0f);
        }
    }
    /* the right page: the group's plaques, a page of them */
    {
        const int page = sItemPick / PLAQUE_ROWS, pages = (sItemCount + PLAQUE_ROWS - 1) / PLAQUE_ROWS;
        portUiText(rx, by - 8.0f, 0.62f, HEAD, PORT_UI_SQUEEZE, PAGE_W - 50.0f, groupName(sGroups[sGroupPick]));
        if (pages > 1) {
            snprintf(n, sizeof(n), "%d/%d", page + 1, pages);
            portUiText(rx + PAGE_W, by - 10.0f, 0.5f, INK, PORT_UI_RIGHT, 48.0f, n);
        }
        if (sItemCount == 0) {
            portUiText(rx + PAGE_W / 2.0f, by - 100.0f, 0.58f, INK, PORT_UI_CENTRE, PAGE_W,
                       portTrGame("Nothing close yet. Let's go explore!"));
        }
        for (k = 0; k < PLAQUE_ROWS && page * PLAQUE_ROWS + k < sItemCount; k++) {
            const int at = page * PLAQUE_ROWS + k;
            plaqueRow(sItems[at], rx, by - PLAQUE_TOP - (f32)k * PLAQUE_H, sFocus == 1 && at == sItemPick);
        }
    }
}

/* --- Numbers: Goombella's notes, then the chapter cards --- */

#define NOTES 7
static char sNotes[NOTES][220];
static int sNoteCount;
static int sCards[12], sCardCount;

static void enemyName(int kind, char* out, size_t size) {
    const TattleEntry* t = battleGetUnitMonosiriPtr(kind);
    const char* s = t != NULL && t->enemyTag != NULL ? msgSearch(t->enemyTag) : NULL;
    size_t n = 0;
    out[0] = '\0';
    while (s != NULL && *s != '\0' && n + 1 < size) {
        if (*s == '<') { /* (the message's tags out) */
            const char* e = strchr(s, '>');
            if (e != NULL) {
                s = e + 1;
                continue;
            }
        }
        out[n++] = *s == '\n' ? ' ' : *s;
        s++;
    }
    out[n] = '\0';
}

static void note(const char* gameText) {
    if (sNoteCount < NOTES) {
        snprintf(sNotes[sNoteCount++], sizeof(sNotes[0]), "%s", gameText);
    }
}

static void numbersBuild(void) {
    const PortStats* s = portStatsFile() != NULL ? portStatsFile() : portStatsTotals();
    sNoteCount = 0;
    sCardCount = portScrapbookCards(sCards, 12);
    if (s == NULL) {
        return;
    }
    {
        const long long sec = s->v[PORT_STAT_PLAY_FRAMES] / 60;
        if (sec >= 60) {
            char t[24];
            snprintf(t, sizeof(t), "%lld:%02lld", sec / 3600, sec / 60 % 60);
            note(portUiGameFormat("We've been at this for %s. Time flies when you're stomping!", t));
        }
    }
    if (portLabOn("playbill")) {
        /* the Playbill's tickets (the device's) beside the plaques (each file's): said so, once */
        note(portUiGameFormat("%d tickets to spend, %d earned in all; the Playbill is %d%% done. Tickets are this "
                              "device's, plaques each file's.",
                              portPlaybillTickets(), portPlaybillTicketsEarned(), portPlaybillPercent()));
    }
    {
        const long long m = s->v[PORT_STAT_DISTANCE] / 100;
        if (m >= 1000) {
            note(portUiGameFormat("%d.%d km on foot. That's a lot of paper soles!", (int)(m / 1000), (int)(m % 1000 / 100)));
        } else if (m > 0) {
            note(portUiGameFormat("%d metres on foot so far. Let's stretch those legs!", (int)m));
        }
    }
    if (s->v[PORT_STAT_BATTLES_WON] > 0) {
        note(portUiGameFormat("%d battles won, %d run away from. I won't tell anyone!", (int)s->v[PORT_STAT_BATTLES_WON],
                              (int)s->v[PORT_STAT_BATTLES_FLED]));
    }
    if (s->v[PORT_STAT_BEST_HIT] > 0) {
        note(portUiGameFormat("Your hardest hit: %d damage. Ouch... for them!", (int)s->v[PORT_STAT_BEST_HIT]));
    }
    {
        int i, top = 0;
        for (i = 1; i < PORT_STATS_KINDS; i++) {
            if (s->enemies[i] > s->enemies[top]) {
                top = i;
            }
        }
        if (top > 0) {
            char name[64];
            enemyName(top, name, sizeof(name));
            if (name[0] != '\0') {
                note(portUiGameFormat("Your most-stomped foe: %s, %d times. Poor things!", name, (int)s->enemies[top]));
            }
        }
    }
    if (s->v[PORT_STAT_STYLISH] + s->v[PORT_STAT_SUPERGUARDS] > 0) {
        note(portUiGameFormat("%d Stylish moves and %d Superguards. The crowd loves you!", (int)s->v[PORT_STAT_STYLISH],
                              (int)s->v[PORT_STAT_SUPERGUARDS]));
    }
}

/* The two-page view: the left page lists all the records (first), Goombella's notes, then a chapter card each; the
 * right page shows the chosen one (the notes, the card) or says what the Records book is. A goes into the notes or the
 * card (the notes scroll there, up and down), or opens the Records book (a book of its own, in this one's place). */
static int sNumPick, sNumSide, sNumScroll, sNumTop, sNumMore;
#define NUM_TOP 34.0f
#define NUM_ROW_H 18.0f
#define NUM_VIEW 11
#define NUM_FOOT 236.0f /* the right page's notes end over this, from the book's top */

static int numCount(void) {
    return 2 + sCardCount;
}

/* the entries: the Records first (pinned: one press or tap away whatever the cards), Goombella's notes, the cards */
static int numRecords(int i) {
    return i == 0;
}

static int numNotes(int i) {
    return i == 1;
}

static void numClamp(void) {
    if (sNumPick >= numCount()) {
        sNumPick = numCount() - 1;
    }
    if (sNumPick < 0) {
        sNumPick = 0;
    }
    if (sNumPick < sNumTop) {
        sNumTop = sNumPick;
    } else if (sNumPick >= sNumTop + NUM_VIEW) {
        sNumTop = sNumPick - NUM_VIEW + 1;
    }
    if (sNumTop > numCount() - NUM_VIEW) {
        sNumTop = numCount() - NUM_VIEW;
    }
    if (sNumTop < 0) {
        sNumTop = 0;
    }
}

/* entry i's name: shown (game text), or for the tests' lines (English) */
static void numName(int i, int shown, char* out, size_t size) {
    if (numRecords(i)) {
        snprintf(out, size, "%s", shown ? portTrGame("All the records") : "Records");
    } else if (numNotes(i)) {
        snprintf(out, size, "%s", shown ? portTrGame("Goombella's notes") : "Goombella's notes");
    } else {
        const int c = sCards[i - 2];
        if (c <= 0) {
            snprintf(out, size, "%s", shown ? portTrGame("Prologue") : "Prologue");
        } else if (c >= 9) {
            snprintf(out, size, "%s", shown ? portTrGame("Mario's adventure in numbers") : "The whole adventure");
        } else if (shown) {
            snprintf(out, size, "%s", portUiGameFormat("Chapter %d", c));
        } else {
            snprintf(out, size, "Chapter %d", c);
        }
    }
}

/* the left page's entry under the pointer's gy, or -1 */
static int numRowAt(f32 gy);

/* name and want alike, any case, '_' for a space */
static int sameName(const char* name, const char* want) {
    int k;
    for (k = 0; name[k] != '\0' && want[k] != '\0'; k++) {
        const char a = name[k] >= 'A' && name[k] <= 'Z' ? (char)(name[k] + 32) : name[k];
        const char b = want[k] == '_' ? ' ' : want[k] >= 'A' && want[k] <= 'Z' ? (char)(want[k] + 32) : want[k];
        if (a != b) {
            return 0;
        }
    }
    return name[k] == '\0' && want[k] == '\0';
}

int portProgressNumRowAt(const char* want, float* gx, float* gy) {
    char e[96];
    int i = -1, k;
    if (!sOpen || sDeep || sTab != TAB_NUMBERS || want == NULL) {
        return 0;
    }
    for (k = 0; k < numCount() && i < 0; k++) {
        numName(k, 0, e, sizeof(e));
        if (sameName(e, want)) {
            i = k;
        }
    }
    if (i < 0 && sameName("last", want)) {
        i = numCount() - 1;
    }
    if (i < 0) {
        return 0;
    }
    if (i < sNumTop || i >= sNumTop + NUM_VIEW) {
        return 0;
    }
    *gx = BOOK_DX + kPageX[0] + 14.0f + PAGE_W * 0.3f;
    *gy = BOOK_DY - (NUM_TOP + (f32)(i - sNumTop) * NUM_ROW_H) + 6.0f - NUM_ROW_H * 0.5f;
    return numRowAt(*gy) == i;
}

static int numRowAt(f32 gy) {
    int k;
    for (k = 0; k < NUM_VIEW && sNumTop + k < numCount(); k++) {
        const f32 top = BOOK_DY - (NUM_TOP + (f32)k * NUM_ROW_H) + 6.0f;
        if (gy <= top && gy > top - NUM_ROW_H) {
            return sNumTop + k;
        }
    }
    return -1;
}

static void deepOpen(WindowWork* wp) {
    sDeep = 1;
    sNumSide = 0;
    portStatsJournalOpen(wp);
    psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
    printf("[progress] numbers: the Records book\n");
    fflush(stdout);
}

static int numbersMain(WindowWork* wp) {
    const int was = sNumPick, wasScroll = sNumScroll;
    int press = 0, backHow = -1;
    f32 gx, gy;
    const int pt = portMenuPoint(&gx, &gy);
    char e[96];
    numClamp();
    if (pt == 1 && gx > portUiBookArrowsX(BOOK_DX, BOOK_DY) - 15.0f) {
        wp->buttonRep |= gy > BOOK_DY - 120.0f ? PAD_TRIGGER_L : PAD_TRIGGER_R; /* (the page arrows: L and R) */
    } else if (sNumSide) {
        if (pt == 1 && onLeftPage(gx, gy)) {
            const int at = numRowAt(gy);
            backHow = 1;
            if (at >= 0) {
                sNumPick = at; /* (onto the entry it touched) */
            }
        }
    } else if ((pt == 1 || pt == 2) && onLeftPage(gx, gy)) {
        const int at = numRowAt(gy);
        if (at >= 0) {
            if (pt == 1 && at == sNumPick) {
                press = 1; /* (a click on the chosen entry, a second tap: in) */
            }
            sNumPick = at; /* (a hover, a first tap: shown on the right page) */
        }
    } else if (pt == 1 && onRightPage(gx, gy)) {
        press = 1; /* (a click or tap on the right page: into it, as A) */
    }
    if (sNumSide && backHow < 0) {
        if (wp->buttonTrg & PAD_BUTTON_B) {
            backHow = 0;
        } else if (numNotes(sNumPick) && (wp->dirRep & DEMO_STICK_DOWN)) {
            if (sNumMore && sNumScroll + 1 < sNoteCount) {
                sNumScroll++; /* (the notes scroll within the right page) */
            }
        } else if (numNotes(sNumPick) && (wp->dirRep & DEMO_STICK_UP)) {
            if (sNumScroll > 0) {
                sNumScroll--;
            }
        }
    } else if (!sNumSide) {
        if (wp->dirRep & DEMO_STICK_DOWN) {
            sNumPick = (sNumPick + 1) % numCount();
        } else if (wp->dirRep & DEMO_STICK_UP) {
            sNumPick = (sNumPick + numCount() - 1) % numCount();
        } else if ((wp->dirRep & DEMO_STICK_RIGHT) || (wp->buttonTrg & PAD_BUTTON_A)) {
            press = 1;
        }
    }
    /* L and R turn the pages: the entry before or after (in the right page too), round from the last to the first
       and back, as the stick goes */
    if (wp->buttonRep & PAD_TRIGGER_R) {
        sNumPick = (sNumPick + 1) % numCount();
    } else if (wp->buttonRep & PAD_TRIGGER_L) {
        sNumPick = (sNumPick + numCount() - 1) % numCount();
    }
    if (backHow >= 0) {
        sNumSide = 0;
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
        bookBack(backHow);
    } else if (sNumSide && numRecords(sNumPick)) {
        sNumSide = 0; /* (turned onto the Records: a book of its own, A opens it) */
    }
    if (press && sNumPick == was && !sNumSide) {
        if (numRecords(sNumPick)) {
            deepOpen(wp);
            return 0;
        }
        sNumSide = 1;
        sNumScroll = 0;
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
        numName(sNumPick, 0, e, sizeof(e));
        {
            char full[120];
            snprintf(full, sizeof(full), "Numbers/%s", e);
            bookEntered(full);
        }
    }
    if (sNumPick != was) {
        sNumScroll = 0;
        psndSFXOn(SFX_NAME_WORD(0x20035));
    } else if (sNumScroll != wasScroll) {
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_MOVE));
    }
    numClamp();
    if (!sNumSide) {
        char full[120];
        numName(sNumPick, 0, e, sizeof(e));
        snprintf(full, sizeof(full), "Numbers/%s", e);
        bookPreview(full, numNotes(sNumPick) ? sNoteCount : 0);
    }
    if (sNumSide) {
        help2(wp, portTrGame("I took notes! Professor Frankly would be proud."),
              numNotes(sNumPick) ? "Up and down: scroll. {B}: back." : "{L}{R}: turn the page. {B}: back.");
    } else if (numRecords(sNumPick)) {
        help2(wp, portTrGame("What you've done: on this file, and on every file."),
              "{X}{Y}: change the tab. {L}{R}: turn the page. {A}: all the records.");
    } else {
        help2(wp, portTrGame("I took notes! Professor Frankly would be proud."), "{X}{Y}: change the tab. {A}: look closer.");
    }
    return 0;
}

/* the left page: the entries, the chosen one blue (the hand on it while it is the list's) */
static void numbersListDisp(f32 lx, f32 by) {
    char name[96];
    int k;
    portUiText(lx, by - 8.0f, 0.68f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("Numbers"));
    for (k = 0; k < NUM_VIEW && sNumTop + k < numCount(); k++) {
        const int i = sNumTop + k;
        const f32 y = by - NUM_TOP - (f32)k * NUM_ROW_H;
        numName(i, 1, name, sizeof(name));
        if (i == sNumPick) {
            joinBand(lx, by, y, 20.0f, sNumSide);
        }
        portUiText(lx + 14.0f, y, 0.54f, i == sNumPick ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE, PAGE_W - 14.0f, name);
        if (i == sNumPick && !sNumSide) {
            portUiCursor(lx - 4.0f, y - 7.0f);
        }
    }
    if (sNumTop > 0) {
        portUiText(lx + PAGE_W, by - 10.0f, 0.5f, PORT_UI_DIM, PORT_UI_RIGHT, 30.0f, "...");
    }
    if (sNumTop + NUM_VIEW < numCount()) {
        portUiText(lx + PAGE_W, by - NUM_TOP - (f32)NUM_VIEW * NUM_ROW_H, 0.5f, PORT_UI_DIM, PORT_UI_RIGHT, 30.0f, "...");
    }
    if (sCardCount == 0) {
        portUiText(lx, by - NUM_TOP - 2.0f * NUM_ROW_H - 16.0f, 0.5f, PORT_UI_DIM, PORT_UI_LEFT, PAGE_W,
                   portLabOn("adventure_numbers") ? portTrGame("Each chapter's numbers land here as you finish it.")
                                                  : portTrGame("Chapter cards come with Adventure in numbers: Settings, Journal, Progress."));
    }
}

/* the right page: the chosen entry's content */
static void numbersRightDisp(f32 rx, f32 by) {
    if (numNotes(sNumPick)) {
        f32 y = by - 30.0f;
        int k;
        portUiText(rx, by - 8.0f, 0.68f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("Goombella's notes"));
        sNumMore = 0;
        if (sNoteCount == 0) {
            portUiText(rx, y, 0.55f, INK, PORT_UI_LEFT, PAGE_W, portTrGame("Nothing to note yet. Let's go make some history!"));
        }
        if (sNumScroll > 0) {
            portUiText(rx + PAGE_W, by - 10.0f, 0.5f, PORT_UI_DIM, PORT_UI_RIGHT, 30.0f, "...");
        }
        for (k = sNumScroll; k < sNoteCount; k++) {
            const int lines = portUiTextLines(0.5f, PAGE_W - 10.0f, sNotes[k]);
            if (y - (f32)lines * 12.0f < by - NUM_FOOT) {
                sNumMore = 1; /* (no room left: the rest one scroll down) */
                portUiText(rx + PAGE_W, by - NUM_FOOT + 4.0f, 0.5f, PORT_UI_DIM, PORT_UI_RIGHT, 30.0f, "...");
                break;
            }
            portUiText(rx + 2.0f, y, 0.5f, INK, PORT_UI_LEFT, PAGE_W - 10.0f, sNotes[k]);
            if (k == sNumScroll && sNumSide) {
                portUiCursor(rx - 14.0f, y - 7.0f);
            }
            y -= (f32)lines * 12.0f + 7.0f;
        }
        return;
    }
    if (numRecords(sNumPick)) {
        winIconInit();
        winIconSet(itemDataTable[ITEM_CHAMPS_BELT].icon_id, (Vec){rx + 12.0f, by - 20.0f, 0.0f}, (Vec){0.55f, 0.55f, 1.0f},
                   (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        portUiText(rx + 30.0f, by - 10.0f, 0.6f, HEAD, PORT_UI_SQUEEZE, PAGE_W - 30.0f, portTrGame("All the records"));
        portUiText(rx, by - 42.0f, 0.52f, INK, PORT_UI_LEFT, PAGE_W,
                   portTrGame("What you've done: on this file, and on every file."));
        portUiText(rx, by - 110.0f, 0.56f, PORT_UI_BLUE, PORT_UI_SQUEEZE, PAGE_W, portTrGame("{A} All the records"));
        return;
    }
    portScrapbookCardDisp(sCards[sNumPick - 2], rx, by - 24.0f, PAGE_W);
    if (sNumSide) {
        portUiCursor(rx - 14.0f, by - 40.0f);
    }
}

/* --- This week --- */

#define WEEK_ROWS 12
static PortPauseRow sWeek[WEEK_ROWS];
static int sWeekCount, sWeekPick, sArmed = -1;
static char sDetail[10][PORT_PAUSE_LINE];
static int sDetailCount, sDetailOf = -2, sDetailAge;

static int weekPickable(int r) {
    return r >= 0 && r < sWeekCount && !(sWeek[r].flags & PORT_PAUSE_ROW_HEADING);
}

static void weekBuild(void) {
    sWeekCount = tabShown(TAB_WEEK) ? portThisWeekRows(sWeek, WEEK_ROWS) : 0;
    if (!weekPickable(sWeekPick)) {
        int r;
        for (r = 0; r < sWeekCount && !weekPickable(r); r++) {
        }
        sWeekPick = r < sWeekCount ? r : 0;
    }
    sDetailOf = -2;
}

#define WEEK_HEAD_H 17.0f
#define WEEK_ROW_H 32.0f

static f32 weekRowY(int r) {
    f32 y = 26.0f;
    int k;
    for (k = 0; k < r; k++) {
        y += (sWeek[k].flags & PORT_PAUSE_ROW_HEADING) ? WEEK_HEAD_H : WEEK_ROW_H;
    }
    return y;
}

static int weekMain(WindowWork* wp) {
    const int was = sWeekPick;
    f32 gx, gy;
    const int pt = portMenuPoint(&gx, &gy);
    if ((pt == 1 || pt == 2) && gx > BOOK_DX && gx < BOOK_DX + kPageX[0] + PAGE_W + 10.0f) {
        int r;
        for (r = 0; r < sWeekCount; r++) {
            const f32 top = BOOK_DY - weekRowY(r) + 6.0f;
            if (weekPickable(r) && gy <= top && gy > top - WEEK_ROW_H) {
                if (pt == 1 && r == sWeekPick) {
                    wp->buttonTrg |= PAD_BUTTON_A;
                }
                sWeekPick = r;
            }
        }
    }
    if (wp->dirRep & DEMO_STICK_DOWN) {
        int r = sWeekPick + 1;
        while (r < sWeekCount && !weekPickable(r)) {
            r++;
        }
        if (r < sWeekCount) {
            sWeekPick = r;
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        int r = sWeekPick - 1;
        while (r >= 0 && !weekPickable(r)) {
            r--;
        }
        if (r >= 0) {
            sWeekPick = r;
        }
    }
    if (sWeekPick != was) {
        sArmed = -1;
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_MOVE));
    }
    if ((wp->buttonTrg & PAD_BUTTON_A) && weekPickable(sWeekPick)) {
        const PortPauseRow* r = &sWeek[sWeekPick];
        if (r->flags & PORT_PAUSE_ROW_DIM) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
            snprintf(sSaid, sizeof(sSaid), "%s", r->note != NULL ? portTrGame(r->note) : "");
            sSaidFrames = 240;
        } else if (sArmed != r->id) {
            sArmed = r->id; /* (a start: A again, as the Modes form's confirm) */
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
        } else {
            const char* said = portThisWeekAct(r->id);
            sArmed = -1;
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
            snprintf(sSaid, sizeof(sSaid), "%s", said != NULL ? portTrGame(said) : "");
            sSaidFrames = 300;
            weekBuild();
        }
    }
    if (weekPickable(sWeekPick) && (sDetailOf != sWeek[sWeekPick].id || ++sDetailAge >= 60)) {
        sDetailAge = 0; /* (again now and then: the boards come in while it's open) */
        sDetailOf = sWeek[sWeekPick].id;
        sDetailCount = portThisWeekDetail(sDetailOf, sDetail, 10);
    }
    if (weekPickable(sWeekPick)) {
        /* (the right page follows the hand: the chosen one's details and boards) */
        char e[120];
        snprintf(e, sizeof(e), "This week/%s", sWeek[sWeekPick].label != NULL ? sWeek[sWeekPick].label : "");
        bookPreview(e, sDetailCount);
    }
    if (sSaidFrames > 0 && sSaid[0] != '\0') {
        help(wp, sSaid);
    } else if (sArmed >= 0) {
        help2(wp, portTrGame("Ready? It begins once the menu is closed."), "{A}: yes, let's go! {B}: back.");
    } else if (sWeekCount == 0) {
        help(wp, portTrGame("This week's challenges come with Show This week: Settings, Modes, Shown."));
    } else {
        const char *why = NULL, *goal = NULL;
        const int next = portLabOn("playbill") ? portPlaybillNext(&why, &goal) : -1;
        if (next >= 0 && why != NULL) {
            /* (the Playbill's nudge: what to play next, and why) */
            char name[64];
            snprintf(name, sizeof(name), "%s", portTrGame(portPlaybillModeName(next)));
            help2(wp, portUiGameFormat("Next up: %s. %s", name, portTrGame(why)), "{X}{Y}: change the tab. {A}: play.");
        } else {
            help2(wp, portTrGame("Same challenge for everyone today. Let's show 'em!"),
                  "{X}{Y}: change the tab. {A}: play.");
        }
    }
    return 0;
}

static void weekDisp(f32 bx, f32 by) {
    const f32 lx = bx + kPageX[0], rx = bx + kPageX[1];
    int r, best = 0;
    const int streak = portThisWeekStreak(&best);
    portUiText(lx, by - 8.0f, 0.68f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("This week"));
    for (r = 0; r < sWeekCount; r++) {
        const PortPauseRow* w = &sWeek[r];
        const f32 y = by - weekRowY(r);
        if (w->flags & PORT_PAUSE_ROW_HEADING) {
            portUiText(lx, y, 0.5f, PORT_UI_HEAD, PORT_UI_SQUEEZE, PAGE_W, w->text);
            continue;
        }
        {
            const int dim = (w->flags & PORT_PAUSE_ROW_DIM) != 0;
            const int picked = r == sWeekPick;
            if (picked) {
                joinBand(lx, by, y, 32.0f, 0);
            }
            portUiText(lx + 14.0f, y, 0.56f, dim ? PORT_UI_GREY : picked ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE,
                       PAGE_W - 14.0f, portTrGame(w->label != NULL ? w->label : ""));
            portUiText(lx + 14.0f, y - 14.0f, 0.5f, PORT_UI_DIM, PORT_UI_SQUEEZE, PAGE_W - 14.0f,
                       w->value[0] != '\0' ? w->value : (w->valueTr != NULL ? portTrGame(w->valueTr) : ""));
            if (picked) {
                portUiCursor(lx - 4.0f, y - 7.0f);
            }
        }
    }
    if (sWeekCount == 0) {
        portUiText(lx + PAGE_W / 2.0f, by - 100.0f, 0.55f, INK, PORT_UI_CENTRE, PAGE_W,
                   portTrGame("This week's challenges come with Show This week: Settings, Modes, Shown."));
    }
    /* the right page: the streak, then the chosen one */
    {
        f32 y = by - 8.0f;
        int k;
        winIconInit();
        winIconSet(itemDataTable[ITEM_SHINE_SPRITE].icon_id, (Vec){rx + 10.0f, y - 10.0f, 0.0f}, (Vec){0.45f, 0.45f, 1.0f},
                   (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        portUiText(rx + 26.0f, y, 0.58f, streak > 0 ? PORT_UI_GOOD : INK, PORT_UI_SQUEEZE, PAGE_W - 26.0f,
                   streak > 0 ? portUiGameFormat("A %d-day streak!", streak) : portTrGame("No streak yet"));
        y -= 18.0f;
        portUiText(rx + 26.0f, y, 0.48f, PORT_UI_DIM, PORT_UI_SQUEEZE, PAGE_W - 26.0f,
                   portUiGameFormat("Best: %d. One day off a week is fine.", best));
        y -= 22.0f;
        if (portLabOn("playbill")) {
            /* this week's bill (port/include/port/playbill.h): its three modes, each ticked once played */
            int modes[PB_WEEK_ACTS], played[PB_WEEK_ACTS];
            portPlaybillWeek(modes, played);
            portUiText(rx, y, 0.54f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("This week's bill"));
            y -= 17.0f;
            for (k = 0; k < PB_WEEK_ACTS; k++) {
                if (modes[k] < 0) {
                    continue;
                }
                portUiText(rx + 6.0f, y, 0.5f, played[k] ? PORT_UI_GOOD : INK, PORT_UI_SQUEEZE, PAGE_W - 70.0f,
                           portTrGame(portPlaybillModeName(modes[k])));
                if (played[k]) {
                    portUiText(rx + PAGE_W, y, 0.48f, PORT_UI_GOOD, PORT_UI_RIGHT, 64.0f, portTrGame("Played"));
                }
                y -= 14.0f;
            }
            portUiText(rx + 6.0f, y, 0.46f, PORT_UI_DIM, PORT_UI_SQUEEZE, PAGE_W - 6.0f,
                       portUiGameFormat("+%d tickets each, +%d for all three", portPlaybillWeekBonus(),
                                        portPlaybillWeekFullHouse()));
            y -= 22.0f;
        }
        for (k = 0; k < sDetailCount && y > by - 236.0f; k++) {
            portUiText(rx, y, k == 0 ? 0.56f : 0.5f, k == 0 ? HEAD : INK, PORT_UI_SQUEEZE, PAGE_W, sDetail[k]);
            y -= k == 0 ? 20.0f : 16.0f;
        }
    }
}

/* --- Recap: "Previously on..." shown again, and its switch (Settings' "Story recap": the same keys) --- */

#define RECAP_TOP 40.0f
#define RECAP_ROW_H 36.0f
static int sRecapRow; /* 0 Show the recap, 1 Story recap */

/* 0 stay, -2 the menu closes (the recap opens over the field) */
static int recapMain(WindowWork* wp) {
    const int was = sRecapRow, can = portStoryRecapJournalEntry();
    int press = 0, dir = 0, r;
    f32 gx, gy;
    const int pt = portMenuPoint(&gx, &gy);
    if ((pt == 1 || pt == 2) && gx > BOOK_DX && gx < BOOK_DX + kPageX[0] + PAGE_W + 10.0f) {
        for (r = 0; r < 2; r++) {
            const f32 top = BOOK_DY - (RECAP_TOP + (f32)r * RECAP_ROW_H) + 8.0f;
            if (gy <= top && gy > top - RECAP_ROW_H) {
                if (pt == 1 && r == sRecapRow) {
                    press = 1;
                }
                sRecapRow = r;
            }
        }
    }
    if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        sRecapRow = sRecapRow == 0 ? 1 : 0;
    } else if (wp->buttonTrg & PAD_BUTTON_A) {
        press = 1;
    } else if (sRecapRow == 1 && (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT))) {
        dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
    }
    if (sRecapRow != was) {
        psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_MOVE));
    }
    bookPreview(sRecapRow == 0 ? "Recap/Show the recap" : "Recap/Story recap", 0);
    if (press && sRecapRow == 0) {
        if (!can) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
            printf("[s3] journal: progress: Recap not available\n");
            fflush(stdout);
        } else {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
            portStoryRecapAsk(); /* (over the field, once the Start menu has closed) */
            printf("[s3] journal: progress: Recap asked\n");
            fflush(stdout);
            return -2;
        }
    } else if ((press || dir != 0) && sRecapRow == 1) {
        if (portReplayActive()) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_CANT));
        } else {
            portJournalRecapStep(press ? 1 : dir);
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_OK));
        }
    }
    if (sRecapRow == 0) {
        help2(wp, portTrGame(can ? "The story so far, told again. It opens once the menu is closed." : "Not available now."),
              "{X}{Y}: change the tab. {A}: look closer.");
    } else {
        help2(wp, portTrGame(portReplayActive()
                                 ? "Not in a replay."
                                 : "A short recap of the story so far opens as you load a save that sat unplayed this long."),
              "Left and right, or {A}: change it.");
    }
    return 0;
}

static void recapDisp(f32 bx, f32 by) {
    const f32 lx = bx + kPageX[0], rx = bx + kPageX[1];
    const int can = portStoryRecapJournalEntry(), locked = portReplayActive();
    int r;
    portUiText(lx, by - 8.0f, 0.68f, HEAD, PORT_UI_SQUEEZE, PAGE_W, portTrGame("Recap"));
    for (r = 0; r < 2; r++) {
        const f32 y = by - (RECAP_TOP + (f32)r * RECAP_ROW_H);
        const int grey = r == 0 ? !can : locked, picked = r == sRecapRow;
        if (picked) {
            joinBand(lx, by, y, 34.0f, 0);
        }
        portUiText(lx + 14.0f, y, 0.58f, grey ? PORT_UI_GREY : picked ? PORT_UI_BLUE : INK, PORT_UI_SQUEEZE,
                   PAGE_W - 14.0f, portTrGame(r == 0 ? "Show the recap" : "Story recap"));
        if (r == 1) {
            const int v = portJournalRecapChoice();
            portUiText(lx + 14.0f, y - 15.0f, 0.52f, grey ? PORT_UI_GREY : v > 0 ? PORT_UI_GOOD : PORT_UI_DIM,
                       PORT_UI_SQUEEZE, PAGE_W - 14.0f, portTrGame(portJournalRecapChoiceName(v)));
        } else if (grey) {
            portUiText(lx + 14.0f, y - 15.0f, 0.5f, PORT_UI_GREY, PORT_UI_SQUEEZE, PAGE_W - 14.0f,
                       portTrGame("Not available now."));
        }
        if (picked) {
            portUiCursor(lx - 4.0f, y - 7.0f);
        }
    }
    /* the right page: what it is */
    winIconInit();
    winIconSet(ICON_1A3, (Vec){rx + 12.0f, by - 20.0f, 0.0f}, (Vec){0.5f, 0.5f, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    portUiText(rx + 30.0f, by - 10.0f, 0.6f, HEAD, PORT_UI_SQUEEZE, PAGE_W - 30.0f, portTrGame("Previously on..."));
    {
        const int lines = portUiText(rx, by - 42.0f, 0.52f, INK, PORT_UI_LEFT, PAGE_W,
                                     portTrGame("The story so far, told again. It opens once the menu is closed."));
        portUiText(rx, by - 42.0f - (f32)lines * 13.0f - 12.0f, 0.5f, PORT_UI_DIM, PORT_UI_LEFT, PAGE_W,
                   portTrGame("A short recap of the story so far opens as you load a save that sat unplayed this long."));
    }
}

/* --- the tabs --- */

static int tabIcon(int t) {
    static const int kItem[TABS] = {ITEM_GOLD_STAR, ITEM_RAGGED_DIARY, ITEM_CHAMPS_BELT, ITEM_SHINE_SPRITE, ITEM_STRANGE_SACK,
                                    -1};
    return kItem[t] >= 0 ? (int)itemDataTable[kItem[t]].icon_id : (int)ICON_1A3; /* (the Recap: the hero's face) */
}

/* the tab's slot down the edge (the hidden ones left out) */
static int tabSlot(int t) {
    int k, n = 0;
    for (k = 0; k < t; k++) {
        n += tabShown(k);
    }
    return n;
}

static f32 tabTop(int t) {
    return BOOK_DY + TAB_TOP - (f32)tabSlot(t) * TAB_STEP;
}

/* the Album tab on screen (album_aurora.c's click target) */
int portProgressAlbumShown(void) {
    return sOpen && !sDeep && sTab == TAB_ALBUM;
}

int portProgressTabAt(const char* name, float* gx, float* gy) {
    int t;
    if (!sOpen || sDeep || name == NULL) {
        return 0;
    }
    for (t = 0; t < TABS; t++) {
        if (sameName(kTabName[t], name) && tabShown(t)) {
            *gx = BOOK_DX + TAB_X + TAB_W * 0.5f;
            *gy = tabTop(t) + 2.0f - TAB_STEP * 0.5f;
            return 1;
        }
    }
    return 0;
}

/* a click or tap on a tab (taken, so the page under it doesn't see it): the tab, or -1. The rows a finger's
   height at least: each tab's hit is its whole step down the edge, and wider than it is drawn */
static int tabTapped(void) {
    f32 gx, gy;
    int t;
    if (!portMenuTapPeek(&gx, &gy)) {
        return -1;
    }
    if (gx < BOOK_DX + TAB_X - 16.0f || gx > BOOK_DX + TAB_X + TAB_W + 6.0f) {
        return -1;
    }
    for (t = 0; t < TABS; t++) {
        const f32 top = tabTop(t) + 2.0f + (tabSlot(t) == 0 ? 12.0f : 0.0f); /* (the first: a little over the book) */
        if (tabShown(t) && gy <= top && gy > tabTop(t) + 2.0f - TAB_STEP) {
            portMenuTapTake();
            return t;
        }
    }
    return -1;
}

static void tabEnter(WindowWork* wp, int t) {
    sTab = t;
    sSaidFrames = 0;
    sArmed = -1;
    sLogged[0] = 0; /* (the new tab's right page logged again) */
    sNumSide = 0;
    if (t == TAB_SCRAP) {
        portScrapbookHubMode(1);
        portScrapbookJournalOpen(wp);
    } else if (t == TAB_PLAQUES) {
        plaquesBuild();
    } else if (t == TAB_NUMBERS) {
        numbersBuild();
    } else if (t == TAB_WEEK) {
        portThisWeekFetch();
        weekBuild();
    } else if (t == TAB_ALBUM) {
        portAlbumOpen();
    } else if (t == TAB_RECAP) {
        sRecapRow = 0;
        printf("[s3] journal: progress: Recap page\n");
    }
    printf("[progress] tab %s\n", kTabName[t]);
    fflush(stdout);
}

static void tabsDisp(WindowWork* wp, f32 bx, f32 by) {
    int t;
    for (t = 0; t < TABS; t++) {
        const f32 x = bx + TAB_X, top = tabTop(t) - BOOK_DY + by;
        const int on = t == sTab;
        if (!tabShown(t)) {
            continue;
        }
        portUiKey(on ? x - 6.0f : x, top, TAB_W, TAB_H, on, 0xFF);
        winIconInit();
        winIconSet(tabIcon(t), (Vec){(on ? x - 6.0f : x) + 17.0f, top - TAB_H / 2.0f, 0.0f}, (Vec){0.45f, 0.45f, 1.0f},
                   on ? (GXColor){0xFF, 0xFF, 0xFF, 0xFF} : (GXColor){0xB0, 0xB0, 0xB0, 0xFF});
        portUiText((on ? x - 6.0f : x) + 33.0f, top - 9.0f, 0.55f, on ? INK : PORT_UI_HEAD, PORT_UI_SQUEEZE,
                   TAB_W - 38.0f, portTrGame(kTabName[t]));
    }
    (void)wp;
}

/* the label (the Tattle Log's count's cut-out, under the tabs): the tab's name and its page */
static void labelDisp(WindowWork* wp, f32 bx, f32 by) {
    char n[32];
    int at = 0, of = 0;
    by -= labelDrop(); /* (five tabs: the label under the fifth) */
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 106.0f, 50.0f);
    portUiText(bx - 57.0f, by - 164.0f, 0.62f, 0x000000FFu, PORT_UI_CENTRE | PORT_UI_SQUEEZE, 92.0f,
               portTrGame(kTabName[sTab]));
    switch (sTab) {
    case TAB_PLAQUES:
        at = sItemPick / PLAQUE_ROWS + 1;
        of = (sItemCount + PLAQUE_ROWS - 1) / PLAQUE_ROWS;
        break;
    case TAB_SCRAP:
        portScrapbookSpread(&at, &of);
        break;
    case TAB_NUMBERS:
        at = sNumPick + 1;
        of = numCount();
        break;
    case TAB_ALBUM:
        portAlbumPage(&at, &of);
        break;
    default:
        break;
    }
    if (of > 0) {
        snprintf(n, sizeof(n), "%d/%d", at, of);
        portUiText(bx - 57.0f, by - 184.0f, 0.6f, 0x000000FFu, PORT_UI_CENTRE, 92.0f, n);
    }
}

/* the page arrows, as the Tattle Log's */
static void arrowsDisp(WindowWork* wp, f32 bx, f32 by, int back, int on) {
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    if (back) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (on) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
}

/* --- the entry --- */

void portProgressHubOpen(WindowWork* wp) {
    sOpen = 1;
    sDeep = 0;
    portScrapbookHubMode(1);
    if (!tabShown(sTab)) {
        sTab = firstTab();
    }
    plaquesBuild();
    numbersBuild();
    weekBuild();
    tabEnter(wp, sTab);
    printf("[progress] open: %d of %d plaques, %d notes, %d cards, %d this week rows\n", sEarned, sShown, sNoteCount,
           sCardCount, sWeekCount);
    if (portLabOn("playbill")) {
        printf("[progress] playbill: %d tickets, %d earned, %d%% done\n", portPlaybillTickets(),
               portPlaybillTicketsEarned(), portPlaybillPercent());
    }
    fflush(stdout);
}

static int closed(int r) {
    if (r == -1 || r == -2) {
        sOpen = 0;
        sDeep = 0;
        portScrapbookHubMode(0);
    }
    return r;
}

int portProgressHubMain(WindowWork* wp) {
    int t;
    if (!sOpen) {
        portProgressHubOpen(wp); /* (a save state loaded in here) */
    }
    if (sSaidFrames > 0) {
        sSaidFrames--;
    }
    if (sDeep) {
        /* the Records book: its own keys (X and Y its Wrapped and curtain call), B back to Numbers */
        f32 gx, gy;
        int r;
        if (portMenuPoint(&gx, &gy) == 1 && gx > portUiBookArrowsX(BOOK_DX, BOOK_DY) - 15.0f) {
            wp->buttonRep |= gy > BOOK_DY - 120.0f ? PAD_TRIGGER_L : PAD_TRIGGER_R;
        }
        r = portStatsJournalMain(wp);
        if (r == -1) {
            sDeep = 0;
            numbersBuild();
            return 0;
        }
        return closed(r);
    }
    if (wp->buttonTrg & PAD_BUTTON_START) {
        return closed(-2);
    }
    t = tabTapped();
    if (t < 0 && (wp->buttonTrg & (PAD_BUTTON_X | PAD_BUTTON_Y))) {
        const int step = (wp->buttonTrg & PAD_BUTTON_X) ? 1 : TABS - 1;
        t = sTab;
        do {
            t = (t + step) % TABS;
        } while (!tabShown(t));
    }
    if (t >= 0 && t != sTab) {
        psndSFXOn(SFX_NAME_WORD(0x20035)); /* (a page turned) */
        tabEnter(wp, t);
        wp->buttonTrg &= ~(PAD_BUTTON_A | PAD_BUTTON_B | PAD_BUTTON_X | PAD_BUTTON_Y);
    }
    switch (sTab) {
    case TAB_SCRAP:
        if (portLabOn("scrapbook")) {
            return closed(portScrapbookJournalMain(wp));
        }
        if (wp->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            return closed(-1);
        }
        help2(wp, portTrGame("Pictures of our big moments go here. Turn on the Scrapbook in Settings, Journal, Progress!"),
              "{X}{Y}: change the tab.");
        return 0;
    case TAB_PLAQUES:
        if ((wp->buttonTrg & PAD_BUTTON_B) && sFocus == 0) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            return closed(-1);
        }
        return plaquesMain(wp);
    case TAB_NUMBERS:
        if ((wp->buttonTrg & PAD_BUTTON_B) && !sNumSide) { /* (in the right page: B comes back to the list) */
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            return closed(-1);
        }
        return numbersMain(wp);
    case TAB_ALBUM: {
        const char* said = "";
        const char* keys = "";
        if (wp->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            return closed(-1);
        }
        portAlbumMain(wp, BOOK_DX, BOOK_DY, &said, &keys);
        help2(wp, said, keys);
        return 0;
    }
    case TAB_RECAP:
        if (wp->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            return closed(-1);
        }
        return closed(recapMain(wp));
    default:
        if (wp->buttonTrg & PAD_BUTTON_B) {
            psndSFXOn(SFX_NAME_WORD(PORT_UI_SFX_BACK));
            if (sArmed >= 0) {
                sArmed = -1;
                return 0;
            }
            return closed(-1);
        }
        return weekMain(wp);
    }
}

void portProgressHubDisp(WindowWork* wp, float x, float y) {
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const u32 seed = portRandState();
    if (sDeep) {
        portStatsJournalDisp(wp, x, y);
        portRandSetState(seed);
        return;
    }
    if (sTab == TAB_SCRAP && portLabOn("scrapbook")) {
        portScrapbookJournalDisp(wp, x, y); /* (its book, its leaves, its arrows) */
    } else {
        winBookGX(wp, 1, bx, by);
        switch (sTab) {
        case TAB_PLAQUES: {
            const int pages = (sItemCount + PLAQUE_ROWS - 1) / PLAQUE_ROWS, page = sItemPick / PLAQUE_ROWS;
            plaquesDisp(bx, by);
            arrowsDisp(wp, bx, by, page > 0, page < pages - 1);
            break;
        }
        case TAB_NUMBERS:
            numClamp();
            numbersListDisp(bx + kPageX[0], by);
            numbersRightDisp(bx + kPageX[1], by);
            arrowsDisp(wp, bx, by, 1, 1); /* (L and R go round: both always turn) */
            break;
        case TAB_WEEK:
            weekDisp(bx, by);
            break;
        case TAB_ALBUM: {
            int at = 0, of = 0;
            portAlbumDisp(wp, bx, by);
            portAlbumPage(&at, &of);
            arrowsDisp(wp, bx, by, of > 1, of > 1); /* (L and R go round) */
            break;
        }
        case TAB_RECAP:
            recapDisp(bx, by);
            break;
        default:
            portUiText(bx + kPageX[0] + PAGE_W / 2.0f, by - 100.0f, 0.6f, INK, PORT_UI_CENTRE, PAGE_W,
                       portTrGame("The story's big moments go here."));
            break;
        }
    }
    tabsDisp(wp, bx, by);
    labelDisp(wp, bx, by);
    portRandSetState(seed);
}

void portProgressHubButton(WindowWork* wp, float x, float y, int selected) {
    portScrapbookJournalButton(wp, x, y, selected); /* (pause_settings_aurora.c names it and gives it the Diamond Star) */
}

const char* portProgressHubMsg(const char* tag) {
    static char sOut[480];
    {
        /* the Notes book's help (journal_notes_aurora.c), whether this book is on or not: msgdrv.c asks here */
        const char* notes = portJournalNotesMsg(tag);
        if (notes != NULL) {
            return notes;
        }
    }
    if (strcmp(tag, "pc_menu_scrapbook") == 0) {
        portPauseWrap(portTrGame("Plaques, pictures, numbers, this week's challenges and the story so far, all in one "
                                 "book."),
                      sOut, sizeof(sOut));
        return sOut;
    }
    if (strncmp(tag, "pc_menu_progress_", 17) == 0) {
        portPauseWrap(sHelp, sOut, sizeof(sOut));
        return sOut;
    }
    return NULL;
}
