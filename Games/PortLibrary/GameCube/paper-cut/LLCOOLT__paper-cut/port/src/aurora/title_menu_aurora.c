/* The title menu (port/include/port/title_menu.h, docs/TECHNICAL.md): once
 * "Press Start" is pressed, a dark band along the bottom with four buttons
 * in a row, painted as the Start menu's Settings tab's front page (the
 * Journal's entries) but smaller: Play, Modes, Online and Settings, with the
 * game's cursor hand and sounds, and under them the cursor's note and the A
 * and B prompts, so the logo and the whole cast stay in view (the copyright
 * goes down out of the picture meanwhile, as at the files). The stick, the
 * D-pad, the keyboard, the mouse and touch move
 * through them; A (a click on the cursor's, a second tap) chooses, B goes
 * back to "Press Start".
 *
 * - Play: on to the file select, as A did (seq_title.c's own curtain).
 * - Settings and Online: the logo goes up and out, and the Start menu's
 *   own code runs over the title (winRootMain and winRootDisp on the game's
 *   menu work, win.tpl loaded here), with only its Online and Settings tabs
 *   (win_root.c, scope PORT_TITLE_NO_FILE): the same book pages, the rows
 *   that work on a file greyed (pause_settings_aurora.c). Closing it brings
 *   the logo and the buttons back.
 * - Modes: the logo goes up and the Start menu's Settings tab opens over the
 *   title straight on its Modes hub, as Settings does, with every mode that
 *   needs no file of the player's (scope PORT_TITLE_TEMP_FILE): a temporary
 *   file is made in memory for it, as the $TTYD_MAP warps' (trace_pc.c): a
 *   new file's state, the story at its end, the partners along and the whole
 *   Tattle Log lent (the Tattle-card duels' decks). A mode's start there
 *   (its own "Start it in the field" answer, portTitleModesDefer) closes the
 *   menu and is kept: the curtain closes as for the files, and the temporary
 *   file goes to Rogueport's Westside (the hold room: the card players' table)
 *   with nothing of it shown or heard; the start is made there on its first
 *   free frame, and the mode's own map change gives the first picture. Over,
 *   left or lost, the mode comes back to the hold room (hidden again) or ends
 *   where it ends (a moment there, for its last word), and the game's own way
 *   to the title follows (a map change to "title"): the hub opens again on
 *   the page it was started from, with a refusal's words in its help box. B
 *   on the hub: back to the title's buttons. The Multiplayer page's party
 *   picks take the same temporary file in the room in view (its Start menu
 *   for the hub, a linked session's pick), and a session linked during a
 *   mode turns the hold room visible: a hidden room that can't end would be a
 *   black screen. Never saved: autosave and quick resume skip it, the Records
 *   don't count it, and its achievements are held as for the practice tools'.
 *
 * Lockstep: the menu is off in replays (Start goes straight to the file
 * select, as before), so a replay plays out as recorded; its own
 * draws keep the game's random numbers as they were (the font takes some a
 * letter) and read no clock but the frame count. */
#include "port/title_menu.h"
#include "port/font_ext.h" /* portTextLead */
#include "port/labs.h"
#include "port/menu_buttons.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/brothers.h"
#include "port/dojo.h"
#include "port/battlex.h"
#include "port/hook_list.h"
#include "port/menu_crawl.h"
#include "port/menu_tap.h"
#include "port/mod_host.h"
#include "port/modes.h"
#include "port/party.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/practice.h"
#include "port/raid.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/tr.h"
#include "port/versus.h"
#include "port/statesync.h"
#include "port/together.h"
#include "version.h"
#include "event.h"
#include "seq/seq_title.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "driver/fadedrv.h"
#include "driver/icondrv.h"
#include "driver/seqdrv.h"
#include "driver/swdrv.h"
#include "driver/windowdrv.h"
#include "evt/evt_story.h"
#include "icon_ids.h"
#include "port/button_markup.h"
#include "port/ui_kit.h"
#include "manager/filemgr.h"
#include "manager/fontmgr.h"
#include "mario/mario_party.h"
#include "mario/mariost.h"
#include "mario/mario_pouch.h"
#include "port/mode_leave.h"
#include "statuswindow.h"
#include "pmario_sound.h"
#include "system.h"
#include "win/win_main.h"
#include "data/item_data.h"
#include "wide_x.h"
#include <SDL3/SDL_stdinc.h>
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int portOnlinePeekInvite(char* out, size_t size); /* invite.cpp: an invite link's room code waiting */
BOOL psndENVOff_f_d(u32 flags, u32 fadetime, s32 unused); /* pmario_sound.c (no prototype in its header) */

#include "win/win_root.h"
#include "driver/mapdrv.h"

extern TitleWork* wp2; /* seq_title.c */

/* --- the buttons --- */

enum { B_PLAY, B_MODES, B_ONLINE, B_SETTINGS, BUTTONS };

/* Modes on the title (GitHub #47): straight into a mode and back to its list, the hold room never shown. 0 leaves
 * the button out of the row (the Multiplayer page's party picks still use the temporary file). */
#ifndef PORT_TITLE_MODES_BUTTON
#define PORT_TITLE_MODES_BUTTON 1
#endif

/* (and a Lab, off until it is switched on: port/include/port/labs.h) */
static int modesButton(void) {
    return PORT_TITLE_MODES_BUTTON && portLabOn("title_modes");
}

static int buttonShown(int i) {
    return i != B_MODES || modesButton();
}

/* the buttons shown, and a button's place among them */
static int buttonsShown(void) {
    return modesButton() ? BUTTONS : BUTTONS - 1;
}

static int buttonSlot(int i) {
    return !modesButton() && i > B_MODES ? i - 1 : i;
}

/* the next button shown along the row from i (dir -1 or +1, round at its ends) */
static int buttonNext(int i, int dir) {
    do {
        i = (i + BUTTONS + dir) % BUTTONS;
    } while (!buttonShown(i));
    return i;
}
static const char* const kLabel[BUTTONS] = {"Play", "Modes", "Multiplayer", "Settings"};
static const char* const kNote[BUTTONS] = {
    "Your save files: go on with one, or start a new adventure.",
    "Party games and battles, on a file of their own that is never saved.",
    "Play together on this screen or online: the adventure, party games, who plays whom, invites.",
    "Paper Cut's settings, in the game's own book.",
};

