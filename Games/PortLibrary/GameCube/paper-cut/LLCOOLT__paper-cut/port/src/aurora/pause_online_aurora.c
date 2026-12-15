/* The pause menu's Online tab (port/include/port/pause_settings.h): online
 * play (port/include/port/statesync.h) in the game's own menu, in the game's
 * windows and font; the prefs and the room list are online_prefs.cpp's
 * (port/include/port/online_menu.h).
 *
 * The page: the status at the top (hosting, joining, playing; the others'
 * names), the room's code large on its right to read out; under it the rows:
 * an invite's room, host a room (or by address), join by code or by address,
 * the room list, paper notes, watch, then the options (your name, "List my
 * room", the port). Once in a room: the versus fight and the raid boss, the
 * code and the invite link to the clipboard, Leave.
 *
 * Codes, addresses and names are typed on a keyboard of the page's own (a
 * grid of keys the stick moves through, A types, B rubs out, Start is OK; the
 * mouse and touch too), as a game's name entry. The room list is a page of
 * its own: the open rooms (their host's name, how many are in them), the
 * players online, A joins.
 *
 * src/window/win_root.c adds the tab (TARGET_PC blocks): its place in the row
 * (between the Wardrobe and Settings), its label (pause_settings_aurora.c
 * paints it from the Journal's), its page (menu id 7, active 18) and its help
 * text, which msgSearch takes from portPauseOnlineMsg. */
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/labs.h"
#include "port/luigi.h" /* portPlayAsName: seat 1 is the pick */
#include "port/button_markup.h"
#include "port/text_fit.h"
#include "port/menu_crawl.h"
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/menu_tap.h"
#include "port/menu_typing.h"
#include "port/online.h"
#include "port/online_menu.h"
#include "port/online_social.h"
#include "port/hub.h"
#include "port/postgame.h"
#include "port/online_fail.h"
#include "port/online_status.h"
#include "port/lan_find.h" /* (0.6.0: find games on your network) */
#include "port/update_check.h"
#include "port/notes.h"
#include "port/pause_notes.h"
#include "port/pause_settings.h"
#include "port/raid.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/play_as_picks.h"
#include "port/settings.h"
#include "port/together.h"
#include "port/title_menu.h"
#include "port/players.h"
#include "port/modes.h"
#include "port/brothers.h"
#include "port/letters.h"
#include "port/lua_mods.h"
#include "data/item_data.h"
#include "driver/icondrv.h"
#include "icon_ids.h"
#include "mario/mario_pouch.h"
#include "port/tr.h"
#include "port/port_text.h" /* (portTextOwn: labelShown's names) */
#include "port/text_scale.h"
#include "port/ui_kit.h"
#include <dolphin/vi.h> /* (VIGetRetraceCount: when the page last drew) */
#include <SDL3/SDL_clipboard.h>
#include "driver/camdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/pad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* invite.cpp: an invite link's room code waiting (left there), or taken (once) */
int portOnlinePeekInvite(char* out, size_t size);
int portOnlineTakeInvite(char* out, size_t size);
int portConsoleAccurateLockedValue(unsigned flags, const int* value); /* console_accurate.cpp */

enum {
    ROW_HEADING,
    ROW_HOST,
    ROW_HOST_ADDRESS,
    ROW_JOIN_CODE,
    ROW_JOIN_LAST, /* Last room: the code typed last, joined again at once */
    ROW_JOIN_ADDRESS,
    ROW_WATCH,
    ROW_LIST,
    ROW_COPY_CODE,
    ROW_COPY_LINK,
    ROW_LEAVE,
    ROW_NAME,
    ROW_LIST_MINE,
    ROW_PORT,
    ROW_NOTES,       /* paper notes (pause_notes_aurora.c): off a session only */
    ROW_INVITE,      /* an invite link's room (invite.cpp) */
    ROW_GHOSTS,      /* the other players drawn see-through (statesync_ghost_pc.c) */
    ROW_BROTHERS,   /* Brothers mode, on and off (port/include/port/brothers.h) */
    ROW_MP_SETTINGS, /* Multiplayer settings...: the Settings tab's Multiplayer page, on this one */
    ROW_PARTY,       /* Party: the picture menu */
    ROW_OWN_GAME,    /* the host's pick: each in their own game (Labs: online_own), on and off */
    ROW_SEATS,       /* Who's who */
    ROW_INVITE_PAGE, /* Invite online: the room's rows */
    ROW_SEAT,        /* Who's who: a seat (arg 1..4) */
    ROW_ASKED_YES,   /* another player asks for a swap: yes */
    ROW_ASKED_NO,    /*   and no */
    ROW_DM_SEAT,     /* the dungeon master: who commands (arg: the seat) */
    ROW_RUSH_FROM,   /* the boss rush: where it begins (port/include/port/modes.h's "Start at") */
    ROW_RUSH_GO,     /*   and its start */
    ROW_TEAM_BONUS,  /* the team bonus setting */
    ROW_HELP,        /* "?": how multiplayer works (a page of its own) */
    ROW_PLAYERS,    /* Players: the room's people (seat, computer, connection; the host removes one) */
    ROW_PLAYER,      /*   one (arg: the player 1..4) */
    ROW_RULES,       /* Rules: the host's rule settings that differ from this player's own (a guest's) */
    ROW_RULE,        /*   one (arg: its place in portStateSyncRuleDiffAt) */
    ROW_RETRY,       /* the online service couldn't be reached: Try again */
    ROW_GIVE_UP,     /*   and Back */
    ROW_DIAG,        /* Copy diagnostics (port/include/port/online_status.h) */
    ROW_UPDATE,      /* refused, the friend's Paper Cut newer: Check for updates (port/include/port/update_check.h) */
    ROW_RESUME,      /* the room this game was in when it closed (a crash, the system): back in it */
    ROW_RESUME_NO,   /*   and not */
    /* 0.6.0 (port/include/port/hub.h, port/include/port/online_social.h) */
    ROW_STREAMER,      /* streamer mode: codes and names never on screen */
    ROW_HUB_PAGE,      /* Hub lobbies... */
    ROW_HUB_JOIN,      /*   a place's hub (arg: PORT_HUB_ROGUEPORT...) */
    ROW_HUB_GO,        /*   the trophy room: go there */
    ROW_HUB_EMOTES,    /*   Emote... */
    ROW_HUB_SAYS,      /*   Say... */
    ROW_HUB_EMOTE,     /*     one (arg: the emote) */
    ROW_HUB_SAY,       /*     one (arg: the page's phrase) */
    ROW_HUB_LEAVE,     /*   Leave the hub */
    ROW_FRIENDS_PAGE,  /* Friends... */
    ROW_FRIEND,        /*   one (arg: the friend) */
    ROW_FRIEND_PLAY,   /*     their room again */
    ROW_FRIEND_COPY,   /*     its invite link copied */
    ROW_FRIEND_FORGET, /*     forgotten */
    /* 0.6.0, the host hand-off (port/include/port/statesync.h's portStateSyncHandoff) */
    ROW_HANDOFF_PAGE, /* Pass the room... */
    ROW_HANDOFF_TO,   /*   one guest (arg: the player) */
    ROW_LEAVE_END,    /*   Leave's: end the room for everyone (no one takes it) */
    /* 0.6.0: find games on your network (port/include/port/lan_find.h) */
    ROW_LAN_ROOM, /* a room heard on this network (arg: its place in the list) */
    ROW_LAN_NONE, /*   none heard yet */
    ROW_LAN_SHOW, /* Show my room on this network */
    /* 0.6.0: Lua party modes (port/include/port/lua_mods.h) and letters from friends (port/include/port/letters.h) */
    ROW_LUA_PAGE,      /* Mod party modes... */
    ROW_LUA_MODE,      /*   one (arg: the mode) */
    ROW_LUA_STOP,      /*   Stop the mode (the host) */
    ROW_LUA_RESULTS,   /*   Last results... */
    ROW_LUA_RESULT,    /*     a row of them (arg: its place) */
    ROW_FRIEND_LETTER, /*     Write a letter... */
    ROW_LETTER_PHRASE, /*       the phrase (left and right) */
    ROW_LETTER_WORD,   /*       the word */
    ROW_LETTER_SEND,   /*       Send */
    /* 0.6.0, options where they are met (port/include/port/pou.h's rule): a Settings row shown and changed here */
    ROW_MORE_PAGE, /* Online...'s More options... */
    ROW_SETTING,   /*   a Settings row (arg: its place in sSetRows): the same key, the same locks */
};

/* the page's lists: the front, Invite online, Who's who, the dungeon master's commander; 0.6.0's hub lobbies
   (the hub, its emotes, its phrases), friends (the list, one of them, a letter to them), who takes the room (the
   hand-off) and Lua party modes (the modes, their last results) */
enum { SUB_MAIN, SUB_INVITE, SUB_SEATS, SUB_DM, SUB_RUSH, SUB_PLAYERS, SUB_RULES, SUB_HUB, SUB_HUB_EMOTES,
       SUB_HUB_SAYS, SUB_FRIENDS, SUB_FRIEND, SUB_HANDOFF, SUB_LUA, SUB_LUA_RESULTS, SUB_LETTER,
       SUB_OPTIONS /* Online...'s More options...: the online options that were only on the Settings page */ };
static int sSub;
static int sFriendAt; /* SUB_FRIEND: which friend */
static int sHandoffLeave; /* SUB_HANDOFF: opened by Leave the room (the host leaves once it's passed on) */
static int sLetterPhrase, sLetterWord; /* SUB_LETTER: the letter as it is chosen (paper notes' numbers) */
static const char* sLetterAsked;       /* a send asked: its answer comes later (portLettersSendAnswer) */

typedef struct Row {
    int kind;
    const char* label;
    const char* note;
    int confirm; /* A twice */
    int arg;
} Row;

#define MAX_ROWS 40
/* (Large text and a phone's floor, port/include/port/text_scale.h: bigger letters, taller rows, fewer a view) */
#define GROW portUiPageGrow()
#define VISIBLE ((int)(6.0f / GROW + 0.001f)) /* rows shown at most: fewer while the status above takes their room (sVisible) */
/* the page: the status at the top, the rows under it */
#define PANEL_X (-262.0f)
#define PANEL_W 524.0f
#define STATUS_TOP 140.0f
#define STATUS_H 82.0f
#define ROWS_TOP 52.0f
#define ROWS_H 150.0f
#define ROW_X (-236.0f)
#define VALUE_X 240.0f
#define ONLINE_OPENS_W 18.0f /* a row that opens something: its arrow's room at the row's right end */
/* (six rows in ROWS_H: the last one's letters end clear of the box's bottom edge, the JP font's too,
   which a step of 24 put a few pixels past it) */
#define ROW_Y0 40.0f
#define ROW_STEP (22.0f * GROW)
#define HELP_COLS 30

static Row sRows[MAX_ROWS];
static int sCount;
static u32 sDrawnAt; /* the retrace the page last drew (portOnlineRowAt: rows only while it is up) */
static s32 sRow, sTop;
/* the status's lines past its two: the status box grows by sGrow, the rows' box starts that much lower
   and shows sVisible of its VISIBLE rows (syncStatusDisp sets them each frame) */
static f32 sGrow;
static int sVisible = 6; /* (VISIBLE at 100 %; syncStatusDisp takes it each frame) */
/* the rows' page ended this much higher (its box, the 1/15 and Back with it) while the help box sits moved up
   into the menu off a row of touch controls (win_root.c's portPauseHelpLift: a phone held sideways), so no row,
   the count or Back is under it (review, lan_find phone_land: "Test Hos" and 1/15 covered); whole rows */
static f32 sCut;
extern float portPauseHelpLift; /* win_root.c */
extern u32 portPauseHelpLiftAt;
int portStartMenuFitOn(void); /* win_root.c: the menu drawn smaller over the lifted box (no cut then) */
static int sWasKind = -1;
static int sWasArg = -1; /* and its arg (-1: any): rows of one kind told apart by it (seats, players, rules) */
static int sConfirm;
static const char* sAnswer; /* an action's answer, in the help box until the cursor moves (English) */
static int sAnswerN;
/* Multiplayer settings...: the Settings tab's Multiplayer page shown and run here (pause_settings_aurora.c's
   portPauseSettingsOpenOn) until B; sSettingsAsk: chosen, opened once act's caller has the window */
static int sSettings, sSettingsAsk;
static const char* sSettingsCat = "Multiplayer"; /* the page sSettingsAsk opens (Check for updates: General's) */
static char sHelp[1024];

/* the colours: the tab's orange, dark for headings */
static const GXColor kHeading = {0x7A, 0x36, 0x08, 0xFF};
static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};

/* --- text in the game's encoding --- */

static int jp(void) {
    return strcmp(PORT_GAME_ID, "G8MJ01") == 0;
}

/* a name or address as it came (UTF-8) for the game's font: Latin-1 on the US and EU
 * releases, ASCII on the JP one, '?' for what it can't show; '<' and '>' (a tag's) as ( ) */
static void gameText(const char* utf8, char* out, size_t size) {
    const unsigned char* p = (const unsigned char*)utf8;
    size_t n = 0;
    while (*p != '\0' && n + 1 < size) {
        unsigned c = *p++;
        if (c >= 0x80) { /* a UTF-8 sequence: its code point */
            int more = c >= 0xF0 ? 3 : c >= 0xE0 ? 2 : c >= 0xC0 ? 1 : 0;
            c &= more == 3 ? 0x07 : more == 2 ? 0x0F : 0x1F;
            for (; more > 0 && (*p & 0xC0) == 0x80; more--) {
                c = (c << 6) | (*p++ & 0x3F);
            }
        }
        if (c == '<') {
            c = '(';
        } else if (c == '>') {
            c = ')';
        } else if (c < 0x20 || c == 0x7F || (jp() && (c >= 0x80 || c == '\\' || c == '`')) || (c >= 0x80 && c < 0xA0) ||
                   c > 0xFF) {
            c = '?';
        }
        out[n++] = (char)c;
    }
    out[n] = '\0';
}

/* (text broken into lines: port/include/port/pause_settings.h's portPauseWrapLines, every word kept;
   the page makes room for them; one line narrowed to fit keeps its letters' shape: port/text_fit.h) */

/* --- the keyboard (a page of its own over the tab's) --- */

enum { KEYS_CODE, KEYS_ADDRESS, KEYS_NAME };
enum { KEYS_JOIN, KEYS_WATCH, KEYS_SET_NAME, KEYS_SET_PORT };
/* the keys: 10 a row, then the row of actions */
static const char* const kKeys[] = {
    "23456789ABCDEFGHJKMNPQRSTUVWXYZ",                 /* PORT_ONLINE_CODE_CHARS */
    "1234567890abcdefghijklmnopqrstuvwxyz.:-[]",       /* an address */
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_.!?'&+",    /* a name (and the shift: small letters) */
};
enum { ACT_PASTE, ACT_SPACE, ACT_SHIFT, ACT_DELETE, ACT_OK, ACT_SWITCH, ACT_BACK };
/* (ACT_SWITCH: watching, a code or an address; named for the other) */
static const char* const kActNames[] = {"Paste", "Space", "Shift", "Delete", "OK", "By address", "Back"};
/* (ACT_BACK: the keyboard left as B on no letters leaves it, on touch too: the page's own Back button would sit
   on its last row) */
#define KEY_COLS 10
#define KEY_W 46.0f
#define KEY_H 28.0f
#define KEY_X0 (-207.0f) /* the first key's middle */
#define KEY_Y0 46.0f

static struct {
    int open;
    int layout, purpose;
    char text[64];
    int max;
    int key;   /* the selected key: the layout's, then its actions */
    int shift; /* a name's small letters */
    size_t lastLen; /* the text's length a frame ago (a code just made whole: the hand to OK) */
    int caret;      /* where a letter goes in the text (L and R move it, as a console's keyboard) */
} sKb;

/* the text with c put in at the caret, or the letter before the caret rubbed out (B, Delete, Backspace) */
static void kbInsert(char c) {
    const int len = (int)strlen(sKb.text);
    if (sKb.caret > len) {
        sKb.caret = len;
    }
    memmove(sKb.text + sKb.caret + 1, sKb.text + sKb.caret, (size_t)(len - sKb.caret + 1));
    sKb.text[sKb.caret++] = c;
}

static int kbRubOut(void) {
    const int len = (int)strlen(sKb.text);
    if (sKb.caret > len) {
        sKb.caret = len;
    }
    if (sKb.caret == 0) {
        return 0;
    }
    memmove(sKb.text + sKb.caret - 1, sKb.text + sKb.caret, (size_t)(len - sKb.caret + 1));
    sKb.caret--;
    return 1;
}

static int kbActions(int* acts) {
    int n = 0;
    acts[n++] = ACT_BACK; /* (at most five: Back, Paste, By address, Delete, OK) */
    if (sKb.layout != KEYS_NAME) {
        acts[n++] = ACT_PASTE;
    }
    if (sKb.layout == KEYS_NAME) {
        acts[n++] = ACT_SPACE;
        acts[n++] = ACT_SHIFT;
    }
#ifndef __EMSCRIPTEN__ /* (the browser: codes only) */
    if (sKb.purpose == KEYS_WATCH && sKb.layout != KEYS_NAME && portOnlineMenuHasRelay()) {
        acts[n++] = ACT_SWITCH; /* a room's code, or the host's address */
    }
#endif
    acts[n++] = ACT_DELETE;
    acts[n++] = ACT_OK;
    return n;
}

static int kbKeyCount(void) {
    return (int)strlen(kKeys[sKb.layout]);
}

static int kbRows(void) {
    return (kbKeyCount() + KEY_COLS - 1) / KEY_COLS;
}

/* key k's middle; the actions in a row of their own, wider */
static void kbAt(int k, f32* x, f32* y, f32* w) {
    const int keys = kbKeyCount();
    if (k < keys) {
        *x = KEY_X0 + (k % KEY_COLS) * KEY_W;
        *y = KEY_Y0 - (k / KEY_COLS) * (KEY_H + 4.0f);
        *w = KEY_W - 6.0f;
    } else {
        int acts[5];
        const int n = kbActions(acts);
        const f32 aw = (KEY_COLS * KEY_W) / n;
        *x = KEY_X0 - KEY_W / 2 + aw * (k - keys) + aw / 2;
        *y = KEY_Y0 - kbRows() * (KEY_H + 4.0f) - 6.0f;
        *w = aw - 8.0f;
    }
}

static char kbChar(int k) {
    char c = kKeys[sKb.layout][k];
    if (sKb.layout == KEYS_NAME && sKb.shift && c >= 'A' && c <= 'Z') {
        c = (char)(c - 'A' + 'a');
    }
    return c;
}

static void kbOpen(int layout, int purpose, const char* text) {
    memset(&sKb, 0, sizeof(sKb));
    sKb.open = 1;
    sKb.layout = layout;
    sKb.purpose = purpose;
    sKb.max = layout == KEYS_CODE ? PORT_ONLINE_CODE_LENGTH : layout == KEYS_NAME ? 24 : 63;
    if (text != NULL) {
        size_t i, n = 0;
        for (i = 0; text[i] != '\0' && (int)n < sKb.max; i++) {
            if (layout != KEYS_CODE || text[i] != '-') {
                sKb.text[n++] = text[i];
            }
        }
        sKb.text[n] = '\0';
    }
    if (purpose == KEYS_SET_PORT) {
        sKb.max = 5;
    }
    sKb.caret = (int)strlen(sKb.text);
}

/* where the caret is in the text as shown (kbShown's): the letter it is before, -1 none (a whole code, the
   caret after it) */
static int kbShownCaret(void) {
    if (sKb.layout == KEYS_CODE) {
        return sKb.caret >= PORT_ONLINE_CODE_LENGTH ? -1 : sKb.caret + (sKb.caret >= PORT_ONLINE_ROOM_HALF ? 1 : 0);
    }
    return sKb.caret; /* (at the end: the '_' after the text) */
}

/* the typed text as shown: a code with its dash and the places still to type */
static void kbShown(char* out, size_t size) {
    if (sKb.layout == KEYS_CODE) {
        char code[PORT_ONLINE_CODE_LENGTH + 2];
        int i, n = 0;
        for (i = 0; i < PORT_ONLINE_CODE_LENGTH; i++) {
            if (i == PORT_ONLINE_ROOM_HALF) {
                code[n++] = '-';
            }
            code[n++] = i < (int)strlen(sKb.text) ? sKb.text[i] : '_';
        }
        code[n] = '\0';
        if (portStreamerMode()) {
            /* (0.6.0's streamer mode: the letters typed as dots, the places still to type as they are) */
            for (i = 0; code[i] != '\0'; i++) {
                code[i] = code[i] == '-' || code[i] == '_' ? code[i] : '#'; /* (portStreamerCode's) */
            }
        }
        snprintf(out, size, "%s", code);
        return;
    }
    if (portStreamerMode() && sKb.layout != KEYS_NAME) {
        /* (an address typed: dots too, its shape kept) */
        char masked[160];
        snprintf(masked, sizeof(masked), "%s", sKb.text);
        portStreamerCode(masked, masked, sizeof(masked));
        snprintf(out, size, "%s_", masked);
        return;
    }
    snprintf(out, size, "%s_", sKb.text);
}

/* OK: what the keyboard was for; 1 when done (the keyboard closes) */
static int kbDone(void) {
    const size_t len = strlen(sKb.text);
    switch (sKb.purpose) {
        case KEYS_JOIN:
        case KEYS_WATCH:
            if ((sKb.layout == KEYS_CODE && len != PORT_ONLINE_CODE_LENGTH) || len == 0) {
                sAnswer = sKb.layout == KEYS_CODE ? "A room code has 8 letters and numbers." : "Type the host's address.";
                sAnswerN++;
                return 0;
            }
            /* the code or the address (a watcher: following the host's game) */
            portStateSyncWatchNext(sKb.purpose == KEYS_WATCH);
            if (!portStateSyncJoin(sKb.text)) {
                sAnswer = portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                sAnswerN++;
                return 0;
            }
            return 1;
        case KEYS_SET_NAME:
            if (len == 0) {
                sAnswer = "Type a name first.";
                sAnswerN++;
                return 0;
            }
            portOnlineMenuSetName(sKb.text);
            return 1;
        case KEYS_SET_PORT:
            if (atoi(sKb.text) < 1024 || atoi(sKb.text) > 65535) {
                sAnswer = "A port from 1024 to 65535.";
                sAnswerN++;
                return 0;
            }
            portOnlineMenuSetPort(atoi(sKb.text));
            return 1;
    }
    return 1;
}

static void kbType(char c) {
    const size_t len = strlen(sKb.text);
    if (sKb.purpose == KEYS_SET_PORT && (c < '0' || c > '9')) {
        return;
    }
    if ((int)len < sKb.max) {
        kbInsert(c);
        psndSFXOn((const char*)0x20005);
    }
}

