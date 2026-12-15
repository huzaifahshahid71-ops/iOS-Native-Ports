#ifndef PORT_COMPANION_H
#define PORT_COMPANION_H

/* The second-screen companion (docs/SECOND_SCREEN_MENU.md): the Start menu's
 * information live, the map and the battle, on a second screen.
 *
 * Two layers. The game side (port/src/common/companion_pc.c) fills a plain
 * snapshot from the game's state a few times a second while a presenter
 * shows it, and keeps a small queue of taps. A presenter draws the snapshot
 * on its platform: a second window on the desktop
 * (port/settings/features/companion.cpp), a Presentation on an Android
 * device's second display (port/android, TtydCompanion.java).
 *
 * A tap never changes the game directly: portInputApply puts the next one in
 * controller 1's read (its analogA and analogB, which the game never reads),
 * and the game acts on it from there (portCompanionRoute, from makeKey), as it
 * would on a button. So it stays the same for online co-op, where both
 * games run from the same input. Plain C: no game or SDK types. */

#include "port/area_maps.h"

#ifdef __cplusplus
extern "C" {
#endif

#define PORT_COMPANION_NAME 48
#define PORT_COMPANION_ITEMS 20
#define PORT_COMPANION_BADGES 48
#define PORT_COMPANION_ENEMIES 8
#define PORT_COMPANION_ORDER 12
#define PORT_COMPANION_DOTS 32
#define PORT_COMPANION_TEXT 600

typedef struct PortCompanionMember {
    int id;     /* 0 Mario, 1-7 the partners (1 Goombella, 2 Koops, 3 Bobbery, 4 Yoshi, 5 Flurrie, 6 Vivian, 7 Ms. Mowz) */
    int hp, maxHp;
    int rank;   /* a partner's level (0 normal, 1 super, 2 ultra) */
    int out;    /* the partner with Mario now */
    char name[PORT_COMPANION_NAME]; /* UTF-8, the game's own */
} PortCompanionMember;

typedef struct PortCompanionItem {
    int id;
    int hp, fp;   /* what it restores in the field menu (0 for none) */
    int usable;   /* the Start menu could use it now */
    char name[PORT_COMPANION_NAME];
} PortCompanionItem;

typedef struct PortCompanionBadge {
    int id, count, bp;
    char name[PORT_COMPANION_NAME];
} PortCompanionBadge;

typedef struct PortCompanionEnemy {
    int unitId;
    int known;       /* its kind has been tattled */
    int hpShown;     /* known, or Peekaboo worn */
    int hp, maxHp, defense;
    int acting;      /* its turn now */
    char name[PORT_COMPANION_NAME];
    char text[PORT_COMPANION_TEXT]; /* the Tattle Log's description */
} PortCompanionEnemy;

typedef struct PortCompanionDot {
    float x, z;
    int kind; /* 0 Mario, 1 the partner, 2 someone to talk to, 3 an enemy */
} PortCompanionDot;

typedef struct PortCompanionSnapshot {
    unsigned serial; /* counts the fills */
    int scene;       /* 0 no game (title, file select), 1 the field, 2 a battle */
    int fieldReady;  /* a tap can act now (the field, nothing in the way) */
    /* the Start menu */
    int level, starPoints, coins, starPieces, shineSprites;
    int fp, maxFp, bp, maxBp;
    int sp, maxSp;    /* Star Power, 100 a star */
    int crystalStars; /* bit n-1: the nth Crystal Star's power */
    char crystalNames[7][PORT_COMPANION_NAME];
    /* the game's names for a coin, a Star Piece and a Shine Sprite */
    char coinName[PORT_COMPANION_NAME], pieceName[PORT_COMPANION_NAME], spriteName[PORT_COMPANION_NAME];
    int memberCount;  /* Mario first, then the partners who have joined */
    PortCompanionMember members[8];
    int itemCount;
    PortCompanionItem items[PORT_COMPANION_ITEMS];
    int badgeCount, badgeTotal; /* the kinds worn (grouped), and every one worn */
    PortCompanionBadge badges[PORT_COMPANION_BADGES];
    /* the map */
    char area[PORT_COMPANION_NAME], map[16];
    char hint[160];   /* where the story goes next */
    int pieces, piecesTotal, sprites, spritesTotal; /* this room's (found, of) */
    float boxMin[2], boxMax[2]; /* the room's extent (x, z) */
    int dotCount;
    PortCompanionDot dots[PORT_COMPANION_DOTS];
    /* the area's map (port/include/port/area_maps.h; roomCount 0: none) */
    PortAreaView areaMap;
    /* the battle */
    int turn;
    int enemyCount;
    PortCompanionEnemy enemies[PORT_COMPANION_ENEMIES];
    int orderCount;   /* who acts this phase, in order */
    char order[PORT_COMPANION_ORDER][PORT_COMPANION_NAME];
    int orderActive;  /* the one acting (-1: none) */
    /* watching an online room (port/include/port/spectate.h): whom it can follow (the players, then the free
       camera; 0: not watching) and the one followed */
    int watchCount, watchPick;
    char watchNames[5][PORT_COMPANION_NAME];
} PortCompanionSnapshot;

/* The companion is on: on Android its setting ("second_screen", on by
 * default; shown only on a dual-screen device); elsewhere only for tests and
 * development, $TTYD_COMPANION_WINDOW=1 (a window of its own, no setting). */
int portCompanionSetting(void);
/* Android (TtydCompanion.java): the device has a second display of its own
 * (built in, not an external monitor or a cast screen); the setting shows. */
void portCompanionSetDualScreen(int dual);
int portCompanionDualScreen(void);
/* The setting "second_screen_bg" (Second screen background: 0 the purple, the default; 1 black, for an
 * OLED screen and the DS's look): what every presenter and the menu's picture draw behind the menu. Any
 * thread (declared at start by the presenter's settings file). */
int portCompanionBlackBackground(void);
/* A presenter is showing the companion (the snapshot is filled meanwhile). */
void portCompanionSetActive(int active);
int portCompanionShowing(void);
/* Another reader wants the snapshot filled (the side bars' info, port/settings/features/side_bars.cpp); it does
 * not count as a presenter showing (portCompanionShowing stays as it is). */
void portCompanionWant(int want);
/* Once per game frame (vi_aurora.c): the snapshot filled every few frames
 * while a presenter is showing it. */
void portCompanionFrame(void);
/* The snapshot as last filled, copied (any thread). */
void portCompanionCopy(PortCompanionSnapshot* out);
/* The snapshot as text, one "key value" per line (Android's presenter):
 * returns its length. */
int portCompanionText(char* out, int size);

/* Taps (any thread), queued until the game reads them as input. */
enum {
    PORT_COMPANION_TAP_ITEM = 1,    /* arg: the item's place in the bag; target 0 Mario, 1 the partner out */
    PORT_COMPANION_TAP_PARTNER = 2, /* arg: the partner to switch to (1-7) */
    PORT_COMPANION_TAP_ITEM_ON = 3, /* arg: the item's place in the bag; target: 0 Mario, else that partner (a member, port/members.h: 1-28) */
    PORT_COMPANION_TAP_BADGE = 4,   /* arg: a badge's place in the badge list (0-199), worn or taken off */
    PORT_COMPANION_TAP_SORT = 5,    /* arg: pouchSortItem's mode (the second screen's Start menu sorted) */
    /* From 6 on a tap takes no target, and portCompanionTapValue's value can be more than a byte: */
    PORT_COMPANION_TAP_FORM = 6,    /* value: a Start menu form's row acted on (pause_settings_aurora.c's) */
    /* 7: retired (the second screen's warp map warp, 0.5.x); kept unused so the numbers after it stay */
    PORT_COMPANION_TAP_TRAVEL = 8,  /* value: fast travel's way in (portAreaExits) */
    PORT_COMPANION_TAP_MAIL = 9,    /* arg: a letter read (its mail id) */
    PORT_COMPANION_TAP_PICK = 10,   /* value: a party game's pick << 16 | its arg (port/together.h) */
    PORT_COMPANION_TAP_YOSHI = 11,  /* arg: Yoshi's colour (0-6, the Wardrobe's row) */
    PORT_COMPANION_TAP_ASK = 12,    /* arg: PORT_COMPANION_ASK_* */
    PORT_COMPANION_TAP_WATCH = 13,  /* arg: whom a watcher watches (the snapshot's watchNames): this game's own
                                       view, taken at once (portSpectatePick), never the controller's input */
};
enum {
    PORT_COMPANION_ASK_MAILBOX = 1,  /* the Mailbox SP into the pouch, as the Start menu's opening adds it */
    PORT_COMPANION_ASK_DIARY = 2,    /* the Ragged Diary read */
    PORT_COMPANION_ASK_LAUNCHER = 3, /* back to the launcher (asked and confirmed there) */
    PORT_COMPANION_ASK_LEAVE = 4,    /* the mode running left (asked and confirmed there) */
};
void portCompanionTap(int kind, int arg, int target);
/* A tap of kind 6 or more with a value of up to 32 bits: its upper bytes go first, a tap each (one a
 * frame, as every tap), the last one carries the kind. */
void portCompanionTapValue(int kind, unsigned value);

/* The input path (port/src/common/input_pc.c, portInputApply): the next tap
 * into controller 1's read. pad: PADStatus[4]. */
struct PADStatus;
void portCompanionApplyPad(struct PADStatus* pad);
/* makeKey (src/system.c), after the read: the tap in controller 1's input
 * this frame, if any, for the game to act on. */
void portCompanionRoute(void);
/* win_main.c, when the Start menu could open: the item tapped this frame
 * used, as the Start menu would; nonzero when one was. */
int portCompanionFieldItem(void);
/* win_main.c, there too: the badge tapped this frame worn or taken off, as
 * the badge list does, or the sort tapped made; nonzero when one was. */
int portCompanionFieldBadge(void);
/* win_main.c, there too: the rest of what the second screen's menu asks the game to do (a form's row, the
 * warp map's warp, fast travel, a letter read, the Mailbox SP, a party game, Yoshi's colour, back to the
 * launcher, a mode left), done as the Start menu does it; nonzero when one was. */
int portCompanionFieldMore(void);
/* win_main.c, there too: the Ragged Diary asked for (1: read it, as the Start menu's item list starts it). */
int portCompanionDiary(void);
/* Aurora's part of portCompanionFieldMore (companion_menu_aurora.c; nothing in the headless build): the
 * taps whose doing is Aurora's (a form's row, the warp map, a party game, Yoshi, the launcher, a mode
 * left); nonzero when it was one of them. */
int portCompanionPortTap(int kind, unsigned value);
/* gameplus_pc.c portQuickSwapPoll: the partner tapped this frame (0: none). */
int portCompanionPartner(void);

/* The controller on the second screen's menu (the Lab "second_screen_controls", docs/SECOND_SCREEN_MENU.md):
 * with the second screen's menu live, Start (or a D-pad shortcut) in the field doesn't open the game's own
 * Start menu over the field: the game holds still as under it (win_main.c's state PORT_WIN_SECOND_SCREEN) and
 * controller 1's input drives the second screen's menu instead; Start, or B on its tab row, gives it back,
 * and so does a choice that closes the Start menu (an item used, a partner chosen).
 * win_main.c, where the Start menu would open: nonzero when it goes to the second screen instead. */
#define PORT_WIN_SECOND_SCREEN 50
int portCompanionFocusWanted(void);
/* The hand-over begun (page: the D-pad shortcut's tab, 1-4, the second screen's menu opened on it; -1 Start:
 * where it is). */
void portCompanionFocusBegin(int page);
/* win_main.c's state PORT_WIN_SECOND_SCREEN, each frame: this frame's buttons (winMain's, with the D-pad as
 * directions) passed to the second screen's menu, its choices done as at state 0; returns 0 to stay, -1 to
 * give the controller back (state 3), or a partner (1-7) to switch to (state 100). */
int portCompanionFocusFrame(unsigned trg, unsigned rep, unsigned dirTrg, unsigned dirRep);
/* The controller is on the second screen's menu now. */
int portCompanionFocused(void);
/* companion_menu_aurora.c, in its frame: the controller's keys this frame (8, as portCompanionMenuKey's);
 * 0 when not focused. */
int portCompanionFocusKeys(unsigned* keys);
/* companion_menu_aurora.c: the controller given back (B on its tab row, a choice made); the page the
 * hand-over asked for, once (-1: none). */
void portCompanionFocusLeave(void);
int portCompanionFocusPage(void);
/* The on-screen buttons under the second screen's menu: shown (1) without the Lab, else as the setting
 * "second_screen_buttons" says (0 hidden by default: the menu takes the controller and touch itself). */
int portCompanionButtonsShown(void);
/* The presenters take touch as presses, moves and lifts (portCompanionMenuTouch) rather than taps: the Lab. */
int portCompanionTouchMode(void);

/* The desktop's presenter (port/settings/features/companion.cpp; nothing on
 * Android and iOS): every SDL event first, nonzero for one of its window's
 * (used there, for no one else); each presented frame (vi_aurora.c), the
 * window opened, drawn or closed as the setting says; and closed at exit. */
int portCompanionEvent(const void* sdlEvent);
void portCompanionDraw(void);
void portCompanionShutdown(void);

/* The game's text (msgSearch's, Latin-1 or the JP release's Shift-JIS) as
 * UTF-8 without its tags, on one line; with lines, a new page (<p>) starts a
 * new line. */
void portCompanionUtf8(const char* game, char* out, int size, int lines);
/* The same for text of a given release's encoding (jp: Shift-JIS, else Latin-1): another disc's text
 * (port/include/port/dual_text.h). */
void portCompanionUtf8As(const char* game, char* out, int size, int lines, int jp);

#ifdef __cplusplus
}
#endif

#endif