/* their pictures: the game's icons (icon_ids.h), one or two */
static int buttonIcon(int i, int which) {
    switch (i) {
        case B_PLAY:
            return which == 0 ? ICON_134 : -1; /* a written page: the files */
        case B_MODES:
            return which == 0 ? itemDataTable[ITEM_CHAMPS_BELT].icon_id : -1; /* the Modes page's own */
        case B_ONLINE:
            return which == 0 ? ICON_19E : ICON_155; /* Mario and Goombella, as Multiplayer's */
        default:
            return which == 0 ? ICON_107 : -1; /* a cog, as General's */
    }
}

/* where they are (the 2D camera, y up): one row of four in the dark band along the bottom, so the logo
 * and the whole cast stay in view: the Settings tab's front page's buttons (the Journal's entries, 200 x
 * 32) smaller, on the band's top line, each with room on its left for the hand: at 4:3 (608 wide) 0.6
 * their size, 144 apart; wider pictures a little bigger, at most 0.75 and 180 apart. The row is a little
 * right, so that with the first one's hand it sits in the middle. The cursor's note and the A and B
 * prompts are on a slim line under them. The copyright goes down out of the picture meanwhile, as at
 * the files. */
#define BTN_Y (-180.0f)
#define BAND_Y (-160.0f) /* the band's top */
#define BAND_H 80.0f
#define LINE_DY 43.0f    /* the note's line: its top, under the band's */

static f32 buttonStep(void) {
    const f32 step = (WIDE_X(608.0f) - 32.0f) / 4.0f;
    return step > 180.0f ? 180.0f : step;
}

static f32 buttonScale(void) {
    return buttonStep() / 240.0f; /* (200 wide and a sixth of the step for the hand) */
}

#define BTN_W (200.0f * buttonScale())
#define BTN_H (32.0f * buttonScale())

static f32 buttonX(int i) {
    return ((f32)buttonSlot(i) - (f32)(buttonsShown() - 1) / 2.0f) * buttonStep() + buttonStep() / 9.0f;
}

static f32 buttonY(int i) {
    (void)i;
    return BTN_Y;
}

/* --- state --- */

enum {
    S_OFF,       /* "Press Start" (the game's own) */
    S_MENU,      /* the buttons */
    S_TO_PAGES,  /* the logo going up and out, the buttons down */
    S_PAGES,     /* the Start menu's tabs over the title */
    S_FROM_PAGES,/* the logo coming back */
    S_TO_MODES,  /* the curtain closing on the title */
    S_CLOSING,   /* B: back to "Press Start" */
};
static int sState;
static int sCur;
static int sPage;       /* B_ONLINE or B_SETTINGS: the tab the pages opened on */
static int sGo;         /* the Multiplayer page's pick: 1 the file select, 2 the no-save file (portTitleGo) */
static int sParty;      /* the no-save file runs a pick, not the Modes hub */
static int sOpenPages;  /* the Multiplayer page asked for (portTitleOpenMultiplayer) */
static int sReopen;     /* back from the temporary file: the buttons at once, on Modes */
static f32 sShow;       /* the buttons: 0 hidden .. 1 in place */
static f32 sLogo;       /* the logo: 0 home .. 1 out of the picture */
static f32 sLogoTop, sLogoBottom; /* its home */
static int sTimer;
static u32 sFrame;      /* (the hand's bob and the buttons' drop: frames, not the clock) */
static FileEntry* sRes; /* win.tpl: the hand, and the Start menu's pages */
static int* sOn;

/* the temporary file (Modes) */
enum {
    T_NONE,
    T_ENTER, /* the map change to the hold room asked for */
    /* the hold room in view (a party pick; the hub there, B on it) */
    T_HUB, T_MENU, T_AFTER, T_RUN, T_LEAVE, T_GONE,
    /* Modes from the title (sSeamless): the hold room hidden */
    T_TITLE, /* the Modes hub over the title, the file made in memory */
    T_HOLD,  /* in the hold room, hidden: the start kept, made on the first free frame */
    T_FIRED, /* made: waiting for the mode to take over (busy, or its map change) */
    T_PLAY,  /* the mode on: back once it's over */
    T_HOME,  /* over: to the title at once (faded if the room was in view) */
};
static int sTemp;
static int sBack; /* B on the Modes hub: back to the title as soon as the menu is closed */
#define HOLD_MAP "gor_02" /* Rogueport's Westside: the card players' table (cards_aurora.c) */

/* the start chosen on the title's Modes hub (portTitleModesDefer), kept for the hold room */
static const char* (*sPickAct)(int id, int dir);
static int sPickId;
static const char* sPickName;
static int sSeamless;     /* this temporary file is the title's Modes': its hold room hidden */
static int sReopenHub;    /* back from it: the Modes hub over the title again */
static const char* sSay;  /* a refusal for the hub's help box (English, the mode's own constant) */
static int sHidden;       /* the hold room hidden this frame */
static int sHiddenFrames; /* (how long: a hidden room that never ends would be a black screen) */
static int sTempWaited;      /* frames in this state */

#if VERSION >= VERSION_US
static const char* const kLang[] = {"jp", "us", "ge", "fr", "sp", "it"};
#else
static const char* const kLang[] = {"jp", "us"};
#endif

static int enabled(void) {
    const char* e = getenv("TTYD_TITLE_MENU");
    if (portReplayActive()) {
        return 0; /* (a replay: the game's own Start, in step) */
    }
    if (e != NULL && e[0] != '\0') {
        return atoi(e) != 0; /* (tests: forced on or off) */
    }
    if (portMenuCrawl() != NULL) {
        return 1; /* (tests: $TTYD_MENU_CRAWL opens its tab from here by itself) */
    }
    if (getenv("TTYD_INPUT") != NULL) {
        return 0; /* (tests' scripts press Start for the file select) */
    }
    return sOn == NULL || *sOn != 0;
}

int portTitleScope(void) {
    if (sTemp != T_NONE) {
        return PORT_TITLE_TEMP_FILE;
    }
    return sState == S_PAGES ? PORT_TITLE_NO_FILE : PORT_TITLE_NONE;
}

int portTitleTempFile(void) {
    return sTemp != T_NONE;
}

int portTitleModesOverTitle(void) {
    return sTemp == T_TITLE && seqGetSeq() == SEQ_TITLE;
}

int portTitleModesHidden(void) {
    return sHidden;
}

int portTitleModesDefer(const char* (*act)(int id, int dir), int id, const char* name, const char* said) {
    if (!portTitleModesOverTitle() || act == NULL || said == NULL ||
        strcmp(said, "Start it in the field, with a file loaded.") != 0) {
        return 0; /* (anything else: the row's own answer, as in the field) */
    }
    sPickAct = act;
    sPickId = id;
    sPickName = name != NULL ? name : "a mode";
    sSay = NULL;
    printf("[title] Modes: %s picked: into it from the hold room\n", sPickName);
    fflush(stdout);
    return 1;
}

