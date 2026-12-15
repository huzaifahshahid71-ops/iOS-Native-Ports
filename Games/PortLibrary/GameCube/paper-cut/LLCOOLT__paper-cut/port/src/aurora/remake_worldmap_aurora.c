/* The Journal's world map as the Switch remake draws it (port/include/port/remake_worldmap.h, docs/REMAKE_ICONS.md):
 * the pictures Prepare remake windows made (port/settings/hd/remake_worldmap.inc), placed as the remake's map file
 * places them, read from the player's file at run time (port/include/port/remake_layout.h): each
 * place's locator (Lct_C_Place_<id>), each picture's middle and size (its bone and quad), the Crystal Stars'
 * (Lct_S_<stone>) and the Door's locator's places, all in the remake's units (x right, y up, from the map's
 * middle; the map 2688 x 1512). Below: which bone is which picture, and which story step shows each (the file's
 * visibility animations: a place when the story reaches it, a chapter's colours once that chapter's Crystal Star is
 * Mario's, the Door after the seventh). */
#include "port/remake_worldmap.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"
#include "port/remake_toggle.h"
#include "port/pause_settings.h"
#include "port/tr.h"
#include "port/warp_map.h"

#include "driver/camdrv.h"
#include "driver/swdrv.h"

#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the remake's units to the Journal's: its map drawn 480 high (the game's map's height), so as wide as 16:9 makes
 * it; a remake unit is then about as big on screen as in the remake (its 1080-line screen, the game's 480) */
#define WM_K (480.0f / 1512.0f)
#define MAP_W (2688.0f * WM_K)

enum {
#define WM_PIC(id, file, tex, w, h) WM_##id,
#define WM_CUT(id, file, tex, w, h, x0, y0, x1, y1) WM_##id,
#include "../../settings/hd/remake_worldmap.inc"
#undef WM_CUT
#undef WM_PIC
    WM_COUNT
};

static const struct {
    const char* name;
    int w, h;
} kPic[WM_COUNT] = {
#define WM_PIC(id, file, tex, w, h) {"wm_" #id, w, h},
#define WM_CUT(id, file, tex, w, h, x0, y0, x1, y1) {"wm_" #id, w, h},
#include "../../settings/hd/remake_worldmap.inc"
#undef WM_CUT
#undef WM_PIC
};

/* --- the places ---
 * remake: its id in the remake's map (Lct_C_Place_<remake>); area: the game's place it stands for (tubuDt's; its dot's own reveal shows it), NULL for the remake's own few
 * (story: the step from which they show). gx, gy: the game's dot (tubuDt), for pins kept in the game's units. */
typedef struct {
    const char* remake;
    const char* area;
    float x, y;
    float gx, gy;
    int story;
    const char* loc; /* its locator's key, for a place whose id is itself a key (its whole name hashed) */
} Place;
static Place kPlaces[] = { /* (x, y: Lct_C_Place_<remake>, read by wmLayout) */
    {"gor", "gor", 0.0f, 0.0f, 14, -34, 0},
    {"tik", "tik", 0.0f, 0.0f, -33, -38, 0},
    {"hei", "hei", 0.0f, 0.0f, 118, 30, 0},
    {"nok", "nok", 0.0f, 0.0f, 200, 6, 0},
    {"#haf1c0d191db011af", NULL, 0.0f, 0.0f, 0, 0, 30, "#h84d9c61315ee5a19"},  /* Shhwonk Fortress (STORY_STG1_05_BRISTLE) */
    {"#haf1c0e191db01362", NULL, 0.0f, 0.0f, 0, 0, 32, "#h84d9c31315ee5500"},    /* its far end (STORY_STG1_06_01_GOLD_FUZZY) */
    {"gon", "gon", 0.0f, 0.0f, 165, 68, 0},
    {"win", "win", 0.0f, 0.0f, 0, 36, 0},
    {"mri", "mri", 0.0f, 0.0f, 0, 75, 0},
    {"win2", "hou", 0.0f, 0.0f, 42, 65, 0}, /* Flurrie's house */
    {"tou", "tou", 0.0f, 0.0f, 97, 150, 0},
    {"tou2", NULL, 0.0f, 0.0f, 0, 0, 128}, /* (STORY_STG3_01_ARENA_INTRO) */
    {"usu", "usu", 0.0f, 0.0f, -181, -90, 0},
    {"gra", "gra", 0.0f, 0.0f, -228, -63, 0},
    {"jin", "jin", 0.0f, 0.0f, -139, -33, 0},
    {"muj", "muj", 0.0f, 0.0f, -11, -163, 0},
    {"dou", "dou", 0.0f, 0.0f, 41, -163, 0},
    {"rsh", NULL, 0.0f, 0.0f, 0, 0, 282}, /* the Excess Express (STORY_STG6_00_START) */
    {"hom", "eki", 0.0f, 0.0f, 158, -25, 0}, /* Riverside Station */
    {"pik", "pik", 0.0f, 0.0f, 155, -90, 0},
    {"pik2", "sin", 0.0f, 0.0f, 211, -91, 0}, /* Poshley Sanctum */
    {"#hcd36a69bc6b5e541", NULL, 0.0f, 0.0f, 0, 0, 353, "#hbe42709c9f5eac7f"}, /* (STORY_STG7_01_FAHR_OUTPOST_1ST_VISIT) */
    {"bom", "bom", 0.0f, 0.0f, -167, 17, 0},
    {"moo", "moo", 0.0f, 0.0f, -167, 151, 0},
    {"aji", "aji", 0.0f, 0.0f, -209, 159, 0},
    {"las", "las", 0.0f, 0.0f, -33, -74, 0},
};
#define PLACES ((int)(sizeof(kPlaces) / sizeof(kPlaces[0])))

/* --- the pictures on the map: middle and size (remake units), what shows it ---
 * star: shown once Mario has that many Crystal Stars (8: the Door open); place: shown with that place */
typedef struct {
    int pic;
    const char* bone; /* its bone in the remake's map (x, y, w, h: its quad there, read by wmLayout) */
    float x, y, w, h;
    int star;
    const char* place;
} Layer;
static Layer kLayers[] = {
    {WM_BASE, "#h454c09dfa401a2e3", 0.0f, 0.0f, 0.0f, 0.0f, 0, NULL},
    /* the chapters' colours (z order: the remake's) */
    {WM_STAGE_DOU, "#hcb1e13fd0742e5c8", 0.0f, 0.0f, 0.0f, 0.0f, 5, NULL},
    {WM_STAGE_GON, "#he40497fd150f6334", 0.0f, 0.0f, 0.0f, 0.0f, 1, NULL},
    {WM_STAGE_GOR, "#he4047bfd150f33a0", 0.0f, 0.0f, 0.0f, 0.0f, 1, NULL},
    {WM_STAGE_MRI, "#h16f06cfd319a47c6", 0.0f, 0.0f, 0.0f, 0.0f, 2, NULL},
    {WM_STAGE_PIK2, "#hfee12a8da6b171ea", 0.0f, 0.0f, 0.0f, 0.0f, 6, NULL},
    {WM_STAGE_JIN, "#h42653cfd4a420fc5", 0.0f, 0.0f, 0.0f, 0.0f, 4, NULL},
    {WM_STAGE_TOU, "#h416083fcb97cd538", 0.0f, 0.0f, 0.0f, 0.0f, 3, NULL},
    {WM_STAGE_AJI, "#hf618f0fd1f8367a2", 0.0f, 0.0f, 0.0f, 0.0f, 7, NULL},
    {WM_STAGE_LAS, "#h0f6159fd2da28188", 0.0f, 0.0f, 0.0f, 0.0f, 8, NULL},
    /* the roads, each with the place it leads to */
    {WM_ROAD_GOR_TIK, "#h43cd70ff21b7196f", 0.0f, 0.0f, 0.0f, 0.0f, 0, "tik"},
    {WM_ROAD_HEI_GON, "#heea6aab87635b2fd", 0.0f, 0.0f, 0.0f, 0.0f, 0, "gon"},
    {WM_ROAD_HEI_NOK, "#hb44686b855c969f1", 0.0f, 0.0f, 0.0f, 0.0f, 0, "nok"},
    {WM_ROAD_NOK_STN1, "#hf668ba979f9dcc27", 0.0f, 0.0f, 0.0f, 0.0f, 0, "#haf1c0d191db011af"},
    {WM_ROAD_NOK_STN2, "#hf668bb979f9dcdda", 0.0f, 0.0f, 0.0f, 0.0f, 0, "#haf1c0e191db01362"},
    {WM_ROAD_WIN_MRI, "#hb784bd731c333777", 0.0f, 0.0f, 0.0f, 0.0f, 0, "mri"},
    {WM_ROAD_WIN_WIN2, "#h09c316cdea076f67", 0.0f, 0.0f, 0.0f, 0.0f, 0, "win2"},
    {WM_ROAD_GOR_TOU, "#h43d452ff21bd0523", 0.0f, 0.0f, 0.0f, 0.0f, 0, "tou"},
    {WM_ROAD_TOU_TOU2, "#h293b02410e1a84ff", 0.0f, 0.0f, 0.0f, 0.0f, 0, "tou2"},
    {WM_ROAD_USU_GRA, "#h0dee1d549c2250e4", 0.0f, 0.0f, 0.0f, 0.0f, 0, "gra"},
    {WM_ROAD_GRA_JIN, "#hf6713b2d84e93b86", 0.0f, 0.0f, 0.0f, 0.0f, 0, "jin"},
    {WM_ROAD_MUJ_DOU, "#hf8b184af698e9743", 0.0f, 0.0f, 0.0f, 0.0f, 0, "dou"},
    {WM_ROAD_GOR_MUJ, "#hf4c100fef4a1a247", 0.0f, 0.0f, 0.0f, 0.0f, 0, "muj"},
    {WM_ROAD_RSH_HOM, "#hd0198f37321b355a", 0.0f, 0.0f, 0.0f, 0.0f, 0, "hom"},
    {WM_ROAD_HOM_PIK, "#h6502542cb1b4f037", 0.0f, 0.0f, 0.0f, 0.0f, 0, "pik"},
    {WM_ROAD_PIK_PIK2, "#hfd03557140acf3e7", 0.0f, 0.0f, 0.0f, 0.0f, 0, "pik2"},
    {WM_ROAD_GOR_RSH, "#h76a25fff3e2f4b4e", 0.0f, 0.0f, 0.0f, 0.0f, 0, "rsh"},
    {WM_ROAD_MOO_AJI, "#h3c45fe4fb7b2cdc8", 0.0f, 0.0f, 0.0f, 0.0f, 0, "aji"},
    {WM_ROAD_BOM2_BOM, "#he7386071541b85b5", 0.0f, 0.0f, 0.0f, 0.0f, 0, "bom"},
    {WM_ROAD_BOM_MOO, "#hdc8bb50cd11fe8b8", 0.0f, 0.0f, 0.0f, 0.0f, 0, "moo"},
    {WM_ROAD_TIK_LAS, "#h87664db85d46f747", 0.0f, 0.0f, 0.0f, 0.0f, 0, "las"},
};
#define LAYERS ((int)(sizeof(kLayers) / sizeof(kLayers[0])))

/* the Crystal Stars' places (Diamond .. Crystal), drawn 128 units (the stone's 256 at its model's half size) */
static const char* const kStarBone[7] = {"#h74f2fb89f7341d29", "#h66b14df26a8a76cd",  "#h4980550a7f7bab99",   "#hbaf48e767d356f93",
                                         "#hf14764ba0a3a71b1", "#hae21ca8c6285014a", "#hc8b42bb44d62284f"};
static float kStars[7][2]; /* (read by wmLayout) */
#define STAR_SIZE 128.0f
/* the story step each Crystal Star is Mario's from (the game's own goal icon goes then: mapGX's ranges) */
static const int kStarStory[7] = {0x37, 0x70, 0xA4, 0xD5, 0x105, 0x152, 0x175};
/* the Door: open from the Palace's chapter (STORY_STG8_00_START), at its locator, its model at 0.7 */
#define DOOR_STORY 382
static float sDoorX, sDoorY; /* the Door's locator (read by wmLayout) */
#define DOOR_X sDoorX
#define DOOR_Y sDoorY
#define DOOR_W (490.0f * 0.7f)
#define DOOR_H (510.0f * 0.7f)
/* a place's disc (its model's 100 x 70) and the page's arrows (120) */
#define DISC_W 100.0f
#define DISC_H 70.0f
#define ARROW 120.0f

/* --- the pictures, read once a set registration (each GX RGBA8, 32-aligned) --- */
typedef struct {
    void* raw;
    u8* data;
    GXTexObj obj;
    int ok;
} Pic;
static Pic sPic[WM_COUNT];
static int sGeneration = -1;
static int sLoaded; /* the pictures read for this registration */
static int sSaidNone = -1; /* the generation the "no map" line was said for */

/* rgba (w x h, multiples of 4) into GX's RGBA8 tiles */
static void toRgba8(const unsigned char* rgba, int w, int h, u8* out) {
    int px, py;
    for (py = 0; py < h; py++) {
        for (px = 0; px < w; px++) {
            const unsigned char* p = rgba + ((size_t)py * (size_t)w + (size_t)px) * 4;
            u8* tile = out + ((size_t)(py / 4) * (size_t)(w / 4) + (size_t)(px / 4)) * 64;
            const int at = ((py & 3) * 4 + (px & 3)) * 2;
            tile[at] = p[3];
            tile[at + 1] = p[0];
            tile[32 + at] = p[1];
            tile[32 + at + 1] = p[2];
        }
    }
}

static void freeAll(void) {
    int i;
    for (i = 0; i < WM_COUNT; i++) {
        free(sPic[i].raw);
        memset(&sPic[i], 0, sizeof(sPic[i]));
    }
}

/* a new registration (the set on, off, made again): what was read goes */
static void checkGeneration(void) {
    if (sGeneration != portRemakeUiGeneration()) {
        sGeneration = portRemakeUiGeneration();
        if (sLoaded) {
            freeAll();
            GXInvalidateTexAll(); /* (new bytes may come at the same addresses) */
        }
        sLoaded = 0;
    }
}

/* the places, pictures, stars and Door from the player's map layout (once; 0: not there, the GameCube map stays) */
static int sWmLayout; /* 0 not read, 1 read, -1 none */
static int wmLayout(void) {
    if (sWmLayout == 0) {
        const PortRemakeLayout* m = portRemakeLayout("ui/menu/#h990ccae37efe3bd6.bfres.zst");
        char name[48];
        int i, ok = m != NULL;
        for (i = 0; ok && i < PLACES; i++) {
            if (kPlaces[i].loc != NULL) {
                snprintf(name, sizeof(name), "%s", kPlaces[i].loc);
            } else {
                snprintf(name, sizeof(name), "Lct_C_Place_%s", kPlaces[i].remake);
            }
            ok = portRemakeLayoutBone(m, name, &kPlaces[i].x, &kPlaces[i].y);
        }
        for (i = 0; ok && i < LAYERS; i++) {
            Layer* l = &kLayers[i];
            float bx = 0, by = 0, sx = 1, sy = 1, x0 = 0, y0 = 0, x1 = 0, y1 = 0;
            ok = portRemakeLayoutBone(m, l->bone, &bx, &by) && portRemakeLayoutScale(m, l->bone, &sx, &sy) &&
                 portRemakeLayoutBox(m, l->bone, &x0, &y0, &x1, &y1);
            l->x = bx + (x0 + x1) / 2.0f * sx;
            l->y = by + (y0 + y1) / 2.0f * sy;
            l->w = (x1 - x0) * sx;
            l->h = (y1 - y0) * sy;
        }
        for (i = 0; ok && i < 7; i++) {
            ok = portRemakeLayoutBone(m, kStarBone[i], &kStars[i][0], &kStars[i][1]);
        }
        ok = ok && portRemakeLayoutBone(m, "#h81436d7a878ee8cd", &sDoorX, &sDoorY);
        sWmLayout = ok ? 1 : -1;
        printf("[remake ui] world map layout: %s\n", ok ? "read" : "none (the GameCube map stays)");
        fflush(stdout);
    }
    return sWmLayout == 1;
}

static void loadAll(void) {
    int i, n = 0;
    sLoaded = 1;
    for (i = 0; i < WM_COUNT; i++) {
        const int w = kPic[i].w, h = kPic[i].h;
        unsigned char* rgba;
        if (!portRemakeUiHasNamed(kPic[i].name)) {
            continue;
        }
        rgba = (unsigned char*)malloc((size_t)w * (size_t)h * 4);
        sPic[i].raw = malloc((size_t)w * (size_t)h * 4 + 32);
        if (rgba != NULL && sPic[i].raw != NULL && portRemakeUiOwn(kPic[i].name, w, h, rgba)) {
            sPic[i].data = (u8*)(((uintptr_t)sPic[i].raw + 31) & ~(uintptr_t)31);
            toRgba8(rgba, w, h, sPic[i].data);
            GXInitTexObj(&sPic[i].obj, sPic[i].data, (u16)w, (u16)h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&sPic[i].obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sPic[i].ok = 1;
            n++;
        } else {
            free(sPic[i].raw);
            sPic[i].raw = NULL;
        }
        free(rgba);
    }
    printf("[remake ui] world map: %d of %d pictures read%s\n", n, (int)WM_COUNT,
           sPic[WM_BASE].ok ? "" : " (no map: the GameCube map stays)");
    fflush(stdout);
}

int portRemakeWorldMapOn(void) {
    checkGeneration();
    if (!portRemakeUiHasNamed(kPic[WM_BASE].name)) {
        if (portRemakeUiChosen() && !portRemakeLookHeld() && sSaidNone != sGeneration) {
            sSaidNone = sGeneration;
            printf("[remake ui] world map: not in the set (Prepare remake windows again with a remake folder that "
                   "has the world map's layout); the GameCube map stays\n");
            fflush(stdout);
        }
        return 0;
    }
    if (!wmLayout()) {
        return 0;
    }
    /* (read now, not guessed: "on" before the pictures were read gave the Journal the remake's width with the
       GameCube map in it, the map drawn past its frame at 16:9; only the Journal's map asks) */
    if (!sLoaded) {
        loadAll();
    }
    return sPic[WM_BASE].ok;
}

/* the map's width: the remake's only while its picture is the one drawn */
float portRemakeWorldMapWidth(void) {
    return portRemakeWorldMapOn() ? MAP_W : 608.0f;
}

/* the map picture's painted part, half its width and height in the remake's units: its map picture (3840 x 2160 texels,
 * drawn 2688 x 1512) is clear outside texels 207-3632 across and 43-2117 down, with a dark paper rim about 40 texels
 * inside that; the part kept in view starts past the rim (247-3592 across, 60-2100 down) */
#define PAINT_HW 1170.0f
#define PAINT_HH 714.0f

void portRemakeWorldMapScrollRange(float* xMin, float* xMax, float* yMin, float* yMax) {
    /* (the view is 460 x 240; the map's middle sits width / 2 - 230 + scrollX right of the view's, 120 + scrollY up) */
    const float w = portRemakeWorldMapWidth();
    *xMin = 460.0f - w;
    *xMax = 0.0f;
    *yMin = -240.0f;
    *yMax = 0.0f;
    if (portRemakeWorldMapOn() && sPic[WM_BASE].ok) {
        *xMin = 460.0f - PAINT_HW * WM_K - w / 2.0f;
        *xMax = PAINT_HW * WM_K - w / 2.0f;
        *yMin = -PAINT_HH * WM_K;
        *yMax = PAINT_HH * WM_K - 240.0f;
    }
}

static const Place* placeOf(const char* remake) {
    int i;
    for (i = 0; i < PLACES; i++) {
        if (strcmp(kPlaces[i].remake, remake) == 0) {
            return &kPlaces[i];
        }
    }
    return NULL;
}

int portRemakeWorldMapPlace(const char* map, float* x, float* y) {
    int i;
    if (!wmLayout()) {
        return 0;
    }
    for (i = 0; map != NULL && i < PLACES; i++) {
        if (kPlaces[i].area != NULL && strcmp(kPlaces[i].area, map) == 0) {
            *x = kPlaces[i].x * WM_K;
            *y = kPlaces[i].y * WM_K;
            return 1;
        }
    }
    return 0;
}

/* the game's map to the remake's: stretched to its width, then moved by the places' own offsets, each weighted by
 * how near it is (a point on a game dot lands on that place's disc; between places, a blend) */
void portRemakeWorldMapFromGame(float gx, float gy, float* x, float* y) {
    const float sx = MAP_W / 608.0f;
    float wsum = 0.0f, ox = 0.0f, oy = 0.0f;
    int i;
    wmLayout(); /* (none: every place at the middle, the blend as even) */
    for (i = 0; i < PLACES; i++) {
        float dx, dy, d2, w;
        if (kPlaces[i].area == NULL) {
            continue;
        }
        dx = gx - kPlaces[i].gx;
        dy = gy - kPlaces[i].gy;
        d2 = dx * dx + dy * dy;
        if (d2 < 0.01f) {
            *x = kPlaces[i].x * WM_K;
            *y = kPlaces[i].y * WM_K;
            return;
        }
        w = 1.0f / (d2 * d2);
        wsum += w;
        ox += w * (kPlaces[i].x * WM_K - kPlaces[i].gx * sx);
        oy += w * (kPlaces[i].y * WM_K - kPlaces[i].gy);
    }
    *x = gx * sx + (wsum > 0.0f ? ox / wsum : 0.0f);
    *y = gy + (wsum > 0.0f ? oy / wsum : 0.0f);
}

void portRemakeWorldMapToGame(float x, float y, float* gx, float* gy) {
    const float sx = MAP_W / 608.0f;
    float px = x / sx, py = y;
    int i;
    for (i = 0; i < 12; i++) { /* (the warp is mild: a few steps put it back on the point) */
        float fx, fy;
        portRemakeWorldMapFromGame(px, py, &fx, &fy);
        px += (x - fx) / sx;
        py += (y - fy);
    }
    *gx = px;
    *gy = py;
}

/* --- drawing --- */

static void drawBegin(void) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXSetNumTevStages(1);
    /* the picture times a tint (konst colour 0: white for most) */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

static void drawEnd(void) {
    /* GX back as the game's window drawing expects it (winTexInit sets the rest) */
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_1);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
}

/* picture `pic` centred at (cx, cy) on screen, w x h, turned by angle (radians), tinted */
static void quad(int pic, f32 cx, f32 cy, f32 w, f32 h, f32 angle, GXColor tint) {
    f32 c, s;
    static const f32 kx[4] = {-0.5f, -0.5f, 0.5f, 0.5f}, ky[4] = {0.5f, -0.5f, -0.5f, 0.5f};
    static const f32 ks[4] = {0.0f, 0.0f, 1.0f, 1.0f}, kt[4] = {0.0f, 1.0f, 1.0f, 0.0f};
    int i;
    if (pic < 0 || pic >= WM_COUNT || !sPic[pic].ok) {
        return;
    }
    c = cosf(angle);
    s = sinf(angle);
    GXSetTevKColor(GX_KCOLOR0, tint);
    GXLoadTexObj(&sPic[pic].obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    for (i = 0; i < 4; i++) {
        const f32 x = kx[i] * w, y = ky[i] * h;
        GXPosition3f32(cx + x * c - y * s, cy + x * s + y * c, 0.0f);
        GXTexCoord2f32(ks[i], kt[i]);
    }
}

static const GXColor kWhite = {0xFF, 0xFF, 0xFF, 0xFF};

static int starsHeld(int story) {
    int n = 0;
    while (n < 7 && story >= kStarStory[n]) {
        n++;
    }
    return n == 7 && story >= DOOR_STORY ? 8 : n;
}

static int placeShown(const Place* p, int story, int (*shown)(const char* area)) {
    return p->area != NULL ? (shown != NULL && shown(p->area)) : story >= p->story;
}

void portRemakeWorldMapDisp(float mx, float my, const char* selected, int (*shown)(const char* area),
                            unsigned (*dim)(const char* area)) {
    const int story = swStoryPeek();
    const int stars = starsHeld(story);
    const u32 frame = VIGetRetraceCount();
    int i;
    checkGeneration();
    if (!sLoaded) {
        loadAll();
    }
    if (!sPic[WM_BASE].ok || !wmLayout()) {
        return;
    }
    drawBegin();
    /* the map, the chapters' colours, the roads to the places shown */
    for (i = 0; i < LAYERS; i++) {
        const Layer* l = &kLayers[i];
        if (l->star > stars) {
            continue;
        }
        if (l->place != NULL) {
            const Place* p = placeOf(l->place);
            if (p == NULL || !placeShown(p, story, shown)) {
                continue;
            }
        }
        quad(l->pic, mx + l->x * WM_K, my + l->y * WM_K, l->w * WM_K, l->h * WM_K, 0.0f, kWhite);
    }
    /* the Door, its two auras turning behind it (the remake's loop: 600 frames a turn, their size breathing) */
    if (stars >= 8) {
        const f32 t = (f32)(frame % 600u) / 600.0f * 6.2831853f;
        const f32 a = 0.86f + 0.14f * cosf((f32)(frame % 343u) / 343.0f * 6.2831853f);
        const f32 b = 0.9f + 0.1f * cosf((f32)(frame % 177u) / 177.0f * 6.2831853f);
        const f32 x = mx + DOOR_X * WM_K, y = my + DOOR_Y * WM_K;
        quad(WM_AURA_A, x, y, DOOR_W * WM_K * a, DOOR_H * WM_K * a, t, kWhite);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
        quad(WM_AURA_B, x, y, DOOR_W * WM_K * b, DOOR_H * WM_K * b, -t, kWhite);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        quad(WM_DOOR, x, y, DOOR_W * WM_K, DOOR_H * WM_K, 0.0f, kWhite);
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
        quad(WM_DOOR_GLOW, x, y, DOOR_W * WM_K * b, DOOR_H * WM_K * b, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xB0});
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    }
    /* the Crystal Stars Mario has */
    for (i = 0; i < 7 && i < stars; i++) {
        quad(WM_STAR1 + i, mx + kStars[i][0] * WM_K, my + kStars[i][1] * WM_K, STAR_SIZE * WM_K, STAR_SIZE * WM_K, 0.0f,
             kWhite);
    }
    /* the places' discs: the one under the cursor red, its glow breathing over it (the game's blink: 32 frames) */
    for (i = 0; i < PLACES; i++) {
        const Place* p = &kPlaces[i];
        const f32 x = mx + p->x * WM_K, y = my + p->y * WM_K;
        if (!placeShown(p, story, shown)) {
            continue;
        }
        if (selected != NULL && strcmp(selected, p->area != NULL ? p->area : p->remake) == 0) {
            const f32 g = 0.5f + 0.5f * cosf((f32)(frame % 32u) / 32.0f * 6.2831853f);
            quad(WM_PLACE_SELECT, x, y, DISC_W * WM_K, DISC_H * WM_K, 0.0f, kWhite);
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
            quad(WM_PLACE_GLOW, x, y, DISC_W * WM_K, DISC_H * WM_K, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, (u8)(64.0f + 191.0f * g)});
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
        } else {
            GXColor tint = kWhite;
            if (dim != NULL && p->area != NULL) {
                const unsigned c = dim(p->area);
                tint = (GXColor){(u8)(c >> 24), (u8)(c >> 16), (u8)(c >> 8), (u8)c};
            }
            quad(WM_PLACE, x, y, DISC_W * WM_K, DISC_H * WM_K, 0.0f, tint);
        }
    }
    drawEnd();
}

