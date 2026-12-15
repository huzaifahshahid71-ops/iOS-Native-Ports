#ifndef PORT_REMAKE_NAMEENT_H
#define PORT_REMAKE_NAMEENT_H
/* Remake menus and windows: the name entry (src/nameent.c: a file's name, Yoshi's) in the remake's keyboard
 * (port/src/aurora/remake_nameent_aurora.c, Aurora only; callers guard with TTYD_BACKEND_AURORA). The places, sizes
 * and motions are asked of the player's own keyboard layouts (window, unit and button) by bone and
 * animation name at run time (port/include/port/remake_layout.h); the pictures are the set's (remake_ui_table.inc
 * "name entry" rows, kb_*). The game's grid (14 columns of three blocks of five, nine rows), its side buttons and its
 * input stay the game's: each cell is drawn as a key where the remake's keyboard puts that block's row and column.
 * The 2D units here are the name entry's (608 x 480 from the middle, y up). TTYD_REMAKE_GC_NAMEENT keeps the game's. */

#ifdef __cplusplus
extern "C" {
#endif

/* 1 when the name entry is drawn in the remake's keyboard (the set's pictures and the layouts are there) */
int portRemakeNameEntOn(void);
/* the middle of the grid's cell (col 0-13, row 0-8) as a key, or, side 1, of the side button on that row (rows 4-7);
 * hw, hh its half width and height (NULL: not wanted); 2D units. 1 when drawn so */
int portRemakeNameEntCell(int col, int row, int side, float* x, float* y, float* hw, float* hh);
/* the End question's answer i (0 Yes, 1 No) as a button: its middle and half sizes; 1 when drawn so */
int portRemakeNameEntAnswer(int i, float* x, float* y, float* hw, float* hh);
/* the box the grid and its side buttons cover (x0, y0 lower left, x1, y1 upper right) */
int portRemakeNameEntBounds(float* x0, float* y0, float* x1, float* y1);
/* a key (side 0) or side button (side 1) was pressed: its press motion */
void portRemakeNameEntPress(int col, int row, int side);

typedef struct {
    const char* const* table; /* the grid, 14 a row (NULL: no key there) */
    int cols;
    int sideRow0; /* the first row of the side buttons (4 with the kana's four, 6 with Back and Done) */
    const char* const* sideWords; /* the side buttons' words, rows 4-7 (NULL entries for rows not shown) */
    const char* name; /* the name typed so far */
    int wide; /* 1: each letter of the name is two bytes (the kana), 0 one */
    int nameLen;
    int cursorX, cursorY;
    int state; /* 0 typing, 100 the End question */
    int confirmSel;
    float mask; /* 0-1: the End question coming in */
    const char* prompt; /* the title's words */
    const char* question, *yes, *no; /* the End question's */
} PortRemakeNameEnt;

/* the screen (the game's background drawn before it, its hand after it) */
void portRemakeNameEntDisp(const PortRemakeNameEnt* d);

#ifdef __cplusplus
}
#endif
#endif
