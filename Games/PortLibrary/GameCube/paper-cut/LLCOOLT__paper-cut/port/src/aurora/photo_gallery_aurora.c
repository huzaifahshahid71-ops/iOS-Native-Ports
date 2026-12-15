/* The Journal's Photos (port/include/port/photo.h): the player's pictures, newest first, in a book as the Tattle
 * log's, eight a spread; one shown large. The PNGs are read and made small on a thread of their own (a 4K
 * picture takes a while), the small ones kept while the game runs; the game's thread only draws what is ready.
 * Nothing of this is the game's: not its heap, not its state (the entry isn't there online or in a replay). */
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/photo.h"
#include "port/menu_tap.h"
#include "port/view.h" /* photo mode asked for from the book's first row (portPhotoRequest) */
#include "port/pause_settings.h"
#include "port/replay.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "icon_ids.h"
#include "manager/fontmgr.h"
#include "pmario_sound.h"
#include "win/win_main.h"
#include <SDL3/SDL_atomic.h>
#include <SDL3/SDL_filesystem.h>
#include <SDL3/SDL_mutex.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_thread.h>
#include <SDL3/SDL_time.h>
#include <SDL3/SDL_timer.h>
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PHOTOS 1024
/* The two-page book view (as the Start menu's Modes tab and Settings panels): the left page the pictures small,
 * three rows of three; the right page the chosen one, as big as the page, following the cursor, the mouse's hover
 * and a first tap. A, a click or a second tap goes into the right page (left and right there: the one before or
 * after, A: looked at closer, over the menu); B, or a click or tap on the left page, comes back. */
#define PER_PAGE 9
#define PER_ROW 3
#define THUMB_W 128
#define THUMB_H 96
#define FULL_MAX_W 1024
#define FULL_MAX_H 768
/* the large view's window: its narrowest, and the room for its line under the print */
#define LARGE_MIN_W 420.0f
/* (Large text and a phone's floor, port/include/port/text_scale.h: every line here grows; its box with it) */
#define GROW portUiPageGrow()
#define LARGE_LINE_H (26.0f * GROW)
/* the small pictures on the left page: from the book's left (three across) and top (three rows) */
#define CELL_W 52.0f
#define CELL_H 39.0f
static const float kCellX[PER_ROW] = {22.0f, 86.0f, 150.0f};
static const float kCellY[3] = {-34.0f, -104.0f, -174.0f};
/* the right page: the chosen picture fitted in this box (from the book's left and top), its line under it */
#define VIEW_X 250.0f
#define VIEW_Y (-30.0f)
#define VIEW_W 186.0f
#define VIEW_H 140.0f
/* the book's top left, from the Journal's (x, y): where the Tattle log's is */
#define BOOK_DX (-170.0f)
#define BOOK_DY 130.0f
/* its pages for the pointer */
#define PAGES_TOP (BOOK_DY + 8.0f)
#define PAGES_BOTTOM (BOOK_DY - 248.0f)
#define LEFT_X0 (BOOK_DX)
#define LEFT_X1 (BOOK_DX + 216.0f)
#define RIGHT_X0 (BOOK_DX + VIEW_X - 10.0f)
#define RIGHT_X1 (BOOK_DX + VIEW_X + VIEW_W + 10.0f)

/* each picture: its file, when it was taken, its small picture once read */
typedef struct Photo {
    char path[600];
    char when[40];
    SDL_Time time;
    SDL_AtomicInt state; /* 0 not read, 2 ready, 3 can't be read */
    u8* thumb;           /* GX RGBA8, THUMB_W x THUMB_H */
    GXTexObj obj;
    int objMade;
} Photo;

static Photo* sPhotos[MAX_PHOTOS];
static int sCount;
static int sScanned, sChanged;

/* the open book: the cursor (an index), the picture shown large or -1 */
static int sCursor, sLarge = -1, sOpen;
/* the book's first row, the Photo mode key (beside the book, over its label, where the Progress book's first tab
 * is): the cursor is on it (up from the pictures' top row, or with no pictures yet). A there starts photo mode as
 * its hotkey does: the menu closes and the game is held once Mario has the controls */
static int sOnKey;
/* the two-page view: the hand in the right page (1) or on the left page's pictures (0); the picture the right
 * page was last logged for (-1: log it again); the large picture last asked of the loader */
static int sSide, sLoggedAt = -1, sWantFor = -1;
#define KEY_X (-112.0f) /* from the book's left */
#define KEY_TOP (-2.0f) /* from its top */
#define KEY_W 106.0f
#define KEY_H 34.0f

/* the large picture: asked for (sWant, by the game's thread), read (by the loader) */
static SDL_Mutex* sLock;
static int sWant = -1;
static struct {
    int index;
    u8* pixels; /* GX RGBA8 */
    int w, h;   /* its size (a multiple of 4), and the picture's own within it */
    int pw, ph;
} sFull = {-1, NULL, 0, 0, 0, 0}, sShown = {-1, NULL, 0, 0, 0, 0};
static GXTexObj sShownObj;
/* the shown one's pixels replaced: freed a few frames later (the draws may still read them) */
static u8* sRetired[4];
static u32 sRetiredAt[4]; /* VIGetRetraceCount when retired */

static SDL_Thread* sLoader;
static SDL_AtomicInt sStop;
static SDL_AtomicInt sPage; /* the spread the loader reads first */

void portPhotoGalleryChanged(void) {
    sChanged = 1;
}

int portPhotoJournalEntry(void) {
    return !portReplayActive();
}

/* --- reading the pictures (the loader's thread) --- */

/* a box filter: the source's (x0, y0, cw, ch) (RGBA, pitch bytes a row) into w x h, as GX RGBA8 tiles at out
 * (out's own width ow); outside the picture (pw x ph) the paper's colour */
