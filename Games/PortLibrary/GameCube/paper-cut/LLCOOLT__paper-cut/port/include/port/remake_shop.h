#ifndef PORT_REMAKE_SHOP_H
#define PORT_REMAKE_SHOP_H
/* Remake menus and windows: the shops (src/event/evt_shop.c; every shop, the badge shop and Charlieton share it) and
 * the Pianta token counter (src/event/evt_yuugijou.c) in the remake's own layouts (port/src/aurora/remake_shop_aurora.c).
 * Every place, size and motion is read at run time from the player's own remake files (port/include/port/
 * remake_layout.h); the pictures are the set's own (remake_ui_table.inc, "shops / Journal" rows). All of it is on the
 * 2D camera. Each function returns 0 when the game draws its own piece: no set, the layout missing, or that piece's
 * TTYD_REMAKE_GC_* switch set (to anything but "0") for comparing. */

#ifdef __cplusplus
extern "C" {
#endif

/* whether the remake draws the shop's item name window (0), its points windows (1) or the prize list's title and list
 * windows (2): the game's frame is then left out (winMgrDisp through portShopRemakeFrame) */
int portRemakeShopOwns(int which);
/* the price over a shelf item as the remake's Unit_Price centred on (x, y); frame is its In animation's frame (from 0
 * up to portRemakeShopPriceFrames(); the shelf window closing runs it backwards) */
int portRemakeShopPriceDisp(float x, float y, int price, float frame);
/* Unit_Price_In's length in frames (10 when the layout is missing) */
int portRemakeShopPriceFrames(void);
/* the item name's banner (the shop window's name base) centred on (x, y) times alpha. phase 1 the window opening, 2 it
 * closing, 0 open; t 0-1 through that phase: the banner runs Shop_Normal_Name_In / _Out */
int portRemakeShopNameDisp(float x, float y, int phase, float t, int alpha);
/* the shop points as Info_Shop's points plate centred on (x, y); slot 0 the shop's window, 1 the prize list's (each
 * runs its own In animation each time it shows) */
int portRemakeShopPointsDisp(float x, float y, int points, int slot);
/* the prize list as the remake's Wdw_ShopPoint: the parchment centred on (x, y) (phase and t as the name banner's,
 * running its in and out motions). 0 when the game draws its own windows; -1 while the parchment opens or closes
 * (no text yet); else its scale (2D units a remake unit), the list's text then going where portRemakeShopListAt says */
float portRemakeShopListDisp(float x, float y, int phase, float t, int alpha);
/* where the prize list's text goes, on the parchment last drawn: what 0 the title's middle, 1 row's points' right
 * end, 2 row's name's left end (row 0-9); *w the room there (its box's width), *h its box's height. 0 when unknown */
int portRemakeShopListAt(int what, int row, float* x, float* y, float* w, float* h);
/* the Pianta token counter as the remake's Info_Token centred on (x, y) */
int portRemakeTokenDisp(float x, float y, int count);
/* the coin counter window (src/event/evt_window.c coin_disp: type 0 coins, 1 Shine Sprites, 2 Star Pieces) as the
 * same plate with that icon, centred on (x, y) (TTYD_REMAKE_GC_COINWIN keeps the game's window); Owns: whether it
 * does (winMgrDisp then leaves the game's frame out) */
int portRemakeCoinWinOwns(void);
int portRemakeCoinWinDisp(float x, float y, int type, int count);

/* The item lists (src/manager/winmgr.c select_disp) as the remake's Wdw_Select_Item with the remake's goods rows, on
 * the game's rows (TTYD_REMAKE_GC_ITEMLIST keeps the game's list). Owns: whether the remake draws it (the game's frame
 * then left out). Disp: the window, sized so its rows are pitch apart with its first centred on (rowX, rowY), grown by
 * scale (the game window's open) times alpha; the title's middle in *titleX, *titleY; returns its scale (0: the
 * game's). Row: a row's button under the game's row centred on (x, y). Price: the currency's icon (0 coins, 1 Star
 * Pieces, 2 Pianta tokens) on that row, where the price's right end goes and its room. Line: the line under a new
 * item, on the rows' middle line at y */
int portRemakeItemListOwns(void);
float portRemakeItemListDisp(float rowX, float rowY, float pitch, float scale, int alpha, float* titleX,
                             float* titleY);
void portRemakeItemListRow(float x, float y, int chosen, int grey);
int portRemakeItemListPrice(float x, float y, int currency, float* right, float* room);
void portRemakeItemListLine(float x, float y);
/* the left end of a row's currency icon (its coin icon's box) on the row whose middle is (x, y): where a name must end;
 * 0 when there is no remake list */
int portRemakeItemListCoinLeft(float x, float y, float* left);

/* The Journal's front page (src/window/win_log.c) as the remake's MainMenu_Log (TTYD_REMAKE_GC_JOURNAL keeps the
 * game's list). Every Journal page is placed as the other Start menu pages are (portRemakeMenuK, hanging from the
 * frame's top) and slid with the menu. On: whether the remake draws it. Place: entry k of the n (ids: win_log.c's, 0
 * map ... 4 Tattle log, 5 on Paper Cut's) has its button centred (*x, *y) from the menu's x, y, w x h. Hand: where the
 * cursor hand points at such a button. ButtonDisp: the button with its word, chosen lit. SheetDisp: the page
 * (the remake's log sheet) in the game's page's place, slid (x, y); 0 when the game's page is drawn */
int portRemakeLogOn(void);
int portRemakeLogPlace(int n, const int* ids, int k, float* x, float* y, float* w, float* h);
void portRemakeLogHand(float x, float y, float w, float h, float* hx, float* hy);
void portRemakeLogButtonDisp(float x, float y, float w, float h, const char* word, int chosen);
int portRemakeLogSheetDisp(float x, float y);
/* the Crystal Stars page as the remake's (TTYD_REMAKE_GC_STARS keeps the game's sky). Place: slid (sx, sy),
 * where its stars turn (StarStone: *cx, *cy) and the game's carousel's scale there (*radius, 1 the game's); 0 when
 * the game's carousel stays. Disp: its sky and sheet round (cx, cy), times alpha; 0 when the game's panel is
 * drawn. Title: its title, drawn after the carousel's stars (over their tips, as the remake has it) */
int portRemakeLogStarsPlace(float sx, float sy, float* cx, float* cy, float* radius);
int portRemakeLogStarsDisp(float cx, float cy, const char* title, int alpha);
void portRemakeLogStarsTitle(float cx, float cy, const char* title, int alpha);
/* the hand on the page at rest (its Lct_C_, as the game's helpTgt); 0 when the game's carousel stays */
int portRemakeLogStarsHand(float* hx, float* hy);
/* the badge (kind 0) and recipe (1) logs as the remake's log list with its list cells (TTYD_REMAKE_GC_LOGLIST keeps the
 * game's boxes). Begin: slid (sx, sy), the grid (grid[11]: 0-1 the first cell's middle, 2 the step across, 3 the step
 * down, 4-7 the scissor's top, bottom, left, right, 8-9 the sort hint's place, 10 the page arrows' x) and the scale (0:
 * the game's grid). Sheet: the list page's sheet slid (sx, sy) and its title. Bg: the panel, the first cell's middle
 * at (c0x, c0y). Cell: a cell centred on (x, y) (its frame by parity, chosen glowing, a not-found mark). Hand: where
 * the hand points at a cell centred on (x, y). Preview: the preview's backdrop left of the cells; where the chosen
 * one's icon (*ix, *iy, *isize across) and the found count (*tx, *ty) go */
float portRemakeLogListBegin(float sx, float sy, float* grid);
void portRemakeLogListSheet(int kind, float sx, float sy, const char* title);
void portRemakeLogListBg(float c0x, float c0y);
void portRemakeLogListCell(int kind, float x, float y, int parity, int known, int chosen);
void portRemakeLogListHand(float x, float y, float* hx, float* hy);
void portRemakeLogListPreview(int kind, float c0x, float c0y, float* ix, float* iy, float* isize, float* tx,
                              float* ty);
/* the Tattle log as the remake's (TTYD_REMAKE_GC_TATTLELOG keeps the game's book), slid (cx, cy) with the
 * menu: its sheet, title, total (the known count's words) and page marks (pages, this page); 0 when the game's book
 * is drawn. Row: the page's row i (0-15: two columns of eight) on Lct_EnemyNum01-16 (row[9]: 0-1 the number's box
 * left and right, 2 the name's left, 3 its width, 4 the row's middle y, 5 the rows' pitch, 6-7 the glow's left and
 * right, 8 its height); 0 none. Glow: the chosen row's glow across x0-x1 on the row's middle y, h tall */
int portRemakeLogEnemyDisp(float cx, float cy, const char* title, const char* total, int pages, int page);
int portRemakeLogEnemyRow(float cx, float cy, int i, float* row);
/* the sort hint's place (Txt_Sort_Keyassign: its right end x, its middle y), slid (cx, cy) with the menu; 0 none */
int portRemakeLogEnemySort(float cx, float cy, float* x, float* y);
void portRemakeLogEnemyGlow(float x0, float x1, float y, float h);

#ifdef __cplusplus
}
#endif
#endif
