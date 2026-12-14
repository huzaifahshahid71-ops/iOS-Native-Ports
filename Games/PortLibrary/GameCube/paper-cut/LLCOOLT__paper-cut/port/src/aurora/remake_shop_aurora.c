/* Remake menus and windows: the shops and the Pianta token counter in the remake's own layouts (port/include/port/
 * remake_shop.h). Paper Cut keeps none of the remake's numbers here: each place, box and motion is asked of the
 * player's own layout files by bone and animation name (port/include/port/remake_layout.h); the pictures are the set's
 * (remake_ui_table.inc, made at Prepare from the player's files). Layouts are in the remake's 1920 x 1080 units from
 * the screen's middle, y up; drawn at SHOP_K units of the 2D camera a remake unit (the game's 480 lines over the
 * remake's 1080), so each piece keeps the remake's size against the screen. */
#include "port/remake_shop.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_names.h"
#include "port/text_language.h"
#include "mario/mariost.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SHOP_K (480.0f / 1080.0f)
/* the prize list's parchment is drawn a little under the remake's size: the game's points window sits at its left */
#define LIST_K 0.4f
#define SHOP_SHADOW 0x2E2E2Eu /* the numbers' shadows, Paper Cut's pick */

#define L_PRICE "ui/shop/Unit_Price.bfres.zst"
#define L_NORMAL "ui/shop/Shop_Normal.bfres.zst"
#define L_INFO "ui/shop/Info_Shop.bfres.zst"
#define L_TOKEN "ui/shop/Info_Token.bfres.zst"
#define L_LIST "ui/shop/Wdw_ShopPoint.bfres.zst"
#define L_LIST_ROW "ui/shop/#h024e6befbecb34ca.bfres.zst"

/* ---- the set's pictures (kUiOwn rows), each asked of the set at the size given (whole 4 x 4 blocks) ---- */
typedef struct {
    const char* name;
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} ShopPic;

enum {
    P_PRICE,
    P_COIN,
    P_NAME,
    P_POINT,
    P_DIGITS,
    P_PTS, /* + language 0-5: English, French, German, Italian, Spanish, Japanese */
    P_TOKEN = P_PTS + 6,
    P_TOKEN_ICON,
    P_TOKEN_SHINE,
    P_TOKEN_STAR,
    P_LIST,
    P_LWDW,    /* the item lists (winmgr.c select_disp): Wdw_Select_Item's frame, */
    P_LBG,     /* its inside, */
    P_LBTN,    /* a row's button, */
    P_LBTN_ON, /* the chosen row's (white: tinted), */
    P_LCOIN,   /* the prices' coin, Star Piece and Pianta token, */
    P_LSTAR,
    P_LMONTE,
    P_LLINE, /* and the line under a new item */
    P_LOGBTN,   /* the Journal's front page: the remake's log button, */
    P_LOGLIGHT, /* its chosen light */
    P_STARS_SHEET, /* the Crystal Stars page: its sheet (a frame round the sky) */
    P_STARS_BG,    /* and its sky */
    P_LIST_BG,     /* the badge and recipe logs: their page's panel, */
    P_CELL,        /* its cells (+0-1 the badges' two greens, +2-3 the recipes' two browns), */
    P_CELL_SEL = P_CELL + 4, /* the chosen cell's glow, */
    P_UNKNOWN,     /* the not-found marks (+0 a badge's, +1 a recipe's), */
    P_PREVIEW = P_UNKNOWN + 2, /* the preview's backdrops (+0 the badges', +1 the recipes') */
    P_ENEMY_SHEET = P_PREVIEW + 2, /* the Tattle log: its page's sheet, */
    P_ENEMY_GLOW,  /* the chosen row's glow, */
    P_PAGE_DOT,    /* the page marks (+0 another page, +1 this one) */
    P_LIST_SHEET = P_PAGE_DOT + 2, /* the badge and recipe logs' sheet */
    P_LOG_SHEET, /* the Journal's page (MainMenu_Log's sheet) */
    P_COUNT
};
static ShopPic sPic[P_COUNT] = {
    [P_PRICE] = {"shop_price", 200, 80},
    [P_COIN] = {"shop_coin", 44, 48},
    [P_NAME] = {"shop_name", 460, 84},
    [P_POINT] = {"shop_point", 252, 72},
    [P_DIGITS] = {"shop_digits", 320, 48},
    [P_PTS + 0] = {"shop_pts", 200, 40},
    [P_PTS + 1] = {"shop_pts_fr", 200, 40},
    [P_PTS + 2] = {"shop_pts_de", 200, 40},
    [P_PTS + 3] = {"shop_pts_it", 200, 40},
    [P_PTS + 4] = {"shop_pts_es", 200, 40},
    [P_PTS + 5] = {"shop_pts_ja", 200, 40},
    [P_TOKEN] = {"token_base", 200, 100},
    [P_TOKEN_ICON] = {"token_icon", 96, 96},
    [P_TOKEN_SHINE] = {"token_shine", 96, 96},
    [P_TOKEN_STAR] = {"token_starpiece", 96, 96},
    [P_LIST] = {"shop_list", 456, 480},
    [P_LWDW] = {"list_wdw", 556, 400},
    [P_LBG] = {"list_bg", 452, 276},
    [P_LBTN] = {"list_btn", 448, 88},
    [P_LBTN_ON] = {"list_btn_on", 448, 88},
    [P_LCOIN] = {"list_coin", 48, 48},
    [P_LSTAR] = {"list_starpiece", 48, 48},
    [P_LMONTE] = {"list_monte", 48, 48},
    [P_LLINE] = {"list_line", 448, 16},
    [P_LOGBTN] = {"log_btn", 332, 64},
    [P_LOGLIGHT] = {"log_light", 332, 56},
    [P_STARS_SHEET] = {"log_stars_sheet", 940, 520},
    [P_STARS_BG] = {"log_stars_bg", 876, 380},
    [P_LIST_BG] = {"log_list_bg", 660, 424},
    [P_CELL + 0] = {"log_cell1", 76, 76},
    [P_CELL + 1] = {"log_cell2", 76, 76},
    [P_CELL + 2] = {"log_cell3", 76, 76},
    [P_CELL + 3] = {"log_cell4", 76, 76},
    [P_CELL_SEL] = {"log_cell_sel", 84, 84},
    [P_UNKNOWN + 0] = {"log_unknown1", 44, 44},
    [P_UNKNOWN + 1] = {"log_unknown2", 44, 44},
    [P_PREVIEW + 0] = {"log_preview1", 220, 168},
    [P_PREVIEW + 1] = {"log_preview2", 220, 168},
    [P_ENEMY_SHEET] = {"log_enemy_sheet", 940, 520},
    [P_ENEMY_GLOW] = {"log_enemy_glow", 312, 32},
    [P_PAGE_DOT + 0] = {"log_page1", 28, 28},
    [P_PAGE_DOT + 1] = {"log_page2", 28, 28},
    [P_LIST_SHEET] = {"log_list_sheet", 940, 520},
    [P_LOG_SHEET] = {"log_sheet", 1776, 928},
};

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