static void shrink(const u8* src, int pitch, int x0, int y0, int cw, int ch, u8* out, int ow, int oh, int pw,
                   int ph) {
    int x, y;
    for (y = 0; y < oh; y++) {
        for (x = 0; x < ow; x++) {
            u8* tile = out + ((y / 4) * (ow / 4) + x / 4) * 64;
            const int at = ((y & 3) * 4 + (x & 3)) * 2;
            u32 r = 0xF0, g = 0xEC, b = 0xE0;
            if (x < pw && y < ph) {
                /* (64-bit: a source thousands of pixels long times the output's overflows int) */
                const int sx0 = x0 + (int)((long long)x * cw / pw);
                const int sx1 = x0 + (int)(((long long)(x + 1) * cw + pw - 1) / pw);
                const int sy0 = y0 + (int)((long long)y * ch / ph);
                const int sy1 = y0 + (int)(((long long)(y + 1) * ch + ph - 1) / ph);
                int sx, sy;
                u32 n = 0;
                r = g = b = 0;
                for (sy = sy0; sy < sy1; sy++) {
                    const u8* row = src + (size_t)sy * pitch;
                    for (sx = sx0; sx < sx1; sx++) {
                        r += row[sx * 4];
                        g += row[sx * 4 + 1];
                        b += row[sx * 4 + 2];
                        n++;
                    }
                }
                if (n > 0) {
                    r /= n;
                    g /= n;
                    b /= n;
                }
            }
            tile[at] = 0xFF;
            tile[at + 1] = (u8)r;
            tile[32 + at] = (u8)g;
            tile[32 + at + 1] = (u8)b;
        }
    }
}

static SDL_Surface* readPng(const char* path) {
    SDL_Surface* raw = SDL_LoadPNG(path);
    SDL_Surface* rgba;
    if (raw == NULL) {
        return NULL;
    }
    rgba = SDL_ConvertSurface(raw, SDL_PIXELFORMAT_RGBA32);
    SDL_DestroySurface(raw);
    return rgba;
}

static void readThumb(Photo* p) {
    SDL_Surface* s = readPng(p->path);
    int cw, ch;
    if (s == NULL || s->w < 4 || s->h < 4) {
        SDL_DestroySurface(s);
        SDL_SetAtomicInt(&p->state, 3);
        return;
    }
    /* the middle 4:3 of it */
    cw = s->w;
    ch = s->h;
    if ((long long)cw * 3 > (long long)ch * 4) {
        cw = (int)((long long)ch * 4 / 3);
    } else {
        ch = (int)((long long)cw * 3 / 4);
    }
    p->thumb = (u8*)SDL_aligned_alloc(32, THUMB_W * THUMB_H * 4);
    if (p->thumb == NULL) {
        SDL_DestroySurface(s);
        SDL_SetAtomicInt(&p->state, 3);
        return;
    }
    shrink((const u8*)s->pixels, s->pitch, (s->w - cw) / 2, (s->h - ch) / 2, cw, ch, p->thumb, THUMB_W, THUMB_H,
           THUMB_W, THUMB_H);
    SDL_DestroySurface(s);
    SDL_SetAtomicInt(&p->state, 2);
}

static void readFull(int index) {
    SDL_Surface* s = readPng(sPhotos[index]->path);
    int pw, ph, w, h;
    u8* pixels;
    if (s == NULL || s->w < 4 || s->h < 4) {
        SDL_DestroySurface(s);
        SDL_LockMutex(sLock);
        if (sWant == index) {
            sWant = -2; /* can't be read: the small one stays */
        }
        SDL_UnlockMutex(sLock);
        return;
    }
    /* fitted in FULL_MAX_W x FULL_MAX_H (64-bit: a very tall PNG overflows int), never under 4 a side (a long
     * narrow picture would scale to 0) */
    {
        long long lw = s->w, lh = s->h;
        if (lw > FULL_MAX_W) {
            lh = lh * FULL_MAX_W / lw;
            lw = FULL_MAX_W;
        }
        if (lh > FULL_MAX_H) {
            lw = lw * FULL_MAX_H / lh;
            lh = FULL_MAX_H;
        }
        pw = lw < 4 ? 4 : (int)lw;
        ph = lh < 4 ? 4 : (int)lh;
    }
    w = (pw + 3) & ~3;
    h = (ph + 3) & ~3;
    pixels = (u8*)SDL_aligned_alloc(32, (size_t)w * h * 4);
    if (pixels == NULL) {
        /* out of memory: the small one stays (not read again and again) */
        SDL_DestroySurface(s);
        SDL_LockMutex(sLock);
        if (sWant == index) {
            sWant = -2;
        }
        SDL_UnlockMutex(sLock);
        return;
    }
    shrink((const u8*)s->pixels, s->pitch, 0, 0, s->w, s->h, pixels, w, h, pw, ph);
    SDL_DestroySurface(s);
    SDL_LockMutex(sLock);
    if (sFull.pixels != NULL) {
        SDL_aligned_free(sFull.pixels); /* (never shown) */
    }
    sFull.index = pixels != NULL ? index : -1;
    sFull.pixels = pixels;
    sFull.w = w;
    sFull.h = h;
    sFull.pw = pw;
    sFull.ph = ph;
    SDL_UnlockMutex(sLock);
}

