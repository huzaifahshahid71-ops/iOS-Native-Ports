// Pause menu: the journal window (map, crystal stars, badge and recipe logs, tattle log).
#ifdef TARGET_PC
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/companion_section.h"
#include "port/ui_kit.h" /* portUiBookArrowsX: the page arrows off the touch controls */
#define WIN_LOG_ARROWS_X(x, y) portUiBookArrowsX(x, y)
#else
#define WIN_LOG_ARROWS_X(x, y) 440.0f + x
#endif
#include "port_hook.h"
#include "win/win_main.h"
#include "driver/animdrv.h"
#include "driver/effdrv.h"
#include "driver/swdrv.h"
#include "manager/filemgr.h"
#include "memory.h"
#include <string.h>
#include "battle/battle_monosiri.h"
#include "driver/dispdrv.h"
#include "mario/mariost.h"
#include "icon_ids.h"
#include "sdk/texPalette.h"
#include "mario/mario_pouch.h"
#include "data/item_data.h"
#include "manager/evtmgr_cmd.h"
#include <dolphin/gx.h>
#include "win/win_root.h"
#include "eff/eff_starstone.h"
#ifdef PORT_MODS
#include "port/hooks/src_window_win_log.h"
#endif
#ifdef TTYD_BACKEND_AURORA
#include "port/menu_buttons.h" /* Paper Cut's pages' confirm and back */
#include "port/photo.h" /* the Journal's Photos */
#include "port/stats.h" /* and its Stats */
#include "port/rando_tracker.h" /* and the randomizer's Tracker */
#include "port/pm64_media.h" /* and the Paper Mario 64 Tattle Log */
#include "port/tattle_view.h" /* the Tattle log's model viewer */
#include "port/settings.h" /* portDrawsWaitBegin: the card's picture drawn whole */
#include "port/guard_notes.h" /* and its Guard notes beside the card */
#include "port/remake_icons.h" /* the Switch remake's Tattle pictures */
#include "port/button_markup.h" /* its hint's button pictures sized with its letters */
#include "port/pm64_enemy.h" /* the Tattle card's picture of a Paper Mario 64 enemy or boss */
#include "port/spm_bosses.h" /* and a Super Paper Mario boss's name alone on it */
#include "port/spm_foes.h" /* and a Super Paper Mario enemy's picture and name */
#include "port/ss_bosses.h" /* and a Sticker Star boss's */
#include "port/warp_map.h" /* fast travel from the map (port/include/port/fast_travel.h) */
#include "port/fast_travel.h"
#include "port/niceties.h" /* Music on the map, Warp home */
#include "port/journal_quests.h" /* the map's pins and the Quests entry */
#include "port/b2_adventure.h" /* the weekly treasure map's X */
#include "port/cards_journey.h" /* and the Card players entry */
#include "port/story_recap.h" /* the Recap entry ("Previously on...") */
#include "port/scrapbook.h" /* and the Scrapbook */
#include "port/progress_hub.h" /* and the Progress book in its place (a Lab) */
#include "port/journal_notes.h" /* the Notes book, and the Tattle Log's other logs (the eight books of 0.6.0) */
#include "port/remake_shop.h" /* remake menus: the front page as the remake's MainMenu_Log */
#include "port/tr.h"
#endif
#ifdef TARGET_PC
#include "port/menu_tap.h" /* the mouse and touch on the list and the map */
#include "port/bedecode.h"
/* Play as Luigi: the journal map's walking figure is drawn through Luigi's stand-in (port/include/port/luigi.h) */
#include "port/luigi.h"
#define animPoseDrawMtx portLuigiDrawMtx
#define animPoseRelease portLuigiRelease
#endif
#include "mario/mario.h"
#include "win/win_log.h"
#include "pmario_sound.h"
#include "system.h"
#include "driver/msgdrv.h"
#include "manager/fontmgr.h"
#include "libc_decls.h"
#include "version.h"
#include "evt/evt_story.h"
#include <dolphin/pad.h>
#include <demo/DEMOPad.h>

#ifdef TARGET_PC
/* The Journal's entries a row apart: the game's 45 for up to six; Paper Cut's own entries (Photos, Records, the
 * Tracker, Paper Mario) can make more, closer together then so the first stays clear of the tabs */
#define LOG_ROW(count) ((count) > 6 ? 270.0f / (f32)(count) : 45.0f)
/* (more than six: the list a little higher, as clear of the page's foot as of its tabs) */
#define LOG_LIFT(count) ((count) > 6 ? 5.0f : 0.0f)
/* the chosen entry stands this far up (the game's 8); closer rows, less, or it lay over the one above it */
#define LOG_SEL_LIFT(count) ((count) > 6 ? 2.0f : 8.0f)
#else
#define LOG_SEL_LIFT(count) 8.0f
#define LOG_ROW(count) 45.0f
#define LOG_LIFT(count) 0.0f
#endif
#ifdef TARGET_PC
/* the map follows the selected place only while nothing is pointed this frame (portMenuPoint) */
#define LOG_AND_NOT_POINTED(p) && (p) == 0
#else
#define LOG_AND_NOT_POINTED(p)
#endif

typedef struct TubuDt {
    s16 x;
    s16 y;
    u8 big;
    u8 type;
    u16 id;
    const char* map;
} TubuDt;

static void capture(CameraId camera, void* param);
static void monosiri_disp(CameraId camera, void* param);
#ifdef TARGET_PC
void portStartMenuFitBegin(void); /* win_root.c */
void portStartMenuFitEnd(void);
void portStartMenuFitScissor(float* x, float* y, float* w, float* h);
/* a scissor in the Start menu's pages: fitted with them while the menu is fitted over its help box */
static void logScissor(float x, float y, float w, float h) {
    portStartMenuFitScissor(&x, &y, &w, &h);
    /* a scissor left of the screen (the panel off to one side) cut at the edge, not wrapped to 0 with its whole
     * width: the map's art then showed left of its frame */
    if (x < 0.0f) {
        w += x;
        x = 0.0f;
    }
    if (y < 0.0f) {
        h += y;
        y = 0.0f;
    }
    w = w < 0.0f ? 0.0f : w;
    h = h < 0.0f ? 0.0f : h;
    GXSetScissor((u32)x, (u32)y, (u32)(w + 0.5f), (u32)(h + 0.5f));
}
#endif

#if VERSION <= VERSION_DEMO_JP
// Unreferenced; the early demos carry a copy at the start of this TU's .data (the September US demo one in
// mariost.c).
static f32 unusedSignTbl[16] = {-1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f, -1.0f, 1.0f, -1.0f, 1.0f, 1.0f, -1.0f, 1.0f, -1.0f};

/**
 * Demo position of stone_tbl: the seven Crystal Stars in chapter order for the Journal's Crystal Stars page.
 */
s32 stone_tbl[] = {ITEM_DIAMOND_STAR, ITEM_EMERALD_STAR, ITEM_GOLD_STAR, ITEM_RUBY_STAR, ITEM_SAPPHIRE_STAR, ITEM_GARNET_STAR, ITEM_CRYSTAL_STAR};

/**
 * Adds a Journal entry button (0 map, 1 Crystal Stars, 2 badge log, 3 recipe log,
 * 4 Tattle log) with its help text, and re-spaces all buttons 45 units apart around the centre.
 */
static inline void winLogAddMenu(WindowWork* w, s32 id) {
    static const char* msg_help[] = {
        "msg_menu_kiroku_map",
        "msg_menu_kiroku_stone",
        "msg_menu_kiroku_badge",
        "msg_menu_kiroku_ryori",
        "msg_menu_kiroku_mono",
#ifdef TTYD_BACKEND_AURORA
        "pc_menu_photo", /* Paper Cut's Photos (port/include/port/photo.h) */
        "pc_menu_stats", /* and its Stats (port/include/port/stats.h) */
        "pc_menu_tracker", /* and the randomizer's Tracker (port/include/port/rando_tracker.h) */
        "pc_menu_pm64", /* and the Paper Mario 64 Tattle Log (port/include/port/pm64_media.h) */
        "pc_menu_quests", /* and the Quests (port/include/port/journal_quests.h) */
        "pc_menu_recap", /* and the Recap (port/include/port/story_recap.h) */
        "pc_menu_scrapbook", /* and the Scrapbook (port/include/port/scrapbook.h) */
        "pc_menu_cardplayers", /* and the Tattle card players (port/include/port/cards_journey.h) */
        "pc_menu_notes", /* and the Notes book (port/include/port/journal_notes.h) */
#endif
    };
    WinLogMenu* m = &w->log.menu[w->log.count];
    s32 i;
    m->id = id;
    m->timer = 0;
    m->state = 0;
    m->msg = msg_help[id];
    w->log.count++;
    for (i = 0; i < w->log.count; i++) {
        w->log.menu[i].x = 0.0f;
        w->log.menu[i].tx = 0.0f;
        w->log.menu[i].ty = w->log.menu[i].y = LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * i + LOG_LIFT(w->log.count);
    }
}
#endif

// The demo has no per-chapter tubu switches (type) and opens the moo/aji
// route one sequence step earlier.
#if VERSION <= VERSION_DEMO_JP
#define TUBU_TYPE(t) 0
#define TUBU_SEQ_361 360
#else
#define TUBU_TYPE(t) (t)
#define TUBU_SEQ_361 361
#endif

/**
 * Dots of the Journal map: position on the map, big (a place) or small (the path between), the chapter switch
 * that can also reveal it, the story progress that reveals it, and the area for its name and help text.
 * The 93 dots cover every area of the map roughly in story order,
 * from Rogueport and Petal Meadows to the Moon, the X-Naut Fortress and the Palace of Shadow.
 * The map page draws them, and the cursor names the nearest big one.
 */
TubuDt tubuDt[] = {
    {14, -34, 1, 0, 3, "gor"},
    {-4, -31, 0, TUBU_TYPE(2), 12, "gor"},
    {-20, -31, 0, TUBU_TYPE(2), 12, "gor"},
    {-33, -38, 1, TUBU_TYPE(2), 12, "tik"},
    {118, 30, 1, 0, 23, "hei"},
    {134, 22, 0, 0, 26, "hei"},
    {150, 14, 0, 0, 26, "hei"},
    {176, 9, 0, 0, 26, "hei"},
    {200, 6, 1, 0, 26, "nok"},
    {136, 39, 0, TUBU_TYPE(3), 35, "hei"},
    {152, 48, 0, TUBU_TYPE(3), 35, "hei"},
    {165, 53, 0, TUBU_TYPE(3), 35, "hei"},
    {165, 68, 1, TUBU_TYPE(3), 35, "gon"},
    {0, 36, 1, 0, 71, "win"},
    {0, 56, 0, 0, 74, "win"},
    {0, 75, 1, 0, 74, "mri"},
    {16, 44, 0, 0, 81, "win"},
    {27, 53, 0, 0, 81, "win"},
    {42, 65, 1, 0, 81, "hou"},
    {30, -17, 0, 0, 127, "gor"},
    {36, 0, 0, 0, 127, "gor"},
    {46, 15, 0, 0, 127, "gor"},
    {55, 32, 0, 0, 127, "gor"},
    {74, 45, 0, 0, 127, "gor"},
    {83, 61, 0, 0, 127, "gor"},
    {83, 75, 0, 0, 127, "gor"},
    {83, 93, 0, 0, 127, "gor"},
    {72, 101, 0, 0, 127, "gor"},
    {71, 114, 0, 0, 127, "gor"},
    {71, 132, 0, 0, 127, "gor"},
    {80, 141, 0, 0, 127, "gor"},
    {97, 150, 1, 0, 127, "tou"},
    {-181, -90, 1, 0, 178, "usu"},
    {-163, -90, 0, TUBU_TYPE(4), 184, "usu"},
    {-145, -90, 0, TUBU_TYPE(4), 184, "usu"},
    {-135, -77, 0, TUBU_TYPE(4), 184, "usu"},
    {-143, -63, 0, TUBU_TYPE(4), 184, "usu"},
    {-159, -63, 0, TUBU_TYPE(4), 184, "usu"},
    {-176, -63, 0, TUBU_TYPE(4), 184, "usu"},
    {-191, -63, 0, TUBU_TYPE(4), 184, "usu"},
    {-206, -63, 0, TUBU_TYPE(4), 184, "usu"},
    {-228, -63, 1, TUBU_TYPE(4), 184, "gra"},
    {-228, -44, 0, 0, 193, "gra"},
    {-216, -31, 0, 0, 193, "gra"},
    {-198, -27, 0, 0, 193, "gra"},
    {-181, -29, 0, 0, 193, "gra"},
    {-160, -33, 0, 0, 193, "gra"},
    {-139, -33, 1, 0, 193, "jin"},
    {13, -56, 0, 0, 232, "gor"},
    {13, -70, 0, 0, 232, "gor"},
    {12, -84, 0, 0, 232, "gor"},
    {-3, -94, 0, 0, 232, "gor"},
    {-14, -104, 0, 0, 232, "gor"},
    {-31, -115, 0, 0, 232, "gor"},
    {-45, -128, 0, 0, 232, "gor"},
    {-48, -143, 0, 0, 232, "gor"},
    {-38, -158, 0, 0, 232, "gor"},
    {-11, -163, 1, 0, 232, "muj"},
    {7, -163, 0, 0, 243, "muj"},
    {21, -163, 0, 0, 243, "muj"},
    {41, -163, 1, 0, 243, "dou"},
    {36, -34, 0, 0, 310, "gor"},
    {53, -27, 0, 0, 310, "gor"},
    {69, -12, 0, 0, 310, "gor"},
    {85, 1, 0, 0, 310, "gor"},
    {109, 7, 0, 0, 310, "gor"},
    {132, 4, 0, 0, 310, "gor"},
    {149, -8, 0, 0, 310, "gor"},
    {158, -25, 1, 0, 310, "eki"},
    {143, -40, 0, 0, 334, "eki"},
    {133, -52, 0, 0, 334, "eki"},
    {132, -66, 0, 0, 334, "eki"},
    {132, -82, 0, 0, 334, "eki"},
    {155, -90, 1, 0, 334, "pik"},
    {175, -90, 0, 0, 336, "pik"},
    {193, -91, 0, 0, 336, "pik"},
    {211, -91, 1, 0, 336, "sin"},
    {-167, 17, 1, 0, 353, "bom"},
    {-167, 37, 0, 0, 358, "bom"},
    {-167, 50, 0, 0, 358, "bom"},
    {-167, 64, 0, 0, 358, "bom"},
    {-167, 82, 0, 0, 358, "bom"},
    {-167, 99, 0, 0, 358, "bom"},
    {-167, 116, 0, 0, 358, "bom"},
    {-167, 133, 0, 0, 358, "bom"},
    {-167, 151, 1, 0, 358, "moo"},
    {-171, 169, 0, 0, TUBU_SEQ_361, "moo"},
    {-185, 177, 0, 0, TUBU_SEQ_361, "moo"},
    {-200, 171, 0, 0, TUBU_SEQ_361, "moo"},
    {-209, 159, 1, 0, TUBU_SEQ_361, "aji"},
    {-33, -50, 0, 0, 382, "gor"},
    {-33, -62, 0, 0, 382, "gor"},
    {-33, -74, 1, 0, 382, "las"},
};

#ifdef TARGET_PC
static BOOL tubuCheck(u8 type);
#endif
#ifdef TTYD_BACKEND_AURORA
#include "port/remake_worldmap.h"
/* Remake menus and windows: the map as the Switch remake's (port/include/port/remake_worldmap.h), 16:9 and wider
 * than the game's 608: its width, and each place where the remake's map has it (the game's dots otherwise) */
#define LOG_MAP_W portRemakeWorldMapWidth()
static void logDotPos(s32 i, f32* x, f32* y) {
    if (!portRemakeWorldMapOn() || !portRemakeWorldMapPlace(tubuDt[i].map, x, y)) {
        *x = tubuDt[i].x;
        *y = tubuDt[i].y;
    }
}
/* the remake's map: a place's disc shows with its dot (its story step, or its chapter's route shown early) */
static int logPlaceShown(const char* area) {
    s32 k;
    for (k = 0; k < (s32)(sizeof(tubuDt) / sizeof(TubuDt)); k++) {
        if (tubuDt[k].big && !strcmp(tubuDt[k].map, area)) {
            return swByteGet(GSW_STORY_PROGRESS) >= tubuDt[k].id || tubuCheck(tubuDt[k].type);
        }
    }
    return 0;
}
/* Troubles on the map (port/include/port/troubles_more.h): a place's dot, in the map's units, while it shows */
int portJournalAreaDot(const char* area, f32* x, f32* y) {
    s32 k;
    for (k = 0; area != NULL && k < (s32)(sizeof(tubuDt) / sizeof(TubuDt)); k++) {
        if (tubuDt[k].big && !strcmp(tubuDt[k].map, area)) {
            if (!logPlaceShown(area)) {
                return 0;
            }
            logDotPos(k, x, y);
            return 1;
        }
    }
    return 0;
}
/* an area's place on the game's map (its big dot), in the map's place units: the weekly treasure map's X
 * (port/include/port/b2_adventure.h); 0 for an area with none */
