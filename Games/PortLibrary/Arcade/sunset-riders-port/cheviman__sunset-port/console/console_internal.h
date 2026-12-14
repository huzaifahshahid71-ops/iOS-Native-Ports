/**
 *    Name:        console_internal.h
 *    Description: what the console's files share (console.h is what the ports see)
 *    Version:     0.1.0
 *    Created:     10-12-2026
 *    Modified:    10-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SSRIDERS_CONSOLE_INTERNAL_H
#define SSRIDERS_CONSOLE_INTERNAL_H

#include "console.h"
#include "game.h"                /* the decompiled program (src/game.h: its functions, ram.h, support.h) */
#include "ssriders/machine.h"

#include <stdbool.h>
#include <stdint.h>

/* The attract mode's steps (dispatch_attract_step, mode_step's low byte) the console shows */
#define ATTRACT_CREDITED    1u      /* the riders' PRESS START, shown with credits (free play has them always) */
#define ATTRACT_STORY       3u      /* the story: the ride into town, the outlaw, the duel, the riders, the sunset */
#define STORY_SUNSET        98u     /* ... its scene_subsubstep from the black before the sunset on (the picture's step) */
#define ATTRACT_DEMO        5u      /* the demo: its WANTED poster, then its stage played */
#define ATTRACT_TITLE       4u      /* the star, SUNSET RIDERS and KONAMI: the menu's screen */
#define ATTRACT_KONAMI      8u      /* the Konami logo, flown in */
#define ATTRACT_AFTER_LOGO  9u      /* the step after it: the attract mode starting over */
#define TITLE_STILL_SCENE   3u      /* the title step's game_scene once its picture is whole: a countdown, ... */
#define TITLE_STILL_LEFT    2u      /* ... held with this left of it (at its start the zoom's flash is still on) */
#define GAME_MODE_ATTRACT   1u
#define GAME_MODE_PLAY      2u

/* The game's scenes in play (game_scene) the console treats apart */
#define SCENE_STAGE         4u      /* the stage: the pause */
#define SCENE_STAGE_END     5u      /* the bounty and what follows it, to the next stage */
#define SCENE_PLAY_ENDED    6u
#define SCENE_END_SCREEN    7u      /* its continues (scene_step 0-2), a button to go on (3-7), the initials (8) */
#define SCENE_BONUS         8u      /* the bonus stage: the pause */

#define JOIN_FRAMES         4       /* a START's button on the board: released a frame, then held three */
#define MOVE_SOUND          0x25u   /* the name entry's letter changed (update_initials_entry): a line or a value of
                                       the menus changed */

/* What the console shows */
enum
{
	PAGE_PRESENTATION,      /* the Konami logo with the stampede, the ChevimanPorts splash */
	PAGE_ATTRACT,           /* the game's own attract mode, the menu left alone: any button back to it */
	PAGE_MENU,
	PAGE_BOUNTY,            /* BOUNTY HUNT's modes (bounty.c) */
	PAGE_OPTIONS,
	PAGE_CONTROLS,
	PAGE_VIDEO,
	PAGE_SOUND,
	PAGE_KONAMI,            /* the KONAMI CODE's page */
	PAGE_SOUND_TEST,
	PAGE_CHOICE,            /* the rider choice, on the game's riders screen (riders.c) */
	PAGE_STARTING,          /* the players' buttons pressed on the board until the game starts */
	PAGE_GAME,
	PAGE_LAN,               /* MULTIPLAYER: HOST, JOIN, NAME, BACK (lan.c), */
	PAGE_LAN_NAME,          /* its NAME, */
	PAGE_LAN_ROOMS,         /* JOIN's rooms found, */
	PAGE_LAN_ROOM,          /* and the room's devices */
	PAGE_COUNT
};

/* BOUNTY HUNT's modes (console/bounty.c), in the order of the page's lines */
enum
{
	HUNT_NONE,              /* ARCADE's game, the KONAMI CODE page's */
	HUNT_FREE_PLAY,         /* the whole game, as many continues as STARTs */
	HUNT_BOSS_RUSH,         /* the wanted men one after another */
	HUNT_BONUS_STAGES,      /* the two bonus rounds in a row */
	HUNT_LONE_RIDER,        /* one player against what four would face */
	HUNT_KINDS
};