/* one picture read (the large one asked for, or the next small one): 0 when there was none to read */
static int loaderStep(void) {
    int want, i, found = -1;
    const int page = SDL_GetAtomicInt(&sPage);
    SDL_LockMutex(sLock);
    want = sWant >= 0 && sFull.index != sWant && sShown.index != sWant ? sWant : -1;
    SDL_UnlockMutex(sLock);
    if (want >= 0) {
        readFull(want);
        return 1;
    }
    /* this spread's first, then the next and the one before, then the rest in order */
    for (i = 0; i < PER_PAGE * 3 + sCount && found < 0; i++) {
        const int at = i < PER_PAGE * 2 ? page * PER_PAGE + i
                       : i < PER_PAGE * 3 ? (page - 1) * PER_PAGE + (i - PER_PAGE * 2)
                                          : i - PER_PAGE * 3;
        if (at >= 0 && at < sCount && SDL_GetAtomicInt(&sPhotos[at]->state) == 0) {
            found = at;
        }
    }
    if (found >= 0) {
        readThumb(sPhotos[found]);
        return 1;
    }
    return 0;
}

static int SDLCALL loader(void* unused) {
    (void)unused;
    while (!SDL_GetAtomicInt(&sStop)) {
        if (!loaderStep()) {
            SDL_Delay(30);
        }
    }
    return 0;
}

static void stopLoader(void) {
    if (sLoader != NULL) {
        SDL_SetAtomicInt(&sStop, 1);
        SDL_WaitThread(sLoader, NULL);
        sLoader = NULL;
    }
}

/* --- the list --- */

static int newestFirst(const void* a, const void* b) {
    const Photo* pa = *(Photo* const*)a;
    const Photo* pb = *(Photo* const*)b;
    if (pa->time != pb->time) {
        return pa->time < pb->time ? 1 : -1;
    }
    return strcmp(pb->path, pa->path);
}

typedef struct Scan {
    const char* folder;
    Photo** found;
    int count;
} Scan;

static int endsPng(const char* name) {
    const size_t n = strlen(name);
    return n > 4 && SDL_strcasecmp(name + n - 4, ".png") == 0;
}

static SDL_EnumerationResult SDLCALL listed(void* data, const char* dirname, const char* fname) {
    Scan* scan = (Scan*)data;
    char path[600];
    SDL_PathInfo info;
    Photo* p = NULL;
    int i, slot = scan->count;
    (void)dirname;
    if (!endsPng(fname)) {
        return SDL_ENUM_CONTINUE;
    }
    snprintf(path, sizeof(path), "%s/%s", scan->folder, fname);
    if (!SDL_GetPathInfo(path, &info) || info.type != SDL_PATHTYPE_FILE) {
        return SDL_ENUM_CONTINUE;
    }
    if (scan->count >= MAX_PHOTOS) { /* full: in the oldest one's place, when newer (the newest are shown) */
        slot = 0;
        for (i = 1; i < scan->count; i++) {
            if (scan->found[i]->time < scan->found[slot]->time) {
                slot = i;
            }
        }
        if (scan->found[slot]->time >= info.modify_time) {
            return SDL_ENUM_CONTINUE;
        }
    }
    /* one already known keeps its small picture */
    for (i = 0; i < sCount; i++) {
        if (sPhotos[i] != NULL && strcmp(sPhotos[i]->path, path) == 0) {
            p = sPhotos[i];
            sPhotos[i] = NULL;
            break;
        }
    }
    if (p == NULL) {
        SDL_DateTime dt;
        p = (Photo*)SDL_calloc(1, sizeof(Photo));
        if (p == NULL) {
            return SDL_ENUM_CONTINUE;
        }
        snprintf(p->path, sizeof(p->path), "%s", path);
        p->time = info.modify_time;
        if (SDL_TimeToDateTime(info.modify_time, &dt, true)) {
            size_t at;
            portDateShownYmd(dt.year, dt.month, dt.day, p->when, sizeof(p->when)); /* (the language's order) */
            at = strlen(p->when);
            snprintf(p->when + at, sizeof(p->when) - at, "  %02d:%02d", dt.hour, dt.minute);
        }
    }
    if (slot < scan->count) {
        SDL_aligned_free(scan->found[slot]->thumb);
        SDL_free(scan->found[slot]);
    } else {
        scan->count++;
    }
    scan->found[slot] = p;
    return SDL_ENUM_CONTINUE;
}

static void retire(u8* pixels);

static void scan(void) {
    static Photo* found[MAX_PHOTOS];
    Scan s = {NULL, found, 0};
    const char* folders[2];
    int i, f;
    folders[0] = portPhotoFolder();
    folders[1] = portPhotoOldFolder();
    for (f = 0; f < 2; f++) {
        if (f == 1 && strcmp(folders[1], folders[0]) == 0) {
            break;
        }
        s.folder = folders[f];
        SDL_EnumerateDirectory(folders[f], listed, &s);
    }
    /* the ones gone: theirs freed */
    for (i = 0; i < sCount; i++) {
        if (sPhotos[i] != NULL) {
            SDL_aligned_free(sPhotos[i]->thumb);
            SDL_free(sPhotos[i]);
        }
    }
    qsort(found, (size_t)s.count, sizeof(found[0]), newestFirst);
    memcpy(sPhotos, found, sizeof(found[0]) * (size_t)s.count);
    sCount = s.count;
    sScanned = 1;
    sChanged = 0;
    /* the large pictures kept were by their old places in the list (re-sorted now): let go, so the large view
       never shows one picture under another's date (the loader is stopped; the draws long done) */
    SDL_LockMutex(sLock);
    if (sFull.pixels != NULL) {
        SDL_aligned_free(sFull.pixels);
    }
    sFull.pixels = NULL;
    sFull.index = -1;
    if (sShown.pixels != NULL) {
        retire(sShown.pixels); /* (all four taken: the oldest freed to make room) */
    }
    sShown.pixels = NULL;
    sShown.index = -1;
    SDL_UnlockMutex(sLock);
}

/* --- the book --- */

