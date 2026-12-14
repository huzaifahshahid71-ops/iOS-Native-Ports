/* The warp map (port/include/port/warp_map.h): Practice #4's warp to any
 * room on a map, a Start menu page in the game's windows and font.
 *
 * Three levels on the one page, B going back a level:
 * - the world: the Journal's world map, the disc's own TPL read the way the
 *   Journal reads it (src/window/win_log.c; always the whole world, map7.tpl),
 *   with the Journal's dots (win.tpl's) where the Journal puts each area and,
 *   beside it, the picked area's name (the Journal's, else Paper Cut's in the
 *   game's text), its room count and its rooms in small;
 * - an area: its rooms as the game's paper cut-outs on the area's grid
 *   (port/include/port/area_maps.h), joined as their exits join them, a stub
 *   for each way out of the area, Mario's room marked;
 * - a room's ways in, over the area: the safe spawn first (the list's), then
 *   each exit by its direction and where it leads. A asks for the warp
 *   (portRoomWarpRequest: refused out of the field, online or in a replay) and
 *   closes the menu; the warp happens once the menu is gone.
 * The cursor goes to the nearest dot or room in the stick's direction; the
 * mouse and touch pick what is under them (a click on the picked one is A). */
/* the Start menu's statics in a block of their own, the second screen's menu's while it runs (port/companion_section.h) */
#define PORT_SECTION_MENU
#include "port/place_names.h"
#include "port/companion_section.h"
#include "port/area_maps.h"
#include "port/button_markup.h"
#include "port/companion.h"
#include "port/companion_menu.h"
#include "port/fast_travel.h"
#include "port/menu_crawl.h"
#include "port/menu_tap.h"
#include "port/niceties.h"
#include "port/pause_forms.h"
#include "port/pause_settings.h"
#include "port/platform.h"
#include "port/pm64_media.h"
#include "port/practice_more.h"
#include "port/practice_tools.h"
#include "port/replay.h"
#include "port/screening.h"
#include "port/room_thumbs.h"
#include "port/special_places.h"
#include "port/statesync.h"
#include "port/text_fit.h"
#include "port/text_scale.h"
#include "port/toggles.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/warp_map.h"
#include "driver/camdrv.h"
#include "driver/msgdrv.h"
#include "driver/seqdrv.h"
#include "manager/filemgr.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "pmario_sound.h"
#include "system.h"
#include "sdk/texPalette.h"
#include "win/win_log.h"
#include "win/win_main.h"
#include <demo/DEMOPad.h>
#include <dolphin/gx.h>
#include <dolphin/pad.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void portSettingsOpenAt(const char* tab); /* port/settings/settings_ui.cpp: the full page on one of its tabs */

#define PANEL_X (-270.0f)
#define PANEL_TOP 144.0f
#define PANEL_W 540.0f
#define PANEL_H 270.0f

static const GXColor kBlack = {0x00, 0x00, 0x00, 0xFF};
static const GXColor kGrey = {0x60, 0x60, 0x60, 0xFF};
static const GXColor kHeading = {0x5A, 0x46, 0x9C, 0xFF};
static const GXColor kFrame = {0x30, 0x28, 0x20, 0xFF};
static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};
static const GXColor kPaper = {0xF4, 0xEE, 0xDC, 0xFF};
static const GXColor kPicked = {0xFF, 0xE8, 0x90, 0xFF}; /* the kit's chosen cream (PORT_UI_CHOSEN) */
static const GXColor kInk = {0x78, 0x54, 0x32, 0xFF};
static const GXColor kAway = {0x5A, 0x46, 0x9C, 0xC0};
static const GXColor kShut = {0x50, 0x48, 0x40, 0x90}; /* over a room fast travel can't go to now */
static const GXColor kMario = {0xE0, 0x20, 0x20, 0xFF};

/* --- the areas on the world map ---
 * Where the Journal's map puts each one: its first big dot in win_log.c's tubuDt (x right, y up, from
 * the map's middle). The Excess Express and Riverside's platform have no dot of their own: on the
 * line from Rogueport to Riverside, and beside Riverside Station. name: Paper Cut's (English) where
 * the Journal has none. */
static const struct {
    const char* area;
    float x, y;
    const char* name;
} kPins[] = {
    {"gor", 14, -34, "Rogueport"},         {"tik", -33, -38, "Rogueport Sewers"},
    {"hei", 118, 30, "Petal Meadows"},     {"nok", 200, 6, "Petalburg"},
    {"gon", 165, 68, "Hooktail Castle"},   {"win", 0, 36, "Boggly Woods"},
    {"mri", 0, 75, "The Great Tree"},      {"tou", 97, 150, "Glitzville"},
    {"usu", -181, -90, "Twilight Town"},   {"gra", -228, -63, "Twilight Trail"},
    {"jin", -139, -33, "Creepy Steeple"},  {"muj", -11, -163, "Keelhaul Key"},
    {"dou", 41, -163, "Pirate's Grotto"},  {"rsh", 109, 7, "The Excess Express"},
    {"eki", 158, -25, "Riverside Station"}, {"hom", 140, -6, "Riverside Station"},
    {"pik", 155, -90, "Poshley Heights"},  {"bom", -167, 17, "Fahr Outpost"},
    {"moo", -167, 151, "The Moon"},        {"aji", -209, 159, "X-Naut Fortress"},
    {"las", -33, -74, "Palace of Shadow"},
};
#define PINS ((int)(sizeof(kPins) / sizeof(kPins[0])))

/* the exits' directions as steps on the grid (1 north, clockwise; y south) */
static const float kDir[9][2] = {{0, 0},  {0, -1},     {0.7f, -0.7f}, {1, 0}, {0.7f, 0.7f},
                                 {0, 1},  {-0.7f, 0.7f}, {-1, 0},       {-0.7f, -0.7f}};
static const char* const kDirName[9] = {"Way in",     "North", "North-east", "East",      "South-east",
                                        "South",      "South-west", "West",  "North-west"};

/* --- drawing --- */

static void flatState(GXColor c) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, kWhite);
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
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
}

/* a line from a to b, t thick */
static void line(f32 ax, f32 ay, f32 bx, f32 by, f32 t, GXColor c) {
    const f32 dx = bx - ax, dy = by - ay;
    const f32 len = sqrtf(dx * dx + dy * dy);
    f32 nx, ny;
    if (len < 0.5f) {
        return;
    }
    nx = -dy / len * t * 0.5f;
    ny = dx / len * t * 0.5f;
    flatState(c);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(ax + nx, ay + ny, 0.0f);
    GXPosition3f32(ax - nx, ay - ny, 0.0f);
    GXPosition3f32(bx - nx, by - ny, 0.0f);
    GXPosition3f32(bx + nx, by + ny, 0.0f);
}

/* a box from its top-left (x, y), w across and h down */
static void box(f32 x, f32 y, f32 w, f32 h, GXColor c) {
    portPauseBox(x, y, w, h, c);
}

/* a small diamond about (x, y) */
static void diamond(f32 x, f32 y, f32 r, GXColor c) {
    flatState(c);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y + r, 0.0f);
    GXPosition3f32(x - r, y, 0.0f);
    GXPosition3f32(x, y - r, 0.0f);
    GXPosition3f32(x + r, y, 0.0f);
}

/* text at (x, y) no wider than w: scaled down from s to fit */
static void text(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t, int right) {
    const f32 textWas = portButtonsGameTextScale(s); /* (a {A} in it: centred on the letters at s, button_markup.h) */
    const f32 full = (f32)FontGetMessageWidth(t);
    const f32 k = full > 0.0f && full * s > w ? w / full : s;
    portTextFit("warp-map", t, full * s, w, 1);
    winFontInit();
    winFontSet((Vec){right ? x - full * k : x, y, 0.0f}, (Vec){k, portTextFitHeight(k, s), portTextFitHeight(k, s)}, c, "%s", t);
    portButtonsGameTextScale(textWas);
}

/* text centred on x */
static void textMid(f32 x, f32 y, f32 w, f32 s, GXColor c, const char* t) {
    const f32 full = (f32)FontGetMessageWidth(t) * s;
    text(x - (full < w ? full : w) / 2.0f, y, w, s, c, t, 0);
}

/* '<' starts a tag in the game's text: shown as a look-alike */
static void plain(char* s) {
    for (; *s != '\0'; s++) {
        *s = *s == '<' ? '(' : *s == '>' ? ')' : *s;
    }
}

/* --- the world map's picture: the Journal's TPL, loaded while the page is open --- */

static FileEntry* sMapRes;
static int sMapMissing;