int portPauseOnlineTakesStart(void) {
    return sKb.open || sConfirm; /* (Start is the keyboard's OK; a row's question waits for its second A) */
}

/* a room code from the clipboard (Paste, X) */
static void kbPaste(void) {
    char code[16];
    if (portOnlineMenuPaste(code, sizeof(code))) {
        snprintf(sKb.text, sizeof(sKb.text), "%s", code);
        sKb.caret = (int)strlen(sKb.text);
        psndSFXOn((const char*)0x20012);
        printf("[online] keyboard: a room code pasted\n");
        fflush(stdout);
    } else {
        sAnswer = "There's no room code on the clipboard.";
        sAnswerN++;
        psndSFXOn((const char*)0x20013);
    }
}

/* the mouse and touch on the keys: the one under the pointer selected, a click on it pressed */
static int kbPointer(void) {
    f32 gx, gy, kx, ky, kw;
    const int kind = portMenuPoint(&gx, &gy);
    int acts[5], k;
    const int total = kbKeyCount() + kbActions(acts);
    if (kind == 0) {
        return 0;
    }
    for (k = 0; k < total; k++) {
        kbAt(k, &kx, &ky, &kw);
        if (gx >= kx - kw / 2 && gx <= kx + kw / 2 && gy <= ky + KEY_H / 2 && gy > ky - KEY_H / 2) {
            if (k == sKb.key) {
                return kind == 1;
            }
            sKb.key = k;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

/* the keyboard's typing (port/include/port/menu_typing.h): the layout's letters
 * (in its case: a code's capitals, an address's small letters), Backspace,
 * Enter (OK) and Esc; 1 for OK, -1 to leave, else 0 */
static int kbTyped(int total) {
    char typed[80];
    int i, n;
    portMenuTypingFrame();
    n = portMenuTyped(typed, sizeof(typed));
    for (i = 0; i < n; i++) {
        char c = typed[i];
        if (c == '\n') {
            sKb.key = total - 1;
            return 1;
        }
        if (c == '\x1B') {
            psndSFXOn((const char*)0x20013);
            return -1;
        }
        if (c == '\b') {
            if (kbRubOut()) {
                psndSFXOn((const char*)0x20013);
            }
            continue;
        }
        if (sKb.layout == KEYS_CODE && c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        } else if (sKb.layout == KEYS_ADDRESS && c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        if ((c == ' ' && sKb.layout == KEYS_NAME) || (c != ' ' && strchr(kKeys[sKb.layout], c) != NULL) ||
            (sKb.layout == KEYS_NAME && c >= 'a' && c <= 'z')) {
            kbType(c);
        }
    }
    return 0;
}

static int kbMainFrame(WindowWork* wp);

/* each frame the keyboard is open: 1 while it stays (scripted runs: its text and caret said as they change) */
static int kbMain(WindowWork* wp) {
    static char sSaid[80] = "";
    char now[80];
    const int stays = kbMainFrame(wp);
    if (getenv("TTYD_INPUT") != NULL) {
        snprintf(now, sizeof(now), stays ? "'%s' caret %d" : "closed", sKb.text, sKb.caret);
        if (strcmp(now, sSaid) != 0) {
            snprintf(sSaid, sizeof(sSaid), "%s", now);
            printf("[online] keyboard: %s\n", now);
            fflush(stdout);
        }
    }
    return stays;
}

static int kbMainFrame(WindowWork* wp) {
    int acts[5];
    const int nActs = kbActions(acts);
    const int keys = kbKeyCount();
    const int total = keys + nActs;
    const int rows = kbRows();
    const int typed = kbTyped(total);
    int press = kbPointer() || (wp->buttonTrg & PAD_BUTTON_A) || typed > 0;
    if (typed < 0) {
        sKb.open = 0;
        return 0;
    }
    if (sKb.layout == KEYS_CODE && typed == 0 && strlen(sKb.text) == PORT_ONLINE_CODE_LENGTH &&
        strlen(sKb.text) != sKb.lastLen) {
        sKb.key = total - 1; /* a whole code: the hand on OK */
    }
    sKb.lastLen = strlen(sKb.text);
    if (wp->buttonTrg & PAD_BUTTON_START) {
        sKb.key = total - 1; /* OK */
        press = 1;
    }
    /* a console's keyboard: B rubs out (on no letters, leaves), Start is OK (above), Y a space where one goes,
       X pastes a room code, L and R move the caret (the hints under the keys) */
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        if (sKb.text[0] == '\0') {
            sKb.open = 0;
            return 0;
        }
        if (!kbRubOut()) {
            sKb.caret = (int)strlen(sKb.text); /* (the caret at the start: the last letter, as before) */
            kbRubOut();
        }
        return 1;
    }
    if ((wp->buttonTrg & PAD_BUTTON_Y) && sKb.layout == KEYS_NAME) {
        kbType(' ');
        return 1;
    }
    if ((wp->buttonTrg & PAD_BUTTON_X) && sKb.layout != KEYS_NAME) {
        kbPaste();
        return 1;
    }
    if (wp->buttonTrg & (PAD_TRIGGER_L | PAD_TRIGGER_R)) {
        const int len = (int)strlen(sKb.text);
        const int to = sKb.caret + ((wp->buttonTrg & PAD_TRIGGER_L) ? -1 : 1);
        if (to >= 0 && to <= len) {
            sKb.caret = to;
            psndSFXOn((const char*)0x20005);
        }
        return 1;
    }
    if (press) {
        if (sKb.key < keys) {
            kbType(kbChar(sKb.key));
        } else {
            switch (acts[sKb.key - keys]) {
                case ACT_PASTE:
                    kbPaste();
                    break;
                case ACT_SWITCH: {
                    /* a code or an address: the other keyboard, the hand on this key still */
                    int k2, acts2[6], n2;
                    sKb.layout = sKb.layout == KEYS_CODE ? KEYS_ADDRESS : KEYS_CODE;
                    sKb.max = sKb.layout == KEYS_CODE ? PORT_ONLINE_CODE_LENGTH : 63;
                    sKb.text[0] = '\0';
                    sKb.caret = 0;
                    sKb.lastLen = 0;
                    n2 = kbActions(acts2);
                    for (k2 = 0; k2 < n2; k2++) {
                        if (acts2[k2] == ACT_SWITCH) {
                            sKb.key = kbKeyCount() + k2;
                        }
                    }
                    psndSFXOn((const char*)0x20005);
                    break;
                }
                case ACT_BACK:
                    psndSFXOn((const char*)0x20013);
                    sKb.open = 0;
                    return 0;
                case ACT_SPACE:
                    kbType(' ');
                    break;
                case ACT_SHIFT:
                    sKb.shift = !sKb.shift;
                    psndSFXOn((const char*)0x20005);
                    break;
                case ACT_DELETE:
                    if (kbRubOut()) {
                        psndSFXOn((const char*)0x20013);
                    }
                    break;
                case ACT_OK:
                    psndSFXOn((const char*)0x20012);
                    if (kbDone()) {
                        sKb.open = 0;
                        return 0;
                    }
                    break;
            }
        }
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const int dir = (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1;
        if (sKb.key < keys) {
            const int row = sKb.key / KEY_COLS, inRow = row < rows - 1 ? KEY_COLS : keys - row * KEY_COLS;
            sKb.key = row * KEY_COLS + (sKb.key % KEY_COLS + dir + inRow) % inRow;
        } else {
            sKb.key = keys + (sKb.key - keys + dir + nActs) % nActs;
        }
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        const int dir = (wp->dirRep & DEMO_STICK_UP) ? -1 : 1;
        f32 x, y, w;
        int row = sKb.key < keys ? sKb.key / KEY_COLS : rows;
        int best = 0, k;
        f32 bestD = 1e9f;
        kbAt(sKb.key, &x, &y, &w);
        row = (row + dir + rows + 1) % (rows + 1);
        /* the nearest key in that row */
        for (k = 0; k < total; k++) {
            f32 kx, ky, kw;
            const int r = k < keys ? k / KEY_COLS : rows;
            if (r != row) {
                continue;
            }
            kbAt(k, &kx, &ky, &kw);
            if ((kx - x) * (kx - x) < bestD) {
                bestD = (kx - x) * (kx - x);
                best = k;
            }
        }
        sKb.key = best;
        psndSFXOn((const char*)0x20005);
    }
    /* the hand at the key */
    {
        f32 x, y, w;
        kbAt(sKb.key, &x, &y, &w);
        /* (pointing at the chosen key, a smaller hand in the gap so the key before it still reads; left of
           the row it stayed over the first key wherever the cursor was) */
        wp->helpTgtX = x - w / 2 - 5.0f; /* (0.55: at 0.7 its cuff still touched the letter before) */
        wp->helpTgtY = y + 6.0f;
        portPauseHandScale(0.55f);
    }
    return 1;
}

/* a filled box of colour c, its top-left at (x, y) */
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

/* text at (x, y) no wider than w: narrowed from s to fit, never below PORT_TEXT_SQUEEZE of its height (past
   that, smaller as a whole: never letters squashed thin); its width */
static f32 fitText(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* text, int right) {
    const f32 textWas = portButtonsGameTextScale(s); /* (a {A} in it: centred on the letters at s, button_markup.h) */
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 k = full * s > w ? w / full : s;
    const f32 h = portTextFitHeight(k, s);
    portTextFit(right ? "online-value" : "online-label", text, full * s, w, 1);
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, h, h}, c, "%s", text);
    portButtonsGameTextScale(textWas);
    return full * k;
}

static f32 centredText(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* text) {
    const f32 textWas = portButtonsGameTextScale(s);
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 k = full * s > w ? w / full : s;
    const f32 h = portTextFitHeight(k, s);
    portTextFit("online-centred", text, full * s, w, 1);
    winFontSet((Vec){x - full * k / 2, y, 0.0f}, (Vec){k, h, h}, c, "%s", text);
    portButtonsGameTextScale(textWas);
    return full * k;
}

static void kbDisp(WindowWork* wp, f32 x, f32 y) {
    static const char* const kTitles[] = {"Room code", "Address", "Your name"};
    int acts[5], k;
    const int keys = kbKeyCount();
    const int total = keys + kbActions(acts);
    char shown[96], game[96];
    winKirinukiGX(wp, 0, x + PANEL_X, y + STATUS_TOP, PANEL_W, 68.0f);
    winFontInit();
    fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 8.0f, 200.0f, 0.75f, kHeading,
            portTrGame(sKb.purpose == KEYS_SET_PORT ? "Port" : sKb.purpose == KEYS_WATCH && sKb.layout == KEYS_CODE
                                                                  ? "Room code to watch"
                                                                  : kTitles[sKb.layout]),
            0);
    kbShown(shown, sizeof(shown));
    gameText(shown, game, sizeof(game));
    {
        const f32 s = sKb.layout == KEYS_CODE ? 1.4f : 1.1f;
        const f32 w = centredText(x, y + STATUS_TOP - 26.0f, PANEL_W - 40.0f, s, kBlack, game);
        const f32 full = (f32)FontGetMessageWidth(game);
        const int at = kbShownCaret();
        if (at >= 0 && at < (int)strlen(game) && full > 0.0f) {
            /* the caret (L and R move it): a bar under the letter it is before */
            char before[96];
            f32 x0, x1;
            const f32 k = w / full;
            snprintf(before, sizeof(before), "%.*s", at, game);
            x0 = (f32)FontGetMessageWidth(before) * k;
            snprintf(before, sizeof(before), "%.*s", at + 1, game);
            x1 = (f32)FontGetMessageWidth(before) * k;
            box(x - w / 2 + x0, y + STATUS_TOP - 26.0f - 24.0f * s, x1 - x0, 3.0f, kHeading);
        }
    }
    winKirinukiGX(wp, 0, x + PANEL_X, y + KEY_Y0 + KEY_H / 2 + 10.0f, PANEL_W,
                  (kbRows() + 1) * (KEY_H + 4.0f) + 26.0f);
    for (k = 0; k < total; k++) {
        f32 kx, ky, kw;
        const int sel = k == sKb.key;
        char label[16];
        kbAt(k, &kx, &ky, &kw);
        /* the kit's key (port/ui_kit.h): one palette with the other pages' keys */
        portUiKey(x + kx - kw / 2, y + ky + KEY_H / 2, kw, KEY_H, sel, 0xFF);
        winFontInit();
        if (k < keys) {
            label[0] = kbChar(k);
            label[1] = '\0';
            centredText(x + kx, y + ky + 11.0f, kw - 4.0f, 0.9f, kBlack, label);
        } else {
            const int a = acts[k - keys];
            const char* name =
                portTrGame(a == ACT_SWITCH && sKb.layout == KEYS_ADDRESS ? "By code" : kActNames[a]);
            centredText(x + kx, y + ky + 10.0f, kw - 8.0f, 0.75f,
                        a == ACT_SHIFT && sKb.shift ? kHeading : kBlack, name);
        }
    }
}

/* --- the room list (a page of its own) --- */

static struct {
    int open;
    int row; /* 0 Refresh, then the rooms */
    int top;
} sList;
#define LIST_VISIBLE ((int)(6.0f / GROW + 0.001f))
/* the list's row i (0 Refresh, then the rooms from the view's first): its text's top */
static f32 listRowY(int i) {
    return i == 0 ? 68.0f : ROW_Y0 - (i - 1 - sList.top) * ROW_STEP;
}

static int listMain(WindowWork* wp) {
    const int n = portOnlineMenuListCount();
    const int was = sList.row;
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int press = (wp->buttonTrg & PAD_BUTTON_A) != 0;
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        sList.open = 0;
        return 0;
    }
    if (kind != 0) { /* the row under the pointer */
        int i;
        for (i = 0; i <= n; i++) {
            const f32 ry = listRowY(i) - 8.0f;
            if (i > 0 && (i - 1 < sList.top || i - 1 >= sList.top + LIST_VISIBLE)) {
                continue;
            }
            if (gx >= ROW_X - 16.0f && gx <= VALUE_X + 8.0f && gy <= ry + ROW_STEP / 2 && gy > ry - ROW_STEP / 2) {
                if (i == sList.row) {
                    press |= kind == 1;
                } else {
                    sList.row = i;
                }
                break;
            }
        }
    }
    if (press) {
        psndSFXOn((const char*)0x20012);
        if (sList.row == 0) {
            portStateSyncListRefresh();
        } else {
            char code[16], name[32];
            int players;
            if (portOnlineMenuListGet(sList.row - 1, code, sizeof(code), name, sizeof(name), &players)) {
                /* a player: the guest's place, or player 3 or 4's when it's taken (the relay says) */
                portStateSyncWatchNext(0);
                if (!portStateSyncJoin(code)) {
                    sAnswer = portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                    sAnswerN++;
                }
                sList.open = 0;
                return 0;
            }
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        sList.row = (sList.row + n) % (n + 1);
    } else if (wp->dirRep & DEMO_STICK_DOWN) {
        sList.row = (sList.row + 1) % (n + 1);
    }
    if (sList.row > n) {
        sList.row = n;
    }
    if (sList.row != was) {
        psndSFXOn((const char*)0x20005);
    }
    if (sList.row > 0) {
        if (sList.row - 1 < sList.top) {
            sList.top = sList.row - 1;
        }
        if (sList.row - 1 >= sList.top + LIST_VISIBLE) {
            sList.top = sList.row - LIST_VISIBLE;
        }
    }
    wp->helpTgtX = ROW_X - 24.0f;
    wp->helpTgtY = listRowY(sList.row);
    return 1;
}

static void listDisp(WindowWork* wp, f32 x, f32 y) {
    const int state = portOnlineMenuListState();
    const int n = portOnlineMenuListCount();
    const int online = portOnlineMenuListOnline();
    char text[160];
    int i;
    winKirinukiGX(wp, 0, x + PANEL_X, y + STATUS_TOP, PANEL_W, 58.0f);
    winFontInit();
    fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 8.0f, 300.0f, 0.9f, kHeading, portTrGame("Open rooms"), 0);
    if (online >= 0) {
        snprintf(text, sizeof(text), portTrGame("Players online: %d"), online);
        fitText(x + PANEL_X + PANEL_W - 20.0f, y + STATUS_TOP - 10.0f, 220.0f, 0.75f, kGrey, text, 1);
    }
    {
        const char* say = state == PORT_ROOM_LIST_LOADING      ? "Looking for rooms..."
                          : state == PORT_ROOM_LIST_OLD_RELAY ? "The room list isn't on this relay yet."
                          : state == PORT_ROOM_LIST_FAILED    ? "The room list couldn't be reached."
                          : n == 0 && online > 0
                                ? "No open rooms for your region right now (others may be private or another region)."
                          : n == 0 ? "No open rooms right now. Host one with List my room on."
                                   : "Anyone can join a listed room: {A} joins.";
        fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 34.0f, PANEL_W - 40.0f, 0.7f, kBlack, portTrGame(say), 0);
    }
    /* Refresh, then the rooms */
    winKirinukiGX(wp, 0, x + PANEL_X, y + 78.0f, PANEL_W, 176.0f);
    winFontInit();
    fitText(x + ROW_X, y + listRowY(0), 200.0f, 0.8f * GROW, sList.row == 0 ? kBlack : kGrey, portTrGame("Refresh"), 0);
    for (i = sList.top; i < n && i < sList.top + LIST_VISIBLE; i++) {
        char code[16], name[32], gname[40], shownCode[16];
        int players;
        const f32 ry = y + listRowY(i + 1);
        const GXColor c = sList.row == i + 1 ? kBlack : kGrey;
        if (!portOnlineMenuListGet(i, code, sizeof(code), name, sizeof(name), &players)) {
            break;
        }
        gameText(name[0] != '\0' ? name : "?", gname, sizeof(gname));
        if (portStreamerMode()) {
            snprintf(text, sizeof(text), "%s", portTrGame("A room open to anyone")); /* (streamer mode: no names) */
        } else {
            snprintf(text, sizeof(text), portTrGame("%s's room"), gname);
        }
        fitText(x + ROW_X, ry, 230.0f, 0.8f * GROW, c, text, 0);
        snprintf(shownCode, sizeof(shownCode), "%.4s-%.4s", code, code + 4);
        portStreamerCode(shownCode, shownCode, sizeof(shownCode)); /* (streamer mode: dots) */
        fitText(x + 60.0f, ry, 110.0f, 0.7f * GROW, c, shownCode, 0);
        if (portOnlineMenuListMax(i) > 2) {
            snprintf(text, sizeof(text), "%d/%d", players, portOnlineMenuListMax(i)); /* "1/4": playing, places */
        } else {
            snprintf(text, sizeof(text), portTrGame(players == 1 ? "%d player" : "%d players"), players);
        }
        fitText(x + VALUE_X, ry, 90.0f, 0.75f * GROW, c, text, 1);
    }
}

/* --- the party games' picture menu (a page of its own) --- */

#define GRID_COLS 4
#define GRID_W 120.0f
#define GRID_H 78.0f
#define GRID_X0 (-180.0f) /* the first tile's middle */
/* (the tiles' panel starts under the header's: at 70 its top ran over the Party header) */
#define GRID_Y0 40.0f

static struct {
    int open;
    int at; /* the tile: 0..PORT_PARTY_GAMES - 1 */
} sGrid;

static int gridPick(int i) {
    return PORT_PICK_VERSUS + i;
}

static void gridAt(int i, f32* x, f32* y) {
    *x = GRID_X0 + (i % GRID_COLS) * GRID_W;
    *y = GRID_Y0 - (i / GRID_COLS) * GRID_H;
}

static const char* choose(int pick, int arg, int* ok);

static int gridMain(WindowWork* wp) {
    const int n = PORT_PARTY_GAMES;
    const int was = sGrid.at;
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int press = (wp->buttonTrg & PAD_BUTTON_A) != 0;
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        sGrid.open = 0;
        return 0;
    }
    if (kind == 1 && getenv("TTYD_INPUT") != NULL) { /* scripted runs (tests): where a click or tap came in */
        printf("[online] pictures: a %s at %.0f, %.0f (the cursor on %d)\n", portMenuPointMouse() ? "click" : "tap",
               gx, gy, sGrid.at);
        fflush(stdout);
    }
    if (kind != 0) {
        int i;
        for (i = 0; i < n; i++) {
            f32 x, y;
            gridAt(i, &x, &y);
            if (gx >= x - GRID_W / 2 + 4.0f && gx <= x + GRID_W / 2 - 4.0f && gy <= y + GRID_H / 2 - 4.0f &&
                gy > y - GRID_H / 2 + 4.0f) {
                /* a picture is a button: a click or a tap on any of them picks it at once (one not under the
                   cursor only moved the cursor, so a click there did nothing: the mouse's hover had left the
                   cursor on the picture under the row clicked to open the page, grad_online_party_in_mouse);
                   the pointer passing over one moves the cursor to it */
                sGrid.at = i;
                press |= kind == 1;
                break;
            }
        }
    }
    if (press) {
        psndSFXOn((const char*)0x20012);
        if (gridPick(sGrid.at) == PORT_PICK_DM) { /* who commands: the next list */
            sGrid.open = 0;
            sSub = SUB_DM;
            sRow = sTop = 0;
            return 0;
        }
        if (gridPick(sGrid.at) == PORT_PICK_BOSS_RUSH) { /* where it begins: the next list */
            sGrid.open = 0;
            sSub = SUB_RUSH;
            sRow = sTop = 0;
            sWasKind = -1;
            sWasArg = -1;
            return 0;
        }
        {
            int ok = 0;
            sAnswer = choose(gridPick(sGrid.at), 0, &ok);
            sAnswerN++;
            if (ok) {
                sGrid.open = 0; /* (the answer stays in the help box) */
                return 0;
            }
        }
    } else if (wp->dirRep & DEMO_STICK_LEFT) {
        sGrid.at = (sGrid.at + n - 1) % n;
    } else if (wp->dirRep & DEMO_STICK_RIGHT) {
        sGrid.at = (sGrid.at + 1) % n;
    } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
        const int rows = (n + GRID_COLS - 1) / GRID_COLS;
        int r = sGrid.at / GRID_COLS, c = sGrid.at % GRID_COLS;
        r = (r + ((wp->dirRep & DEMO_STICK_UP) ? rows - 1 : 1)) % rows;
        sGrid.at = r * GRID_COLS + c < n ? r * GRID_COLS + c : n - 1;
    }
    if (sGrid.at != was) {
        psndSFXOn((const char*)0x20005);
        sAnswer = NULL;
    }
    {
        f32 x, y;
        gridAt(sGrid.at, &x, &y);
        wp->helpTgtX = x - GRID_W / 2 - 6.0f;
        wp->helpTgtY = y + 10.0f;
    }
    return 1;
}