/* --- win.tpl --- */

static int resReady(void) {
    const int lang = gp->language >= 0 && gp->language < (s32)(sizeof(kLang) / sizeof(kLang[0])) ? gp->language : 1;
    if (sRes == NULL && fileAsyncf(4, 0, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), kLang[lang]) != NULL) {
        sRes = fileAllocf(4, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), kLang[lang]);
    }
    return sRes != NULL;
}

static void resFree(void) {
    if (winGetPtr()->res == sRes) {
        winGetPtr()->res = NULL; /* (lent to the menu's work while drawn) */
    }
    if (sRes != NULL) {
        fileFree(sRes);
        sRes = NULL;
    }
}

/* --- input --- */

static u32 sTrg, sDir;

static void readPad(void) {
    const u32 rep = keyGetButtonRep(0);
    sTrg = keyGetButtonTrg(0);
    sDir = keyGetDirRep(0);
    sDir |= (rep & PAD_BUTTON_LEFT) ? DEMO_STICK_LEFT : 0;
    sDir |= (rep & PAD_BUTTON_RIGHT) ? DEMO_STICK_RIGHT : 0;
    sDir |= (rep & PAD_BUTTON_UP) ? DEMO_STICK_UP : 0;
    sDir |= (rep & PAD_BUTTON_DOWN) ? DEMO_STICK_DOWN : 0;
}

/* the mouse or a tap: the button under the pointer gets the cursor, a click on the cursor's chooses */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0) {
        return 0;
    }
    for (i = 0; i < BUTTONS; i++) { /* (each one's half of the row, the hand's gap with it: small buttons) */
        if (buttonShown(i) && fabsf(gx - buttonX(i)) <= buttonStep() / 2.0f && fabsf(gy - buttonY(i)) <= BTN_H / 2.0f + 8.0f) {
            if (i != sCur) {
                sCur = i;
                psndSFXOn((const char*)0x20005);
                return 0; /* (the first click or tap points; the next chooses, as the Start menu's) */
            }
            return kind == 1;
        }
    }
    return 0;
}

static void said(void) {
    char text[300];
    snprintf(text, sizeof(text), "%s. %s", portTr(kLabel[sCur]), portTr(kNote[sCur]));
    portSpeechMenu(text);
}

/* --- drawing --- */

static f32 ease(f32 t) {
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    return t * t * (3.0f - 2.0f * t);
}

/* text from x (its middle with mid), no wider than maxW (narrower letters), white on the game's edge */
static f32 edged(f32 x, f32 y, f32 scale, u8 a, const char* text, f32 maxW, int mid) {
    f32 sx = scale;
    f32 w = (f32)FontGetMessageWidth(text) * scale;
    portTextFit("title-band", text, w, maxW, 1);
    if (w > maxW && w > 0.0f) {
        sx = scale * maxW / w;
        w = maxW;
    }
    FontDrawStart();
    FontDrawEdge();
    FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, a});
    FontDrawScaleVec((Vec){sx, portTextFitHeight(sx, scale), 1.0f});
    FontDrawString(mid ? x - w / 2.0f : x, y, text);
    FontDrawEdgeOff();
    FontDrawScaleVec((Vec){1.0f, 1.0f, 1.0f});
    return w;
}

/* a two-byte letter's first byte: the JP release's Shift-JIS, or Paper Cut's own letters (font_ext.h) */
static int sjisLead(unsigned char c) {
    return portTextLead(c);
}

/* (Large text and a phone's floor, port/include/port/text_scale.h: the band's line grows as far as the band
   below its top line holds it, two lines' too) */
#define BAND_GROW portUiGameScaleK(0.6f, 0.85f)
#define NOTE_S (0.6f * BAND_GROW)  /* one line */
#define NOTE_S2 (0.5f * BAND_GROW) /* two */

/* the cursor's note on the band's line (its top y), from x, at most maxW wide: one line (a little narrower
 * if need be), or (a long one, as German's often are, at 4:3) two smaller lines split nearest its middle
 * at a space, or for Japanese after its 、, 。 or ：, each narrowed only if still too wide */
static void noteDisp(f32 x, f32 y, u8 a, const char* text, f32 maxW) {
    char first[300];
    const char* best = NULL; /* the second line's start */
    const char* p;
    const long half = (long)strlen(text) / 2;
    if ((f32)FontGetMessageWidth(text) * NOTE_S * 0.85f <= maxW || strlen(text) >= sizeof(first)) {
        edged(x, y, NOTE_S, a, text, maxW, 0); /* (narrowed 15% at most) */
        return;
    }
    for (p = text; *p != '\0'; p++) {
        const char* next = NULL;
        if (sjisLead((unsigned char)p[0]) && p[1] != '\0') {
            const unsigned char t = (unsigned char)p[1];
            if ((unsigned char)p[0] == 0x81 && (t == 0x40 || t == 0x41 || t == 0x42 || t == 0x46)) {
                next = p + 2; /* (the full-width space, 、, 。 and ：) */
            } else if (strcmp(PORT_GAME_ID, "G8MJ01") != 0 && p > text && portTextCharWide(p)) {
                next = p; /* (Chinese, written without spaces: before any of its letters) */
            }
            p++;
        } else if (*p == ' ') {
            next = p + 1;
        }
        if (next != NULL && *next != '\0' &&
            (best == NULL || labs((long)(next - text) - half) < labs((long)(best - text) - half))) {
            best = next;
        }
    }
    if (best == NULL) { /* (nowhere to split: one line, narrowed) */
        edged(x, y, NOTE_S, a, text, maxW, 0);
        return;
    }
    memcpy(first, text, (size_t)(best - text));
    first[best - text] = '\0';
    if (best[-1] == ' ') {
        first[best - text - 1] = '\0';
    }
    edged(x, y + 6.0f * BAND_GROW, NOTE_S2, a, first, maxW, 0);
    edged(x, y - 8.0f * BAND_GROW, NOTE_S2, a, best, maxW, 0);
}