static void wmLoad(void) {
    FileEntry* f;
    if (sMapRes != NULL || sMapMissing) {
        return;
    }
#if VERSION >= VERSION_US
    f = fileAsyncf(4, NULL, "%s/w/%s/map7.tpl", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
    f = fileAsyncf(4, NULL, WIN_DIR "jp/map7.tpl", getMarioStDvdRoot());
#endif
    if (f == NULL) {
        return; /* still reading */
    }
    if (fileAsyncMissing(f)) {
        sMapMissing = 1;
        return;
    }
#if VERSION >= VERSION_US
    sMapRes = fileAllocf(4, "%s/w/%s/map7.tpl", getMarioStDvdRoot(), (u32)gp->language == 0 ? "jp" : "us");
#else
    sMapRes = fileAllocf(4, WIN_DIR "jp/map7.tpl", getMarioStDvdRoot());
#endif
}

static void wmFree(void) {
    if (sMapRes != NULL) {
        fileFree(sMapRes);
        sMapRes = NULL;
    }
    sMapMissing = 0;
}

/* the picture w x h with its top-left at (x, y), filtered (it is drawn at about half its size, or less) */
static void wmImage(TEXPalette* pal, f32 x, f32 y, f32 w, f32 h) {
    GXTexObj obj;
    TEXGetGXTexObjFromPalette(pal, &obj, 0);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, kWhite);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, y - h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, y - h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, y, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* --- the page's state --- */

enum { LEVEL_WORLD, LEVEL_AREA, LEVEL_WAYS, LEVEL_SPECIAL };

#define AREA_ROOMS 64
#define WAYS_MAX 24
/* (Large text and a phone's floor, port/include/port/text_scale.h: the lists' letters and rows grow, fewer
   shown; the headings over the map to a fifth, where the area's grid starts under them; the rooms' tiles and the
   snapshot's card keep their sizes, drawn into their pictures) */
#define GROW portUiPageGrow()
#define HEAD_GROW (GROW < 1.2f ? GROW : 1.2f)
#define WAYS_SHOWN ((int)(7.0f / GROW + 0.001f))

static int sLevel;
static int sPin;                       /* the world's picked area (kPins) */
static int sRooms[AREA_ROOMS], sRoomCount; /* the picked area's rooms (portAreaRooms indices) */
static int sGridW, sGridH;
static int sRoom;                      /* the picked room (index into sRooms) */
static int sWays[WAYS_MAX], sWayCount; /* the picked room's exits (portAreaExits indices) */
static int sWay, sWayTop;              /* 0: the safe spawn, k: sWays[k - 1] */
static const char* sMessage;           /* a refusal, for the help box */
static char sHelp[512];
static int sTour, sTourStep, sTourWait; /* $TTYD_WARPMAP_TOUR */
static int sTravel;                    /* fast travel's (the Journal's map): Mario's rooms and ways only */
#define SAFE_ROWS (sTravel ? 0 : 1)    /* the ways' list's safe spawn row: the warp's only */
/* the special places (port/include/port/special_places.h): the rows, each a place's index, or -1 for the way
   back while on a visit */
#define SPECIAL_MAX 40
#define SP_SHOWN 8 /* (rows on the screen at once; the list scrolls, its place shown as "1-8/21") */
static int sSpecial[SPECIAL_MAX], sSpecialCount, sSpecialCur, sSpecialTop;
#define SP_SCREENING -3 /* a row of sSpecial's: the screening room (-1: the way back) */
#define SP_HAVEN -4     /* and Star Haven, once Mario has been (pm64_haven_aurora.c) */
#define SP_W 340.0f
#define SP_X (-SP_W / 2.0f)
#define SP_TOP (PANEL_TOP - 24.0f)
#define SP_GROW (GROW < 1.4f ? GROW : 1.4f) /* (eight places' rows still on the screen) */
#define SP_STEP (26.0f * SP_GROW)
#define SP_ROWS_TOP (SP_TOP - 46.0f)

/* a room shown: every room for the warp; for fast travel, the ones Mario has been in */
static int shown(int room) {
    return !sTravel || portTravelRoomKnown(room);
}

static const char* pinName(int pin, char* out, size_t size) {
    char tag[32];
    const char* missing = msgSearch("pc_warp_map_no_such_message");
    const char* t;
    snprintf(tag, sizeof(tag), "menu_monosiri_%s", kPins[pin].area);
    t = portPlaceNameRemakeArea(kPins[pin].area) != NULL ? portTrGame(portPlaceNameRemakeArea(kPins[pin].area))
                                                         : msgSearch(tag); /* (the remake's name: place_names.h) */
    if (t == NULL || t == missing || t[0] == '\0') {
        t = portTrGame(kPins[pin].name); /* (none in the Journal: the Excess Express) */
        if (strcmp(kPins[pin].area, "hom") == 0) {
            snprintf(tag, sizeof(tag), "menu_monosiri_eki"); /* Riverside's platform: the Journal's Riverside */
            if (msgSearch(tag) != NULL && msgSearch(tag) != missing) {
                t = msgSearch(tag);
            }
        }
    }
    snprintf(out, size, "%s", t);
    plain(out);
    return out;
}

/* the pin of an area ("gor"), or -1 */
static int pinOf(const char* area) {
    int i;
    for (i = 0; area != NULL && i < PINS; i++) {
        if (strncmp(kPins[i].area, area, 3) == 0) {
            return i;
        }
    }
    return -1;
}

/* Mario's room now, as the area maps keep it ("gor_01"), or "" */
static const char* hereRoom(void) {
    static char room[8];
    room[0] = '\0';
    if (gp != NULL && seqGetSeq() == SEQ_GAME) {
        snprintf(room, sizeof(room), "%.6s", gp->currentMapName);
    }
    return room;
}

static int roomCountOf(const char* area) {
    int i, n = 0;
    for (i = 0; i < portAreaRoomCount; i++) {
        n += strcmp(portAreaRooms[i].area, area) == 0;
    }
    return n;
}

/* the area's rooms into sRooms, the cursor on Mario's room when he is in it */
static void areaBuild(int pin) {
    const char* here = hereRoom();
    int i;
    sRoomCount = 0;
    sGridW = sGridH = 1;
    sRoom = 0;
    for (i = 0; i < portAreaRoomCount && sRoomCount < AREA_ROOMS; i++) {
        const PortAreaRoom* r = &portAreaRooms[i];
        if (strcmp(r->area, kPins[pin].area) != 0) {
            continue;
        }
        /* (the grid of every room, so a room stands where it does on the warp's map) */
        sGridW = r->x + 1 > sGridW ? r->x + 1 : sGridW;
        sGridH = r->y + 1 > sGridH ? r->y + 1 : sGridH;
        if (!shown(i)) {
            continue;
        }
        if (strcmp(r->map, here) == 0) {
            sRoom = sRoomCount;
        }
        sRooms[sRoomCount++] = i;
    }
}

static void waysBuild(void) {
    int i;
    sWayCount = 0;
    sWay = sWayTop = 0;
    for (i = 0; i < portAreaExitCount && sWayCount < WAYS_MAX; i++) {
        if (portAreaExits[i].room == sRooms[sRoom] && portAreaExits[i].hit != NULL &&
            (!sTravel || portTravelWayKnown(i))) {
            sWays[sWayCount++] = i;
        }
    }
}

/* a room as the player reads it (fast travel): "Room 02" in the picked area, another area by its Journal name;
   the warp (a tool) keeps the map's code */
static const char* roomLabel(const char* map, char* out, size_t size) {
    if (!sTravel || map == NULL || strlen(map) < 6) {
        snprintf(out, size, "%.6s", map != NULL ? map : "");
    } else if (strncmp(map, kPins[sPin].area, 3) != 0 && pinOf(map) >= 0) {
        pinName(pinOf(map), out, size);
    } else {
        char num[4];
        snprintf(num, sizeof(num), "%.2s", map + 4);
        snprintf(out, size, portTrGame("Room %s"), num);
    }
    plain(out);
    return out;
}

/* an exit's name in the list: its direction (or a pipe), and the room it leads to */
static const char* wayName(int k, char* out, size_t size) {
    const PortAreaExit* e;
    const char* what;
    char to[64];
    if (k < SAFE_ROWS) {
        snprintf(out, size, "%s", portTrGame("Safe spawn (the room's start)"));
        plain(out);
        return out;
    }
    e = &portAreaExits[sWays[k - SAFE_ROWS]];
    what = e->dir > 0 && e->dir <= 8 ? portTrGame(kDirName[e->dir])
           : strstr(e->hit, "dokan") != NULL ? portTrGame("Pipe")
                                             : e->hit;
    if (e->to != NULL && e->to[0] != '\0') {
        snprintf(out, size, "%s - %s", what, roomLabel(e->to, to, sizeof(to)));
    } else {
        snprintf(out, size, "%s", what);
    }
    plain(out);
    return out;
}

/* --- layout (page coordinates: (0, 0) the page's origin, as the pointer's) --- */

#define MAP_X (PANEL_X + 12.0f)
#define MAP_TOP (PANEL_TOP - 12.0f)
#define MAP_H (PANEL_H - 24.0f)
#define MAP_W (MAP_H * 608.0f / 480.0f)
#define SIDE_X (MAP_X + MAP_W + 14.0f)
#define SIDE_W (PANEL_X + PANEL_W - 16.0f - SIDE_X)

static void pinAt(int pin, f32* x, f32* y) {
    const f32 s = MAP_H / 480.0f;
    *x = MAP_X + MAP_W / 2.0f + kPins[pin].x * s;
    *y = MAP_TOP - MAP_H / 2.0f + kPins[pin].y * s;
}

typedef struct Grid {
    f32 left, top, cell, tileW, tileH;
} Grid;

/* the area's grid in the rectangle from (left, top), w across and h down */
static Grid gridIn(f32 left, f32 top, f32 w, f32 h, f32 maxCell, int mini) {
    Grid g;
    f32 cw = w / (f32)sGridW, ch = h / (f32)sGridH;
    g.cell = cw < ch ? cw : ch;
    g.cell = g.cell > maxCell ? maxCell : g.cell;
    g.left = left + (w - g.cell * sGridW) / 2.0f;
    g.top = top - (h - g.cell * sGridH) / 2.0f;
    g.tileW = mini ? g.cell * 0.7f : (g.cell * 0.8f < 76.0f ? g.cell * 0.8f : 76.0f);
    g.tileH = mini ? g.cell * 0.55f : (g.cell * 0.64f < 46.0f ? g.cell * 0.64f : 46.0f);
    return g;
}

static void roomAt(const Grid* g, int room, f32* x, f32* y) {
    const PortAreaRoom* r = &portAreaRooms[room];
    *x = g->left + (r->x + 0.5f) * g->cell;
    *y = g->top - (r->y + 0.5f) * g->cell;
}

#define AREA_LEFT (PANEL_X + 20.0f)
#define AREA_TOP (PANEL_TOP - 40.0f)
#define AREA_W (PANEL_W - 40.0f)
#define AREA_H (PANEL_H - 52.0f)

/* fast travel's side column (travelSide): the Journal's map small, a pin on the area and Mario's mark; under
   it the picked room's picture (port/include/port/room_thumbs.h) or its name card */
#define COL_W 140.0f
#define COL_X (PANEL_X + PANEL_W - 14.0f - COL_W)
#define MINI_TOP (PANEL_TOP - 44.0f)
#define MINI_H (COL_W * 480.0f / 608.0f)
#define SNAP_W 128.0f
#define SNAP_H 96.0f
#define SNAP_EDGE 4.0f
#define SNAP_X (COL_X + (COL_W - SNAP_W) / 2.0f)
#define SNAP_TOP (MINI_TOP - MINI_H - 6.0f - SNAP_EDGE)

static Grid areaGrid(void) {
    if (sTravel) { /* (the rooms beside the side column) */
        return gridIn(AREA_LEFT, AREA_TOP, COL_X - 12.0f - AREA_LEFT, AREA_H, 96.0f, 0);
    }
    return gridIn(AREA_LEFT, AREA_TOP, AREA_W, AREA_H, 96.0f, 0);
}

/* the ways-in list's box: on the side away from the picked room */
#define WAYS_W 250.0f
#define WAY_STEP (22.0f * GROW)
static f32 waysX(void) {
    const Grid g = areaGrid();
    f32 rx, ry;
    roomAt(&g, sRooms[sRoom], &rx, &ry);
    if (sTravel) { /* (the rooms' half away from the picked one; over the side column when that is the right) */
        return rx > g.left + g.cell * sGridW / 2.0f ? PANEL_X + 16.0f : PANEL_X + PANEL_W - 16.0f - WAYS_W;
    }
    return rx > 0.0f ? PANEL_X + 16.0f : PANEL_X + PANEL_W - 16.0f - WAYS_W;
}
#define WAYS_TOP (PANEL_TOP - 44.0f)

/* --- the area's rooms drawn --- */

static int inArea(int room) {
    return room >= 0 && room < portAreaRoomCount && strcmp(portAreaRooms[room].area, kPins[sPin].area) == 0 &&
           shown(room);
}

static int roomIndex(const char* map) {
    int i;
    for (i = 0; map != NULL && i < portAreaRoomCount; i++) {
        if (strncmp(portAreaRooms[i].map, map, 6) == 0) {
            return i;
        }
    }
    return -1;
}

/* --- the links between rooms, routed ---
   A link between two rooms not side by side went straight across, through other rooms' boxes and over other
   links (the Pirate's Grotto's 07 to 08 over 01-02, Riverside Station's 04 to 03 over 02-01, playtest1). Each
   is routed once per area (grid units, a room's box about its cell's middle): straight, an L, or along the
   gaps between the rows and columns, whichever crosses no box and the fewest other links; the shortest first,
   so the short ones keep their straight lines. */

#define ROUTE_MAX 128
#define ROUTE_PTS 5
#define TILE_HW 0.42f /* a room's box, half across and half down, in cells (the drawn ones are at most 0.8, 0.64) */
#define TILE_HH 0.34f
#define COST_BOX 1000.0f
#define COST_ALONG 300.0f
#define COST_CROSS 100.0f
typedef struct Route {
    f32 x[ROUTE_PTS], y[ROUTE_PTS];
    int n, a, b; /* (a stub out of the area: a == b) */
} Route;

static Route sRoutes[ROUTE_MAX];
static int sRouteCount;
static unsigned sRouteSig = 0xFFFFFFFFu;

/* the segment (x0, y0)-(x1, y1) through the box about (cx, cy) */
static int segHitsBox(f32 x0, f32 y0, f32 x1, f32 y1, f32 cx, f32 cy) {
    f32 t0 = 0.0f, t1 = 1.0f;
    const f32 dx = x1 - x0, dy = y1 - y0;
    const f32 p[4] = {-dx, dx, -dy, dy};
    const f32 q[4] = {x0 - (cx - TILE_HW), (cx + TILE_HW) - x0, y0 - (cy - TILE_HH), (cy + TILE_HH) - y0};
    int i;
    for (i = 0; i < 4; i++) {
        if (fabsf(p[i]) < 1e-6f) {
            if (q[i] < 0.0f) {
                return 0;
            }
        } else {
            const f32 r = q[i] / p[i];
            if (p[i] < 0.0f) {
                t0 = r > t0 ? r : t0;
            } else {
                t1 = r < t1 ? r : t1;
            }
        }
    }
    return t1 - t0 > 1e-3f;
}

static f32 cross2(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy) {
    return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

/* two segments crossing (1), lying along each other (2), or neither (0) */
static int segMeet(f32 ax, f32 ay, f32 bx, f32 by, f32 cx, f32 cy, f32 dx, f32 dy) {
    const f32 d1 = cross2(cx, cy, dx, dy, ax, ay), d2 = cross2(cx, cy, dx, dy, bx, by);
    const f32 d3 = cross2(ax, ay, bx, by, cx, cy), d4 = cross2(ax, ay, bx, by, dx, dy);
    if (fabsf(d1) < 1e-4f && fabsf(d2) < 1e-4f) { /* (on one line: along each other where their spans meet) */
        const int alongX = fabsf(bx - ax) >= fabsf(by - ay);
        f32 lo1 = alongX ? ax : ay, hi1 = alongX ? bx : by, lo2 = alongX ? cx : cy, hi2 = alongX ? dx : dy, t;
        if (lo1 > hi1) {
            t = lo1, lo1 = hi1, hi1 = t;
        }
        if (lo2 > hi2) {
            t = lo2, lo2 = hi2, hi2 = t;
        }
        return (hi1 < hi2 ? hi1 : hi2) - (lo1 > lo2 ? lo1 : lo2) > 0.05f ? 2 : 0;
    }
    return ((d1 > 0.0f && d2 < 0.0f) || (d1 < 0.0f && d2 > 0.0f)) &&
           ((d3 > 0.0f && d4 < 0.0f) || (d3 < 0.0f && d4 > 0.0f));
}

/* a way from room a to room b against the first `upTo` routed: lower is better (a box crossed, a link crossed
   or run along, then its length and bends); *boxes and *links (may be NULL) count what it crosses */
static f32 routeScore(const Route* c, int upTo, int* boxes, int* links) {
    f32 s = 0.0f;
    int j, k, m, nb = 0, nl = 0;
    for (j = 0; j + 1 < c->n; j++) {
        const f32 x0 = c->x[j], y0 = c->y[j], x1 = c->x[j + 1], y1 = c->y[j + 1];
        if (fabsf(x1 - x0) + fabsf(y1 - y0) < 1e-4f) {
            continue;
        }
        s += sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0));
        if (j > 0) {
            s += 0.35f; /* a bend */
        }        for (k = 0; k < sRoomCount; k++) {
            const PortAreaRoom* r = &portAreaRooms[sRooms[k]];
            if (sRooms[k] != c->a && sRooms[k] != c->b && segHitsBox(x0, y0, x1, y1, r->x + 0.5f, r->y + 0.5f)) {
                s += COST_BOX;
                nb++;
            }
        }
        for (k = 0; k < upTo; k++) {
            const Route* o = &sRoutes[k];
            const int shares = o->a == c->a || o->a == c->b || o->b == c->a || o->b == c->b;
            for (m = 0; m + 1 < o->n; m++) {
                const int meet = segMeet(x0, y0, x1, y1, o->x[m], o->y[m], o->x[m + 1], o->y[m + 1]);
                if (meet == 2 || (meet == 1 && !shares)) {
                    s += meet == 2 ? COST_ALONG : COST_CROSS;
                    nl++;
                }
            }
        }
    }
    if (boxes != NULL) {
        *boxes = nb;
    }
    if (links != NULL) {
        *links = nl;
    }
    return s;
}