static void gridDisp(WindowWork* wp, f32 x, f32 y) {
    int i;
    winKirinukiGX(wp, 0, x + PANEL_X, y + STATUS_TOP, PANEL_W, 48.0f);
    winFontInit();
    fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 8.0f, 300.0f, 0.9f, kHeading, portTrGame("Party"), 0);
    fitText(x + PANEL_X + PANEL_W - 20.0f, y + STATUS_TOP - 12.0f, 260.0f, 0.65f, kGrey,
            portTrGame("Everyone goes straight in. No save needed."), 1);
    winKirinukiGX(wp, 0, x + PANEL_X, y + GRID_Y0 + GRID_H / 2 + 6.0f, PANEL_W, 2 * GRID_H + 14.0f);
    {
        /* every tile's name one size: the longest's fit (each fitted alone, Tattle-card duel and Dungeon
           master came out smaller than the rest), as tall as can be, narrowed across past that */
        f32 k = 0.65f;
        for (i = 0; i < PORT_PARTY_GAMES; i++) {
            const f32 full = (f32)FontGetMessageWidth(portTrGame(portTogetherPickName(gridPick(i))));
            if (full * k > GRID_W - 28.0f) {
                k = (GRID_W - 28.0f) / full;
            }
        }
        k = k < 0.5f ? 0.5f : k;
        for (i = 0; i < PORT_PARTY_GAMES; i++) {
            f32 tx, ty;
            const int sel = i == sGrid.at;
            const int pick = gridPick(i);
            const char* name = portTrGame(portTogetherPickName(pick));
            const f32 full = (f32)FontGetMessageWidth(name);
            const f32 kx = full * k > GRID_W - 28.0f ? (GRID_W - 28.0f) / full : k;
            gridAt(i, &tx, &ty);
            portUiKey(x + tx - GRID_W / 2 + 5.0f, y + ty + GRID_H / 2 - 5.0f, GRID_W - 10.0f, GRID_H - 10.0f, sel,
                      0xFF);
            /* (the icon stands on its foot: low and smaller, inside its tile above the name; at 1.0 from
               the middle the hammer poked out of the top) */
            iconDispGx(&(Vec){x + tx, y + ty - 8.0f, 0.0f}, ICON_DISP_2D,
                       itemDataTable[portTogetherPickItem(pick)].icon_id, sel ? 0.8f : 0.7f);
            winFontInit();
            /* (every game is available: black ink; the name inside the tile's rounded corners, its descenders
               clear of the bottom edge: "Quiz party"'s touched it 4 lower) */
            winFontSet((Vec){x + tx - full * kx / 2.0f, y + ty - 12.0f, 0.0f}, (Vec){kx, k, k}, kBlack, "%s", name);
        }
    }
}

/* --- how multiplayer works (a page of its own, the "?" row) ---
 * Three pages, left and right (a tap: the next): on one screen in two, then online. Each line a picture (the
 * game's faces and menu icons) and a sentence of the launcher's help page (launcher_onboard.cpp), the same
 * English, so one translation serves both. */

typedef struct HelpLine {
    int icon;
    const char* text;
} HelpLine;

static const HelpLine kHelpCouch[] = {
    {ICON_212, "Press {PADSTART} on a controller to join: it takes the next free seat."},
    {ICON_1A4, "1P is Mario, 2P the partner (Luigi in Brothers mode), 3P and 4P companions."},
    {ICON_19E, "Players 2-4's {START} opens their own card: character, Who's who, emotes, controls."},
    {ICON_1A3, "Mario's {START} opens the full Start menu and pauses everyone."},
    {ICON_1A6, "Hold {Z} for the emote wheel: the stick points, let go to show it."},
    {ICON_155, "Who's who swaps seats, at the next calm moment."},
    {ICON_1A7, "No one of yours in a battle? You're in the audience: cheer, and throw gifts or rocks."},
    {ICON_1AE, "The camera follows Mario: anyone who wanders off comes back to his side."},
};
static const HelpLine kHelpOnline[] = {
    {ICON_19E, "Host a room: you get a code to read out, or copy the invite link."},
    {ICON_155, "Join by code: Online, then Join by code, and type your friend's code."},
    {ICON_1A3, "The host's rules: everyone plays the host's adventure and settings; the host is Mario."},
    {ICON_1AF, "Your game keeps a copy of the host's save: keep it as a file of your own next time."},
    {ICON_034, "Leave the room any time: each of you goes on alone with what you have."},
};
#define HELP_PAGES 3

static struct {
    int open;
    int page; /* 0, 1: on one screen; 2: online */
} sHelpPage;

static const HelpLine* helpLines(int page, int* n) {
    if (page == 2) {
        *n = (int)(sizeof(kHelpOnline) / sizeof(kHelpOnline[0]));
        return kHelpOnline;
    }
    *n = 4;
    return kHelpCouch + page * 4;
}

static int helpMain(WindowWork* wp) {
    f32 gx, gy;
    const int was = sHelpPage.page;
    const int kind = portMenuPoint(&gx, &gy);
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        sHelpPage.open = 0;
        return 0;
    }
    if (kind == 1) {
        /* a tap on the heading: its half; below it, the next page */
        if (gy > STATUS_TOP - 40.0f && gy <= STATUS_TOP) {
            sHelpPage.page = gx < 0.0f ? (sHelpPage.page == 0 ? 1 : 0) : 2;
        } else {
            sHelpPage.page = (sHelpPage.page + 1) % HELP_PAGES;
        }
    } else if (wp->dirRep & DEMO_STICK_LEFT) {
        sHelpPage.page = (sHelpPage.page + HELP_PAGES - 1) % HELP_PAGES;
    } else if ((wp->dirRep & DEMO_STICK_RIGHT) || (wp->buttonTrg & PAD_BUTTON_A)) {
        sHelpPage.page = (sHelpPage.page + 1) % HELP_PAGES;
    }
    if (sHelpPage.page != was) {
        psndSFXOn((const char*)0x20005);
    }
    wp->helpTgtX = PANEL_X - 6.0f;
    wp->helpTgtY = STATUS_TOP - 12.0f;
    return 1;
}

static void helpDisp(WindowWork* wp, f32 x, f32 y) {
    const f32 top = y + STATUS_TOP - 46.0f;
    const f32 textX = x + ROW_X + 30.0f, textW = PANEL_W - 80.0f;
    const f32 gap = sHelpPage.page == 2 ? 4.0f : 12.0f; /* (between two notes) */
    static char sLines[4][PORT_PAUSE_WRAP_LINE];
    char pos[16];
    int n, i, total = 0, k;
    f32 s = 0.58f * GROW, ry;
    const HelpLine* lines = helpLines(sHelpPage.page, &n);
    /* every note whole, each on as many lines as it takes (a translation's longer): the page's notes at
       0.58 (times Large text's growth, text_scale.h), smaller (to 0.5) only when all their lines would run
       past the box */
    for (k = 0; k < 5; k++) {
        total = 0;
        for (i = 0; i < n; i++) {
            const int c = portPauseWrapLines(portTrGame(lines[i].text), textW, s, sLines, 4);
            total += c < 2 ? 2 : c; /* (the icon's height: two lines) */
        }
        if ((f32)total * 17.0f * s / 0.58f + (f32)(n - 1) * gap <= 186.0f || s <= 0.5f) {
            break;
        }
        s = s * 0.88f < 0.5f ? 0.5f : s * 0.88f;
    }
    /* the heading: the two halves, the one shown dark; where in them */
    winKirinukiGX(wp, 0, x + PANEL_X, y + STATUS_TOP, PANEL_W, 40.0f);
    winFontInit();
    fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 8.0f, 220.0f, 0.8f, sHelpPage.page < 2 ? kHeading : kGrey,
            portTrGame("On one screen"), 0);
    fitText(x + PANEL_X + PANEL_W - 60.0f, y + STATUS_TOP - 8.0f, 180.0f, 0.8f, sHelpPage.page == 2 ? kHeading : kGrey,
            portTrGame("Online"), 1);
    snprintf(pos, sizeof(pos), "%d/%d", sHelpPage.page + 1, HELP_PAGES);
    fitText(x + PANEL_X + PANEL_W - 12.0f, y + STATUS_TOP - 12.0f, 40.0f, 0.55f, kGrey, pos, 1);
    winKirinukiGX(wp, 0, x + PANEL_X, top + 4.0f, PANEL_W, 196.0f);
    ry = top - 10.0f;
    for (i = 0; i < n; i++) {
        const int c = portPauseWrapLines(portTrGame(lines[i].text), textW, s, sLines, 4);
        const f32 step = 17.0f * s / 0.58f;
        iconDispGx(&(Vec){x + ROW_X + 4.0f, ry - 12.0f, 0.0f}, ICON_DISP_2D, (u16)lines[i].icon, 0.5f);
        winFontInit();
        for (k = 0; k < c; k++) {
            fitText(textX, ry - (f32)k * step, textW, s, kBlack, sLines[k], 0);
        }
        ry -= (f32)(c < 2 ? 2 : c) * step + gap;
    }
    /* (tests: the notes past the box's bottom, in its height's pixels) */
    portTextFitLines("online-help-page", portTrGame(lines[0].text), (int)(top - 10.0f - ry - gap), 186);
}

/* --- the rows --- */

static void addArg(int kind, const char* label, const char* note, int confirm, int arg) {
    if (sCount < MAX_ROWS) {
        sRows[sCount].kind = kind;
        sRows[sCount].label = label;
        sRows[sCount].note = note;
        sRows[sCount].confirm = confirm;
        sRows[sCount].arg = arg;
        sCount++;
    }
}

static void add(int kind, const char* label, const char* note, int confirm) {
    addArg(kind, label, note, confirm, 0);
}

static int selectable(int kind) {
    return kind != ROW_HEADING;
}

/* --- Settings rows on this page (0.6.0: every online option where online is met) ---
 * A ROW_SETTING row is the Settings page's own control (portSettingsControls: its label, note, kind, choices,
 * flags and Experimental tag), found by its key and only while the Settings page shows it; act() changes the same
 * value with the same locks and saves it as the page does. Nothing is kept here but the copy drawn. */
#define NOTE_MADE "\x01" /* a row's note made here, already the game's text (help shows it as it is) */
#define SET_ROWS 16
static PortSettingsControl sSetRows[SET_ROWS];
static char sSetNotes[SET_ROWS][700];
static int sSetCount;
static int sSetAllN = -1; /* the page's controls as last asked for; -1: asked again (the tab opened, a row changed) */

static const PortSettingsControl* settingControl(const char* key) {
    static PortSettingsControl sAll[1024];
    const int* v = portSettingsFind(key);
    int i;
    if (sSetAllN < 0) {
        sSetAllN = portSettingsControls(sAll, (int)(sizeof(sAll) / sizeof(sAll[0])));
    }
    for (i = 0; v != NULL && i < sSetAllN; i++) {
        if (sAll[i].value == v && sAll[i].kind >= 0 && sAll[i].kind <= 2) {
            return &sAll[i];
        }
    }
    return NULL;
}

/* the Settings row of key as a row here; 0 when the Settings page has none now (its feature off or not there) */
static int addSetting(const char* key) {
    const PortSettingsControl* c = settingControl(key);
    if (c == NULL || c->label == NULL || sSetCount >= SET_ROWS) {
        return 0;
    }
    sSetRows[sSetCount] = *c;
    if (c->experimental) {
        /* (the tag said in words, as the Settings page's help does) */
        char note[560];
        snprintf(note, sizeof(note), "%s", portTrGame(c->note != NULL ? c->note : c->label));
        snprintf(sSetNotes[sSetCount], sizeof(sSetNotes[0]), "%s%s %s", NOTE_MADE, note, portTrGame(PORT_UI_TAG_HELP));
        addArg(ROW_SETTING, c->label, sSetNotes[sSetCount], 0, sSetCount);
    } else {
        addArg(ROW_SETTING, c->label, c->note, 0, sSetCount);
    }
    sSetCount++;
    return 1;
}

static const PortSettingsControl* settingOf(const Row* r) {
    return r->kind == ROW_SETTING && r->arg >= 0 && r->arg < sSetCount ? &sSetRows[r->arg] : NULL;
}

/* why a Settings row can't change now (English), or NULL: the Settings page's own two locks */
static const char* settingLocked(const PortSettingsControl* c) {
    if (portConsoleAccurateLockedValue(c->flags, c->value)) {
        return "Console-accurate mode is on: rules that change play stay as the original's.";
    }
    return portSettingWhyLocked(c->value);
}

/* the online options that were only on the Settings page (Multiplayer > Online and its Experimental switches) */
static const char* const kMoreKeys[] = {"online_direct",  "online_lan_show", "cosmetic_others", "online_quality_icon",
                                        "watch_crowd",    "lab_online_own",  "lab_handoff",     "lab_succession",
                                        "lab_lua_party"};

static int moreCount(void) {
    int i, n = 0;
    for (i = 0; i < (int)(sizeof(kMoreKeys) / sizeof(kMoreKeys[0])); i++) {
        n += settingControl(kMoreKeys[i]) != NULL;
    }
    return n;
}

static void addMore(void) {
    if (moreCount() > 0) {
        add(ROW_MORE_PAGE, "More options...",
            "The connection, other players' colours and the online switches still being tested: the same ones as "
            "in Settings.",
            0);
    }
}

static void buildOptions(void) {
    int i;
    for (i = 0; i < (int)(sizeof(kMoreKeys) / sizeof(kMoreKeys[0])); i++) {
        addSetting(kMoreKeys[i]);
    }
}

/* the room code typed last (a code, not an address): 1 and it in out, without its dash; 0 none */
static int lastRoom(char* out, size_t size) {
    const char* last = portOnlineMenuLastTyped();
    size_t i, n = 0;
    if (last == NULL || strchr(last, '.') != NULL || strchr(last, ':') != NULL) {
        return 0;
    }
    for (i = 0; last[i] != '\0' && n + 1 < size; i++) {
        if (last[i] != '-') {
            out[n++] = last[i];
        }
    }
    out[n] = '\0';
    return n == PORT_ONLINE_CODE_LENGTH;
}

static int inRoom(void) {
    return portStateSyncOn() && portStateSyncPhase() != PORT_SYNC_OFF;
}

/* Brothers mode as the Settings page's one choice (brothers.cpp): 0 off, 1 Luigi beside Mario, 2 in the partner's
   place */
static int brothersChoice(void) {
    const int* partner = portSettingsFind("brothers_luigi_partner");
    if (!portBrothersSetting()) {
        return 0;
    }
    return partner != NULL && *partner ? 2 : 1;
}

/* a seat's part, English */
static const char* partName(int seat) {
    switch (portTogetherSeatPart(seat)) {
        case PORT_PART_MARIO: {
            /* (whoever is played: its player's Play as pick, another game's when they sit there, as the cards
               say it, player_menu_pc.c; "Mario" alone keeps his name) */
            const int pick = portStateSyncSeatPlayAs(seat);
            return pick >= 0 && portPick(pick) != NULL ? portPick(pick)->name : portPlayAsName();
        }
        case PORT_PART_LUIGI:
            return "Luigi";
        case PORT_PART_PARTNER:
            return "The partner";
        default:
            return seat == 3 ? "Companion" : "Second companion";
    }
}

/* the same as a label in a line ("Mario: ..., Partner: ..."): never "The partner" halfway through */
static const char* partLabel(int seat) {
    return portTogetherSeatPart(seat) == PORT_PART_PARTNER ? "Partner" : partName(seat);
}

static int sMark; /* Who's who: the seat chosen first (a swap's other seat next), 0 none */

static int serviceFailed(void) {
    return portStateSyncPhase() == PORT_SYNC_FAILED && !strcmp(portStateSyncNote(), PORT_SYNC_NO_SERVICE);
}

static void buildMain(void) {
    char who[64];
    int seat;
    if (serviceFailed()) {
        /* (the online service can't be reached: said in the status above; never a wait without end) */
        add(ROW_RETRY, "Try again", PORT_SYNC_NO_SERVICE, 0);
        add(ROW_GIVE_UP, "Back", "Play on this computer: the room is let go.", 0);
    }
    if (portStateSyncPhase() == PORT_SYNC_FAILED || portOnlineJoinSlow()) {
        /* a join that failed or takes long: the way forward first (the status above says which step) */
#ifndef __EMSCRIPTEN__
        if (portOnlineRefusedNewer()) {
            add(ROW_UPDATE, "Check for updates",
                "Your friend's Paper Cut is newer: {A} asks for the newest version. Once it's found, {A} opens "
                "Settings, General, where New version downloads it.",
                0);
        }
#endif
        add(ROW_DIAG, "Copy diagnostics",
            "A short text about this connection for a report: your build, the join's steps, the last online lines "
            "(no names, no room code). Only to the clipboard: nothing is sent anywhere.",
            0);
    }
    {
        /* an invite link that came (invite.cpp): its room first, asked, never joined by itself */
        static char sInvite[16];
        if (!inRoom() && portOnlinePeekInvite(sInvite, sizeof(sInvite))) {
            add(ROW_INVITE, "Join the invite's room", "An invite link came for this room: join it.", 0);
        }
    }
    {
        /* the room this game was in when it closed without a Leave (a crash, the system ending it): offered
           for 15 minutes, never joined by itself (statesync_pc.c portStateSyncResumeOffer) */
        int hosted = 0;
        if (!inRoom() && portStateSyncResumeOffer(NULL, 0, &hosted)) {
            if (hosted) {
                add(ROW_RESUME, "Open your room again",
                    "The game closed while you hosted: the same code, and your friends come back to their seats.", 0);
            } else {
                add(ROW_RESUME, "Rejoin the room",
                    "The game closed while you were in this room: back in it, in your seat.", 0);
            }
            add(ROW_RESUME_NO, "Forget that room", "It isn't offered again.", 0);
        }
    }
    if (portTogetherSeatAsked(who, sizeof(who), &seat)) {
        add(ROW_ASKED_YES, "Swap seats: yes", "Another player asks for your seat: yours becomes theirs.", 0);
        add(ROW_ASKED_NO, "Swap seats: no", "You keep your seat.", 0);
    }
    /* (no row for the adventure: co-op is on by default, a controller's {PADSTART} joins, and a room's guests
       come into the host's adventure by themselves; together_aurora.c) */
    add(ROW_BROTHERS, "Brothers mode",
        "Player 2 plays Luigi: beside Mario, or in the partner's place (just Mario and Luigi). Online, the host's.",
        0);
    /* (next, in sight on every screen: hosting, joining by code or address, the room list, invites) */
    add(ROW_INVITE_PAGE, "Online...",
        inRoom() ? "The room's code, the invite link, and leaving."
                 : "Host a room or join one: by code, from the room list, or by address.",
        0);
    if (inRoom() && portStreamerMode() && portStateSyncCode()[0] != '\0') {
        /* (streamer mode: the code isn't shown, so the way to invite is here, in sight) */
        add(ROW_COPY_LINK, "Copy invite link",
            "A papercut:// link to the clipboard: it opens Paper Cut on this room. Streamer mode keeps it off the "
            "screen.",
            0);
    }
    if (!inRoom() && portOnlineMenuHasRelay() && portLabOn("hub")) { /* (Labs: port/include/port/labs.h) */
        add(ROW_HUB_PAGE, "Hub lobbies...",
            "Walk Rogueport, Glitzville or the trophy room with up to 15 other players: emotes and set phrases, no "
            "battles.",
            0);
    }
    if (portFriendsCount() > 0) {
        add(ROW_FRIENDS_PAGE, "Friends...", "People you've played with online, remembered on this device: play "
                                            "with them again.",
            0);
    }
    if (portLabOn("online_party") || !inRoom()) { /* (online, the party games are a Lab) */
        add(ROW_PARTY, "Party...",
            portTogetherCanPick() ? "Versus, the raid boss, a boss rush, the quiz, card duels, bingo or a dungeon "
                                    "master: everyone goes straight in, no save needed."
                                  : "The host chooses what you play: you go straight in.",
            0);
    }
    if (inRoom() && ssNetIsHost() && portLabOn("online_own")) {
        /* (the host's pick for the room: everyone in their own adventure, or the host's together; Labs) */
        add(ROW_OWN_GAME, "Each in their own game",
            "Everyone plays their own adventure instead of yours together, the progress shared both ways. Off: "
            "your adventure together again.",
            0);
    }
    if (inRoom() && portStateSyncPhase() == PORT_SYNC_LINKED &&
        (portLuaPartyCount() > 0 || portLuaPartyNow(NULL, NULL) != PORT_LUA_PARTY_OFF)) {
        add(ROW_LUA_PAGE, "Mod party modes...",
            "Room modes from your Lua mods, such as tag or a coin rush. Every player needs the same mods.", 0);
    }
    add(ROW_SEATS, "Who's who...", "Who plays Mario, the partner and the companions, and swaps between you.", 0);
    add(ROW_MP_SETTINGS, "Multiplayer settings...",
        "Second player, players, colours, the camera, Brothers mode, duo moves and more.", 0);
    if (inRoom() && portStateSyncPhase() == PORT_SYNC_LINKED) {
        add(ROW_PLAYERS, "Players...",
            ssNetIsHost() ? "Everyone in the room: their seat, their computer and their connection. You can remove a "
                            "player."
                          : "Everyone in the room: their seat, their computer and their connection.",
            0);
        if (!ssNetIsHost()) {
            add(ROW_RULES, "Rules...", "The host's rule settings that differ from yours: the room plays on the host's.",
                0);
        } else if (ssNetRoom() && portLabOn("handoff")) {
            add(ROW_HANDOFF_PAGE, "Pass the room...",
                "Give the room to another player: they host from here, everyone keeps their seat, and you stay as a "
                "guest.",
                0);
        }
    }
    if (inRoom()) {
        add(ROW_LEAVE, "Leave the room", "Each of you goes on alone from here, with everything you have now.",
            portStateSyncPhase() == PORT_SYNC_LINKED);
    }
    add(ROW_HELP, "? How multiplayer works",
        "On one screen and online: joining, the seats, the cards, the audience, rooms and codes.", 0);
    add(ROW_TEAM_BONUS, "Team bonus",
        "When everyone in a turn lands their action command, a little extra Star Power. Two players or more.", 0);
    if (!inRoom() && portNotesOn()) {
        add(ROW_NOTES, "Paper notes...",
            "Leave a note where Mario stands for other players, and rate the ones they left in this room.", 0);
    }
    /* 0.6.0: the two other "play together" switches, here where playing together is: the Settings rows themselves
       (Multiplayer > Play together), in a room too, as the Settings page shows them there */
    addSetting("paper_echoes");
    addSetting("coop_pings");
}

/* 0.6.0: the rooms heard on this network (port/include/port/lan_find.h), listened for while this page is up;
   each a row, its host's name (streamer mode: a number), A joins it */
#ifndef __EMSCRIPTEN__
static char sLanLabels[PORT_LAN_ROOMS][48];