static void menuDisp(CameraId camId, void* param) {
    const u32 rand = portRandState(); /* (the font takes the game's random numbers: put back after) */
    WindowWork* w = winGetPtr();
    int i, k;
    (void)camId;
    (void)param;
    if (sRes == NULL) {
        return; /* (win.tpl: a frame or two) */
    }
    w->res = sRes;
    if (sShow > 0.0f) {
        /* the band at the bottom (under the buttons): the cursor's note on the left of its line, A and B on
           the right */
        const f32 e = ease(sShow);
        const u8 a = (u8)(255.0f * e);
        const f32 y = BAND_Y - (1.0f - e) * BAND_H;
        const f32 line = y - LINE_DY;
        const f32 s = NOTE_S;
        /* the buttons as the controller in hand shows them (port/button_markup.h), not the GameCube's always:
           each before its word, a little over a capital's height as the help box's */
        const f32 keepText = portButtonsGameTextScale(s), keepIcon = portButtonsGameIconScale(PORT_UI_KEY_ICON);
        char choose[64], back[64];
        snprintf(choose, sizeof(choose), "{A} %s", portTrGame("Choose"));
        snprintf(back, sizeof(back), "{B} %s", portTrGame("Back"));
        const f32 wb = (f32)FontGetMessageWidth(back) * s;
        const f32 wc = (f32)FontGetMessageWidth(choose) * s;
        f32 x = WIDE_X(290.0f) - wb; /* (the band's ends: the picture's, wide or not) */
        portPauseBox(-WIDE_X(320.0f), y, WIDE_X(640.0f), BAND_H + 40.0f, (GXColor){0x10, 0x08, 0x20, (u8)(0x90 * e)});
        portPauseBox(-WIDE_X(320.0f), y, WIDE_X(640.0f), 2.0f, (GXColor){0xF6, 0xEA, 0xF4, (u8)(0x60 * e)});
        edged(x, line, s, a, back, 160.0f * BAND_GROW, 0);
        x -= 20.0f + wc;
        edged(x, line, s, a, choose, 160.0f * BAND_GROW, 0);
        portButtonsGameIconScale(keepIcon);
        portButtonsGameTextScale(keepText);        noteDisp(-WIDE_X(290.0f), line, a, portTrGame(kNote[sCur]), x - 30.0f + WIDE_X(290.0f));
    }
    for (k = 0; k <= BUTTONS; k++) {
        /* each drops in a little after the one before, as the Start menu's tabs; the cursor's last, over
           the others */
        const int sel = k == BUTTONS;
        f32 e;
        i = sel ? sCur : k;
        if ((!sel && i == sCur) || !buttonShown(i)) {
            continue;
        }
        e = ease(sShow * 1.6f - (f32)buttonSlot(i) * 0.2f);
        if (e <= 0.0f) {
            continue;
        }
        portPauseTitleButton(w, buttonX(i), buttonY(i) - (1.0f - e) * 48.0f, buttonScale(), portTrGame(kLabel[i]),
                             buttonIcon(i, 0), buttonIcon(i, 1), sel && sState == S_MENU, (int)(255.0f * e));
        if (i == B_MODES && portExperimental("title_modes")) {
            /* the Modes button still tagged Experimental (port/include/port/labs.h): its tag over the button's
               right end, as a sticker */
            const f32 s = buttonScale() * 0.8f;
            portUiTag(buttonX(i) + BTN_W / 2.0f - portUiTagWidth(s) - 4.0f, buttonY(i) - (1.0f - e) * 48.0f + BTN_H / 2.0f + 10.0f * s,
                      s, (unsigned char)(255.0f * e));
            winFontInit();
        }
    }
    if (sState == S_MENU && sShow >= 1.0f) {
        /* the game's hand at the cursor's left, bobbing as the Start menu's: where the full-size buttons
           had it, made as much smaller (0.8 at 4:3) */
        const f32 s = buttonScale(), hs = s / 0.75f;
        const f32 bob = fabsf(2.0f * hs * (f32)sin((f32)sFrame / 8.0f));
        const f32 hx = buttonX(sCur) - BTN_W / 2.0f - 8.0f * s - 18.0f * hs + bob;
        const f32 hy = buttonY(sCur) + 8.0f * s;
        winTexInit((TEXPalette*)*sRes->data);
        winTexSet(0, (Vec){2.0f * hs + hx, hy - 2.0f * hs, 0.0f}, (Vec){hs, hs, 1.0f}, (GXColor){0x00, 0x00, 0x00, 0x80});
        winTexSet(0, (Vec){hx, hy, 0.0f}, (Vec){hs, hs, 1.0f}, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    }
    portRandSetState(rand);
}

static void pagesDisp(CameraId camId, void* param) {
    WindowWork* w = winGetPtr();
    int i, shown = 0;
    (void)param;
    for (i = 0; i < 5; i++) {
        /* (a page out of the picture is at 1000, 1000: winRootMain's start, before it slides in) */
        shown |= w->menu[i].state != -1 && w->menu[i].x > -700.0f && w->menu[i].x < 700.0f &&
                 w->menu[i].y > -700.0f && w->menu[i].y < 700.0f;
    }
    if (!shown) {
        /* no page in the picture (opening, or a guest's Multiplayer page gone as the host picks): the root's
           hand alone was drawn at the tabs' place, top left over the title art */
        return;
    }
    winRootDisp(camId, w); /* (it keeps the random numbers itself in the title's scope) */
}


/* --- the Start menu's pages over the title --- */

static void pagesOpen(void) {
    WindowWork* w = winGetPtr();
    winReInit();
    w->res = sRes;
    w->menuSel = sPage == B_ONLINE ? PORT_PAUSE_ONLINE_TAB : PORT_PAUSE_SETTINGS_TAB;
    w->active = 0;
    w->menuState = 2; /* (winMain's "open": nothing reads it on the title but winCheck) */
    w->item.mailX = 1000.0f; /* (the mail window: out of the picture, as the Items tab's open puts it) */
    w->item.mailY = -1000.0f;
    if (sTemp == T_TITLE) {
        portPauseSettingsSay(sSay); /* (the Modes hub: a refusal from the hold room in its help box) */
        sSay = NULL;
    }
}

static int pagesMain(void) {
    WindowWork* w = winGetPtr();
    s32 r;
    w->buttonTrg = sTrg;
    w->buttonRep = keyGetButtonRep(0);
    w->dirTrg = keyGetDirTrg(0);
    w->dirRep = sDir;
    r = winRootMain(w);
    if (r != 0 || sGo != 0) { /* (closed, or a pick on the Multiplayer page leaves the title) */
        if (r == 0) {
            portWinRootExit(w); /* (shut mid-page: its pages' exits, as the close runs them; GitHub #83's class) */
        }
        w->res = NULL; /* (ours: freed with the title menu) */
        winReInit();
        N_mapDispOn();
        camDispOn(CAMERA_3D);
        return 1;
    }
    dispEntry(CAMERA_2D, 250.0f, 0, pagesDisp, NULL);
    return 0;
}

/* --- the temporary file --- */

/* the temporary file's state, in memory: a new file's, the story over, the partners along at mid-game (the
 * modes' "As you are" a fair fight: the boss rush's Mid-game loadout's level, gear and Star Powers), the Tattle
 * Log lent. Made for the hub over the title too (its rows read the pouch and the story), before the room. */
static void tempPrepare(void) {
    PouchData* p;
    int unit;
    stg0_00_init(); /* a new file's state, as the file select's new game */
    marioPartyKill();
    portBrothersReset();
    swInit();
    swByteSet(GSW_STORY_PROGRESS, STORY_STG9_END_ROGUEPORT); /* (the story over: no scenes in Rogueport) */
    for (unit = 1; unit <= 7; unit++) {
        partyJoin((PartyId)unit);
    }
    p = pouchGetPtr();
    p->level = 15;
    p->baseMaxHP = 30;
    p->baseMaxFP = 25;
    p->maximumBP = 21;
    p->starPowersObtained = 0x0F;
    p->maximumSP = p->currentSP = 400;
    portModeLendGear(2, 2); /* (Super Boots and Hammer, with the key items the field recounts them from) */
    portModeLendRevise(0);
    for (unit = 1; unit < PORT_PARTY_UNITS; unit++) { /* the Tattle Log lent: the card duels' decks */
        if (portPartyEnemyListed(unit)) {
            swSet(unit + GSWF_TATTLE_BASE);
        }
    }
}

static void tempStart(void) {
    tempPrepare();
    marioPartyEntry(1); /* (Goombella along) */
    gp->flags |= GLOBAL_FLAG_SAVE_BLOCKS_OFF; /* (no save blocks: the title clears it again) */
    portPracticeTaint();                      /* (no achievements for the file: none to keep them) */
    gp->areaFadeInType = FADE_NONE;
    gp->areaFadeOutType = FADE_CURTAIN_SIDES_A2;
    sTemp = T_ENTER;
    sSeamless = sPickAct != NULL && !sParty;
    sTempWaited = 0;
    printf("[title] temporary file: to %s%s\n", HOLD_MAP, sSeamless ? " (hidden)" : "");
    fflush(stdout);
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, HOLD_MAP, "w_bero"); /* (in from the plaza, as a walk there comes) */
}