void portPhotoJournalOpen(WindowWork* wp) {
    (void)wp;
    if (sLock == NULL) {
        sLock = SDL_CreateMutex();
    }
    stopLoader();
    if (!sScanned || sChanged) {
        scan();
        /* the list's order changed: a large picture read or shown before is by another index now */
        sShown.index = -1;
        if (sFull.pixels != NULL) {
            SDL_aligned_free(sFull.pixels); /* (never shown; the loader is stopped) */
            sFull.pixels = NULL;
        }
        sFull.index = -1;
    }
    if (sCursor >= sCount) {
        sCursor = sCount > 0 ? sCount - 1 : 0;
    }
    sLarge = -1;
    sOnKey = sCount == 0; /* (no pictures yet: the key is all there is to choose) */
    sSide = 0;
    sLoggedAt = -1;
    SDL_LockMutex(sLock);
    sWant = -1;
    sWantFor = -1;
    SDL_UnlockMutex(sLock);
    SDL_SetAtomicInt(&sPage, sCursor / PER_PAGE);
    SDL_SetAtomicInt(&sStop, 0);
    sLoader = SDL_CreateThread(loader, "photo gallery", NULL);
    sOpen = 1;
}

void portPhotoJournalClose(void) {
    stopLoader();
    sLarge = -1;
    sSide = 0;
    sOpen = 0;
}

static void largeEntry(CameraId camera, void* param);
static PortUiOpen sLargeUi; /* the large one's window opening and closing as the game's, the print with it (port/ui_kit.h) */
static int sLargeAt = -1;   /* the large one last shown (closing: the print fades out with its window) */

/* the help box: "pc_menu_photo_page" with what it says in its tag, so a change is seen (winMsgEntry) */
static void help(WindowWork* wp) {
    static char sTag[64];
    snprintf(sTag, sizeof(sTag), "pc_menu_photo_page_%d_%d_%d_%d_%d", sCount, sCursor, sLarge >= 0,
             sOnKey ? 1 + portPhotoAvailable() : 0, sSide);
    winMsgEntry(wp, 0, sTag, NULL);
}

/* the picture read large for the right page (and the large view): asked of the loader once */
static void wantFull(int index) {
    if (index == sWantFor) {
        return;
    }
    sWantFor = index;
    SDL_LockMutex(sLock);
    sWant = index;
    SDL_UnlockMutex(sLock);
}

static void moveTo(int to) {
    if (to < 0 || to >= sCount || to == sCursor) {
        return;
    }
    sCursor = to;
    SDL_SetAtomicInt(&sPage, sCursor / PER_PAGE);
    psndSFXOn(SFX_NAME_WORD(0x20035));
}

static void showLarge(int index) {
    sLarge = index;
    wantFull(index);
}

/* the left page's picture under the pointer (this spread's), or -1 */
static int cellAt(f32 gx, f32 gy) {
    const int page = sCursor / PER_PAGE;
    int i;
    for (i = 0; i < PER_PAGE && page * PER_PAGE + i < sCount; i++) {
        const f32 px = BOOK_DX + kCellX[i % PER_ROW], py = BOOK_DY + kCellY[i / PER_ROW];
        if (gx >= px - 6.0f && gx <= px + CELL_W + 6.0f && gy <= py + 8.0f && gy > py - CELL_H - 8.0f) {
            return page * PER_PAGE + i;
        }
    }
    return -1;
}

static int onLeft(f32 gx, f32 gy) {
    return gx > LEFT_X0 && gx < LEFT_X1 && gy <= PAGES_TOP && gy > PAGES_BOTTOM;
}

static int onRight(f32 gx, f32 gy) {
    return gx >= RIGHT_X0 && gx < RIGHT_X1 && gy <= PAGES_TOP && gy > PAGES_BOTTOM;
}

/* back to the left page's pictures: how 0 the pad's B, 1 the pointer on the left page */
static void backToList(int how) {
    sSide = 0;
    psndSFXOn(SFX_NAME_WORD(0x20013));
    printf("[book] back to the list by %s\n",
           how == 0 ? "pad" : portMenuPointMouse() ? "a click on the left page" : "a tap on the left page");
    fflush(stdout);
}