static void buildLan(void) {
    int i;
    portLanFindListen();
    add(ROW_HEADING, "On this network", NULL, 0);
    if (portLanFindCount() == 0) {
        add(ROW_LAN_NONE, "No rooms found yet",
            "Rooms hosted on this network appear here by themselves, when their host has Show my room on this "
            "network on.",
            0);
        return;
    }
    for (i = 0; i < portLanFindCount() && i < PORT_LAN_ROOMS; i++) {
        PortLanRoom room;
        if (!portLanFindGet(i, &room)) {
            break;
        }
        if (portStreamerMode() || room.name[0] == '\0') {
            snprintf(sLanLabels[i], sizeof(sLanLabels[i]), portTr("Room on this network %d"), i + 1);
        } else {
            /* (UTF-8, as the other rows' labels: the row's draw makes it the game's (portTrGame)) */
            snprintf(sLanLabels[i], sizeof(sLanLabels[i]), "%s", room.name);
        }
        addArg(ROW_LAN_ROOM, sLanLabels[i],
               !room.ok ? "Another version of Paper Cut or of the game: it can't be joined from here."
               : room.byAddress
                   ? "A room on this network, by address: {A} joins it."
                   : "A room on this network, through the online service: {A} joins it without its code.",
               0, i);
    }
}
#endif

static void buildInvite(void) {
    const int relay = portOnlineMenuHasRelay();
    if (inRoom()) {
        if (portStateSyncCode()[0] != '\0') {
            add(ROW_COPY_CODE, "Copy room code", "The room's code to the clipboard.", 0);
            add(ROW_COPY_LINK, "Copy invite link",
                "A papercut:// link to the clipboard: it opens Paper Cut on this room.", 0);
        }
        add(ROW_LEAVE, "Leave the room", "Each of you goes on alone from here, with everything you have now.",
            portStateSyncPhase() == PORT_SYNC_LINKED);
        add(ROW_GHOSTS, "See-through players",
            "The other players are drawn see-through, so they never hide you or the way ahead.", 0);
        if (portLabOn("streamer")) {
            add(ROW_STREAMER, "Streamer mode",
                "Room codes, addresses and other players' names are never on screen: invite with Copy invite link.", 0);
        }
        add(ROW_DIAG, "Copy diagnostics",
            "A short text about this connection for a report: your build, the join's steps, the last online lines "
            "(no names, no room code). Only to the clipboard: nothing is sent anywhere.",
            0);
        addMore();
        return;
    }
    if (serviceFailed()) {
        add(ROW_RETRY, "Try again", PORT_SYNC_NO_SERVICE, 0);
        add(ROW_GIVE_UP, "Back", "Play on this computer: the room is let go.", 0);
    }
    add(ROW_NAME, "Your name",
        "What the others see in the room: at first this computer's user name (or Player). Up to 24 letters.", 0);
    if (relay) {
        add(ROW_HOST, "Host a room", "Opens a room with a code to give your friends: up to four play.", 0);
        add(ROW_JOIN_CODE, "Join by code...", "Type the room code your friend gives you.", 0);
        {
            char last[16];
            if (lastRoom(last, sizeof(last))) {
                add(ROW_JOIN_LAST, "Last room", "The room you joined last: join it again.", 0);
            }
        }
        add(ROW_LIST, "Room list...", "The rooms open to anyone, and how many play online now.", 0);
    }
#ifndef __EMSCRIPTEN__ /* (the browser has no UDP: nothing found on its network) */
    if (portLabOn("lan_find")) {
        buildLan();
    }
#endif
    if (portLabOn("online_watch")) { /* (watching is a Lab) */
        add(ROW_WATCH, "Watch...",
#ifdef __EMSCRIPTEN__ /* (codes only: the browser reaches no address) */
        "Type a room code: your game follows the host's and watches their battles. You don't play, and your "
        "file isn't shared.",
#else
        "Type a room code or the host's address: your game follows the host's and watches their battles. You "
        "don't play, and your file isn't shared.",
#endif
        0);
    }
#ifndef __EMSCRIPTEN__ /* (the browser takes no connections: rooms through the relay only) */
    if (relay) {
        add(ROW_HEADING, "By address", NULL, 0);
    }
    add(ROW_HOST_ADDRESS, "Host by address",
        "Waits on your port: on the same network, or with the port forwarded or a VPN.", 0);
    add(ROW_JOIN_ADDRESS, "Join by address...", "Type the host's address (and :port when it isn't 47700).", 0);
#endif
    add(ROW_HEADING, "Options", NULL, 0);
    if (relay) {
        add(ROW_LIST_MINE, "List my room",
            "Rooms you host are in the room list: anyone can join them. Off, only those with the code can.", 0);
    }
#ifndef __EMSCRIPTEN__
    if (portLabOn("lan_find")) {
        add(ROW_LAN_SHOW, "Show my room on this network",
            "Rooms you host are listed on other Paper Cut games on the same network, to join without a code. Only "
            "your local network hears it, never the internet.",
            0);
    }
    add(ROW_PORT, "Port", "Hosting by address: the port others connect to.", 0);
#endif
    if (portLabOn("streamer")) {
        add(ROW_STREAMER, "Streamer mode",
            "Room codes, addresses and other players' names are never on screen: invite with Copy invite link.", 0);
    }
    add(ROW_GHOSTS, "See-through players",
        "The other players are drawn see-through, so they never hide you or the way ahead.", 0);
    add(ROW_DIAG, "Copy diagnostics",
        "A short text about this connection for a report: your build, the join's steps, the last online lines "
        "(no names, no room code). Only to the clipboard: nothing is sent anywhere.",
        0);
    addMore();
}

static void buildSeats(void) {
    char who[64];
    int seat;
    if (portTogetherSeatAsked(who, sizeof(who), &seat)) {
        add(ROW_ASKED_YES, "Swap seats: yes", "Another player asks for your seat: yours becomes theirs.", 0);
        add(ROW_ASKED_NO, "Swap seats: no", "You keep your seat.", 0);
    }
    for (seat = 1; seat <= PORT_SEATS; seat++) {
        addArg(ROW_SEAT, partName(seat),
               inRoom() && !ssNetIsHost()
                   ? "{A} asks for this seat: its player says yes or no. The swap happens at the next calm moment."
                   : "{A} on one seat, then {A} on another swaps them, at the next calm moment (in the field, "
                     "no scene or battle). An open seat: {PADSTART} on a controller joins.",
               0, seat);
    }
}

static void buildDm(void) {
    int seat;
    for (seat = 2; seat <= PORT_SEATS; seat++) {
        addArg(ROW_DM_SEAT, partName(seat),
               "This seat's player commands the bosses: on each of their turns, which move and on whom.", 0, seat);
    }
}

/* Players: the room's people, in player order (a guest sees the host, itself and those seated) */
static char sPlayerNames[SS_PLAYERS + 1][64];
static int sRemoveStep, sRemoveWho; /* the host: a removal asked for (A twice more), and whose */

static int playerShown(int p) {
    int s;
    if (p == 1) {
        return 1;
    }
    if (p == portStateSyncMe()) {
        return 1;
    }
    if (ssNetIsHost()) {
        return ssNetLinked(p);
    }
    for (s = 2; s <= PORT_SEATS; s++) {
        if (portStateSyncSeatPlayer(s) == p) {
            return 1;
        }
    }
    return 0;
}

static void buildPlayers(void) {
    static char sNotes[SS_PLAYERS + 1][512];
    int p;
    for (p = 1; p <= SS_PLAYERS; p++) {
        const char* note;
        const char* title;
        if (!playerShown(p)) {
            continue;
        }
        portStateSyncPlayerNameShown(p, sPlayerNames[p], sizeof(sPlayerNames[p]));
        if (sPlayerNames[p][0] == '\0') {
            snprintf(sPlayerNames[p], sizeof(sPlayerNames[p]), "%s", portTrGame(p == 1 ? "The host" : "A player"));
        }
        note = ssNetIsHost() && p >= 2 ? "Their seat, their computer and their connection. {A} removes them from the "
                                         "room (asked twice)."
                                       : "Their seat, their computer and their connection.";
        /* the Playbill's title they wear (its id came in their PLAYER messages; named in this game's language) */
        title = portStateSyncPlayerTitleShown(p);
        if (title[0] != '\0') {
            char worn[160];
            snprintf(worn, sizeof(worn), portTrGame("Wearing the title %s."), title);
            snprintf(sNotes[p], sizeof(sNotes[p]), "%s%s %s", NOTE_MADE, worn, portTrGame(note));
            note = sNotes[p];
        }
        addArg(ROW_PLAYER, sPlayerNames[p], note, 0, p);
    }
}

/* the host hand-off: who takes the room (every guest but watchers); from Leave, the room's end for everyone too */
static void buildHandoff(void) {
    int p;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (!ssNetIsHost() || !ssNetLinked(p) || portStateSyncCoopPart(p) == PORT_COOP_PART_WATCH) {
            continue;
        }
        portStateSyncPlayerNameShown(p, sPlayerNames[p], sizeof(sPlayerNames[p]));
        if (sPlayerNames[p][0] == '\0') {
            snprintf(sPlayerNames[p], sizeof(sPlayerNames[p]), "%s", portTrGame("A player"));
        }
        addArg(ROW_HANDOFF_TO, sPlayerNames[p],
               sHandoffLeave ? "{A}: they host from here and everyone else plays on; you leave the room."
                             : "{A}: they host from here, everyone keeps their seat, and you stay as a guest.",
               0, p);
    }
    if (sHandoffLeave) {
        add(ROW_LEAVE_END, "End the room for everyone",
            "Each of you goes on alone from here, with everything you have now.", 1);
    }
}

/* Leave the room, the host's: someone can take the room (then it's asked who, Leave's pick) */
static int handoffOffered(void) {
    int p;
    for (p = 2; p <= SS_PLAYERS; p++) {
        if (portStateSyncHandoffCan(p, NULL)) {
            return 1;
        }
    }
    return 0;
}

/* Rules: the setting's name on the page (its control's label), its value as the page says it */
static const PortSettingsControl* ruleControl(const char* key) {
    static PortSettingsControl sControls[600];
    static int sN = -1;
    const int* v = portSettingsFind(key);
    int i;
    if (sN < 0) {
        sN = portSettingsControls(sControls, (int)(sizeof(sControls) / sizeof(sControls[0])));
    }
    for (i = 0; v != NULL && i < sN; i++) {
        if (sControls[i].value == v) {
            return &sControls[i];
        }
    }
    return NULL;
}

static void ruleValue(const PortSettingsControl* c, int v, char* out, size_t size) {
    if (c != NULL && c->kind == 0) {
        snprintf(out, size, "%s", portTrGame(v ? "On" : "Off"));
    } else if (c != NULL && c->kind == 1 && v >= 0 && v < c->count && c->choices != NULL && c->choices[v] != NULL) {
        snprintf(out, size, "%s", portTrGame(c->choices[v]));
    } else if (c != NULL && c->kind == 2 && c->format != NULL) {
        snprintf(out, size, c->format, v);
    } else {
        snprintf(out, size, "%d", v);
    }
}

static void buildRules(void) {
    const int n = portStateSyncRuleDiffs();
    int i;
    if (n == 0) {
        add(ROW_HEADING, "Same rules as yours.", NULL, 0);
        return;
    }
    add(ROW_HEADING, "Yours, then the host's", NULL, 0);
    for (i = 0; i < n; i++) {
        int own, host;
        const char* key = portStateSyncRuleDiffAt(i, &own, &host);
        const PortSettingsControl* c = ruleControl(key);
        addArg(ROW_RULE, c != NULL ? c->label : key,
               "The room plays on the host's while you're in it; yours come back when you leave.", 0, i);
    }
}

static void buildRush(void) {
    addArg(ROW_RUSH_FROM, "Start at",
           "Where the rush begins: from the start, at any boss, or with Paper Mario 64's bosses only (from Jr. "
           "Troopa). Left and right choose.",
           0, 0);
    addArg(ROW_RUSH_GO, "Start the boss rush", "The story's bosses one after another, against the clock.", 0, 0);
}

/* --- 0.6.0: hub lobbies (port/include/port/hub.h) and friends by code (port/include/port/online_social.h) --- */

static void buildHub(void) {
    int place;
    const int in = portHubState() == PORT_HUB_IN || portHubState() == PORT_HUB_JOINING;
    if (in) {
        add(ROW_HUB_EMOTES, "Emote...", "A word in a balloon over you, for everyone on this map.", 0);
        add(ROW_HUB_SAYS, "Say...", "A set phrase in a balloon over you, in each player's own language.", 0);
    }
    for (place = 0; place < PORT_HUB_PLACES; place++) {
        addArg(ROW_HUB_JOIN, portHubPlaceName(place),
               place == PORT_HUB_ROGUEPORT ? "Walk Rogueport's streets with other players: you see them on the map "
                                             "you're on. No battles together; each of you plays their own game."
               : place == PORT_HUB_GLITZVILLE
                   ? "Walk Glitzville with other players: you see them on the map you're on. No battles together; "
                     "each of you plays their own game."
                   : "Meet other players in the trophy room under Rogueport, each with their own trophies.",
               0, place);
    }
    if (portHubPlace() == PORT_HUB_TROPHY_ROOM) {
        add(ROW_HUB_GO, "Go to the trophy room", "Mario goes there now, from the field.", 0);
    }
    if (in) {
        add(ROW_HUB_LEAVE, "Leave the hub", "The others stop seeing you, and you them.", 0);
    }
    add(ROW_GHOSTS, "See-through players",
        "The other players are drawn see-through, so they never hide you or the way ahead.", 0);
}

static void buildHubEmotes(void) {
    int e;
    for (e = 0; e < PORT_HUB_EMOTES; e++) {
        addArg(ROW_HUB_EMOTE, portHubEmoteName(e), "Shown over you for a few seconds.", 0, e);
    }
}

static char sPhraseLabels[PORT_HUB_PHRASES][96];

static void buildHubSays(void) {
    int i;
    for (i = 0; i < PORT_HUB_PHRASES; i++) {
        int phrase, word;
        portHubPhraseOf(i, &phrase, &word);
        /* (in this language already, UTF-8: the rows' portTrGame finds no key and puts it in the game's encoding) */
        portNoteText(phrase, word, 0, sPhraseLabels[i], sizeof(sPhraseLabels[i]));
        addArg(ROW_HUB_SAY, sPhraseLabels[i], "Shown over you for a few seconds, in each player's own language.", 0,
               i);
    }
}

static char sFriendLabels[PORT_FRIENDS_MAX][48];

/* friend i's name as the page shows it (UTF-8: the rows put it in the game's font; streamer mode: "Friend N") */
static void friendLabel(int i, char* out, size_t size) {
    char code[16];
    int hosted;
    if (portStreamerMode() || !portFriendsGet(i, out, size, code, sizeof(code), &hosted)) {
        snprintf(out, size, portTr("Friend %d"), i + 1);
    }
}

static void buildFriends(void) {
    int i;
    for (i = 0; i < portFriendsCount() && i < PORT_FRIENDS_MAX; i++) {
        friendLabel(i, sFriendLabels[i], sizeof(sFriendLabels[i]));
        addArg(ROW_FRIEND, sFriendLabels[i], "Play with them again, send them an invite, or forget them.", 0, i);
    }
}

static void buildFriend(void) {
    char name[64], code[16];
    int hosted = 0;
    if (!portFriendsGet(sFriendAt, name, sizeof(name), code, sizeof(code), &hosted)) {
        return;
    }
    add(ROW_FRIEND_PLAY, hosted ? "Open your room again" : "Join their room",
        hosted ? "The same code as when you played: copy the invite link and send it, and they come back in."
               : "Their room's code from when you played: they need to have it open.",
        0);
    add(ROW_FRIEND_COPY, "Copy invite link",
        "A papercut:// link to that room, to the clipboard: send it to them (it never shows on screen).", 0);
    if (portOnlineMenuHasRelay()) {
        add(ROW_FRIEND_LETTER, "Write a letter...",
            portLettersCanWrite(sFriendAt)
                ? "A set phrase they read at the Mailbox SP. It waits for them a week."
                : "Their letters address comes when you play together in a room (both on Paper Cut 0.6.0 or newer).",
            0);
    }
    add(ROW_FRIEND_FORGET, "Forget", "Taken off this list (on this device only).", 1);
}

/* --- 0.6.0: a letter to a friend (port/include/port/letters.h): a paper note's phrase and word --- */

static void buildLetter(void) {
    if (sLetterAsked != NULL && portLettersSendAnswer() != NULL) {
        /* (the relay's answer came: in the help box as an action's answer) */
        sAnswer = portLettersSendAnswer();
        sAnswerN++;
        sLetterAsked = NULL;
    }
    add(ROW_LETTER_PHRASE, "Phrase", "Left and right (or {A}) choose the phrase.", 0);
    add(ROW_LETTER_WORD, "Word",
        portNotePhraseTakesWord(sLetterPhrase) ? "Left and right (or {A}) choose the word."
                                               : "This phrase takes no word.",
        0);
    add(ROW_LETTER_SEND, "Send", "To your friend's letters box: they read it at the Mailbox SP within a week.", 0);
}

/* the next word the page offers (dir +1 or -1) */
static int letterWordStep(int word, int dir) {
    const int n = portNoteWordCount();
    int i;
    for (i = 0; i < n; i++) {
        word = (word + dir + n) % n;
        if (portNoteWordOffered(word)) {
            return word;
        }
    }
    return word;
}

/* --- 0.6.0: Lua party modes (port/include/port/lua_mods.h) --- */

#define LUA_NOTES 16
static char sLuaNotes[LUA_NOTES][400]; /* the modes' rules, the results' texts: made notes */
static char sLuaTitle[128];            /* the last results' title, in the game's font (labelShown: as it is) */

/* a mod's own words (UTF-8) as a row's note: put in the game's font and marked made, so help shows them as they
   are (looked up to translate, every language's tr_miss listed the test mod's "Three seconds, then results.":
   grad_lua_party_look_de/es/fr/it) */
static const char* luaNote(char* out, size_t size, const char* utf8) {
    out[0] = NOTE_MADE[0];
    portTextForGame(utf8, out + 1, size - 1);
    return out;
}

static void buildLua(void) {
    const char* name = NULL;
    const int now = portLuaPartyNow(&name, NULL);
    const char* title;
    int stopped, rows, i;
    if (now != PORT_LUA_PARTY_OFF) {
        add(ROW_LUA_STOP, ssNetIsHost() ? "Stop the mode" : "The mode under way",
            ssNetIsHost() ? "Ends it for everyone, with no results." : "The host ends it, or its own rules do.", 0);
    }
    for (i = 0; i < portLuaPartyCount() && i < LUA_NOTES; i++) {
        /* (the mod's own words: UTF-8, put in the game's font as they are, never looked up to translate: its
           name by labelShown, its rules (none: its name) as a made note) */
        addArg(ROW_LUA_MODE, portLuaPartyName(i),
               luaNote(sLuaNotes[i], sizeof(sLuaNotes[i]),
                       portLuaPartyRules(i)[0] != '\0' ? portLuaPartyRules(i) : portLuaPartyName(i)),
               0, i);
    }
    if (portLuaPartyResults(&title, &stopped, &rows) > 0) {
        add(ROW_LUA_RESULTS, "Last results...", "How the last party mode ended.", 0);
    }
}

static char sResultNames[8][64];

static void buildLuaResults(void) {
    const char* title;
    int stopped, rows, i;
    portLuaPartyResults(&title, &stopped, &rows);
    portTextForGame(title != NULL ? title : "", sLuaTitle, sizeof(sLuaTitle)); /* (the mod's own words) */
    add(ROW_HEADING, sLuaTitle, NULL, 0);
    if (stopped || rows == 0) {
        add(ROW_HEADING, "Stopped: no results.", NULL, 0);
        return;
    }
    for (i = 0; i < rows && i < 8; i++) {
        int player;
        long long score;
        const char* text;
        if (!portLuaPartyResultRow(i, &player, &score, &text)) {
            break;
        }
        portStateSyncPlayerNameShown(player, sResultNames[i], sizeof(sResultNames[i]));
        if (sResultNames[i][0] == '\0') {
            snprintf(sResultNames[i], sizeof(sResultNames[i]), "%s", portTrGame(player == 1 ? "The host" : "A player"));
        }
        if (text[0] != '\0') {
            luaNote(sLuaNotes[i], sizeof(sLuaNotes[i]), text); /* (the mod's own words) */
        } else {
            snprintf(sLuaNotes[i], sizeof(sLuaNotes[i]), "%s%s", NOTE_MADE, sResultNames[i]);
        }
        addArg(ROW_LUA_RESULT, sResultNames[i], sLuaNotes[i], 0, i);
    }
}