/* the Modes hub over the title (B_MODES, and back from a mode) */
static void modesOpen(void) {
    tempPrepare();
    sTemp = T_TITLE;
    sPickAct = NULL;
    sBack = 0;
    sPage = B_MODES;
    sCur = B_MODES;
    sState = S_TO_PAGES;
    printf("[title] Modes: the hub over the title\n");
    fflush(stdout);
}

/* a mode asked for, running or ending */
static int modeBusy(void) {
    int daily, turn, maxTurns;
    const PortModeStatus* m = portModeStatus();
    /* (a session counts while it's on, linked or not: a guest that joined from the title plays on this temporary
       file, and a network drop of a few seconds (the link down, reconnecting) had it calm in the field, not busy,
       and back to the title four seconds later: player 2 out of the game for good once the link came back. A
       session that really ends, the host gone or Leave, turns off and the title comes as before) */
    return portStateSyncOn() || portStateSyncLinked() || portQuizActive() || portCardsActive() || portVersusBusy() || portRaidActive() ||
           portDojoRunning() || portModeLeaveName() != NULL || /* (and the rest Leave covers: mode_leave.h) */
           portPuzzleActive(&daily, &turn, &maxTurns) >= 0 || (m->mode != PORT_MODE_NONE && !m->finished);
}

/* the modes played over the hold room itself (2D, over the field): it is in view for them */
static int overRoom(void) {
    return portQuizActive() || portCardsActive();
}

/* Mario free in the field, nothing on the way: a start can be made, or the mode's end is calm */
static int fieldCalm(void) {
    return gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle && !winCheck() &&
           marioStGetSystemLevel() == 0;
}

/* the hold room hidden (the title's Modes): the field, the HUD and the room's music and sounds, each frame (a map
 * change shows them again); shown again once a mode is played over it, or the room is left */
static void holdHide(void) {
    const SequenceType seq = seqGetSeq();
    /* (the room's name is the next map's only once the map change has faded out and unloaded it: a map change's
       fade-out from the room stays hidden by the name alone) */
    const int want = sSeamless && gp != NULL && seq != SEQ_TITLE && seq != SEQ_LOGO && seq != SEQ_LOAD &&
                     strcmp(gp->currentMapName, HOLD_MAP) == 0 && !overRoom() &&
                     (sTemp == T_ENTER || sTemp == T_HOLD || sTemp == T_FIRED || sTemp == T_PLAY ||
                      sTemp == T_HOME || sTemp == T_GONE);
    if (want) {
        if (!sHidden) {
            printf("[title] the hold room hidden\n");
            fflush(stdout);
        }
        sHidden = 1;
        sHiddenFrames++;
        camDispOff(CAMERA_3D);
        N_mapDispOff();
        statusWinDispOff();
        /* (held, not stopped, each frame as the room's scripts start them: a party game over the room has its
           music back) */
        psndBGMOff_f_d(PSND_FADE_HOLD, 100, 1);
        psndBGMOff_f_d(PSND_FADE_HOLD | PSND_CH(1), 100, 1);
        psndENVOff_f_d(PSND_FADE_HOLD, 100, 0);
        psndENVOff_f_d(PSND_FADE_HOLD | PSND_CH(1), 100, 0);
        return;
    }
    if (sHidden) {
        sHidden = 0;
        sHiddenFrames = 0;
        camDispOn(CAMERA_3D);
        N_mapDispOn();
        statusWinDispOn();
        if (gp != NULL && strcmp(gp->currentMapName, HOLD_MAP) == 0 && seqGetSeq() == SEQ_GAME) {
            /* (a quiz or a duel over the room: the room's music back) */
            psndBGMOn_f_d(PSND_FADE_RESUME | PSND_FADE_IN, NULL, 750, 750, 1);
            printf("[title] the hold room shown: a party game over it\n");
        } else {
            printf("[title] the hold room left\n");
        }
        fflush(stdout);
    }
}

/* the hidden hold room's way back to the title: at once (no fade needed: nothing is shown) */
static void holdHome(void) {
    psndSFXAllOff();
    psndBGMOff_f_d(0, 0, 1); /* (stopped at once: the title's own music next) */
    psndBGMOff_f_d(PSND_CH(1), 0, 1);
    printf("[title] Modes: back to the title%s%s\n", sSay != NULL ? ": " : "", sSay != NULL ? sSay : "");
    fflush(stdout);
    sTemp = T_GONE;
    marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
    seqSetSeq(SEQ_MAP_CHANGE, "title", NULL);
}