int portPhotoJournalMain(WindowWork* wp) {
    const int pages = (sCount + PER_PAGE - 1) / PER_PAGE;
    const int page = sCursor / PER_PAGE, at = sCursor % PER_PAGE;
    int press = 0, pt;
    f32 gx = 0.0f, gy = 0.0f;
    if (!sOpen) {
        portPhotoJournalOpen(wp); /* (a save state loaded in here) */
    }
    if (sLoader == NULL) {
        loaderStep(); /* no threads (the browser): a picture a frame, here */
    }
    if (wp->buttonTrg & PAD_BUTTON_START) {
        portPhotoJournalClose();
        return -2;
    }
    if (sLarge >= 0) {
        if (wp->buttonTrg & (PAD_BUTTON_B | PAD_BUTTON_A)) {
            psndSFXOn(SFX_NAME_WORD(0x20013));
            sLarge = -1; /* (back to the right page) */
        } else if ((wp->dirRep & DEMO_STICK_LEFT) || (wp->buttonRep & PAD_TRIGGER_L)) {
            if (sLarge > 0) {
                moveTo(sLarge - 1);
                showLarge(sCursor);
            } else {
                portUiSfx(PORT_UI_SFX_CANT); /* (the first one) */
            }
        } else if ((wp->dirRep & DEMO_STICK_RIGHT) || (wp->buttonRep & PAD_TRIGGER_R)) {
            if (sLarge + 1 < sCount) {
                moveTo(sLarge + 1);
                showLarge(sCursor);
            } else {
                portUiSfx(PORT_UI_SFX_CANT); /* (the last one) */
            }
        }
        wp->helpTgtX = -50.0f;
        wp->helpTgtY = -150.0f;
        help(wp);
        dispEntry(CAMERA_2D, 0.0f, 0, largeEntry, NULL); /* over the menu and its help box */
        return 0;
    }
    if (sLargeUi.live || sLargeUi.closing) {
        dispEntry(CAMERA_2D, 0.0f, 0, largeEntry, NULL); /* (closing: the print fades out with its window) */
    }
    pt = portMenuPoint(&gx, &gy);
    if (pt == 1 && gx > portUiBookArrowsX(BOOK_DX, BOOK_DY) - 15.0f && gy <= PAGES_TOP && gy > PAGES_BOTTOM) {
        wp->buttonRep |= gy > BOOK_DY - 120.0f ? PAD_TRIGGER_L : PAD_TRIGGER_R; /* (the page arrows: L and R) */
        pt = 0;
    }
    {
        /* the Photo mode key: a click or tap on it chooses it at once */
        if (pt == 1 && gx >= BOOK_DX + KEY_X - 16.0f && gx <= BOOK_DX + KEY_X + KEY_W + 6.0f &&
            gy <= BOOK_DY + KEY_TOP + 12.0f && gy > BOOK_DY + KEY_TOP - KEY_H - 4.0f) {
            portMenuTapTake();
            sOnKey = 1;
            sSide = 0;
            press = 1;
            pt = 0;
        }
    }
    if (wp->buttonTrg & PAD_BUTTON_B) {
        if (sSide) {
            backToList(0);
            help(wp);
            return 0;
        }
        psndSFXOn(SFX_NAME_WORD(0x20013));
        portPhotoJournalClose();
        return -1;
    }
    if (sSide) {
        /* the hand in the right page: the one before or after, a closer look; the left page comes back */
        if (sCount == 0) {
            sSide = 0;
        } else if (pt == 1 && onLeft(gx, gy)) {
            const int c = cellAt(gx, gy);
            backToList(1);
            if (c >= 0) {
                moveTo(c); /* (onto the picture it touched) */
            }
        } else if ((pt == 1 && onRight(gx, gy)) || (wp->buttonTrg & PAD_BUTTON_A)) {
            psndSFXOn(SFX_NAME_WORD(0x20012));
            showLarge(sCursor);
            printf("[s3] journal: photos: looked at closer\n");
            fflush(stdout);
        } else if ((wp->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_UP)) || (wp->buttonRep & PAD_TRIGGER_L)) {
            if (sCursor > 0) {
                moveTo(sCursor - 1);
            } else {
                portUiSfx(PORT_UI_SFX_CANT);
            }
        } else if ((wp->dirRep & (DEMO_STICK_RIGHT | DEMO_STICK_DOWN)) || (wp->buttonRep & PAD_TRIGGER_R)) {
            if (sCursor + 1 < sCount) {
                moveTo(sCursor + 1);
            } else {
                portUiSfx(PORT_UI_SFX_CANT);
            }
        }
        if (sCount > 0) {
            wantFull(sCursor);
        }
        if (sSide) {
            wp->helpTgtX = BOOK_DX + VIEW_X - 14.0f;
            wp->helpTgtY = BOOK_DY + VIEW_Y - VIEW_H / 2.0f + 8.0f;
            help(wp);
            return 0;
        }
    }
    /* the pointer on the left page's pictures: a hover or a first tap shows one on the right page, a click or a
       second tap on the shown one goes in; a click or tap on the right page goes in */
    if (sCount > 0 && (pt == 1 || pt == 2) && onLeft(gx, gy)) {
        const int c = cellAt(gx, gy);
        if (c >= 0) {
            if (pt == 1 && c == sCursor && !sOnKey) {
                press = 1;
            }
            if (sOnKey) {
                sOnKey = 0;
                psndSFXOn(SFX_NAME_WORD(0x20005));
            }
            moveTo(c);
        }
    } else if (sCount > 0 && pt == 1 && onRight(gx, gy)) {
        sOnKey = 0;
        press = 1;
    }
    if (sOnKey) {
        if (press || (wp->buttonTrg & PAD_BUTTON_A)) {
            if (portPhotoAvailable()) {
                psndSFXOn(SFX_NAME_WORD(0x20012));
                portPhotoRequest();
                printf("[s3] journal: photos: Photo mode asked\n");
                fflush(stdout);
                portPhotoJournalClose();
                return -2; /* (the menu closes; photo mode once the field has the controls) */
            }
            portUiSfx(PORT_UI_SFX_CANT);
            printf("[s3] journal: photos: Photo mode not available\n");
            fflush(stdout);
        } else if (sCount > 0 && (wp->dirRep & (DEMO_STICK_DOWN | DEMO_STICK_RIGHT))) {
            sOnKey = 0; /* (back to the pictures) */
            psndSFXOn(SFX_NAME_WORD(0x20005));
        }
        wp->helpTgtX = BOOK_DX + KEY_X - 14.0f;
        wp->helpTgtY = BOOK_DY + KEY_TOP - KEY_H / 2.0f + 8.0f;
        help(wp);
        return 0;
    }
    if (sCount > 0 && !press) {
        if ((wp->dirRep & DEMO_STICK_UP) && at < PER_ROW) {
            sOnKey = 1; /* (up from the top row: the Photo mode key) */
            psndSFXOn(SFX_NAME_WORD(0x20005));
            printf("[s3] journal: photos: the Photo mode row chosen\n");
            fflush(stdout);
        } else if (wp->buttonTrg & PAD_BUTTON_A) {
            press = 1;
        } else if (wp->buttonRep & PAD_TRIGGER_L) {
            if (page > 0) {
                moveTo((page - 1) * PER_PAGE);
            }
        } else if (wp->buttonRep & PAD_TRIGGER_R) {
            if (page + 1 < pages) {
                moveTo((page + 1) * PER_PAGE);
            }
        } else if (wp->dirRep & DEMO_STICK_RIGHT) {
            if (at % PER_ROW < PER_ROW - 1 && sCursor + 1 < sCount) {
                moveTo(sCursor + 1);
            } else if (page + 1 < pages) {
                /* past the page's right edge: the next page, the same row (or the last picture) */
                const int to = (page + 1) * PER_PAGE + (at / PER_ROW) * PER_ROW;
                moveTo(to < sCount ? to : sCount - 1);
            }
        } else if (wp->dirRep & DEMO_STICK_LEFT) {
            if (at % PER_ROW > 0) {
                moveTo(sCursor - 1);
            } else if (page > 0) {
                moveTo((page - 1) * PER_PAGE + (at / PER_ROW) * PER_ROW + PER_ROW - 1);
            }
        } else if (wp->dirRep & DEMO_STICK_DOWN) {
            if (sCursor + PER_ROW < sCount && at + PER_ROW < PER_PAGE) {
                moveTo(sCursor + PER_ROW);
            } else if (at + PER_ROW < PER_PAGE && page * PER_PAGE + (at / PER_ROW + 1) * PER_ROW < sCount) {
                moveTo(sCount - 1); /* the lower row shorter */
            }
        } else if (wp->dirRep & DEMO_STICK_UP) {
            moveTo(sCursor - PER_ROW);
        }
    }
    if (sCount > 0) {
        wantFull(sCursor); /* (the right page shows it as big as the page) */
        if (sCursor != sLoggedAt) {
            sLoggedAt = sCursor;
            printf("[book] right page: Photos/%d (0 rows)\n", sCursor + 1);
            fflush(stdout);
        }
        if (press) {
            sSide = 1;
            psndSFXOn(SFX_NAME_WORD(0x20012));
            printf("[book] entered Photos/%d\n", sCursor + 1);
            fflush(stdout);
            wp->helpTgtX = BOOK_DX + VIEW_X - 14.0f;
            wp->helpTgtY = BOOK_DY + VIEW_Y - VIEW_H / 2.0f + 8.0f;
            help(wp);
            return 0;
        }
    }
    {
        const int a = sCursor % PER_PAGE;
        wp->helpTgtX = BOOK_DX + kCellX[a % PER_ROW] - 12.0f;
        wp->helpTgtY = BOOK_DY + kCellY[a / PER_ROW] - CELL_H / 2.0f + 8.0f;
    }
    help(wp);
    return 0;
}