static void routeTry(Route* best, f32* bestScore, int a, int b, const f32* xs, const f32* ys, int n) {
    Route c;
    f32 s;
    int i;
    c.n = n;
    c.a = a;
    c.b = b;
    for (i = 0; i < n; i++) {
        c.x[i] = xs[i];
        c.y[i] = ys[i];
    }
    s = routeScore(&c, sRouteCount, NULL, NULL);
    if (s < *bestScore) {
        *bestScore = s;
        *best = c;
    }
}

static void routeLink(int a, int b) {
    const PortAreaRoom* ra = &portAreaRooms[a];
    const PortAreaRoom* rb = &portAreaRooms[b];
    const f32 ax = ra->x + 0.5f, ay = ra->y + 0.5f, bx = rb->x + 0.5f, by = rb->y + 0.5f;
    /* (the gaps: the lines between the cells, from the two rooms' outer edges) */
    const int y0 = ra->y < rb->y ? ra->y : rb->y, y1 = (ra->y > rb->y ? ra->y : rb->y) + 1;
    const int x0 = ra->x < rb->x ? ra->x : rb->x, x1 = (ra->x > rb->x ? ra->x : rb->x) + 1;
    Route best;
    f32 score = 1e30f;
    int gx, gy;
    if (sRouteCount >= ROUTE_MAX) {
        return;
    }
    {
        const f32 xs[2] = {ax, bx}, ys[2] = {ay, by};
        routeTry(&best, &score, a, b, xs, ys, 2);
    }
    {
        const f32 xs[3] = {ax, bx, bx}, ys[3] = {ay, ay, by};
        const f32 xt[3] = {ax, ax, bx}, yt[3] = {ay, by, by};
        routeTry(&best, &score, a, b, xs, ys, 3);
        routeTry(&best, &score, a, b, xt, yt, 3);
    }
    for (gy = y0; gy <= y1; gy++) {
        const f32 xs[4] = {ax, ax, bx, bx}, ys[4] = {ay, (f32)gy, (f32)gy, by};
        routeTry(&best, &score, a, b, xs, ys, 4);
    }
    for (gx = x0; gx <= x1; gx++) {
        const f32 xs[4] = {ax, (f32)gx, (f32)gx, bx}, ys[4] = {ay, ay, by, by};
        routeTry(&best, &score, a, b, xs, ys, 4);
    }
    for (gy = y0; gy <= y1; gy++) {
        for (gx = x0; gx <= x1; gx++) {
            const f32 xs[5] = {ax, ax, (f32)gx, (f32)gx, bx}, ys[5] = {ay, (f32)gy, (f32)gy, by, by};
            const f32 xt[5] = {ax, (f32)gx, (f32)gx, bx, bx}, yt[5] = {ay, ay, (f32)gy, (f32)gy, by};
            routeTry(&best, &score, a, b, xs, ys, 5);
            routeTry(&best, &score, a, b, xt, yt, 5);
        }
    }
    sRoutes[sRouteCount++] = best;
}

/* the area's links routed, when its rooms changed (the world's page builds its picked area each frame) */
static void routesBuild(void) {
    int pairA[ROUTE_MAX], pairB[ROUTE_MAX], dist[ROUTE_MAX];
    int pairs = 0, i, j, boxes = 0, links = 0, bends = 0;
    unsigned sig = 2166136261u ^ (unsigned)sPin;
    for (i = 0; i < sRoomCount; i++) {
        sig = (sig ^ (unsigned)sRooms[i]) * 16777619u;
    }
    if (sig == sRouteSig) {
        return;
    }
    sRouteSig = sig;
    sRouteCount = 0;
    for (i = 0; i < portAreaExitCount; i++) {
        const PortAreaExit* e = &portAreaExits[i];
        const int to = e->toRoom >= 0 ? e->toRoom : roomIndex(e->to);
        if (!inArea(e->room)) {
            continue;
        }
        if (inArea(to)) {
            int seen = 0;
            if (to <= e->room) {
                continue; /* (drawn once, from the lower room, as before) */
            }
            for (j = 0; j < pairs && !seen; j++) {
                seen = pairA[j] == e->room && pairB[j] == to;
            }
            if (!seen && pairs < ROUTE_MAX) {
                const int ddx = portAreaRooms[e->room].x - portAreaRooms[to].x;
                const int ddy = portAreaRooms[e->room].y - portAreaRooms[to].y;
                pairA[pairs] = e->room;
                pairB[pairs] = to;
                dist[pairs++] = (ddx < 0 ? -ddx : ddx) + (ddy < 0 ? -ddy : ddy);
            }
        } else if (e->dir > 0 && e->dir <= 8 && sRouteCount < ROUTE_MAX) {
            /* a way out of the area: in a link's way too (whether its stub shows or not) */
            Route* r = &sRoutes[sRouteCount++];
            r->n = 2;
            r->a = r->b = e->room;
            r->x[0] = portAreaRooms[e->room].x + 0.5f;
            r->y[0] = portAreaRooms[e->room].y + 0.5f;
            r->x[1] = r->x[0] + kDir[e->dir][0] * 0.55f;
            r->y[1] = r->y[0] + kDir[e->dir][1] * 0.55f;
        }
    }
    for (i = 1; i < pairs; i++) { /* the nearest first */
        for (j = i; j > 0 && dist[j] < dist[j - 1]; j--) {
            int t = dist[j];
            dist[j] = dist[j - 1], dist[j - 1] = t;
            t = pairA[j], pairA[j] = pairA[j - 1], pairA[j - 1] = t;
            t = pairB[j], pairB[j] = pairB[j - 1], pairB[j - 1] = t;
        }
    }
    for (i = 0; i < pairs; i++) {
        routeLink(pairA[i], pairB[i]);
    }
    for (i = 0; i < sRouteCount; i++) { /* (tests: what is left crossed, each crossing counted once) */
        if (sRoutes[i].a != sRoutes[i].b) {
            int nb, nl;
            routeScore(&sRoutes[i], i, &nb, &nl);
            boxes += nb;
            links += nl;
            bends += sRoutes[i].n - 2;
        }
    }
    printf("[warpmap] links %s: %d, %d bends, %d boxes crossed, %d links crossed\n", kPins[sPin].area, pairs, bends,
           boxes, links);
    fflush(stdout);
}