int portLogAreaDot(const char* area, float* x, float* y) {
    s32 k;
    for (k = 0; area != NULL && k < (s32)(sizeof(tubuDt) / sizeof(TubuDt)); k++) {
        if (tubuDt[k].big && !strcmp(tubuDt[k].map, area)) {
            *x = tubuDt[k].x;
            *y = tubuDt[k].y;
            return 1;
        }
    }
    return 0;
}
/* the remake's own place under the cursor (its id: port/include/port/remake_worldmap.h), NULL none */
static const char* sLogMapExtra;
/* the game's place nearest the glove as last seen (a map pin away from every place still names one) */
static const char* sLogPinNear;
/* and its tint: fast travel's places Mario has been in none of the rooms of, dark (as the game's dots) */
static unsigned logPlaceDim(const char* area) {
    const GXColor c = portTravelJournalDot(area, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    return ((unsigned)c.r << 24) | ((unsigned)c.g << 16) | ((unsigned)c.b << 8) | (unsigned)c.a;
}
/* the scroll kept in the map's range, after the game's own clamps (the remake's map: inside its painted part, so
 * its clear margin and rim never show at an edge; the glove, the discs and the pins all take this scroll) */
static void logMapClamp(WindowWork* w) {
    f32 x0, x1, y0, y1;
    portRemakeWorldMapScrollRange(&x0, &x1, &y0, &y1);
    if (w->log.scrollX < x0)
        w->log.scrollX = x0;
    if (w->log.scrollX > x1)
        w->log.scrollX = x1;
    if (w->log.scrollY < y0)
        w->log.scrollY = y0;
    if (w->log.scrollY > y1)
        w->log.scrollY = y1;
}
#elif defined(TARGET_PC)
#define LOG_MAP_W 608.0f
static void logDotPos(s32 i, f32* x, f32* y) {
    *x = tubuDt[i].x;
    *y = tubuDt[i].y;
}
#endif
#ifdef TARGET_PC
/* tests (portJournalMapState / portJournalMapGoto, port/include/port/remake_worldmap.h; input_pc.c's
 * press_until_journal_map and wait_journal_map): the Journal's window (set by winLogMain, cleared by winLogExit) */
static WindowWork* sLogMapWin;
#ifdef TTYD_BACKEND_AURORA
/* the Paper Mario 64 Tattle Log or the card players' book is open from the Tattle Log's page (its strip of logs,
 * port/include/port/journal_notes.h): B there comes back to the Tattle Log, not to the list */
static BOOL sLogSister;
#endif

int portJournalMapState(const char** selected) {
    WindowWork* w = sLogMapWin;
    f32 d;
    if (selected != NULL)
        *selected = NULL;
    if (w == NULL || w->log.state != 10)
        return 0;
    d = w->log.mapPanelY - w->log.mapPanelTy;
    if (!w->mapRes || w->log.pose == -1 || d > 0.5f || d < -0.5f)
        return 1; /* (the map page, still loading or its panel still sliding in) */
    {
        /* (and the glove at rest: it eases to its place, so a shot taken the frame its place is named caught it on
         * the way, beside the disc; moving is more than its bob, 1.5 a frame) */
        static f32 sLastX, sLastY;
        static u32 sLastFrame;
        static int sMoving = 1;
        const u32 now = (u32)gp->retraceCount;
        if (now != sLastFrame) {
            const f32 dx = w->helpX - sLastX, dy = w->helpY - sLastY;
            const f32 most = now - sLastFrame < 8u ? 1.5f * (f32)(now - sLastFrame) : 0.0f;
            sMoving = dx > most || dx < -most || dy > most || dy < -most;
            sLastFrame = now;
            sLastX = w->helpX;
            sLastY = w->helpY;
        }
        if (sMoving)
            return 1;
    }
    if (selected != NULL && w->log.mapSel != -1)
        *selected = tubuDt[w->log.mapSel].map;
#ifdef TTYD_BACKEND_AURORA
    if (selected != NULL && w->log.mapSel == -1)
        *selected = sLogMapExtra;
#endif
    return 2;
}

int portJournalMapGoto(const char* area) {
    WindowWork* w = sLogMapWin;
    s32 k;
    if (w == NULL || w->log.state != 10 || area == NULL)
        return 0;
#ifdef TTYD_BACKEND_AURORA
    {
        /* (one of the remake's own places) */
        f32 px, py;
        if (portRemakeWorldMapExtraPlace(area, &px, &py)) {
            w->log.mapX = LOG_MAP_W / 2.0f + px;
            w->log.mapY = 240.0f + py;
            w->log.scrollX = 230.0f - w->log.mapX;
            w->log.scrollY = 120.0f - w->log.mapY;
            if (w->log.scrollX > 0.0f)
                w->log.scrollX = 0.0f;
            if (w->log.scrollX < 460.0f - LOG_MAP_W)
                w->log.scrollX = 460.0f - LOG_MAP_W;
            if (w->log.scrollY > 0.0f)
                w->log.scrollY = 0.0f;
            if (w->log.scrollY < -240.0f)
                w->log.scrollY = -240.0f;
            logMapClamp(w);
            return 1;
        }
    }
#endif
    for (k = 0; k < (s32)(sizeof(tubuDt) / sizeof(TubuDt)); k++) {
        if (tubuDt[k].big && !strcmp(tubuDt[k].map, area) &&
            (swByteGet(GSW_STORY_PROGRESS) >= tubuDt[k].id || tubuCheck(tubuDt[k].type))) {
            f32 px, py;
            logDotPos(k, &px, &py);
            w->log.mapX = LOG_MAP_W / 2.0f + px;
            w->log.mapY = 240.0f + py;
            /* (the place in the middle of the view, as far as the map's edges let it) */
            w->log.scrollX = 230.0f - w->log.mapX;
            w->log.scrollY = 120.0f - w->log.mapY;
            if (w->log.scrollX > 0.0f)
                w->log.scrollX = 0.0f;
            if (w->log.scrollX < 460.0f - LOG_MAP_W)
                w->log.scrollX = 460.0f - LOG_MAP_W;
            if (w->log.scrollY > 0.0f)
                w->log.scrollY = 0.0f;
            if (w->log.scrollY < -240.0f)
                w->log.scrollY = -240.0f;
#ifdef TTYD_BACKEND_AURORA
            logMapClamp(w);
#endif
            return 1;
        }
    }
    return 0;
}
#endif

// Order-forced: the same winLogAddMenu as the demo copy above; its static msg_help is emitted where the
// function is defined, after tubuDt in retail and before it in the demo.
#if VERSION >= VERSION_JP
/** The seven Crystal Stars in chapter order; the Journal's Crystal Stars page shows the ones Mario has. */
s32 stone_tbl[] = {ITEM_DIAMOND_STAR, ITEM_EMERALD_STAR, ITEM_GOLD_STAR, ITEM_RUBY_STAR, ITEM_SAPPHIRE_STAR, ITEM_GARNET_STAR, ITEM_CRYSTAL_STAR};

/** Adds a Journal entry button and re-spaces the buttons (same as the demo copy above). */
static inline void winLogAddMenu(WindowWork* w, s32 id) {
    static const char* msg_help[] = {
        "msg_menu_kiroku_map",
        "msg_menu_kiroku_stone",
        "msg_menu_kiroku_badge",
        "msg_menu_kiroku_ryori",
        "msg_menu_kiroku_mono",
#ifdef TTYD_BACKEND_AURORA
        "pc_menu_photo", /* Paper Cut's Photos (port/include/port/photo.h) */
        "pc_menu_stats", /* and its Stats (port/include/port/stats.h) */
        "pc_menu_tracker", /* and the randomizer's Tracker (port/include/port/rando_tracker.h) */
        "pc_menu_pm64", /* and the Paper Mario 64 Tattle Log (port/include/port/pm64_media.h) */
        "pc_menu_quests", /* and the Quests (port/include/port/journal_quests.h) */
        "pc_menu_recap", /* and the Recap (port/include/port/story_recap.h) */
        "pc_menu_scrapbook", /* and the Scrapbook (port/include/port/scrapbook.h) */
        "pc_menu_cardplayers", /* and the Tattle card players (port/include/port/cards_journey.h) */
        "pc_menu_notes", /* and the Notes book (port/include/port/journal_notes.h) */
#endif
    };
    WinLogMenu* m = &w->log.menu[w->log.count];
    s32 i;
    m->id = id;
    m->timer = 0;
    m->state = 0;
    m->msg = msg_help[id];
    w->log.count++;
    for (i = 0; i < w->log.count; i++) {
        w->log.menu[i].x = 0.0f;
        w->log.menu[i].tx = 0.0f;
        w->log.menu[i].ty = w->log.menu[i].y = LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * i + LOG_LIFT(w->log.count);
    }
}
#endif

/**
 * Sets up the Journal when the pause menu opens:
 * adds the entries unlocked by story progress (map always; Tattle log once Goombella joins;
 * Crystal Stars at Frankly's; badge log after the badge tutorial;
 * recipe log once unlocked), spawns the seven Crystal Star effects (unowned ones dark),
 * finds Mario's spot on the world map for the current area, and builds the sorted badge,
 * recipe and Tattle lists with their found counts.
 */
void PORT_HOOKABLE(winLogInit)(WindowWork* w) {
#if VERSION <= VERSION_DEMO_JP
    s32 j;
    s32 i;
    u32 k;
    EffectEntry* e;
    const char* area;
    TattleEntry* t;
#else
    u32 k;
    const char* area;
    s32 i;
    s32 j;
    TattleEntry* t;
    EffectEntry* e;
#endif
    WinSortEnt tmp;

    w->log.state = 0;
    w->log.cursor = 0;
    w->log.count = 0;
    winLogAddMenu(w, 0);
    if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_16_FRANKLYS_HOUSE)
        winLogAddMenu(w, 1);
    if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_07_GOOMBELLA_JOINS)
        winLogAddMenu(w, 4);
    if (swByteGet(GSW_STORY_PROGRESS) >= STORY_STG0_17_BADGE_TUTORIAL)
        winLogAddMenu(w, 2);
    if (swGet(GSWF_RECIPE_LOG_UNLOCKED))
        winLogAddMenu(w, 3);
#ifdef TTYD_BACKEND_AURORA
    /* Paper Cut's books, after the game's own: Progress, Notes, Photos (eight books at most, from 0.6.0). The
     * Records and the Recap are in Progress, the Quests and the Tracker in Notes, the Paper Mario 64 Tattle Log and
     * the card players on the Tattle Log's own page (port/include/port/journal_notes.h) */
    sLogSister = FALSE;
    /* (Progress is always the one book: with its feature off it still holds the Scrapbook, the Records and the
     * Recap, progress_hub_aurora.c's tabShown) */
    /* (all three only while the Journal's own books are on: "journal_books", the Explorer pack's; off, the game's
       five as on the console) */
    if (portJournalBooksOn()) {
        winLogAddMenu(w, 11);
        if (portJournalNotesEntry())
            winLogAddMenu(w, 13);
        if (portPhotoJournalEntry())
            winLogAddMenu(w, 5);
    }
    {
        char ids[64];
        s32 at = 0;
        ids[0] = 0;
        for (i = 0; i < w->log.count && at < (s32)sizeof(ids) - 4; i++) {
            at += sprintf(ids + at, i == 0 ? "%d" : " %d", (int)w->log.menu[i].id);
        }
        printf("[s3] journal: %d books (%s)\n", (int)w->log.count, ids);
        fflush(stdout);
    }
#endif

    w->log.stoneNum = 0;
    for (i = 0; i < 7; i++) {
        if (pouchCheckItem(stone_tbl[i])) {
            w->log.stoneNum++;
        }
    }
    for (i = 0; i < 7; i++) {
        if (i < w->log.stoneNum) {
            e = effStarStoneEntry(i, 0.0f, -1000.0f, 0.0f, 2.0f);
            w->log.eff[i] = e;
        } else {
            e = effStarStoneEntry(i + 7, 0.0f, -1000.0f, 0.0f, 2.0f);
            w->log.eff[i] = e;
            ((EffStarStoneWork*)e->userdata)->r = 0x20;
            ((EffStarStoneWork*)e->userdata)->g = 0x20;
            ((EffStarStoneWork*)e->userdata)->b = 0x20;
        }
        ((EffStarStoneWork*)e->userdata)->cam = 8;
        ((EffStarStoneWork*)e->userdata)->flags &= ~STARSTONE_FLAG_SHINE_SFX;
#if VERSION >= VERSION_JP
        ((EffStarStoneWork*)e->userdata)->flags |= STARSTONE_FLAG_NO_DRAW;
#endif
    }

    w->mapRes = NULL;
    w->log.pose = -1;
    w->log.mapSel = -1;
    w->log.mapIdx = 0;
    w->log.mapX = w->log.mapY = 0.0f;
    w->log.mapPanelTx = w->log.mapPanelX = 0.0f;
    w->log.mapPanelTy = w->log.mapPanelY = -480.0f;
    w->log.scrollX = w->log.scrollY = 0.0f;

    area = gp->currentAreaName;
    if (!strcmp(gp->currentMapName, "pik_02") || !strcmp(gp->currentMapName, "pik_03"))
        area = "sin";
    if (!strcmp(gp->currentMapName, "win_04") || !strcmp(gp->currentMapName, "win_05"))
        area = "hou";
    if (!strncmp(gp->currentMapName, "rsh", 3)) {
        if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG6_27_RIVERSIDE_STATION) {
            area = "gor";
        } else if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG6_49_POSHLEY_HEIGHTS || swGet(GSWF_TRAIN_AT_RIVERSIDE)) {
            area = "eki";
        } else if (swGet(GSWF_TRAIN_AT_POSHLEY)) {
            area = "pik";
        } else {
            switch (swByteGet(GSW_TRAIN_LEG)) {
                case 0:
                    area = "gor";
                    break;
                case 1:
                    area = "eki";
                    break;
                case 2:
                    area = "pik";
                    break;
                case 3:
                    area = "gor";
                    break;
            }
        }
    }
    if (!strncmp(gp->currentMapName, "hom", 3))
        area = "eki";
    if (!strncmp(gp->currentMapName, "jon", 3))
        area = "tik";
    if (!strcmp(gp->currentMapName, "gra_06"))
        area = "jin";
#if VERSION >= VERSION_JP
    if (!strcmp(gp->currentMapName, "muj_10") || !strcmp(gp->currentMapName, "muj_11") || !strcmp(gp->currentMapName, "muj_12"))
        area = "dou";
#endif

    {
        for (k = 0; k < 93; k++) {
            if (!area || !strcmp(area, tubuDt[k].map))
                break;
        }
        if (k < 93)
            w->log.mapIdx = k;
    }
#ifdef TTYD_BACKEND_AURORA
    sLogMapExtra = NULL;
    sLogPinNear = NULL;
    {
        /* (the remake's map: its own place for Mario's, its own width) */
        f32 px, py;
        logDotPos(w->log.mapIdx, &px, &py);
        w->log.mapX = LOG_MAP_W / 2.0f + px;
        w->log.mapY = 240.0f + py;
    }
#else
    w->log.mapX = 304.0f + tubuDt[w->log.mapIdx].x;
    w->log.mapY = 240.0f + tubuDt[w->log.mapIdx].y;
#endif
    {
        s32 dx = w->log.mapX + w->log.scrollX - 230.0f;
        s32 dy = w->log.mapY + w->log.scrollY - 120.0f;
        w->log.scrollX -= dx;
        w->log.scrollY -= dy;
    }
    if (w->log.scrollX > 0.0f)
        w->log.scrollX = 0.0f;
    if (w->log.scrollY > 0.0f)
        w->log.scrollY = 0.0f;
#ifdef TTYD_BACKEND_AURORA
    if (w->log.scrollX < 460.0f - LOG_MAP_W)
        w->log.scrollX = 460.0f - LOG_MAP_W;
#else
    if (w->log.scrollX < -148.0f)
        w->log.scrollX = -148.0f;
#endif
    if (w->log.scrollY < -240.0f)
        w->log.scrollY = -240.0f;
#ifdef TTYD_BACKEND_AURORA
    logMapClamp(w);
#endif

    w->log.stoneSel = 0;
    w->log.stoneRot = w->log.stoneTgtRot = 51.42857f * w->log.stoneSel;
    w->log.stoneTx = w->log.stoneX = 0.0f;
    w->log.stoneTy = w->log.stoneY = -480.0f;
    w->log.stoneTgtAlpha = w->log.stoneAlpha = 0.0f;

    w->log.badge.num = 0;
#if VERSION >= VERSION_US
    w->log.badge.page = 0;
#endif
    for (i = 0xF0; i < 0x153; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            w->log.badgeIds[w->log.badge.num++] = i - 0xF0;
#if VERSION >= VERSION_US
            if (swGet(i - BADGE_MIN + GSWF_BADGE_FOUND_BASE)) {
                w->log.badge.page++;
            }
#endif
        }
    }
    qqsort(w->log.badgeIds, w->log.badge.num, sizeof(s16), compare_func5_2);
    w->log.badge.cursor = 0;
    w->log.badge.x = w->log.badge.tx = 320.0f;
    w->log.badge.y = w->log.badge.ty = -240.0f;
    w->log.badge.idx = 0;
    w->log.badge.scroll = w->log.badge.scrollTgt = 0.0f;
    w->log.badge.iconX = w->log.badge.iconTx = -200.0f;
    w->log.badge.iconY = w->log.badge.iconTy = -300.0f;

    w->log.recipe.num = 0;
#if VERSION >= VERSION_US
    w->log.recipe.page = 0;
#endif
    for (i = WIN_RECIPE_MIN; i < ITEM_MAX; i++) {
        if (itemDataTable[i].type_sort_order != -1) {
            w->log.recipeIds[w->log.recipe.num++] = i - WIN_RECIPE_MIN;
#if VERSION >= VERSION_US
            if (swGet(WIN_RECIPE_COOKED_SW(i - WIN_RECIPE_MIN))) {
                w->log.recipe.page++;
            }
#endif
        }
    }
    qqsort(w->log.recipeIds, w->log.recipe.num, sizeof(s16), compare_func6_2);
    w->log.recipe.cursor = 0;
    w->log.recipe.x = w->log.recipe.tx = 320.0f;
    w->log.recipe.y = w->log.recipe.ty = -240.0f;
    w->log.recipe.idx = 0;
    w->log.recipe.scroll = w->log.recipe.scrollTgt = 0.0f;
    w->log.recipe.iconX = w->log.recipe.iconTx = -200.0f;
    w->log.recipe.iconY = w->log.recipe.iconTy = -300.0f;

    w->log.enemyNum = 0;
    for (i = 1; i < 0xD8; i++) {
        t = battleGetUnitMonosiriPtr(i);
        if (!t->tattleLogTag)
            continue;
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG8_07_BELDAM_CONFRONTATION) {
            if (i == UNIT_BELDAM_CHAPTER8 || i == UNIT_MARILYN_CHAPTER8 || i == UNIT_DOOPLISS_CHAPTER8)
                continue;
        } else {
            if (i == UNIT_BELDAM_CHAPTER2 || i == UNIT_MARILYN_CHAPTER2 || i == UNIT_DOOPLISS_CHAPTER4_FIGHT1)
                continue;
        }
        if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG8_15_GRODUS) {
            if (i == UNIT_BOWSER_CHAPTER8)
                continue;
        } else {
            if (i == UNIT_BOWSER_CHAPTER3)
                continue;
        }
        w->log.enemy[w->log.enemyNum].kind = enemy_monoshiri_sort_table[i];
        w->log.enemy[w->log.enemyNum++].id = i;
    }
    for (i = 0; i < w->log.enemyNum - 1; i++) {
        for (j = i + 1; j < w->log.enemyNum; j++) {
            if (w->log.enemy[i].kind > w->log.enemy[j].kind) {
                tmp = w->log.enemy[i];
                w->log.enemy[i] = w->log.enemy[j];
                w->log.enemy[j] = tmp;
            }
        }
    }
    w->log.enemySel = 0;
    w->log.enemyX = w->log.enemyTx = 0.0f;
    w->log.enemyY = w->log.enemyTy = 0.0f;
    w->log.enemyPage = 0;
    w->log.enemyScroll = w->log.enemyScrollTgt = 0.0f;
    w->log.enemyKnown = 0;
    for (i = 1; i < 0xD8; i++) {
        t = battleGetUnitMonosiriPtr(i);
        if (!t->tattleLogTag)
            continue;
        if (i == UNIT_BELDAM_CHAPTER2 || i == UNIT_MARILYN_CHAPTER2 || i == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || i == UNIT_BOWSER_CHAPTER3)
            continue;
        if (swGet(i + GSWF_TATTLE_BASE)) {
            w->log.enemyKnown++;
        }
    }
}

/**
 * Run from win_root.c each time the Journal comes to the front:
 * hides the badge and recipe panels, restores their page scroll, and shows the selected entry's help text.
 */
void PORT_HOOKABLE(winLogInit2)(WindowWork* w) {
    w->helpTgtX = -128.0f;
    w->helpTgtY = 8.0f + (LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * w->log.cursor);
    w->log.badge.x = w->log.badge.tx = 320.0f;
    w->log.badge.y = w->log.badge.ty = -240.0f;
    w->log.badge.scroll = w->log.badge.scrollTgt = w->log.badge.idx * 0xE8;
    w->log.badge.iconX = w->log.badge.iconTx = -200.0f;
    w->log.badge.iconY = w->log.badge.iconTy = -300.0f;
    w->log.recipe.x = w->log.recipe.tx = 320.0f;
    w->log.recipe.y = w->log.recipe.ty = -240.0f;
    w->log.recipe.scroll = w->log.recipe.scrollTgt = w->log.recipe.idx * 0xE8;
    w->log.recipe.iconX = w->log.recipe.iconTx = -200.0f;
    w->log.recipe.iconY = w->log.recipe.iconTy = -300.0f;
    winMsgEntry(w, 0, w->log.menu[w->log.cursor].msg, 0);
}

/** Frees the Journal's map texture, the Mario map marker model and the seven Crystal Star effects. */
void PORT_HOOKABLE(winLogExit)(WindowWork* w) {
    s32 i;
#ifdef TARGET_PC
    if (sLogMapWin == w)
        sLogMapWin = NULL;
#endif
#ifdef TTYD_BACKEND_AURORA
    portJournalNotesClose(); /* (a page it had open: closed with the menu) */
    sLogSister = FALSE;
    portMapMusicLeave(); /* (the map closed with the menu: the room's own track back, port/niceties.h) */
#endif
    if (w->mapRes) {
        fileFree(w->mapRes);
        w->mapRes = NULL;
    }
    if (w->log.pose != -1) {
        animPoseRelease(w->log.pose);
        w->log.pose = -1;
    }
    for (i = 0; i < 7; i++) {
        effSoftDelete(w->log.eff[i]);
    }
}

/**
 * TRUE if a map route dot of this type has been revealed early by its flag:
 * 1 Boggly Woods, 2 the Rogueport Underground route, 3 Hooktail Castle, 4 Twilight Trail.
 * Type 0 dots depend only on story progress.
 */
static inline BOOL tubuCheck(u8 type) {
    switch (type) {
        case 0:
            return FALSE;
        case 1:
            if (swGet(GSWF_LOG_MAP_WIN_ROUTE_SHOWN))
                return TRUE;
            break;
        case 2:
            if (swGet(GSWF_LOG_MAP_TIK_ROUTE_SHOWN))
                return TRUE;
            break;
        case 3:
            if (swGet(GSWF_LOG_MAP_GON_ROUTE_SHOWN))
                return TRUE;
            break;
        case 4:
            if (swGet(GSWF_LOG_MAP_GRA_ROUTE_SHOWN))
                return TRUE;
            break;
    }
    return FALSE;
}

/**
 * Journal input.
 * State 0 picks an entry; 10 is the world map (load the map TPL, move the cursor with the stick or D-pad,
 * snap to and name the nearest place); 11 turns the Crystal Star carousel;
 * 12 and 13 browse the badge and recipe logs (7x4 grid pages);
 * 14 the Tattle log, where A opens an entry (21/22); 1000/1001 run the Z sort menu.
 * Returns -1 on B at the top level, -2 on Start, else 0.
 */