static int picReady(int i) {
    ShopPic* pw = &sPic[i];
    if (pw->generation != portRemakeUiGeneration()) {
        pw->generation = portRemakeUiGeneration();
        if (pw->state == 1) {
            GXInvalidateTexAll();
        }
        pw->state = 0;
    }
    if (pw->state == 0) {
        const size_t bytes = (size_t)pw->w * (size_t)pw->h * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        pw->state = -1;
        if (pw->mem == NULL) {
            pw->mem = malloc(bytes + 32);
            pw->tex = pw->mem != NULL ? (u8*)(((size_t)pw->mem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && pw->tex != NULL && portRemakeUiOwn(pw->name, pw->w, pw->h, rgba)) {
            toRgba8(rgba, pw->w, pw->h, pw->tex);
            GXInitTexObj(&pw->obj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pw->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pw->state = 1;
        }
        free(rgba);
    }
    return pw->state == 1;
}

/* the picture times rgb and alpha, on the 2D camera, no depth */
static void picState(int i, u32 rgb, int alpha) {
    GXColor k;
    k.r = (u8)(rgb >> 16);
    k.g = (u8)(rgb >> 8);
    k.b = (u8)rgb;
    k.a = (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sPic[i].obj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

static void quad(f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 u1) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(u0, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(u0, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(u1, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(u1, 0.0f);
}

/* a picture centred on (x, y), w x h */
static void centred(int i, f32 x, f32 y, f32 w, f32 h, int alpha) {
    picState(i, 0xFFFFFFu, alpha);
    quad(x - 0.5f * w, y - 0.5f * h, x + 0.5f * w, y + 0.5f * h, 0.0f, 1.0f);
}

/* number in the digit strip (ten even 2:3 cells): align -1 its left at x, 0 its middle, 1 its right; cellH tall
 * (times sy), shrunk whole to fit maxW */
static void digits(int number, f32 x, f32 y, f32 cellH, f32 sy, f32 maxW, int align, u32 rgb, int alpha) {
    char text[12];
    int n, i;
    f32 cellW, x0, hh;
    n = snprintf(text, sizeof(text), "%d", number < 0 ? 0 : number);
    if (n <= 0 || cellH <= 0.0f || sy <= 0.0f || !picReady(P_DIGITS)) {
        return;
    }
    cellW = cellH * (32.0f / 48.0f);
    if (maxW > 0.0f && cellW * (f32)n > maxW) {
        cellW = maxW / (f32)n;
        cellH = cellW * (48.0f / 32.0f);
    }
    x0 = align < 0 ? x : align > 0 ? x - cellW * (f32)n : x - 0.5f * cellW * (f32)n;
    hh = 0.5f * cellH * sy;
    picState(P_DIGITS, rgb, alpha);
    for (i = 0; i < n; i++) {
        const f32 u0 = (f32)(text[i] - '0') / 10.0f;
        quad(x0 + cellW * (f32)i, y - hh, x0 + cellW * (f32)(i + 1), y + hh, u0, u0 + 0.1f);
    }
}

/* ---- the layouts ---- */
static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* a bone's picture box in the layout's units: its middle and size (the bone's place, scale and box); 0 when not there */
static int piece(const PortRemakeLayout* l, const char* bone, f32* cx, f32* cy, f32* w, f32* h) {
    float x, y, x0, y0, x1, y1, sx = 1.0f, sy = 1.0f;
    if (l == NULL || !portRemakeLayoutBone(l, bone, &x, &y) || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    *cx = x + 0.5f * (x0 + x1) * sx;
    *cy = y + 0.5f * (y0 + y1) * sy;
    *w = (x1 - x0) * sx;
    *h = (y1 - y0) * sy;
    return 1;
}

/* a bone's place (0 when not there) */
static int place(const PortRemakeLayout* l, const char* bone, f32* x, f32* y) {
    return l != NULL && portRemakeLayoutBone(l, bone, x, y);
}

/* one value of a bone in an animation at frame (fallback when there is none) */
static f32 animAt(const PortRemakeLayout* l, const char* anim, const char* bone, int value, f32 frame, f32 fallback) {
    float v;
    if (l == NULL || !portRemakeLayoutAnim(l, anim, bone, value, frame, &v)) {
        return fallback;
    }
    return v;
}

static int animLen(const PortRemakeLayout* l, const char* anim, int fallback) {
    const int n = l != NULL ? portRemakeLayoutAnimFrames(l, anim) : -1;
    return n > 0 ? n : fallback;
}

/* the own words' language (0 English, 1 French, 2 German, 3 Italian, 4 Spanish, 5 Japanese), as the game's text is */
static int wordLanguage(void) {
    const char* dir = portTextLanguageDir();
    if (dir != NULL) {
        return strcmp(dir, "FR") == 0 ? 1 : strcmp(dir, "DE") == 0 ? 2 : strcmp(dir, "IT") == 0 ? 3
             : strcmp(dir, "SP") == 0 ? 4 : 0;
    }
    switch (gp->language) {
        case 0: return 5;
        case 2: return 2;
        case 3: return 1;
        case 4: return 4;
        case 5: return 3;
        default: return 0;
    }
}

/* frames a piece has been drawn without a break (its In animation): 0 when not drawn in the last few retraces */
static struct {
    u32 at;
    int age;
} sAge[4];
static int age(int slot) {
    const u32 now = VIGetRetraceCount();
    if (now - sAge[slot].at > 4u) {
        sAge[slot].age = 0;
    } else if (now != sAge[slot].at && sAge[slot].age < 1000) {
        sAge[slot].age++;
    }
    sAge[slot].at = now;
    return sAge[slot].age;
}

/* how far an In animation's slide (bone's translation x) still has to go at frame f: its value there less its
 * last frame's */
static f32 slideLeft(const PortRemakeLayout* l, const char* anim, const char* bone, f32 f) {
    const int n = animLen(l, anim, 0);
    if (n <= 0 || f >= (f32)n) {
        return 0.0f;
    }
    return animAt(l, anim, bone, 7, f, 0.0f) - animAt(l, anim, bone, 7, (f32)n, 0.0f);
}

/* ---- the shop ---- */
int portRemakeShopOwns(int which) {
    if (which == 0) {
        return !gcLook("TTYD_REMAKE_GC_SHOPNAME") && portRemakeLayout(L_NORMAL) != NULL && picReady(P_NAME);
    }
    if (which == 1) {
        return !gcLook("TTYD_REMAKE_GC_SHOPPOINT") && portRemakeLayout(L_INFO) != NULL && picReady(P_POINT) &&
               picReady(P_DIGITS);
    }
    return !gcLook("TTYD_REMAKE_GC_SHOPLIST") && portRemakeLayout(L_LIST) != NULL &&
           portRemakeLayout(L_LIST_ROW) != NULL && picReady(P_LIST);
}

int portRemakeShopPriceFrames(void) {
    return animLen(portRemakeLayout(L_PRICE), "Unit_Price_In", 10);
}

/* Unit_Price: its plate (Base), the coin at the left of its Icon box (the shop_coin row's cut: 42 x 46 of the
 * picture, 24 in from the box's left) and the price in the price pane's box right of the coin, all centred on the plate;
 * Unit_Price_In grows the whole of it (IO's y scale) from IO's line */
int portRemakeShopPriceDisp(float x, float y, int price, float frame) {
    const PortRemakeLayout* l = portRemakeLayout(L_PRICE);
    f32 bx, by, bw, bh, ix, iy, iw, ih, tx, ty, tw, th, io, sy, k, coinR, left, right;
    if (gcLook("TTYD_REMAKE_GC_SHOPPRICE") || !piece(l, "Base", &bx, &by, &bw, &bh) ||
        !piece(l, "Icon", &ix, &iy, &iw, &ih) || !piece(l, "#h294fe7fbcdda177d", &tx, &ty, &tw, &th) || !picReady(P_PRICE) ||
        !picReady(P_COIN) || !picReady(P_DIGITS)) {
        return 0;
    }
    if (!place(l, "IO", NULL, &io)) {
        io = by;
    }
    sy = animAt(l, "Unit_Price_In", "IO", 1, frame, 1.0f);
    if (sy <= 0.0f) {
        return 1;
    }
    k = SHOP_K;
    /* (each piece's place from the plate's middle, squashed toward IO's line) */
#define PX(v) (x + ((v) - bx) * k)
#define PY(v) (y + ((io - by) + ((v) - io) * sy) * k)
    centred(P_PRICE, PX(bx), PY(by), bw * k, bh * k * sy, 0xFF);
    centred(P_COIN, PX(ix - 0.5f * iw + 24.0f), PY(iy), 42.0f * k, 46.0f * k * sy, 0xFF);
    coinR = ix - 0.5f * iw + 45.0f;
    left = tx - 0.5f * tw > coinR ? tx - 0.5f * tw : coinR;
    right = tx + 0.5f * tw;
    digits(price, PX(0.5f * (left + right)), PY(ty), th * k, sy, (right - left) * k, 0, 0xFFFFFFu, 0xFF);
#undef PX
#undef PY
    return 1;
}

/* Shop_Normal's name banner; Name_In brings the Name bone down to its place, Name_Out takes it up and away */
int portRemakeShopNameDisp(float x, float y, int phase, float t, int alpha) {
    const PortRemakeLayout* l = portRemakeLayout(L_NORMAL);
    const char* anim = phase == 1 ? "Shop_Normal_Name_In" : phase == 2 ? "#hc8891941cab622be" : NULL;
    f32 bx, by, bw, bh, rest, dy = 0.0f;
    if (!portRemakeShopOwns(0) || !piece(l, "#h450f1d26a2ad0a26", &bx, &by, &bw, &bh) || !place(l, "Name", NULL, &rest)) {
        return 0;
    }
    if (anim != NULL) {
        const int n = animLen(l, anim, 0);
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        dy = animAt(l, anim, "Name", 8, t * (f32)n, rest) - rest;
    }
    centred(P_NAME, x, y + dy * SHOP_K, bw * SHOP_K, bh * SHOP_K, alpha);
    return 1;
}

/* Info_Shop's points plate with its title (Txt_Title's box: "Pts." in the game's language, the set's
 * own word from the remake's text) and the points right-aligned on the number pane's box over its shadow, all from IO's
 * place on (x, y). Its way-in animation slides IO in each time it shows: the remake's comes from the right edge; the game's
 * window is at the left, so it comes from the left */
int portRemakeShopPointsDisp(float x, float y, int points, int slot) {
    const PortRemakeLayout* l = portRemakeLayout(L_INFO);
    f32 bx, by, bw, bh, tx, ty, tw, th, nx, ny, nw, nh, sx, sy, ox = 0.0f, oy = 0.0f;
    int title, a;
    if (!portRemakeShopOwns(1) || !piece(l, "#hcd675fdbc1482ed1", &bx, &by, &bw, &bh) ||
        !piece(l, "#h77da03399b274d50", &nx, &ny, &nw, &nh)) {
        return 0;
    }
    place(l, "IO", &ox, &oy);
    title = P_PTS + wordLanguage();
    if (!picReady(title)) {
        title = P_PTS;
    }
    a = age(slot ? 1 : 0);
    x -= slideLeft(l, "#hbf7b0e721e8006dc", "IO", (f32)a) * SHOP_K;
#define PX(v) (x + ((v) - ox) * SHOP_K)
#define PY(v) (y + ((v) - oy) * SHOP_K)
    centred(P_POINT, PX(bx), PY(by), bw * SHOP_K, bh * SHOP_K, 0xFF);
    if (picReady(title) && piece(l, "Txt_Title", &tx, &ty, &tw, &th)) {
        centred(title, PX(tx), PY(ty), tw * SHOP_K, th * SHOP_K, 0xFF);
    }
    if (place(l, "#h28bac70e38c5c7e7", &sx, &sy)) {
        f32 px, py;
        place(l, "#h77da03399b274d50", &px, &py);
        digits(points, PX(nx + 0.5f * nw + (sx - px)), PY(ny + (sy - py)), nh * 0.9f * SHOP_K, 1.0f, nw * SHOP_K, 1,
               SHOP_SHADOW, 0xFF);
    }
    digits(points, PX(nx + 0.5f * nw), PY(ny), nh * 0.9f * SHOP_K, 1.0f, nw * SHOP_K, 1, 0xFFFFFFu, 0xFF);
#undef PX
#undef PY
    return 1;
}

/* ---- the prize list (Wdw_ShopPoint; its rows on the window's ten row places) ---- */
static struct {
    f32 x, y, k;
} sList;

float portRemakeShopListDisp(float x, float y, int phase, float t, int alpha) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST);
    const char* anim = phase == 1 ? "#hb7ee8f71d3cd2810" : phase == 2 ? "#h69347a6aefb8f175" : NULL;
    f32 wx, wy, ww, wh, io = 0.0f, sy = 1.0f;
    if (!portRemakeShopOwns(2) || !piece(l, "Wdw", &wx, &wy, &ww, &wh)) {
        return 0.0f;
    }
    place(l, "IO", NULL, &io);
    if (anim != NULL) {
        t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        sy = animAt(l, anim, "IO", 1, t * (f32)animLen(l, anim, 0), 1.0f);
    }
    sList.x = x - wx * LIST_K;
    sList.y = y - wy * LIST_K;
    sList.k = sy > 0.0f ? LIST_K : 0.0f;
    if (sy > 0.0f) {
        centred(P_LIST, x, sList.y + (io + (wy - io) * sy) * LIST_K, ww * LIST_K, wh * LIST_K * sy, alpha);
    }
    /* (the text only on the whole window: it pops in once the window is open) */
    return sy >= 0.999f ? LIST_K : -1.0f;
}

int portRemakeShopListAt(int what, int row, float* x, float* y, float* w, float* h) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST);
    const PortRemakeLayout* u = portRemakeLayout(L_LIST_ROW);
    char bone[16];
    f32 rx, ry, cx, cy, cw, ch;
    if (sList.k <= 0.0f) {
        return 0;
    }
    if (what == 0) {
        if (!piece(l, "Txt_Title", &cx, &cy, &cw, &ch)) {
            return 0;
        }
        *x = sList.x + cx * sList.k;
        *y = sList.y + cy * sList.k;
        *w = cw * sList.k;
        *h = ch * sList.k;
        return 1;
    }
    snprintf(bone, sizeof(bone), "Lct_%02d", row + 1);
    if (!place(l, bone, &rx, &ry) || !piece(u, what == 1 ? "#hd6d542e3ac1059c6" : "Txt_Name", &cx, &cy, &cw, &ch)) {
        return 0;
    }
    *x = sList.x + (rx + (what == 1 ? cx + 0.5f * cw : cx - 0.5f * cw)) * sList.k;
    *y = sList.y + (ry + cy) * sList.k;
    *w = cw * sList.k;
    *h = ch * sList.k;
    return 1;
}

/* ---- the counters: Info_Token's plate (Base), its icon (the bone's, at its scale) and the count right-aligned on
 * the number pane's box over its shadow, from IO's place on (x, y); its way-in animation slides it in from the left edge (the
 * game's counters are at the left) each time it shows (age slot) ---- */
static int counterDisp(float x, float y, int count, const char* iconBone, int icon, int slot) {
    const PortRemakeLayout* l = portRemakeLayout(L_TOKEN);
    f32 bx, by, bw, bh, ix, iy, iw, ih, nx, ny, nw, nh, sx, sy, px, py, ox = 0.0f, oy = 0.0f;
    if (!piece(l, "Base", &bx, &by, &bw, &bh) || !piece(l, iconBone, &ix, &iy, &iw, &ih) ||
        !piece(l, "#h77da03399b274d50", &nx, &ny, &nw, &nh) || !picReady(P_TOKEN) || !picReady(icon) || !picReady(P_DIGITS)) {
        return 0;
    }
    place(l, "IO", &ox, &oy);
    x -= slideLeft(l, "#hdbb9e5a42b9746c3", "IO", (f32)age(slot)) * SHOP_K;
#define PX(v) (x + ((v) - ox) * SHOP_K)
#define PY(v) (y + ((v) - oy) * SHOP_K)
    centred(P_TOKEN, PX(bx), PY(by), bw * SHOP_K, bh * SHOP_K, 0xFF);
    centred(icon, PX(ix), PY(iy), iw * SHOP_K, ih * SHOP_K, 0xFF);
    if (place(l, "#h28bac70e38c5c7e7", &sx, &sy) && place(l, "#h77da03399b274d50", &px, &py)) {
        digits(count, PX(nx + 0.5f * nw + (sx - px)), PY(ny + (sy - py)), nh * 0.86f * SHOP_K, 1.0f,
               nw * 0.82f * SHOP_K, 1, 0x333333u, 0xFF);
    }
    digits(count, PX(nx + 0.5f * nw), PY(ny), nh * 0.86f * SHOP_K, 1.0f, nw * 0.82f * SHOP_K, 1, 0xFFFFFFu, 0xFF);
#undef PX
#undef PY
    return 1;
}

/* the Pianta token counter: the plate's own token icon */
int portRemakeTokenDisp(float x, float y, int count) {
    return !gcLook("TTYD_REMAKE_GC_TOKEN") && counterDisp(x, y, count, "#hccc443bc011ed036", P_TOKEN_ICON, 2);
}

/* the coin counter (evt_window.c coin_disp, the shops' buying and selling): the same plate with the coin (the item
 * lists' small coin), a Shine Sprite or a Star Piece (the plate's own icons) */
int portRemakeCoinWinOwns(void) {
    return !gcLook("TTYD_REMAKE_GC_COINWIN") && portRemakeLayout(L_TOKEN) != NULL && picReady(P_TOKEN) &&
           picReady(P_DIGITS) && picReady(P_LCOIN);
}

int portRemakeCoinWinDisp(float x, float y, int type, int count) {
    if (!portRemakeCoinWinOwns()) {
        return 0;
    }
    switch (type) {
        case 0: return counterDisp(x, y, count, "#hccc443bc011ed036", P_LCOIN, 3);
        case 1: return counterDisp(x, y, count, "Icon_Shine", P_TOKEN_SHINE, 3);
        case 2: return counterDisp(x, y, count, "#h356d70625986b921", P_TOKEN_STAR, 3);
        default: return 0;
    }
}

/* ---- the item lists (src/manager/winmgr.c select_disp: selling, storage, giving, the badge and Star Piece shops)
 * as the remake's Wdw_Select_Item with its goods button rows. The game's list keeps its rows (24 apart, eight shown:
 * its cursor, touch rows and scrolling stay the game's); the remake's window is drawn at the size that puts its rows
 * (its row places one, two, ...; eight between its scissor marks) on the game's ---- */
#define L_ITEMS "ui/cmn/Wdw_Select_Item.bfres.zst"
#define L_GOODS "ui/cmn/#hb352ee268dac4719.bfres.zst"
#define LIST_ON_RGB 0xFFE27Au /* the chosen row's tint: Paper Cut's pick */
#define LIST_GREY_RGB 0xB4B4B4u

static struct {
    f32 k;      /* 2D units a remake unit (0: the game's list) */
    f32 ox, oy; /* where the layout's origin is */
} sItems;

int portRemakeItemListOwns(void) {
    return !gcLook("TTYD_REMAKE_GC_ITEMLIST") && portRemakeLayout(L_ITEMS) != NULL &&
           portRemakeLayout(L_GOODS) != NULL && picReady(P_LWDW) && picReady(P_LBG) && picReady(P_LBTN) &&
           picReady(P_LBTN_ON);
}

/* a picture drawn in three parts across x0-x1: its ends (end of its width each side, drawn endW wide) kept, its
 * middle stretched */
static void threePart(int i, f32 x0, f32 y0, f32 x1, f32 y1, f32 end, f32 endW, u32 rgb, int alpha) {
    if (x1 - x0 < 2.0f * endW) {
        endW = 0.5f * (x1 - x0);
    }
    picState(i, rgb, alpha);
    quad(x0, y0, x0 + endW, y1, 0.0f, end);
    quad(x0 + endW, y0, x1 - endW, y1, end, 1.0f - end);
    quad(x1 - endW, y0, x1, y1, 1.0f - end, 1.0f);
}

float portRemakeItemListDisp(float rowX, float rowY, float pitch, float scale, int alpha, float* titleX,
                             float* titleY) {
    const PortRemakeLayout* l = portRemakeLayout(L_ITEMS);
    f32 p1x, p1y, p2y, wx, wy, ww, wh, bx, by, bw, bh, tx, ty, tw, th, cx, cy, k;
    sItems.k = 0.0f;
    if (!portRemakeItemListOwns() || !place(l, "#hf884a09b6f4df8e1", &p1x, &p1y) || !place(l, "#hf8849d9b6f4df3c8", NULL, &p2y) ||
        p1y - p2y <= 0.0f || !piece(l, "Wdw", &wx, &wy, &ww, &wh)) {
        return 0.0f;
    }
    k = pitch / (p1y - p2y);
    sItems.k = k;
    sItems.ox = rowX - p1x * k;
    sItems.oy = rowY - p1y * k;
    /* (the window grows from its middle while the game's opens) */
    cx = sItems.ox + wx * k;
    cy = sItems.oy + wy * k;
    if (scale > 0.0f) {
        if (piece(l, "Bg", &bx, &by, &bw, &bh)) {
            centred(P_LBG, cx + (bx - wx) * k * scale, cy + (by - wy) * k * scale, bw * k * scale, bh * k * scale,
                    alpha);
        }
        centred(P_LWDW, cx, cy, ww * k * scale, wh * k * scale, alpha);
    }
    if (titleX != NULL && titleY != NULL && piece(l, "Txt_Title", &tx, &ty, &tw, &th)) {
        *titleX = sItems.ox + tx * k;
        *titleY = sItems.oy + ty * k;
    }
    return k;
}

/* a row's button (Btn_Default, or Btn_Select chosen) behind the game's row whose middle is (x, y), the layout's
 * Ctrl */
void portRemakeItemListRow(float x, float y, int chosen, int grey) {
    const PortRemakeLayout* g = portRemakeLayout(L_GOODS);
    f32 bx, by, bw, bh;
    const f32 k = sItems.k;
    if (k <= 0.0f || !piece(g, chosen ? "Btn_Select" : "Btn_Default", &bx, &by, &bw, &bh)) {
        return;
    }
    /* (its picture's rounded ends are a tenth of its width each side; the box is wider: the ends kept round) */
    threePart(chosen ? P_LBTN_ON : P_LBTN, x + (bx - 0.5f * bw) * k, y + (by - 0.5f * bh) * k,
              x + (bx + 0.5f * bw) * k, y + (by + 0.5f * bh) * k, 0.1f, 0.5f * bh * k,
              chosen ? LIST_ON_RGB : grey ? LIST_GREY_RGB : 0xFFFFFFu, 0xFF);
}

/* the row's currency icon (0 coins, 1 Star Pieces, 2 Pianta tokens) at the coin icon's place, and where the price's
 * right end goes (the price pane's) and its room */
int portRemakeItemListPrice(float x, float y, int currency, float* right, float* room) {
    const PortRemakeLayout* g = portRemakeLayout(L_GOODS);
    f32 ix, iy, iw, ih, tx, ty, tw, th;
    const f32 k = sItems.k;
    const int pic = currency == 1 ? P_LSTAR : currency == 2 ? P_LMONTE : P_LCOIN;
    if (k <= 0.0f || !piece(g, "#h6ec4c6b859279674", &ix, &iy, &iw, &ih) || !piece(g, "#h294fe7fbcdda177d", &tx, &ty, &tw, &th)) {
        return 0;
    }
    if (picReady(pic)) {
        centred(pic, x + ix * k, y + iy * k, iw * k, ih * k, 0xFF);
    }
    *right = x + (tx + 0.5f * tw) * k;
    *room = tw * k;
    return 1;
}

int portRemakeItemListCoinLeft(float x, float y, float* left) {
    const PortRemakeLayout* g = portRemakeLayout(L_GOODS);
    f32 ix, iy, iw, ih;
    (void)y;
    if (sItems.k <= 0.0f || !piece(g, "#h6ec4c6b859279674", &ix, &iy, &iw, &ih)) {
        return 0;
    }
    *left = x + (ix - 0.5f * iw) * sItems.k;
    return 1;
}

/* the line under a new item (the layout's Line, as wide as its box), on the rows' middle line at y */
void portRemakeItemListLine(float x, float y) {
    const PortRemakeLayout* l = portRemakeLayout(L_ITEMS);
    f32 lx, ly, lw, lh, px;
    if (sItems.k <= 0.0f || !picReady(P_LLINE) || !piece(l, "Line", &lx, &ly, &lw, &lh) ||
        !place(l, "#hf884a09b6f4df8e1", &px, NULL)) {
        return;
    }
    centred(P_LLINE, x + (lx - px) * sItems.k, y, lw * sItems.k, lh * sItems.k, 0xFF);
}

/* ---- the Journal's front page (src/window/win_log.c) as the remake's MainMenu_Log: its entries as the remake's log buttons
 * buttons on the Lct_Btn_* places, two columns. The game's five go where the remake has them; Paper Cut's own fill
 * the remake's other places (Notes, Art Gallery, Sound Gallery), then more rows below at the same pitch, the whole
 * grid then drawn closer (its rows and buttons' height) so its last row stays where the remake's last is. All the
 * Journal's pages are placed as the other Start menu pages are (portRemakeMenuK units a remake unit, hanging from the
 * frame's top: logAt), slid with the menu; the layout's sheet takes the game's page's place
 * (portRemakeLogSheetDisp) ---- */
#define L_LOG "ui/menu/MainMenu_Log.bfres.zst"
#define L_LOGBTN "ui/cmn/#hfa254d291487ea90.bfres.zst"
#define LOG_PAGE_W 570.0f /* (the game's page's width: its Crystal Stars carousel is drawn to it) */
#define LOG_MAX 16

/* a layout point (lx, ly) on the 2D camera as the Start menu's pages are, slid (sx, sy) with the menu */
static void logAt(f32 lx, f32 ly, f32 sx, f32 sy, f32* x, f32* y) {
    const f32 k = portRemakeMenuK();
    *x = sx + lx * k;
    *y = sy + 240.0f - (540.0f - ly) * k;
}

int portRemakeLogOn(void) {
    return !gcLook("TTYD_REMAKE_GC_JOURNAL") && portRemakeLayout(L_LOG) != NULL && portRemakeLayout(L_LOGBTN) != NULL &&
           picReady(P_LOGBTN);
}

int portRemakeLogPlace(int n, const int* ids, int k, float* x, float* y, float* w, float* h) {
    /* the game's entries' places by id (0 map, 1 Crystal Stars, 2 badges, 3 recipes, 4 Tattle log), then the
     * remake's places the game has no entry for */
    static const char* const kGame[5] = {"#hcf1c6e02c9502512", "#h8f248d4df256a7a1", "#h90b44d400f2d30ff", "#h465615382f5b28c8",
                                         "#ha50130b679f16968"};
    static const char* const kFree[3] = {"#h61560fbc27dba1d6", "#h9d8930ca3953d311", "#h3a25aabf7e99007f"};
    const PortRemakeLayout* l = portRemakeLayout(L_LOG);
    const PortRemakeLayout* b = portRemakeLayout(L_LOGBTN);
    f32 sx, sy, sw, sh, lx, top, low, rx, pitch, bx, by, bw, bh, px[LOG_MAX], py[LOG_MAX], kk, bottom, squeeze;
    int i, extra = 0, free = 0, more = 0;
    if (!portRemakeLogOn() || n <= 0 || n > LOG_MAX || k < 0 || k >= n || !piece(l, "#ha2a64aec08d16da1", &sx, &sy, &sw, &sh) ||
        sw <= 0.0f || !place(l, "#hcf1c6e02c9502512", &lx, &top) || !place(l, "#h8f248d4df256a7a1", NULL, &low) ||
        !place(l, "#ha50130b679f16968", &rx, NULL) || !place(l, "#h9d8930ca3953d311", NULL, &bottom) ||
        !piece(b, "Btn", &bx, &by, &bw, &bh)) {
        return 0;
    }
    pitch = top - low;
    /* (the lowest row: the remake's, or lower with more entries) */
    {
        f32 last = bottom;
        for (i = 0; i < n; i++) {
            if (ids[i] >= 0 && ids[i] < 5) {
                if (!place(l, kGame[ids[i]], &px[i], &py[i])) {
                    return 0;
                }
            } else if (free < 3 && place(l, kFree[free], &px[i], &py[i])) {
                free++;
            } else {
                /* left, then right, a row under the remake's last each two */
                px[i] = (more & 1) ? rx : lx;
                py[i] = bottom - pitch * (f32)(1 + more / 2);
                more++;
            }
            extra += ids[i] >= 5;
            last = py[i] < last ? py[i] : last;
        }
        squeeze = last < bottom && top > last ? (top - bottom) / (top - last) : 1.0f;
    }
    kk = portRemakeMenuK();
    logAt(px[k], top + (py[k] - top) * squeeze, 0.0f, 0.0f, x, y);
    *w = bw * kk;
    *h = bh * kk * squeeze;
    (void)extra;
    (void)by;
    (void)sx;
    (void)sy;
    (void)sh;
    return 1;
}

/* the Journal's page as MainMenu_Log's sheet (log_sheet), slid (x, y) with the menu: 0 when the game's page is
 * drawn (TTYD_REMAKE_GC_JOURNAL, or no picture) */
int portRemakeLogSheetDisp(float x, float y) {
    const PortRemakeLayout* l = portRemakeLayout(L_LOG);
    f32 cx, cy, w, h, ax, ay;
    const f32 k = portRemakeMenuK();
    if (!portRemakeLogOn() || !picReady(P_LOG_SHEET) || !piece(l, "#ha2a64aec08d16da1", &cx, &cy, &w, &h)) {
        return 0;
    }
    logAt(cx, cy, x, y, &ax, &ay);
    centred(P_LOG_SHEET, ax, ay, w * k, h * k, 0xFF);
    return 1;
}

/* where the hand points at a button centred on (x, y) w x h: the log button's Lct_C_ */
void portRemakeLogHand(float x, float y, float w, float h, float* hx, float* hy) {
    const PortRemakeLayout* b = portRemakeLayout(L_LOGBTN);
    f32 bx, by, bw, bh, cx = 0.0f, cy = 0.0f;
    *hx = x - 0.5f * w;
    *hy = y;
    if (piece(b, "Btn", &bx, &by, &bw, &bh) && bw > 0.0f && place(b, "Lct_C_", &cx, &cy)) {
        *hx = x + cx * (w / bw);
        *hy = y + cy * (h / bh);
    }
}

/* one button centred on (x, y), w x h: the button (its Btn box: the picture's top half), its word on its text pane's box
 * in the game's font over the Journal's dark lettering colour, and the chosen one's light (its light pane, added on,
 * pulsing) */
void portRemakeLogButtonDisp(float x, float y, float w, float h, const char* word, int chosen) {
    const PortRemakeLayout* b = portRemakeLayout(L_LOGBTN);
    f32 bx, by, bw, bh, tx, ty, tw, th, gx, gy, gw, gh, s;
    if (!portRemakeLogOn() || !piece(b, "Btn", &bx, &by, &bw, &bh) || bw <= 0.0f || bh <= 0.0f) {
        return;
    }
    s = w / bw;
    {
        const f32 sh = h / bh;
        /* (the button's middle is Btn's box's: x, y stand for the Ctrl bone, Btn sits under it) */
        centred(P_LOGBTN, x + bx * s, y + by * sh, w, h, 0xFF);
        if (chosen && picReady(P_LOGLIGHT) && piece(b, "#h2a1ac50b153aab0c", &gx, &gy, &gw, &gh)) {
            const f32 pulse = 0.75f + 0.25f * sinf((f32)VIGetRetraceCount() * 0.1f);
            picState(P_LOGLIGHT, 0xFFFFFFu, (int)(0xFF * pulse));
            GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
            quad(x + (gx - 0.5f * gw) * s, y + (gy - 0.5f * gh) * sh, x + (gx + 0.5f * gw) * s,
                 y + (gy + 0.5f * gh) * sh, 0.0f, 1.0f);
        }
        if (word != NULL && piece(b, "#h0eeff8395f744358", &tx, &ty, &tw, &th)) {
            /* (its letters as tall as the box: the word's call takes a label 1 / 0.62 of its letters' height) */
            portRemakeLabelWord(word, 0x0E2E6Eu, x + tx * s, y + ty * sh, tw * s, th * sh / 0.62f,
                                chosen ? 0xFFFFFFFFu : 0xE0E0E0FFu);
        }
    }
}

/* ---- the Journal's Crystal Stars page as the remake's: its sky (Bg) and its sheet (Sheet) round it,
 * its StarStone bone (where the stars turn) at (cx, cy) (portRemakeLogStarsPlace), at the pages' scale; its title
 * (Txt_Title) in the game's font. times alpha. 0 when the game's panel is drawn ---- */
#define L_STARS "ui/menu/#hf029445b350fd7b8.bfres.zst"

int portRemakeLogStarsPlace(float sx, float sy, float* cx, float* cy, float* radius) {
    const PortRemakeLayout* l = portRemakeLayout(L_STARS);
    const PortRemakeLayout* m = portRemakeLayout(L_LOG);
    f32 ox, oy, mx, my, mw, mh;
    if (!portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_STARS") || !piece(m, "#ha2a64aec08d16da1", &mx, &my, &mw, &mh) ||
        mw <= 0.0f || !place(l, "StarStone", &ox, &oy)) {
        return 0;
    }
    logAt(ox, oy, sx, sy, cx, cy);
    /* (the game's carousel is drawn to its 570-wide page: that page is the remake's sheet) */
    *radius = portRemakeMenuK() * mw / LOG_PAGE_W;
    return 1;
}

int portRemakeLogStarsHand(float* hx, float* hy) {
    const PortRemakeLayout* l = portRemakeLayout(L_STARS);
    f32 cx, cy, r, ox, oy, px, py;
    /* (the page at rest: win_log.c's carousel place with the game's page at 0, 0) */
    if (!portRemakeLogStarsPlace(0.0f, -20.0f, &cx, &cy, &r) || !place(l, "StarStone", &ox, &oy) ||
        !place(l, "Lct_C_", &px, &py)) {
        return 0;
    }
    *hx = cx + (px - ox) * portRemakeMenuK();
    *hy = cy + (py - oy) * portRemakeMenuK();
    return 1;
}

static int starsReady(void) {
    const PortRemakeLayout* l = portRemakeLayout(L_STARS);
    const PortRemakeLayout* m = portRemakeLayout(L_LOG);
    f32 sx, sy, sw, sh, gx, gy, gw, gh, ox, oy, mx, my, mw, mh;
    return portRemakeLogOn() && !gcLook("TTYD_REMAKE_GC_STARS") && piece(m, "#ha2a64aec08d16da1", &mx, &my, &mw, &mh) &&
           mw > 0.0f && piece(l, "Sheet", &sx, &sy, &sw, &sh) && piece(l, "Bg", &gx, &gy, &gw, &gh) &&
           place(l, "StarStone", &ox, &oy) && picReady(P_STARS_SHEET) && picReady(P_STARS_BG);
}

int portRemakeLogStarsDisp(float cx, float cy, const char* title, int alpha) {
    const PortRemakeLayout* l = portRemakeLayout(L_STARS);
    f32 sx, sy, sw, sh, gx, gy, gw, gh, ox, oy, k;
    (void)title; /* (the title: portRemakeLogStarsTitle, after the carousel's stars) */
    if (!starsReady()) {
        return 0;
    }
    piece(l, "Sheet", &sx, &sy, &sw, &sh);
    piece(l, "Bg", &gx, &gy, &gw, &gh);
    place(l, "StarStone", &ox, &oy);
    k = portRemakeMenuK();
    if (alpha <= 0) {
        return 1;
    }
    centred(P_STARS_BG, cx + (gx - ox) * k, cy + (gy - oy) * k, gw * k, gh * k, alpha);
    centred(P_STARS_SHEET, cx + (sx - ox) * k, cy + (sy - oy) * k, sw * k, sh * k, alpha);
    return 1;
}

/* the page's title (Txt_Title), drawn after the carousel's stars as the remake has it over them: drawn before, the
   far stars' tips came up over its lower edge and cut the tail of "Stars"' a, which read "Stors" (J2
   remake2d_menu_on journal_stones) */
void portRemakeLogStarsTitle(float cx, float cy, const char* title, int alpha) {
    const PortRemakeLayout* l = portRemakeLayout(L_STARS);
    f32 gx, gy, gw, gh, ox, oy, tx, ty, tw, th, k;
    if (title == NULL || alpha <= 0 || !starsReady() || !piece(l, "Txt_Title", &tx, &ty, &tw, &th)) {
        return;
    }
    piece(l, "Bg", &gx, &gy, &gw, &gh);
    place(l, "StarStone", &ox, &oy);
    k = portRemakeMenuK();
    /* (the remake's title sits in the sheet's top band, which the Start menu's tabs cover here: kept under them, at
       the sky's top, r2d9a) */
    if (ty + 0.5f * th > gy + 0.5f * gh - 12.0f) {
        ty = gy + 0.5f * gh - 12.0f - 0.5f * th;
    }
    portRemakeLabelWord(title, 0x0E2E6Eu, cx + (tx - ox) * k, cy + (ty - oy) * k, tw * k, th * k / 0.62f,
                        0xFFFFFF00u | (unsigned)(alpha > 0xFF ? 0xFF : alpha));
}

/* ---- the Journal's badge and recipe logs as the remake's list page with Unit_List cells, at the pages' scale: the
 * game's grid (seven to a row, four rows a page: its cursor, pages and scrolling stay the game's) on the remake's
 * cells, the first on the first cell place, the next across on the second, the next row on the third. Places
 * are from the first cell's middle (c0x, c0y) ---- */
#define L_LIST_PAGE "ui/menu/#h746f3078e5e8021f.bfres.zst"
#define L_LIST_UNIT "ui/menu/Unit_List.bfres.zst"

static struct {
    f32 k;
    f32 ck;       /* the cells' own (k, or less: squeezed over the help box) */
    f32 lineY;    /* the hint's and the found count's line when squeezed, else 0 */
    f32 dx;       /* the squeezed cells moved right by (kept centred where the rows were) */
    f32 c0x, c0y; /* the layout's first cell */
} sLogList;

int portPauseHelpTopPage(float* y); /* win_root.c */

float portRemakeLogListBegin(float sx, float sy, float* grid) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST_PAGE);
    f32 x2, y3, ax, ay, bx, by;
    sLogList.k = sLogList.ck = 0.0f;
    if (!portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_LOGLIST") || portRemakeLayout(L_LIST_UNIT) == NULL ||
        !place(l, "#hf3fd8dfded7677df", &sLogList.c0x, &sLogList.c0y) || !place(l, "#hf3fd8efded767992", &x2, NULL) ||
        !place(l, "#hf3fd8ffded767b45", NULL, &y3) || x2 - sLogList.c0x <= 0.0f || sLogList.c0y - y3 <= 0.0f ||
        !picReady(P_LIST_BG) || !picReady(P_CELL) || !picReady(P_PREVIEW)) {
        return 0.0f;
    }
    sLogList.k = portRemakeMenuK();
    logAt(sLogList.c0x, sLogList.c0y, sx, sy, &grid[0], &grid[1]);
    grid[2] = (x2 - sLogList.c0x) * sLogList.k;
    grid[3] = (sLogList.c0y - y3) * sLogList.k;
    /* the cells' scissor (the top scissor mark's corner to the bottom one's), the sort hint (Txt_Sort_Keyassign) and the
     * page arrows' column (the scroll place); the screen and the grid's own right when one is missing */
    grid[4] = 240.0f;
    grid[5] = -240.0f;
    grid[6] = -304.0f;
    grid[7] = 304.0f;
    if (place(l, "Lct_ScissorTop", &ax, &ay) && place(l, "#h154ea4743fba3a32", &bx, &by)) {
        logAt(ax, ay, sx, sy, &grid[6], &grid[4]);
        logAt(bx, by, sx, sy, &grid[7], &grid[5]);
    }
    grid[8] = grid[0] + 7.0f * grid[2];
    grid[9] = grid[1] - 4.0f * grid[3];
    if (place(l, "Txt_Sort_Keyassign", &ax, &ay)) {
        logAt(ax, ay, sx, sy, &grid[8], &grid[9]);
    }
    grid[10] = grid[0] + 7.0f * grid[2];
    if (place(l, "#h3580071a2f81c630", &ax, &ay)) {
        logAt(ax, ay, sx, sy, &grid[10], &ay);
    }
    sLogList.ck = sLogList.k;
    sLogList.lineY = 0.0f;
    sLogList.dx = 0.0f;
    {
        /* the four rows end over the help box (the remake's run under where it stands, the fourth row half hidden,
         * the sort hint and the found count over it), with the hint's and count's line between: the cells drawn
         * smaller about the first one's middle, closer, when they would reach it */
        f32 help;
        if (portPauseHelpTopPage(&help)) {
            const f32 floor = help + 40.0f; /* (the box's title plate stands 16 over it; the line 24) */
            const f32 q = (grid[1] - floor) / (3.5f * grid[3]);
            if (q < 1.0f) {
                const f32 qq = q < 0.6f ? 0.6f : q;
                sLogList.dx = 3.0f * grid[2] * (1.0f - qq);
                grid[0] += sLogList.dx;
                grid[2] *= qq;
                grid[3] *= qq;
                sLogList.ck = sLogList.k * qq;
                grid[5] = grid[1] - 3.5f * grid[3] - 2.0f;
                sLogList.lineY = floor - 13.0f;
                grid[9] = sLogList.lineY;
            }
        }
    }
    return sLogList.k;
}

/* a log page's title (the bone's box) on its sheet (centred cx, cy, sw x sh, layout units), slid (sx, sy) with the
 * menu. The remake has it in the sheet's dark top band (its top 100 of 1040), which the Start menu's tabs cover
 * here: such a title goes under the band instead, over the sheet's left column (centred colX of the sheet's width
 * from its left, colW wide: the page's own empty cloth there) */
static void logSheetTitle(const PortRemakeLayout* l, const char* bone, const char* title, f32 cx, f32 cy, f32 sw,
                          f32 sh, f32 sx, f32 sy, f32 colX, f32 colW) {
    f32 tx, ty, tw, th, ax, ay, h;
    const f32 k = portRemakeMenuK();
    const f32 band = cy + 0.5f * sh - sh * (100.0f / 1040.0f);
    if (title == NULL || !piece(l, bone, &tx, &ty, &tw, &th)) {
        return;
    }
    h = th * k / 0.62f;
    if (ty - 0.5f * th > band - 0.25f * th) {
        ty = band - 0.5f * th - sh * 0.012f;
        tx = cx - 0.5f * sw + sw * colX;
        tw = tw < sw * colW ? tw : sw * colW;
        /* (one line, squeezed to the column: a box 36 or taller would break it in two) */
        h = h < 35.0f ? h : 35.0f;
    }
    logAt(tx, ty, sx, sy, &ax, &ay);
    portRemakeLabelWord(title, 0x0E2E6Eu, ax, ay, tw * k, h, 0xFFFFFFFFu);
}

/* the list page's sheet (Sheet) slid (sx, sy) with the menu, and its title (the badge or recipe title pane) */
void portRemakeLogListSheet(int kind, float sx, float sy, const char* title) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST_PAGE);
    f32 cx, cy, sw, sh, ax, ay;
    const f32 k = sLogList.k;
    if (k <= 0.0f || !picReady(P_LIST_SHEET) || !piece(l, "Sheet", &cx, &cy, &sw, &sh)) {
        return;
    }
    logAt(cx, cy, sx, sy, &ax, &ay);
    centred(P_LIST_SHEET, ax, ay, sw * k, sh * k, 0xFF);
    /* (its left column: x 42-540 of the sheet's 1880, over the preview) */
    logSheetTitle(l, kind ? "#h8784e70efd00222f" : "#h2cf71ee41b72c95a", title, cx, cy, sw, sh, sx, sy, 0.155f, 0.24f);
}

/* where the hand points at a cell centred on (x, y): Unit_List's Lct_C_ (the cell's left middle when not there) */
void portRemakeLogListHand(float x, float y, float* hx, float* hy) {
    const PortRemakeLayout* u = portRemakeLayout(L_LIST_UNIT);
    f32 cx, cy, fx, fy, fw, fh;
    const f32 k = sLogList.ck > 0.0f ? sLogList.ck : portRemakeMenuK(); /* (the cells' own, squeezed or not) */
    *hx = x;
    *hy = y;
    if (place(u, "Lct_C_", &cx, &cy)) {
        *hx = x + cx * k;
        *hy = y + cy * k;
    } else if (piece(u, "#hed70d70f365f8d1e", &fx, &fy, &fw, &fh)) {
        *hx = x + (fx - 0.5f * fw) * k;
    }
}

/* the panel behind the cells (BG), the first cell's middle at (c0x, c0y) */
void portRemakeLogListBg(float c0x, float c0y) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST_PAGE);
    f32 bx, by, bw, bh;
    const f32 k = sLogList.k;
    c0x -= sLogList.dx; /* (the panel stays where the rows were) */
    if (k > 0.0f && piece(l, "BG", &bx, &by, &bw, &bh)) {
        centred(P_LIST_BG, c0x + (bx - sLogList.c0x) * k, c0y + (by - sLogList.c0y) * k, bw * k, bh * k, 0xFF);
    }
}