/* --- drawing --- */

static void quadState(int textured, GXColor c) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTevStages(1);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    if (textured) {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetNumTexGens(1);
        GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    } else {
        GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
        GXSetNumTexGens(0);
    }
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    if (textured) {
        GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
        GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    }
}

/* a rectangle from its top left (y up), plain */
static void rect(f32 x, f32 y, f32 w, f32 h, GXColor c) {
    quadState(0, c);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXPosition3f32(x + w, y, 0.0f);
}

/* the same with a picture on it, its (s, t) to (s1, t1) */
static void picture(GXTexObj* obj, f32 x, f32 y, f32 w, f32 h, f32 s1, f32 t1, GXColor c) {
    quadState(1, c);
    GXLoadTexObj(obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, t1);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(s1, t1);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(s1, 0.0f);
}

static void textAt(f32 x, f32 y, f32 scale, f32 room, GXColor c, const char* text) {
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 sx = full * scale > room ? room / full : scale;
    winFontInit();
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, portTextFitHeight(sx, scale), portTextFitHeight(sx, scale)}, c, "%s", text);
}

static void centredText(f32 cx, f32 y, f32 scale, f32 room, GXColor c, const char* text) {
    scale *= GROW;
    const f32 full = (f32)FontGetMessageWidth(text);
    const f32 sx = full * scale > room ? room / full : scale;
    textAt(cx - full * sx / 2.0f, y, scale, room, c, text);
}

/* the pixels the shown large picture replaced, freed once no draw can read them */
static int retireRoom(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (sRetired[i] == NULL) {
            return 1;
        }
    }
    return 0;
}

/* The ages are the game's frames (retraces) since each was retired, so they count on while the book is closed.
 * The large view retires only when retireRoom (never freed early, the new picture waits a frame or two
 * instead); a rescan at the book's opening (scan) can find all four taken, and then the oldest goes, which
 * has had at least the frames since the book closed (no draw of the book in between), never dropped unfreed. */
static void retire(u8* pixels) {
    const u32 now = VIGetRetraceCount();
    int i, oldest = 0;
    for (i = 0; i < 4; i++) {
        if (sRetired[i] == NULL) {
            sRetired[i] = pixels;
            sRetiredAt[i] = now;
            return;
        }
        if (now - sRetiredAt[i] > now - sRetiredAt[oldest]) {
            oldest = i;
        }
    }
    SDL_aligned_free(sRetired[oldest]);
    sRetired[oldest] = pixels;
    sRetiredAt[oldest] = now;
}

static void retireTick(void) {
    const u32 now = VIGetRetraceCount();
    int i;
    for (i = 0; i < 4; i++) {
        if (sRetired[i] != NULL && now - sRetiredAt[i] > 8) {
            SDL_aligned_free(sRetired[i]);
            sRetired[i] = NULL;
        }
    }
}