static void drawArea(WindowWork* wp, const Grid* g, f32 ox, f32 oy, int mini, int picked) {
    const char* here = hereRoom();
    const f32 thick = mini ? 1.5f : 3.0f;
    int i, k;
    (void)wp;
    /* the ways between them (routed), then the ways out of the area */
    routesBuild();
    for (i = 0; i < sRouteCount; i++) {
        const Route* r = &sRoutes[i];
        for (k = 0; r->a != r->b && k + 1 < r->n; k++) {
            const f32 x0 = ox + g->left + r->x[k] * g->cell, y0 = oy + g->top - r->y[k] * g->cell;
            const f32 x1 = ox + g->left + r->x[k + 1] * g->cell, y1 = oy + g->top - r->y[k + 1] * g->cell;
            line(x0, y0, x1, y1, thick, kInk);
            if (k > 0) { /* (the bend's corner filled) */
                box(x0 - thick / 2.0f, y0 + thick / 2.0f, thick, thick, kInk);
            }
        }
    }
    for (i = 0; i < portAreaExitCount; i++) {
        const PortAreaExit* e = &portAreaExits[i];
        const int to = e->toRoom >= 0 ? e->toRoom : roomIndex(e->to);
        f32 ax, ay, bx, by;
        if (!inArea(e->room)) {
            continue;
        }
        roomAt(g, e->room, &ax, &ay);
        if (inArea(to)) {
            continue; /* (routed above) */
        } else if (e->dir > 0 && e->dir <= 8 && !mini && (!sTravel || portTravelWayKnown(i))) {
            bx = ax + kDir[e->dir][0] * g->cell * 0.55f;
            by = ay - kDir[e->dir][1] * g->cell * 0.55f;
            line(ox + ax, oy + ay, ox + bx, oy + by, 3.0f, kAway);
            diamond(ox + bx, oy + by, 3.5f, kAway);
        }
    }
    for (k = 0; k < sRoomCount; k++) {
        const int room = sRooms[k];
        const PortAreaRoom* r = &portAreaRooms[room];
        f32 cx, cy, tx, ty;
        roomAt(g, room, &cx, &cy);
        cx += ox;
        cy += oy;
        tx = cx - g->tileW / 2.0f;
        ty = cy + g->tileH / 2.0f;
        if (mini) {
            box(tx - 1.0f, ty + 1.0f, g->tileW + 2.0f, g->tileH + 2.0f, kFrame);
            box(tx, ty, g->tileW, g->tileH, strcmp(r->map, here) == 0 ? kPicked : kPaper);
        } else {
            char label[8];
            const f32 s = g->tileH < 30.0f ? g->tileH / 34.0f : 0.8f;
            if (k == picked) {
                box(tx - 3.0f, ty + 3.0f, g->tileW + 6.0f, g->tileH + 6.0f, kWhite);
            }
            if (g->tileW >= 16.0f && g->tileH >= 16.0f) {
                winKirinukiGX(wp, 0, tx, ty, g->tileW, g->tileH);
            } else {
                box(tx - 1.0f, ty + 1.0f, g->tileW + 2.0f, g->tileH + 2.0f, kFrame);
                box(tx, ty, g->tileW, g->tileH, kPaper);
            }
            if (k == picked) {
                box(tx + 3.0f, ty - 3.0f, g->tileW - 6.0f, g->tileH - 6.0f, kPicked);
            }
            if (sTravel && portTravelArriveRefusal(room) != NULL && strcmp(r->map, here) != 0) { /* (Mario's own: not shut) */
                box(tx, ty, g->tileW, g->tileH, kShut);
            }
            snprintf(label, sizeof(label), "%s", r->map + 4); /* the room's number ("01") */
            textMid(cx, cy + s * 13.0f, g->tileW - 4.0f, s, kBlack, label); /* (grey read as a room that can't be picked) */
        }
        if (strcmp(r->map, here) == 0 && !mini) { /* Mario is here: the Journal's red */
            diamond(tx + g->tileW - 2.0f, ty - 2.0f, 5.0f, kMario);
        }
    }
}

/* --- the page --- */

/* the rooms' hand: its size, so it fits in the gap under a room (the hand is about 30 long; at most the
   Settings strip's 0.6) */
static f32 areaHand(void) {
    const Grid g = areaGrid();
    const f32 s = (g.cell - g.tileH + 2.0f) / 30.0f;
    return s > 0.6f ? 0.6f : s < 0.4f ? 0.4f : s;
}

static void pointAt(WindowWork* wp) {
    f32 x, y;
    if (sLevel == LEVEL_SPECIAL) {
        wp->helpTgtX = SP_X + 2.0f;
        wp->helpTgtY = SP_ROWS_TOP - (sSpecialCur - sSpecialTop) * SP_STEP - SP_STEP / 2.0f + 4.0f;
    } else if (sLevel == LEVEL_WORLD) {
        pinAt(sPin, &x, &y);
        wp->helpTgtX = x - 12.0f;
        wp->helpTgtY = y;
    } else if (sLevel == LEVEL_AREA) {
        /* under the room's box, small and pointing up (areaHand), at its left half: beside it, the hand's
           full size lay over the next room's number ("09" under it on 10, the Pirate's Grotto, playtest1),
           and in the middle it lay on a link down */
        const Grid g = areaGrid();
        roomAt(&g, sRooms[sRoom], &x, &y);
        wp->helpTgtX = x - g.tileW * 0.25f;
        wp->helpTgtY = y - g.tileH / 2.0f - 15.0f * areaHand() + 2.0f;
    } else {
        wp->helpTgtX = waysX() + 2.0f;
        wp->helpTgtY = WAYS_TOP - 40.0f - (sWay - sWayTop) * WAY_STEP - WAY_STEP / 2.0f + 4.0f;
    }
}

static void enterArea(int pin) {
    char name[64];
    sPin = pin;
    areaBuild(pin);
    sLevel = LEVEL_AREA;
    printf("[warpmap] area %s (%d rooms): %s\n", kPins[pin].area, sRoomCount, pinName(pin, name, sizeof(name)));
    fflush(stdout);
}

static void wmOpen(int arg) {
    const char* want = getenv("TTYD_WARPMAP_AREA");
    int pin = pinOf(want != NULL ? want : gp != NULL ? gp->currentAreaName : NULL);
    (void)arg;
    sPin = pin >= 0 ? pin : 0;
    sLevel = LEVEL_WORLD;
    sMessage = NULL;
    sTravel = 0;
    sTour = getenv("TTYD_WARPMAP_TOUR") != NULL;
    sTourStep = 0;
    sTourWait = 40;
    wmFree();
    wmLoad();
    printf("[warpmap] open on %s\n", kPins[sPin].area);
    fflush(stdout);
}


/* the nearest of n points (px, py) from (x, y) in the stick's direction (dx, dy; y up), or -1 */
static int nearest(f32 x, f32 y, f32 dx, f32 dy, const f32* px, const f32* py, int n, int self) {
    int i, best = -1;
    f32 bestScore = 1e9f;
    for (i = 0; i < n; i++) {
        const f32 vx = px[i] - x, vy = py[i] - y;
        const f32 along = vx * dx + vy * dy;
        const f32 across = fabsf(vx * dy - vy * dx);
        f32 score;
        if (i == self || along <= 0.5f || across > along * 2.5f) {
            continue;
        }
        score = along + across * 2.0f;
        if (score < bestScore) {
            bestScore = score;
            best = i;
        }
    }
    return best;
}

static int stickDir(WindowWork* wp, f32* dx, f32* dy) {
    *dx = (wp->dirRep & DEMO_STICK_RIGHT) ? 1.0f : (wp->dirRep & DEMO_STICK_LEFT) ? -1.0f : 0.0f;
    *dy = (wp->dirRep & DEMO_STICK_UP) ? 1.0f : (wp->dirRep & DEMO_STICK_DOWN) ? -1.0f : 0.0f;
    if (*dx != 0.0f && *dy != 0.0f) {
        *dx *= 0.7071f;
        *dy *= 0.7071f;
    }
    return *dx != 0.0f || *dy != 0.0f;
}

/* why Practice's warp is refused now, one reason (portRoomWarpRefusal's), or NULL. (The help box is the game's
   font: a mode isn't named, the Start menu's first row leaves it.) */
static const char* warpWhy(void) {
    const char* why = portRoomWarpRefusal();
    if (why != NULL && why == portPracticeModeRefusal()) {
        return "Not while a mode runs.";
    }
    return why;
}

static int warpNow(void) {
    const PortAreaExit* e = sWay >= SAFE_ROWS ? &portAreaExits[sWays[sWay - SAFE_ROWS]] : NULL;
    const char* map = portAreaRooms[sRooms[sRoom]].map;
    if (gPortCompanionMenu && sTravel) {
        /* the second screen's fast travel: the game travels, at the point its own Start menu could open, with
           the same rules (portTravelRequest); a refusal is said over the game's picture. (The warp itself is
           Practice's, on the game's own screen only.) */
        if (e == NULL) {
            sMessage = "Mario hasn't been here yet.";
            return 0;
        }
        portCompanionTapValue(PORT_COMPANION_TAP_TRAVEL, (unsigned)sWays[sWay - SAFE_ROWS]);
        printf("[warpmap] the second screen's trip: %s %s, sent to the game\n", map, e->hit);
        fflush(stdout);
        return 1;
    }
    if (sTravel) {
        sMessage = e != NULL ? portTravelRequest(sWays[sWay - SAFE_ROWS]) : "Mario hasn't been here yet.";
        return sMessage == NULL;
    }
    if (!portRoomWarpRequest(map, e != NULL ? e->hit : NULL)) {
        sMessage = warpWhy() != NULL ? warpWhy() : "Only in the field.";
        return 0;
    }
    printf("[warpmap] warp %s %s\n", map, e != NULL ? e->hit : "(safe spawn)");
    fflush(stdout);
    return 1;
}