/* the rows for now */
static void build(void) {
    int i;
    sCount = 0;
    sSetCount = 0;
    switch (sSub) {
        case SUB_OPTIONS:
            buildOptions();
            if (sCount == 0) { /* (its last row gone, a feature switched off elsewhere: the page before it) */
                sSub = SUB_INVITE;
                buildInvite();
            }
            break;
        case SUB_HUB:
            buildHub();
            break;
        case SUB_HUB_EMOTES:
            buildHubEmotes();
            break;
        case SUB_HUB_SAYS:
            buildHubSays();
            break;
        case SUB_FRIENDS:
            buildFriends();
            break;
        case SUB_FRIEND:
            buildFriend();
            break;
        case SUB_LETTER:
            buildLetter();
            break;
        case SUB_LUA:
            buildLua();
            break;
        case SUB_LUA_RESULTS:
            buildLuaResults();
            break;
        case SUB_INVITE:
            buildInvite();
            break;
        case SUB_SEATS:
            buildSeats();
            break;
        case SUB_DM:
            buildDm();
            break;
        case SUB_PLAYERS:
            buildPlayers();
            break;
        case SUB_HANDOFF:
            buildHandoff();
            break;
        case SUB_RULES:
            buildRules();
            break;
        case SUB_RUSH:
            buildRush();
            break;
        default:
            buildMain();
            break;
    }
    if (sCount == 0 && sSub != SUB_MAIN) {
        sSub = (sSub == SUB_LETTER)                              ? SUB_FRIEND
               : (sSub == SUB_LUA_RESULTS)                       ? SUB_LUA
               : (sSub == SUB_OPTIONS)                           ? SUB_INVITE
               : (sSub == SUB_HUB_EMOTES || sSub == SUB_HUB_SAYS) ? SUB_HUB
               : (sSub == SUB_FRIEND)                            ? SUB_FRIENDS
                                                                 : SUB_MAIN;
        sRow = sTop = 0;
        sWasKind = sWasArg = -1;
        build();
        return;
    }
    if (sCount <= 0) {
        sRow = sTop = 0;
        return;
    }
    /* the cursor on the same row as before: kind and arg (a seat, a player, a rule: rows of one kind told
       apart by their arg), the one it is on if that still matches; else the first row of that kind */
    if (sWasKind >= 0 && !(sRow >= 0 && sRow < sCount && sRows[sRow].kind == sWasKind &&
                           (sWasArg < 0 || sRows[sRow].arg == sWasArg))) {
        int kindAt = -1;
        for (i = 0; i < sCount; i++) {
            if (sRows[i].kind != sWasKind) {
                continue;
            }
            if (kindAt < 0) {
                kindAt = i;
            }
            if (sWasArg < 0 || sRows[i].arg == sWasArg) {
                kindAt = i;
                break;
            }
        }
        if (kindAt >= 0) {
            sRow = kindAt;
        }
    }
#ifndef __EMSCRIPTEN__
    {
        /* 0.6.0: a room heard on this network while the page is up, the cursor where it opened (no one has moved
           it: the first row): the cursor on the room, scrolled into view below. On a phone's page only three rows
           show, so the room came in out of view and A stayed on "Your name" (r62_mpfix5 in_touch, phone_land) */
        static int sLanRows;
        int lanRows = 0, firstRoom = -1, firstPick = -1;
        for (i = 0; i < sCount; i++) {
            if (sRows[i].kind == ROW_LAN_ROOM) {
                lanRows++;
                if (firstRoom < 0) {
                    firstRoom = i;
                }
            }
            if (firstPick < 0 && selectable(sRows[i].kind)) {
                firstPick = i;
            }
        }
        if (lanRows > sLanRows && firstRoom >= 0 && (sRow <= firstPick || sRow >= sCount)) {
            sRow = firstRoom;
            sWasKind = sRows[firstRoom].kind;
            sWasArg = sRows[firstRoom].arg;
            printf("[online] a room found on this network: the cursor on it\n");
            fflush(stdout);
        }
        sLanRows = lanRows;
    }
#endif
    {
        /* tests: $TTYD_ONLINE_ROW="Online...>Copy diagnostics", English labels joined by '>': the cursor put on
           each in turn, once, as it comes up (the script's A then chooses it, as a player's would) */
        static const char* sPath;
        static int sPathInit;
        if (!sPathInit) {
            sPathInit = 1;
            sPath = getenv("TTYD_ONLINE_ROW");
        }
        if (sPath != NULL && *sPath != '\0') {
            const char* end = strchr(sPath, '>');
            const size_t len = end != NULL ? (size_t)(end - sPath) : strlen(sPath);
            for (i = 0; i < sCount; i++) {
                if (sRows[i].label != NULL && strlen(sRows[i].label) == len && strncmp(sRows[i].label, sPath, len) == 0) {
                    sRow = i;
                    sWasKind = sRows[i].kind;
                    sWasArg = sRows[i].arg;
                    printf("[online] test: the cursor on '%.*s'\n", (int)len, sPath);
                    fflush(stdout);
                    sPath = end != NULL ? end + 1 : "";
                    break;
                }
            }
        }
    }
    if (sRow >= sCount) {
        sRow = 0;
    }
    while (sRow + 1 < sCount && !selectable(sRows[sRow].kind)) {
        sRow++;
    }
    sWasKind = sRows[sRow].kind;
    sWasArg = sRows[sRow].arg;
    if (sRow < sTop) {
        sTop = sRow;
    }
    if (sRow >= sTop + sVisible) {
        sTop = sRow - sVisible + 1;
    }
    if (sTop > 0 && sTop + sVisible > sCount) {
        sTop = sCount - sVisible < 0 ? 0 : sCount - sVisible;
    }
}

static void valueText(const Row* r, char* out, size_t size) {
    out[0] = '\0';
    switch (r->kind) {
        case ROW_NAME:
            gameText(portOnlineMenuName(), out, size);
            break;
        case ROW_LIST_MINE:
            snprintf(out, size, "%s", portTrGame(portOnlineMenuListMine() ? "On" : "Off"));
            break;
        case ROW_LAN_SHOW:
            snprintf(out, size, "%s", portTrGame(portLanFindShowMine() ? "On" : "Off"));
            break;
        case ROW_LAN_ROOM: {
            PortLanRoom room;
            if (portLanFindGet(r->arg, &room)) {
                snprintf(out, size, "%d/%d", room.players, room.max);
            }
            break;
        }
        case ROW_GHOSTS:
            snprintf(out, size, "%s", portTrGame(portStateSyncGhostSeeThrough() ? "On" : "Off"));
            break;
        case ROW_SETTING: {
            const PortSettingsControl* c = settingOf(r);
            if (c != NULL && c->value != NULL) {
                ruleValue(c, *c->value, out, size); /* (On / Off, the choice's name, the number: as Rules... shows them) */
            }
            break;
        }
        case ROW_OWN_GAME:
            snprintf(out, size, "%s", portTrGame(portStateSyncPick(NULL, NULL, NULL) < 0 ? "On" : "Off"));
            break;
        case ROW_TEAM_BONUS:
            snprintf(out, size, "%s", portTrGame(portTeamBonusOn() ? "On" : "Off"));
            break;
        case ROW_BROTHERS:
            /* (the Settings page's three: Off, beside Mario, the partner's place; brothers.cpp) */
            snprintf(out, size, "%s",
                     portTrGame(brothersChoice() == 2   ? "Partner's place"
                                : brothersChoice() == 1 ? "Beside Mario"
                                                        : "Off"));
            break;
        case ROW_PORT:
            snprintf(out, size, "%d", portOnlineMenuPort());
            break;
        case ROW_JOIN_LAST: {
            char code[16];
            if (lastRoom(code, sizeof(code))) {
                snprintf(out, size, "%.4s-%s", code, code + PORT_ONLINE_ROOM_HALF);
            }
            break;
        }
        case ROW_INVITE: {
            char code[16];
            if (portOnlinePeekInvite(code, sizeof(code))) {
                snprintf(out, size, "%.4s-%s", code, code + PORT_ONLINE_ROOM_HALF);
            }
            break;
        }
        case ROW_RESUME: {
            /* (whose room: the host's name; this player's own when it hosted) */
            char host[64];
            int hosted = 0;
            if (portStateSyncResumeOffer(host, sizeof(host), &hosted) && !hosted && host[0] != '\0') {
                gameText(host, out, size);
            }
            break;
        }
        case ROW_ASKED_YES: {
            int seat;
            portTogetherSeatAsked(out, size, &seat);
            break;
        }
        case ROW_INVITE_PAGE:
            if (portStateSyncCode()[0] != '\0') {
                portStreamerCode(portStateSyncCode(), out, size); /* (streamer mode: dots) */
            }
            break;
        case ROW_STREAMER:
            snprintf(out, size, "%s", portTrGame(portStreamerMode() ? "On" : "Off"));
            break;
        case ROW_HUB_PAGE:
            if (portHubState() == PORT_HUB_IN) {
                snprintf(out, size, "%s", portTrGame(portHubPlaceName(portHubPlace())));
            }
            break;
        case ROW_HUB_JOIN:
            if (portHubPlace() == r->arg && portHubState() == PORT_HUB_IN) {
                snprintf(out, size, portTrGame(portHubWalkers() == 1 ? "%d walker" : "%d walkers"), portHubWalkers());
            }
            break;
        case ROW_PARTY: {
            const int picked = portTogetherPicked();
            if (picked != PORT_PICK_NONE && picked != PORT_PICK_TOGETHER) {
                snprintf(out, size, "%s", portTrGame(portTogetherPickName(picked)));
            }
            break;
        }
        case ROW_PLAYER: {
            /* "2P  Windows  good" */
            static const char* const kOs[] = {"", "Windows", "Mac", "Linux", "iPhone or iPad", "Android", "Browser"};
            static const char* const kLink[] = {"", "good", "fair", "poor"};
            const int os = portStateSyncPlayerPlatform(r->arg);
            const int q = portStateSyncPlayerQuality(r->arg);
            int s, seat = r->arg == 1 ? 1 : 0;
            size_t n;
            for (s = 2; s <= PORT_SEATS && seat == 0; s++) {
                if (portStateSyncSeatPlayer(s) == r->arg && !portStateSyncSeatSub(s)) {
                    seat = s; /* (its own controller's: not the seat its second controller plays) */
                }
            }
            if (seat > 0) {
                snprintf(out, size, "%dP", seat);
            } else {
                snprintf(out, size, "%s", portTrGame("Watching"));
            }
            if (os > 0 && os < (int)(sizeof(kOs) / sizeof(kOs[0]))) {
                n = strlen(out);
                snprintf(out + n, size - n, "  %s", portTrGame(kOs[os]));
            }
            if (q > 0 && q <= 3) {
                /* (and the round trip measured here: the slowest tenth of the last 10 seconds) */
                const int ms = portOnlineLinkRttP90(r->arg == portStateSyncMe() ? 1 : r->arg);
                n = strlen(out);
                if (ms >= 0 && portStateSyncPlayerRtt(r->arg) >= 0) {
                    snprintf(out + n, size - n, "  %s %d ms", portTrGame(kLink[q]), ms);
                } else {
                    snprintf(out + n, size - n, "  %s", portTrGame(kLink[q]));
                }
                if (ssNetRoom()) {
                    /* (and its way: direct when the direct connection is up, port/online_ice.h; only for this
                       game's own links: the host's to each guest, a guest's to the host) */
                    const int me = portStateSyncMe();
                    const int link = ssNetIsHost() ? (r->arg != me ? r->arg : 0) : (r->arg == 1 || r->arg == me ? 1 : 0);
                    if (link > 0) {
                        n = strlen(out);
                        snprintf(out + n, size - n, ", %s", portTrGame(ssNetDirect(link) ? "direct" : "relay"));
                    }
                }
            }
            if (sRemoveStep > 0 && sRemoveWho == r->arg) {
                n = strlen(out);
                snprintf(out + n, size - n, "  %s", portTrGame("Remove?"));
            }
            break;
        }
        case ROW_RULE: {
            int own, host;
            char a[48], b[48];
            const char* key = portStateSyncRuleDiffAt(r->arg, &own, &host);
            const PortSettingsControl* c = key != NULL ? ruleControl(key) : NULL;
            if (key == NULL) {
                break;
            }
            ruleValue(c, own, a, sizeof(a));
            ruleValue(c, host, b, sizeof(b));
            {
                char to[8];
                portTextForGame(" > ", to, sizeof(to)); /* (the font's », not a bare '>': the pause book's ')') */
                snprintf(out, size, "%s%s%s", a, to, b);
            }
            break;
        }
        case ROW_UPDATE: {
            char v[48];
            const int st = portUpdateCheckState(v, sizeof(v));
            if (st == 1) {
                snprintf(out, size, "%s", portTrGame("Checking..."));
            } else if (st == 2) {
                snprintf(out, size, "%s", portTrGame("None found"));
            } else if (st == 3) {
                snprintf(out, size, portTrGame("Paper Cut %s is out"), v);
            }
            break;
        }
        case ROW_RULES: {
            const int n = portStateSyncRuleDiffs();
            if (n == 0) {
                snprintf(out, size, "%s", portTrGame("Same as yours"));
            } else {
                snprintf(out, size, "%d", n);
            }
            break;
        }
        case ROW_LUA_PAGE:
        case ROW_LUA_STOP: {
            const char* name = NULL;
            const int now = portLuaPartyNow(&name, NULL);
            if (now == PORT_LUA_PARTY_ASKING) {
                snprintf(out, size, "%s", portTrGame("Asking..."));
            } else if (now == PORT_LUA_PARTY_ON && name != NULL) {
                portTextForGame(name, out, size); /* (the mod's own words) */
            }
            break;
        }
        case ROW_LUA_MODE: {
            int index = -1;
            const int now = portLuaPartyNow(NULL, &index);
            if (index == r->arg && now != PORT_LUA_PARTY_OFF) {
                snprintf(out, size, "%s", portTrGame(now == PORT_LUA_PARTY_ASKING ? "Asking..." : "Playing"));
            } else {
                snprintf(out, size, portTrGame("%d+ players"), portLuaPartyPlayers(r->arg));
            }
            break;
        }
        case ROW_LUA_RESULT: {
            int player;
            long long score;
            const char* text;
            if (portLuaPartyResultRow(r->arg, &player, &score, &text)) {
                snprintf(out, size, "%d. %lld", r->arg + 1, score);
            }
            break;
        }
        case ROW_LETTER_PHRASE: {
            /* the phrase with its word's place as "..." (the game's arrows round it on the chosen row) */
            const char* p = portTrGame(portNotePhrase(sLetterPhrase));
            const char* s = strstr(p, "%s");
            if (s != NULL) {
                snprintf(out, size, "%.*s...%s", (int)(s - p), p, s + 2);
            } else {
                snprintf(out, size, "%s", p);
            }
            break;
        }
        case ROW_LETTER_WORD:
            snprintf(out, size, "%s", portNotePhraseTakesWord(sLetterPhrase) ? portNoteWordShown(sLetterWord) : "-");
            break;
        case ROW_LETTER_SEND: {
            const char* answer = sLetterAsked != NULL ? portLettersSendAnswer() : NULL;
            if (sLetterAsked != NULL && answer == NULL) {
                snprintf(out, size, "%s", portTrGame("Sending..."));
            } else {
                portNoteText(sLetterPhrase, sLetterWord, 1, out, (int)size);
            }
            break;
        }
        case ROW_FRIEND_LETTER:
            if (!portLettersCanWrite(sFriendAt)) {
                snprintf(out, size, "%s", portTrGame("Not yet"));
            }
            break;
        case ROW_RUSH_FROM: {
            const int at = portModeRushStart();
            snprintf(out, size, "%s", portTrGame(at == 0 ? "The start (Lord Crump)" : portModeRushStartName(at)));
            break;
        }
        case ROW_SEAT:
        case ROW_DM_SEAT: {
            char who[64];
            if (portTogetherSeatWho(r->arg, who, sizeof(who))) {
                char mark[8] = "";
                if (r->kind == ROW_SEAT && sMark == r->arg) {
                    portTextForGame("> ", mark, sizeof(mark)); /* (the font's », not a bare '>': a ')') */
                }
                snprintf(out, size, "%s%s", mark, who);
            } else {
                snprintf(out, size, "%s", portTrGame("Open"));
            }
            break;
        }
    }
}

/* a pick from the page: its answer for the help box (*ok: it was made) */
static const char* choose(int pick, int arg, int* ok) {
    const char* why = NULL;
    if (gPortCompanionMenu && pick != PORT_PICK_TOGETHER && pick > 0 && pick < 0x100 && arg >= 0 && arg <= 0xFFFF) {
        /* the second screen's: the game picks it, at the point its own Start menu could open, with the same
           rules (online, the host picks: its refusal said over the picture) */
        portCompanionTapValue(PORT_COMPANION_TAP_PICK, ((unsigned)pick << 16) | (unsigned)arg);
        *ok = 1;
        return "Sent to the game: it happens there as soon as Mario is free.";
    }
    *ok = portTogetherChoose(pick, arg, &why);
    if (!*ok) {
        return why;
    }
    return "It begins once the menu is closed.";
}