/* a cell centred on (x, y): its frame (the kind's two shades by parity), the chosen one's glow, the not-found mark */
void portRemakeLogListCell(int kind, float x, float y, int parity, int known, int chosen) {
    const PortRemakeLayout* u = portRemakeLayout(L_LIST_UNIT);
    f32 fx, fy, fw, fh;
    const f32 k = sLogList.ck;
    const int frame = P_CELL + (kind ? 2 : 0) + (parity & 1);
    if (k <= 0.0f || !piece(u, "#hed70d70f365f8d1e", &fx, &fy, &fw, &fh)) {
        return;
    }
    if (chosen && picReady(P_CELL_SEL) && piece(u, "#h294bebe240f71861", &fx, &fy, &fw, &fh)) {
        centred(P_CELL_SEL, x + fx * k, y + fy * k, fw * k, fh * k, 0xFF);
        piece(u, "#hed70d70f365f8d1e", &fx, &fy, &fw, &fh);
    }
    if (picReady(frame)) {
        centred(frame, x + fx * k, y + fy * k, fw * k, fh * k, 0xFF);
    }
    if (!known && picReady(P_UNKNOWN + (kind ? 1 : 0)) &&
        piece(u, kind ? "#hc6e7eea7a82307bd" : "#h8f45e33dbbc2a37d", &fx, &fy, &fw, &fh)) {
        centred(P_UNKNOWN + (kind ? 1 : 0), x + fx * k, y + fy * k, fw * k, fh * k, 0xFF);
    }
}