/* the mouse and touch: what is under the pointer picked; 1 when a click chose the picked one */
static int pointer(void) {
    f32 gx, gy;
    const int kind = portMenuPoint(&gx, &gy);
    int i;
    if (kind == 0) {
        return 0;
    }
    if (sLevel == LEVEL_SPECIAL) {
        for (i = sSpecialTop; i < sSpecialCount && i < sSpecialTop + SP_SHOWN; i++) {
            const f32 top = SP_ROWS_TOP - (i - sSpecialTop) * SP_STEP;
            if (gx >= SP_X && gx < SP_X + SP_W && gy <= top && gy > top - SP_STEP) {
                if (i == sSpecialCur) {
                    return kind == 1;
                }
                sSpecialCur = i;
                /* (a click or tap on the first or last row shown scrolls one on: the list by mouse and touch) */
                if (i == sSpecialTop + SP_SHOWN - 1 && i + 1 < sSpecialCount) {
                    sSpecialTop++;
                } else if (i == sSpecialTop && sSpecialTop > 0) {
                    sSpecialTop--;
                }
                psndSFXOn((const char*)0x20005);
                return 0;
            }
        }
        return 0;
    }
    if (sLevel == LEVEL_WORLD) {
        int best = -1;
        f32 bestD = 14.0f * 14.0f;
        for (i = 0; i < PINS; i++) {
            f32 x, y;
            pinAt(i, &x, &y);
            if ((x - gx) * (x - gx) + (y - gy) * (y - gy) < bestD) {
                bestD = (x - gx) * (x - gx) + (y - gy) * (y - gy);
                best = i;
            }
        }
        if (best < 0) {
            return 0;
        }
        if (best == sPin) {
            return kind == 1;
        }
        sPin = best;
        psndSFXOn((const char*)0x20005);
        printf("[warpmap] picked %s (%s)\n", kPins[best].area, kind == 1 ? "a click or tap" : "the pointer over it");
        fflush(stdout);
        return 0;
    }
    if (sLevel == LEVEL_AREA) {
        const Grid g = areaGrid();
        for (i = 0; i < sRoomCount; i++) {
            f32 x, y;
            roomAt(&g, sRooms[i], &x, &y);
            if (fabsf(gx - x) <= g.tileW / 2.0f + 3.0f && fabsf(gy - y) <= g.tileH / 2.0f + 3.0f) {
                if (i == sRoom) {
                    return kind == 1;
                }
                sRoom = i;
                psndSFXOn((const char*)0x20005);
                if (kind == 1) {
                    printf("[warpmap] picked %s\n", portAreaRooms[sRooms[i]].map);
                    fflush(stdout);
                }
                return 0;
            }
        }
        return 0;
    }
    {
        const f32 x0 = waysX();
        const int shown = sWayCount + SAFE_ROWS < WAYS_SHOWN ? sWayCount + SAFE_ROWS : WAYS_SHOWN;
        for (i = 0; i < shown; i++) {
            const f32 top = WAYS_TOP - 40.0f - i * WAY_STEP;
            if (gx >= x0 && gx < x0 + WAYS_W && gy <= top && gy > top - WAY_STEP) {
                if (sWayTop + i == sWay) {
                    return kind == 1;
                }
                sWay = sWayTop + i;
                psndSFXOn((const char*)0x20005);
                return 0;
            }
        }
    }
    return 0;
}

/* $TTYD_WARPMAP_TOUR: every area's dot picked, then its rooms, a picture of each */
static int tourTick(WindowWork* wp) {
    static char sShot[64];
    wp->buttonTrg = 0;
    wp->dirRep = 0;
    if (--sTourWait > 0) {
        return 1;
    }
    if (sShot[0] != '\0') { /* the view set last step, the glove there by now */
        portMenuCrawlShot(sShot);
        sShot[0] = '\0';
        sTourWait = 4;
        return 1;
    }
    if (sTourStep >= PINS * 2) {
        sTour = 0;
        sLevel = LEVEL_WORLD;
        printf("[warpmap] tour done\n");
        fflush(stdout);
        return 0;
    }
    if (sTourStep % 2 == 0) {
        sLevel = LEVEL_WORLD;
        sPin = sTourStep / 2;
        snprintf(sShot, sizeof(sShot), "warpmap_world_%s", kPins[sPin].area);
    } else {
        enterArea(sTourStep / 2);
        snprintf(sShot, sizeof(sShot), "warpmap_area_%s", kPins[sPin].area);
    }
    sTourWait = 20;
    sTourStep++;
    return 1;
}

static int wmMain(WindowWork* wp) {
    int click;
    f32 dx, dy;
    if (!sTravel) {
        wmLoad();
    }
    if (sTour) {
        tourTick(wp);
        pointAt(wp);
        return 0;
    }
    click = pointer();
    if (wp->buttonTrg & PAD_BUTTON_B) {
        psndSFXOn((const char*)0x20013);
        sMessage = NULL;
        if (sLevel == LEVEL_WORLD || (sTravel && (sLevel == LEVEL_AREA || sLevel == LEVEL_SPECIAL))) {
            wmFree();
            return -1;
        }
        sLevel--;
        pointAt(wp);
        return 0;
    }
    if ((wp->buttonTrg & PAD_BUTTON_X) && !sTravel) { /* the list: the full settings page, on the warp's tab */
        psndSFXOn((const char*)0x20012);
        portSettingsOpenAt("Practice");
        return 0;
    }
    if (sLevel == LEVEL_SPECIAL) {
        if (click || (wp->buttonTrg & PAD_BUTTON_A)) {
            const int place = sSpecialCount > 0 ? sSpecial[sSpecialCur] : -2;
            const char* why = NULL;
            sMessage = place == -1 ? portSpecialLeave() : place >= 0 ? portSpecialRequest(place)
                     : place == SP_SCREENING ? (portScreeningRoomVisit(&why) ? NULL : why)
                     : place == SP_HAVEN     ? portPm64HavenTravel()
                                             : "Not seen in the story yet.";
            if (sMessage == NULL) {
                psndSFXOn((const char*)0x20012);
                wmFree();
                return -2; /* the whole menu closed: the trip once Mario has the controls */
            }
            psndSFXOn((const char*)0x20014); /* (the buzzer; the help box says why) */
        } else if (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN)) {
            const int to = sSpecialCur + ((wp->dirRep & DEMO_STICK_UP) ? -1 : 1);
            if (to >= 0 && to < sSpecialCount) {
                sSpecialCur = to;
                sSpecialTop = to < sSpecialTop ? to : to >= sSpecialTop + SP_SHOWN ? to - SP_SHOWN + 1 : sSpecialTop;
                sMessage = NULL;
                psndSFXOn((const char*)0x20005);
            }
        }
        pointAt(wp);
        return 0;
    }
    if (click || (wp->buttonTrg & PAD_BUTTON_A)) {
        psndSFXOn((const char*)0x20012);
        sMessage = NULL;
        if (sLevel == LEVEL_WORLD) {
            enterArea(sPin);
        } else if (sLevel == LEVEL_AREA && sTravel && sRoomCount > 0 &&
                   portTravelArriveRefusal(sRooms[sRoom]) != NULL) {
            /* (the buzzer; the help box already says why, per room: wmHelp. Set as the message it read the story's
               refusal on Mario's own room, and kept it as the cursor moved on) */
            psndSFXOn((const char*)0x20014);
            printf("[warpmap] room %s refused: %s\n", portAreaRooms[sRooms[sRoom]].map,
                   portTravelArriveRefusal(sRooms[sRoom]));
            fflush(stdout);
        } else if (sLevel == LEVEL_AREA && sRoomCount > 0) {
            waysBuild();
            sLevel = LEVEL_WAYS;
            printf("[warpmap] room %s (%d ways in)\n", portAreaRooms[sRooms[sRoom]].map, sWayCount);
            fflush(stdout);
        } else if (warpNow()) {
            wmFree();
            return -2; /* the whole menu closed: the warp once Mario has the controls */
        }
    } else if (sLevel == LEVEL_WAYS && (wp->dirRep & (DEMO_STICK_UP | DEMO_STICK_DOWN))) {
        const int to = sWay + ((wp->dirRep & DEMO_STICK_UP) ? -1 : 1);
        if (to >= 0 && to < sWayCount + SAFE_ROWS) {
            sWay = to;
            psndSFXOn((const char*)0x20005);
        }
    } else if (sLevel != LEVEL_WAYS && stickDir(wp, &dx, &dy)) {
        f32 px[AREA_ROOMS > PINS ? AREA_ROOMS : PINS], py[AREA_ROOMS > PINS ? AREA_ROOMS : PINS];
        int i, to;
        if (sLevel == LEVEL_WORLD) {
            for (i = 0; i < PINS; i++) {
                pinAt(i, &px[i], &py[i]);
            }
            to = nearest(px[sPin], py[sPin], dx, dy, px, py, PINS, sPin);
            if (to >= 0) {
                sPin = to;
            }
        } else {
            const Grid g = areaGrid();
            for (i = 0; i < sRoomCount; i++) {
                roomAt(&g, sRooms[i], &px[i], &py[i]);
            }
            to = nearest(px[sRoom], py[sRoom], dx, dy, px, py, sRoomCount, sRoom);
            if (to >= 0) {
                sRoom = to;
                sMessage = NULL; /* (a refusal was the room before's) */
            }
        }
        if (to >= 0) {
            psndSFXOn((const char*)0x20005);
        }
    }
    if (sWay < sWayTop) {
        sWayTop = sWay;
    } else if (sWay >= sWayTop + WAYS_SHOWN) {
        sWayTop = sWay - WAYS_SHOWN + 1;
    }
    pointAt(wp);
    return 0;
}

/* the reason the help box gives (English), logged as it changes: "[warpmap] says: <why>" (tests) */
static void saidWhy(const char* why) {
    static const char* sSaid;
    if (why != sSaid) {
        sSaid = why;
        if (why != NULL) {
            printf("[warpmap] says: %s\n", why);
            fflush(stdout);
        }
    }
}

/* "The Excess Express. " ahead of a hint, when a trip to the room goes as the game's own train ride (Poshley Heights,
   fast_travel_pc.c): the game's name for it, already in every language */
static const char* rideHint(int room, const char* hint, char* out, size_t size) {
    const char* ride = portTravelRide(room);
    if (ride == NULL) {
        return hint;
    }
    snprintf(out, size, "%s. %s", portTrGame(ride), hint);
    {
        static char last[96];
        if (strcmp(last, out) != 0) { /* (tests: said once as it is shown) */
            snprintf(last, sizeof(last), "%s", out);
            printf("[warpmap] ride shown: %s\n", out);
            fflush(stdout);
        }
    }
    return out;
}

