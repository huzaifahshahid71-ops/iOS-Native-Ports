/* The remake's shops on the headless build (port/include/port/remake_shop.h): no remake pictures there, so the game
 * draws its own windows. */
#include "port/remake_shop.h"

int portRemakeShopOwns(int which) {
    (void)which;
    return 0;
}
int portRemakeShopPriceDisp(float x, float y, int price, float frame) {
    (void)x; (void)y; (void)price; (void)frame;
    return 0;
}
int portRemakeShopPriceFrames(void) { return 10; }
int portRemakeShopNameDisp(float x, float y, int phase, float t, int alpha) {
    (void)x; (void)y; (void)phase; (void)t; (void)alpha;
    return 0;
}
int portRemakeShopPointsDisp(float x, float y, int points, int slot) {
    (void)x; (void)y; (void)points; (void)slot;
    return 0;
}
float portRemakeShopListDisp(float x, float y, int phase, float t, int alpha) {
    (void)x; (void)y; (void)phase; (void)t; (void)alpha;
    return 0.0f;
}
int portRemakeShopListAt(int what, int row, float* x, float* y, float* w, float* h) {
    (void)what; (void)row; (void)x; (void)y; (void)w; (void)h;
    return 0;
}
int portRemakeTokenDisp(float x, float y, int count) {
    (void)x; (void)y; (void)count;
    return 0;
}
int portRemakeCoinWinOwns(void) { return 0; }
int portRemakeCoinWinDisp(float x, float y, int type, int count) {
    (void)x; (void)y; (void)type; (void)count;
    return 0;
}
int portRemakeItemListOwns(void) { return 0; }
float portRemakeItemListDisp(float rowX, float rowY, float pitch, float scale, int alpha, float* titleX,
                             float* titleY) {
    (void)rowX; (void)rowY; (void)pitch; (void)scale; (void)alpha; (void)titleX; (void)titleY;
    return 0.0f;
}
void portRemakeItemListRow(float x, float y, int chosen, int grey) {
    (void)x; (void)y; (void)chosen; (void)grey;
}
int portRemakeItemListCoinLeft(float x, float y, float* left) {
    (void)x; (void)y; (void)left;
    return 0;
}
int portRemakeItemListPrice(float x, float y, int currency, float* right, float* room) {
    (void)x; (void)y; (void)currency; (void)right; (void)room;
    return 0;
}
void portRemakeItemListLine(float x, float y) {
    (void)x; (void)y;
}
int portRemakeLogOn(void) { return 0; }
int portRemakeLogPlace(int n, const int* ids, int k, float* x, float* y, float* w, float* h) {
    (void)n; (void)ids; (void)k; (void)x; (void)y; (void)w; (void)h;
    return 0;
}
void portRemakeLogHand(float x, float y, float w, float h, float* hx, float* hy) {
    *hx = x - 0.5f * w;
    *hy = y;
    (void)h;
}
void portRemakeLogButtonDisp(float x, float y, float w, float h, const char* word, int chosen) {
    (void)x; (void)y; (void)w; (void)h; (void)word; (void)chosen;
}
int portRemakeLogStarsDisp(float cx, float cy, const char* title, int alpha) {
    (void)cx; (void)cy; (void)title; (void)alpha;
    return 0;
}
void portRemakeLogStarsTitle(float cx, float cy, const char* title, int alpha) {
    (void)cx; (void)cy; (void)title; (void)alpha;
}
int portRemakeLogEnemyDisp(float cx, float cy, const char* title, const char* total, int pages, int page) {
    (void)cx; (void)cy; (void)title; (void)total; (void)pages; (void)page;
    return 0;
}
void portRemakeLogEnemyGlow(float x0, float x1, float y, float h) {
    (void)x0; (void)x1; (void)y; (void)h;
}
float portRemakeLogListBegin(float sx, float sy, float* grid) {
    (void)sx; (void)sy; (void)grid;
    return 0.0f;
}
void portRemakeLogListHand(float x, float y, float* hx, float* hy) {
    *hx = x;
    *hy = y;
}
int portRemakeLogSheetDisp(float x, float y) {
    (void)x; (void)y;
    return 0;
}
int portRemakeLogStarsHand(float* hx, float* hy) {
    (void)hx; (void)hy;
    return 0;
}
int portRemakeLogStarsPlace(float sx, float sy, float* cx, float* cy, float* radius) {
    (void)sx; (void)sy; (void)cx; (void)cy; (void)radius;
    return 0;
}
int portRemakeLogEnemyRow(float cx, float cy, int i, float* row) {
    (void)cx; (void)cy; (void)i; (void)row;
    return 0;
}
int portRemakeLogEnemySort(float cx, float cy, float* x, float* y) {
    (void)cx; (void)cy; (void)x; (void)y;
    return 0;
}
void portRemakeLogListSheet(int kind, float sx, float sy, const char* title) {
    (void)kind; (void)sx; (void)sy; (void)title;
}
void portRemakeLogListBg(float c0x, float c0y) {
    (void)c0x; (void)c0y;
}
void portRemakeLogListCell(int kind, float x, float y, int parity, int known, int chosen) {
    (void)kind; (void)x; (void)y; (void)parity; (void)known; (void)chosen;
}
void portRemakeLogListPreview(int kind, float c0x, float c0y, float* ix, float* iy, float* isize, float* tx,
                              float* ty) {
    (void)kind;
    *ix = *tx = c0x;
    *iy = *ty = c0y;
    *isize = 0.0f;
}