/* the preview left of the cells (its backdrop, the kind's), the first cell's middle at (c0x, c0y): where the chosen
 * one's icon goes (*ix, *iy, *isize across) and the found count (the Total's middle *tx, *ty) */
void portRemakeLogListPreview(int kind, float c0x, float c0y, float* ix, float* iy, float* isize, float* tx,
                              float* ty) {
    const PortRemakeLayout* l = portRemakeLayout(L_LIST_PAGE);
    f32 px, py, pw, ph;
    const f32 k = sLogList.k;
    c0x -= sLogList.dx; /* (the preview stays where it was) */
    *ix = c0x;
    *iy = c0y;
    *isize = 0.0f;
    *tx = c0x;
    *ty = c0y;
    if (k <= 0.0f) {
        return;
    }
    if (piece(l, kind ? "#h369a2ad9d145f93d" : "#h7190f081ee32178c", &px, &py, &pw, &ph) &&
        picReady(P_PREVIEW + (kind ? 1 : 0))) {
        centred(P_PREVIEW + (kind ? 1 : 0), c0x + (px - sLogList.c0x) * k, c0y + (py - sLogList.c0y) * k, pw * k,
                ph * k, 0xFF);
    }
    if (piece(l, "#he9fe010bd107e869", &px, &py, &pw, &ph)) {
        *ix = c0x + (px - sLogList.c0x) * k;
        *iy = c0y + (py - sLogList.c0y) * k;
        *isize = pw * k;
    }
    if (place(l, "#hcec0dbe2a3c87bd3", &px, &py)) {
        *tx = c0x + (px - sLogList.c0x) * k;
        *ty = c0y + (py - sLogList.c0y) * k;
    }
    if (sLogList.lineY != 0.0f) {
        *ty = sLogList.lineY; /* (the count on the hint's line, clear of the cells and the box) */
    }
}