typedef struct
{
	int page;                   /* PAGE_* */
	int line;                   /* the page's chosen line */
	uint32_t frame;             /* frames on this page */
	uint32_t idle;              /* frames on the menu with no input */
	uint32_t actions;           /* ACTION_BIT()s newly pressed, taken by the page's next frame */
	int chooser;                /* the player of the last menu action (0-3) */
	/* who plays whom (riders.c): each player's seat (the board's player: 0 Steve to 3 Cormano), -1 with none */
	int seat[CONSOLE_PLAYERS];
	int cursor[CONSOLE_PLAYERS];    /* the choice: the rider a player is on, -1 not in it */
	bool picked[CONSOLE_PLAYERS];
	int chosen_frames;              /* ... the frames since everyone in it picked */
	bool coin_start;                /* ... COINS: START or SHOOT with a coin in has asked for the game */
	uint8_t coins[CONSOLE_PLAYERS];         /* COINS: each player's coins not yet in a slot, */
	uint8_t coin_pulse[CONSOLE_PLAYERS];    /* ... and each slot's frames left of the coin going into it */
	int screen_frames;          /* the menu's scenery: the frames of the demo's stage played behind the black */
	bool skipping;              /* in a game: START in a scene, the game hurried to the next stage or bonus round */
	bool song_asked;            /* the menus' song: asked for since the menu was opened (SOUND TEST: not yet), */
	int song_frames;            /* ... and the frames since */
	int change[CONSOLE_PLAYERS];    /* in a game: the seat + 1 of a player's "1P < BOB >" line, 0 for none */
	uint8_t starters;           /* PAGE_STARTING: the seats that start, a bit each */
	uint8_t players;            /* the players who have been in the game, a bit each: RESTART's and the continues' */
	uint8_t out;                /* in a game: players with no continues left, who cannot come back */
	uint8_t playing;            /* in a game: the players in it at the last frame (a return is a continue) */
	uint8_t continues_used[CONSOLE_PLAYERS];
	uint8_t join[CONSOLE_PLAYERS];     /* frames left of the button a START puts on the board */
	uint8_t held[CONSOLE_PLAYERS];     /* each player's controls at the last frame */
	uint8_t shooting[CONSOLE_PLAYERS]; /* AUTO SHOOT: the frame of the shot's cycle SHOOT held has got to */
	int controls_player;        /* PAGE_CONTROLS */
	int controls_waiting;       /* the control waiting for a key, or -1 */
	int controls_settle;        /* frames left without actions after a binding */
	bool controls_defaults;
	bool settings_taken;        /* the game's own settings read (CONSOLE_GAMES_OWN) */
	int stereo_sent;            /* the stereo command sent to the sound board: 0, 1, or -1 before the first */
	bool quitting;              /* QUIT or RESTART: the game ended at its next frame */
	bool restarting;
	bool quit;                  /* EXIT */
	bool arcade_test;
	/* the KONAMI CODE's (console/konami.c): the page's choices, and the game they start */
	int konami_stage;           /* 0 .. KONAMI_STAGES - 1 */
	bool infinite_lives;
	bool invincible;
	bool one_shot;              /* a rider's shot kills what it hits */
	int same_rider;             /* 0 off, 1-4: Steve, Billy, Bob, Cormano */
	bool konami;                /* the game is one of the page's */
	bool stage_pending;         /* ... not at its stage yet */
	int settle;                 /* frames of the stage played before its bonus round is forced */
	int covered;                /* frames the black screen has held */
	bool lan_start_due;         /* a LAN game's board reset: its choice opens once the title is up (lan.c) */
	int hunt;                   /* the game being started or played is BOUNTY HUNT's: HUNT_* */
} console_state_t;

extern console_state_t console;

/* console.c */
void console_open_page(int page);
void console_start_game(uint8_t starters);    /* PAGE_STARTING: the seats that start, a bit each */
bool console_can_return(int player);          /* a continue left for him, or not in the game yet */
bool console_credited(int player);            /* COINS: a coin of the player's in their rider's slot, or due */

/* riders.c */
void riders_open(int player);                 /* the choice, 'player' in it */
void riders_input(const uint8_t fresh[CONSOLE_PLAYERS], uint8_t starts);    /* the choice's newly pressed */
void riders_frame(uint32_t actions);          /* one frame of the choice: its screen held, the game started */
void riders_coin(int player);                 /* COINS: a player's coin brings them into the choice */
void riders_overlay(console_picture *picture);
int console_player_of(int seat);              /* the player on a seat, -1 for none */
bool riders_change_open(int player);          /* a game's "1P < BOB >" line: false when it cannot open */
void riders_change_frame(int player, uint8_t fresh, bool start);
void riders_change_overlay(console_picture *picture);
void console_apply_settings(void);            /* the settings onto the game (its EEPROM block in RAM) */
void console_attract_step(unsigned step);     /* the attract mode at 'step' (ATTRACT_*, or 0 from its start) */
void console_show_title(void);                /* the game over (if one is on) and the attract's title */
bool console_title_still(void);               /* the title's picture whole: the menu holds it there */

/* screen.c: the menu's screen */
void screen_open(void);       /* the game over (if one is on), and the menu's picture from its start */
void screen_leave(void);      /* the title again, before something else starts from the menu */
bool screen_frame(void);      /* whether the attract's step runs this frame: until the picture is whole */
bool screen_demo_building(void);   /* a demo picture not whole yet, behind the black */
void screen_overlay(console_picture *picture, int lines_top, int lines_height);    /* under the menus' letters */