#ifdef TARGET_PC
#include <dolphin/vi.h>
/* tests (port/src/common/input_pc.c's press_until_log and wait_page): the entry under the list's cursor (its id:
   0 map ... 12 Tattle card players, 13 Notes, winLogAddMenu) and the Journal's state (0 the list, 15-19 and 23-25
   Paper Cut's books: 15 Photos, 23 Notes, 24 Progress), as last run; 0 when the Journal hasn't run for a few frames */
static struct {
    s32 cursorId, state;
    u32 frame;
} sLogSeen = {-1, -1, 0};

int portJournalState(int* cursorId, int* state) {
    if (VIGetRetraceCount() - sLogSeen.frame > 2) {
        return 0;
    }
    *cursorId = sLogSeen.cursorId;
    *state = sLogSeen.state;
    return 1;
}
#endif
#ifdef TTYD_BACKEND_AURORA
/* Remake menus (port/remake_shop.h): the front page as the remake's MainMenu_Log, its entries as its buttons in two
 * columns. Entry i's button's middle (from the menu's x, y) and size; 0 when the game's list is drawn */
static BOOL logRemakePlace(WindowWork* w, s32 i, f32* x, f32* y, f32* bw, f32* bh) {
    int ids[16];
    s32 k;
    if (w->log.count <= 0 || w->log.count > 16) {
        return FALSE;
    }
    for (k = 0; k < w->log.count; k++) {
        ids[k] = w->log.menu[k].id;
    }
    return portRemakeLogPlace(w->log.count, ids, i, x, y, bw, bh) != 0;
}

/* the word on entry id's button (the game's buttons' own words and Paper Cut's entries' names, translated) */
static const char* logRemakeWord(s32 id) {
    static const char* const kWords[14] = {"Map", "Crystal Stars", "Badges", "Recipes", "Tattle Log", "Photos",
                                           "Records", "Tracker", "Paper Mario", "Quests", "Recap", "Scrapbook",
                                           "Card players", "Notes"};
    if (id == 11) {
        return portTrGame("Progress");
    }
    return id >= 0 && id < 14 ? portTrGame(kWords[id]) : NULL;
}

/* the front page's input on the remake's grid: the pointer on a button takes the cursor (a click on the cursor's
 * presses A), the stick moves to the nearest button that way (up and down wrap within the column); the game's up and
 * down are then taken out of dirRep. The hand goes to the chosen button's Lct_C_. 0 when the game's list is up */
#define LOG_COL 8.0f /* buttons this near across are one column */
static BOOL logRemakeMain(WindowWork* w) {
    f32 x[16], y[16], bw = 0.0f, bh = 0.0f, hx, hy;
    s32 i, best, old;
    f32 bestD;
    if (!portRemakeLogOn() || w->log.count <= 0 || w->log.count > 16) {
        return FALSE;
    }
    for (i = 0; i < w->log.count; i++) {
        if (!logRemakePlace(w, i, &x[i], &y[i], &bw, &bh)) {
            return FALSE;
        }
    }
    old = w->log.cursor;
    for (i = 0; i < w->log.count; i++) {
        if (portWinMouse(&w->log.cursor, i, 1, x[i] - bw / 2.0f, y[i], 0.0f, bh, 1, bw, bh, NULL)) {
            w->buttonTrg |= PAD_BUTTON_A;
        }
    }
    if (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN | DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
        const f32 cx = x[w->log.cursor], cy = y[w->log.cursor];
        const BOOL vert = (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) != 0;
        const f32 sgn = (w->dirRep & (DEMO_STICK_UP | DEMO_STICK_RIGHT)) ? 1.0f : -1.0f;
        best = -1;
        bestD = 1e9f;
        for (i = 0; i < w->log.count; i++) {
            const f32 along = vert ? (y[i] - cy) * sgn : (x[i] - cx) * sgn;
            const f32 across = vert ? x[i] - cx : y[i] - cy;
            const f32 d = along + 3.0f * (across < 0.0f ? -across : across);
            /* (up and down stay in the cursor's column, LOG_COL across: with a book missing from one column, early
             * in the story, the nearest one down was in the other and the rest of this one was never reached) */
            if (i != w->log.cursor && along > 1.0f && d < bestD && (!vert || (across > -LOG_COL && across < LOG_COL))) {
                best = i;
                bestD = d;
            }
        }
        if (best < 0 && vert) {
            /* (past a column's end: on to the next column's other end, down to the right and up to the left, the
             * last column on to the first; so down alone, or up alone, reaches every book, as in the game's list.
             * One column: its own far end, as before) */
            f32 colX = cx;
            BOOL found = FALSE;
            for (i = 0; i < w->log.count; i++) {
                const f32 over = (x[i] - cx) * -sgn; /* (down: the columns to the right) */
                if (over > LOG_COL && (!found || over < (colX - cx) * -sgn)) {
                    colX = x[i];
                    found = TRUE;
                }
            }
            for (i = 0; !found && i < w->log.count; i++) {
                const f32 back = (x[i] - cx) * sgn; /* (none that way: the farthest column the other way) */
                if (back > LOG_COL && back > (colX - cx) * sgn) {
                    colX = x[i];
                }
            }
            for (i = 0; i < w->log.count; i++) {
                const f32 across = x[i] - colX;
                if (i != w->log.cursor && across > -LOG_COL && across < LOG_COL &&
                    (best < 0 || (y[i] - y[best]) * sgn < 0.0f)) {
                    best = i;
                }
            }
        }
        if (best >= 0) {
            w->log.cursor = best;
        }
        w->dirRep &= ~(DEMO_STICK_UP | DEMO_STICK_DOWN);
    }
    if (old != w->log.cursor) {
        psndSFXOn(SFX_NAME_WORD(0x20005));
    }
    portRemakeLogHand(x[w->log.cursor], y[w->log.cursor], bw, bh, &hx, &hy);
    w->helpTgtX = hx - 16.0f;
    w->helpTgtY = hy + 8.0f;
    return TRUE;
}

/* whether entry n of the badge (a 0) or recipe (1) log is found, and its icon */
static BOOL logRemakeKnown(WindowWork* w, s32 a, s32 n, s32* icon) {
    if (a == 0) {
        *icon = itemDataTable[w->log.badgeIds[n] + BADGE_MIN].icon_id;
        return swGet(w->log.badgeIds[n] + GSWF_BADGE_FOUND_BASE) != 0;
    }
    *icon = itemDataTable[w->log.recipeIds[n] + WIN_RECIPE_MIN].icon_id;
    return swGet(WIN_RECIPE_COOKED_SW(w->log.recipeIds[n])) != 0;
}

/* the badge and recipe logs' grid slid at rest: the game's grid's top left (winHakoGX's) there */
#define LOG_HAKO_X (-130.0f)
#define LOG_HAKO_Y 120.0f

/* Remake menus: the badge (a 0) or recipe (1) log, the game's grid's top left at (x, y) (winHakoGX's: slid from
 * LOG_HAKO_X, LOG_HAKO_Y), as the remake's list page (port/remake_shop.h) at the pages' scale: its sheet and title,
 * its panel, the game's grid (seven to a row, four rows a page, its pages and scrolling) on the remake's cells, the
 * found ones' icons, the preview with the chosen one's icon and the found count, then the game's page arrows and
 * sort hint at the remake's places. 0 when the game's boxes are drawn */
static BOOL logRemakeHako(WindowWork* w, s32 a, f32 x, f32 y) {
    static const GXColor kW = {0xFF, 0xFF, 0xFF, 0xFF};
    const f32 scroll = a ? w->log.recipe.scroll : w->log.badge.scroll;
    const s32 num = a ? w->log.recipe.num : w->log.badge.num;
    const s32 page = a ? w->log.recipe.idx : w->log.badge.idx;
    const s32 cursor = a ? w->log.recipe.cursor : w->log.badge.cursor;
    const f32 sx = x - LOG_HAKO_X, sy = y - LOG_HAKO_Y;
    f32 g[11], ix, iy, isz, tx, ty, cx, cy, fx, mw, unit, top, bottom;
    s32 p, i, j, n, icon;
    char buf[32];
    const char* msg;
    if (portRemakeLogListBegin(sx, sy, g) <= 0.0f) {
        return FALSE;
    }
    /* (the game's scroll is in its 56-a-row units: its pages 232 apart) */
    unit = g[3] / 56.0f;
    portRemakeLogListSheet(a, sx, sy, logRemakeWord(a ? 3 : 2));
    portRemakeLogListBg(g[0], g[1]);
    portRemakeLogListPreview(a, g[0], g[1], &ix, &iy, &isz, &tx, &ty);
    top = g[4] > 240.0f ? 240.0f : g[4];
    bottom = g[5] < -240.0f ? -240.0f : g[5];
    if (top > bottom && g[7] > g[6]) {
        logScissor(304.0f + (g[6] < -304.0f ? -304.0f : g[6]), 240.0f - top,
                   g[7] - (g[6] < -304.0f ? -304.0f : g[6]), top - bottom);
    }
    for (p = 0; p < (num + 27) / 28; p++) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 7; i++) {
                n = p * 28 + j * 7 + i;
                cx = g[0] + (f32)i * g[2];
                cy = g[1] - (f32)j * g[3] - ((f32)p * 232.0f - scroll) * unit;
                if (n >= num || cy > top + g[3] || cy < bottom - g[3]) {
                    continue;
                }
                {
                    const BOOL known = logRemakeKnown(w, a, n, &icon);
                    portRemakeLogListCell(a, cx, cy, (i + j) & 1, known, n == cursor);
                    if (known) {
                        winIconInit();
                        winIconSet(icon, (Vec){cx, cy, 0.0f}, (Vec){0.8f * unit, 0.8f * unit, 0.8f}, kW);
                    }
                }
            }
        }
    }
    GXSetScissor(0, 0, 608, 480);
    /* the chosen one in the preview, the found count under it */
    if (cursor >= 0 && cursor < num && logRemakeKnown(w, a, cursor, &icon) && isz > 0.0f) {
        winIconInit();
        winIconSet(icon, (Vec){ix, iy, 0.0f}, (Vec){isz / 40.0f, isz / 40.0f, 1.0f}, kW);
    }