static const char* wmHelp(void) {
    const char* t;
    char line[384];
    char ride[384];
    saidWhy(NULL);
    if (sMessage != NULL) {
        saidWhy(sMessage);
        t = portTrGame(sMessage);
    } else if (sLevel == LEVEL_SPECIAL) {
        /* a greyed place says why as it is picked (not only once {A} buzzes) */
        const int place = sSpecialCount > 0 ? sSpecial[sSpecialCur] : -2;
        const char* why = place >= 0 ? portSpecialRefusal(place) : NULL;
        if (why != NULL) {
            saidWhy(why);
            snprintf(line, sizeof(line), "%s %s", portTrGame(why), portTrGame("{B}: the map."));
            t = line;
        } else {
            t = portTrGame("{A}: go there. {B}: back.");
        }
    } else if (sTravel && sLevel == LEVEL_AREA && sRoomCount > 0) {
        /* the picked room, why or how at once (not only when {A} buzzes): Mario's own room says so (it read
           "The story doesn't let Mario go there now." on the room he stood in, playtest1); then the room's own
           refusal (not been, the story, no way in known); then what keeps Mario from leaving (a scene, Only
           Mario, a follower...); else {A} */
        const int room = sRooms[sRoom];
        const char* leave = portTravelDepartRefusal();
        const char* why = portTravelArriveRefusal(room);
        if (why == NULL) {
            why = leave;
        }
        if (strcmp(portAreaRooms[room].map, hereRoom()) == 0 && leave == NULL) {
            snprintf(line, sizeof(line), "%s %s", portTrGame("Mario is here."),
                     portTrGame(why == NULL ? "{A}: this room's ways in. {B}: the map." : "{B}: the map."));
        } else if (strcmp(portAreaRooms[room].map, hereRoom()) == 0) {
            /* (what keeps him: "Not now: the story keeps Mario here." says he's here; two lines in the box) */
            saidWhy(leave);
            snprintf(line, sizeof(line), "%s %s", portTrGame(leave), portTrGame("{B}: the map."));
        } else if (why != NULL) {
            saidWhy(why);
            snprintf(line, sizeof(line), "%s %s", portTrGame(why), portTrGame("{B}: the map."));
        } else {
            snprintf(line, sizeof(line), "%s",
                     rideHint(room, portTrGame("{A}: this room's ways in. {B}: the map."), ride, sizeof(ride)));
        }
        t = line;
    } else if (sTravel && sLevel == LEVEL_AREA) {
        t = portTrGame("{A}: this room's ways in. {B}: the map.");
    } else if (sTravel && portTravelDepartRefusal() != NULL) {
        /* the ways in: what keeps Mario from leaving, as the room said it, before {A} */
        saidWhy(portTravelDepartRefusal());
        snprintf(line, sizeof(line), "%s %s", portTrGame(portTravelDepartRefusal()), portTrGame("{B}: the map."));
        t = line;
    } else if (sTravel) {
        /* (the ways of the picked room; on the world map, Poshley Heights' pin is its station's) */
        const int room = sLevel == LEVEL_WORLD ? (sPin >= 0 && sPin < PINS && strcmp(kPins[sPin].area, "pik") == 0 ? portAreaRoomFind("pik_00") : -1)
                                                : (sRoomCount > 0 ? sRooms[sRoom] : -1);
        t = rideHint(room, portTrGame("{A}: travel there. {B}: back."), ride, sizeof(ride));
    } else if (sLevel == LEVEL_WAYS && warpWhy() != NULL) {
        /* Practice's warp: why it can't go now, as the way is picked */
        saidWhy(warpWhy());
        snprintf(line, sizeof(line), "%s %s", portTrGame(warpWhy()), portTrGame("{B}: back."));
        t = line;
    } else if (sLevel == LEVEL_WORLD) {
        t = portTrGame("{A}: this area's rooms. {X}: the room list. {B}: back.");
    } else if (sLevel == LEVEL_AREA) {
        t = portTrGame("{A}: this room's ways in. {B}: the world map.");
    } else {
        snprintf(line, sizeof(line), "%s %s", portTrGame("{A}: warp there. {B}: back."),
                 portTrGame("A warp counts as practice: no achievements until a file is loaded."));
        t = line;
    }
    portPauseWrap(t, sHelp, sizeof(sHelp));
    return sHelp;
}

static void worldDisp(WindowWork* wp, f32 x, f32 y) {
    char name[64], line[64];
    const char* hereArea = gp != NULL ? gp->currentAreaName : "";
    int i;
    /* the Journal's map in a dark rule */
    box(x + MAP_X - 2.0f, y + MAP_TOP + 2.0f, MAP_W + 4.0f, MAP_H + 4.0f, kFrame);
    if (sMapRes != NULL) {
        wmImage(*(TEXPalette**)sMapRes->data, x + MAP_X, y + MAP_TOP, MAP_W, MAP_H);
    } else {
        box(x + MAP_X, y + MAP_TOP, MAP_W, MAP_H, kPaper);
    }
    winTexInit(*(TEXPalette**)wp->res->data);
    for (i = 0; i < PINS; i++) {
        f32 px, py;
        pinAt(i, &px, &py);
        if (i == sPin) {
            winTexSet(((gp->retraceCount >> 4) & 1) ? 0xB9 : 0xBA, (Vec){x + px, y + py, 0.0f}, (Vec){1.0f, 1.0f, 1.0f},
                      kWhite);
        } else {
            winTexSet(0xBA, (Vec){x + px, y + py, 0.0f}, (Vec){0.8f, 0.8f, 1.0f}, kWhite);
        }
    }
    for (i = 0; i < PINS; i++) { /* Mario's area */
        f32 px, py;
        if (strncmp(kPins[i].area, hereArea, 3) == 0) {
            pinAt(i, &px, &py);
            diamond(x + px + 8.0f, y + py + 8.0f, 4.5f, kMario);
        }
    }
    /* beside it: the picked area's name, its rooms */
    text(x + SIDE_X, y + PANEL_TOP - 14.0f, SIDE_W, 0.8f * GROW, kHeading, pinName(sPin, name, sizeof(name)), 0);
    snprintf(line, sizeof(line), portTrGame("%d rooms"), roomCountOf(kPins[sPin].area));
    text(x + SIDE_X, y + PANEL_TOP - 14.0f - 30.0f * GROW, SIDE_W, 0.65f * GROW, kGrey, line, 0);
    if (strncmp(kPins[sPin].area, hereArea, 3) == 0) {
        snprintf(line, sizeof(line), "%s", portTrGame("Mario is here."));
        plain(line);
        text(x + SIDE_X, y + PANEL_TOP - 14.0f - 52.0f * GROW, SIDE_W, 0.65f * GROW, kMario, line, 0);
    }
    {
        Grid g;
        const int was = sRoom;
        areaBuild(sPin);
        sRoom = was;
        g = gridIn(SIDE_X, PANEL_TOP - 96.0f, SIDE_W, PANEL_H - 108.0f, 30.0f, 1);
        box(x + SIDE_X - 4.0f, y + PANEL_TOP - 92.0f, SIDE_W + 8.0f, PANEL_H - 100.0f, (GXColor){0xE4, 0xDA, 0xC0, 0xFF});
        drawArea(wp, &g, x, y, 1, -1);
    }
    if (sMapMissing) {
        text(x + MAP_X + 8.0f, y + MAP_TOP - 8.0f, MAP_W - 16.0f, 0.6f, kGrey, "map7.tpl", 0);
    }
}

/* --- fast travel's side column --- */

/* a pin's place on the small map (the column's) */
static void miniPinAt(int pin, f32 x, f32 y, f32* px, f32* py) {
    const f32 s = MINI_H / 480.0f;
    *px = x + COL_X + COL_W / 2.0f + kPins[pin].x * s;
    *py = y + MINI_TOP - MINI_H / 2.0f + kPins[pin].y * s;
}

/* the picked room's picture as it shows now: 2 a picture, 1 Mario hasn't been in it (a hub the story has
   passed), 0 no picture of it yet; logged as it changes (tests) */
static void previewSaid(const char* map, int kind) {
    static char sSaidRoom[8];
    static int sSaidKind = -1;
    if (strcmp(sSaidRoom, map) == 0 && sSaidKind == kind) {
        return;
    }
    snprintf(sSaidRoom, sizeof(sSaidRoom), "%s", map);
    sSaidKind = kind;
    printf("[travel] preview %s: %s\n", map, kind == 2 ? "picture" : kind == 1 ? "not visited yet" : "no picture yet");
    fflush(stdout);
}

static void travelSide(WindowWork* wp, f32 x, f32 y) {
    static const GXColor kShade = {0x00, 0x00, 0x00, 0x90};
    static const GXColor kFlag = {0xE0, 0x30, 0x28, 0xFF};
    const int room = sRooms[sRoom];
    const char* map = portAreaRooms[room].map;
    const char* hereArea = gp != NULL ? gp->currentAreaName : "";
    const int here = strcmp(map, hereRoom()) == 0;
    const char* shut = portTravelArriveRefusal(room);
    const u32 t = gp != NULL ? gp->retraceCount : 0;
    FileEntry* res = wp->mapRes != NULL ? wp->mapRes : sMapRes; /* (the Journal's own: its chapter's map) */
    char line[96];
    f32 dx, dy, hx = 0.0f, hy = 0.0f, sx, sy, bob;
    int i, herePin = -1, steps;

    /* the Journal's map, small, in a dark rule */
    if (res == NULL) {
        wmLoad();
    }
    box(x + COL_X - 2.0f, y + MINI_TOP + 2.0f, COL_W + 4.0f, MINI_H + 4.0f, kFrame);
    if (res != NULL) {
        wmImage(*(TEXPalette**)res->data, x + COL_X, y + MINI_TOP, COL_W, MINI_H);
    } else {
        box(x + COL_X, y + MINI_TOP, COL_W, MINI_H, kPaper);
    }
    miniPinAt(sPin, x, y, &dx, &dy);
    for (i = 0; i < PINS; i++) {
        if (strncmp(kPins[i].area, hereArea, 3) == 0) {
            herePin = i;
            miniPinAt(i, x, y, &hx, &hy);
            break;
        }
    }
    winTexInit(*(TEXPalette**)wp->res->data);
    /* the way there: the Journal's small dots from Mario's place to the pin's, walking along it */
    if (herePin >= 0 && herePin != sPin) {
        const f32 len = sqrtf((dx - hx) * (dx - hx) + (dy - hy) * (dy - hy));
        steps = (int)(len / 7.0f);
        for (i = 1; i < steps; i++) {
            const f32 k = ((f32)i + (f32)(t % 20u) / 20.0f) / (f32)steps;
            if (k < 1.0f) {
                winTexSet(0xB8, (Vec){hx + (dx - hx) * k, hy + (dy - hy) * k, 0.0f}, (Vec){0.45f, 0.45f, 1.0f},
                          kWhite);
            }
        }
    }
    /* the place: the Journal's blinking dot, a paper flag on it bobbing (the map pins' flag, small) */
    winTexSet(((t >> 4) & 1) ? 0xB9 : 0xBA, (Vec){dx, dy, 0.0f}, (Vec){0.6f, 0.6f, 1.0f}, kWhite);
    bob = 2.0f * fabsf(sinf((f32)t / 9.0f));
    box(dx - 2.0f, dy + 21.0f + bob, 4.0f, 22.0f, kWhite);
    box(dx - 2.0f, dy + 21.0f + bob, 17.0f, 12.0f, kWhite);
    box(dx - 1.0f, dy + 20.0f + bob, 2.0f, 20.0f, kFrame);
    box(dx - 1.0f, dy + 20.0f + bob, 15.0f, 10.0f, kFrame);
    box(dx + 1.0f, dy + 19.0f + bob, 12.0f, 8.0f, kFlag);
    /* Mario's place: the Journal's red, pulsing */
    if (herePin >= 0) {
        const f32 r = 4.0f + 1.0f * sinf((f32)t / 6.0f);
        diamond(hx, hy, r + 1.5f, kWhite);
        diamond(hx, hy, r, kMario);
    }

    /* the room's picture, or its name card */
    sx = x + SNAP_X;
    sy = y + SNAP_TOP;
    box(sx - SNAP_EDGE - 1.0f, sy + SNAP_EDGE + 1.0f, SNAP_W + 2.0f * SNAP_EDGE + 2.0f, SNAP_H + 2.0f * SNAP_EDGE + 2.0f,
        kFrame);
    box(sx - SNAP_EDGE, sy + SNAP_EDGE, SNAP_W + 2.0f * SNAP_EDGE, SNAP_H + 2.0f * SNAP_EDGE, kWhite);
    if (portAreaMineVisited(room) && portRoomThumbDraw(map, sx, sy, SNAP_W, SNAP_H)) {
        previewSaid(map, 2);
        if (shut != NULL && !here) {
            box(sx, sy, SNAP_W, SNAP_H, kShut);
        }
    } else {
        char name[64];
        const int seen = portAreaMineVisited(room);
        previewSaid(map, seen ? 0 : 1);
        winKirinukiGX(wp, 0, sx, sy, SNAP_W, SNAP_H);
        pinName(sPin, name, sizeof(name));
        textMid(sx + SNAP_W / 2.0f, sy - 18.0f, SNAP_W - 14.0f, 0.62f, kHeading, name);
        roomLabel(map, line, sizeof(line));
        /* (with the foot's strip below, the lines step up over it: "No picture yet" was drawn under "Mario is
           here.") */
        textMid(sx + SNAP_W / 2.0f, sy - ((here || shut != NULL) ? 37.0f : 40.0f), SNAP_W - 14.0f, 0.62f, kBlack,
                line);
        snprintf(line, sizeof(line), "%s", portTrGame(seen ? "No picture yet" : "Not visited yet"));
        plain(line);
        textMid(sx + SNAP_W / 2.0f, sy - ((here || shut != NULL) ? 56.0f : 66.0f), SNAP_W - 14.0f, 0.55f, kGrey,
                line);
    }
    /* across its foot: Mario is here, or that it can't be gone to now */
    if (here || shut != NULL) {
        snprintf(line, sizeof(line), "%s", portTrGame(here ? "Mario is here." : "Can't go there now."));
        plain(line);
        box(sx, sy - SNAP_H + 20.0f, SNAP_W, 20.0f, kShade);
        textMid(sx + SNAP_W / 2.0f, sy - SNAP_H + 19.0f, SNAP_W - 10.0f, 0.55f, here ? kPicked : kWhite, line);
    }
}