/* konami.c */
#define KONAMI_STAGES       10      /* the eight stages and the two bonus rounds */
const char *konami_stage_label(int index);    /* "1" to "8", "BONUS 1" */
const char *konami_stage_name(int index);     /* the stage's bounty poster's */
bool konami_code_entered(uint32_t actions);   /* the menu's newly pressed: true as the code ends */
void konami_unlock(void);                     /* the menu's line from now on, and the coin's sound */
void konami_game_begins(void);
void konami_game_over(void);                  /* the riders their own again */
void konami_game_frame(void);                 /* before the game's own frame */
bool konami_covering(void);                   /* a bonus round on its way: nothing of the game shows */
void konami_overlay(console_picture *picture);

/* bounty.c */
void bounty_start(int hunt, int player);      /* the page: the rider choice, then the mode's game */
void bounty_to_page(void);                    /* a mode over or left: BOUNTY HUNT's page at its line */
int bounty_lives(int options);                /* the lives a credit: the mode's, or OPTIONS' */
int bounty_continues(int options);            /* ... and the continues */
bool bounty_may_join(int player);             /* LONE RIDER: the one who started it alone */
bool bounty_box_blank(int seat);              /* ... and nothing in the others' boxes */
void bounty_filter_inputs(uint8_t pressed[CONSOLE_PLAYERS], uint8_t fresh[CONSOLE_PLAYERS], uint8_t *starts);
void bounty_game_begins(void);
bool bounty_game_frame(void);                 /* before the game's own frame; true: it is not to run */
void bounty_controls(void);                   /* BOSS RUSH's crossing: its riders on the board */
bool bounty_covering(void);                   /* under black: nothing of the game shows */
void bounty_overlay(console_picture *picture);
void bounty_describe(char *text, size_t size);

/* presentation.c */
enum
{
	PRESENTATION_GAME,      /* the game's attract step runs too */
	PRESENTATION_HOLD,      /* the game's picture stands */
	PRESENTATION_OVER,      /* it ran to its end: the attract mode follows */
	PRESENTATION_SKIPPED    /* a button: the menu */
};

void presentation_start(void);
int presentation_frame(uint32_t actions);    /* one frame of it: PRESENTATION_* */
void presentation_overlay(console_picture *picture);

/* menu.c */
void menu_frame(uint32_t actions);            /* one frame of the menu's pages (the title behind them) */
void menu_overlay(console_picture *picture);
void menu_return(void);                       /* from the choice: the menu again, its line the one that opened it */
void menu_pause_overlay(console_picture *picture, int choice);

/* draw.c: x are the board's (from -picture->left to SSRIDERS_VIDEO_WIDTH - 1 + picture->right), y from 0 to
   SSRIDERS_VIDEO_HEIGHT - 1; colours 0x00RRGGBB */
bool draw_load_splash(const char *folder);    /* chevimanports.bmp */
/* An ink: one of the game's palettes (a colour code of its fixed layer's, its pens as the palette RAM has them) or
   one colour 0x00RRGGBB, shaded by pen */
#define INK_PALETTE      0x01000000u
#define INK_WHITE        (INK_PALETTE | 6u)     /* its texts' warm white */
#define INK_BLUE         (INK_PALETTE | 5u)     /* ... light blue */
#define INK_GOLD         (INK_PALETTE | 3u)     /* ... gold: the chosen line */
#define INK_HEADING      (INK_PALETTE | 4u)     /* the big names' own, pink to red */
#define INK_OFF          0x808080u              /* an entry that does nothing yet */

/* (size 1: the game's 8 x 8 letters; 2: its big ones, 16 x 16; y the letters' top) */
int draw_text_width(const char *text, int size);
void draw_text(console_picture *picture, int x, int y, int size, uint32_t ink, const char *text);
void draw_text_centred(console_picture *picture, int y, int size, uint32_t ink, const char *text);
/* the console's own 5 pixel letters, centred ("@cheviman" and the version) */
void draw_small_letters_centred(console_picture *picture, int y, uint32_t colour, const char *text);
void draw_shade(console_picture *picture, int x, int y, int width, int height, int keep);    /* keep 0-256 */
void draw_fill(console_picture *picture, int x, int y, int width, int height, uint32_t colour);
void draw_splash(console_picture *picture, int brightness);    /* 0-256, centred on black */

/* WIDE (console/wide.c; console/stub_wide.c without it) */
void console_wide_menus(void);      /* the menus: no WIDE */
int console_wide_presentation(void);    /* the presentation: all of WIDE's columns (a side's) */
void wide_power_on(void);

/* MULTIPLAYER (lan.c; console.h has what the ports call): its pages, opened from the menu's line, and its game's part
   in the attract mode's frames (its start, its end), the way back to its page, and what it draws over every picture */
#define MENU_LINE_MULTIPLAYER   2
void console_lan_page_open(void);
void console_lan_page_frame(uint32_t actions);
void console_lan_page_overlay(console_picture *picture);
void console_lan_attract(void);
bool console_lan_back_to_page(void);
void console_lan_overlay(console_picture *picture);

#endif