/* A (dir 0), or left and right: the row's action; its answer for the help box, or NULL */
static const char* act(const Row* r, int dir) {
    switch (r->kind) {
        case ROW_PARTY:
            if (dir == 0) {
                if (!portTogetherCanPick()) {
                    return "The host chooses what you play: you go straight in.";
                }
                memset(&sGrid, 0, sizeof(sGrid));
                sGrid.open = 1;
            }
            return NULL;
        case ROW_HELP:
            if (dir == 0) {
                sHelpPage.open = 1;
                sHelpPage.page = 0;
            }
            return NULL;
        case ROW_PLAYERS:
        case ROW_RULES:
            if (dir == 0) {
                sSub = r->kind == ROW_PLAYERS ? SUB_PLAYERS : SUB_RULES;
                sRemoveStep = 0;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_HANDOFF_PAGE:
            if (dir == 0) {
                sSub = SUB_HANDOFF;
                sHandoffLeave = 0;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_HANDOFF_TO: {
            /* the room to this guest at the next calm moment (once the menu is closed); Leave's: then this player
               leaves */
            const char* why = NULL;
            if (dir != 0) {
                return NULL;
            }
            if (sHandoffLeave && portStateSyncLeavePass(r->arg)) {
                /* (Leave's: the room passes on at once, succession's way: they host from their own game) */
                sSub = SUB_MAIN;
                sHandoffLeave = 0;
                return NULL;
            }
            if (!portStateSyncHandoff(r->arg, sHandoffLeave, &why)) {
                return why != NULL ? why : "That player can't take the room now.";
            }
            return sHandoffLeave ? "Asked: once the menu is closed and it's calm, the room is theirs and you leave."
                                 : "Asked: once the menu is closed and it's calm, the room is theirs.";
        }
        case ROW_LEAVE_END:
            if (dir == 0) {
                portStateSyncLeaveEnd();
                sSub = SUB_MAIN;
                sHandoffLeave = 0;
            }
            return NULL;
        case ROW_PLAYER:
            /* the host removes a guest: asked twice, then done (they go back to their own adventure) */
            if (dir != 0) {
                return NULL;
            }
            if (!ssNetIsHost()) {
                return "Only the host can remove a player.";
            }
            if (r->arg < 2) {
                return "You can't remove yourself."; /* (player 1: the host) */
            }
            if (sRemoveWho != r->arg) {
                sRemoveWho = r->arg;
                sRemoveStep = 0;
            }
            if (sRemoveStep == 0) {
                sRemoveStep = 1;
                return "Remove this player from the room? {A} again to go on, {B} to keep them.";
            }
            if (sRemoveStep == 1) {
                sRemoveStep = 2;
                return "Sure? They go back to their own adventure and can't come back in this time. {A} removes them.";
            }
            sRemoveStep = 0;
            return portStateSyncRemove(r->arg) ? "Removed: they're told, and their copy of the adventure is kept."
                                               : "They're not in the room any more.";
        case ROW_RETRY:
            if (dir == 0) {
                if (!portStateSyncRetry()) {
                    return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                }
                return "Trying again...";
            }
            return NULL;
        case ROW_GIVE_UP:
            if (dir == 0) {
                portStateSyncLeave();
                sSub = SUB_MAIN;
            }
            return NULL;
        case ROW_DIAG:
            if (dir == 0) {
                const int ok = portOnlineCopyDiagnostics(); /* (the one copy: the join's window's too) */
                printf("[online] diagnostics %s from the Multiplayer page\n", ok ? "copied" : "not copied");
                fflush(stdout);
                /* (short: the help box shows two lines at a time, and the longer answer's last word went to a
                   second page) */
                return ok ? "Copied for your report. Nothing was sent." : "Couldn't copy it.";
            }
            return NULL;
        case ROW_UPDATE:
            if (dir == 0) {
                char v[48];
                const int st = portUpdateCheckState(v, sizeof(v));
                if (st == 3) {
                    /* (found: Settings, General here, where New version downloads and installs it) */
                    sSettingsCat = "General";
                    sSettingsAsk = 1;
                    return NULL;
                }
                portUpdateCheckNow();
                return st == 1 ? "Still asking for the newest Paper Cut..." : "Asking for the newest Paper Cut...";
            }
            return NULL;
        case ROW_SEATS:
        case ROW_INVITE_PAGE:
            if (dir == 0) {
                sSub = r->kind == ROW_SEATS ? SUB_SEATS : SUB_INVITE;
                sMark = 0;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_SEAT:
            if (dir != 0) {
                return NULL;
            }
            if (inRoom() && !ssNetIsHost()) {
                const char* why = NULL;
                return portTogetherSeatSwap(r->arg, 0, &why) ? "Asked: the swap happens once they say yes." : why;
            }
            if (sMark == 0) {
                sMark = r->arg;
                return "Now {A} on the seat to swap with.";
            }
            if (sMark == r->arg) {
                sMark = 0;
                return NULL;
            }
            {
                const char* why = NULL;
                /* (the host online: the two seats' players swapped, each with its controller: a guest's second
                   controller's seat moves as a seat, never as that guest's own) */
                const int ok = inRoom() ? portStateSyncSeatSwap(sMark, r->arg, &why)
                                        : portTogetherSeatSwap(sMark, r->arg, &why);
                sMark = 0;
                return ok ? "Swapped at the next calm moment: in the field, no scene or battle." : why;
            }
        case ROW_DM_SEAT:
            if (dir == 0) {
                int ok;
                const char* answer = choose(PORT_PICK_DM, r->arg, &ok);
                if (ok) {
                    sSub = SUB_MAIN;
                    sWasKind = ROW_PARTY;
                    sWasArg = -1;
                }
                return answer;
            }
            return NULL;
        case ROW_RUSH_FROM: {
            const int count = portModeRushStartCount();
            portModeRushStartSet((portModeRushStart() + (dir < 0 ? count - 1 : 1)) % count);
            return NULL;
        }
        case ROW_RUSH_GO:
            if (dir == 0) {
                int ok;
                const char* answer = choose(PORT_PICK_BOSS_RUSH, portModeRushStart(), &ok);
                if (ok) {
                    sSub = SUB_MAIN;
                    sWasKind = ROW_PARTY;
                    sWasArg = -1;
                }
                return answer;
            }
            return NULL;
        case ROW_ASKED_YES:
        case ROW_ASKED_NO:
            if (dir == 0) {
                portTogetherSeatAnswer(r->kind == ROW_ASKED_YES);
            }
            return NULL;
        case ROW_MP_SETTINGS:
            if (dir == 0) {
                sSettingsCat = "Multiplayer";
                sSettingsAsk = 1;
            }
            return NULL;
        case ROW_BROTHERS: {
            /* Off, Luigi beside Mario, Luigi in the partner's place (the Settings page's one choice, brothers.cpp):
               A and right step on, left back. (Only on and off here until 0.7.0: two players online who wanted just
               Mario and Luigi found no partner's place on this page, and the Settings page's was ignored online.) */
            int* v = portSettingsFind("brothers_mode");
            int* partner = portSettingsFind("brothers_luigi_partner");
            const char* why;
            int pick;
            if (v == NULL) {
                return NULL;
            }
            if (!portTogetherCanPick()) {
                /* (a guest plays in the host's world: the host's setting is the room's) */
                printf("[online] Brothers mode: the host's, refused on a guest's Multiplayer page\n");
                fflush(stdout);
                return "Online, the host's world decides: only the host can change Brothers mode (Luigi beside "
                       "Mario or in the partner's place).";
            }
            if (portConsoleAccurateLockedValue(PORT_SETTING_CHANGES_PLAY, v)) {
                return "Console-accurate mode is on: rules that change play stay as the original's.";
            }
            if ((why = portSettingWhyLocked(v)) != NULL) {
                return why;
            }
            pick = (brothersChoice() + (dir < 0 ? 2 : 1)) % 3;
            *v = pick > 0;
            if (partner != NULL && pick > 0) {
                *partner = pick == 2; /* (Off keeps the place picked, as the Settings page does) */
            }
            portSettingsApply();
            portSettingsSave();
            printf("[online] Brothers mode %s from the Multiplayer page\n",
                   pick == 2 ? "on, Luigi in the partner's place" : pick == 1 ? "on, Luigi beside Mario" : "off");
            fflush(stdout);
            if (pick == 0) {
                return "Brothers mode is off: Luigi leaves, and player 2 plays the partner again.";
            }
            if (pick == 2) {
                if (portTitleScope() == PORT_TITLE_NO_FILE) {
                    return "Luigi in the partner's place: just Mario and Luigi once the adventure starts.";
                }
                return inRoom() ? "Luigi in the partner's place: the partner steps back, in everyone's game in the "
                                  "room. It comes out for its field move; player 2 plays Luigi."
                                : "Luigi in the partner's place: the partner steps back and comes out for its field "
                                  "move. Player 2 plays Luigi; alone, he follows Mario.";
            }
            if (portTitleScope() == PORT_TITLE_NO_FILE) {
                return "Brothers mode is on: Luigi is at Mario's side once the adventure starts.";
            }
            return inRoom() ? "Brothers mode is on: Luigi joins Mario, in everyone's game in the room."
                            : "Brothers mode is on: Luigi joins Mario. Player 2 plays him; alone, he follows Mario.";
        }
        case ROW_TEAM_BONUS: {
            int* v = portSettingsFind("team_bonus");
            if (v != NULL && portConsoleAccurateLockedValue(PORT_SETTING_CHANGES_PLAY, v)) {
                return "Console-accurate mode is on: rules that change play stay as the original's.";
            }
            if (v != NULL) {
                *v = !*v;
                portSettingsSave();
            }
            return NULL;
        }
        case ROW_HOST:
        case ROW_HOST_ADDRESS:
            if (dir == 0) {
                /* "List my room": a room (not by address) under this player's name */
                portStateSyncListAs(r->kind == ROW_HOST && portOnlineMenuListMine() ? portOnlineMenuName() : NULL);
                if (!portStateSyncHost(r->kind == ROW_HOST_ADDRESS, portOnlineMenuPort())) {
                    return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't start hosting.";
                }
                if (portTitleOnPages()) {
                    /* over the title, no file: the room is open now, the guests wait in it. Party... plays with
                       no save; the title's Play opens the host's files, and once the host is in one the room
                       plays that adventure (together_aurora.c's hostFrame) */
                    printf("[online] a room hosted from the title: Party..., or Play for the host's files\n");
                    fflush(stdout);
                    return "Room open. Party... starts a game for everyone, no save needed. Or close this page "
                           "and choose Play: once you're in a file, everyone joins your adventure.";
                }
            }
            return NULL;
        case ROW_JOIN_CODE:
            if (dir == 0) {
                /* (empty: the last room is a row of its own, Last room) */
                kbOpen(KEYS_CODE, KEYS_JOIN, NULL);
                printf("[online] keyboard: join by code, %s\n", sKb.text[0] == '\0' ? "empty" : "filled");
                fflush(stdout);
            }
            return NULL;
        case ROW_JOIN_LAST:
            if (dir == 0) {
                char code[16];
                if (!lastRoom(code, sizeof(code))) {
                    return "No room was joined from here yet.";
                }
                printf("[online] joining the last room\n");
                fflush(stdout);
                if (!portStateSyncJoin(code)) {
                    return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                }
            }
            return NULL;
        case ROW_JOIN_ADDRESS:
            if (dir == 0) {
                const char* last = portOnlineMenuLastTyped();
                kbOpen(KEYS_ADDRESS, KEYS_JOIN, strchr(last, '.') != NULL || strchr(last, ':') != NULL ? last : NULL);
            }
            return NULL;
        case ROW_WATCH:
            if (dir == 0) {
                /* a code or an address as was typed last (By address / By code on the keyboard switches) */
                const char* last = portOnlineMenuLastTyped();
#ifdef __EMSCRIPTEN__
                const int address = 0; /* (the browser: codes only) */
#else
                const int address = !portOnlineMenuHasRelay() || strchr(last, '.') != NULL || strchr(last, ':') != NULL;
#endif
                kbOpen(address ? KEYS_ADDRESS : KEYS_CODE, KEYS_WATCH, address ? last : NULL); /* (a code: empty) */
            }
            return NULL;
        case ROW_LIST:
            if (dir == 0) {
                memset(&sList, 0, sizeof(sList));
                sList.open = 1;
                portStateSyncListRefresh(); /* (fetched as it opens, and on Refresh: never polled) */
            }
            return NULL;
        case ROW_NOTES:
            if (dir == 0) {
                portPauseNotesOpen();
            }
            return NULL;
        case ROW_COPY_CODE:
            if (dir != 0) {
                return NULL;
            }
            return portStateSyncCode()[0] != '\0' && SDL_SetClipboardText(portStateSyncCode())
                       ? "Copied: send it to your friends (Online, Join by code)."
                       : "There's no room to copy: this game isn't in one.";
        case ROW_COPY_LINK:
            if (dir != 0) {
                return NULL;
            }
            {
                char link[64];
                return portStateSyncInviteLink(link, sizeof(link)) && SDL_SetClipboardText(link)
                           ? "Copied: send the link, and a click on it opens Paper Cut on this room."
                           : "There's no room to copy: this game isn't in one.";
            }
        case ROW_INVITE:
            if (dir == 0) {
                char code[16];
                if (!portOnlineTakeInvite(code, sizeof(code))) {
                    return "The invite has expired.";
                }
                if (!portStateSyncJoin(code)) {
                    return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                }
            }
            return NULL;
        case ROW_RESUME:
            if (dir == 0 && !portStateSyncResume()) {
                return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "That room can't be joined again now.";
            }
            return NULL;
        case ROW_RESUME_NO:
            if (dir == 0) {
                portStateSyncResumeForget();
            }
            return NULL;
        case ROW_LEAVE:
            if (dir == 0 && ssNetIsHost() && portStateSyncPhase() == PORT_SYNC_LINKED &&
                (handoffOffered() || portStateSyncSuccessionCan(0))) {
                /* (a host whose room someone can take: who, or the room's end for everyone) */
                sSub = SUB_HANDOFF;
                sHandoffLeave = 1;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
                return "Who takes the room? Or end it for everyone.";
            }
            if (dir == 0) {
                portStateSyncLeave();
                sSub = SUB_MAIN;
            }
            return NULL;
        case ROW_NAME:
            if (dir == 0) {
                kbOpen(KEYS_NAME, KEYS_SET_NAME, portOnlineMenuName());
            }
            return NULL;
        case ROW_LIST_MINE:
            portOnlineMenuSetListMine(!portOnlineMenuListMine());
            return NULL;
        case ROW_LAN_SHOW:
            portLanFindSetShowMine(!portLanFindShowMine());
            return portLanFindShowMine() ? "Rooms you host now show on this network." : NULL;
        case ROW_LAN_NONE:
            return NULL;
        case ROW_LAN_ROOM:
            if (dir == 0) {
                PortLanRoom room;
                if (!portLanFindGet(r->arg, &room)) {
                    return "That room isn't on this network any more.";
                }
                if (!room.ok) {
                    return "Another version of Paper Cut or of the game: it can't be joined from here.";
                }
                printf("[online] joining a room found on this network (%s)\n",
                       room.byAddress ? "by address" : "by its code");
                fflush(stdout);
                if (!portStateSyncJoin(room.where)) {
                    return portStateSyncNote()[0] != '\0' ? portStateSyncNote() : "Couldn't join.";
                }
            }
            return NULL;
        case ROW_GHOSTS:
            portStateSyncGhostSetSeeThrough(!portStateSyncGhostSeeThrough());
            return NULL;
        case ROW_MORE_PAGE:
            if (dir == 0) {
                sSub = SUB_OPTIONS;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_SETTING: {
            /* the Settings row's own change (pause_settings_aurora.c's change()): its locks said, the next value
               (A and right: the next; left: the one before), applied and saved */
            const PortSettingsControl* c = settingOf(r);
            const char* why;
            int v;
            if (c == NULL || c->value == NULL) {
                return NULL;
            }
            if ((why = settingLocked(c)) != NULL) {
                return why;
            }
            v = *c->value;
            if (c->kind == 2) {
                if (dir == 0) {
                    return NULL;
                }
                v += dir * (c->step > 0 ? c->step : 1);
                v = v < c->min ? c->min : v > c->max ? c->max : v;
            } else {
                const int count = c->kind == 1 && c->count > 0 ? c->count : 2;
                const int step = dir < 0 ? -1 : 1;
                int tries = count;
                do {
                    v = (v + step + count) % count;
                } while (--tries > 0 && v != *c->value && c->kind == 1 && portSettingChoiceOff(c->value, v) != NULL);
            }
            if (v == *c->value) {
                return NULL;
            }
            *c->value = v;
            portSettingsApply();
            portSettingsSave();
            sSetAllN = -1; /* (a switch can bring rows or take them away: asked again) */
            printf("[s3] online options: %s -> %d\n", c->label, v);
            fflush(stdout);
            return NULL;
        }
        case ROW_OWN_GAME: {
            /* the host's pick, as $TTYD_SYNC_PICK=-1 in tests: -1 each in their own game, the adventure again */
            const int now = portStateSyncPick(NULL, NULL, NULL);
            if (!ssNetIsHost()) {
                return "The host chooses: you go straight in.";
            }
            if (now >= PORT_PICK_VERSUS) {
                return "Not while a party game is on: once it's over.";
            }
            portStateSyncPickSet(now < 0 ? PORT_PICK_TOGETHER : -1, 0, 0);
            printf("[online] each in their own game %s from the Online page\n",
                   portStateSyncPick(NULL, NULL, NULL) < 0 ? "on" : "off");
            fflush(stdout);
            return portStateSyncPick(NULL, NULL, NULL) < 0
                       ? "Each in their own game: everyone plays their own adventure now."
                       : "Together again: the room plays your adventure.";
        }
        case ROW_STREAMER:
            portStreamerSetMode(!portStreamerMode());
            return NULL;
        case ROW_HUB_PAGE:
        case ROW_FRIENDS_PAGE:
        case ROW_HUB_EMOTES:
        case ROW_HUB_SAYS:
        case ROW_FRIEND:
            if (dir == 0) {
                sSub = r->kind == ROW_HUB_PAGE      ? SUB_HUB
                       : r->kind == ROW_FRIENDS_PAGE ? SUB_FRIENDS
                       : r->kind == ROW_HUB_EMOTES   ? SUB_HUB_EMOTES
                       : r->kind == ROW_HUB_SAYS     ? SUB_HUB_SAYS
                                                     : SUB_FRIEND;
                sFriendAt = r->kind == ROW_FRIEND ? r->arg : sFriendAt;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_HUB_JOIN:
            if (dir == 0) {
                const char* why = NULL;
                if (portHubPlace() == r->arg && portHubState() == PORT_HUB_IN) {
                    return portHubOnStreets() ? "You're in this hub: the others on this map are drawn where they walk."
                                              : "You're in this hub: walk to its streets to meet the others.";
                }
                if (!portHubJoin(r->arg, &why)) {
                    return why;
                }
                return portHubPlaceOfMap(gp->currentMapName) == r->arg
                           ? "Joining the hub..."
                           : "Joining the hub: walk there to meet the others (they see you once you're on its streets).";
            }
            return NULL;
        case ROW_HUB_GO:
            if (dir == 0) {
                const char* why = NULL;
                return portTrophyRoomVisit(&why) ? "Off to the trophy room." : why;
            }
            return NULL;
        case ROW_HUB_EMOTE:
            if (dir == 0) {
                const char* why = NULL;
                return portHubEmote(r->arg, &why) ? "Sent." : why;
            }
            return NULL;
        case ROW_HUB_SAY:
            if (dir == 0) {
                const char* why = NULL;
                int phrase, word;
                portHubPhraseOf(r->arg, &phrase, &word);
                return portHubSay(phrase, word, &why) ? "Sent." : why;
            }
            return NULL;
        case ROW_HUB_LEAVE:
            if (dir == 0) {
                portHubLeave();
                return "You left the hub.";
            }
            return NULL;
        case ROW_FRIEND_PLAY:
            if (dir == 0) {
                const char* why = NULL;
                if (!portFriendsPlayAgain(sFriendAt, &why)) {
                    return why;
                }
                sSub = SUB_MAIN;
                sRow = sTop = 0;
                sWasKind = ROW_INVITE_PAGE;
                sWasArg = -1;
                return "On its way: the status above says how it goes.";
            }
            return NULL;
        case ROW_FRIEND_COPY:
            if (dir == 0) {
                char link[64];
                return portFriendsInviteLink(sFriendAt, link, sizeof(link)) && SDL_SetClipboardText(link)
                           ? "Copied: send the link, and a click on it opens Paper Cut on that room."
                           : "Couldn't copy it.";
            }
            return NULL;
        case ROW_FRIEND_LETTER:
            if (dir == 0) {
                if (!portLettersCanWrite(sFriendAt)) {
                    return "Their letters address comes when you play together in a room (both on Paper Cut 0.6.0 or "
                           "newer).";
                }
                sSub = SUB_LETTER;
                sLetterPhrase = 12; /* ("Thank you!": a phrase that's a letter by itself) */
                sLetterWord = 0;
                sLetterAsked = NULL;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_LETTER_PHRASE: {
            const int n = portNotePhraseCount();
            sLetterPhrase = (sLetterPhrase + (dir < 0 ? n - 1 : 1)) % n;
            if (portNotePhraseTakesWord(sLetterPhrase) && !portNoteWordOffered(sLetterWord)) {
                sLetterWord = letterWordStep(sLetterWord, 1);
            }
            return NULL;
        }
        case ROW_LETTER_WORD:
            if (!portNotePhraseTakesWord(sLetterPhrase)) {
                return "This phrase takes no word.";
            }
            sLetterWord = letterWordStep(sLetterWord, dir < 0 ? -1 : 1);
            return NULL;
        case ROW_LETTER_SEND:
            if (dir == 0) {
                const char* why = NULL;
                if (sLetterAsked != NULL && portLettersSendAnswer() == NULL) {
                    return "A moment: the last one is still on its way.";
                }
                if (!portLettersSend(sFriendAt, sLetterPhrase, sLetterWord, &why)) {
                    return why;
                }
                sLetterAsked = "sent";
                printf("[online] a letter to friend %d: phrase %d, word %d\n", sFriendAt, sLetterPhrase, sLetterWord);
                fflush(stdout);
                return "Sending...";
            }
            return NULL;
        case ROW_LUA_PAGE:
        case ROW_LUA_RESULTS:
            if (dir == 0) {
                sSub = r->kind == ROW_LUA_PAGE ? SUB_LUA : SUB_LUA_RESULTS;
                sRow = sTop = 0;
                sWasKind = -1;
                sWasArg = -1;
            }
            return NULL;
        case ROW_LUA_MODE:
            if (dir == 0) {
                const char* why = NULL;
                if (!ssNetIsHost()) {
                    return "The host starts party modes: you go straight in.";
                }
                if (!portLuaPartyStart(r->arg, &why)) {
                    return why;
                }
                return "Asking everyone's game: it begins in a moment, for each player who has this mode.";
            }
            return NULL;
        case ROW_LUA_STOP:
            if (dir == 0) {
                const char* why = NULL;
                return portLuaPartyStop(&why) ? "Stopped for everyone." : why;
            }
            return NULL;
        case ROW_FRIEND_FORGET:
            if (dir == 0) {
                portFriendsForget(sFriendAt);
                sSub = portFriendsCount() > 0 ? SUB_FRIENDS : SUB_MAIN;
                sRow = sTop = 0;
                sWasKind = sSub == SUB_MAIN ? ROW_INVITE_PAGE : -1;
                sWasArg = -1;
                return "Forgotten.";
            }
            return NULL;
        case ROW_PORT:
            if (dir == 0) {
                char port[8];
                snprintf(port, sizeof(port), "%d", portOnlineMenuPort());
                kbOpen(KEYS_ADDRESS, KEYS_SET_PORT, port);
            } else {
                portOnlineMenuSetPort(portOnlineMenuPort() + dir);
            }
            return NULL;
    }
    return NULL;
}

/* --- the help box --- */

static void help(WindowWork* wp, const char* english) {
    static char tags[4][32];
    static int n;
    static char shown[1024];
    static f32 shownX, shownY; /* (the hand's place: the same text at another row, as an answer kept while
                                  the hand moves, is entered again so the hand goes there) */
    char text[1024];
    snprintf(text, sizeof(text), "%s", english);
    if (strcmp(text, shown) == 0 && shownX == wp->helpTgtX && shownY == wp->helpTgtY) {
        winMsgEntry(wp, 0, tags[n % 4], 0);
        return;
    }
    snprintf(shown, sizeof(shown), "%s", text);
    shownX = wp->helpTgtX;
    shownY = wp->helpTgtY;
    n++;
    snprintf(tags[n % 4], sizeof(tags[0]), "pc_menu_online_%d", n);
    /* (an online note with its values, "yours US", translated too: port/include/port/online_social.h; one that
       starts with NOTE_MADE is already the game's text, put together here: a player row's, with their title) */
    {
        const char* said = english[0] == NOTE_MADE[0] ? english + 1 : portOnlineNoteTr(english, 1);
        portPauseWrap(said, sHelp, sizeof(sHelp));
        winMsgEntry(wp, 0, tags[n % 4], 0);
        portSpeechMenu(said);
    }
}

static void pointAt(WindowWork* wp) {
    const Row* r;
    if (sCount <= 0 || sRow < 0 || sRow >= sCount) {
        return;
    }
    r = &sRows[sRow];
    if (sKb.open) {
        /* the shortcuts, as the player's own buttons (the menu layer's pictures): a console's keyboard */
        /* (on a keyboard the keys type: {A} and {B} have no key to show, "?" caps were drawn) */
        help(wp, sAnswer != NULL ? sAnswer
                 : portMenuTyping() && portButtonsKeyboardShown()
                     ? "Type on the keyboard: Enter is OK, Esc goes back." /* (the keys' own OK) */
                 : sKb.purpose == KEYS_SET_PORT
                     ? "{A} type   {B} rub out, back when empty   {START} OK   {L}{R} move. Or type it."
                 : sKb.layout == KEYS_NAME
                     ? "{A} type   {B} rub out, back when empty   {Y} space   {START} OK   {L}{R} move. Or type it."
                     : "{A} type   {B} rub out, back when empty   {X} paste   {START} OK   {L}{R} move. Or type it.");
        return;
    }
    if (sList.open) {
        help(wp, sList.row == 0 ? "Asks the relay again for the open rooms." : "{A} joins this room.");
        return;
    }
    if (sGrid.open) {
        help(wp, sAnswer != NULL ? sAnswer : portTogetherPickNote(gridPick(sGrid.at)));
        return;
    }
    if (sHelpPage.open) {
        help(wp, "Left and right turn the pages; {B} goes back.");
        return;
    }
    if (portPauseNotesIsOpen()) {
        help(wp, portPauseNotesHelp());
        return;
    }
    wp->helpTgtX = ROW_X - 24.0f;
    wp->helpTgtY = ROW_Y0 - sGrow - (sRow - sTop) * ROW_STEP - 8.0f; /* (the row's middle: at its top it sat between two rows) */
    if (sAnswer != NULL) {
        help(wp, sAnswer);
    } else if (sConfirm) {
        help(wp, "Press {A} again to confirm.");
    } else {
        help(wp, r->note != NULL ? r->note : r->label);
    }
}

/* --- the tab --- */

void portPauseOnlineInit(WindowWork* wp) {
    (void)wp;
    sSub = SUB_MAIN;
    sMark = 0;
    sSettings = sSettingsAsk = 0;
    memset(&sGrid, 0, sizeof(sGrid));
    memset(&sHelpPage, 0, sizeof(sHelpPage));
    {
        /* tests, screenshots: $TTYD_ONLINE_HELP=N, the help page open on its page N (1-3) */
        const char* help = getenv("TTYD_ONLINE_HELP");
        if (help != NULL && atoi(help) >= 1 && atoi(help) <= HELP_PAGES) {
            sHelpPage.open = 1;
            sHelpPage.page = atoi(help) - 1;
        }
    }
    sRow = sTop = 0;
    sWasKind = -1;
    sWasArg = -1;
    sConfirm = 0;
    sAnswer = NULL;
    sSetAllN = -1; /* (the Settings rows shown here: as the Settings page has them now) */
    memset(&sKb, 0, sizeof(sKb));
    memset(&sList, 0, sizeof(sList));
    portPauseNotesClose();
    build();
}

void portPauseOnlineInit2(WindowWork* wp) {
    wp->flags |= WIN_FLAG_SUBMENU;
    build();
    pointAt(wp);
    /* tests, screenshots: $TTYD_NOTES_PAGE=1, the Paper notes page open as the tab is chosen (with its row there) */
    if (getenv("TTYD_NOTES_PAGE") != NULL && !inRoom() && portNotesOn()) {
        portPauseNotesOpen();
    }
}

static void move(int dir) {
    int guard = MAX_ROWS;
    if (sCount <= 0) {
        return;
    }
    do {
        sRow = (sRow + dir + sCount) % sCount;
    } while (!selectable(sRows[sRow].kind) && --guard > 0);
    if (sRow < sTop) {
        sTop = sRow;
    }
    if (sRow >= sTop + sVisible) {
        sTop = sRow - sVisible + 1;
    }
    sWasKind = sRows[sRow].kind;
    sWasArg = sRows[sRow].arg;
}

/* the mouse and touch on the rows: the one under the pointer selected, a click on it A */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0 || gx < ROW_X - 16.0f || gx > VALUE_X + 8.0f) {
        return 0;
    }
    for (i = sTop; i < sCount && i < sTop + sVisible; i++) {
        const f32 y = ROW_Y0 - sGrow - (i - sTop) * ROW_STEP - 8.0f;
        if (selectable(sRows[i].kind) && gy <= y + ROW_STEP / 2 && gy > y - ROW_STEP / 2) {
            if (i == sRow) {
                return kind == 1;
            }
            sRow = i;
            sWasKind = sRows[i].kind;
            sWasArg = sRows[i].arg;
            psndSFXOn((const char*)0x20005);
            return 0;
        }
    }
    return 0;
}

/* The page's way out, in sight on every input: a button under the panel at its right, Close on the front
   list (the whole menu: over the title, back to its buttons; in a file, back to the game) and Back on every
   page and list inside it (the front list again). A tap or a click on it; {B} on a controller or the keyboard
   does the same (B on the front list goes to the tabs, as the game's own pages do). */
#define BACK_W 128.0f
#define BACK_H 24.0f
#define BACK_RIGHT (PANEL_X + PANEL_W)
#define BACK_TOP (ROWS_TOP - ROWS_H - 6.0f + sCut)

static int frontList(void) {
    return !sKb.open && !sList.open && !sGrid.open && !sHelpPage.open && !portPauseNotesIsOpen() && sSub == SUB_MAIN &&
           !sSettings;
}

static int backTapped(void) {
    f32 gx, gy;
    /* (the keyboard has a Back key of its own, ACT_BACK; Paper notes' rows reach down where the button would
       be: there the touch controls' B and the mouse's right click go back; Multiplayer settings... has the
       Settings tab's own Back, under its book: pause_settings_aurora.c) */
    if (sKb.open || portPauseNotesIsOpen() || sSettings || portMenuPoint(&gx, &gy) != 1) {
        return 0;
    }
    return gx >= BACK_RIGHT - BACK_W && gx <= BACK_RIGHT && gy <= BACK_TOP && gy > BACK_TOP - BACK_H;
}

/* The front list's second button, left of Close: "{B} Back", B's own way, to the Start menu's tabs (input parity:
   a finger had only Close there, the controls' B hidden over the page on a phone held sideways) */
#define TABS_RIGHT (BACK_RIGHT - BACK_W - 8.0f)

static int tabsTapped(void) {
    f32 gx, gy;
    if (!frontList() || portMenuPoint(&gx, &gy) != 1) {
        return 0;
    }
    return gx >= TABS_RIGHT - BACK_W && gx <= TABS_RIGHT && gy <= BACK_TOP && gy > BACK_TOP - BACK_H;
}

static void backDisp(WindowWork* wp, f32 x, f32 y) {
    if (sKb.open || portPauseNotesIsOpen()) {
        return;
    }
    winKirinukiGX(wp, 0, x + BACK_RIGHT - BACK_W, y + BACK_TOP, BACK_W, BACK_H);
    if (frontList()) {
        winKirinukiGX(wp, 0, x + TABS_RIGHT - BACK_W, y + BACK_TOP, BACK_W, BACK_H);
    }
    winFontInit();
    /* (the front list: {START} Close the whole menu (Start closes it there, win_root.c, the button too), and {B}
       Back to the tabs beside it; a page inside: {B} Back) */
    centredText(x + BACK_RIGHT - BACK_W / 2.0f, y + BACK_TOP - 4.0f, BACK_W - 12.0f, 0.7f, kBlack,
                portTrGame(frontList() ? "{START} Close" : "{B} Back"));
    if (frontList()) {
        centredText(x + TABS_RIGHT - BACK_W / 2.0f, y + BACK_TOP - 4.0f, BACK_W - 12.0f, 0.7f, kBlack,
                    portTrGame("{B} Back"));
    }
}

/* the page in sight, logged as it changes ("[online] page: ..."): the tests' way to see that every B, Escape
   or tap on Back left the page it was on (tests/port/testpass/mp_pages_*) */
static void logView(void) {
    /* (SUB_*'s order) */
    static const char* const kSubs[] = {"front",   "invite",      "who's who",      "dungeon master",   "boss rush",
                                        "players", "rules",       "hub",            "hub emotes",       "hub phrases",
                                        "friends", "friend",      "pass the room",  "mod party modes",  "mod party results",
                                        "letter",  "more options"};
    static int sWas = -1;
    const int view = sSub * 64 + sKb.open + sList.open * 2 + sGrid.open * 4 + sHelpPage.open * 8 +
                     portPauseNotesIsOpen() * 16 + sSettings * 32;
    if (view != sWas) {
        sWas = view;
        printf("[online] page: %s\n", sSettings ? "multiplayer settings" : sKb.open ? "keyboard" : sList.open ? "room list" : sGrid.open ? "pictures"
                                      : sHelpPage.open ? "help" : portPauseNotesIsOpen() ? "paper notes"
                                      : sSub >= 0 && sSub < (int)(sizeof(kSubs) / sizeof(kSubs[0])) ? kSubs[sSub]
                                                                                                    : "?");
        fflush(stdout);
    }
}

/* tests (an input script's "dev click orow:NAME" or "dev finger orow:NAME", port/src/common/flows_pc.c): the
   middle of the row NAME (its English label, as $TTYD_ONLINE_ROW names it; '_' for a space there) on the page
   shown, in the game's 2D units, where pointer() takes it (a first click moves the cursor to it, a second on it
   is A); 0 when it isn't in sight or the page has a keyboard, list, grid or help over it. "Back" (or "Close"):
   the page's way-out button, whichever it reads, while the page has the cursor (the touch controls hidden over
   it on a phone held sideways: a test's B by touch); under Multiplayer settings... the Settings tab's (row:Back) */
static u32 sMainAt; /* the retrace portPauseOnlineMain last ran (the page has the cursor) */

/* tests (flows_pc.c "orow at NAME"): the Multiplayer page's cursor is on the row NAME (a row reached by name, by
 * the keys or a pad, not by a count of presses: a row added above it moved mp_page_settings_back's target) */
int portOnlineCursorOn(const char* want) {
    return !sKb.open && !sList.open && !sGrid.open && !sHelpPage.open && !sSettings && sRow >= 0 && sRow < sCount &&
           sRows[sRow].label != NULL && strcmp(sRows[sRow].label, want) == 0;
}

int portOnlineRowAt(const char* want, float* gx, float* gy) {
    int i;
    if (strcmp(want, "Tabs") == 0) {
        /* the front list's {B} Back, to the tabs (B's way; "Back" and "Close" stay the button at the right) */
        if (!frontList() || VIGetRetraceCount() - sMainAt > 2u || VIGetRetraceCount() - sDrawnAt > 2u) {
            return 0;
        }
        portFlowsRowCursor(2); /* (a button) */
        *gx = TABS_RIGHT - BACK_W / 2.0f;
        *gy = BACK_TOP - BACK_H / 2.0f;
        return 1;
    }
    if (strcmp(want, "Back") == 0 || strcmp(want, "Close") == 0) {
        if (sKb.open || portPauseNotesIsOpen() || sSettings || VIGetRetraceCount() - sMainAt > 2u ||
            VIGetRetraceCount() - sDrawnAt > 2u) {
            return 0;
        }
        portFlowsRowCursor(2); /* (a button: one tap presses it) */
        *gx = BACK_RIGHT - BACK_W / 2.0f;
        *gy = BACK_TOP - BACK_H / 2.0f;
        return 1;
    }
    if (sKb.open || sList.open || sGrid.open || sHelpPage.open || sSettings || VIGetRetraceCount() - sDrawnAt > 2u) {
        /* (not drawn just now, or Multiplayer settings... over it: its rows are an old page's, and a tap there
           landed on another tab's, grad_friends_size_phone_land) */
        return 0;
    }
    if (strcmp(want, "(cursor)") == 0) {
        /* the cursor's row, its name's side (flows_pc.c: a touch control's A or stick done by a finger where the
           controls are hidden over the page) */
        if (portPauseNotesIsOpen() || VIGetRetraceCount() - sMainAt > 2u || sRow < sTop || sRow >= sTop + sVisible) {
            return 0;
        }
        *gx = ROW_X + 60.0f;
        *gy = ROW_Y0 - sGrow - (sRow - sTop) * ROW_STEP - 8.0f;
        return 1;
    }
    for (i = 0; i < sCount; i++) {
        if (sRows[i].label != NULL && selectable(sRows[i].kind) && strcmp(sRows[i].label, want) == 0) {
            if (i < sTop || i >= sTop + sVisible) {
                portFlowsRowAway(i < sTop ? -1 : 1); /* (on the page, out of view: scrolled to first) */
                return 0;
            }
            portFlowsRowCursor(i == sRow);
            *gx = ROW_X + 40.0f;
            *gy = ROW_Y0 - sGrow - (i - sTop) * ROW_STEP - 8.0f;
            return 1;
        }
    }
    return 0;
}

/* tests ("dev click tile:N", flows_pc.c): the middle of the party games' picture N (from 0: Versus first) while
 * that page is up, where gridMain takes a click or tap (one picks it: a button) */
int portOnlinePictureAt(int i, float* gx, float* gy) {
    f32 x, y;
    if (!sGrid.open || i < 0 || i >= PORT_PARTY_GAMES || VIGetRetraceCount() - sDrawnAt > 2u) {
        return 0;
    }
    portFlowsRowCursor(2); /* (a button: one click or tap picks it) */
    gridAt(i, &x, &y);
    *gx = x;
    *gy = y;
    return 1;
}

s32 portPauseOnlineMain(WindowWork* wp) {
    const s32 wasRow = sRow;
    const int wasPage = sKb.open * 2 + sList.open;
    sMainAt = VIGetRetraceCount();
    logView();
    /* The touch controls stay over it as everywhere (they never hide for a page): A/B/X/Y,
       the stick and Start, as in 0.5.1 (on a phone they had gone from the Start menu); its rows, Back and
       Close still take a finger or a click too */
    if (portStateSyncMenuCloseWanted() && !sKb.open && !sList.open && !sGrid.open && !sHelpPage.open &&
        !portPauseNotesIsOpen() && !sSettings && (sSub == SUB_MAIN || sSub == SUB_INVITE) && !gPortCompanionMenu) {
        /* joined from here: the whole menu closes, as the page's Close does, and the game follows the host's */
        printf("[online] joined: the Start menu closes for the host's game\n");
        fflush(stdout);
        sAnswer = NULL;
        sConfirm = 0;
        return -2;
    }
    if (backTapped()) {
        /* the page's Back (or Close) tapped or clicked: B on a page inside; the whole menu from the front */
        if (frontList()) {
            psndSFXOn((const char*)0x20013);
            printf("[online] the Multiplayer page closed by its Close button\n");
            fflush(stdout);
            sAnswer = NULL;
            sConfirm = 0;
            return -2;
        }
        printf("[online] the Multiplayer page's Back button\n");
        fflush(stdout);
        wp->buttonTrg |= PAD_BUTTON_B;
    } else if (tabsTapped()) {
        /* the front list's {B} Back: B, to the tabs */
        printf("[online] the Multiplayer page's Back button: to the tabs\n");
        fflush(stdout);
        wp->buttonTrg |= PAD_BUTTON_B;
    }
    if (sSettings) {
        /* Multiplayer settings...: the Settings tab's page runs here; its B (Escape, Back) is this list again */
        const s32 ret = portPauseSettingsMain(wp);
        if (ret == -1) {
            portPauseSettingsCloseHosted();
            sSettings = 0;
            sAnswer = NULL;
            sWasKind = strcmp(sSettingsCat, "General") == 0 ? ROW_UPDATE : ROW_MP_SETTINGS;
            sWasArg = -1;
            logView();
            build();
            pointAt(wp);
            return 0;
        }
        return ret;
    }
    if (portMenuCrawl() != NULL && strcmp(portMenuCrawl(), "online") == 0) {
        /* tests: its rows walked down by themselves, nothing chosen, then the end */
        portTextFitScreen("Multiplayer");
        if (!portMenuCrawlPad(wp, "online", sCount + 2)) {
            portMenuCrawlDone();
        }
    }
    if (sKb.open) {
        const int answerN = sAnswerN;
        if (!kbMain(wp)) {
            sAnswer = NULL;
        } else if (sAnswerN == answerN && (wp->buttonTrg != 0 || wp->dirRep != 0)) {
            sAnswer = NULL; /* (an answer stays until the next key) */
        }
        build();
        pointAt(wp);
        return 0;
    }
    gPortTogetherJoinOpen = 1; /* (a controller's A takes the next seat while the page is up) */
    if (sList.open) {
        listMain(wp);
        build();
        pointAt(wp);
        return 0;
    }
    if (sGrid.open) {
        const int answerN = sAnswerN;
        gridMain(wp);
        if (sAnswerN == answerN && (wp->buttonTrg != 0 || wp->dirRep != 0)) {
            sAnswer = NULL;
        }
        build();
        pointAt(wp);
        return 0;
    }
    if (sHelpPage.open) {
        helpMain(wp);
        build();
        pointAt(wp);
        return 0;
    }
    if (portPauseNotesIsOpen()) {
        portPauseNotesMain(wp);
        build();
        pointAt(wp);
        return 0;
    }
    build(); /* the lobby moves on by itself */
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        sAnswer = NULL;
        sConfirm = 0;
        if (sSub == SUB_LETTER || sSub == SUB_LUA_RESULTS) {
            /* (0.6.0: a letter back to its friend's rows; the last results back to the modes) */
            sWasKind = sSub == SUB_LETTER ? ROW_FRIEND_LETTER : ROW_LUA_RESULTS;
            sWasArg = -1;
            sSub = sSub == SUB_LETTER ? SUB_FRIEND : SUB_LUA;
            sLetterAsked = NULL;
            build();
            pointAt(wp);
            return 0;
        }
        if (sSub == SUB_OPTIONS) { /* (More options...: back one step, to Online...) */
            sWasKind = ROW_MORE_PAGE;
            sWasArg = -1;
            sSub = SUB_INVITE;
            build();
            pointAt(wp);
            return 0;
        }
        if (sSub == SUB_HUB_EMOTES || sSub == SUB_HUB_SAYS || sSub == SUB_FRIEND) {
            /* (0.6.0's lists inside a list: back one step, to the hub's or the friends') */
            sWasKind = sSub == SUB_HUB_EMOTES ? ROW_HUB_EMOTES : sSub == SUB_HUB_SAYS ? ROW_HUB_SAYS : ROW_FRIEND;
            sWasArg = sSub == SUB_FRIEND ? sFriendAt : -1;
            sSub = sSub == SUB_FRIEND ? SUB_FRIENDS : SUB_HUB;
            build();
            pointAt(wp);
            return 0;
        }
        if (sSub != SUB_MAIN) { /* (back to the front list; the commander's back to the pictures) */
            sWasKind = sSub == SUB_SEATS     ? ROW_SEATS
                       : sSub == SUB_INVITE  ? ROW_INVITE_PAGE
                       : sSub == SUB_PLAYERS ? ROW_PLAYERS
                       : sSub == SUB_RULES   ? ROW_RULES
                       : sSub == SUB_HUB     ? ROW_HUB_PAGE
                       : sSub == SUB_FRIENDS ? ROW_FRIENDS_PAGE
                       : sSub == SUB_LUA     ? ROW_LUA_PAGE
                       : sSub == SUB_HANDOFF ? (sHandoffLeave ? ROW_LEAVE : ROW_HANDOFF_PAGE)
                                             : ROW_PARTY;
            sHandoffLeave = 0;
            sWasArg = -1;
            sRemoveStep = 0;
            sGrid.open = sSub == SUB_DM || sSub == SUB_RUSH;
            sSub = SUB_MAIN;
            sMark = 0;
            build();
            pointAt(wp);
            return 0;
        }
        return -1;
    }
    if ((pointer() || (wp->buttonTrg & PAD_BUTTON_A)) && sCount > 0 && sRow >= 0 && sRow < sCount) {
        const Row* r = &sRows[sRow];
        psndSFXOn((const char*)0x20012);
        if (r->confirm && !sConfirm) {
            sConfirm = 1;
            sAnswer = NULL;
        } else {
            sConfirm = 0;
            sAnswer = act(r, 0);
            sAnswerN++;
            if (sSettingsAsk) {
                /* Multiplayer settings...: the Settings tab's Multiplayer page here, B back to this list */
                sSettingsAsk = 0;
                if (portPauseSettingsOpenOn(wp, sSettingsCat)) {
                    sSettings = 1;
                    printf("[online] %s settings opened from the Multiplayer page\n", sSettingsCat);
                    fflush(stdout);
                    logView();
                    return 0;
                }
            }
        }
    } else if (wp->dirRep & DEMO_STICK_UP) {
        move(-1);
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & DEMO_STICK_DOWN) {
        move(1);
        psndSFXOn((const char*)0x20005);
    } else if (wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const int k = sRows[sRow].kind;
        if (k == ROW_LIST_MINE || k == ROW_PORT || k == ROW_GHOSTS || k == ROW_OWN_GAME || k == ROW_TEAM_BONUS || k == ROW_BROTHERS ||
            k == ROW_LAN_SHOW || k == ROW_LETTER_PHRASE || k == ROW_LETTER_WORD || k == ROW_SETTING) {
            /* (a refusal or an answer said, as for A: console-accurate mode's lock was silent on left and right) */
            const char* answer = act(&sRows[sRow], (wp->dirRep & DEMO_STICK_LEFT) ? -1 : 1);
            if (answer != NULL) {
                sAnswer = answer;
                sAnswerN++;
            }
            psndSFXOn((const char*)0x20005);
        }
    }
    if (sRow != wasRow) {
        sAnswer = NULL;
        sConfirm = 0;
        sRemoveStep = 0;
    }
    (void)wasPage;
    build();
    pointAt(wp);
    return 0;
}

void portPauseOnlineExit(WindowWork* wp) {
    (void)wp;
    if (sSettings) {
        portPauseSettingsCloseHosted();
        sSettings = 0;
    }
    sKb.open = 0;
    sList.open = 0;
    sGrid.open = 0;
    sHelpPage.open = 0;
    gPortTogetherJoinOpen = 0;
    portPauseNotesClose();
}


/* each their own game's status: hosting (the code or the address to give), joining, playing */
static void syncStatusDisp(WindowWork* wp, f32 x, f32 y) {
    const int phase = portStateSyncPhase();
    const char* code = portStateSyncCode();
    const char* note = portStateSyncNote();
    const int hosting = portStateSyncOn() && (code[0] != '\0' ? phase == PORT_SYNC_WAITING : portStateSyncPort() > 0);
    char title[200], detail[400], address[96], codeShown[16];
    char names[160] = ""; /* (the others' names in the title, "Playing with %s.": kept whole on a line, below) */
    f32 codeW = 0.0f;
    address[0] = '\0';
    detail[0] = '\0';
    switch (phase) {
        case PORT_SYNC_WAITING:
            snprintf(title, sizeof(title), "%s",
                     portTrGame(hosting ? "Room open: waiting for friends." : "Joining..."));
            if (hosting) {
                snprintf(detail, sizeof(detail), "%s",
                         portTrGame(code[0] != '\0' ? "Tell your friends this code: Online, then Join by code."
                                                    : "Give your friends this address: Online, then Join by "
                                                      "address."));
            } else {
                /* joining: the step under way (online_status_pc.c), what to do once it takes long, the relay's word */
                const char* advice = portOnlineJoinAdvice();
                portOnlineJoinLine(detail, sizeof(detail));
                if (advice != NULL) {
                    snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s",
                             detail[0] != '\0' ? "\n" : "", portTrGame(advice));
                }
                if (note[0] != '\0') {
                    snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s",
                             detail[0] != '\0' ? "\n" : "", portOnlineNoteTr(note, 1));
                }
            }
            break;
        case PORT_SYNC_LINKED: {
            /* who's here: the others' names (the game's font), by player number */
            char one[SS_NAME];
            int p;
            names[0] = '\0';
            for (p = 1; p <= SS_PLAYERS; p++) {
                if (p != ssNetMe() && ssPeerOf(p)->valid) {
                    portStateSyncPlayerNameShown(p, one, sizeof(one));
                    if (one[0] != '\0' && strlen(names) + strlen(one) + 3 < sizeof(names)) {
                        snprintf(names + strlen(names), sizeof(names) - strlen(names), "%s%s",
                                 names[0] != '\0' ? ", " : "", one);
                    }
                }
            }
            if (names[0] != '\0') {
                snprintf(title, sizeof(title), portTrGame("Playing with %s."), names);
            } else {
                snprintf(title, sizeof(title), "%s", portTrGame("Playing together online."));
            }
            if (portStateSyncWatching()) {
                snprintf(detail, sizeof(detail), "%s",
                         portTrGame("Watching another player's scene: you can move again once it's over."));
            } else if (!ssNetIsHost()) {
                /* (a pick with no name, e.g. -1 before the host's word of it, which a watcher's page showed as
                   "The host chose : you go straight in.": the adventure's line, a watcher's own) */
                const int picked = portTogetherPicked();
                if (portStateSyncWatcher()) {
                    char host[SS_NAME * 2]; /* (by name, as the watcher's notices) */
                    portStateSyncPlayerNameShown(1, host, sizeof(host));
                    if (host[0] != '\0') {
                        snprintf(detail, sizeof(detail), portTrGame("Watching %s."), host);
                    } else {
                        snprintf(detail, sizeof(detail), "%s", portTrGame("Watching the host's game."));
                    }
                } else if (picked == PORT_PICK_NONE || picked == PORT_PICK_TOGETHER ||
                           portTogetherPickName(picked)[0] == '\0') {
                    snprintf(detail, sizeof(detail), "%s", portTrGame("You're in the host's adventure."));
                } else {
                    snprintf(detail, sizeof(detail), portTrGame("The host chose %s: you go straight in."),
                             portTrGame(portTogetherPickName(picked)));
                }
            } else {
                /* (the Party... row is a Lab online: with it off, no word of it) */
                snprintf(detail, sizeof(detail), "%s",
                         portTrGame(portLabOn("online_party")
                                        ? "Everyone plays your adventure. Party... starts a game for all of you."
                                        : "Everyone plays your adventure."));
            }
            {
                /* a guest still joining (the host's adventure, its world): that step, as above */
                char line[200];
                const char* advice = portOnlineJoinAdvice();
                if (portOnlineJoinLine(line, sizeof(line))) {
                    snprintf(detail, sizeof(detail), "%s%s%s", line, advice != NULL ? "\n" : "",
                             advice != NULL ? portTrGame(advice) : "");
                } else {
                    int anyDirect = 0, anyRelay = 0, rtt = -1, p;
                    if (!ssNetIsHost()) {
                        anyDirect = (code[0] == '\0') || ssNetDirect(1);
                        anyRelay = !anyDirect;
                        rtt = ssNetRttMs(1);
                    } else {
                        for (p = 2; p <= SS_PLAYERS; p++) {
                            if (ssPeerOf(p)->valid) {
                                const int d = (code[0] == '\0') || ssNetDirect(p);
                                const int pr = ssNetRttMs(p);
                                anyDirect |= d;
                                anyRelay |= !d;
                                if (pr > rtt) {
                                    rtt = pr;
                                }
                            }
                        }
                    }
                    if (anyDirect || anyRelay) {
                        const char* kind = anyDirect && anyRelay ? "Direct + Relay"
                                           : anyDirect           ? "Direct"
                                                                 : "Relay";
                        char linkLine[96];
                        if (rtt >= 0) {
                            snprintf(linkLine, sizeof(linkLine), "%s (%d ms)", portTrGame(kind), rtt);
                        } else {
                            snprintf(linkLine, sizeof(linkLine), "%s", portTrGame(kind));
                        }
                        if (strlen(detail) + strlen(linkLine) + 2 < sizeof(detail)) {
                            snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s",
                                     detail[0] != '\0' ? "\n" : "", linkLine);
                        }
                    }
                }
            }
            break;
        }
        case PORT_SYNC_FAILED:
            /* (what failed, plainly, as the join's and the room's windows say it: port/include/port/online_fail.h) */
            portOnlineFailText(portOnlineFailKind(note), note, 1, title, sizeof(title), detail, sizeof(detail));
            break;
        default: {
            const int players = portCoopPlayers();
            const int* coop = portSettingsFind("second_player");
            snprintf(title, sizeof(title), "%s", portTrGame("Multiplayer"));
            if (coop != NULL && *coop && portTitleScope() != PORT_TITLE_NO_FILE && players < PORT_SEATS) {
                /* co-op on ("second_player", on by default), in a file: the open seats, and how to take one */
                char open[32];
                int seat;
                open[0] = '\0';
                for (seat = 2; seat <= PORT_SEATS; seat++) {
                    char who[48];
                    if (!portTogetherSeatWho(seat, who, sizeof(who))) {
                        snprintf(open + strlen(open), sizeof(open) - strlen(open), "%s%dP", open[0] ? ", " : "", seat);
                    }
                }
                snprintf(detail, sizeof(detail), portTrGame("Open seats: %s. A controller joins with {PADSTART}."),
                         open);
            } else if (players > 1) {
                snprintf(detail, sizeof(detail),
                         portTrGame("%d players on this screen. Another controller joins with {PADSTART}."), players);
            } else {
                snprintf(detail, sizeof(detail), "%s",
                         portTrGame("A controller joins with {PADSTART}. Online brings in friends from other computers."));
            }
            break;
        }
    }
    if (phase == PORT_SYNC_LINKED && portTitleScope() == PORT_TITLE_NO_FILE && sSub == SUB_MAIN) {
        /* the lobby (the title, before the host's Start): everyone's seat */
        int seat;
        detail[0] = '\0';
        for (seat = 1; seat <= PORT_SEATS; seat++) {
            char who[48];
            if (portTogetherSeatWho(seat, who, sizeof(who)) &&
                strlen(detail) + strlen(who) + 40 < sizeof(detail)) {
                snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s: %s",
                         detail[0] != '\0' ? ", " : "", portTrGame(partLabel(seat)), who);
            }
        }
    }
    if ((sSub == SUB_MAIN || sSub == SUB_INVITE) && phase != PORT_SYNC_FAILED) {
        /* a room's host on a relay whose free day is mostly used: said under the rest (online_status_pc.c) */
        char busy[400];
        if (portOnlineBusyLine(busy, sizeof(busy)) && strlen(detail) + strlen(busy) + 2 < sizeof(detail)) {
            snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s", detail[0] != '\0' ? "\n" : "",
                     busy);
        }
    }
    if (sSub == SUB_SEATS || sSub == SUB_DM || sSub == SUB_RUSH) {
        snprintf(title, sizeof(title), "%s",
                 portTrGame(sSub == SUB_SEATS ? "Who's who" : sSub == SUB_RUSH ? "Boss rush" : "Who commands the enemies?"));
        if (portTogetherSeatWaiting()) {
            snprintf(detail, sizeof(detail), "%s",
                     portTrGame("A swap waits for the next calm moment: in the field, no scene or battle."));
        }
    }
    if (sSub == SUB_HANDOFF) {
        snprintf(title, sizeof(title), "%s", portTrGame("Who takes the room?"));
        snprintf(detail, sizeof(detail), "%s",
                 portTrGame(portStateSyncHandoffBusy()
                                ? "Passing the room on: it happens at a calm moment (the field, no battle, scene or menu)."
                                : "They host from here, with your save as it stands. It happens at a calm moment: the "
                                  "field, no battle, scene or menu."));
    }
    if (sSub == SUB_PLAYERS && phase == PORT_SYNC_LINKED) {
        /* the way the games reach each other, and what the numbers are (the round trips) */
        snprintf(detail, sizeof(detail), "%s",
                 portTrGame(ssNetRoom() ? "Connected through the relay. Times are round trips over the last 10 "
                                          "seconds (the slowest tenth)."
                                        : "Connected directly, by address. Times are round trips over the last 10 "
                                          "seconds (the slowest tenth)."));
    }
    {
        /* refused for another protocol: both builds under the note, for information */
        const char *theirs, *mine;
        if (phase == PORT_SYNC_FAILED && portStateSyncRefusedBuilds(&theirs, &mine)) {
            char builds[160];
            snprintf(builds, sizeof(builds), portTrGame("Your friend's: Paper Cut %s. Yours: Paper Cut %s."), theirs,
                     mine);
            snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s", detail[0] != '\0' ? "\n" : "",
                     builds);
        }
    }
    {
        /* 0.6.0: the lowest version that plays with the newer game (online_social.h's table, or its hello's word) */
        char lowest[16], line[200];
        int mineOlder = 0;
        if (phase == PORT_SYNC_FAILED && portStateSyncRefusedLowest(lowest, sizeof(lowest), &mineOlder)) {
            snprintf(line, sizeof(line),
                     portTrGame(mineOlder ? "Paper Cut %s or newer plays with your friend's."
                                          : "Your friend needs Paper Cut %s or newer to play with you."),
                     lowest);
            snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "%s%s", detail[0] != '\0' ? "\n" : "",
                     line);
        }
    }
    if (sSub == SUB_HUB || sSub == SUB_HUB_EMOTES || sSub == SUB_HUB_SAYS) {
        /* 0.6.0's hub lobbies: where this player walks, and how many walk with them */
        const int hs = portHubState();
        snprintf(title, sizeof(title), "%s", portTrGame("Hub lobbies"));
        if (hs == PORT_HUB_IN) {
            snprintf(detail, sizeof(detail), portTrGame("In %s's hub: %d walking, %d on this map."),
                     portTrGame(portHubPlaceName(portHubPlace())), portHubWalkers(), portHubNearby());
            if (!portHubOnStreets()) {
                snprintf(detail + strlen(detail), sizeof(detail) - strlen(detail), "\n%s",
                         portTrGame("You're away from its streets: the others see you again once you're back."));
            }
        } else if (hs == PORT_HUB_JOINING) {
            snprintf(detail, sizeof(detail), "%s", portTrGame("Joining the hub..."));
        } else if (hs == PORT_HUB_FAILED) {
            snprintf(detail, sizeof(detail), "%s", portOnlineNoteTr(portHubNote(), 1));
        } else {
            snprintf(detail, sizeof(detail), "%s",
                     portTrGame("Pick a place to walk with other players. Each of you plays their own game."));
        }
    } else if (sSub == SUB_FRIENDS || sSub == SUB_FRIEND) {
        snprintf(title, sizeof(title), "%s", portTrGame("Friends"));
        snprintf(detail, sizeof(detail), "%s",
                 portTrGame("People you've played with online, remembered on this device only: no account, nothing "
                            "sent."));
    }
    if (portStreamerMode()) {
        /* streamer mode: the code and the address never on screen (dots in their shape) */
        portStreamerCode(code, codeShown, sizeof(codeShown));
        code = codeShown;
    }
    {
        /* the room code (or the address) on the right; the title and the note on the left, every word of
           them on as many lines as they take: the box grows down for them, over the rows' room (at least
           MIN_ROWS rows stay), and past that the note turns its lines' pages */
        enum { MIN_ROWS = 3, DETAIL_MAX = 12 };
        static char sTitle[2][PORT_PAUSE_WRAP_LINE], sDetail[DETAIL_MAX][PORT_PAUSE_WRAP_LINE];
        static int sPage, sPageWait;
        static char sPageOf[400];
        const char* label = NULL;
        const char* big = NULL;
        char shown[120];
        f32 bigS = 1.45f, bigW = 200.0f, bigY = 28.0f, room, extra, most;
        /* (Large text: the title and the note grow to a fifth, their lines' steps and the box with them) */
        const f32 sk = portUiGameScaleK(0.7f, 0.84f);
        const f32 titleStep = 24.0f * sk, noteStep = 20.0f * sk, over = STATUS_H * (sk - 1.0f);
        int titles, details, perPage, pages, from, shownN, i;
        if (code[0] != '\0' && phase != PORT_SYNC_FAILED) {
            label = portTrGame("Room code");
            big = code;
        } else if (hosting && phase != PORT_SYNC_FAILED && portOnlineLocalAddress(address, sizeof(address))) {
            /* (not once it failed, as the code: the note why takes the box's width) */
            char withPort[120];
            snprintf(withPort, sizeof(withPort), "%s:%d", address, portStateSyncPort());
            portStreamerCode(withPort, withPort, sizeof(withPort)); /* (streamer mode: dots) */
            gameText(withPort, shown, sizeof(shown));
            label = portTrGame("Your address");
            big = shown;
            bigS = 0.95f, bigW = 220.0f, bigY = 34.0f;
        }
        if (big != NULL) {
            const f32 full = (f32)FontGetMessageWidth(big);
            codeW = full * bigS > bigW ? bigW : full * bigS;
        }
        room = PANEL_W - 44.0f - (codeW > 0.0f ? codeW + 20.0f : 0.0f);
        if (names[0] != '\0' && (f32)FontGetMessageWidth(title) * 0.9f * sk > room) {
            /* "Playing with %s." too long for a line: the names on a line of their own, never broken inside one
               ("Playing with Test / Host.", r37 online_diag_page): the words before them, then them and what
               follows (a language that puts them first: them, then the rest) */
            const char* form = portTrGame("Playing with %s.");
            const char* at = strstr(form, "%s");
            if (at != NULL) {
                size_t pre = (size_t)(at - form);
                while (pre > 0 && form[pre - 1] == ' ') {
                    pre--;
                }
                if (pre > 0) {
                    snprintf(title, sizeof(title), "%.*s\n%s%s", (int)pre, form, names, at + 2);
                } else {
                    snprintf(title, sizeof(title), "%s\n%s", names, at + 2);
                }
            }
        }
        titles = portPauseWrapLines(title, room, 0.9f * sk, sTitle, 2);
        details = detail[0] != '\0' ? portPauseWrapLines(detail, room, 0.7f * sk, sDetail, DETAIL_MAX) : 0;
        /* (one title line and two of the note fit the box as it is: 24 a title line past it, 20 a note's; with
           Large text all of it taller by sk, the box's own growth (over) taken from the rows' room first) */
        most = (f32)(VISIBLE - MIN_ROWS) * ROW_STEP;
        perPage = 2 + (int)((most - over - (f32)(titles - 1) * titleStep) / noteStep);
        perPage = perPage < 1 ? 1 : perPage;
        pages = details > perPage ? (details + perPage - 1) / perPage : 1;
        if (pages > 1) {
            /* (the note's pages turn every 3 seconds, or manually with L/R; a new note starts at its first) */
            if (strcmp(sPageOf, detail) != 0) {
                snprintf(sPageOf, sizeof(sPageOf), "%s", detail);
                sPage = sPageWait = 0;
            } else {
                const u32 trig = wp->buttonTrg;
                if (trig & PAD_TRIGGER_L) {
                    sPage = (sPage + pages - 1) % pages;
                    sPageWait = -FPS_FRAMES(420);
                } else if (trig & PAD_TRIGGER_R) {
                    sPage = (sPage + 1) % pages;
                    sPageWait = -FPS_FRAMES(420);
                } else if (++sPageWait >= FPS_FRAMES(180)) {
                    sPage = (sPage + 1) % pages;
                    sPageWait = 0;
                }
            }
        } else {
            sPage = 0;
        }
        from = sPage * perPage;
        shownN = pages > 1 ? perPage : details;
        extra = over + (f32)(titles - 1) * titleStep + (f32)(shownN > 2 ? shownN - 2 : 0) * noteStep;
        sGrow = extra > most ? most : extra;
        sVisible = VISIBLE - (int)((sGrow + ROW_STEP - 1.0f) / ROW_STEP);
        if (sRow >= sTop + sVisible) {
            sTop = sRow - sVisible + 1; /* (the chosen row stays in view) */
        }
        winKirinukiGX(wp, 0, x + PANEL_X, y + STATUS_TOP, PANEL_W, STATUS_H + sGrow);
        winFontInit();
        if (big != NULL) {
            fitText(x + PANEL_X + PANEL_W - 20.0f, y + STATUS_TOP - 10.0f, 160.0f, 0.65f, kGrey, label, 1);
            fitText(x + PANEL_X + PANEL_W - 18.0f, y + STATUS_TOP - bigY, bigW, bigS, kHeading, big, 1);
        }
        for (i = 0; i < titles; i++) {
            fitText(x + PANEL_X + 20.0f, y + STATUS_TOP - 10.0f - (f32)i * titleStep, room, 0.9f * sk, kHeading,
                    sTitle[i], 0);
        }
        {
            /* (a button picture in the note a size to read: the "a controller" Start pill came out a grey blob) */
            const f32 iconWas = portButtonsGameIconScale(0.55f);
            for (i = from; i < details && i < from + perPage; i++) {
                fitText(x + PANEL_X + 20.0f,
                        y + STATUS_TOP - 10.0f - titleStep - 4.0f * sk - (f32)(titles - 1) * titleStep -
                            (f32)(i - from) * noteStep,
                        room, 0.7f * sk,
                        kBlack, sDetail[i], 0);
            }
            portButtonsGameIconScale(iconWas);
        }
        if (pages > 1) {
            char pos[16];
            snprintf(pos, sizeof(pos), "%d/%d", sPage + 1, pages);
            fitText(x + PANEL_X + PANEL_W - 12.0f, y + STATUS_TOP - STATUS_H - sGrow + 14.0f, 40.0f, 0.5f, kGrey, pos, 1);
        }
        portTextFitLines("online-status", detail, details, pages > 1 ? perPage : details);
    }
}