static void areaDisp(WindowWork* wp, f32 x, f32 y) {
    char name[64], line[64];
    const Grid g = areaGrid();
    const char* map = portAreaRooms[sRooms[sRoom]].map;
    text(x + PANEL_X + 20.0f, y + PANEL_TOP - (sTravel ? 22.0f : 12.0f), 300.0f, 0.75f * HEAD_GROW, kHeading, pinName(sPin, name, sizeof(name)), 0);
    roomLabel(map, line, sizeof(line));
    text(x + PANEL_X + PANEL_W - 20.0f, y + PANEL_TOP - (sTravel ? 22.0f : 12.0f), 160.0f, 0.75f * HEAD_GROW,
         strcmp(map, hereRoom()) == 0 ? kMario : kBlack, line, 1);
    drawArea(wp, &g, x, y, 0, sRoom);
    if (sTravel) {
        travelSide(wp, x, y);
    }
    if (sLevel == LEVEL_AREA) { /* (the hand under the room, pointing up: pointAt) */
        portPauseHandScale(areaHand());
        portPauseHandTurn(90.0f);
    }
}

static void waysDisp(WindowWork* wp, f32 x, f32 y) {
    char line[96];
    const f32 x0 = x + waysX();
    const int rows = sWayCount + SAFE_ROWS;
    const int shown = rows < WAYS_SHOWN ? rows : WAYS_SHOWN;
    int i;
    f32 tabW;
    (void)wp;
    /* the game's list window (winmgr's: white, the blue title tab), not a second sheet of the page's paper: on
       the panel of the same paper it had no edge to see at its foot */
    portUiWindow(x0, y + WAYS_TOP - 8.0f, WAYS_W, 44.0f + shown * WAY_STEP, PORT_UI_WHITE, 1.0f, 0.0f);
    if (sTravel) {
        snprintf(line, sizeof(line), "%s", portTrGame("Ways in"));
    } else {
        snprintf(line, sizeof(line), "%s  %s", portTrGame("Ways in"), portAreaRooms[sRooms[sRoom]].map);
    }
    plain(line);
    tabW = portUiTextWidth(line, 0.8f) + 32.0f;
    tabW = tabW < 110.0f ? 110.0f : tabW > WAYS_W - 80.0f ? WAYS_W - 80.0f : tabW;
    portUiTitleTab(x0 + 16.0f + tabW / 2.0f, y + WAYS_TOP + 6.0f, tabW, line, 0xFF);
    for (i = 0; i < shown; i++) {
        const int k = sWayTop + i;
        const f32 top = y + WAYS_TOP - 40.0f - i * WAY_STEP;
        if (k == sWay) {
            box(x0 + 10.0f, top, WAYS_W - 20.0f, WAY_STEP - 2.0f, kPicked);
        }
        text(x0 + 24.0f, top - 1.0f, WAYS_W - 40.0f, 0.62f * GROW, kBlack, wayName(k, line, sizeof(line)), 0);
    }
    if (rows > WAYS_SHOWN) {
        snprintf(line, sizeof(line), "%d-%d/%d", sWayTop + 1, sWayTop + shown, rows);
        text(x0 + WAYS_W - 14.0f, y + WAYS_TOP - 14.0f, 60.0f, 0.6f, kGrey, line, 1);
    }
}

/* a special place's row: its name (Mario's house keeps his name whoever plays: the brothers' house) */
static const char* specialName(int k, char* out, size_t size) {
    const int place = sSpecial[k];
    snprintf(out, size, "%s",
             place == SP_SCREENING ? portTrGame("The screening room")
             : place == SP_HAVEN   ? portTrGame("Star Haven")
             : place < 0 ? portTrGame("Back to where you came from")
             : place == 0 ? portTrGameNoPlayAs(portSpecialName(place))
                          : portTrGame(portSpecialName(place)));
    plain(out);
    return out;
}

static void specialDisp(WindowWork* wp, f32 x, f32 y) {
    char line[96];
    int i;
    f32 tabW;
    const int shown = sSpecialCount < SP_SHOWN ? sSpecialCount : SP_SHOWN;
    (void)wp;
    /* the game's list window with its blue title tab, as the Ways in list's (waysDisp): a grey inset panel with
       its name inside read as another kind of window */
    portUiWindow(x + SP_X, y + SP_TOP - 8.0f, SP_W, 48.0f + shown * SP_STEP, PORT_UI_WHITE, 1.0f, 0.0f);
    snprintf(line, sizeof(line), "%s", portTrGame("Special places"));
    plain(line);
    tabW = portUiTextWidth(line, 0.8f) + 32.0f;
    tabW = tabW < 110.0f ? 110.0f : tabW > SP_W - 40.0f ? SP_W - 40.0f : tabW;
    portUiTitleTab(x + SP_X + 16.0f + tabW / 2.0f, y + SP_TOP + 6.0f, tabW, line, 0xFF);
    if (sSpecialCount > SP_SHOWN) {
        snprintf(line, sizeof(line), "%d-%d/%d", sSpecialTop + 1, sSpecialTop + shown, sSpecialCount);
        text(x + SP_X + SP_W - 14.0f, y + SP_TOP - 14.0f, 60.0f, 0.6f, kGrey, line, 1);
    }
    for (i = sSpecialTop; i < sSpecialTop + shown; i++) {
        const f32 top = y + SP_ROWS_TOP - (i - sSpecialTop) * SP_STEP;
        const int shut = sSpecial[i] >= 0 && portSpecialRefusal(sSpecial[i]) != NULL;
        if (i == sSpecialCur) {
            box(x + SP_X + 10.0f, top, SP_W - 20.0f, SP_STEP - 2.0f, kPicked);
        }
        /* (every open place in black ink, as the game's lists; grey for one that can't be gone to now) */
        text(x + SP_X + 26.0f, top - 2.0f, SP_W - 44.0f, 0.68f * SP_GROW, shut ? kGrey : kBlack,
             specialName(i, line, sizeof(line)), 0);
    }
}

static void wmDisp(WindowWork* wp, float x, float y) {
    if (sLevel == LEVEL_SPECIAL) {
        specialDisp(wp, x, y);
        return;
    }
    /* (an area's paper 6 higher: the world map's frame under it showed a strip and its arrow over the top) */
    winKirinukiGX(wp, 0, x + PANEL_X, y + PANEL_TOP + (sLevel == LEVEL_WORLD ? 0.0f : 6.0f), PANEL_W,
                  PANEL_H + (sLevel == LEVEL_WORLD ? 0.0f : 6.0f));
    if (sLevel == LEVEL_WORLD) {
        worldDisp(wp, x, y);
    } else {
        areaDisp(wp, x, y);
        if (sLevel == LEVEL_WAYS) {
            waysDisp(wp, x, y);
        }
    }
}

static const PortPausePage kPage = {wmOpen, wmMain, wmDisp, wmHelp};

void portWarpMapOpen(void) {
    portPauseOpenPage(&kPage, 0);
}

/* --- reaching it --- */

static int sWantOpen; /* winMain opened the Start menu for the map: win_root.c opens it on the Settings tab */

const char* portWarpMapRefusal(void) {
    /* (one reason, each its own line, not "Only in the field, and not online or in a replay." for all: GitHub #79,
       #94. A mode running is said on the page, as a way is picked) */
    const char* why = portRoomWarpRefusal();
    return why != NULL && why == portPracticeModeRefusal() ? NULL : why;
}

int portWarpMapAvailable(void) {
    return portWarpMapRefusal() == NULL;
}

int portWarpMapPoll(void) {
    /* (asked for on the full page; taken here once the Start menu can open in the field) */
    if (!portWarpMapRequested()) {
        return 0;
    }
    if (!portWarpMapAvailable()) {
        return 0;
    }
    sWantOpen = 1;
    return 1;
}

int portWarpMapOpenIfRequested(void) {
    if (gPortCompanionMenu) {
        return 0; /* (the second screen's menu: the request is the game's own menu's) */
    }
    if (!sWantOpen && !(portWarpMapRequested() && portWarpMapAvailable())) {
        return 0;
    }
    sWantOpen = 0;
    portWarpMapOpen();
    return 1;
}

/* --- fast travel: the Journal's map (src/window/win_log.c), {A} on a place --- */

/* the area has a room Mario has been in */
static int travelRooms(int pin) {
    int i;
    for (i = 0; pin >= 0 && i < portAreaRoomCount; i++) {
        if (strcmp(portAreaRooms[i].area, kPins[pin].area) == 0 && portTravelRoomKnown(i)) {
            return 1;
        }
    }
    return 0;
}

GXColor portTravelJournalDot(const char* area, GXColor c) {
    static const GXColor kDark = {0x48, 0x48, 0x48, 0xFF};
    return portTravelOn() && !travelRooms(pinOf(area)) ? kDark : c;
}

/* the Journal's map: the place {A} was refused on and why, said in the help box until the glove leaves it (it was
   the buzzer alone: GitHub #79, #94, playtest2 "warp not working") */
static char sWhyArea[4];
static const char* sWhyText;