#if VERSION >= VERSION_US
    sprintf(buf, (u32)gp->language != 0 ? "%d/%d" : "%d／%d", a ? w->log.recipe.page : w->log.badge.page, num);
    mw = 0.75f * FontGetMessageWidth(buf);
    winFontInit();
    winFontSetEdge((Vec){tx - mw / 2.0f, ty + 9.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, kW, "%s", buf);
#else
    (void)buf;
    (void)tx;
    (void)ty;
#endif
    /* the game's page arrows (in the remake's scroll column, at the cells' top and foot) and sort hint (ending at
     * the remake's) */
    fx = portUiTouchColumnX(g[10], top, bottom);
    if (page > 0) {
        winTexInit((TEXPalette*)*w->res->data);
        winTexSet(0x17, (Vec){fx, top - 25.0f, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, kW);
        winIconInit();
        winIconSet(ICON_07E, (Vec){fx, top - 40.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
    }
    if (num > page * 28 + 28) {
        winTexInit((TEXPalette*)*w->res->data);
        winTexSet(0x17, (Vec){fx, bottom + 25.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, kW);
        winIconInit();
        winIconSet(ICON_080, (Vec){fx, bottom + 40.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
    }
    msg = msgSearch("msg_menu_sort_narabikae");
    mw = 0.7f * FontGetMessageWidth(msg);
    winFontInit();
    fx = g[8] - mw;
    winFontSetEdge((Vec){fx, g[9] + 9.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, kW, "%s", msg);
    winIconInit();
    winIconSet(ICON_217, (Vec){fx - 30.0f, g[9], 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, kW);
    return TRUE;
}

/* the hand on cell n of the badge (a 0) or recipe (1) log's page, at rest (the helpTgt the game sets; 0 when the
 * game's grid is up) */
static BOOL logRemakeHakoHand(s32 n, f32* hx, f32* hy) {
    f32 g[11];
    if (portRemakeLogListBegin(0.0f, 0.0f, g) <= 0.0f) {
        return FALSE;
    }
    portRemakeLogListHand(g[0] + (f32)(n % 28 % 7) * g[2], g[1] - (f32)(n % 28 / 7) * g[3], hx, hy);
    *hx -= 16.0f;
    *hy += 8.0f;
    return TRUE;
}
#endif

s32 PORT_HOOKABLE(winLogMain)(WindowWork* w) {
    static char name[0x40];
    static char help[0x40];
    s32 i;
    s32 sel;
    TubuDt* t;
    s32 pages;
    s32 old;
    u32 k;
    const char* anim;
    const char* model;
    f32 min;
    f32 x;
    f32 y;
    f32 bx;
    f32 by;
    f32 dx;
    f32 dy;
    s32 ix;
    s32 iy;
#ifdef TARGET_PC
    s32 pointed = 0; /* the pointer this frame (portMenuPoint): 1 a click, 2 a move */
#endif
#ifdef TTYD_BACKEND_AURORA
    BOOL remakeLog = FALSE; /* the front page is the remake's grid (logRemakeMain) */
#endif
#ifdef TARGET_PC

    sLogSeen.cursorId = w->log.count > 0 && w->log.cursor >= 0 && w->log.cursor < w->log.count
                            ? w->log.menu[w->log.cursor].id
                            : -1;
    sLogSeen.state = w->log.state;
    sLogSeen.frame = VIGetRetraceCount();
#endif
#ifdef TARGET_PC
    sLogMapWin = w;
#endif

    switch (w->log.state) {
        case 0:
#ifdef TTYD_BACKEND_AURORA
            remakeLog = logRemakeMain(w); /* remake menus: the remake's grid takes the pointer and the stick */
            if (!remakeLog)
#endif
#ifdef TARGET_PC
            /* the mouse or a tap: the row under it gets the cursor, a click on the cursor's is A */
            if (portWinMouse(&w->log.cursor, 0, w->log.count, -120.0f,
                             8.0f + LOG_ROW(w->log.count) * w->log.count / 2.0f, 0.0f, LOG_ROW(w->log.count), 1,
                             250.0f, LOG_ROW(w->log.count), SFX_NAME_WORD(0x20005))) {
                w->buttonTrg |= PAD_BUTTON_A;
            }
#endif
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                return -1;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            if (w->dirRep & DEMO_STICK_DOWN) {
                old = w->log.cursor;
                w->log.cursor++;
                if (w->log.cursor >= w->log.count)
                    w->log.cursor = 0;
                if (old != w->log.cursor)
                    psndSFXOn(SFX_NAME_WORD(0x20005));
            } else if (w->dirRep & DEMO_STICK_UP) {
                old = w->log.cursor;
                w->log.cursor--;
                if (w->log.cursor < 0)
                    w->log.cursor = w->log.count - 1;
                if (old != w->log.cursor)
                    psndSFXOn(SFX_NAME_WORD(0x20005));
            } else if (w->buttonTrg & PAD_BUTTON_A) {
#ifdef TTYD_BACKEND_AURORA
                if (w->log.menu[w->log.cursor].id == 10) {
                    /* the Recap: over the field, once the Start menu has closed (port/include/port/story_recap.h) */
                    psndSFXOn(SFX_NAME_WORD(0x20012));
                    portStoryRecapAsk();
                    return -2;
                }
#endif
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 30;
                }
                w->log.menu[w->log.cursor].state = 10;
                w->log.state = w->log.menu[w->log.cursor].id + 10;
                switch (w->log.menu[w->log.cursor].id) {
                    case 0:
                        w->log.mapPanelTy = 20.0f;
                        break;
                    case 1:
                        w->log.stoneTy = 20.0f;
                        w->log.stoneTgtAlpha = 255.0f;
                        break;
                    case 2:
                        w->log.badge.tx = -130.0f;
                        w->log.badge.ty = 120.0f;
                        w->log.badge.iconTx = -200.0f;
                        w->log.badge.iconTy = 60.0f;
                        break;
                    case 3:
                        w->log.recipe.tx = -130.0f;
                        w->log.recipe.ty = 120.0f;
                        w->log.recipe.iconTx = -200.0f;
                        w->log.recipe.iconTy = 60.0f;
                        break;
                    case 4:
                        break;
#ifdef TTYD_BACKEND_AURORA
                    case 5:
                        portPhotoJournalOpen(w);
                        break;
                    case 6:
                        portStatsJournalOpen(w);
                        break;
                    case 7:
                        portTrackerJournalOpen(w);
                        break;
                    case 8:
                        portPm64JournalOpen(w);
                        break;
                    case 9:
                        portQuestJournalOpen(w);
                        w->log.state = 23; /* (19-22 are taken: fast travel's rooms, the Tattle card) */
                        break;
                    case 11: /* (10, the Recap, never opens here: it closes the menu above) */
                        portProgressHubOpen(w);
                        w->log.state = 24; /* (20-23 are taken; its id + 10, 21, is fast travel's) */
                        break;
                    case 12:
                        portCardsJournalOpen(w);
                        w->log.state = 25; /* (its id + 10, 22, is the Tattle card's closing) */
                        break;
                    case 13: /* the Notes book: the Quests' state (their book is a row of it now) */
                        portJournalNotesOpen(w);
                        w->log.state = 23;
                        break;
#endif
                }
                psndSFXOn(SFX_NAME_WORD(0x20012));
            }
#ifdef TTYD_BACKEND_AURORA
            if (!remakeLog) /* (the remake's grid put the hand on its button) */
#endif
            {
                w->helpTgtX = -128.0f;
                w->helpTgtY = 8.0f + (LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * w->log.cursor);
            }
            winMsgEntry(w, 0, w->log.menu[w->log.cursor].msg, 0);
            break;
        case 10:
#if VERSION >= VERSION_US
            if (!fileAsyncf(4, NULL, "%s/w/%s/%s", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us", winGetMapTplName()))
                break;
#else
            if (!fileAsyncf(4, NULL, WIN_DIR "jp/%s", getMarioStDvdRoot(), winGetMapTplName()))
                break;
#endif
            if (!w->mapRes) {
#if VERSION >= VERSION_US
                w->mapRes = fileAllocf(4, "%s/w/%s/%s", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us", winGetMapTplName());
#else
                w->mapRes = fileAllocf(4, WIN_DIR "jp/%s", getMarioStDvdRoot(), winGetMapTplName());
#endif
            }
            if (w->log.pose == -1) {
                if (w->flags & WIN_FLAG_8BIT_MARIO) {
                    anim = "W_1";
                    w->log.pose = animPoseEntry("d_mario", 0);
                    switch (marioGetColor()) {
                        case 0:
                            anim = "W_1";
                            break;
                        case 1:
                            anim = "W_15";
                            break;
                        case 2:
                            anim = "W_17";
                            break;
                        case 3:
                            anim = "W_18";
                            break;
                    }
                    animPoseSetAnim(w->log.pose, anim, 1);
                } else {
                    model = "a_mario";
                    switch (marioGetColor()) {
                        case 0:
                            model = "a_mario";
                            break;
                        case 1:
                            model = "a_mario_l";
                            break;
                        case 2:
                            model = "a_mario_w";
                            break;
                        case 3:
                            model = "a_mario_wl";
                            break;
                    }
                    w->log.pose = animPoseEntry(model, 0);
                    animPoseSetAnim(w->log.pose, "M_W_1", 1);
                }
                animPoseSetMaterialFlagOn(w->log.pose, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
            }
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 40;
                }
                w->log.menu[w->log.cursor].state = 20;
                w->log.state = 0;
                w->log.mapPanelTy = -480.0f;
#ifdef TTYD_BACKEND_AURORA
                portMapMusicLeave(); /* (back to the books: the room's own track back, port/niceties.h) */
#endif
                fileFree(w->mapRes);
                w->mapRes = NULL;
                if (w->log.pose != -1)
                    animPoseRelease(w->log.pose);
                w->log.pose = -1;
#ifdef TTYD_BACKEND_AURORA
            } else if ((w->buttonTrg & PAD_BUTTON_A) && w->log.mapSel != -1 && portTravelOn()) {
                /* fast travel: the place's rooms Mario has been in (state 19) */
                if (portTravelJournalOpen(w, tubuDt[w->log.mapSel].map)) {
                    w->log.state = 19;
                    break;
                }
            } else if ((w->buttonTrg & PAD_BUTTON_X) && portTravelOn() && portTravelJournalSpecialShown()) {
                /* the special places (port/include/port/special_places.h), in the same page (state 19) */
                if (portTravelJournalSpecial(w)) {
                    w->log.state = 19;
                    break;
                }
            } else if ((w->buttonTrg & PAD_TRIGGER_Z) && portTravelJournalHomeShown()) {
                /* Warp home (port/include/port/niceties.h): Rogueport's plaza, the menu closed for the trip */
                if (portTravelJournalHome(w)) {
                    return -2;
                }
#endif
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
#ifdef TTYD_BACKEND_AURORA
            /* a map pin (port/include/port/journal_quests.h): Y (X is fast travel's special places), or a tap on its hint (taken: the glove stays) */
            if ((w->buttonTrg & portJournalPinButton()) || portJournalPinHintTapped(w->log.mapPanelX, w->log.mapPanelY)) {
                /* (pins are kept in the game's map's units: on the remake's map, the glove's place taken back there) */
                f32 px = w->log.mapX - LOG_MAP_W / 2.0f, py = w->log.mapY - 240.0f;
                if (portRemakeWorldMapOn())
                    portRemakeWorldMapToGame(px, py, &px, &py);
                portJournalPinToggle(px, py, w->log.mapSel != -1 ? tubuDt[w->log.mapSel].map : sLogPinNear);
            }
#endif
#ifdef TARGET_PC
            {
                /* the mouse or a tap: the glove's tip to the pointer */
                f32 gx;
                f32 gy;
                pointed = portMenuPoint(&gx, &gy);
#ifdef TTYD_BACKEND_AURORA
                /* a click or tap on the special places' tab, above the map */
                if (pointed == 1 && portTravelJournalSpecialHit(gx, gy) && portTravelJournalSpecial(w)) {
                    w->log.state = 19;
                    break;
                }
                /* a click or tap on Warp home's key (a refusal says why there; the glove stays) */
                if (pointed != 0 && portTravelJournalHomeHit(gx, gy)) {
                    if (pointed == 1 && portTravelJournalHome(w)) {
                        return -2;
                    }
                    pointed = 0;
                }
#endif
#ifdef TTYD_BACKEND_AURORA
                /* (the pointer on the Pin hint: the glove stays where it points, so the hint's click pins that) */
                if (pointed != 0 && portJournalPinHintUnder(w->log.mapPanelX, w->log.mapPanelY, gx, gy)) {
                    pointed = 0;
                }
#endif
                if (pointed != 0) {
                    w->log.mapX = gx + 230.0f - w->log.scrollX;
                    w->log.mapY = gy + 120.0f - w->log.scrollY;
                }
            }
            old = w->log.mapSel;
#endif
            min = 10000.0f;
            x = -230.0f + w->log.scrollX + w->log.mapX;
            y = -120.0f + w->log.scrollY + w->log.mapY;
#ifdef TTYD_BACKEND_AURORA
            bx = (LOG_MAP_W / 2.0f - 230.0f) + w->log.scrollX;
#else
            bx = 74.0f + w->log.scrollX;
#endif
            by = 120.0f + w->log.scrollY;
            for (k = 0; k < 0x5D; k++) {
                t = &tubuDt[k];
#if VERSION <= VERSION_DEMO_JP
                if (swByteGet(GSW_STORY_PROGRESS) < t->id)
                    break;
                {
#else
                if (swByteGet(GSW_STORY_PROGRESS) >= t->id || tubuCheck(t->type)) {
#endif
                    if (t->big) {
#ifdef TTYD_BACKEND_AURORA
                        f32 tx, ty, d;
                        logDotPos(k, &tx, &ty);
                        d = distABf(bx + tx, by + ty, x, y);
#else
                        f32 d = distABf(bx + t->x, by + t->y, x, y);
#endif
                        if (min > d) {
                            min = d;
                            sel = k;
                        }
                    }
                }
            }
#ifdef TTYD_BACKEND_AURORA
            sLogPinNear = min < 10000.0f ? tubuDt[sel].map : NULL;
            {
                /* the remake's map's own places (no place of the game's): their name and Paper Cut's own line */
                f32 ed = 10000.0f;
                const char* ex = portRemakeWorldMapExtraNear(x - bx, y - by, &ed);
                if (ex != NULL && (ed >= 50.0f || ed >= min))
                    ex = NULL;
                if (ex != NULL) {
                    if (sLogMapExtra == NULL || strcmp(sLogMapExtra, ex) != 0)
                        psndSFXOn(SFX_NAME_WORD(0x20035));
                    sprintf(name, "%s", portRemakeWorldMapExtraName(ex));
                    sprintf(help, "pc_wm_help_%s", ex);
                    w->log.mapSel = -1;
                    winMsgEntry(w, 0, help, name);
                }
                sLogMapExtra = ex;
            }
            if (sLogMapExtra != NULL) {
            } else
#endif
            if (min < 50.0f) {
                sprintf(name, "menu_monosiri_%s", tubuDt[sel].map);
                sprintf(help, "menu_map_%s", tubuDt[sel].map);
                if (w->log.mapSel != sel)
                    psndSFXOn(SFX_NAME_WORD(0x20035));
                w->log.mapSel = sel;
#ifdef TTYD_BACKEND_AURORA
                /* fast travel refused on this place: why, in the help box, until the glove leaves it */
                if (portTravelJournalWhy(tubuDt[sel].map) != NULL)
                    winMsgEntry(w, 0, "pc_menu_travel_why", name);
                /* the Troubles held with a note here: their numbers and clients (port/include/port/journal_quests.h) */
                else if (portJournalTroubleHelp(tubuDt[sel].map) != NULL)
                    winMsgEntry(w, 0, portJournalTroubleHelp(tubuDt[sel].map), name);
                else
#endif
                winMsgEntry(w, 0, help, name);
            } else {
                w->log.mapSel = -1;
                winMsgEntry(w, 0, "msg_menu_kiroku_map", 0);
            }
#ifdef TTYD_BACKEND_AURORA
            if (portJournalPinSaying()) {
                /* (a pin's change, for a moment: the place's name stays over it) */
                winMsgEntry(w, 0, "pc_menu_quests_pin", w->log.mapSel != -1 ? name : 0);
            }
            /* Music on the map (port/include/port/niceties.h): the place under the glove */
            portMapMusicPlace(w->log.mapSel != -1 ? tubuDt[w->log.mapSel].map : NULL);
#endif
#ifdef TTYD_BACKEND_AURORA
            /* a click (a tap) on the place already picked: A */
            if (pointed == 1 && w->log.mapSel != -1 && w->log.mapSel == old && portTravelOn() &&
                portTravelJournalOpen(w, tubuDt[w->log.mapSel].map)) {
                w->log.state = 19;
                break;
            }
#endif
            dx = keyGetStickX(0) / 8.0f;
            dy = keyGetStickY(0) / 8.0f;
            if (dx == 0.0f && dy == 0.0f) {
                if (keyGetButton(0) & PAD_BUTTON_LEFT) {
                    dx = -8.0f;
                } else if (keyGetButton(0) & PAD_BUTTON_RIGHT) {
                    dx = 8.0f;
                }
                if (keyGetButton(0) & PAD_BUTTON_UP) {
                    dy = 8.0f;
                } else if (keyGetButton(0) & PAD_BUTTON_DOWN) {
                    dy = -8.0f;
                }
            }
            if (dx == 0.0f && dy == 0.0f && w->log.mapSel != -1 LOG_AND_NOT_POINTED(pointed)) {
#ifdef TTYD_BACKEND_AURORA
                f32 tx, ty;
                logDotPos(w->log.mapSel, &tx, &ty);
                dx = LOG_MAP_W / 2.0f + tx - w->log.mapX;
                dy = 240.0f + ty - w->log.mapY;
#else
                dx = 304.0f + tubuDt[w->log.mapSel].x - w->log.mapX;
                dy = 240.0f + tubuDt[w->log.mapSel].y - w->log.mapY;
#endif
                dx *= 0.2f;
                dy *= 0.2f;
            }
#ifdef TTYD_BACKEND_AURORA
            if (dx == 0.0f && dy == 0.0f && sLogMapExtra != NULL LOG_AND_NOT_POINTED(pointed)) {
                f32 ex, ey;
                if (portRemakeWorldMapExtraPlace(sLogMapExtra, &ex, &ey)) {
                    dx = (LOG_MAP_W / 2.0f + ex - w->log.mapX) * 0.2f;
                    dy = (240.0f + ey - w->log.mapY) * 0.2f;
                }
            }
#endif
            w->log.mapX += dx;
            w->log.mapY += dy;
            if (w->log.mapX < 16.0f)
                w->log.mapX = 16.0f;
            if (w->log.mapY < 8.0f)
                w->log.mapY = 8.0f;
#ifdef TTYD_BACKEND_AURORA
            if (w->log.mapX >= LOG_MAP_W - 4.0f)
                w->log.mapX = LOG_MAP_W - 4.0f;
#else
            if (w->log.mapX >= 604.0f)
                w->log.mapX = 604.0f;
#endif
            if (w->log.mapY >= 468.0f)
                w->log.mapY = 468.0f;
            ix = w->log.mapX + w->log.scrollX - 230.0f;
            iy = w->log.mapY + w->log.scrollY - 120.0f;
            if (ix >= 166.0f)
                w->log.scrollX -= ix - 166.0f;
            if (ix <= -150.0f)
                w->log.scrollX -= 150.0f + ix;
            if (iy >= 80.0f)
                w->log.scrollY -= iy - 80.0f;
            if (iy <= -80.0f)
                w->log.scrollY -= 80.0f + iy;
            if (w->log.scrollX > 0.0f)
                w->log.scrollX = 0.0f;
            if (w->log.scrollY > 0.0f)
                w->log.scrollY = 0.0f;
#ifdef TTYD_BACKEND_AURORA
            if (w->log.scrollX < 460.0f - LOG_MAP_W)
                w->log.scrollX = 460.0f - LOG_MAP_W;
#else
            if (w->log.scrollX < -148.0f)
                w->log.scrollX = -148.0f;
#endif
            if (w->log.scrollY < -240.0f)
                w->log.scrollY = -240.0f;
#ifdef TTYD_BACKEND_AURORA
            logMapClamp(w);
#endif
            w->helpTgtX = -230.0f + w->log.scrollX + w->log.mapX;
            w->helpTgtY = -120.0f + w->log.scrollY + w->log.mapY;
            w->helpTgtX -= 24.0f;
            w->helpTgtY += 20.0f;
            break;
        case 11:
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 40;
                }
                w->log.menu[w->log.cursor].state = 20;
                w->log.state = 0;
                w->log.stoneTy = -480.0f;
                w->log.stoneTgtAlpha = 0.0f;
            } else if (w->dirRep & DEMO_STICK_LEFT) {
                w->log.stoneSel--;
                while (w->log.stoneSel < 0)
                    w->log.stoneSel += 7;
                w->log.stoneTgtRot = 51.42857f * w->log.stoneSel;
                while (w->log.stoneRot < w->log.stoneTgtRot)
                    w->log.stoneRot += 360.0f;
                psndSFXOn(SFX_NAME_WORD(0x209D6));
                psndSFXOn(SFX_NAME_WORD(0x20037));
            } else if (w->dirRep & DEMO_STICK_RIGHT) {
                w->log.stoneSel++;
                while (w->log.stoneSel > 6)
                    w->log.stoneSel -= 7;
                w->log.stoneTgtRot = 51.42857f * w->log.stoneSel;
                while (w->log.stoneRot > w->log.stoneTgtRot)
                    w->log.stoneRot -= 360.0f;
                psndSFXOn(SFX_NAME_WORD(0x209D6));
                psndSFXOn(SFX_NAME_WORD(0x20037));
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtY = w->helpTgtX = -50.0f;
#ifdef TTYD_BACKEND_AURORA
            {
                /* remake menus: the hand on the remake's page's own place (its Lct_C_), clear of the help window */
                f32 hx, hy;
                if (portRemakeLogStarsHand(&hx, &hy)) {
                    w->helpTgtX = hx - 16.0f;
                    w->helpTgtY = hy + 8.0f;
                }
            }
#endif
            if (w->log.stoneSel < w->log.stoneNum) {
                winMsgEntry(w, -1, itemDataTable[stone_tbl[w->log.stoneSel]].description, itemDataTable[stone_tbl[w->log.stoneSel]].name);
            } else {
                winMsgEntry(w, -1, "msg_menu_stone_none_help", "msg_menu_stone_none_name");
            }
            break;
        case 12:
            pages = (w->log.badge.num + 27) / 28;
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 40;
                }
                w->log.menu[w->log.cursor].state = 20;
                w->log.state = 0;
                w->log.badge.tx = 330.0f;
                w->log.badge.ty = -250.0f;
                w->log.badge.iconTx = -200.0f;
                w->log.badge.iconTy = -300.0f;
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                w->log.badge.idx--;
                if (w->log.badge.idx < 0)
                    w->log.badge.idx = 0;
                w->log.badge.cursor = w->log.badge.idx * 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                w->log.badge.idx++;
                if (w->log.badge.idx >= pages)
                    w->log.badge.idx = pages - 1;
                w->log.badge.cursor = w->log.badge.idx * 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_RIGHT) {
                if (w->log.badge.cursor % 7 < 6 && w->log.badge.cursor + 1 < w->log.badge.num)
                    w->log.badge.cursor++;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_LEFT) {
                if (w->log.badge.cursor % 7 > 0)
                    w->log.badge.cursor--;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_UP) {
                if ((s32)(w->log.badge.cursor - 7) >= 0 && w->log.badge.cursor - 7 < w->log.badge.num) {
                    w->log.badge.cursor -= 7;
                }
                w->log.badge.idx = w->log.badge.cursor / 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                if ((s32)(w->log.badge.cursor + 7) >= 0 && w->log.badge.cursor + 7 < w->log.badge.num) {
                    w->log.badge.cursor += 7;
                } else if (w->log.badge.cursor + (7 - w->log.badge.cursor % 7) < w->log.badge.num) {
                    w->log.badge.cursor = w->log.badge.num - 1;
                }
                w->log.badge.idx = w->log.badge.cursor / 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, 4, -310.0f, 150.0f);
                w->savedState = w->log.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->log.state = 1000;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtX = w->log.badge.cursor % 28 % 7 * 56 - 140;
            w->helpTgtY = 90 - w->log.badge.cursor % 28 / 7 * 56;
#ifdef TTYD_BACKEND_AURORA
            {
                /* remake menus: the hand on the remake's cell (Unit_List's Lct_C_) */
                f32 hx, hy;
                if (logRemakeHakoHand(w->log.badge.cursor, &hx, &hy)) {
                    w->helpTgtX = hx;
                    w->helpTgtY = hy;
                }
            }
#endif
            if (swGet(w->log.badgeIds[w->log.badge.cursor] + GSWF_BADGE_FOUND_BASE)) {
                winMsgEntry(w, -2, itemDataTable[w->log.badgeIds[w->log.badge.cursor] + BADGE_MIN].menu_description, itemDataTable[w->log.badgeIds[w->log.badge.cursor] + BADGE_MIN].name);
            } else {
                winMsgEntry(w, -2, "msg_menu_stone_none_help", "msg_menu_stone_none_name");
            }
            break;
        case 13:
            pages = (w->log.recipe.num + 27) / 28;
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 40;
                }
                w->log.menu[w->log.cursor].state = 20;
                w->log.state = 0;
                w->log.recipe.tx = 330.0f;
                w->log.recipe.ty = -250.0f;
                w->log.recipe.iconTx = -200.0f;
                w->log.recipe.iconTy = -300.0f;
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                w->log.recipe.idx--;
                if (w->log.recipe.idx < 0)
                    w->log.recipe.idx = 0;
                w->log.recipe.cursor = w->log.recipe.idx * 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                w->log.recipe.idx++;
                if (w->log.recipe.idx >= pages)
                    w->log.recipe.idx = pages - 1;
                w->log.recipe.cursor = w->log.recipe.idx * 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_RIGHT) {
                if (w->log.recipe.cursor % 7 < 6 && w->log.recipe.cursor + 1 < w->log.recipe.num)
                    w->log.recipe.cursor++;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_LEFT) {
                if (w->log.recipe.cursor % 7 > 0)
                    w->log.recipe.cursor--;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_UP) {
                if ((s32)(w->log.recipe.cursor - 7) >= 0 && w->log.recipe.cursor - 7 < w->log.recipe.num) {
                    w->log.recipe.cursor -= 7;
                }
                w->log.recipe.idx = w->log.recipe.cursor / 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                if ((s32)(w->log.recipe.cursor + 7) >= 0 && w->log.recipe.cursor + 7 < w->log.recipe.num) {
                    w->log.recipe.cursor += 7;
                } else if (w->log.recipe.cursor + (7 - w->log.recipe.cursor % 7) < w->log.recipe.num) {
                    w->log.recipe.cursor = w->log.recipe.num - 1;
                }
                w->log.recipe.idx = w->log.recipe.cursor / 28;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, 5, -310.0f, 150.0f);
                w->savedState = w->log.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->log.state = 1000;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtX = w->log.recipe.cursor % 28 % 7 * 56 - 140;
            w->helpTgtY = 90 - w->log.recipe.cursor % 28 / 7 * 56;
#ifdef TTYD_BACKEND_AURORA
            {
                /* remake menus: the hand on the remake's cell (Unit_List's Lct_C_) */
                f32 hx, hy;
                if (logRemakeHakoHand(w->log.recipe.cursor, &hx, &hy)) {
                    w->helpTgtX = hx;
                    w->helpTgtY = hy;
                }
            }
#endif
            if (swGet(WIN_RECIPE_COOKED_SW(w->log.recipeIds[w->log.recipe.cursor]))) {
                winMsgEntry(w, -2, itemDataTable[w->log.recipeIds[w->log.recipe.cursor] + WIN_RECIPE_MIN].menu_description, itemDataTable[w->log.recipeIds[w->log.recipe.cursor] + WIN_RECIPE_MIN].name);
            } else {
                winMsgEntry(w, -2, "msg_menu_stone_none_help", "msg_menu_stone_none_name");
            }
            break;
        case 14:
            pages = (w->log.enemyNum + 15) / 16;
#ifdef TTYD_BACKEND_AURORA
            {
                /* the Tattle Log's other logs (X and Y, or a click or tap on the strip): that book in this page's
                 * place, B there back here */
                const int to = portJournalSistersMain(w, PORT_SISTER_GAME);
                if (to == PORT_SISTER_PM64 || to == PORT_SISTER_CARDS) {
                    if (to == PORT_SISTER_PM64)
                        portPm64JournalOpen(w);
                    else
                        portCardsJournalOpen(w);
                    w->log.state = to == PORT_SISTER_PM64 ? 18 : 25;
                    sLogSister = TRUE;
                    break;
                }
            }
#endif
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                for (i = 0; i < w->log.count; i++) {
                    w->log.menu[i].state = 40;
                }
                w->log.menu[w->log.cursor].state = 20;
                w->log.state = 0;
                w->log.enemyTx = 320.0f;
                w->log.enemyTy = -240.0f;
            } else if (w->buttonRep & PAD_TRIGGER_L) {
                w->log.enemyPage--;
                if (w->log.enemyPage < 0)
                    w->log.enemyPage = 0;
                w->log.enemySel = w->log.enemyPage * 16;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonRep & PAD_TRIGGER_R) {
                w->log.enemyPage++;
                if (w->log.enemyPage >= pages)
                    w->log.enemyPage = pages - 1;
                w->log.enemySel = w->log.enemyPage * 16;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & (DEMO_STICK_LEFT | DEMO_STICK_RIGHT)) {
                if (w->log.enemySel % 16 < 8) {
                    w->log.enemySel += 8;
                } else {
                    w->log.enemySel -= 8;
                }
                if (w->log.enemySel >= w->log.enemyNum)
                    w->log.enemySel = w->log.enemyNum - 1;
                if (w->log.enemySel < 0)
                    w->log.enemySel = 0;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_UP) {
                if (w->log.enemySel % 8 == 0) {
                    w->log.enemySel -= 9;
                } else {
                    w->log.enemySel -= 1;
                }
                if (w->log.enemySel < 0)
                    w->log.enemySel = 0;
                w->log.enemyPage = w->log.enemySel / 16;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->dirRep & DEMO_STICK_DOWN) {
                if (w->log.enemySel % 8 == 7) {
                    w->log.enemySel += 9;
                } else {
                    w->log.enemySel += 1;
                }
                if (w->log.enemySel >= w->log.enemyNum)
                    w->log.enemySel = w->log.enemyNum - 1;
                w->log.enemyPage = w->log.enemySel / 16;
                psndSFXOn(SFX_NAME_WORD(0x20035));
            } else if (w->buttonTrg & PAD_BUTTON_A) {
                if (swGet(w->log.enemy[w->log.enemySel].id + GSWF_TATTLE_BASE)) {
                    psndSFXOn(SFX_NAME_WORD(0x20012));
                    w->log.state = 21;
                    w->log.mono = monosiriInit(w->log.enemy[w->log.enemySel].id, -60.0f, 150.0f);
#ifdef TTYD_BACKEND_AURORA
                    portTattleViewSet(1, w->log.enemy[w->log.enemySel].id);
#endif
                }
            } else if (w->buttonTrg & PAD_TRIGGER_Z) {
                winSortEntry(w, 6, -310.0f, 150.0f);
                w->savedState = w->log.state;
                psndSFXOn(SFX_NAME_WORD(0x20012));
                w->log.state = 1001;
            } else if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            w->helpTgtX = w->log.enemySel % 16 / 8 * 216 - 180;
            w->helpTgtY = 106 - w->log.enemySel % 16 % 8 * 24;
#ifdef TTYD_BACKEND_AURORA
            {
                /* remake menus: the hand left of the remake's row's number (its box's left, the row's middle) */
                float row[9];
                if (portRemakeLogEnemyRow(0.0f, 0.0f, w->log.enemySel % 16, row)) {
                    w->helpTgtX = row[0] - 16.0f;
                    w->helpTgtY = row[4] + 8.0f;
                }
            }
#endif
            if (swGet(w->log.enemy[w->log.enemySel].id + GSWF_TATTLE_BASE)) {
                winMsgEntry(w, 0, battleGetUnitMonosiriPtr(w->log.enemy[w->log.enemySel].id)->tattleLogTag, 0);
            } else {
                winMsgEntry(w, 0, "msg_menu_monosiri_enemy", 0);
            }
            break;
#ifdef TTYD_BACKEND_AURORA
        case 15: /* Paper Cut's Photos */
        case 16: /* and its Stats */
        case 17: /* and the randomizer's Tracker */
        case 18: /* and the Paper Mario 64 Tattle Log */
        case 19: /* and fast travel's rooms, from the map */
        case 23: /* and the Notes (the Quests and the Tracker in it) */
        case 24: /* and the Scrapbook */
        case 25: /* and the Tattle card players */
        {
            /* Paper Cut's pages: A, B, X and Y as the controller's own confirm, back and third
             * (port/include/port/menu_buttons.h) */
            const s32 trg = w->buttonTrg, rep = w->buttonRep;
            int r;
            w->buttonTrg = (s32)portMenuButtons(0, (unsigned)trg);
            w->buttonRep = (s32)portMenuButtons(0, (unsigned)rep);
            if (sLogSister && (w->log.state == 18 || w->log.state == 25)) {
                /* one of the Tattle Log's other logs: its strip turns to another, or back to the Tattle Log */
                const int to = portJournalSistersMain(w, w->log.state == 18 ? PORT_SISTER_PM64 : PORT_SISTER_CARDS);
                if (to >= 0) {
                    w->buttonTrg = trg;
                    w->buttonRep = rep;
                    if (to == PORT_SISTER_PM64) {
                        portPm64JournalOpen(w);
                        w->log.state = 18;
                    } else if (to == PORT_SISTER_CARDS) {
                        portCardsJournalOpen(w);
                        w->log.state = 25;
                    } else {
                        w->log.state = 14;
                        sLogSister = FALSE;
                    }
                    break;
                }
            }
            r = w->log.state == 15   ? portPhotoJournalMain(w)
                : w->log.state == 16 ? portStatsJournalMain(w)
                : w->log.state == 17 ? portTrackerJournalMain(w)
                : w->log.state == 19 ? portTravelJournalMain(w)
                : w->log.state == 23 ? portJournalNotesMain(w)
                : w->log.state == 24 ? portProgressHubMain(w)
                : w->log.state == 25 ? portCardsJournalMain(w)
                                     : portPm64JournalMain(w);
            if (w->log.state == 19) {
                portMapMusicPlace(NULL); /* (fast travel's pages: the place's music plays on, port/niceties.h) */
            }
            w->buttonTrg = trg;
            w->buttonRep = rep;
            switch (r) {
                case -2:
                    sLogSister = FALSE;
                    return -2;
                case -1:
                    if (w->log.state == 19) {
                        w->log.state = 10; /* back to the map */
                        break;
                    }
                    if (sLogSister && (w->log.state == 18 || w->log.state == 25)) {
                        w->log.state = 14; /* back to the Tattle Log's own page */
                        sLogSister = FALSE;
                        break;
                    }
                    for (i = 0; i < w->log.count; i++) {
                        w->log.menu[i].state = 40;
                    }
                    w->log.menu[w->log.cursor].state = 20;
                    w->log.state = 0;
                    break;
            }
            break;
        }
#endif
        case 21:
            if (w->buttonTrg & PAD_BUTTON_B) {
                psndSFXOn(SFX_NAME_WORD(0x20013));
                w->log.state = 22;
                monosiriClose(w->log.mono);
#ifdef TTYD_BACKEND_AURORA
                portTattleViewSet(0, 0);
#endif
            } else if (w->buttonTrg & PAD_BUTTON_START) {
#ifdef TTYD_BACKEND_AURORA
                portTattleViewSet(0, 0);
#endif
                monosiriExit(w->log.mono);
                return -2;
            } else {
#ifdef TTYD_BACKEND_AURORA
                portTattleViewInput(keyGetButton(0), w->buttonTrg, keyGetStickX(0), keyGetSubStickX(0));
                /* Guard notes (port/include/port/guard_notes.h): the moves seen, beside the card; Y or a click on
                   them turns their page */
                portGuardNotesCardInput((unsigned)w->buttonTrg);
                if (w->log.mono != NULL) {
                    portGuardNotesCard(w->log.mono->id, w->log.mono->x, w->log.mono->y, 0);
                }
#endif
                monosiriMain(w->log.mono);
            }
            break;
        case 22:
            if (monosiriCloseWait(w->log.mono)) {
                w->log.state = 14;
                monosiriExit(w->log.mono);
            } else {
                monosiriMain(w->log.mono);
            }
            break;
        case 1000:
        case 1001:
            if (!winSortWait(w)) {
                w->log.state = w->savedState;
            }
            if (w->buttonTrg & PAD_BUTTON_START) {
                return -2;
            }
            break;
    }
    return 0;
}

/**
 * Every frame: runs the entry buttons' slide animations (chosen one to the top-left, the rest off screen,
 * and back) and eases the map, Crystal Star, badge and recipe panels toward their targets.
 */
void PORT_HOOKABLE(winLogMain2)(WindowWork* w) {
    s32 i;

    for (i = 0; i < w->log.count; i++) {
        switch (w->log.menu[i].state) {
            case 10:
                w->log.menu[i].tx = 0.0f;
                w->log.menu[i].ty = 140.0f;
                w->log.menu[i].timer = 0;
                w->log.menu[i].state++;
                break;
            case 11:
                if (++w->log.menu[i].timer > 8) {
                    w->log.menu[i].tx = -160.0f;
                    w->log.menu[i].ty = 140.0f;
                    w->log.menu[i].timer = 0;
                    w->log.menu[i].state++;
                }
                break;
            case 20:
                w->log.menu[i].tx = 0.0f;
                w->log.menu[i].ty = 140.0f;
                w->log.menu[i].timer = 0;
                w->log.menu[i].state++;
                break;
            case 21:
                if (++w->log.menu[i].timer > 8) {
                    w->log.menu[i].tx = 0.0f;
                    w->log.menu[i].ty = LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * i + LOG_LIFT(w->log.count);
                    w->log.menu[i].timer = 0;
                    w->log.menu[i].state++;
                }
                break;
            case 30:
                w->log.menu[i].tx = 0.0f;
                w->log.menu[i].ty = -160.0f;
                w->log.menu[i].timer = 0;
                w->log.menu[i].state++;
                break;
            case 0:
            case 41:
                break;
            case 40:
                w->log.menu[i].tx = 0.0f;
                w->log.menu[i].ty = LOG_ROW(w->log.count) * w->log.count / 2.0f - LOG_ROW(w->log.count) * i + LOG_LIFT(w->log.count);
                w->log.menu[i].timer = 0;
                w->log.menu[i].state++;
                break;
        }
        w->log.menu[i].x += (w->log.menu[i].tx - w->log.menu[i].x) / FPS_EASE(8.0f);
        w->log.menu[i].y += (w->log.menu[i].ty - w->log.menu[i].y) / FPS_EASE(8.0f);
    }
    w->log.mapPanelX += (w->log.mapPanelTx - w->log.mapPanelX) / FPS_EASE_D(8.0, 8.0f);
    w->log.mapPanelY += (w->log.mapPanelTy - w->log.mapPanelY) / FPS_EASE_D(8.0, 8.0f);
    w->log.stoneX += (w->log.stoneTx - w->log.stoneX) / FPS_EASE_D(8.0, 8.0f);
    w->log.stoneY += (w->log.stoneTy - w->log.stoneY) / FPS_EASE_D(8.0, 8.0f);
    w->log.stoneAlpha += (w->log.stoneTgtAlpha - w->log.stoneAlpha) / FPS_EASE_D(8.0, 8.0f);
    w->log.stoneRot += (w->log.stoneTgtRot - w->log.stoneRot) / FPS_EASE(4.0f);
    w->log.badge.scrollTgt = w->log.badge.idx * 0xE8;
    w->log.badge.scroll += (w->log.badge.scrollTgt - w->log.badge.scroll) / FPS_EASE(6.0f);
    w->log.badge.x += (w->log.badge.tx - w->log.badge.x) / FPS_EASE(6.0f);
    w->log.badge.y += (w->log.badge.ty - w->log.badge.y) / FPS_EASE(6.0f);
    w->log.badge.iconX += (w->log.badge.iconTx - w->log.badge.iconX) / FPS_EASE(6.0f);
    w->log.badge.iconY += (w->log.badge.iconTy - w->log.badge.iconY) / FPS_EASE(6.0f);
    w->log.recipe.scrollTgt = w->log.recipe.idx * 0xE8;
    w->log.recipe.scroll += (w->log.recipe.scrollTgt - w->log.recipe.scroll) / FPS_EASE(6.0f);
    w->log.recipe.x += (w->log.recipe.tx - w->log.recipe.x) / FPS_EASE(6.0f);
    w->log.recipe.y += (w->log.recipe.ty - w->log.recipe.y) / FPS_EASE(6.0f);
    w->log.recipe.iconX += (w->log.recipe.iconTx - w->log.recipe.iconX) / FPS_EASE(6.0f);
    w->log.recipe.iconY += (w->log.recipe.iconTy - w->log.recipe.iconY) / FPS_EASE(6.0f);
}

static void mapGX(WindowWork* w, f32 x, f32 y);
static void monoshiriGX(WindowWork* w, f32 x, f32 y);

#ifdef TTYD_BACKEND_AURORA
/* The Notes entry's picture and name on its button (the button itself is the Photos' drawn alone, winLogDisp's first
 * pass), as Paper Cut's other entries have theirs (pause_settings_aurora.c's portQuestJournalButton: the same
 * places, sizes and colours; the chosen one lifted with its button): the mail, and "Notes" pale on a dark outline */
static void logOwnButtonName(f32 x, f32 y, int selected, s32 icon, const char* english) {
    const u8 k = selected ? 0xFF : 0x80;
    const GXColor c = {k, k, k, 0xFF};
    const GXColor dark = {(u8)(0x14 * k / 0xFF), (u8)(0x2C * k / 0xFF), (u8)(0x6E * k / 0xFF), 0xFF};
    const GXColor fill = {(u8)(0xF2 * k / 0xFF), (u8)(0xF4 * k / 0xFF), (u8)(0xFA * k / 0xFF), 0xFF};
    const char* name = portTrGame(english);
    const f32 bw = 224.0f, room = bw - 64.0f, label = 0.95f, o = 1.5f;
    f32 full, sx, tx, ty;
    int dx, dy;
    if (selected) {
        x -= 8.0f;
        y += gPortJournalSelLift;
    }
    winIconInit();
    winIconSet(icon, (Vec){x - bw / 2.0f + 28.0f, y - 1.0f, 0.0f}, (Vec){0.7f, 0.7f, 1.0f}, c);
    full = (f32)FontGetMessageWidth(name);
    sx = full * label > room ? room / full : label;
    tx = x - bw / 2.0f + 50.0f + (room - full * sx) / 2.0f;
    ty = y + 12.0f;
    winFontInit();
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            if (dx != 0 || dy != 0) {
                winFontSet((Vec){tx + dx * o, ty + dy * o, 0.0f}, (Vec){sx, label, label}, dark, "%s", name);
            }
        }
    }
    winFontSet((Vec){tx - o * 0.3f, ty, 0.0f}, (Vec){sx, label, label}, fill, "%s", name);
    winFontSet((Vec){tx + o * 0.3f, ty, 0.0f}, (Vec){sx, label, label}, fill, "%s", name);
    winFontSet((Vec){tx, ty, 0.0f}, (Vec){sx, label, label}, fill, "%s", name);
}
#endif

/**
 * Draws the Journal (menu slot idx): the map panel,
 * the Crystal Star carousel (positions the star effects with shadows),
 * the badge and recipe boxes with the selected icon (and found counts from the US release on),
 * the Tattle log list, and the entry buttons.
 */
void PORT_HOOKABLE(winLogDisp)(s32 camId, void* param, s32 idx) {
    static const GXColor kW = {0xFF, 0xFF, 0xFF, 0xFF};
    WindowWork* w = param;
    GXColor c1;
    GXColor c3;
    GXColor c2;
    Mtx m1;
    Mtx m2;
    f32 x;
    f32 y;
    s32 i;
    EffStarStoneWork* wk;

    c1 = kW;
    c2 = kW;
    c3 = kW;
    x = w->menu[idx].x;
    y = w->menu[idx].y;

#ifdef TTYD_BACKEND_AURORA
    /* remake menus: the front page and the pages the remake draws (Crystal Stars, the badge and recipe logs, the
     * Tattle log and its cards) on the remake's Journal sheet in the game's page's place; the map and Paper Cut's
     * pages keep the game's */
    if (!(w->log.state == 0 || (w->log.state >= 11 && w->log.state <= 14) ||
          (w->log.state >= 20 && w->log.state <= 22) || w->log.state == 1000 || w->log.state == 1001) ||
        !portRemakeLogSheetDisp(x, y))
#endif
    winBgGX(w, 4, x, y);
#ifdef TTYD_BACKEND_AURORA
    /* (fast travel's page, state 19, covers the map: the map's scroll and its rolls stuck out round it at the
       sides, playtest1); the special places' list is a window over the map, which stays behind it (rel1208b
       special_house) */
    if (y + w->log.mapPanelY > -480.0f && (w->log.state != 19 || !portTravelJournalCoversMap()))
#else
    if (y + w->log.mapPanelY > -480.0f)
#endif
    {
        mapGX(w, x + w->log.mapPanelX, y + w->log.mapPanelY);
    }
    if (y + w->log.stoneY > -480.0f) {
#ifdef TTYD_BACKEND_AURORA
        /* the carousel's middle and scale (the game's: its page's place, 1) */
        f32 scx = x + w->log.stoneX, scy = y + w->log.stoneY, rs = 1.0f;
        /* remake menus: the carousel where the remake's Crystal Stars page turns its stars, at its scale (slid as the
         * game's page comes up: 20 its place), the page round it; else the game's sky */
        if (!portRemakeLogStarsPlace(x + w->log.stoneX, y + w->log.stoneY - 20.0f, &scx, &scy, &rs)) {
            scx = x + w->log.stoneX;
            scy = y + w->log.stoneY;
            rs = 1.0f;
        }
        if (!portRemakeLogStarsDisp(scx, scy, logRemakeWord(1), (s32)w->log.stoneAlpha))
        {
            winTexInit(*w->res->data);
            winTexSet(0x24, (Vec){x + w->log.stoneX, y + w->log.stoneY, 0.0f}, (Vec){60.0f, 1.0f, 1.0f},
                      (GXColor){0xFF, 0xFF, 0xFF, w->log.stoneAlpha});
        }
        for (i = 0; i < 7; i++) {
            Vec v = {0.0f, 0.0f, 170.0f};
            PSMTXRotRad(m1, 'x', 0.43633232f);
            PSMTXRotRad(m2, 'y', 0.017453292f * (51.42857f * i - w->log.stoneRot));
            PSMTXMultVec(m2, &v, &v);
            PSMTXMultVec(m1, &v, &v);
            v.x *= rs;
            v.y *= rs;
            v.z *= rs;
#if VERSION >= VERSION_JP
            winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, v.x + scx, (v.y + scy) - 30.0f * rs, v.z, 1.0f);
#endif
            wk = w->log.eff[i]->userdata;
            wk->position.x = v.x + scx;
            wk = w->log.eff[i]->userdata;
            wk->position.y = 20.0f * rs + (v.y + scy);
            wk = w->log.eff[i]->userdata;
            wk->position.z = v.z;
#if VERSION <= VERSION_DEMO_JP
            winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, v.x + scx, (v.y + scy) - 30.0f * rs, v.z, 1.0f);
#endif
        }
#else
        {
            winTexInit(*w->res->data);
            winTexSet(0x24, (Vec){x + w->log.stoneX, y + w->log.stoneY, 0.0f}, (Vec){60.0f, 1.0f, 1.0f},
                      (GXColor){0xFF, 0xFF, 0xFF, w->log.stoneAlpha});
        }
        for (i = 0; i < 7; i++) {
            Vec v = {0.0f, 0.0f, 170.0f};
            PSMTXRotRad(m1, 'x', 0.43633232f);
            PSMTXRotRad(m2, 'y', 0.017453292f * (51.42857f * i - w->log.stoneRot));
            PSMTXMultVec(m2, &v, &v);
            PSMTXMultVec(m1, &v, &v);
#if VERSION >= VERSION_JP
            winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, v.x + (x + w->log.stoneX), (v.y + (y + w->log.stoneY)) - 30.0f, v.z, 1.0f);
#endif
            wk = w->log.eff[i]->userdata;
            wk->position.x = v.x + (x + w->log.stoneX);
            wk = w->log.eff[i]->userdata;
            wk->position.y = 20.0f + (v.y + (y + w->log.stoneY));
            wk = w->log.eff[i]->userdata;
            wk->position.z = v.z;
#if VERSION <= VERSION_DEMO_JP
            winKageGX(w, (GXColor){0x00, 0x00, 0x00, 0x80}, v.x + (x + w->log.stoneX), (v.y + (y + w->log.stoneY)) - 30.0f, v.z, 1.0f);
#endif
        }
#endif
#if VERSION >= VERSION_JP
        for (i = 0; i < 7; i++) {
            effStarStoneDraw(CAMERA_2D, w->log.eff[i]);
        }
#endif
#ifdef TTYD_BACKEND_AURORA
        /* remake menus: the page's title over the stars' tips, as the remake has it */
        portRemakeLogStarsTitle(scx, scy, logRemakeWord(1), (s32)w->log.stoneAlpha);
#endif
    }
    if (w->log.badge.x < 320.0f && w->log.badge.y > -240.0f) {
#ifdef TTYD_BACKEND_AURORA
        /* remake menus: the remake's list page (its preview in place of the game's icon box) */
        if (logRemakeHako(w, 0, x + w->log.badge.x, y + w->log.badge.y)) {
        } else
#endif
        {
        winHakoGX(w, 0, x + w->log.badge.x, y + w->log.badge.y);
#if VERSION >= VERSION_US
        {
            GXColor black;
            char buf[0x100];
            u16 width;

            black = (GXColor){0x00, 0x00, 0x00, 0xFF};
            winKirinukiGX(w, 0, (x + w->log.badge.iconX) - 50.0f, (y + w->log.badge.iconY) - 120.0f, 100.0f, 30.0f);
            sprintf(buf, (u32)gp->language != 0 ? "%d/%d" : "%d／%d", w->log.badge.page, w->log.badge.num);
            width = 0.75f * FontGetMessageWidth(buf);
            winFontInit();
            winFontSet((Vec){(f32)((100 - width) / 2) + ((x + w->log.badge.iconX) - 50.0f), (y + w->log.badge.iconY) - 128.0f, 0.0f},
                       (Vec){0.75f, 0.75f, 0.75f}, black, buf);
        }
#endif
        winTexInit(*w->res->data);
        winTexSet(0x95, (Vec){x + w->log.badge.iconX, y + w->log.badge.iconY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c2);
        if (swGet(w->log.badgeIds[w->log.badge.cursor] + GSWF_BADGE_FOUND_BASE)) {
            winIconInit();
            winIconSet(itemDataTable[w->log.badgeIds[w->log.badge.cursor] + BADGE_MIN].icon_id, (Vec){x + w->log.badge.iconX, (y + w->log.badge.iconY) - 4.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c2);
        }
        }
    }
    if (w->log.recipe.x < 320.0f && w->log.recipe.y > -240.0f) {
#ifdef TTYD_BACKEND_AURORA
        if (logRemakeHako(w, 1, x + w->log.recipe.x, y + w->log.recipe.y)) {
        } else
#endif
        {
        winHakoGX(w, 1, x + w->log.recipe.x, y + w->log.recipe.y);
#if VERSION >= VERSION_US
        {
            GXColor black;
            char buf[0x100];
            u16 width;

            black = (GXColor){0x00, 0x00, 0x00, 0xFF};
            winKirinukiGX(w, 0, (x + w->log.recipe.iconX) - 50.0f, (y + w->log.recipe.iconY) - 120.0f, 100.0f, 30.0f);
            sprintf(buf, (u32)gp->language != 0 ? "%d/%d" : "%d／%d", w->log.recipe.page, w->log.recipe.num);
            width = 0.75f * FontGetMessageWidth(buf);
            winFontInit();
            winFontSet((Vec){(f32)((100 - width) / 2) + ((x + w->log.recipe.iconX) - 50.0f), (y + w->log.recipe.iconY) - 128.0f, 0.0f},
                       (Vec){0.75f, 0.75f, 0.75f}, black, buf);
        }
#endif
        winTexInit(*w->res->data);
        winTexSet(0x96, (Vec){x + w->log.recipe.iconX, y + w->log.recipe.iconY, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c2);
        if (swGet(WIN_RECIPE_COOKED_SW(w->log.recipeIds[w->log.recipe.cursor]))) {
            winIconInit();
            winIconSet(itemDataTable[w->log.recipeIds[w->log.recipe.cursor] + WIN_RECIPE_MIN].icon_id, (Vec){x + w->log.recipe.iconX, (y + w->log.recipe.iconY) - 10.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c2);
        }
        }
    }
    if (w->log.state == 14 || (u32)(w->log.state - 20) <= 2 || w->log.state == 1001) {
        monoshiriGX(w, x - 170.0f, 130.0f + y);
    }
#ifdef TTYD_BACKEND_AURORA
    if (w->log.state == 15) {
        portPhotoJournalDisp(w, x, y);
    }
    if (w->log.state == 16) {
        portStatsJournalDisp(w, x, y);
    }
    if (w->log.state == 17) {
        portTrackerJournalDisp(w, x, y);
    }
    if (w->log.state == 18) {
        portPm64JournalDisp(w, x, y);
    }
    if (w->log.state == 19) {
        portTravelJournalDisp(w, x, y);
    }
    if (w->log.state == 23) {
        portJournalNotesDisp(w, x, y);
    }
    if (w->log.state == 14) {
        /* the Tattle Log's other logs: down the book's left edge; remake menus: along the remake's book's foot, from
         * its first row's left to the page arrow left of the sort hint */
        float row0[9], foot[3], sx, sy;
        foot[0] = foot[1] = foot[2] = 0.0f;
        if (portRemakeLogEnemyRow(x, y, 0, row0) && portRemakeLogEnemySort(x, y, &sx, &sy)) {
            foot[0] = row0[0];
            foot[1] = sx - 0.7f * FontGetMessageWidth(msgSearch("msg_menu_sort_narabikae")) - 96.0f;
            foot[2] = sy;
        }
        if (foot[1] - foot[0] >= 150.0f) { /* (room for three keys a finger can hit) */
            portJournalSistersDisp(w, x, y, PORT_SISTER_GAME, foot);
        } else {
            portJournalSistersDisp(w, x, y, PORT_SISTER_GAME, NULL);
        }
    } else if (sLogSister && (w->log.state == 18 || w->log.state == 25)) {
        portJournalSistersDisp(w, x, y, w->log.state == 18 ? PORT_SISTER_PM64 : PORT_SISTER_CARDS, NULL);
    }
    if (w->log.state == 25) {
        portCardsJournalDisp(w, x, y);
    }
    if (w->log.state == 24) {
        portProgressHubDisp(w, x, y);
    }
#endif
#ifdef TTYD_BACKEND_AURORA
    gPortJournalSelLift = LOG_SEL_LIFT(w->log.count);
    if (portRemakeLogOn()) {
        /* remake menus: the front page's entries as the remake's buttons on its grid; a page opened covers the page,
         * as the remake's do (none of the grid under it) */
        f32 bx, by, bw, bh;
        for (i = 0; w->log.state == 0 && i < w->log.count; i++) {
            if (logRemakePlace(w, i, &bx, &by, &bw, &bh)) {
                portRemakeLogButtonDisp(x + bx, y + by, bw, bh, logRemakeWord(w->log.menu[i].id), i == w->log.cursor);
            }
        }
        return;
    }
    if (w->log.state == 23 && portJournalNotesFullPage()) {
        return; /* (Notes shows a page as wide as the sheet, Your notes or the Message log: no entry button over it) */
    }
    gPortJournalPass = 1; /* (Paper Cut's entries: their buttons in this loop, their names after it, below) */
#endif
    for (i = 0; i < w->log.count; i++) {
#ifdef TTYD_BACKEND_AURORA
        if (w->log.menu[i].id == 5) {
            portPhotoJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 6) {
            portStatsJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 7) {
            portTrackerJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 8) {
            portPm64JournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 9) {
            portQuestJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 10) {
            portStoryRecapJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 12) {
            portCardsJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
        if (w->log.menu[i].id == 11 || w->log.menu[i].id == 13) {
            /* the Notes: the same button (the Photos' draws it alone in this pass), its picture and name below */
            portPhotoJournalButton(w, x + w->log.menu[i].x, y + w->log.menu[i].y, i == w->log.cursor);
            continue;
        }
#endif
        if (i == w->log.cursor) {
            winTexInit(*w->res->data);
            winTexSet(0xB5, (Vec){x + w->log.menu[i].x, y + w->log.menu[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x00, 0x00, 0x00, 0x80});
            winTexInit_x2(*w->res->data);
            winTexSet_x2(w->log.menu[i].id + 0x1F, 0xB5, (Vec){(x + w->log.menu[i].x) - 8.0f, LOG_SEL_LIFT(w->log.count) + (y + w->log.menu[i].y), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, c3);
        } else {
            winTexInit_x2(*w->res->data);
            winTexSet_x2(w->log.menu[i].id + 0x1F, 0xB5, (Vec){x + w->log.menu[i].x, y + w->log.menu[i].y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, (GXColor){0x80, 0x80, 0x80, 0xFF});
        }
    }
#ifdef TTYD_BACKEND_AURORA
    /* Paper Cut's entries' pictures and names, over every button (the entry below one hid its name's descenders) */
    gPortJournalPass = 2;
    for (i = 0; i < w->log.count; i++) {
        const f32 ex = x + w->log.menu[i].x, ey = y + w->log.menu[i].y;
        const int sel = i == w->log.cursor;
        switch (w->log.menu[i].id) {
        case 5: portPhotoJournalButton(w, ex, ey, sel); break;
        case 6: portStatsJournalButton(w, ex, ey, sel); break;
        case 7: portTrackerJournalButton(w, ex, ey, sel); break;
        case 8: portPm64JournalButton(w, ex, ey, sel); break;
        case 9: portQuestJournalButton(w, ex, ey, sel); break;
        case 10: portStoryRecapJournalButton(w, ex, ey, sel); break;
        case 11: logOwnButtonName(ex, ey, sel, itemDataTable[ITEM_DIAMOND_STAR].icon_id, "Progress"); break;
        case 12: portCardsJournalButton(w, ex, ey, sel); break;
        case 13: logOwnButtonName(ex, ey, sel, itemDataTable[ITEM_MAILBOX_SP].icon_id, "Notes"); break;
        default: break;
        }
    }
    gPortJournalPass = 0;
#endif
}

/**
 * Returns the world map texture for the story so far:
 * map0.tpl to map7.tpl, one step per chapter, each switching at that chapter's visit to Frankly's house.
 * Preloaded by winMain and loaded by the Journal map.
 */
const char* PORT_HOOKABLE(winGetMapTplName)(void) {
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG0_16_FRANKLYS_HOUSE)
        return "map0.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG1_31_FRANKLYS_HOUSE)
        return "map1.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG2_41_FRANKLYS_HOUSE)
        return "map2.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG3_51_FRANKLYS_HOUSE)
        return "map3.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG4_31_FRANKLYS_HOUSE)
        return "map4.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG5_61_FRANKLYS_HOUSE)
        return "map5.tpl";
    if (swByteGet(GSW_STORY_PROGRESS) < STORY_STG6_71_FRANKLYS_HOUSE)
        return "map6.tpl";
    return "map7.tpl";
}

double __fabs(double);
#ifndef TARGET_PC /* PC port: the host libc declares it */
/** Local fabs on the __fabs intrinsic, used for the map arrows' bobbing offset. */
static inline double fabs(double x) {
    return __fabs(x);
}
#endif

/**
 * Draws the world map panel: the scrolled map texture,
 * the route dots revealed so far (the hovered place blinks), the current chapter's goal icon,
 * Mario's marker at his location, the frame, and bobbing arrows on the sides that can still scroll.
 */
static void mapGX(WindowWork* w, f32 x, f32 y) {
    static f32 pos_tbl[7][2] = {
        {165.0f, 68.0f},
        {0.0f, 75.0f},
        {97.0f, 150.0f},
        {-139.0f, -33.0f},
        {41.0f, -163.0f},
        {211.0f, -91.0f},
        {-209.0f, 159.0f},
    };
    GXColor c2;
    GXColor c0;
    GXColor white = (c2 = (c0 = (GXColor){0xFF, 0xFF, 0xFF, 0xFF}));
    s32 tex;
    Mtx m;
    f32 top;
    f32 mx;
    f32 my;
    f32 s;
    f32 o;
    f32 scale;
    TubuDt* t;
    s32 i;
    s32 id;
    s32 k;
    s32 sw;
    AnimData* data;

#ifdef TTYD_BACKEND_AURORA
    mx = (LOG_MAP_W / 2.0f - 230.0f) + (x + w->log.scrollX);
#else
    mx = 74.0f + (x + w->log.scrollX);
#endif
    my = 120.0f + (y + w->log.scrollY);
#ifdef TTYD_BACKEND_AURORA
    if (w->mapRes && portRemakeWorldMapOn()) {
        /* Remake menus and windows: the remake's map, its places' discs and the rest (remake_worldmap.h), then
         * the game's goal icon, Mario and the pins where the remake's map has their places */
        static const char* const kGoal[7] = {"gon", "mri", "tou", "jin", "dou", "sin", "aji"};
        f32 px, py, ax0, ax1, ay0, ay1;
        top = 120.0f + y;
#ifdef TARGET_PC
        logScissor(((304.0f + x) - 230.0f) - 2.0f, (240.0f - top) - 2.0f, 0x1D0, 0xF4);
#else
        GXSetScissor(((304.0f + x) - 230.0f) - 2.0f, (240.0f - top) - 2.0f, 0x1D0, 0xF4);
#endif
        portRemakeWorldMapDisp(mx, my, w->log.mapSel != -1 ? tubuDt[w->log.mapSel].map : sLogMapExtra,
                               logPlaceShown, logPlaceDim);
        sw = swByteGet(GSW_STORY_PROGRESS);
        id = -1;
        k = -1;
        if (sw >= 0x13 && sw < 0x37) {
            id = ICON_197;
            k = 0;
        } else if (sw >= 0x41 && sw < 0x70) {
            id = ICON_198;
            k = 1;
        } else if (sw >= 0x79 && sw < 0xA4) {
            id = ICON_19A;
            k = 2;
        } else if (sw >= 0xAF && sw < 0xD5) {
            id = ICON_19C;
            k = 3;
        } else if (sw >= 0xDE && sw < 0x105) {
            id = ICON_19D;
            k = 4;
        } else if (sw >= 0x110 && sw < 0x152) {
            id = ICON_199;
            k = 5;
        } else if (sw >= 0x15C && sw < 0x175) {
            id = ICON_19B;
            k = 6;
        }
        if (id != -1 && portRemakeWorldMapPlace(kGoal[k], &px, &py)) {
            winIconInit();
            winIconSet(id, (Vec){mx + px, 45.0f + (my + py), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        if (w->log.pose != -1) {
            animPoseGetAnimPosePtr(w->mario.poseId);
            data = animPoseGetAnimDataPtr(w->mario.poseId);
            scale = 1.5f;
            if (w->flags & WIN_FLAG_8BIT_MARIO) {
                scale = 3.0f;
            }
            logDotPos(w->log.mapIdx, &px, &py);
            PSMTXTrans(m, mx + px, my + py, 0.0f);
            animPoseSetLocalTime(w->log.pose, gp->retraceCount % (s32)(data->loopInfo)[2]);
            animPoseMain(w->log.pose);
            portLuigiUpdate(PORT_LUIGI_LOG, w->log.pose, TRUE);
            animPoseDrawMtx(w->log.pose, m, 1, 0.0f, scale);
            animPoseDrawMtx(w->log.pose, m, 2, 0.0f, scale);
            animPoseDrawMtx(w->log.pose, m, 3, 0.0f, scale);
        }
        portJournalTroubleNotesDisp(mx, my); /* (the Troubles held: port/include/port/journal_quests.h) */
        portTreasureMapDisp(mx, my); /* (the weekly treasure map's X: treasure_maps_aurora.c) */
        portJournalPinsDisp(mx, my); /* (each pin moved onto the remake's map: journal_quests_aurora.c) */
        GXSetScissor(0, 0, 0x260, 0x1E0);
        /* the remake's map sheet's rim round the view (none in the set: no frame; the game's white lines are not
         * the remake's look) */
        portRemakeWorldMapFrame(x, y);
        /* the remake's arrows, bobbing as the game's while there is more map that way */
        s = fabs(2.0f * (f32)sin((f32)gp->retraceCount / 8.0f));
        portRemakeWorldMapScrollRange(&ax0, &ax1, &ay0, &ay1); /* (the map's ends: its painted part's) */
        o = ay0 == w->log.scrollY ? 0.0f : s;
        if (!portRemakeWorldMapArrow(0, x, top + o)) {
            winTexInit(*w->res->data);
            winTexSet(0xBD, (Vec){x, top + o, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        o = ax0 == w->log.scrollX ? 0.0f : s;
        if (!portRemakeWorldMapArrow(1, (220.0f + x) + o, y)) {
            winTexInit(*w->res->data);
            winTexSet(0xBC, (Vec){(220.0f + x) + o, y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        o = ay1 == w->log.scrollY ? 0.0f : s;
        if (!portRemakeWorldMapArrow(2, x, (y - 120.0f) - o)) {
            winTexInit(*w->res->data);
            winTexSet(0xBE, (Vec){x, (y - 120.0f) - o, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        o = ax1 == w->log.scrollX ? 0.0f : s;
        if (!portRemakeWorldMapArrow(3, (x - 220.0f) - o, y)) {
            winTexInit(*w->res->data);
            winTexSet(0xBB, (Vec){(x - 220.0f) - o, y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        if (w->log.state == 10) {
            portJournalPinHint(x, y); /* "{Y} Pin" */
            portTravelJournalSpecialTab(w, x, y); /* the special places' tab (port/include/port/special_places.h) */
            portTravelJournalHomeKey(w, x, y);    /* Warp home's "{Z} Rogueport" (port/include/port/niceties.h) */
        }
        return;
    }
#endif
    if (w->mapRes) {
        top = 120.0f + y;
#ifdef TARGET_PC
        logScissor(((304.0f + x) - 230.0f) - 2.0f, (240.0f - top) - 2.0f, 0x1D0, 0xF4);
#else
        GXSetScissor(((304.0f + x) - 230.0f) - 2.0f, (240.0f - top) - 2.0f, 0x1D0, 0xF4);
#endif
        winTexInit(*(TEXPalette**)w->mapRes->data);
        winTexSet(0, (Vec){mx, my, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winTexInit(*w->res->data);
        for (i = 0; i < sizeof(tubuDt) / sizeof(TubuDt); i++) {
            t = &tubuDt[i];
#if VERSION <= VERSION_DEMO_JP
            if (swByteGet(GSW_STORY_PROGRESS) < t->id)
                break;
            {
#else
            if (swByteGet(GSW_STORY_PROGRESS) >= t->id || tubuCheck(t->type)) {
#endif
                if (w->log.mapSel == i) {
                    winTexSet((tex = 0xBA, ((gp->retraceCount >> 4) & 1) ? tex = 0xB9 : 0, tex), (Vec){mx + t->x, my + t->y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
                } else {
#ifdef TTYD_BACKEND_AURORA /* fast travel: a place Mario has been in none of the rooms of, dark */
                    winTexSet(t->big ? 0xBA : 0xB8, (Vec){mx + t->x, my + t->y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                              t->big ? portTravelJournalDot(t->map, white) : white);
#else
                    winTexSet(t->big ? 0xBA : 0xB8, (Vec){mx + t->x, my + t->y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
#endif
                }
            }
        }
        sw = swByteGet(GSW_STORY_PROGRESS);
        id = -1;
        if (sw >= 0x13 && sw < 0x37) {
            id = ICON_197;
            k = 0;
        } else if (sw >= 0x41 && sw < 0x70) {
            id = ICON_198;
            k = 1;
        } else if (sw >= 0x79 && sw < 0xA4) {
#if VERSION <= VERSION_DEMO_JP
            id = ICON_199;
#else
            id = ICON_19A;
#endif
            k = 2;
        } else if (sw >= 0xAF && sw < 0xD5) {
#if VERSION <= VERSION_DEMO_JP
            id = ICON_19A;
#else
            id = ICON_19C;
#endif
            k = 3;
        } else if (sw >= 0xDE && sw < 0x105) {
#if VERSION <= VERSION_DEMO_JP
            id = ICON_19B;
#else
            id = ICON_19D;
#endif
            k = 4;
        } else if (sw >= 0x110 && sw < 0x152) {
#if VERSION <= VERSION_DEMO_JP
            id = ICON_19C;
#else
            id = ICON_199;
#endif
            k = 5;
        } else if (sw >= 0x15C && sw < 0x175) {
#if VERSION <= VERSION_DEMO_JP
            id = ICON_19D;
#else
            id = ICON_19B;
#endif
            k = 6;
        }
        if (id != -1) {
            winIconInit();
            winIconSet(id, (Vec){mx + pos_tbl[k][0], 45.0f + (my + pos_tbl[k][1]), 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        }
        if (w->log.pose != -1) {
            animPoseGetAnimPosePtr(w->mario.poseId);
            data = animPoseGetAnimDataPtr(w->mario.poseId);
            scale = 1.5f;
            if (w->flags & WIN_FLAG_8BIT_MARIO) {
                scale = 3.0f;
            }
            PSMTXTrans(m, mx + tubuDt[w->log.mapIdx].x, my + tubuDt[w->log.mapIdx].y, 0.0f);
            animPoseSetLocalTime(w->log.pose, gp->retraceCount % (s32)(data->loopInfo)[2]);
            animPoseMain(w->log.pose);
#ifdef TARGET_PC
            portLuigiUpdate(PORT_LUIGI_LOG, w->log.pose, TRUE);
#endif
            animPoseDrawMtx(w->log.pose, m, 1, 0.0f, scale);
            animPoseDrawMtx(w->log.pose, m, 2, 0.0f, scale);
            animPoseDrawMtx(w->log.pose, m, 3, 0.0f, scale);
        }
#ifdef TTYD_BACKEND_AURORA
        /* the file's map pins (port/include/port/journal_quests.h), over Mario's marker: one put where he stands
         * was hidden behind him; the weekly treasure map's X under them */
        portJournalTroubleNotesDisp(mx, my);
        portTreasureMapDisp(mx, my);
        portJournalPinsDisp(mx, my);
#endif
        GXSetScissor(0, 0, 0x260, 0x1E0);
        winTexInit(*w->res->data);
        winTexSet(0xBF, (Vec){(x - 230.0f) - 4.0f, y, 0.0f}, (Vec){1.0f, 32.0f, 1.0f}, white);
        winTexSet(0xBF, (Vec){4.0f + (230.0f + x), y, 0.0f}, (Vec){1.0f, 32.0f, 1.0f}, white);
        winTexSet(0xBF, (Vec){x, 4.0f + top, 0.0f}, (Vec){59.5f, 1.0f, 1.0f}, white);
        winTexSet(0xBF, (Vec){x, (y - 120.0f) - 4.0f, 0.0f}, (Vec){59.5f, 1.0f, 1.0f}, white);
        s = fabs(2.0f * (f32)sin((f32)gp->retraceCount / 8.0f));
        winTexInit(*w->res->data);
        o = -240.0f == w->log.scrollY ? 0.0f : s;
        winTexSet(0xBD, (Vec){x, top + o, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        o = -148.0f == w->log.scrollX ? 0.0f : s;
        winTexInit(*w->res->data);
        winTexSet(0xBC, (Vec){(220.0f + x) + o, y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        o = 0.0f == w->log.scrollY ? 0.0f : s;
        winTexInit(*w->res->data);
        winTexSet(0xBE, (Vec){x, (y - 120.0f) - o, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        o = 0.0f == w->log.scrollX ? 0.0f : s;
        winTexInit(*w->res->data);
        winTexSet(0xBB, (Vec){(x - 220.0f) - o, y, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
#ifdef TTYD_BACKEND_AURORA
        if (w->log.state == 10) {
            portJournalPinHint(x, y); /* "{Y} Pin" */
            portTravelJournalSpecialTab(w, x, y); /* the special places' tab (port/include/port/special_places.h) */
            portTravelJournalHomeKey(w, x, y);    /* Warp home's "{Z} Rogueport" (port/include/port/niceties.h) */
        }
#endif
    }
}

/**
 * Draws the Tattle log page: the known/total count,
 * 16 entries in two columns with their log numbers (unknown enemies as "???",
 * Doopliss as "?" until his name is guessed), page arrows and the Z sort hint.
 */
static void monoshiriGX(WindowWork* w, f32 x, f32 y) {
    GXColor k1;
    GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
    GXColor k2;
    char buf[256];
    char num[32];
    s32 i;
    u16 tw;
    const char* msg;
    const char* name;
    TattleEntry* te;
    f32 fw;
    f32 ix;
#ifdef TTYD_BACKEND_AURORA
    int remakeRows; /* the names on the remake's rows (portRemakeLogEnemyRow) */
    float remakeRow[9];
#endif

    k1 = (GXColor){0x00, 0x00, 0x00, 0xFF};
    k2 = k1;
#ifdef TTYD_BACKEND_AURORA
    remakeRows = 0;
    {
        /* remake menus: the remake's Tattle log sheet at the pages' scale (the menu's place 170 right and 130 down of
         * here), its title, the known count at its total, the page marks, the chosen name's glow; the names on its
         * rows (Lct_EnemyNum01-16) */
        char total[32];
        const s32 pages = (w->log.enemyNum + 15) / 16;
        sprintf(total, (u32)gp->language != 0 ? "%d/%d" : "%d／%d", w->log.enemyKnown, w->log.enemyNum);
        if (portRemakeLogEnemyDisp(x + 170.0f, y - 130.0f, logRemakeWord(4), total, pages, w->log.enemyPage)) {
            const s32 i0 = w->log.enemySel - w->log.enemyPage * 16;
            float row[9];
            remakeRows = portRemakeLogEnemyRow(x + 170.0f, y - 130.0f, 0, row);
            if (i0 >= 0 && i0 < 16 && w->log.state == 14) {
                if (remakeRows && portRemakeLogEnemyRow(x + 170.0f, y - 130.0f, i0, row)) {
                    portRemakeLogEnemyGlow(row[6], row[7], row[4], row[8]);
                } else {
                    portRemakeLogEnemyGlow((24.0f + x) - 10.0f + (i0 / 8) * 216, (24.0f + x) + 196.0f + (i0 / 8) * 216,
                                           (y - 25.0f) - (i0 % 8) * 24, 24.0f);
                }
            }
            goto names;
        }
    }
#endif
    winBookGX(w, 1, x, y);
    winKirinukiGX(w, 0, x - 110.0f, y - 160.0f, 100.0f, 50.0f);
    msg = msgSearch("msg_menu_monosiri_kazu");
    tw = 0.75f * FontGetMessageWidth(msg);
#if VERSION >= VERSION_US
    if (tw > 80.0f) {
        tw = tw * (80.0f / tw);
    }
#endif
    winFontInit();
#if VERSION >= VERSION_US
    winFontSetWidth((Vec){(x - 108.0f) + (100 - tw) / 2, y - 166.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k1, 80.0f, msg);
    sprintf(buf, (u32)gp->language != 0 ? "%d/%d" : "%d／%d", w->log.enemyKnown, w->log.enemyNum);
#else
    winFontSet((Vec){(x - 108.0f) + (100 - tw) / 2, y - 166.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k1, msg);
    sprintf(buf, "%d／%d", w->log.enemyKnown, w->log.enemyNum);
#endif
    tw = 0.75f * FontGetMessageWidth(buf);
    winFontSet((Vec){(x - 108.0f) + (100 - tw) / 2, y - 184.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k1, buf);
#ifdef TTYD_BACKEND_AURORA
names:
#endif
    winFontInit();
    for (i = 0; i < 16; i++) {
        s32 id;
        id = w->log.enemy[w->log.enemyPage * 16 + i].id;
        te = battleGetUnitMonosiriPtr(id);
        if (w->log.enemyPage * 16 + i >= w->log.enemyNum)
            break;
        if (swGet(id + GSWF_TATTLE_BASE)) {
#if VERSION >= VERSION_JP
            if (id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || id == UNIT_DOOPLISS_CHAPTER8) {
                if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
                    name = msgSearch("btl_un_hatena");
                } else {
                    name = msgSearch("btl_un_rampell");
                }
            } else
#endif
            {
                name = msgSearch(te->enemyTag);
            }
        } else {
#if VERSION >= VERSION_US
            name = (u32)gp->language != 0 ? "???" : "？？？";
#else
            name = "？？？";
#endif
        }
#ifdef TTYD_BACKEND_AURORA
        if (remakeRows && portRemakeLogEnemyRow(x + 170.0f, y - 130.0f, i, remakeRow)) {
            /* remake menus: the number ending at its box's right, the name in its box (narrowed to fit), the letters
             * as the game's are to its rows */
            const f32 sc = 0.75f * remakeRow[5] / 24.0f;
            const f32 ty = remakeRow[4] + 12.0f * sc;
#if VERSION >= VERSION_US
            sprintf(num, (u32)gp->language != 0 ? "%d." : "%d．", enemy_monoshiri_sort_table[id]);
#else
            sprintf(num, "%d．", enemy_monoshiri_sort_table[id]);
#endif
            fw = sc * (f32)FontGetMessageWidth(num);
            winFontSet((Vec){remakeRow[1] - fw, ty, 0.0f}, (Vec){sc, sc, sc}, k2, "%s", num);
            fw = sc * (f32)FontGetMessageWidth(name);
            winFontSet((Vec){remakeRow[2], ty, 0.0f},
                       (Vec){fw > remakeRow[3] && remakeRow[3] > 0.0f ? sc * remakeRow[3] / fw : sc, sc, sc}, k2, "%s",
                       name);
            continue;
        }
#endif
#if VERSION >= VERSION_US
        sprintf(num, (u32)gp->language != 0 ? "%d. " : "%d．", enemy_monoshiri_sort_table[id]);
        winFontSetWidth((Vec){((24.0f + x) - 5.0f) + (i / 8) * 216, (y - 16.0f) - (i % 8) * 24, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k2, 40.0f, num);
        winFontSetWidth((Vec){(56.0f + x) + (i / 8) * 216, (y - 16.0f) - (i % 8) * 24, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k2, 145.0f, name);
#else
        sprintf(num, "%d．", enemy_monoshiri_sort_table[id]);
        winFontSet((Vec){((24.0f + x) - 5.0f) + (i / 8) * 216, (y - 16.0f) - (i % 8) * 24, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k2, num);
        winFontSet((Vec){(56.0f + x) + (i / 8) * 216, (y - 16.0f) - (i % 8) * 24, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, k2, name);
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    {
        /* the page arrows: the game's column right of its book; remake menus: on the remake's book (outside its
         * sheet on a phone, over the touch buttons, at the game's), the up one on the right page's first row's
         * right end, the down one left of the sort hint at the book's foot */
        f32 upX = WIN_LOG_ARROWS_X(x, y), upY = y, dnX = upX, dnY = y - 240.0f;
        float r8[9], sx, sy;
        if (remakeRows && portRemakeLogEnemyRow(x + 170.0f, y - 130.0f, 8, r8) &&
            portRemakeLogEnemySort(x + 170.0f, y - 130.0f, &sx, &sy)) {
            upX = r8[7] - 16.0f;
            upY = r8[4] - 0.25f * r8[5];
            dnX = sx - 0.7f * FontGetMessageWidth(msgSearch("msg_menu_sort_narabikae")) - 72.0f;
            dnY = sy;
        }
        if (w->log.enemyPage > 0) {
            winTexInit(*w->res->data);
            winTexSet(0x17, (Vec){upX, 18.0f + upY, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
            winIconInit();
            winIconSet(ICON_07E, (Vec){upX, upY, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
        }
        if (w->log.enemyPage < (w->log.enemyNum + 15) / 16 - 1) {
            winTexInit(*w->res->data);
            winTexSet(0x17, (Vec){dnX, dnY - 15.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
            winIconInit();
            winIconSet(ICON_080, (Vec){dnX, dnY, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
        }
    }
#else
    if (w->log.enemyPage > 0) {
        winTexInit(*w->res->data);
        winTexSet(0x17, (Vec){WIN_LOG_ARROWS_X(x, y), 18.0f + y, 0.0f}, (Vec){-1.0f, -1.0f, -1.0f}, white);
        winIconInit();
        winIconSet(ICON_07E, (Vec){WIN_LOG_ARROWS_X(x, y), y, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
    if (w->log.enemyPage < (w->log.enemyNum + 15) / 16 - 1) {
        winTexInit(*w->res->data);
        winTexSet(0x17, (Vec){WIN_LOG_ARROWS_X(x, y), (y - 15.0f) - 240.0f, 0.0f}, (Vec){1.0f, 1.0f, 1.0f}, white);
        winIconInit();
        winIconSet(ICON_080, (Vec){WIN_LOG_ARROWS_X(x, y), y - 240.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
    }
#endif
    {
        const char* msg;
        msg = msgSearch("msg_menu_sort_narabikae");
        fw = 0.7f * FontGetMessageWidth(msg);
        winFontInit();
        ix = x + (420.0f - fw);
#ifdef TTYD_BACKEND_AURORA
        {
            /* remake menus: the hint ending where the remake's sheet has it (Txt_Sort_Keyassign), as the badge and
             * recipe logs' does: at the game's place it fell under the help box on a phone */
            float sx, sy = y - 220.0f; /* (the icon's middle; the words 10 over it) */
            if (remakeRows && portRemakeLogEnemySort(x + 170.0f, y - 130.0f, &sx, &sy)) {
                ix = sx - fw;
            }
            winFontSet((Vec){ix, sy + 10.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, k1, msg);
            winIconInit();
            winIconSet(ICON_217, (Vec){ix - 30.0f, sy, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
        }
#else
        winFontSet((Vec){ix, y - 210.0f, 0.0f}, (Vec){0.7f, 0.7f, 0.7f}, k1, msg);
        winIconInit();
        winIconSet(ICON_217, (Vec){ix - 30.0f, y - 220.0f, 0.0f}, (Vec){0.6f, 0.6f, 0.6f}, white);
#endif
    }
}

/**
 * Creates a Tattle card for enemy kind id that slides in to (x, y).
 * Used by the Journal's Tattle log and by Goombella's Tattle in battle;
 * drive it with monosiriMain, monosiriClose/CloseWait and monosiriExit.
 */
MonosiriWork* PORT_HOOKABLE(monosiriInit)(s32 id, f32 x, f32 y) {
    MonosiriWork* m = _mapAlloc(sizeof(MonosiriWork));
    memset(m, 0, sizeof(MonosiriWork));
    m->state = 0;
    m->id = id;
    m->x = x;
    m->y = y;
    m->curX = 500.0f;
    m->curY = -300.0f;
#if VERSION >= VERSION_JP
    m->alpha = 0;
    m->pose1 = -1;
    m->pose2 = -1;
#endif
    return m;
}

/**
 * Per-frame Tattle card update: loads win.tpl and mono.dat (per-enemy framing), allocates the portrait buffer,
 * loads the enemy's model (plus Smorg's extra part model) and fades it in,
 * registers capture and the card's draw, and slides the card toward its target (off screen once closing).
 */
void PORT_HOOKABLE(monosiriMain)(MonosiriWork* m) {
    s32 group = gp->inBattle ? 1 : 0;
#if VERSION >= VERSION_US
    const char* lang[6] = {"jp", "us", "ge", "fr", "sp", "it"};
#else
    const char* lang[2] = {"jp", "us"};
#endif

    GXTexObj tex;
    TattleEntry* t;
    if (!m)
        return;
    switch (m->state) {
        case 0:
            if (!fileAsyncf(4, NULL, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), lang[gp->language]))
                break;
#if VERSION >= VERSION_US
            if (!fileAsyncf(0, NULL, "%s/w/%s/mono.dat", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us"))
                break;
#else
            if (!fileAsyncf(0, NULL, WIN_DIR "jp/mono.dat", getMarioStDvdRoot()))
                break;
#endif
            m->file1 = fileAllocf(4, WIN_DIR "%s/win.tpl", getMarioStDvdRoot(), lang[gp->language]);
#if VERSION >= VERSION_US
            m->file2 = fileAllocf(0, "%s/w/%s/mono.dat", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
            m->file2 = fileAllocf(0, WIN_DIR "jp/mono.dat", getMarioStDvdRoot());
#endif
            m->state++;
#if VERSION <= VERSION_DEMO_JP
            m->alpha = 0;
            m->pose1 = -1;
            m->pose2 = -1;
#endif
            TEXGetGXTexObjFromPalette(*(TEXPalette**)m->file1->data, &tex, 0x37);
            m->smart = smartAlloc(GXGetTexBufferSize(GXGetTexObjWidth(&tex), GXGetTexObjHeight(&tex), 5, 0, 0), 0);
            break;
        case 1:
            t = battleGetUnitMonosiriPtr(m->id);
#ifdef TTYD_BACKEND_AURORA
            {
                /* a Super Paper Mario enemy of this battle (port/include/port/spm_foes.h): its own model on the card,
                   standing, not its host's */
                const char* spmModel;
                const char* spmAnim;
                if (portSpmFoesTattleModel(m->id, &spmModel, &spmAnim)) {
                    if (!animGroupBaseAsync(spmModel, group, NULL))
                        break;
                    m->alpha += 20;
                    if (m->alpha > 255)
                        m->alpha = 255;
                    if (m->pose1 == -1) {
                        m->pose1 = animPoseEntry(spmModel, group);
                        animPoseSetAnim(m->pose1, spmAnim, 1);
                        animPoseMain(m->pose1);
                        dispEntry(2, 0.0f, 6, capture, m);
                    }
                    break;
                }
            }
#endif
            if (!animGroupBaseAsync(t->modelName, group, NULL))
                break;
            if (m->id == UNIT_SMORG && !animGroupBaseAsync("c_n_moa_a", group, NULL))
                break;
            m->alpha += 20;
            if (m->alpha > 255)
                m->alpha = 255;
            if (m->pose1 == -1) {
                if (m->id == UNIT_SMORG) {
                    m->pose1 = animPoseEntry(t->modelName, group);
                    animPoseSetAnim(m->pose1, t->poseName, 1);
                    animPoseWorldPositionEvalOn(m->pose1);
                    animPoseMain(m->pose1);
                    m->pose2 = animPoseEntry("c_n_moa_a", group);
                    animPoseSetAnim(m->pose2, "S_1", 1);
                    animPoseMain(m->pose2);
                } else {
                    m->pose1 = animPoseEntry(t->modelName, group);
                    animPoseSetAnim(m->pose1, t->poseName, 1);
                    animPoseMain(m->pose1);
                }
                dispEntry(2, 0.0f, 6, capture, m);
            }
            break;
        case 2:
            m->x = 600.0f;
            m->y = -400.0f;
            break;
    }
#ifdef TTYD_BACKEND_AURORA
    /* the Tattle log's model viewer (port/include/port/tattle_view.h): drawn anew each frame, playing */
    if (m->state == 1 && m->pose1 != -1 && m->alpha >= 255 && portTattleViewOn()) {
        animPoseMain(m->pose1);
        dispEntry(2, 0.0f, 6, capture, m);
    } else if (m->state == 1 && m->pose1 != -1 && m->retake) {
        /* (capture: the picture wasn't whole, some of its draws' pipelines still building) */
        m->retake = 0;
        dispEntry(2, 0.0f, 6, capture, m);
    }
#endif
    m->curX += (m->x - m->curX) / FPS_EASE(6.0f);
    m->curY += (m->y - m->curY) / FPS_EASE(6.0f);
    if (m->state > 0) {
        dispEntry(8, 0.0f, 0, monosiri_disp, m);
    }
#ifdef TTYD_BACKEND_AURORA
    if (m->state == 1) {
        portTattleCardShown(m, m->id, m->x, m->y, m->curX, m->curY, m->alpha); /* (tests: $TTYD_TATTLE_SHOT) */
    }
#endif
}

/** Starts the Tattle card sliding off screen. */
void PORT_HOOKABLE(monosiriClose)(MonosiriWork* m) {
    if (m) {
        m->state = 2;
    }
}

/** TRUE once the closing Tattle card is off screen (or there is no card). */
BOOL PORT_HOOKABLE(monosiriCloseWait)(MonosiriWork* m) {
    if (!m)
        return TRUE;
    if (m->curX > 500.0f && m->curY < -300.0f)
        return TRUE;
    return FALSE;
}

/** Frees a Tattle card: its files, models, portrait buffer and the work itself. */
void PORT_HOOKABLE(monosiriExit)(MonosiriWork* m) {
    // The release versions also reset each field after freeing it and check smart before freeing it
#if VERSION <= VERSION_DEMO_JP
    if (m) {
        if (m->file1) {
            fileFree(m->file1);
        }
        if (m->file2) {
            fileFree(m->file2);
        }
        if (m->pose1 != -1) {
            animPoseRelease(m->pose1);
        }
        if (m->pose2 != -1) {
            animPoseRelease(m->pose2);
        }
        smartFree(m->smart);
        _mapFree(m);
    }
#else
    if (m) {
        if (m->file1) {
            fileFree(m->file1);
            m->file1 = NULL;
        }
        if (m->file2) {
            fileFree(m->file2);
            m->file2 = NULL;
        }
        if (m->pose1 != -1) {
            animPoseRelease(m->pose1);
            m->pose1 = -1;
        }
        if (m->pose2 != -1) {
            animPoseRelease(m->pose2);
            m->pose2 = -1;
        }
        if (m->smart) {
            smartFree(m->smart);
            m->smart = NULL;
        }
        _mapFree(m);
    }
#endif
}

typedef struct MonoDat {
    s32 id;
    f32 x;
    f32 y;
    f32 scale;
} MonoDat;

/* header of the monosiri position file (file2): entry table pointer, then its size in bytes */
typedef struct MonoDatFile {
    MonoDat* entries; // 0x0
    u32 size;         // 0x4
} MonoDatFile;

/**
 * Renders the Tattle card's enemy portrait off screen:
 * frames the model's bounding box (adjusted by its mono.dat entry), draws it,
 * and copies the result into the card's RGB5A3 texture buffer.
 * For Smorg (unit 0x6B) it also draws 500 small parts scattered along the body's chains.
 */
static void capture(CameraId camera, void* param) {
    MonosiriWork* m = param;
    AnimData* data;
    Vec min;
    Vec max;
    CameraEntry bak;
    Mtx44 pm;
    Mtx view;
    Mtx t;
    Mtx sm;
    Mtx t2;
    GXTexObj tex;
    f32 vp[6];
    f32 proj[7];
    Vec v2;
    Vec v1;
    u16 bb0, bb1, bb2, bb3;
    u32 sx, sy, sw, sh;
    f32 cx;
    f32 cy;
    f32 dist;
    f32 tx, ty, s;
    f32 f;
    u16 tw;
    u16 th;
    s32 i;
    MonoDat* e;
    s32 n;
    Vec* gpos;
    s32* cnt;
    s32* idx;
    Vec* a;
    Vec* b;
    s32 k;

    data = animPoseGetAnimDataPtr(m->pose1);
    min = (Vec){data->bboxMin.x, data->bboxMin.y, data->bboxMin.z};
    max = (Vec){data->bboxMax.x, data->bboxMax.y, data->bboxMax.z};
    cx = (max.x + min.x) / 2.0f;
    cy = (max.y + min.y) / 2.0f;
    GXGetViewportv(vp);
    GXGetProjectionv(proj);
    GXGetScissor(&sx, &sy, &sw, &sh);
    TEXGetGXTexObjFromPalette(*(TEXPalette**)m->file1->data, &tex, 0x37);
    tw = GXGetTexObjWidth(&tex);
    th = GXGetTexObjHeight(&tex);
    GXSetViewport(0.0f, 0.0f, tw, th, 0.0f, 1.0f);
    GXSetScissor(1, 1, tw - 2, th - 2);
#ifdef TTYD_BACKEND_AURORA
    /* The picture is taken once and kept while the card shows: its draws wait for their pipelines whatever
       no_pop_in says (a phone skipped them and the card's frame was empty), and it is taken again next frame while
       any was still building (a frame's waits have a budget: a phone's is a tenth of a second) */
    portDrawsWaitBegin();
    if (portTattleViewOn()) {
        /* the model viewer: zoomed in, the model (and the card's soft edge round it) stays inside the frame */
        unsigned int kx, ky, kw, kh;
        portTattleViewScissor(tw, th, &kx, &ky, &kw, &kh);
        GXSetScissor(kx, ky, kw, kh);
    }
    if (portPm64TattleCapture(m->id, m->pose1, tw, th)) {
        /* a Paper Mario 64 enemy or boss: its sprite from the ROM, not its host's (or stand-in's) model */
        goto pm64_drawn;
    }
    if (!portTattleViewOn() && portRemakeTattleCapture(m->id, tw, th)) {
        /* the Switch remake's picture of this enemy (Remake icons: port/include/port/remake_icons.h) */
        goto pm64_drawn;
    }
#endif
    C_MTXPerspective(pm, 25.0f, 1.2666667f, 1.0f, 1000.0f);
    GXSetProjection(pm, GX_PERSPECTIVE);
    if ((max.x - min.x) / tw > (max.y - min.y) / th) {
        dist = (max.x - cx) / (f32)tan(0.21816615760326385);
    } else {
        dist = ((608.0f * (max.y - cy)) / 480.0f) / (f32)tan(0.21816615760326385);
    }
#ifdef TTYD_BACKEND_AURORA
    if (portTattleViewOn()) {
        f32 yaw, zoom;
        portTattleViewGet(&yaw, &zoom);
        dist /= zoom;
    }
#endif
    C_MTXLookAt(view, &(Vec){cx, cy, dist}, &(Vec){0.0f, 1.0f, 0.0f}, &(Vec){cx, cy, 0.0f});
    n = ((MonoDatFile*)m->file2->data)->size / sizeof(MonoDat);
    e = ((MonoDatFile*)m->file2->data)->entries;
#ifdef TARGET_PC
    /* PC port: w/jp/mono.dat is a raw file (shared, movable): it stays big-endian */
    for (i = 0; i < n; i++, e++) {
        if ((s32)portBE32(&e->id) == m->id) break;
    }
#ifdef TTYD_BACKEND_AURORA
    if (i < n && strncmp(animPoseGetAnimBaseDataPtr(m->pose1)->fileName, "spm_", 4) == 0) {
        i = n; /* (a Super Paper Mario enemy's own model: the card's placing of its host's doesn't fit it) */
    }
#endif
    if (i < n) {
        tx = portBEF32(&e->x);
        ty = portBEF32(&e->y);
        s = portBEF32(&e->scale);
    } else {
#else
    for (i = 0; i < n; i++, e++) {
        if (e->id == m->id)
            break;
    }
    if (i < n) {
        tx = e->x;
        ty = e->y;
        s = e->scale;
    } else {
#endif
        ty = tx = 0.0f;
        s = 1.0f;
    }
    PSMTXTrans(t, tx, ty, 0.0f);
    PSMTXScale(sm, s, s, s);
    PSMTXConcat(t, sm, t);
    PSMTXConcat(view, t, view);
#ifdef TTYD_BACKEND_AURORA
    if (portTattleViewOn()) {
        /* turned about the upright through its middle */
        f32 yaw, zoom;
        const f32 cz = (max.z + min.z) / 2.0f;
        Mtx turn, to, back;
        portTattleViewGet(&yaw, &zoom);
        PSMTXTrans(to, cx, 0.0f, cz);
        PSMTXRotRad(turn, 'y', yaw);
        PSMTXTrans(back, -cx, 0.0f, -cz);
        PSMTXConcat(view, to, view);
        PSMTXConcat(view, turn, view);
        PSMTXConcat(view, back, view);
    }
#endif
    sysWaitDrawSync();
    GXClearBoundingBox();
    bak = *camGetPtr(camera);
    PSMTXCopy(view, camGetCurPtr()->view);
    if (animPoseGetVivianType(m->pose1)) {
        animPoseVivianMain(m->pose1, &(Vec){0.0f, 0.0f, 0.0f});
    }
    animPoseSetMaterialFlagOn(m->pose1, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
    animPosePeraOff(m->pose1);
    PSMTXIdentity(t);
    animPoseDrawMtx(m->pose1, t, 1, 0.0f, 1.0f);
    animPoseDrawMtx(m->pose1, t, 2, 0.0f, 1.0f);
    animPoseDrawMtx(m->pose1, t, 3, 0.0f, 1.0f);
    animPosePeraOn(m->pose1);
    if (m->id == UNIT_SMORG) {
        gpos = *animPoseGetAnimPosePtr(m->pose1)->worldPositions;
#ifdef TARGET_PC
        {
            smartEntry* e1 = smartAlloc(g_moamoa_chain_max * 4, 3);
            smartEntry* e2 = smartAlloc(2000, 3);
            if (!e1 || !e2) {
                if (e1) {
                    smartFree(e1);
                }
                if (e2) {
                    smartFree(e2);
                }
                goto smorg_skip; /* (the camera and viewport below still get restored) */
            }
            cnt = e1->address;
            idx = e2->address;
        }
#else
        cnt = smartAlloc(g_moamoa_chain_max * 4, 3)->address;
        idx = smartAlloc(2000, 3)->address;
#endif
        memset(cnt, 0, g_moamoa_chain_max * 4);
        for (i = 0; 500 > i; i++) {
            idx[i] = cnt[i % g_moamoa_chain_max]++;
        }
        animPoseSetMaterialFlagOn(m->pose2, ANIM_MATERIAL_FLAG_NO_BLEND | ANIM_MATERIAL_FLAG_NO_BLEND2);
        animPosePeraOff(m->pose2);
        for (i = 0; i < 500; i++) {
            k = i % g_moamoa_chain_max;
            f = (f32)idx[i] / (f32)cnt[k];
            a = &gpos[animPoseGetGroupIdx(m->pose1, g_moamoa_chain_tbl[k].from)];
            b = &gpos[animPoseGetGroupIdx(m->pose1, g_moamoa_chain_tbl[k].to)];
            PSVECScale(a, &v1, f);
            PSVECScale(b, &v2, 1.0f - f);
            PSVECAdd(&v1, &v2, &v1);
            PSMTXTrans(t2, v1.x + (5 - irand(10)), v1.y + (5 - irand(10)), v1.z + (5 - irand(10)));
            animPoseDrawMtx(m->pose2, t2, 1, 0.0f, 1.0f);
            animPoseDrawMtx(m->pose2, t2, 2, 0.0f, 1.0f);
            animPoseDrawMtx(m->pose2, t2, 3, 0.0f, 1.0f);
        }
        animPosePeraOn(m->pose2);
    }
#ifdef TARGET_PC
smorg_skip:
#endif
    PSMTXCopy(bak.view, camGetCurPtr()->view);
#ifdef TTYD_BACKEND_AURORA
pm64_drawn:
    portDrawsWaitEnd();
    m->retake = !portDrawsWaitWhole();
#endif
    sysWaitDrawSync();
    GXReadBoundingBox(&bb0, &bb1, &bb2, &bb3);
    GXSetTexCopySrc(0, 0, tw, th);
    GXSetTexCopyDst(tw, th, GX_TF_RGB5A3, GX_FALSE);
#if VERSION >= VERSION_US
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
#endif
#ifdef TARGET_PC
    if (m->smart != NULL) { /* (smartAlloc returns NULL when the heap has no room: no picture, not a crash) */
        GXCopyTex(m->smart->address, GX_TRUE);
    }
#else
    GXCopyTex(m->smart->address, GX_TRUE);
#endif
    GXPixModeSync();
    GXSetViewport(vp[0], vp[1], vp[2], vp[3], vp[4], vp[5]);
    GXSetProjectionv(proj);
    GXSetScissor(sx, sy, sw, sh);
}

/**
 * Draws the Tattle card: the half-book page, the captured portrait with a soft edge and fade-in alpha,
 * the enemy's log number and name (Doopliss as "?" until his name is guessed, not in the demos),
 * and where it is found.
 */
static void monosiri_disp(CameraId camera, void* param) {
    MonosiriWork* m = param;
    GXColor black = {0x00, 0x00, 0x00, 0xFF};
    char buf[256];
    Mtx t1;
    Mtx sc;
    Mtx t2;
    GXTexObj tex;
    f32 x;
    f32 y;
    f32 s;
    f32 w;
    f32 xx;
    s32 mtx;
    s32 i;
    s32 id;
    TattleEntry* te;
    u16 tw;
    u16 th;
    s32 d;
    GXColor c0;
    GXColor c;

#ifdef TARGET_PC
    portStartMenuFitBegin(); /* (with the Start menu as it is fitted over its help box on a short screen) */
#endif
    x = m->curX;
    y = m->curY;
#if VERSION >= VERSION_JP
#ifdef TARGET_PC
    if (m->file1 && m->smart) /* (no picture captured: smartAlloc had no room) */
#else
    if (m->file1)
#endif
#endif
    {
        winHalfBookGX(*(TEXPalette**)m->file1->data, 0, x, y);
        TEXGetGXTexObjFromPalette(*(TEXPalette**)m->file1->data, &tex, 0x37);
        tw = GXGetTexObjWidth(&tex);
        th = GXGetTexObjHeight(&tex);
        TEXGetGXTexObjFromPalette(*(TEXPalette**)m->file1->data, &tex, 0x37);
        GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&tex, GX_TEXMAP0);
        GXInitTexObj(&tex, m->smart->address, tw, th, GX_TF_RGB5A3, GX_CLAMP, GX_CLAMP, GX_FALSE);
        GXInitTexObjLOD(&tex, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
        GXLoadTexObj(&tex, GX_TEXMAP1);
        GXSetNumTexGens(8);
        for (i = 0; i < 8; i++) {
            mtx = GX_TEXMTX0 + i * 3;
            s = 1.0f - 0.04f * (7 - i);
            PSMTXTrans(t1, 0.5f, 0.5f, 0.0f);
            PSMTXScale(sc, s, s, s);
            PSMTXTrans(t2, -0.5f, -0.5f, 0.0f);
            PSMTXConcat(t1, sc, t1);
            PSMTXConcat(t1, t2, t1);
            GXLoadTexMtxImm(t1, mtx, GX_MTX2x4);
            GXSetTexCoordGen2(i, GX_TG_MTX2x4, GX_TG_TEX0, mtx, GX_FALSE, GX_PTIDENTITY);
        }
        GXSetTevColor(GX_TEVREG0, (GXColor){0xCF, 0xBC, 0x9E, 0xFF});
        GXSetTevColor(GX_TEVREG1, (GXColor){0x00, 0x00, 0x00, m->alpha});
        GXSetNumTevStages(12);
        for (i = 0; i < 8; i++) {
            GXSetTevOrder(i, i, GX_TEXMAP1, GX_COLOR_NULL);
            GXSetTevColorOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevAlphaOp(i, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
            GXSetTevColorIn(i, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, 2);
            GXSetTevAlphaIn(i, 7, 4, 6, i == 0 ? GX_CA_ZERO : GX_CA_APREV);
            GXSetTevKAlphaSel(i, 7);
        }
        GXSetTevOrder(8, 7, GX_TEXMAP1, GX_COLOR_NULL);
        GXSetTevColorOp(8, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(8, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(8, 0, 8, 9, 0xF);
        GXSetTevAlphaIn(8, 0, 7, 4, 4);
        GXSetTevOrder(9, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
        GXSetTevColorOp(9, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(9, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(9, 0xF, 0xF, 0xF, 0);
        GXSetTevAlphaIn(9, 7, 0, 2, 7);
        GXSetTevOrder(10, 7, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(10, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(10, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(10, 0xF, 8, 0, 0xF);
        GXSetTevAlphaIn(10, 7, 7, 7, 0);
        GXSetTevOrder(11, 7, GX_TEXMAP0, GX_COLOR_NULL);
        GXSetTevColorOp(11, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(11, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevColorIn(11, 8, 0, 1, 0xF);
        GXSetTevAlphaIn(11, 7, 7, 7, 4);
#ifdef TTYD_BACKEND_AURORA
        if (portTattleViewOn()) {
            /* the model viewer: the frame's border drawn alone (its own colour), the picture and its soft
             * edge only inside it, so a zoomed model goes behind the border */
            f32 bl, bt, br, bb;
            const f32 x1 = 32.0f + x, y1 = y - 8.0f, qw = 216.0f, qh = 160.0f;
            f32 xs[4], ys[4], us[4], vs[4];
            s32 r, col;
            portTattleViewBorder(&bl, &bt, &br, &bb);
            xs[0] = x1; xs[1] = x1 + bl; xs[2] = x1 + qw - br; xs[3] = x1 + qw;
            ys[0] = y1; ys[1] = y1 - bt; ys[2] = y1 - qh + bb; ys[3] = y1 - qh;
            us[0] = 0.0f; us[1] = bl / qw; us[2] = 1.0f - br / qw; us[3] = 1.0f;
            vs[0] = 0.0f; vs[1] = bt / qh; vs[2] = 1.0f - bb / qh; vs[3] = 1.0f;
            for (i = 0; i < 2; i++) {
                /* first the eight border pieces, the frame's colour alone; then the inside, as the card draws */
                GXSetTevColorIn(11, i == 0 ? 0xF : 8, i == 0 ? 0xF : 0, i == 0 ? 0xF : 1, i == 0 ? 8 : 0xF);
                GXBegin(GX_QUADS, GX_VTXFMT0, i == 0 ? 32 : 4);
                for (r = 0; r < 3; r++) {
                    for (col = 0; col < 3; col++) {
                        if ((i == 0) == (r == 1 && col == 1)) {
                            continue;
                        }
                        GXPosition3f32(xs[col], ys[r], 0.0f);
                        GXTexCoord2f32(us[col], vs[r]);
                        GXPosition3f32(xs[col], ys[r + 1], 0.0f);
                        GXTexCoord2f32(us[col], vs[r + 1]);
                        GXPosition3f32(xs[col + 1], ys[r + 1], 0.0f);
                        GXTexCoord2f32(us[col + 1], vs[r + 1]);
                        GXPosition3f32(xs[col + 1], ys[r], 0.0f);
                        GXTexCoord2f32(us[col + 1], vs[r]);
                    }
                }
            }
        } else
#endif
        /* (the quad and its four vertices together: the else above once took only the GXBegin, and the
         * vertices went to the GX stream with no draw of their own after the model viewer's 36, which
         * froze or ended the game: issue #11) */
        {
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            {
                f32 x1 = 32.0f + x;
                f32 y1 = y - 8.0f;
                f32 qw = 216.0f;
                GXPosition3f32(x1, y1, 0.0f);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(x1, y1 - 160.0f, 0.0f);
                GXTexCoord2f32(0.0f, 1.0f);
                GXPosition3f32(x1 + qw, y1 - 160.0f, 0.0f);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(x1 + qw, y1, 0.0f);
                GXTexCoord2f32(1.0f, 0.0f);
            }
        }
#if VERSION >= VERSION_US
        id = m->id;
        te = battleGetUnitMonosiriPtr(id);
        if (id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || id == UNIT_DOOPLISS_CHAPTER8) {
            if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
                sprintf(buf, (u32)gp->language != 0 ? "%d. %s" : "%d．%s", enemy_monoshiri_sort_table[id], msgSearch("btl_un_hatena"));
            } else {
                sprintf(buf, (u32)gp->language != 0 ? "%d. %s" : "%d．%s", enemy_monoshiri_sort_table[id], msgSearch("btl_un_rampell"));
            }
        } else {
            sprintf(buf, (u32)gp->language != 0 ? "%d. %s" : "%d．%s", enemy_monoshiri_sort_table[id], msgSearch(te->enemyTag));
        }
#elif VERSION <= VERSION_DEMO_JP
        id = m->id;
        te = battleGetUnitMonosiriPtr(id);
        sprintf(buf, "%d．%s", enemy_monoshiri_sort_table[id], msgSearch(te->enemyTag));
#else
        id = m->id;
        te = battleGetUnitMonosiriPtr(id);
        if (id == UNIT_DOOPLISS_CHAPTER4_FIGHT1 || id == UNIT_DOOPLISS_CHAPTER8) {
            if (evtGetValue(NULL, GSW(GSW_STORY_PROGRESS)) < STORY_STG4_14_NAME_GUESSING) {
                sprintf(buf, "%d．%s", enemy_monoshiri_sort_table[id], msgSearch("btl_un_hatena"));
            } else {
                sprintf(buf, "%d．%s", enemy_monoshiri_sort_table[id], msgSearch("btl_un_rampell"));
            }
        } else {
            sprintf(buf, "%d．%s", enemy_monoshiri_sort_table[id], msgSearch(te->enemyTag));
        }
#endif
#ifdef TTYD_BACKEND_AURORA
        if (portPm64TattleCardIs(id) || portSpmBossTattleCardIs(id) || portSsBossTattleCardIs(id) ||
            portSpmFoesTattleCardIs(id)) {
            /* a Paper Mario 64 enemy or boss, a Super Paper Mario boss: its name alone (the number is its host's
             * or a stand-in's) */
            sprintf(buf, "%s", msgSearch(te->enemyTag));
        }
#endif
        w = 0.75f * FontGetMessageWidth(buf);
        winFontInit();
        winFontSet((Vec){(16.0f + x) + (248.0f - w) / 2.0f, y - 180.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, buf);
#if VERSION >= VERSION_US
        sprintf(buf, (u32)gp->language != 0 ? "%s %s" : "%s　%s", msgSearch("menu_monosiri_derutokoro"), msgSearch(te->locationTag));
#else
        sprintf(buf, "%s　%s", msgSearch("menu_monosiri_derutokoro"), msgSearch(te->locationTag));
#endif
#ifdef TTYD_BACKEND_AURORA
        if (portPm64TattleCardIs(id)) {
            buf[0] = '\0'; /* (and no place: its host's, or a stand-in unit type's, "Hooktail Castle") */
        }
#endif
        w = 0.75f * FontGetMessageWidth(buf);
#if VERSION <= VERSION_DEMO_JP
        winFontSet((Vec){(16.0f + x) + (248.0f - w) / 2.0f, y - 210.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, buf);
#else
        winFontSet((Vec){1.0f + ((16.0f + x) + (248.0f - w) / 2.0f), y - 210.0f, 0.0f}, (Vec){0.75f, 0.75f, 0.75f}, black, buf);
#endif
    }
#ifdef TTYD_BACKEND_AURORA
    if (portTattleViewOn() && m->state == 1) {
        /* (smaller all over when long, letters and button pictures alike: squashed only across, the words
           ran under the pictures, which kept their full size and room) */
        const f32 was = portButtonsGameTextScale(0.6f);
        const char* hint = portTattleViewHint();
        f32 hw = 0.6f * FontGetMessageWidth(hint);
        const f32 hs = hw > 240.0f ? 0.6f * 240.0f / hw : 0.6f;
        portButtonsGameTextScale(hs);
        hw = hs * FontGetMessageWidth(hint);
        winFontInit();
        winFontSet((Vec){(16.0f + x) + (248.0f - hw) / 2.0f, y - 232.0f - (0.6f - hs) * 10.0f, 0.0f},
                   (Vec){hs, hs, hs}, (GXColor){0x40, 0x34, 0x2C, 0xFF}, "%s", hint);
        portButtonsGameTextScale(was);
    }
#endif
#ifdef TARGET_PC
    portStartMenuFitEnd();
#endif
}

#ifdef PORT_MODS
#include "port/hooks/src_window_win_log.inc"
#endif