/* a row's label as drawn: the game's text of its English, but a name (a friend's, a player's, a room's on this
   network: already the menu's words or a player's own) only made the font's, never looked up to translate */
static const char* labelShown(const Row* r) {
    static char sRing[4][96];
    static int sAt;
    if (r->kind == ROW_FRIEND || r->kind == ROW_LAN_ROOM || r->kind == ROW_PLAYER || r->kind == ROW_HANDOFF_TO) {
        char* out = sRing[sAt];
        sAt = (sAt + 1) % 4;
        portTextForGame(r->label, out, sizeof(sRing[0]));
        portTextOwn(out);
        return out;
    }
    if (r->kind == ROW_LUA_MODE) { /* (a mod's party mode: its own words, UTF-8) */
        char* out = sRing[sAt];
        sAt = (sAt + 1) % 4;
        portTextForGame(r->label, out, sizeof(sRing[0]));
        return out;
    }
    if (r->kind == ROW_LUA_RESULT || (r->kind == ROW_HEADING && r->label == sLuaTitle)) {
        return r->label; /* (a player's shown name, the results' title: already the game's) */
    }
    return portTrGame(r->label);
}

/* a label's end as one that opens something: the length without its "..." (ASCII's three dots, the Japanese
   font's one), or -1 when it has none. Never a player's or a friend's name (their own letters) */