const char* portTravelJournalWhy(const char* area) {
    if (sWhyText == NULL || area == NULL || strncmp(area, sWhyArea, 3) != 0) {
        sWhyText = NULL; /* (the glove moved on) */
        return NULL;
    }
    return sWhyText;
}

int portTravelJournalOpen(WindowWork* wp, const char* area) {
    /* (tests: another area than the cursor's; "gor,nok": each open the next of the list, the last kept) */
    static int sOpens;
    const char* want = getenv("TTYD_TRAVEL_AREA");
    int k;
    for (k = 0; want != NULL && k < sOpens && strchr(want, ',') != NULL; k++) {
        want = strchr(want, ',') + 1;
    }
    sOpens++;
    const int pin = pinOf(want != NULL ? want : area);
    if (!portTravelOn() || pin < 0 || !travelRooms(pin)) {
        psndSFXOn((const char*)0x20014); /* the buzzer, and why in the help box */
        snprintf(sWhyArea, sizeof(sWhyArea), "%.3s", area != NULL ? area : "");
        sWhyText = !portTravelOn() ? "Fast travel is off (Settings, Helpers)."
                   : pin < 0       ? "Can't go there now." /* (a place of the Journal's with no rooms of its own) */
                                   : "Mario hasn't been here yet.";
        printf("[travel] place %.3s refused: %s\n", want != NULL ? want : area != NULL ? area : "", sWhyText);
        fflush(stdout);
        return 0;
    }
    sWhyText = NULL;
    psndSFXOn((const char*)0x20012);
    sTravel = 1;
    sTour = 0;
    enterArea(pin);
    /* (what keeps Mario from leaving is said at once, by the help box per room: wmHelp; browsing is still fine) */
    sMessage = NULL;
    if (portTravelDepartRefusal() != NULL) {
        printf("[travel] map opened; can't leave: %s\n", portTravelDepartRefusal());
        fflush(stdout);
    }
    pointAt(wp);
    return 1;
}

int portTravelRoomAt(const char* map, float* gx, float* gy) {
    int i;
    if (!sTravel || (sLevel != LEVEL_AREA && sLevel != LEVEL_WAYS) || map == NULL) {
        return 0;
    }
    for (i = 0; i < sRoomCount; i++) {
        if (strncmp(portAreaRooms[sRooms[i]].map, map, 6) == 0) {
            const Grid g = areaGrid();
            roomAt(&g, sRooms[i], gx, gy);
            return 1;
        }
    }
    return 0;
}

int portTravelWayAt(int row, float* gx, float* gy) {
    if (!sTravel || sLevel != LEVEL_WAYS || row < sWayTop || row >= sWayCount + SAFE_ROWS ||
        row >= sWayTop + WAYS_SHOWN) {
        return 0;
    }
    *gx = waysX() + WAYS_W / 2.0f;
    *gy = WAYS_TOP - 40.0f - (row - sWayTop) * WAY_STEP - WAY_STEP / 2.0f;
    return 1;
}

int portTravelJournalMain(WindowWork* wp) {
    static char sTag[32];
    unsigned h = 5381;
    const char* t;
    int r;
    if (wp->buttonTrg & PAD_BUTTON_START) {
        sTravel = 0;
        return -2;
    }
    r = wmMain(wp);
    if (r != 0) {
        sTravel = 0;
        return r;
    }
    /* the help box: a tag of its text, so a change is seen (winMsgEntry) */
    for (t = wmHelp(); *t != '\0'; t++) {
        h = h * 33u + (unsigned char)*t;
    }
    snprintf(sTag, sizeof(sTag), "pc_menu_travel_%08x", h);
    winMsgEntry(wp, 0, sTag, NULL);
    return 0;
}

void portTravelJournalDisp(WindowWork* wp, float x, float y) {
    if (sTravel && (sRoomCount > 0 || sLevel == LEVEL_SPECIAL)) {
        wmDisp(wp, x, y);
    }
}

int portTravelJournalCoversMap(void) {
    return !(sTravel && sLevel == LEVEL_SPECIAL);
}

/* --- the special places (port/include/port/special_places.h): {X} on the Journal's map, or its tab --- */

static void specialBuild(void) {
    int i;
    sSpecialCount = 0;
    sSpecialCur = 0;
    sSpecialTop = 0;
    if (portSpecialVisiting() >= 0) {
        sSpecial[sSpecialCount++] = -1; /* the way back first */
    }
    for (i = 0; i < portSpecialCount() && sSpecialCount < SPECIAL_MAX; i++) {
        if (portSpecialSeen(i)) {
            sSpecial[sSpecialCount++] = i;
        }
    }
    if (portPm64HavenTravelShown() && sSpecialCount < SPECIAL_MAX) {
        sSpecial[sSpecialCount++] = SP_HAVEN; /* (Star Haven's second way in, after the plaza's pipe) */
    }
    if (portScreeningOn() && sSpecialCount < SPECIAL_MAX) {
        sSpecial[sSpecialCount++] = SP_SCREENING; /* (the screening room's second way in: port/screening.h) */
    }
}

/* the key: in the map's frame at its foot, left (the Journal's map panel's coordinates), on the line of the
   pin's key at the right (journal_quests_aurora.c). Above the frame it was cut by the menu's tabs. */
#define TAB_W 190.0f
#define TAB_H 24.0f
#define TAB_X (-226.0f)
#define TAB_TOP (-94.0f)

int portTravelJournalSpecialShown(void) {
    int i;
    if (!portTravelOn() || portConsoleAccurate()) {
        return 0;
    }
    for (i = 0; i < portSpecialCount(); i++) {
        if (portSpecialSeen(i)) {
            return 1;
        }
    }
    return portSpecialVisiting() >= 0 || portScreeningOn() || portPm64HavenTravelShown();
}

int portTravelJournalSpecialHit(float gx, float gy) {
    return portTravelJournalSpecialShown() && gx >= TAB_X && gx <= TAB_X + TAB_W && gy <= TAB_TOP &&
           gy >= TAB_TOP - TAB_H;
}

void portTravelJournalSpecialTab(WindowWork* wp, float x, float y) {
    char line[96];
    if (!portTravelJournalSpecialShown()) {
        return;
    }
    (void)wp;
    portUiKey(x + TAB_X, y + TAB_TOP, TAB_W, TAB_H, 0, 0xFF); /* (the kit's key, as the pin's) */
    snprintf(line, sizeof(line), "{X} %s", portTrGame("Special places"));
    textMid(x + TAB_X + TAB_W / 2.0f, y + TAB_TOP - 4.0f, TAB_W - 16.0f, 0.6f, kBlack, line);
}

int portTravelJournalSpecial(WindowWork* wp) {
    if (!portTravelJournalSpecialShown()) {
        psndSFXOn((const char*)0x20014); /* the buzzer: nothing to show */
        return 0;
    }
    psndSFXOn((const char*)0x20012);
    specialBuild();
    sTravel = 1;
    sTour = 0;
    sRoomCount = 0;
    sLevel = LEVEL_SPECIAL;
    sMessage = NULL;
    printf("[special] list: %d rows\n", sSpecialCount);
    fflush(stdout);
    pointAt(wp);
    return 1;
}

/* --- Warp home (port/include/port/niceties.h): {Z} on the Journal's map, or its key, for Rogueport's plaza --- */

/* the key: at the map's foot, between the special places' key and the pin's */
#define HOME_X (-28.0f)
#define HOME_W 134.0f
#define HOME_SAY 150u /* frames a refusal stays on the keys */

static const char* sHomeWhy;
static unsigned sHomeWhyAt;

int portTravelJournalHomeShown(void) {
    return portTravelOn() && !portConsoleAccurate() && !gPortCompanionMenu && portTravelHomeOn();
}

int portTravelJournalHomeHit(float gx, float gy) {
    return portTravelJournalHomeShown() && gx >= HOME_X && gx <= HOME_X + HOME_W && gy <= TAB_TOP &&
           gy >= TAB_TOP - TAB_H;
}

void portTravelJournalHomeKey(WindowWork* wp, float x, float y) {
    char line[160];
    (void)wp;
    if (!portTravelJournalHomeShown()) {
        return;
    }
    if (sHomeWhy != NULL && VIGetRetraceCount() - sHomeWhyAt < HOME_SAY) {
        /* why not, over the keys' line for a moment */
        const f32 w = -TAB_X * 2.0f;
        portUiKey(x + TAB_X, y + TAB_TOP, w, TAB_H, 0, 0xFF);
        snprintf(line, sizeof(line), "%s", portTrGame(sHomeWhy));
        plain(line);
        textMid(x, y + TAB_TOP - 4.0f, w - 16.0f, 0.6f, kBlack, line);
        return;
    }
    sHomeWhy = NULL;
    portUiKey(x + HOME_X, y + TAB_TOP, HOME_W, TAB_H, 0, 0xFF);
    snprintf(line, sizeof(line), "{Z} %s", portTrGame("Rogueport"));
    textMid(x + HOME_X + HOME_W / 2.0f, y + TAB_TOP - 4.0f, HOME_W - 14.0f, 0.6f, kBlack, line);
}

int portTravelJournalHome(WindowWork* wp) {
    const int room = portAreaRoomFind("gor_01");
    const char* why;
    (void)wp;
    if (!portTravelJournalHomeShown()) {
        return 0;
    }
    why = room >= 0 ? portTravelRequest(portTravelFirstWay(room)) : "Mario hasn't been here yet.";
    if (why != NULL) {
        printf("[travel] home: refused: %s\n", why);
        fflush(stdout);
        sHomeWhy = why;
        sHomeWhyAt = VIGetRetraceCount();
        psndSFXOn((const char*)0x20014); /* the buzzer */
        return 0;
    }
    printf("[travel] home: asked (gor_01)\n");
    fflush(stdout);
    sHomeWhy = NULL;
    psndSFXOn((const char*)0x20012);
    return 1;
}

/* Bowser's pause on a visit: the way back's line under the PAUSE picture */
void portSpecialBowserPauseDisp(void) {
    static const GXColor kShade = {0x00, 0x00, 0x00, 0xA0};
    const char* english = portSpecialBowserPauseLine();
    char line[160];
    if (english == NULL) {
        return;
    }
    snprintf(line, sizeof(line), "%s", portTrGame(english));
    box(-260.0f, PORT_SPECIAL_LINE_TOP + 6.0f, 520.0f, 40.0f, kShade);
    textMid(0.0f, PORT_SPECIAL_LINE_TOP, 500.0f, 0.75f, kWhite, line);
}

const char* portTravelJournalMsg(const char* tag) {
    if (strncmp(tag, "pc_menu_travel", 14) != 0) {
        return NULL;
    }
    if (strcmp(tag, "pc_menu_travel_why") == 0) { /* (a place {A} was refused on: portTravelJournalWhy) */
        portPauseWrap(portTrGame(sWhyText != NULL ? sWhyText : "Can't go there now."), sHelp, sizeof(sHelp));
        return sHelp;
    }
    if (strcmp(tag, "pc_menu_travel") == 0) { /* (the Journal's map, fast travel on) */
        portPauseWrap(portTrGame("{A} on a place Mario has been: travel there."), sHelp, sizeof(sHelp));
        return sHelp;
    }
    return sHelp;
}