/* the read one, once it is here: shown from now on (the right page's and the large view's) */
static void takeFull(void) {
    SDL_LockMutex(sLock);
    if (sFull.index >= 0 && sFull.pixels != NULL && (sShown.pixels == NULL || retireRoom())) {
        if (sShown.pixels != NULL) {
            retire(sShown.pixels);
        }
        sShown.index = sFull.index;
        sShown.pixels = sFull.pixels;
        sShown.w = sFull.w;
        sShown.h = sFull.h;
        sShown.pw = sFull.pw;
        sShown.ph = sFull.ph;
        sFull.index = -1;
        sFull.pixels = NULL;
        GXInitTexObj(&sShownObj, sShown.pixels, (u16)sShown.w, (u16)sShown.h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                     GX_FALSE);
        GXInitTexObjLOD(&sShownObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    }
    SDL_UnlockMutex(sLock);
}

static void largeDisp(f32 cx, f32 cy, int shown) {
    GXColor white, ink;
    const f32 maxW = 560.0f, maxH = 330.0f;
    Photo* p = sPhotos[sLargeAt];
    f32 w, h, x, y, winW;
    u8 a;
    takeFull();
    if (sShown.index == sLargeAt && sShown.pixels != NULL) {
        const f32 aspect = (f32)sShown.pw / (f32)sShown.ph;
        w = maxW;
        h = w / aspect;
        if (h > maxH) {
            h = maxH;
            w = h * aspect;
        }
    } else {
        w = maxH * 4.0f / 3.0f; /* the small one meanwhile (or room for it) */
        h = maxH;
    }
    /* the window: the print and, under it, its line in the game's ink, never narrower than that line wants
     * (a tall phone shot or a strip stands in the middle of a card, not in a sliver of a window) */
    winW = w + 28.0f < LARGE_MIN_W ? LARGE_MIN_W : w + 28.0f;
    cy += LARGE_LINE_H / 2.0f;
    x = cx - w / 2.0f;
    y = cy + h / 2.0f;
    /* the print in the game's white window, opening as its windows do, the menu dimmed behind it */
    sLargeUi.sound = 1;
    a = (u8)(255.0f * portUiDialogFade(&sLargeUi, shown, cx - winW / 2.0f, y + 14.0f, winW, h + 28.0f + LARGE_LINE_H,
                                       0xD0));
    if (a == 0) {
        return;
    }
    white = (GXColor){0xFF, 0xFF, 0xFF, a}; /* (the print and its line fade in and out with the window) */
    ink = (GXColor){0x00, 0x00, 0x00, a};
    if (sShown.index == sLargeAt && sShown.pixels != NULL) {
        picture(&sShownObj, x, y, w, h, (f32)sShown.pw / sShown.w, (f32)sShown.ph / sShown.h, white);
    } else if (SDL_GetAtomicInt(&p->state) == 2 && p->objMade) {
        picture(&p->obj, x, y, w, h, 1.0f, 1.0f, white);
    }
    /* when, and how to go on, under it */
    {
        char line[200];
        snprintf(line, sizeof(line), "%s   %d/%d   %s", p->when, sLargeAt + 1, sCount,
                 portTrGame("Left, right: the one before or after"));
        centredText(cx, cy - h / 2.0f - 8.0f, 0.7f, winW - 32.0f, ink, line);
    }
}

static void largeEntry(CameraId camera, void* param) {
    const int shown = sOpen && sLarge >= 0 && sLarge < sCount;
    (void)camera;
    (void)param;
    if (shown) {
        sLargeAt = sLarge;
    }
    if (sOpen && sLargeAt >= 0 && sLargeAt < sCount) {
        largeDisp(0.0f, 14.0f, shown); /* (shown or closing) */
    }
}

/* the right page: the chosen picture as big as the page (the large read once it is here, the small one meanwhile),
 * its frame red with the hand in there; when it was taken and which it is, under it */
static void viewDisp(f32 bx, f32 by) {
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const GXColor black = {0x00, 0x00, 0x00, 0xFF};
    Photo* p = sPhotos[sCursor];
    const int full = sShown.index == sCursor && sShown.pixels != NULL;
    const f32 vx = bx + VIEW_X, vy = by + VIEW_Y;
    f32 w = VIEW_W, h = VIEW_H, x, y;
    char line[96];
    if (full) {
        const f32 aspect = (f32)sShown.pw / (f32)sShown.ph;
        h = w / aspect;
        if (h > VIEW_H) {
            h = VIEW_H;
            w = h * aspect;
        }
    }
    x = vx + (VIEW_W - w) / 2.0f;
    y = vy - (VIEW_H - h) / 2.0f;
    if (sSide) {
        rect(x - 7.0f, y + 7.0f, w + 14.0f, h + 14.0f, (GXColor){0xE8, 0x50, 0x40, 0xFF});
    }
    rect(x - 3.0f, y + 3.0f, w + 6.0f, h + 6.0f, (GXColor){0xFF, 0xFE, 0xF8, 0xFF});
    if (full) {
        picture(&sShownObj, x, y, w, h, (f32)sShown.pw / sShown.w, (f32)sShown.ph / sShown.h, white);
    } else if (SDL_GetAtomicInt(&p->state) == 2 && p->objMade) {
        picture(&p->obj, x, y, w, h, 1.0f, 1.0f, white);
    } else {
        rect(x, y, w, h, (GXColor){0xD8, 0xD0, 0xC0, 0xFF});
    }
    snprintf(line, sizeof(line), "%s   %d/%d", p->when, sCursor + 1, sCount);
    centredText(vx + VIEW_W / 2.0f, vy - VIEW_H - 14.0f, 0.6f, VIEW_W, black, line);
}

void portPhotoJournalDisp(WindowWork* wp, float x, float y) {
    const GXColor black = {0x00, 0x00, 0x00, 0xFF};
    const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 bx = x + BOOK_DX, by = y + BOOK_DY;
    const int pages = (sCount + PER_PAGE - 1) / PER_PAGE;
    const int page = sCursor / PER_PAGE;
    char buf[64];
    int i;
    retireTick();
    takeFull();
    winBookGX(wp, 1, bx, by);
    /* the count, in the box beside the book as the Tattle log's */
    winKirinukiGX(wp, 0, bx - 110.0f, by - 160.0f, 100.0f, 50.0f * GROW);
    centredText(bx - 60.0f, by - 166.0f, 0.75f, 84.0f, black, portTrGame("Photos"));
    snprintf(buf, sizeof(buf), "%d/%d", sCount > 0 ? sCursor + 1 : 0, sCount);
    centredText(bx - 60.0f, by - 166.0f - 18.0f * GROW, 0.75f, 84.0f, black, buf);
    {
        /* the first row: the Photo mode key, grey where photo mode can't start (online, a replay) */
        const int can = portPhotoAvailable();
        const f32 kx = bx + KEY_X - (sOnKey ? 6.0f : 0.0f), top = by + KEY_TOP;
        portUiKey(kx, top, KEY_W, KEY_H, sOnKey, 0xFF);
        /* (chosen: its name clear of the hand, which stands over the key's left end at the picture's edge) */
        portUiText(kx + KEY_W / 2.0f + (sOnKey ? 7.0f : 0.0f), top - 9.0f, 0.55f,
                   !can ? PORT_UI_GREY : sOnKey ? 0x201810FFu : PORT_UI_HEAD, PORT_UI_CENTRE | PORT_UI_SQUEEZE,
                   sOnKey ? KEY_W - 26.0f : KEY_W - 12.0f, portTrGame("Photo mode"));
    }
    if (sCount == 0) {
        centredText(bx + 116.0f, by - 80.0f, 0.75f, 190.0f, black, portTrGame("No pictures yet."));
        centredText(bx + 332.0f, by - 80.0f, 0.75f, 190.0f, black, portTrGame("Photo mode takes them."));
        return;
    }
    for (i = 0; i < PER_PAGE; i++) {
        const int at = page * PER_PAGE + i;
        Photo* p;
        f32 px, py;
        const f32 tw = CELL_W, th = CELL_H;
        if (at >= sCount) {
            break;
        }
        p = sPhotos[at];
        px = bx + kCellX[i % PER_ROW];
        py = by + kCellY[i / PER_ROW];
        if (SDL_GetAtomicInt(&p->state) == 2 && !p->objMade) {
            GXInitTexObj(&p->obj, p->thumb, THUMB_W, THUMB_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&p->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            p->objMade = 1;
        }
        if (at == sCursor && !sOnKey) {
            /* the chosen picture joined to the right page that shows it, as every book's list is (the two-page
               view's "folder tab": pause_settings_aurora.c pageDisp, the same paint): its frame in the amber, a
               strip from it over the spine into a soft tint behind the right page; the frame dimmer and the tint
               a little stronger while the hand is in the right page */
            const unsigned paint = 0xF0B84C00u;
            portUiFlat(bx + VIEW_X - 8.0f, by + 4.0f, VIEW_W + 16.0f, 236.0f, paint | (sSide ? 0x58u : 0x34u), 10.0f);
            portUiFlat(px + tw, py - th / 2.0f + 8.0f, bx + VIEW_X - 4.0f - (px + tw), 16.0f,
                       paint | (sSide ? 0x80u : 0xE6u), 6.0f);
            rect(px - 7.0f, py + 7.0f, tw + 14.0f, th + 14.0f,
                 sSide ? (GXColor){0xE6, 0xCC, 0x96, 0xFF} : (GXColor){0xF0, 0xB8, 0x4C, 0xFF});
        }
        rect(px - 3.0f, py + 3.0f, tw + 6.0f, th + 6.0f, (GXColor){0xFF, 0xFE, 0xF8, 0xFF});
        if (p->objMade) {
            picture(&p->obj, px, py, tw, th, 1.0f, 1.0f, white);
        } else {
            rect(px, py, tw, th, SDL_GetAtomicInt(&p->state) == 3 ? (GXColor){0x90, 0x88, 0x80, 0xFF}
                                                                   : (GXColor){0xD8, 0xD0, 0xC0, 0xFF});
        }
    }
    viewDisp(bx, by);
    /* the page arrows and L and R, as the Tattle log's */
    if (page > 0) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), 18.0f + by, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){portUiBookArrowsX(bx, by), by, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (page < pages - 1) {
        winTexInit(*wp->res->data);
        winTexSet(0x17, (Vec){portUiBookArrowsX(bx, by), (by - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){portUiBookArrowsX(bx, by), by - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
}

/* --- the help box --- */

const char* portPhotoJournalMsg(const char* tag) {
    static char sHelp[320];
    char text[320];
    if (strncmp(tag, "pc_menu_photo", 13) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_photo") == 0) {
        static char sEntry[320];
        portPauseWrap(portTrGame("The pictures taken in photo mode, and screenshots."), sEntry, sizeof(sEntry));
        return sEntry;
    }
    /* "pc_menu_photo_page": the Photo mode key, the picture under the cursor, or how to take one */
    if (sOnKey && sLarge < 0) {
        snprintf(text, sizeof(text), "%s",
                 portTrGame(portPhotoAvailable() ? "Closes the menu and holds the game: the sticks move the camera, "
                                                   "{OK:Return} takes a picture, {NORTH:H} hides the HUD, "
                                                   "{BACK:Escape} goes back."
                                                 : "Photo mode: only in the field or a battle."));
    } else if (sCount == 0) {
        snprintf(text, sizeof(text), "%s", portTrGame("Photo mode: {PHOTO}."));
    } else if (sLarge >= 0) {
        return ""; /* (the large one says it under itself, over the help box) */
    } else if (sSide) {
        char look[96];
        snprintf(look, sizeof(look), "%s", portTrGame("{A}: look closer."));
        snprintf(text, sizeof(text), "%s %s %s", sPhotos[sCursor]->when, look,
                 portTrGame("Left, right: the one before or after"));
    } else {
        snprintf(text, sizeof(text), "%s %s", sPhotos[sCursor]->when, portTrGame("{A}: look closer."));
    }
    portPauseWrap(text, sHelp, sizeof(sHelp));
    return sHelp;
}