/* ---- the Journal's Tattle log as the remake's, at the pages' scale slid (cx, cy) with the menu: its
 * sheet, its title, the known count at its total's place, a page mark for each page on
 * its nine page icons (this one lit); the game's 16 names on its rows (portRemakeLogEnemyRow) ---- */
#define L_ENEMY "ui/menu/#h859b965a4c7b47fc.bfres.zst"
#define L_ENEMY_ROW "ui/menu/#h277bd2fc3aa01263.bfres.zst"

int portRemakeLogEnemyDisp(float cx, float cy, const char* title, const char* total, int pages, int page) {
    const PortRemakeLayout* l = portRemakeLayout(L_ENEMY);
    f32 sx, sy, sw, sh, tx, ty, tw, th, ax, ay;
    const f32 k = portRemakeMenuK();
    int i;
    if (!portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_TATTLELOG") || !piece(l, "Sheet", &sx, &sy, &sw, &sh) ||
        portRemakeLayout(L_ENEMY_ROW) == NULL || !picReady(P_ENEMY_SHEET)) {
        return 0;
    }
    logAt(sx, sy, cx, cy, &ax, &ay);
    centred(P_ENEMY_SHEET, ax, ay, sw * k, sh * k, 0xFF);
    /* (its left column: x 42-470 of the sheet's 1880, left of the book) */
    logSheetTitle(l, "Txt_Title", title, sx, sy, sw, sh, cx, cy, 0.136f, 0.215f);
    if (total != NULL && piece(l, "#h7d345c342f1e210d", &tx, &ty, &tw, &th)) {
        logAt(tx, ty, cx, cy, &ax, &ay);
        portRemakeLabelWord(total, 0x0E2E6Eu, ax, ay, tw * k, th * k / 0.62f, 0xFFFFFFFFu);
    }
    for (i = 0; pages > 1 && i < pages && i < 9; i++) {
        char bone[16];
        f32 px, py, pw, ph;
        const int dot = P_PAGE_DOT + (i == page ? 1 : 0);
        snprintf(bone, sizeof(bone), "PageIcon_%02d", i + 1);
        if (picReady(dot) && piece(l, bone, &px, &py, &pw, &ph)) {
            logAt(px, py, cx, cy, &ax, &ay);
            centred(dot, ax, ay, pw * k, ph * k, 0xFF);
        }
    }
    return 1;
}