int portTitleModesPoll(void) {
    if (sTemp == T_HUB && seqGetSeq() == SEQ_GAME && strcmp(gp->currentMapName, HOLD_MAP) == 0) {
        sTemp = T_MENU;
        printf("[title] the Modes hub\n");
        fflush(stdout);
        return 1;
    }
    return 0;
}

void portTitleModesBack(void) {
    sBack = sTemp != T_NONE;
}

static void tempEnd(void) {
    sReopenHub = sSeamless && !sParty; /* (the title's Modes: its list again, whichever way the mode ended) */
    sTemp = T_NONE;
    sBack = 0;
    sReopen = 1;
    sCur = sParty ? B_ONLINE : buttonShown(B_MODES) ? B_MODES : B_PLAY;
    sParty = 0;
    sSeamless = 0;
    sPickAct = NULL;
    holdHide(); /* (the title's pictures back, if the room was hidden) */
}

#define PORT_HOOK(index, name) static const int kSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK

/* after each game frame: the temporary file's way back to the title */
static void frameHook(void) {
    const SequenceType seq = seqGetSeq();
    const int home = gp != NULL && seq == SEQ_GAME && strcmp(gp->currentMapName, HOLD_MAP) == 0;
    sFrame++;
    if (sState == S_OFF && sShow > 0.0f) { /* Play: the buttons fade out as the title's curtain closes */
        sShow -= 0.1f;
        if (sShow > 0.0f && seq == SEQ_TITLE) {
            dispEntry(CAMERA_2D, 300.0f, 0, menuDisp, NULL);
        } else {
            sShow = 0.0f;
            resFree();
        }
    }
    if (sTemp == T_NONE || sTemp == T_TITLE) { /* (T_TITLE: the hub over the title, no room yet) */
        return;
    }
    if ((seq == SEQ_TITLE && sTemp != T_ENTER) || seq == SEQ_LOGO || seq == SEQ_LOAD) { /* (T_ENTER: the title still, its map change asked for) */
        tempEnd(); /* (a Game Over's way back, or ours) */
        return;
    }
    if (sSeamless && portStateSyncLinked()) {
        /* a session linked while a title's mode is on (a party game's room): it counts as busy for good, so a
           hidden room would never end: the room in view, and the Start menu's hub (B) the way back, as for the
           Multiplayer page's picks */
        printf("[title] Modes: a linked session: the hold room in view\n");
        fflush(stdout);
        sSeamless = 0;
        sPickAct = NULL;
        if (sTemp == T_HOLD || sTemp == T_FIRED || sTemp == T_PLAY || sTemp == T_HOME) {
            sTemp = T_RUN;
            sTimer = 0;
        }
    }
    holdHide();
    if (sHidden && sHiddenFrames > 1800 && sTemp != T_GONE) {
        /* (thirty seconds hidden with nothing under way: never a black screen for good) */
        printf("[title] Modes: the hold room hidden too long (state %d): back to the title\n", sTemp);
        fflush(stdout);
        holdHome();
        return;
    }
    switch (sTemp) {
        case T_ENTER:
            if (home) {
                /* (winMain opens the Start menu on it, portTitleModesPoll; a pick from the Multiplayer page
                   starts by itself instead: port/include/port/together.h; the title's Modes: the start kept) */
                sTemp = sSeamless ? T_HOLD : sParty ? T_AFTER : T_HUB;
                sTimer = 0;
                sTempWaited = 0;
            }
            break;
        case T_HOLD: /* the start kept on the title, made as soon as Mario is free in the hidden room */
            if (fieldCalm() && fadeIsFinish()) {
                const char* (*act)(int, int) = sPickAct;
                const char* said;
                sPickAct = NULL;
                said = act != NULL ? act(sPickId, 0) : NULL;
                printf("[title] Modes: %s: %s\n", sPickName != NULL ? sPickName : "a mode",
                       act == NULL ? "(nothing kept)" : said != NULL ? said : "(started)");
                fflush(stdout);
                if (act == NULL) {
                    sTemp = T_HOME; /* (nothing to start: never a hidden room for nothing) */
                    sTimer = 0;
                } else if (said == NULL || strstr(said, "once the menu is closed") != NULL || modeBusy()) {
                    sTemp = T_FIRED;
                } else {
                    sSay = said; /* (a refusal: told on the hub) */
                    sTemp = T_HOME;
                    sTimer = 0;
                }
                sTempWaited = 0;
            } else if (++sTempWaited > 900) {
                printf("[title] Modes: Mario never free in the hold room: back to the title\n");
                fflush(stdout);
                sTemp = T_HOME;
                sTimer = 0;
            }
            break;
        case T_FIRED: /* made: the mode takes over (busy, or its map change away) */
            if (modeBusy() || !home) {
                printf("[title] Modes: %s on\n", sPickName != NULL ? sPickName : "a mode");
                fflush(stdout);
                sTemp = T_PLAY;
                sTempWaited = 0;
                sTimer = 0;
            } else if (++sTempWaited > 300) {
                printf("[title] Modes: %s didn't start: back to the title\n", sPickName != NULL ? sPickName : "a mode");
                fflush(stdout);
                sTemp = T_HOME;
                sTimer = 0;
            }
            break;
        case T_PLAY: /* the mode on; once it's over and the field calm: back to the title and its Modes list */
            if (seq == SEQ_GAME && !modeBusy() && fieldCalm() && fadeIsFinish() &&
                (portModeLending() == 0 || ++sTempWaited > 600)) {
                /* (in the hold room (hidden) at once; where a mode ends elsewhere, the boss rush won in Rogueport's
                   square, a moment for its last word, then the fade, T_LEAVE) */
                if (home || ++sTimer > 240) {
                    sTemp = home ? T_HOME : T_LEAVE;
                    sTimer = 0;
                }
            } else {
                sTimer = 0;
            }
            break;
        case T_HOME:
            if (!sHidden && sTimer++ == 0) { /* (a quiz or a duel over the room: it fades out first) */
                fadeEntry(FADE_OUT_BLACK, 300, (GXColor){0x00, 0x00, 0x00, 0xFF});
            } else if (sHidden || (fadeIsFinish() && sTimer > 2)) {
                holdHome();
            }
            break;
        case T_MENU:
            if (!winCheck()) {
                sTemp = T_AFTER;
                sTimer = 0;
            }
            break;
        case T_AFTER: /* the menu closed: a mode started, or nothing (B on the hub) */
            if (winCheck()) {
                sTemp = T_MENU;
            } else if (sBack) {
                sBack = 0;
                sTemp = T_LEAVE;
                sTimer = 0;
            } else if (modeBusy() || !home) {
                sTemp = T_RUN;
                sTimer = 0;
            } else if (++sTimer > 90) { /* (nothing started after all) */
                sTemp = T_LEAVE;
                sTimer = 0;
            }
            break;
        case T_RUN: /* the mode over and back in the field: a moment, then the title */
            /* (most modes go back to the room they started from; the boss rush won ends in Rogueport's
               square, a rush stopped from the menu leaves Mario at the boss's: four seconds there) */
            if (winCheck()) {
                /* (the menu opened again: its Modes hub's B is heard once it closes, T_AFTER. A session
                   still linked after a party game counts as busy for good, and B was the only way back) */
                sTemp = T_MENU;
                sTimer = 0;
                break;
            }
            if (seq == SEQ_GAME && !modeBusy() && !winCheck() && fadeIsFinish() && !gp->inBattle) {
                if (++sTimer > (home ? 120 : 240)) { /* (two seconds: its last word read) */
                    sTemp = T_LEAVE;
                    sTimer = 0;
                }
            } else {
                sTimer = 0;
            }
            break;
        case T_LEAVE:
            if (sTimer++ == 0) {
                fadeEntry(FADE_OUT_BLACK, 600, (GXColor){0x00, 0x00, 0x00, 0xFF});
                psndBGMOff_f_d(PSND_FADE_OUT, 600, 0);
                psndBGMOff_f_d(PSND_FADE_OUT | PSND_CH(1), 600, 0);
            } else if (fadeIsFinish() && sTimer > 4) {
                printf("[title] temporary file over: back to the title\n");
                fflush(stdout);
                psndSFXAllOff();
                sTemp = T_GONE;
                marioStSystemLevel(0); /* (a port warp: no raised system level carried into the next room) */
                seqSetSeq(SEQ_MAP_CHANGE, "title", NULL); /* (the game's own way: the area unloaded, then the title) */
            }
            break;
    }
}