int portRemakeWorldMapArrow(int dir, float x, float y) {
    static const int kArrow[4] = {WM_ARROW_UP, WM_ARROW_RIGHT, WM_ARROW_DOWN, WM_ARROW_LEFT};
    if (dir < 0 || dir > 3 || !portRemakeWorldMapOn() || !sLoaded || !sPic[kArrow[dir]].ok) {
        return 0;
    }
    drawBegin();
    quad(kArrow[dir], x, y, ARROW * WM_K, ARROW * WM_K, 0.0f, kWhite);
    drawEnd();
    return 1;
}

/* --- the map page's frame: the remake's map sheet round its window, in nine parts round the game's view (460 x 240,
 * its middle at x, y): the rim outside it, the window's inner shadow over the map's edges --- */
#define FRAME_TW 1800.0f /* the made picture's part of the sheet, in the sheet's pixels (= remake units) */
#define FRAME_TH 800.0f
#define FRAME_RIM 50.0f   /* the rim outside the window */
#define FRAME_CORNER 100.0f /* a corner part: the rim and the shadow inside it */

int portRemakeWorldMapFrame(float x, float y) {
    const f32 r = FRAME_RIM * WM_K, c = FRAME_CORNER * WM_K;
    const f32 x0 = x - 230.0f - r, x1 = x + 230.0f + r, y0 = y + 120.0f + r, y1 = y - 120.0f - r;
    const f32 px[4] = {x0, x0 + c, x1 - c, x1};
    const f32 py[4] = {y0, y0 - c, y1 + c, y1};
    const f32 ts[4] = {0.0f, FRAME_CORNER / FRAME_TW, 1.0f - FRAME_CORNER / FRAME_TW, 1.0f};
    const f32 tt[4] = {0.0f, FRAME_CORNER / FRAME_TH, 1.0f - FRAME_CORNER / FRAME_TH, 1.0f};
    int i, j;
    if (!portRemakeWorldMapOn() || !sLoaded || !sPic[WM_FRAME].ok) {
        return 0;
    }
    drawBegin();
    GXSetTevKColor(GX_KCOLOR0, kWhite);
    GXLoadTexObj(&sPic[WM_FRAME].obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 8);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
            if (i == 1 && j == 1) {
                continue; /* (the window: the map shows through) */
            }
            GXPosition3f32(px[i], py[j], 0.0f);
            GXTexCoord2f32(ts[i], tt[j]);
            GXPosition3f32(px[i], py[j + 1], 0.0f);
            GXTexCoord2f32(ts[i], tt[j + 1]);
            GXPosition3f32(px[i + 1], py[j + 1], 0.0f);
            GXTexCoord2f32(ts[i + 1], tt[j + 1]);
            GXPosition3f32(px[i + 1], py[j], 0.0f);
            GXTexCoord2f32(ts[i + 1], tt[j]);
        }
    }
    drawEnd();
    return 1;
}