int portRemakeLogEnemySort(float cx, float cy, float* x, float* y) {
    const PortRemakeLayout* l = portRemakeLayout(L_ENEMY);
    f32 tx, ty, tw, th;
    if (!portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_TATTLELOG") || !picReady(P_ENEMY_SHEET) ||
        !piece(l, "Txt_Sort_Keyassign", &tx, &ty, &tw, &th)) {
        return 0;
    }
    logAt(tx + 0.5f * tw, ty, cx, cy, x, y);
    return 1;
}

int portRemakeLogEnemyRow(float cx, float cy, int i, float* row) {
    const PortRemakeLayout* l = portRemakeLayout(L_ENEMY);
    const PortRemakeLayout* u = portRemakeLayout(L_ENEMY_ROW);
    char bone[20];
    f32 rx, ry, ry2, ox, oy, bx, by, b0, b1, b2, b3, gx, gy, gw, gh;
    const f32 k = portRemakeMenuK();
    if (i < 0 || i > 15 || u == NULL || !portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_TATTLELOG") ||
        !picReady(P_ENEMY_SHEET)) {
        return 0;
    }
    snprintf(bone, sizeof(bone), "%s%02d", rtNameOf("#hbdb720540c511b3d"), i + 1);
    if (!place(l, bone, &rx, &ry)) {
        return 0;
    }
    /* (the rows' pitch: to the next row, or from the one over it at a column's foot) */
    snprintf(bone, sizeof(bone), "%s%02d", rtNameOf("#hbdb720540c511b3d"), i % 8 < 7 ? i + 2 : i);
    if (!place(l, bone, NULL, &ry2)) {
        return 0;
    }
    logAt(rx, ry, cx, cy, &ox, &oy);
    row[4] = oy;
    row[5] = (ry > ry2 ? ry - ry2 : ry2 - ry) * k;
    /* the number's box, the name's (Txt_Name), the glow's */
    row[0] = row[1] = row[2] = ox;
    row[3] = 0.0f;
    if (place(u, "#h9403731710d83bc1", &bx, &by) && portRemakeLayoutBox(u, "#h9403731710d83bc1", &b0, &b1, &b2, &b3)) {
        row[0] = ox + (bx + b0) * k;
        row[1] = row[2] = ox + (bx + b2) * k;
    }
    if (place(u, "Txt_Name", &bx, &by) && portRemakeLayoutBox(u, "Txt_Name", &b0, &b1, &b2, &b3)) {
        row[2] = ox + (bx + b0) * k;
        row[3] = (b2 - b0) * k;
    }
    row[6] = row[0];
    row[7] = row[2] + row[3];
    row[8] = row[5];
    if (piece(u, "#he6fe5e7fac9793b3", &gx, &gy, &gw, &gh)) {
        row[6] = ox + (gx - 0.5f * gw) * k;
        row[7] = ox + (gx + 0.5f * gw) * k;
        row[8] = gh * k;
    }
    return 1;
}

/* the chosen row's glow (its height to the row's) across x0-x1 on the row's middle y */
void portRemakeLogEnemyGlow(float x0, float x1, float y, float h) {
    if (!portRemakeLogOn() || gcLook("TTYD_REMAKE_GC_TATTLELOG") || portRemakeLayout(L_ENEMY_ROW) == NULL ||
        !picReady(P_ENEMY_GLOW)) {
        return;
    }
    picState(P_ENEMY_GLOW, 0xFFFFFFu, 0xFF);
    quad(x0, y - 0.5f * h, x1, y + 0.5f * h, 0.0f, 1.0f);
}