/* --- the title's frame (state 3) --- */

static void open(int sound) {
    sState = S_MENU;
    sShow = 0.0f;
    sLogo = 0.0f;
    sLogoTop = wp2->topPosY;
    sLogoBottom = wp2->bottomPosY;
    if (sound) {
        psndSFXOn((const char*)8); /* (the game's own Press Start) */
    }
    said();
}

/* the logo up and out for the pages (sLogo), the copyright down and out while the buttons are up */
static void place(void) {
    const f32 down = sShow > sLogo ? sShow : sLogo;
    wp2->topPosY = sLogoTop + 330.0f * ease(sLogo);
    wp2->bottomPosY = sLogoBottom - 200.0f * ease(down);
}

int portTitleMenuMain(void) {
    static int sCrawl; /* $TTYD_MENU_CRAWL: 0 not started, 1 the buttons up, 2 its tab chosen */
    static int sRoomSeen; /* a launch into a room (the launcher, an invite): the Multiplayer page once */
    readPad();
    portTogetherFrame(); /* (a guest follows the host's pick from here too) */
    if (!sRoomSeen && portStateSyncOn()) {
        sRoomSeen = 1;
        sOpenPages = 1;
    }
    {
        /* the first title: the Multiplayer page asked for by another version's launcher (an invite link's
           room: $TTYD_OPEN_MULTIPLAYER), or an invite link's room waiting (offered there, never joined by itself) */
        static int sFirstLook;
        char invite[16];
        if (!sFirstLook) {
            sFirstLook = 1;
            /* (and the room this game was in when it closed without a Leave: its Rejoin there, statesync.h's
               portStateSyncResumeOffer) */
            const int resume = portStateSyncResumeOffer(NULL, 0, NULL);
            if (getenv("TTYD_OPEN_MULTIPLAYER") != NULL || portOnlinePeekInvite(invite, sizeof(invite)) || resume) {
                printf("[title] the Multiplayer page at once%s\n",
                       portOnlinePeekInvite(invite, sizeof(invite)) ? ": an invite link's room offered"
                       : resume                                     ? ": the room the game closed in offered"
                                                                    : "");
                fflush(stdout);
                sOpenPages = 1;
            }
            /* (this start's only: not a restart's, Back to the launcher's or a build started from here) */
            SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_OPEN_MULTIPLAYER");
        }
    }
    if (sGo != 0 && sState != S_PAGES && sState != S_TO_PAGES) { /* (a guest's pick: off the title from anywhere) */
        const int go = sGo;
        sGo = 0;
        if (go == 1) {
            sState = S_OFF;
            return 2;
        }
        sParty = 1;
        if (sState == S_OFF) {
            sCur = B_ONLINE;
            open(0);
            resReady();
        }
        sState = S_TO_MODES;
        sTimer = 0;
    }
    if (portMenuCrawl() != NULL && sCrawl < 2) {
        /* tests (port/include/port/menu_crawl.h): Press Start and the crawl's tab (Settings, or Online)
         * chosen by themselves, so a run needs no input script; real input ignored until then */
        sTrg = 0;
        sDir = 0;
        if (sState == S_OFF && enabled()) {
            sCrawl = 1;
            sCur = strcmp(portMenuCrawl(), "online") == 0 ? B_ONLINE : B_SETTINGS;
            open(0);
            printf("[crawl] title menu: opening %s\n", sCur == B_ONLINE ? "Online" : "Settings");
            fflush(stdout);
        } else if (sState == S_MENU && sShow >= 1.0f) {
            sCrawl = 2;
            sTrg = PAD_BUTTON_A;
        }
    }
    if (sState == S_OFF) {
        if (portBootNewPending() && !sOpenPages) { /* (the launcher's New adventure: the file menu, its slot) */
            return 2;
        }
        if (!enabled()) {
            sReopen = 0;
            return 0;
        }
        if (sOpenPages) { /* (the Multiplayer page asked for: straight to it) */
            sOpenPages = 0;
            printf("[title] the Multiplayer page opens\n");
            fflush(stdout);
            sCur = B_ONLINE;
            open(0);
            sPage = B_ONLINE;
            sState = S_TO_PAGES;
        } else if (sReopen) {
            sReopen = 0;
            open(0);
            if (sReopenHub) { /* (back from a mode picked on the title's Modes: its list again) */
                sReopenHub = 0;
                printf("[title] Modes: back on the list\n");
                fflush(stdout);
                modesOpen();
            }
        } else if (sTrg & (PAD_BUTTON_A | PAD_BUTTON_START)) {
            sCur = B_PLAY;
            open(1);
            sTrg = 0;
        } else {
            return 0;
        }
    }
    resReady();
    /* the "Press Start" prompt out while the buttons are up */
    wp2->fadeAlpha -= 0.15f;
    if (wp2->fadeAlpha < 0.0f) {
        wp2->fadeAlpha = 0.0f;
    }
    wp2->idle = 0;
    switch (sState) {
        case S_MENU: {
            const int was = sCur;
            /* (the controller's own confirm and back: port/include/port/menu_buttons.h) */
            const u32 trg = portMenuButtons(0, sTrg);
            sShow += 0.08f;
            sShow = sShow > 1.0f ? 1.0f : sShow;
            if (sLogo > 0.0f) { /* (back from the pages) */
                sLogo -= 0.08f;
                sLogo = sLogo < 0.0f ? 0.0f : sLogo;
            }
            if (sShow < 0.5f) {
                break;
            }
            if (pointer() || (trg & (PAD_BUTTON_A | PAD_BUTTON_START))) {
                psndSFXOn((const char*)0x20012);
                printf("[title] chosen: %s (of %d buttons)\n", kLabel[sCur], buttonsShown());
                fflush(stdout);
                switch (sCur) {
                    case B_PLAY:
                        portTogetherFilesTest(); /* (tests: a new file there) */
                        sState = S_OFF; /* (the buttons fade as the curtain closes: frameHook) */
                        return 2; /* (seq_title.c: the curtain, then the file select) */
                    case B_MODES:
                        sSay = NULL;
                        modesOpen(); /* (the hub over the title, as Settings: the room only once a mode starts) */
                        break;
                    default:
                        sPage = sCur;
                        sState = S_TO_PAGES;
                        break;
                }
            } else if (trg & PAD_BUTTON_B) {
                psndSFXOn((const char*)0x20013);
                sState = S_CLOSING;
            } else if (sDir & DEMO_STICK_LEFT) {
                sCur = buttonNext(sCur, -1); /* (along the row, round at its ends) */
            } else if (sDir & DEMO_STICK_RIGHT) {
                sCur = buttonNext(sCur, 1);
            }
            if (sCur != was) {
                if (sDir != 0) {
                    psndSFXOn((const char*)0x20005);
                }
                said();
            }
            break;
        }
        case S_CLOSING: /* B: the buttons go, the copyright comes back, "Press Start" again */
            sShow -= 0.12f;
            if (sShow <= 0.0f) {
                sShow = 0.0f;
                place();
                sState = S_OFF;
                resFree();
                return 1;
            }
            break;
        case S_TO_PAGES: {
            static int sWaited; /* frames waiting for win.tpl */
            sShow -= 0.12f;
            sLogo += 0.08f;
            sLogo = sLogo > 1.0f ? 1.0f : sLogo;
            if (sLogo >= 1.0f && sShow <= 0.0f && resReady()) {
                sWaited = 0;
                sShow = 0.0f;
                sState = S_PAGES;
                pagesOpen();
            } else if (++sWaited > 600) {
                /* (ten seconds and still no win.tpl, a disc that can't give it: the buttons again, not the
                   logo alone for ever) */
                printf("[title] the pages' pictures didn't load: back to the buttons\n");
                fflush(stdout);
                sWaited = 0;
                open(0);
            }
            break;
        }
        case S_PAGES:
            if (pagesMain()) {
                const int go = sGo;
                sGo = 0;
                sState = S_MENU; /* (the logo and the buttons back in) */
                sShow = 0.0f;
                if (go == 1) { /* (bingo, the adventure's pick: the files) */
                    sTemp = T_NONE; /* (over the Modes hub: nothing of it kept) */
                    sPickAct = NULL;
                    sState = S_OFF;
                    return 2;
                }
                if (go == 2) { /* (a party game: the no-save file, as Modes) */
                    sTemp = T_NONE; /* (a guest's pick over the Modes hub: the party's, in the room in view) */
                    sPickAct = NULL;
                    sParty = 1;
                    sState = S_TO_MODES;
                    sTimer = 0;
                    break;
                }
                if (sTemp == T_TITLE) {
                    sBack = 0;
                    sCur = B_MODES;
                    if (sPickAct != NULL) { /* (a mode picked on the hub: the curtain, then the hidden hold room) */
                        sState = S_TO_MODES;
                        sTimer = 0;
                        break;
                    }
                    sTemp = T_NONE; /* (B on the hub: the title's buttons, nothing kept) */
                    printf("[title] Modes: the hub closed: back to the title's buttons\n");
                    fflush(stdout);
                    said();
                    return 1;
                }
                printf("[title] the pages closed: back to the title's buttons\n");
                fflush(stdout);
                said();
            }
            return 1;
        case S_TO_MODES: /* the title's own curtain, as for the files (seq_title.c states 10-12) */
            sShow -= 0.12f;
            if (sTimer == 0) {
                fadeEntry(FADE_CURTAIN_SIDES_A1_TOP, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                sTimer = 1;
            } else if (sTimer == 1 && fadeIsFinish()) {
                fadeEntry(FADE_CURTAIN_SIDES_Z1_3D, 0, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
                sTimer = 2;
            } else if (sTimer == 2 && fadeIsFinish()) {
                int i;
                sState = S_OFF;
                resFree();
                for (i = 0; i < 5; i++) {
                    fadeReset(i);
                }
                fadeEntry(FADE_CURTAIN_SIDES_A1, 0, (GXColor){0x00, 0x00, 0x00, 0xFF});
                tempStart();
                return 1;
            }
            break;
    }
    sShow = sShow < 0.0f ? 0.0f : sShow;
    place();
    if (sShow > 0.0f) {
        dispEntry(CAMERA_2D, 300.0f, 0, menuDisp, NULL);
    }
    return 1;
}

void portTitleGo(int where) {
    sGo = where;
}

void portTitleOpenMultiplayer(void) {
    sOpenPages = 1;
}

int portTitleOnPages(void) {
    return sState == S_PAGES;
}

int portTitleMenuShown(void) {
    return sState == S_MENU || sState == S_PAGES;
}

void portTitleMenuShift(float* logoUp, float* creditDown) {
    const f32 down = sShow > sLogo ? sShow : sLogo;
    *logoUp = 330.0f * ease(sLogo);
    *creditDown = 200.0f * ease(down);
}

void portTitleMenuInit(void) {
    sOn = portSettingsFind("title_menu");
    portModHostAddHook(1, kSlot_marioStMain, (void*)frameHook);
}