/* --- the remake's own places (no place of the game's): hovered, the help box gets Paper Cut's own name and line
 * for each (the game's own name where it has one: Shhwonk Fortress, the Excess Express), never the remake's text */
static const struct {
    const char* id;
    const char* nameTag; /* the help box's name: the game's message, or Paper Cut's "pc_wm_name_<id>" */
    const char* name;    /* Paper Cut's (English; translated: port/assets/lang/<lang>/remake-ui.txt) */
    const char* help;
} kExtra[] = {
    {"#haf1c0d191db011af", "pc_wm_name_stn1", "Eastern Hills", "Rolling hills on the road east, toward an old stone fortress."},
    {"#haf1c0e191db01362", "menu_monosiri_stn", NULL, "An old stone fortress standing in the eastern hills."},
    {"tou2", "pc_wm_name_tou2", "The Arena", "Where fighters battle their way up the ranks, high above the clouds."},
    {"rsh", "menu_monosiri_rsh", NULL, "A luxury train running east to faraway towns."},
    {"#hcd36a69bc6b5e541", "pc_wm_name_bom2", "Snowfield", "A snowy field where a pipe comes out, west of a little village."},
};
#define EXTRAS ((int)(sizeof(kExtra) / sizeof(kExtra[0])))

static int extraShown(const char* id) {
    const Place* p = placeOf(id);
    return p != NULL && p->area == NULL && swStoryPeek() >= p->story;
}

