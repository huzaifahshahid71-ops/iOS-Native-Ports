#ifndef PORT_HUD_H
#define PORT_HUD_H

/* HUD scale (Aurora backend, port/src/aurora/hud_aurora.c; settings: hud_scale,
 * 50-150 %, 100 off): the status bar, the message and choice windows and the
 * battle menus drawn larger or smaller than the game's, each about its own
 * anchor (the status bar the top of the screen, a message window its middle,
 * the battle command ring the left edge, a battle list its middle kept on
 * screen), with GXSetProjectionTransform; never a frameless <clear> message
 * window, whose text sits on the game's own art; the rest of
 * the 2D and the 3D view as they were. With the widescreen HUD on, the status
 * bar's parts stay at the frame's edges (portWideHudDx). */
#include "driver/dispdrv.h"

#ifdef __cplusplus
extern "C" {
#endif

/* dispdrv's dispDraw, before each draw callback of a camera (and with
 * callback NULL after the last). */
void portHudDraw(CameraId camId, DispCallback callback, void* param);
/* The game's files tell which draws are which (TARGET_PC). */
int portHudIsStatusBar(DispCallback callback); /* statuswindow.c */
int portHudIsMessage(DispCallback callback);   /* driver/msgdrv.c */
/* A pointer point (the 2D units, centred, y up) on a battle menu as drawn,
 * taken back to the menu's own units: list 0 the command ring, 1 a
 * sub-menu's list (battle_menu_disp.c's mouse). */
void portHudBattleMenuPoint(int list, float* gx, float* gy);
void portHudBattleMenuUnpoint(int list, float* gx, float* gy); /* (its inverse: tests' clicks on the menus) */
/* A battle menu's help window (x, y its top left, w x h, the 2D units):
 * begin 1 scales it about its own middle, kept on screen; 0 puts the menu's
 * transform back (battle_menu_disp.c's DrawMenuHelpWin). */
void portHudBattleHelpWin(int begin, float x, float y, float w, float h);
/* The status bar's scale now (1 off; widescreen_pc.c's portWideHudDx). */
extern float gPortHudStatusScale;
/* Split screen (port/split_screen.h): the status bar in player 1's view (widescreen_pc.c). tx, ty: how far it
 * moves (the game's NDC: the frame -1..1 high, x scaled as the 2D camera's); edge: the x edge it spreads to
 * and fits (the frame's, or player 1's half's side by side). 0 when not split (0, 0, the frame's edge). */
int portHudSplitPlace(float* tx, float* ty, float* edge);
/* The same for either view (0 player 1's, 1 the other players'): the other view's bar, about its half's top middle. */
int portHudSplitPlaceOf(int view, float* tx, float* ty, float* edge);
/* Split screen: the other view's status bar (statuswindow.c portStatusWinDispSplit), the game's bar as player 1's
 * stands in its view, its rows turned about: the other view's player's own face and HP on top, Mario's under them
 * (as player 1's has the partner's under his), FP, Star Points, coins and Star Power as player 1's (the party's).
 * Same size, place in its half and slide (in and out with player 1's: menus, scenes; in from its half's top as the
 * screen splits), drawn inside its half. The game's draw callback, told apart for the HUD's place here. */
int portHudIsSplitBar(DispCallback callback);
/* Whose that bar is (second_player_pc.c): 0 none (no player in the other view, or no face for its character: its
 * HP line stays). party 1-7: a partner (its face; its HP the bar's partner row's, as counted, while it is Mario's
 * partner), else hp and maxHp; rowFace, when set, is called as each row's face is drawn (0 the top row, 1 Mario's
 * row) and with -1 after (Brothers mode's Luigi: his face on top, Mario's own under it). */
typedef struct PortHudSplitBar {
    int party;
    int hp, maxHp;
    void (*rowFace)(int row);
} PortHudSplitBar;
int portCoopSplitBar(PortHudSplitBar* out);
/* Online, the same turn for the game's own bar (statuswindow.c statusWinDisp): this screen's player on top when
 * it isn't Mario's (a co-op guest playing the partner, Luigi or a companion; a watcher following such a player),
 * Mario's under them, as split screen's other bar; 0 Mario's screen (the game's bar as it is) */
int portCoopViewBar(PortHudSplitBar* out);
/* a turned bar as drawn (split 1: split screen's other bar, 0: this screen's online; its top row's HP, Mario's
   under it): a log line when it changes (tests) */
void portCoopSplitBarShown(int split, int hp, int maxHp, int marioHp, int marioMaxHp);
/* How far down the picture the status bar's rows reach as last drawn (the game's rows, a partner's, Brothers
 * mode's Luigi under them; at the HUD size), as a share of the picture's height from its top: 0 when no bar is
 * on the screen (closed, off, no field or battle frame). A toast or notice at the top of the screen goes below
 * it (port/include/port/overlay_place.h; statuswindow.c). */
float portHudStatusRowsBottom(void);
/* The same with the bar where it stands open (its slide in and out left out), from the last bar drawn: 0 before
 * any. The modes' boxes keep this room free, so they stay put while the bar slides (port/mode_hud.h). */
float portHudStatusRowsBottomOpen(void);
/* A battle menu (Mario's or the partner's command ring, a sub-list) drawn within the last few frames, from the
 * ring's first growing frame on (hud_aurora.c; the touch controls' top row steps aside for it). */
int portHudBattleMenuShown(void);
/* The status bar's numbers set to the pouch's as they are now, no counting and no change blink (statuswindow.c):
 * a mode's end giving the file's own pouch back (modes_aurora.c, raid_aurora.c). */
void portStatusWinSnap(void);
/* 1 when the bar drew this frame with its change blink's hidden half (the changed value left out, and Mario's face
 * with his HP: the game's own blink, 2 seconds after HP, FP or coins change, as after a battle's damage is healed);
 * a test's named shot waits it out (shot_aurora.c), so a capture never reads as a missing face or HP. */
int portStatusWinBlinkOff(void);
/* a battle's FP cost preview, each frame the cursor is on a move that costs FP: the FP number alone blinks
   (src/statuswindow.c) */
void portStatusWinFpPreview(void);
/* The partner row's HP counted up without the change blink after it for the next frames (a Super Block's rank
 * raise, rank_blocks_aurora.c: max and current HP both rise, the new numbers shown steady; the blink's hidden half
 * left the row reading " / 20" with no face for two seconds) */
void portStatusWinPartyQuiet(int frames);
/* The D-pad's menu hints low on the left (Party, Gear, Badges, Journal) drawn just now: 1, with their right end and
 * top in 2D units (y up); 0 when not shown (statuswindow.c). A box low in the middle stands clear of them. */
int portHudMenuHints(float* right, float* top);

#ifdef __cplusplus
}
#endif

#endif