static int opensDots(const Row* r, const char* t) {
    const size_t n = t != NULL ? strlen(t) : 0;
    if (r->kind == ROW_FRIEND || r->kind == ROW_LAN_ROOM || r->kind == ROW_PLAYER || r->kind == ROW_HANDOFF_TO) {
        return -1;
    }
    if (n > 3 && strcmp(t + n - 3, "...") == 0) {
        return (int)n - 3;
    }
    if (n > 2 && (unsigned char)t[n - 2] == 0x81 && (unsigned char)t[n - 1] == 0x63 && jp()) {
        return (int)n - 2;
    }
    return -1;
}

/* the row's name as drawn: without its "..." (the game's right arrow says it opens) */
static const char* labelDrawn(const Row* r, int* opens) {
    static char sName[8][96];
    static int sAt2;
    const char* t = labelShown(r);
    const int cut = opensDots(r, t);
    *opens = 0;
    if (cut >= 0 && cut < (int)sizeof(sName[0])) {
        char* out = sName[sAt2++ & 7];
        memcpy(out, t, (size_t)cut);
        out[cut] = '\0';
        *opens = 1;
        return out;
    }
    return t;
}

void portPauseOnlineDisp(s32 camId, WindowWork* wp, s32 idx) {
    const f32 x = wp->menu[idx].x;
    const f32 y = wp->menu[idx].y;
    const int inside = wp->active == PORT_PAUSE_ONLINE_TAB + 11;
    int i;
    (void)camId;
    sDrawnAt = VIGetRetraceCount();
    sCut = 0.0f;
    if (!sSettings && !sKb.open && !sList.open && !sGrid.open && !sHelpPage.open && !portPauseNotesIsOpen() &&
        portPauseHelpLift > 0.0f && gp->retraceCount - portPauseHelpLiftAt <= 2u && !portStartMenuFitOn()) {
        /* (whole rows, the help's lift and a few units' gap; two rows always stay) */
        const f32 most = ROWS_H - sGrow - 2.0f * ROW_STEP - 14.0f; /* (sGrow: the last frame's) */
        const int rows = (int)((portPauseHelpLift + 6.0f + ROW_STEP - 1.0f) / ROW_STEP);
        sCut = (f32)rows * ROW_STEP;
        sCut = sCut > most ? most : sCut;
        sCut = sCut < 0.0f ? 0.0f : sCut;
    }
    if (sSettings) { /* Multiplayer settings...: the Settings tab's page in this one's colour, with its own Back */
        portPauseSettingsDisp(camId, wp, idx);
        return;
    }
    winBgGX(wp, PORT_PAUSE_ONLINE_TAB, x, y);
    backDisp(wp, x, y); /* (the way out, on every page of it) */
    if (sKb.open) {
        kbDisp(wp, x, y);
        return;
    }
    if (sList.open) {
        listDisp(wp, x, y);
        return;
    }
    if (sGrid.open) {
        gridDisp(wp, x, y);
        return;
    }
    if (sHelpPage.open) {
        helpDisp(wp, x, y);
        return;
    }
    if (portPauseNotesIsOpen()) {
        portPauseNotesDisp(wp, x, y);
        return;
    }
    syncStatusDisp(wp, x, y);
    if (sCut > 0.0f) {
        /* (the box shorter from its bottom: as many rows fewer, two at least; the chosen row kept in view) */
        if (sCut > ROWS_H - sGrow - 2.0f * ROW_STEP - 14.0f) {
            sCut = ROWS_H - sGrow - 2.0f * ROW_STEP - 14.0f;
            sCut = sCut < 0.0f ? 0.0f : sCut;
        }
        sVisible -= (int)((sCut + ROW_STEP - 1.0f) / ROW_STEP);
        sVisible = sVisible < 2 ? 2 : sVisible;
        if (sRow >= sTop + sVisible) {
            sTop = sRow - sVisible + 1;
        }
    }
    winKirinukiGX(wp, 0, x + PANEL_X, y + ROWS_TOP - sGrow, PANEL_W, ROWS_H - sGrow - sCut);
    for (i = sTop; i < sCount && i < sTop + sVisible; i++) {
        const Row* r = &sRows[i];
        const f32 ry = y + ROW_Y0 - sGrow - (i - sTop) * ROW_STEP;
        /* every row black as the game's own lists (the hand shows the chosen one); grey only for what this
           player can't use: a guest's Brothers mode and Party (the host chooses) */
        /* (and a Settings row its own locks hold, dimmed as the Settings page dims it) */
        const PortSettingsControl* set = settingOf(r);
        const int off = ((r->kind == ROW_BROTHERS || r->kind == ROW_PARTY) && !portTogetherCanPick()) ||
                        (set != NULL && settingLocked(set) != NULL);
        const GXColor c = off && (!inside || i != sRow) ? kGrey : kBlack;
        char value[64];
        winFontInit();
        if (r->kind == ROW_HEADING) {
            fitText(x + ROW_X - 8.0f, ry, 240.0f, 0.75f * GROW, kHeading, portTrGame(r->label), 0);
            continue;
        }
        {
            int opens = 0;
            const char* name = labelDrawn(r, &opens);
            if (opens) {
                /* a row that opens a page or a keyboard: the game's own small right arrow (the map's, win_log.c) at
                   the row's right end, 18 units kept for it (a value it has sits left of it) */
                const GXColor tint = {0x3A, 0x1C, 0x66, (u8)(off ? 0x70 : 0xFF)};
                winTexInit(*wp->res->data);
                winTexSet(0xBC, (Vec){x + VALUE_X - ONLINE_OPENS_W / 2.0f + 2.0f, ry - 9.0f, 0.0f},
                          (Vec){0.9f, 0.9f, 0.9f}, tint);
                winFontInit();
            }
            if (set != NULL && set->experimental) {
                /* its "E" after its name, as on the Settings page (port/ui_kit.h): the name gives it its room */
                const f32 tagW = PORT_UI_TAG_GAP + portUiTagWidth(0.8f * GROW);
                const f32 lw = fitText(x + ROW_X, ry, 250.0f - tagW, 0.8f * GROW, c, name, 0);
                portUiTag(x + ROW_X + lw + PORT_UI_TAG_GAP, ry, 0.8f * GROW, 0xFF);
                winFontInit();
            } else {
                fitText(x + ROW_X, ry, 250.0f, 0.8f * GROW, c, name, 0);
            }
            valueText(r, value, sizeof(value));
            if (value[0] != '\0') {
                /* an unused seat's "Open" grey, as its bar in the field is faint (but not the hand's row) */
                char who[64];
                const int unused = (r->kind == ROW_SEAT || r->kind == ROW_DM_SEAT) &&
                                   !portTogetherSeatWho(r->arg, who, sizeof(who));
                fitText(x + VALUE_X - (opens ? ONLINE_OPENS_W : 0.0f), ry, 200.0f, 0.8f * GROW,
                        unused && (!inside || i != sRow) ? kGrey : c, value, 1);
            }
        }
    }
    /* where the hand is: on every page of rows, as the Start menu's other pages (once only while more rows were
       above or below: the streamer's Online... page, six rows, had none, review) */
    if (sCount > 1) {
        char pos[16];
        snprintf(pos, sizeof(pos), "%d/%d", (int)sRow + 1, sCount);
        winFontInit();
        /* (under the panel, left of Back/Close, at a size that reads: in the panel's top margin it was tiny and
           touched the first row's value) */
        /* (the front list has two buttons there, Back to the tabs left of Close: left of both, or it lay under
           the Back's label, "Back1/8", mp_page_close_touch) */
        fitText(x + (frontList() ? TABS_RIGHT : BACK_RIGHT) - BACK_W - 12.0f, y + BACK_TOP - 3.0f, 80.0f, 0.65f,
                kHeading, pos, 1);
    }
}

const char* portPauseOnlineMsg(const char* tag) {
    if (strcmp(tag, "pc_menu_online") == 0) {
        static char sTab[256];
        portPauseWrap(portTrGame("Play together, on this screen or online: the adventure, party games, who's who."),
                      sTab, sizeof(sTab));
        return sTab;
    }
    if (strncmp(tag, "pc_menu_online_", 15) == 0) {
        return sHelp; /* the selected row's (pointAt) */
    }
    return NULL;
}