const char* portRemakeWorldMapExtraNear(float x, float y, float* d) {
    const char* best = NULL;
    float bd = 1e9f;
    int i;
    if (!portRemakeWorldMapOn()) {
        return NULL;
    }
    for (i = 0; i < EXTRAS; i++) {
        const Place* p = placeOf(kExtra[i].id);
        float dx, dy, dd;
        if (p == NULL || !extraShown(kExtra[i].id)) {
            continue;
        }
        dx = p->x * WM_K - x;
        dy = p->y * WM_K - y;
        dd = sqrtf(dx * dx + dy * dy);
        if (dd < bd) {
            bd = dd;
            best = kExtra[i].id;
        }
    }
    if (d != NULL) {
        *d = bd;
    }
    return best;
}

int portRemakeWorldMapExtraPlace(const char* id, float* x, float* y) {
    const Place* p;
    if (id == NULL || !portRemakeWorldMapOn() || !extraShown(id) || (p = placeOf(id)) == NULL) {
        return 0;
    }
    *x = p->x * WM_K;
    *y = p->y * WM_K;
    return 1;
}

const char* portRemakeWorldMapExtraName(const char* id) {
    int i;
    for (i = 0; id != NULL && i < EXTRAS; i++) {
        if (strcmp(kExtra[i].id, id) == 0) {
            return kExtra[i].nameTag;
        }
    }
    return NULL;
}

const char* portRemakeWorldMapMsg(const char* tag) {
    static char sOut[320];
    int i;
    const int name = strncmp(tag, "pc_wm_name_", 11) == 0;
    if (!name && strncmp(tag, "pc_wm_help_", 11) != 0) {
        return NULL;
    }
    for (i = 0; i < EXTRAS; i++) {
        /* (the help tag holds the id itself, the name tag the place's name: pc_wm_name_<name>) */
        if (strcmp(kExtra[i].id, tag + 11) != 0 && !rtNameEq(kExtra[i].id, tag + 11)) {
            continue;
        }
        if (name) {
            snprintf(sOut, sizeof(sOut), "%s", portTrGame(kExtra[i].name != NULL ? kExtra[i].name : "?"));
        } else {
            portPauseWrap(portTrGame(kExtra[i].help), sOut, sizeof(sOut));
        }
        return sOut;
    }
    return NULL;
}
