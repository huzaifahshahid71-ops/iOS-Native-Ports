/* Remake menus and windows (docs/REMAKE_ICONS.md): the Start menu's labels whose words were painted into the
 * game's picture (the tabs, the Gear and Badges buttons, the Journal's buttons, the sort buttons). With the remake
 * set on, the picture is the remake's blank tab (remake_ui_table.inc); the word goes on it here, in the game's
 * font, pale on an outline in the game's lettering's colour, centred where the game centres its picture. Called at
 * the end of winTexSet_x2 (src/window/win_main.c), which draws every one of those labels. */
#include "win/win_main.h"
#include "manager/fontmgr.h"

#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/text_language.h"
#include "mario/mariost.h"

#include "driver/camdrv.h"
#include "../../settings/hd/remake_guard_mark.h"

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <dolphin/vi.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the game's font's line at scale 1 (its tabs' words fill about 0.6 of a 40-high tab) */
#define LABEL_LINE 24.0f
/* the room kept free each side, as a share of the label's width */
#define LABEL_MARGIN 0.08f
/* letters narrowed down to this share of their width before they get smaller */
#define LABEL_SQUEEZE 0.7f

static u8 mul8(unsigned v, u8 k) {
    return (u8)((v & 0xFF) * k / 0xFF);
}

static void outlined(f32 x, f32 y, f32 sx, f32 sy, GXColor dark, GXColor fill, const char* text) {
    const f32 o = 1.5f * (sy < 0.8f ? sy / 0.8f : 1.0f);
    int dx, dy;
    for (dy = -1; dy <= 1; dy++) {
        for (dx = -1; dx <= 1; dx++) {
            if (dx != 0 || dy != 0) {
                winFontSet((Vec){x + dx * o, y + dy * o, 0.0f}, (Vec){sx, sy, sy}, dark, "%s", text);
            }
        }
    }
    winFontSet((Vec){x - o * 0.3f, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
    winFontSet((Vec){x + o * 0.3f, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
    winFontSet((Vec){x, y, 0.0f}, (Vec){sx, sy, sy}, fill, "%s", text);
}

/* one line of the word centred on (cx, top - line / 2) in a w-wide room */
static void line(const char* text, f32 cx, f32 top, f32 room, f32 sy, GXColor dark, GXColor fill) {
    const f32 full = (f32)FontGetMessageWidth(text);
    f32 sx = sy;
    if (full <= 0.0f) {
        return;
    }
    if (full * sx > room) {
        sx = room / full;
        if (sx < sy * LABEL_SQUEEZE) {
            sy = sx / LABEL_SQUEEZE;
        }
    }
    outlined(cx - full * sx / 2.0f, top, sx, sy, dark, fill, text);
}

/* the word on a w x h label centred on 'at' (its grey or white tint c) */
static void labelWord(const char* word, unsigned darkRgb, Vec at, f32 w, f32 h, GXColor c) {
    f32 room, sy;
    GXColor dark, fill;
    const char* space;

    room = w * (1.0f - 2.0f * LABEL_MARGIN);
    /* the selected label's white, the others' grey (c), on the word too */
    dark = (GXColor){mul8(darkRgb >> 16, c.r), mul8(darkRgb >> 8, c.g), mul8(darkRgb, c.b), c.a};
    fill = (GXColor){mul8(0xFA, c.r), mul8(0xF6, c.g), mul8(0xEE, c.b), c.a};
    winFontInit();
    space = strchr(word, ' ');
    sy = 0.62f * h / LABEL_LINE;
    if (space != NULL && (f32)FontGetMessageWidth(word) * sy * LABEL_SQUEEZE > room && h >= 36.0f) {
        /* two lines, as the game's own Important Things and Equipped Badges */
        char first[64];
        const size_t n = (size_t)(space - word) < sizeof(first) - 1 ? (size_t)(space - word) : sizeof(first) - 1;
        memcpy(first, word, n);
        first[n] = '\0';
        sy = 0.44f * h / LABEL_LINE;
        line(first, at.x, at.y + LABEL_LINE * sy, room, sy, dark, fill);
        line(space + 1, at.x, at.y, room, sy, dark, fill);
    } else {
        line(word, at.x, at.y + LABEL_LINE * sy / 2.0f, room, sy, dark, fill);
    }
}

void portRemakeLabelWord(const char* word, unsigned dark, float x, float y, float w, float h, unsigned c) {
    if (word == NULL || word[0] == '\0') {
        return;
    }
    labelWord(word, dark, (Vec){x, y, 0.0f}, w, h, (GXColor){(u8)(c >> 24), (u8)(c >> 16), (u8)(c >> 8), (u8)c});
}

int portRemakeUiHasTex(void* tpl, unsigned id) {
    TEXDescriptor* pic;

    if (tpl == NULL || (pic = TEXGet((TEXPalette*)tpl, id)) == NULL || pic->textureHeader == NULL) {
        return 0;
    }
    return portRemakeUiHas(pic->textureHeader->data, pic->textureHeader->width, pic->textureHeader->height,
                           pic->textureHeader->format);
}

BOOL portRemakeLabelDisp(TEXPalette* tpl, u32 id, u32 maskId, Vec at, Vec scale, GXColor c) {
    TEXDescriptor* pic;
    TEXDescriptor* mask;
    unsigned darkRgb = 0;
    const char* word;
    f32 w, h;

    if (tpl == NULL || (pic = TEXGet(tpl, id)) == NULL || pic->textureHeader == NULL ||
        (mask = TEXGet(tpl, maskId)) == NULL || mask->textureHeader == NULL) {
        return FALSE;
    }
    word = portRemakeUiLabel(pic->textureHeader->data, pic->textureHeader->width, pic->textureHeader->height,
                             pic->textureHeader->format, &darkRgb);
    if (word == NULL || word[0] == '\0') {
        return FALSE;
    }
    w = scale.x * (f32)mask->textureHeader->width;
    h = scale.y * (f32)mask->textureHeader->height;
    labelWord(word, darkRgb, at, w < 0.0f ? -w : w, h < 0.0f ? -h : h, c);
    return TRUE;
}

/* The Start menu's page from the remake set's (remake_ui.h kUiPage: 570 x 320 at twice the size; red the ramp from
 * the tab's dark shade to its light one, green the gloss past it to white) */
#define PAGE_W 1140
#define PAGE_H 640

/* rgba (w x h, both multiples of 4) into GX's RGBA8 tiles */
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

static u8 sPage[PAGE_W * PAGE_H * 4] __attribute__((aligned(32))); /* GX RGBA8 */
static GXTexObj sPageObj;
static int sPageState; /* 0 not looked for yet, 1 ready, -1 none (the game's page) */
static int sPageGeneration = -1; /* the set's registration it was looked for in */

/* the next page's box when set (portRemakePageNextBox: Paper Cut's own pages at the remake pages' place) */
static float sPageBox[4];
static int sPageBoxSet;

void portRemakePageNextBox(const float* box) {
    sPageBoxSet = box != NULL;
    if (box != NULL) {
        memcpy(sPageBox, box, sizeof(sPageBox));
    }
}

/* the last drawn page's bottom on the 2D camera and the retrace it was drawn at */
static float sPageDrawnBottom;
static u32 sPageDrawnAt;
static int sPageDrawn;

int portRemakePageBottom(float* y) {
    if (!sPageDrawn || VIGetRetraceCount() - sPageDrawnAt > 2) {
        return 0;
    }
    *y = sPageDrawnBottom;
    return 1;
}

int portRemakePageDisp(float x, float y) {
    Mtx m;
    int i;
    /* the game's page (570 x 320, 18 over y), or the box set for this one */
    const int boxed = sPageBoxSet;
    const f32 px0 = boxed ? sPageBox[0] : -285.0f, py0 = boxed ? sPageBox[1] : -160.0f;
    const f32 px1 = boxed ? sPageBox[2] : 285.0f, py1 = boxed ? sPageBox[3] : 160.0f;
    sPageBoxSet = 0;
    if (sPageGeneration != portRemakeUiGeneration()) { /* the set turned on or off since */
        sPageGeneration = portRemakeUiGeneration();
        if (sPageState == 1) {
            GXInvalidateTexAll(); /* (the page's bytes change under the same texture object) */
        }
        sPageState = 0;
    }
    if (sPageState == 0) {
        unsigned char* rgba = (unsigned char*)malloc((size_t)PAGE_W * PAGE_H * 4);
        sPageState = -1;
        if (rgba != NULL && portRemakeUiOwn("page", PAGE_W, PAGE_H, rgba)) {
            toRgba8(rgba, PAGE_W, PAGE_H, sPage);
            GXInitTexObj(&sPageObj, sPage, PAGE_W, PAGE_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&sPageObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sPageState = 1;
        }
        free(rgba);
    }
    if (sPageState != 1) {
        return 0;
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sPageObj, GX_TEXMAP0);
    /* (GX's own swap tables 1 and 2: red and green read into all three) */
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetNumTevStages(2);
    /* the tab's dark shade (colour 0) to its light one (colour 2) by red */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_C0, GX_CC_C2, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    /* then towards white by green (the sheet's gloss) */
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
    sPageDrawnBottom = boxed ? py0 : 18.0f + y + py0;
    sPageDrawnAt = VIGetRetraceCount();
    sPageDrawn = 1;
    PSMTXTrans(m, boxed ? 0.0f : x, boxed ? 0.0f : 18.0f + y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(px0, py1, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(px0, py0, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(px1, py0, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(px1, py1, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    /* (the stages back as the game's draws expect them) */
    for (i = 0; i < 2; i++) {
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetNumTevStages(1);
    return 1;
}

/* The boxes on the pages (winKirinukiGX, src/window/win_root.c) from the remake set's (remake_ui.h kUiBox): each of
 * the game's pieces keeps its shape (its alpha, the rounded corners and the Badges page's notch) and is filled with
 * a pale shade of the page it is on, lit by the remake's inset panel: its inner shadow from the box's top left
 * ("box", 64 x 64 over BOX_FIELD units) and its dots ("boxdots", 32 x 32, one repeat every BOX_DOTS units) */
#define BOX_FIELD_PX 64
#define BOX_DOTS_PX 32
#define BOX_FIELD 24.0f
#define BOX_DOTS 12.0f
/* the shade's share of the paper it is moved towards, and the lightest the box may be (the game's text on it is
 * dark: a dark Wardrobe theme's box is moved further) */
#define BOX_PAPER 0.45f
#define BOX_LIGHT 222.0f
/* a page drawn within this many retraces counts as the one the box is on */
#define BOX_PAGE_AGE 30u
static u8 sBoxField[BOX_FIELD_PX * BOX_FIELD_PX * 4] __attribute__((aligned(32)));
static u8 sBoxDots[BOX_DOTS_PX * BOX_DOTS_PX * 4] __attribute__((aligned(32)));
static GXTexObj sBoxFieldObj, sBoxDotsObj;
static int sBoxState; /* 0 not looked for yet, 1 ready, -1 none (the game's boxes) */
static int sBoxGeneration = -1;
static GXColor sPageShade;
static GXColor sPageDark; /* the page's colour (its dark shade, TEV colour 0) */
static u32 sPageShadeAt;
static int sPageShadeSet;
static f32 sBoxX, sBoxY;

void portRemakePageShade(int reg, unsigned rgb) {
    if (reg == 0) {
        sPageDark = (GXColor){(u8)(rgb >> 16), (u8)(rgb >> 8), (u8)rgb, 0xFF};
    }
    if (reg == 2) {
        sPageShade = (GXColor){(u8)(rgb >> 16), (u8)(rgb >> 8), (u8)rgb, 0xFF};
        sPageShadeAt = VIGetRetraceCount();
        sPageShadeSet = 1;
    }
}

static int boxReady(void) {
    if (sBoxGeneration != portRemakeUiGeneration()) {
        sBoxGeneration = portRemakeUiGeneration();
        if (sBoxState == 1) {
            GXInvalidateTexAll();
        }
        sBoxState = 0;
    }
    if (sBoxState == 0) {
        unsigned char* rgba = (unsigned char*)malloc((size_t)BOX_FIELD_PX * BOX_FIELD_PX * 4);
        sBoxState = -1;
        if (rgba != NULL && portRemakeUiOwn("box", BOX_FIELD_PX, BOX_FIELD_PX, rgba)) {
            toRgba8(rgba, BOX_FIELD_PX, BOX_FIELD_PX, sBoxField);
            if (portRemakeUiOwn("boxdots", BOX_DOTS_PX, BOX_DOTS_PX, rgba)) {
                toRgba8(rgba, BOX_DOTS_PX, BOX_DOTS_PX, sBoxDots);
                GXInitTexObj(&sBoxFieldObj, sBoxField, BOX_FIELD_PX, BOX_FIELD_PX, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
                             GX_FALSE);
                GXInitTexObjLOD(&sBoxFieldObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                GXInitTexObj(&sBoxDotsObj, sBoxDots, BOX_DOTS_PX, BOX_DOTS_PX, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT,
                             GX_FALSE);
                GXInitTexObjLOD(&sBoxDotsObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                sBoxState = 1;
            }
        }
        free(rgba);
    }
    return sBoxState == 1;
}

int portRemakeBoxBegin(float x, float y) {
    f32 l, t;
    GXColor tint;
    int i;
    if (!sPageShadeSet || VIGetRetraceCount() - sPageShadeAt > BOX_PAGE_AGE || !boxReady()) {
        return 0;
    }
    /* the page's light shade moved towards the paper, further when it is dark */
    l = 0.299f * sPageShade.r + 0.587f * sPageShade.g + 0.114f * sPageShade.b;
    t = l < BOX_LIGHT ? (BOX_LIGHT - l) / (250.0f - l) : 0.0f;
    if (t < BOX_PAPER) {
        t = BOX_PAPER;
    }
    if (t > 1.0f) {
        t = 1.0f;
    }
    tint.r = (u8)(sPageShade.r + (0xFA - sPageShade.r) * t);
    tint.g = (u8)(sPageShade.g + (0xF8 - sPageShade.g) * t);
    tint.b = (u8)(sPageShade.b + (0xF0 - sPageShade.b) * t);
    tint.a = 0xFF;
    sBoxX = x;
    sBoxY = y;
    GXSetNumChans(0);
    GXSetNumTexGens(3);
    for (i = 0; i < 3; i++) {
        GXSetTexCoordGen2((GXTexCoordID)(GX_TEXCOORD0 + i), GX_TG_MTX2x4, (GXTexGenSrc)(GX_TG_TEX0 + i), GX_IDENTITY,
                          GX_FALSE, GX_PTIDENTITY);
    }
    GXLoadTexObj(&sBoxFieldObj, GX_TEXMAP1);
    GXLoadTexObj(&sBoxDotsObj, GX_TEXMAP2);
    GXSetTevKColor(GX_KCOLOR0, tint);
    GXSetNumTevStages(3);
    /* the shade, through the game's piece's shape */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_KONST);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    /* times the inner shadow */
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    /* times the dots (128 the cloth's own light: doubled) */
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_CPREV, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    for (i = 0; i < 3; i++) {
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX1, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX2, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX1, GX_TEX_ST, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX2, GX_TEX_ST, GX_F32, 0);
    return 1;
}

static void boxVertex(f32 x, f32 y, f32 s, f32 t) {
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(s, t);
    GXTexCoord2f32((x - sBoxX) / BOX_FIELD, (sBoxY - y) / BOX_FIELD);
    GXTexCoord2f32(x / BOX_DOTS, -y / BOX_DOTS);
}

void portRemakeBoxQuad(const void* tex, float x, float y, float w, float h) {
    GXTexObj* obj = (GXTexObj*)tex;
    /* the game's piece repeats at its own size, as the game draws it */
    const f32 s = (w < 0.0f ? -w : w) / (f32)GXGetTexObjWidth(obj);
    const f32 t = (h < 0.0f ? -h : h) / (f32)GXGetTexObjHeight(obj);
    GXLoadTexObj(obj, GX_TEXMAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    boxVertex(x, y, 0.0f, 0.0f);
    boxVertex(x, y - h, 0.0f, t);
    boxVertex(x + w, y - h, s, t);
    boxVertex(x + w, y, s, 0.0f);
}

void portRemakeBoxEnd(void) {
    /* GX as winKirinukiGX had it */
    GXSetNumTevStages(1);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, GX_FALSE, GX_PTIDENTITY);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
}

/* The panel behind a moves list (winWazaGX, src/window/win_root.c) from the remake set's (remake_ui.h kUiWaza:
 * "waza", 336 x 376; red black to the band at 128, green the band to white) in the page's own colour, drawn as nine
 * parts: the game's 32-high header and 16-high foot get the remake's bands, the sides WAZA_SIDE units of its rim and
 * cut corners, and its shadow falls WAZA_SHADOW units below */
#define WAZA_W 336
#define WAZA_H 376
#define WAZA_TSIDE 12
#define WAZA_THEAD 30
#define WAZA_TFOOT 346
#define WAZA_TEND 366
#define WAZA_SIDE 10.0f
#define WAZA_HEAD 32.0f
#define WAZA_FOOT 16.0f
#define WAZA_SHADOW 10.0f
static u8 sWaza[WAZA_W * WAZA_H * 4] __attribute__((aligned(32)));
static GXTexObj sWazaObj;
static int sWazaState; /* 0 not looked for yet, 1 ready, -1 none (the game's panel) */
static int sWazaGeneration = -1;

static int wazaReady(void) {
    if (sWazaGeneration != portRemakeUiGeneration()) {
        sWazaGeneration = portRemakeUiGeneration();
        if (sWazaState == 1) {
            GXInvalidateTexAll();
        }
        sWazaState = 0;
    }
    if (sWazaState == 0) {
        unsigned char* rgba = (unsigned char*)malloc((size_t)WAZA_W * WAZA_H * 4);
        sWazaState = -1;
        if (rgba != NULL && portRemakeUiOwn("waza", WAZA_W, WAZA_H, rgba)) {
            toRgba8(rgba, WAZA_W, WAZA_H, sWaza);
            GXInitTexObj(&sWazaObj, sWaza, WAZA_W, WAZA_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&sWazaObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sWazaState = 1;
        }
        free(rgba);
    }
    return sWazaState == 1;
}

int portRemakeWazaDisp(float x, float y, float w, float h) {
    const f32 px[4] = {x, x + WAZA_SIDE, x + w - WAZA_SIDE, x + w};
    const f32 py[5] = {y, y - WAZA_HEAD, y - (h - WAZA_FOOT), y - h, y - h - WAZA_SHADOW};
    const f32 ts[4] = {0.0f, (f32)WAZA_TSIDE / WAZA_W, (f32)(WAZA_W - WAZA_TSIDE) / WAZA_W, 1.0f};
    const f32 tt[5] = {0.0f, (f32)WAZA_THEAD / WAZA_H, (f32)WAZA_TFOOT / WAZA_H, (f32)WAZA_TEND / WAZA_H, 1.0f};
    int i, j;
    if (!sPageShadeSet || VIGetRetraceCount() - sPageShadeAt > BOX_PAGE_AGE || w < 2.0f * WAZA_SIDE ||
        h < WAZA_HEAD + WAZA_FOOT || !wazaReady()) {
        return 0;
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sWazaObj, GX_TEXMAP0);
    GXSetTevKColor(GX_KCOLOR0, sPageDark);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetNumTevStages(2);
    /* the page's colour times red, doubled (128 the band) */
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_KONST, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_TEXA);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
    /* then towards white by green */
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColorIn(GX_TEVSTAGE1, GX_CC_CPREV, GX_CC_ONE, GX_CC_TEXC, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    GXSetTevColorOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevSwapMode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP2);
    GXLoadPosMtxImm(camGetPtr(CAMERA_2D)->view, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3 * 4);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 3; i++) {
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
    /* (the stages back as the game's draws expect them) */
    for (i = 0; i < 2; i++) {
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }
    GXSetNumTevStages(1);
    return 1;
}

/* The sort window (winSortGX, src/window/win_root.c) from the remake set's (remake_ui.h kUiSort: "sort", 276 x 308,
 * the remake's own colours), drawn as nine parts: SORT_TOP units of its top, its SORT_FOOT-high foot band, its
 * SORT_CORNER-wide rounded side, its shadow SORT_SHADOW units right of it and under it */
#define SORT_W 276
#define SORT_H 308
#define SORT_TCORNER 236
#define SORT_TRIGHT 256
#define SORT_TTOP 20
#define SORT_TFOOT 254
#define SORT_TEND 286
#define SORT_CORNER 12.0f
#define SORT_TOP 12.0f
#define SORT_FOOT 18.0f
#define SORT_SHADOW 10.0f
static u8 sSort[SORT_W * SORT_H * 4] __attribute__((aligned(32)));
static GXTexObj sSortObj;
static int sSortState; /* 0 not looked for yet, 1 ready, -1 none (the game's window) */
static int sSortGeneration = -1;

static int sortReady(void) {
    if (sSortGeneration != portRemakeUiGeneration()) {
        sSortGeneration = portRemakeUiGeneration();
        if (sSortState == 1) {
            GXInvalidateTexAll();
        }
        sSortState = 0;
    }
    if (sSortState == 0) {
        unsigned char* rgba = (unsigned char*)malloc((size_t)SORT_W * SORT_H * 4);
        sSortState = -1;
        if (rgba != NULL && portRemakeUiOwn("sort", SORT_W, SORT_H, rgba)) {
            toRgba8(rgba, SORT_W, SORT_H, sSort);
            GXInitTexObj(&sSortObj, sSort, SORT_W, SORT_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&sSortObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            sSortState = 1;
        }
        free(rgba);
    }
    return sSortState == 1;
}

int portRemakeSortDisp(float x, float y, float w, float h) {
    const f32 px[4] = {x, x + w - SORT_CORNER, x + w, x + w + SORT_SHADOW};
    const f32 py[5] = {y, y - SORT_TOP, y - (h - SORT_FOOT), y - h, y - h - SORT_SHADOW};
    const f32 ts[4] = {0.0f, (f32)SORT_TCORNER / SORT_W, (f32)SORT_TRIGHT / SORT_W, 1.0f};
    const f32 tt[5] = {0.0f, (f32)SORT_TTOP / SORT_H, (f32)SORT_TFOOT / SORT_H, (f32)SORT_TEND / SORT_H, 1.0f};
    int i, j;
    if (w < 2.0f * SORT_CORNER || h < SORT_TOP + SORT_FOOT || !sortReady()) {
        return 0;
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sSortObj, GX_TEXMAP0);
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
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3 * 4);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 3; i++) {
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
    return 1;
}

/* The help box's name plate (winNameGX type 1, src/window/win_root.c: the Journal's names) from the remake set's
 * (remake_ui.h kUiNamePlate: "nameplate", 480 x 64, the remake's pill filling it, drawn with its round ends kept;
 * "nametext", the colour the remake writes the name in) */
#define NAME_W 480
#define NAME_H 64
static u8 sName[NAME_W * NAME_H * 4] __attribute__((aligned(32)));
static GXTexObj sNameObj;
static GXColor sNameText;
static int sNameState; /* 0 not looked for yet, 1 ready, -1 none (the game's plate) */
static int sNameGeneration = -1;
static int sNameDrawn; /* the last plate drawn was the remake's (its name goes in sNameText) */

static int nameReady(void) {
    if (sNameGeneration != portRemakeUiGeneration()) {
        sNameGeneration = portRemakeUiGeneration();
        if (sNameState == 1) {
            GXInvalidateTexAll();
        }
        sNameState = 0;
    }
    if (sNameState == 0) {
        unsigned char* rgba = (unsigned char*)malloc((size_t)NAME_W * NAME_H * 4);
        sNameState = -1;
        if (rgba != NULL && portRemakeUiOwn("nametext", 4, 4, rgba)) {
            sNameText = (GXColor){rgba[0], rgba[1], rgba[2], 0xFF};
            if (portRemakeUiOwn("nameplate", NAME_W, NAME_H, rgba)) {
                toRgba8(rgba, NAME_W, NAME_H, sName);
                GXInitTexObj(&sNameObj, sName, NAME_W, NAME_H, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
                GXInitTexObjLOD(&sNameObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
                sNameState = 1;
            }
        }
        free(rgba);
    }
    return sNameState == 1;
}

int portRemakeNameDisp(float x, float y, float w, float h) {
    const f32 cap = 0.5f * h;
    const f32 px[4] = {x, x + cap, x + w - cap, x + w};
    const f32 ts[4] = {0.0f, (f32)NAME_H * 0.5f / NAME_W, 1.0f - (f32)NAME_H * 0.5f / NAME_W, 1.0f};
    int i;
    sNameDrawn = 0;
    if (w < h || h <= 0.0f || !nameReady()) {
        return 0;
    }
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&sNameObj, GX_TEXMAP0);
    GXSetNumTevStages(1);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3);
    for (i = 0; i < 3; i++) {
        GXPosition3f32(px[i], y, 0.0f);
        GXTexCoord2f32(ts[i], 0.0f);
        GXPosition3f32(px[i], y - h, 0.0f);
        GXTexCoord2f32(ts[i], 1.0f);
        GXPosition3f32(px[i + 1], y - h, 0.0f);
        GXTexCoord2f32(ts[i + 1], 1.0f);
        GXPosition3f32(px[i + 1], y, 0.0f);
        GXTexCoord2f32(ts[i + 1], 0.0f);
    }
    sNameDrawn = 1;
    return 1;
}

int portRemakeNameText(unsigned* rgb) {
    if (!sNameDrawn) {
        return 0;
    }
    *rgb = ((unsigned)sNameText.r << 16) | ((unsigned)sNameText.g << 8) | (unsigned)sNameText.b;
    return 1;
}

/* The Pianta Parlor's windows (evt_yuuranking.c: a game's result, its top five) from the remake set's (remake_ui.h
 * kUiOwn: "parlor_result", the remake's result window, and "parlor_rank", its ranking window, each cut round its sheet),
 * drawn whole: the sheet's body (below its title tab) on the game's window, the tab standing out above it. The
 * numbers are the remake's, in the cut's pixels: its size, where the body starts, the tab's middle. */
typedef struct {
    const char* name;
    int w, h;              /* asked of the set (half the remake's, whole 4 x 4 blocks) */
    f32 cutH, bodyTop, tab; /* the cut's height, its body's top, its tab's middle (the remake's pixels) */
    u8* tex;               /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none (the game's window) */
    int generation;
    f32 hue; /* not 0: the picture's hue turned to this (degrees), its shading kept (a card in another colour) */
} ParlorWindow;
static ParlorWindow sParlor[256] = { /* (0-144 here in order; 160-199 battle 2D; 200-219 the Mario page: designated [n] = {...}) */
    {"parlor_result", 660, 368, 735.0f, 45.0f, 48.0f, NULL, NULL, {0}, 0, -1},
    {"parlor_rank", 752, 448, 892.0f, 52.0f, 48.0f, NULL, NULL, {0}, 0, -1},
    /* the Glitz Pit's ranking board (remake_ui.h kUiOwn "arena_rank": the remake's arena window, one panel): all
     * of it is the window */
    {"arena_rank", 512, 364, 725.0f, 0.0f, 41.5f, NULL, NULL, {0}, 0, -1},
    /* the Glitz Pit's condition banner ("arena_rule": the remake's arena window round its blue panel), nine parts */
    {"arena_rule", 316, 136, 270.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the action command gauge (4 its frame round its back, 5-8 the fills by band, 9 the red fill, 10 a band's
     * mark) */
    {"ac_gauge", 300, 76, 152.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meter0", 276, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meter1", 276, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meter2", 276, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meter3", 276, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meter_red", 276, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"ac_meterbar", 4, 44, 86.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the battle's target name plates (11 an enemy's, 12 one of Mario's side: the remake's torn strips, cut
     * 560 x 60), drawn in three parts: ends kept, middle stretched */
    {"target_name", 280, 32, 60.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"target_name_party", 280, 32, 60.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the strip behind the Star Points won (battle_seq_end.c _GetExpIcon_Disp: the remake's results strip, cut
     * 660 x 65) */
    {"sp_strip", 332, 32, 65.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the Star Power moves' pieces (remake_ui_table.inc sp2_*, sp4_*, sp5_star, sp8_*): 14 Earth Tremor's bar frame
     * (cut 1398 x 100), 15 its back, 16 its white fill (1340 x 80), 17 Power Lift's gauge back, 18 and 19 its attack
     * and defense fills (240 x 120), 20 and 21 its arrows (160 x 130), 22 Art Attack's star (82 x 82), 23
     * Supernova's cursor (104 x 104), 24 its line (8 x 8: the line's cross section) */
    {"sp2_frame", 700, 52, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp2_back", 672, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp2_fill", 672, 40, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp4_back", 120, 60, 120.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp4_atk", 120, 60, 120.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp4_def", 120, 60, 120.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp4_arrow_atk", 80, 68, 130.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp4_arrow_def", 80, 68, 130.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp5_star", 44, 44, 82.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp8_star", 52, 52, 104.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp8_line", 8, 8, 8.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 25-39 Sweet Treat's target stickers sp1_01-15 (180 x 180) */
    {"sp1_01", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_02", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_03", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_04", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_05", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_06", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_07", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_08", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_09", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_10", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_11", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_12", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_13", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_14", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp1_15", 92, 92, 180.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 40 the bingo reels' panel (slot_base, cut 359 x 400) */
    {"slot_base", 180, 200, 400.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 41 the BINGO's glow round a big reel (slot_glow, cut 398 x 440), 42 a small card's (minislot_glow, 136 x 136) */
    {"slot_glow", 200, 220, 440.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"minislot_glow", 68, 68, 136.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 43 the results' Star Points balloon (sp_balloon, cut 261 x 152), 44 the boss bonus's frame (coin_frame,
     * 456 x 235) */
    {"sp_balloon", 132, 76, 152.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"coin_frame", 228, 120, 235.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 45-49 Showstopper's rows of 3-7 button holes (sp7_row3-7: cut 356, 465, 574, 683, 792 x 138, holes 109
     * apart), 50 Clock Out's button base (sp3_key, 120 x 120) */
    {"sp7_row3", 180, 72, 138.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp7_row4", 232, 72, 138.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp7_row5", 288, 72, 138.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp7_row6", 344, 72, 138.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp7_row7", 396, 72, 138.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_key", 60, 60, 120.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 51-54 own words (remake_ui_words.inc, made at twice their piece): BOSS BONUS (160 x 32), Clock Out's Party,
     * Enemy, Audience (96 x 24) */
    {"boss_bonus", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 55-74 the own words in the other languages (remake_ui_words.inc <key>_<lang>), four per language in 51-54's
     * order: French, German, Italian, Spanish, Japanese */
    {"boss_bonus_fr", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party_fr", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy_fr", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience_fr", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_de", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party_de", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy_de", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience_de", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_it", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party_it", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy_it", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience_it", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_es", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party_es", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy_es", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience_es", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_ja", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_party_ja", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_enemy_ja", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sp3_audience_ja", 192, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 75-80 the boss bonus title's shadow (boss_bonus_sdw, then French, German, Italian, Spanish, Japanese) */
    {"boss_bonus_sdw", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_sdw_fr", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_sdw_de", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_sdw_it", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_sdw_es", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"boss_bonus_sdw_ja", 320, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 81 the heart block's price balloon (heal_block: the remake's balloon picture, 160 x 100), 82 its digits
     * (heal_price: 0-9 in ten even cells, made 320 x 48) */
    {"heal_block", 160, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"heal_price", 320, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the shops (evt_shop.c): 83 the shelf price plate (shop_price: Unit_Price's plate, 200 x 80), 84 its coin
     * (shop_coin: cut 42 x 46 out of its coin picture), 85 the item name banner (shop_name: Shop_Normal's name banner, 920 x
     * 170, made half), 86 the points plate (shop_point: Info_Shop's plate, 500 x 140, made half), 87 the digits
     * (shop_digits: 0-9 in ten even cells), 88-93 the points plate's title (shop_pts: English, French, German,
     * Italian, Spanish, Japanese) */
    {"shop_price", 200, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_coin", 44, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_name", 460, 84, 84.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_point", 252, 72, 72.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_digits", 320, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts_fr", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts_de", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts_it", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts_es", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"shop_pts_ja", 200, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the Pianta token counter (evt_yuugijou.c): 94 its plate (token_base: Info_Token's plate, 400 x 200, made
     * half), 95 its token (token_icon: the token picture, 96 x 96) */
    {"token_base", 200, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"token_icon", 96, 96, 96.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the status bar in the remake's layout (portRemakeHudDisp; remake_ui_table.inc hud_*): 96-105 the plates and
     * their shadows (HP, FP, Star Power, Star Points, coins; cut to 4 x 4 blocks), 106 the band behind the row,
     * 107-114 the eight crystal stars' orbs, 115 an empty orb, 116 the filling orb's ring, 117 its disc */
    {"hud_hp", 372, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_hp_sdw", 372, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_fp", 372, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_fp_sdw", 372, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_spskill", 516, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_spskill_sdw", 516, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_sp", 220, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_sp_sdw", 220, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_coin", 300, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_coin_sdw", 300, 128, 128.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_band", 8, 136, 136.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb1", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb2", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb3", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb4", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb5", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb6", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb7", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb8", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_orb9", 48, 48, 52.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_ring", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"hud_ringbg", 96, 96, 96.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the choice in the remake's layout (portRemakeChoiceDisp; remake_ui_table.inc sel_*): 118-132 the windows
     * (S2-S6, M2-M6, L2-L6), 133 the button, 134 its chosen face, 135 the finger */
    {"sel_wS2", 472, 260, 260.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wS3", 472, 360, 360.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wS4", 472, 460, 460.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wS5", 472, 560, 560.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wS6", 472, 660, 660.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wM2", 640, 260, 260.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wM3", 640, 360, 360.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wM4", 640, 460, 460.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wM5", 640, 560, 560.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wM6", 640, 660, 660.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wL2", 800, 260, 260.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wL3", 800, 360, 360.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wL4", 800, 460, 460.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wL5", 800, 560, 560.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_wL6", 800, 660, 660.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_btn", 448, 108, 108.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_btn_on", 448, 108, 108.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"sel_finger", 108, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* the Start menu's tabs in the remake's layout (portRemakeTabsDisp; remake_ui_table.inc tab_*): 136-140 the
     * five cards (Mario, Party, Gear, Badges, Journal), 141 the gear card (Paper Cut's Settings), 142 the L / R key,
     * 143 and 144 the first card in Paper Cut's own tabs' colours (teal: Modes', the Wardrobe's tab's until 0.6.0,
     * kind 6, a word alone on it, win_root.c winRemakeTabWord; Multiplayer's orange) */
    {"tab_1", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_2", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_3", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_4", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_5", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_6", 128, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_key", 148, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    {"tab_1", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1, 174.0f},
    {"tab_1", 308, 168, 168.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1, 27.0f},
    /* 200-219 the Mario page in the remake's layout (portRemakeMenuPicture; remake_ui_table.inc mar_*) */
    [200] = {"mar_sheet", 1776, 928, 928.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [201] = {"mar_spwin", 688, 752, 752.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [202] = {"mar_hp", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [203] = {"mar_fp", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [204] = {"mar_bp", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [205] = {"mar_sp_pt", 48, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [206] = {"mar_coin", 48, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [207] = {"mar_piece", 48, 48, 48.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [208] = {"mar_shine", 92, 92, 92.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [209] = {"mar_rank", 48, 64, 64.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [210] = {"mar_spicon", 68, 68, 68.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [211] = {"mar_orb1", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [212] = {"mar_orb2", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [213] = {"mar_orb3", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [214] = {"mar_orb4", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [215] = {"mar_orb5", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [216] = {"mar_orb6", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [217] = {"mar_orb7", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [218] = {"mar_orb8", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [219] = {"mar_orb0", 36, 36, 36.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 220-226 the Party page (remake_ui_table.inc party_*) */
    [220] = {"party_sheet", 1776, 928, 928.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [221] = {"party_bg", 1368, 320, 320.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [222] = {"party_spot", 300, 400, 400.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [223] = {"party_hp", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [224] = {"party_rank", 100, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [225] = {"party_change", 500, 160, 160.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [226] = {"party_arrow", 88, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 227-240 the Gear page (MainMenu_Item, Btn_Select_Item; remake_ui_table.inc gear_*): its sheet, the list's
     * panels (Items, Important Things), the categories' column, the chosen category's card and its nob, the lock over
     * the mail's place, the foot bars (Items, Important Things), a row's button (plain, chosen, plain greyed, chosen
     * greyed), the panels' top shadow */
    [227] = {"gear_sheet", 1776, 928, 928.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [228] = {"gear_bg", 1268, 688, 688.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [229] = {"gear_bg_key", 1268, 720, 720.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [230] = {"gear_common", 260, 408, 408.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [231] = {"gear_select", 260, 148, 148.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [232] = {"gear_nob", 64, 112, 112.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [233] = {"gear_lock", 224, 112, 112.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [234] = {"gear_key", 1272, 124, 124.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [235] = {"gear_key_key", 1272, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [236] = {"gear_btn", 448, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [237] = {"gear_btn_on", 448, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [238] = {"gear_btn_off", 448, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [239] = {"gear_btn_on_off", 448, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [240] = {"menu_sdw", 8, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    /* 241-251 the Badges page (MainMenu_Badge, Btn_Select_Badge, Badge_BP_On/_Off; badge_*): its sheet, the list's
     * panel, its foot bar, a row's button (plain, worn, greyed; chosen, chosen worn, chosen greyed), a BP pip lit and
     * spent */
    [241] = {"badge_sheet", 1776, 928, 928.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [242] = {"badge_bg", 1080, 688, 688.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [243] = {"badge_key", 1080, 100, 100.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [244] = {"badge_btn", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [245] = {"badge_btn_eq", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [246] = {"badge_btn_off", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [247] = {"badge_btn_on", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [248] = {"badge_btn_on_eq", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [249] = {"badge_btn_on_off", 968, 88, 88.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [250] = {"badge_bp_on", 80, 80, 80.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
    [251] = {"badge_bp_off", 40, 40, 40.0f, 0.0f, 0.0f, NULL, NULL, {0}, 0, -1},
};

/* rgba's hue turned to hue degrees, each pixel's saturation and value kept */
static void rehue(unsigned char* rgba, int n, f32 hue) {
    int i;
    const f32 h6 = fmodf(hue, 360.0f) / 60.0f;
    const int sector = (int)h6;
    const f32 frac = h6 - (f32)sector;
    for (i = 0; i < n; i++) {
        unsigned char* p = rgba + 4 * i;
        const f32 r = p[0] / 255.0f, g = p[1] / 255.0f, b = p[2] / 255.0f;
        const f32 v = r > g ? (r > b ? r : b) : (g > b ? g : b);
        const f32 lo = r < g ? (r < b ? r : b) : (g < b ? g : b);
        const f32 s = v > 0.0f ? (v - lo) / v : 0.0f;
        const f32 pp = v * (1.0f - s), q = v * (1.0f - s * frac), t = v * (1.0f - s * (1.0f - frac));
        f32 o[3];
        switch (sector) {
            case 0: o[0] = v; o[1] = t; o[2] = pp; break;
            case 1: o[0] = q; o[1] = v; o[2] = pp; break;
            case 2: o[0] = pp; o[1] = v; o[2] = t; break;
            case 3: o[0] = pp; o[1] = q; o[2] = v; break;
            case 4: o[0] = t; o[1] = pp; o[2] = v; break;
            default: o[0] = v; o[1] = pp; o[2] = q; break;
        }
        p[0] = (unsigned char)(o[0] * 255.0f + 0.5f);
        p[1] = (unsigned char)(o[1] * 255.0f + 0.5f);
        p[2] = (unsigned char)(o[2] * 255.0f + 0.5f);
    }
}

static int parlorReady(ParlorWindow* pw) {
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
            if (pw->hue != 0.0f) {
                rehue(rgba, pw->w * pw->h, pw->hue);
            }
            toRgba8(rgba, pw->w, pw->h, pw->tex);
            GXInitTexObj(&pw->obj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pw->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pw->state = 1;
        }
        free(rgba);
    }
    return pw->state == 1;
}

static void sheetState(ParlorWindow* pw) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
    GXLoadTexObj(&pw->obj, GX_TEXMAP0);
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
}

static int sheetDisp(ParlorWindow* pw, float x, float y, float w, float h, float* tabY) {
    f32 body, top, bottom;
    if (w <= 0.0f || h <= 0.0f || !parlorReady(pw)) {
        return 0;
    }
    /* the game's window is the sheet's body: its top at y, the cut's foot at y - h */
    body = pw->cutH - pw->bodyTop;
    top = y + h * pw->bodyTop / body;
    bottom = y - h;
    if (tabY != NULL) {
        *tabY = y + h * (pw->bodyTop - pw->tab) / body;
    }
    sheetState(pw);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x, top, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x, bottom, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x + w, bottom, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x + w, top, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    return 1;
}

int portRemakeParlorWindowDisp(int ranking, float x, float y, float w, float h, float* tabY) {
    return sheetDisp(&sParlor[ranking ? 1 : 0], x, y, w, h, tabY);
}

int portRemakeArenaRankDisp(float x, float y, float w, float h, float* tabY) {
    return sheetDisp(&sParlor[2], x, y, w, h, tabY);
}

/* the banner's corner: ARENA_CORNER of the picture's pixels (its rim and rounding), drawn ARENA_CORNER_U units */
#define ARENA_CORNER 24.0f
#define ARENA_CORNER_U 10.0f
int portRemakeArenaRuleDisp(float x, float y, float w, float h) {
    ParlorWindow* pw = &sParlor[3];
    const f32 c = ARENA_CORNER_U < w / 2.0f && ARENA_CORNER_U < h / 2.0f ? ARENA_CORNER_U
                  : (w < h ? w : h) / 2.0f;
    const f32 px[4] = {x, x + c, x + w - c, x + w};
    const f32 py[4] = {y, y - c, y - (h - c), y - h};
    const f32 ts[4] = {0.0f, ARENA_CORNER / 630.0f, 1.0f - ARENA_CORNER / 630.0f, 1.0f};
    const f32 tt[4] = {0.0f, ARENA_CORNER / 270.0f, 1.0f - ARENA_CORNER / 270.0f, 1.0f};
    int i, j;
    if (w <= 0.0f || h <= 0.0f || !parlorReady(pw)) {
        return 0;
    }
    sheetState(pw);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3 * 3);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 3; i++) {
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
    return 1;
}

/* one quad of a sheet: (x0, y0) its top left, (x1, y1) its bottom right, u0-u1 the part of its width */
static void sheetQuad(ParlorWindow* pw, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 u1) {
    if (x1 <= x0) {
        return;
    }
    sheetState(pw);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(u0, 0.0f);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(u0, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(u1, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(u1, 0.0f);
}

/* sheetQuad with the texture times tint (RGBA; NULL: as it is) */
static void sheetQuadTint(ParlorWindow* pw, f32 x0, f32 y0, f32 x1, f32 y1, f32 u0, f32 u1, const unsigned char* tint) {
    if (x1 <= x0) {
        return;
    }
    sheetState(pw);
    if (tint != NULL) {
        GXColor k = {tint[0], tint[1], tint[2], tint[3]};
        GXSetTevColor(GX_TEVREG0, k);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(u0, 0.0f);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(u0, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(u1, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(u1, 0.0f);
}

/* the gauge's frame (remake_ui_table.inc "ac_gauge", cut 601 x 152 of the remake's pixels): its bar's inside, which
 * goes on the game's bar */
#define AC_CUT_W 601.0f
#define AC_CUT_H 152.0f
#define AC_HOLE_X0 24.0f
#define AC_HOLE_X1 574.0f
#define AC_HOLE_Y0 38.0f
#define AC_HOLE_Y1 112.0f
int portRemakeAcGaugeDisp(int x, int y, int width, float ratio, int level, int a, int b, int c, int flags,
                          const unsigned char* tint) {
    ParlorWindow* frame = &sParlor[4];
    const f32 bx0 = (f32)(x - 289), bx1 = (f32)(x - 289 + width), by0 = (f32)(y + 50), by1 = (f32)(y + 32);
    const f32 kx = (bx1 - bx0) / (AC_HOLE_X1 - AC_HOLE_X0), ky = (by0 - by1) / (AC_HOLE_Y1 - AC_HOLE_Y0);
    const int edges[3] = {a, b, c};
    int i;
    if (width <= 0 || !parlorReady(frame)) {
        return 0;
    }
    for (i = 5; i <= 10; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    /* the frame round its navy back, its inside on the game's bar */
    sheetQuad(frame, bx0 - AC_HOLE_X0 * kx, by0 + AC_HOLE_Y0 * ky, bx1 + (AC_CUT_W - AC_HOLE_X1) * kx,
              by1 - (AC_CUT_H - AC_HOLE_Y1) * ky, 0.0f, 1.0f);
    if (ratio >= 0.0f) {
        f32 r = ratio > 1.0f ? 1.0f : ratio;
        if (flags & 3) {
            /* (a tinted fill: the remake's first band times the colour the game tints its own with; the remake's red
             * for a red one) */
            sheetQuadTint(&sParlor[(flags & 1) ? 5 : 9], bx0, by0, bx0 + (bx1 - bx0) * r, by1, 0.0f, r,
                          (flags & 1) ? tint : NULL);
        } else {
            /* the bands' fills, each up to its edge (a, b, c in hundredths), the last to the end */
            f32 from = 0.0f;
            for (i = 0; i < 4 && from < r; i++) {
                f32 to = i < 3 ? edges[i] / 100.0f : 1.0f;
                if (to > r) {
                    to = r;
                }
                if (to > from) {
                    sheetQuad(&sParlor[5 + i], bx0 + (bx1 - bx0) * from, by0, bx0 + (bx1 - bx0) * to, by1, from, to);
                    from = to;
                }
            }
        }
    }
    /* the bands' edges */
    if (level >= 2) {
        for (i = 0; i < 3; i++) {
            if (edges[i] > 0 && edges[i] < 100 && (i == 0 || edges[i] > edges[i - 1])) {
                const f32 ex = bx0 + (bx1 - bx0) * edges[i] / 100.0f;
                sheetQuad(&sParlor[10], ex - 1.5f, by0 + 2.0f, ex + 1.5f, by1 - 2.0f, 0.0f, 1.0f);
            }
        }
    }
    return 1;
}

/* a strip drawn in three parts, ends kept (each as tall as the cut's end is, scaled to h), middle stretched: the
 * battle's target name plates (11, 12) and the Star Points won's strip (13) */
static const struct {
    int sheet;
    f32 cutW, cutH, end; /* the cut's size and its ends' width, in the remake's pixels */
} sStrips[3] = {{11, 560.0f, 60.0f, 20.0f}, {12, 560.0f, 60.0f, 20.0f}, {13, 660.0f, 65.0f, 32.0f}};
static int stripDisp(int strip, float x, float y, float w, float h) {
    ParlorWindow* pw = &sParlor[sStrips[strip].sheet];
    const f32 eu = h * sStrips[strip].end / sStrips[strip].cutH;
    const f32 e = eu < w / 2.0f ? eu : w / 2.0f;
    const f32 px[4] = {x, x + e, x + w - e, x + w};
    const f32 ts[4] = {0.0f, sStrips[strip].end / sStrips[strip].cutW, 1.0f - sStrips[strip].end / sStrips[strip].cutW, 1.0f};
    int i;
    if (w <= 0.0f || h <= 0.0f || !parlorReady(pw)) {
        return 0;
    }
    sheetState(pw);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4 * 3);
    for (i = 0; i < 3; i++) {
        GXPosition3f32(px[i], y, 0.0f);
        GXTexCoord2f32(ts[i], 0.0f);
        GXPosition3f32(px[i], y - h, 0.0f);
        GXTexCoord2f32(ts[i], 1.0f);
        GXPosition3f32(px[i + 1], y - h, 0.0f);
        GXTexCoord2f32(ts[i + 1], 1.0f);
        GXPosition3f32(px[i + 1], y, 0.0f);
        GXTexCoord2f32(ts[i + 1], 0.0f);
    }
    return 1;
}

int portRemakeTargetNameDisp(int party, float x, float y, float w, float h) {
    return stripDisp(party ? 1 : 0, x, y, w, h);
}

int portRemakeStarPointsStripDisp(float x, float y, float w, float h) {
    return stripDisp(2, x, y, w, h);
}

/* the Star Power bars' frame (sp2_frame, cut 1398 x 100 of the remake's pixels): its hole, which goes on the game's
 * fill box across; down, the frame is drawn SP_K units a pixel (the remake's rim is deeper than the game's: its hole
 * on the game's 16 units would make the frame 53 tall to the game's 32), so the hole is 12 units on the box's middle.
 * Its ends (SP_END pixels each) kept, the middle stretched. */
#define SP_FRAME_W 1398.0f
#define SP_FRAME_H 100.0f
#define SP_HOLE_X0 34.0f
#define SP_HOLE_X1 1362.0f
#define SP_HOLE_Y0 34.0f
#define SP_HOLE_Y1 64.0f
#define SP_END 60.0f
#define SP_K 0.4f
int portRemakeSpBarDisp(int kind, float x0, float y0, float x1, float y1, float ratio, const unsigned char* rgba,
                        int alpha) {
    ParlorWindow* frame = &sParlor[14];
    ParlorWindow* back = &sParlor[kind == 0 ? 15 : 17];
    ParlorWindow* fill = &sParlor[kind == 0 ? 16 : kind == 1 ? 18 : 19];
    const f32 cy = 0.5f * (y0 + y1), hh = 0.5f * (SP_HOLE_Y1 - SP_HOLE_Y0) * SP_K;
    const f32 hy0 = cy + hh, hy1 = cy - hh;
    const f32 top = hy0 + SP_HOLE_Y0 * SP_K, bottom = hy1 - (SP_FRAME_H - SP_HOLE_Y1) * SP_K;
    const f32 fx0 = x0 - SP_HOLE_X0 * SP_K, fx1 = x1 + (SP_FRAME_W - SP_HOLE_X1) * SP_K;
    const f32 e = SP_END * SP_K;
    const f32 ue = SP_END / SP_FRAME_W;
    unsigned char white[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    unsigned char tint[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    if (alpha < 0) {
        alpha = 0;
    } else if (alpha > 0xFF) {
        alpha = 0xFF;
    }
    if (x1 <= x0 || !parlorReady(frame) || !parlorReady(back) || !parlorReady(fill)) {
        return 0;
    }
    white[3] = (unsigned char)alpha;
    if (rgba != NULL) {
        tint[0] = rgba[0];
        tint[1] = rgba[1];
        tint[2] = rgba[2];
        tint[3] = (unsigned char)(rgba[3] * alpha / 0xFF);
    } else {
        tint[3] = (unsigned char)alpha;
    }
    /* the back in the hole (a unit under the rim each side: no seam), the fill to ratio, the frame over both */
    sheetQuadTint(back, x0 - 1.0f, hy0 + 1.0f, x1 + 1.0f, hy1 - 1.0f, 0.0f, 1.0f, white);
    if (ratio > 0.0f) {
        const f32 r = ratio > 1.0f ? 1.0f : ratio;
        sheetQuadTint(fill, x0, hy0, x0 + (x1 - x0) * r, hy1, 0.0f, r, tint);
    }
    if (fx1 - fx0 > 2.0f * e) {
        sheetQuadTint(frame, fx0, top, fx0 + e, bottom, 0.0f, ue, white);
        sheetQuadTint(frame, fx0 + e, top, fx1 - e, bottom, ue, 1.0f - ue, white);
        sheetQuadTint(frame, fx1 - e, top, fx1, bottom, 1.0f - ue, 1.0f, white);
    } else {
        sheetQuadTint(frame, fx0, top, fx1, bottom, 0.0f, 1.0f, white);
    }
    return 1;
}

/* Power Lift's arrow (sp4_arrow_atk / sp4_arrow_def, cut 160 x 130), centred on (x, y), h tall */
int portRemakeSpArrowDisp(int defense, float x, float y, float h, int alpha) {
    ParlorWindow* pw = &sParlor[defense ? 21 : 20];
    const f32 w = h * 160.0f / 130.0f;
    unsigned char white[4] = {0xFF, 0xFF, 0xFF, 0xFF};
    if (h <= 0.0f || !parlorReady(pw)) {
        return 0;
    }
    white[3] = (unsigned char)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha);
    sheetQuadTint(pw, x - 0.5f * w, y + 0.5f * h, x + 0.5f * w, y - 0.5f * h, 0.0f, 1.0f, white);
    return 1;
}

/* the picture the next icons drawn take (portRemakeSpIconNext), -1 none */
static int sSpIcon = -1;
void portRemakeSpIconNext(int which) {
    sSpIcon = which;
}

int portRemakeSpIconTex(void* texObj) {
    ParlorWindow* pw;
    if (sSpIcon < 0 || texObj == NULL) {
        return 0;
    }
    if (sSpIcon >= PORT_REMAKE_SP_TREAT && sSpIcon < PORT_REMAKE_SP_TREAT + 15) {
        pw = &sParlor[25 + sSpIcon - PORT_REMAKE_SP_TREAT];
    } else {
        pw = &sParlor[sSpIcon == PORT_REMAKE_SP_NOVA_STAR ? 23 : 22];
    }
    if (!parlorReady(pw)) {
        return 0;
    }
    GXInitTexObj((GXTexObj*)texObj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD((GXTexObj*)texObj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    return 1;
}

/* Supernova's line (sp8_line: the remake's line's cross section, across u) from (x0, y0) to (x1, y1), width units
 * wide, grey its brightness (the game's line colour) */
int portRemakeSpLineDisp(float x0, float y0, float x1, float y1, float width, int grey) {
    ParlorWindow* pw = &sParlor[24];
    const f32 dx = x1 - x0, dy = y1 - y0;
    const f32 len = sqrtf(dx * dx + dy * dy);
    f32 nx, ny;
    if (!parlorReady(pw)) {
        return 0;
    }
    if (len <= 0.0f) {
        return 1;
    }
    nx = -dy / len * 0.5f * width;
    ny = dx / len * 0.5f * width;
    sheetState(pw);
    {
        const u8 g = (u8)(grey < 0 ? 0 : grey > 0xFF ? 0xFF : grey);
        GXColor k = {g, g, g, 0xFF};
        GXSetTevColor(GX_TEVREG0, k);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0 + nx, y0 + ny, 0.0f);
    GXTexCoord2f32(0.0f, 0.5f);
    GXPosition3f32(x1 + nx, y1 + ny, 0.0f);
    GXTexCoord2f32(0.0f, 0.5f);
    GXPosition3f32(x1 - nx, y1 - ny, 0.0f);
    GXTexCoord2f32(1.0f, 0.5f);
    GXPosition3f32(x0 - nx, y0 - ny, 0.0f);
    GXTexCoord2f32(1.0f, 0.5f);
    return 1;
}

/* A guard's and a Superguard's rating (eff_nice.c, set by battle_damage.c): while one is drawn, each CMPR letter
 * the set has a guards' copy of is drawn from that copy (remake_guard_mark.h), which the set has in the remake's
 * guard colours. The copies are kept (each letter's own texels, to tell a reused address, and its copy). */
static int sGuardNow;
void portRemakeGuardDraw(int on) {
    sGuardNow = on;
}

#define GUARD_COPIES 24
static struct {
    const void* data;
    int size;
    unsigned char* was;
    unsigned char* copy;
} sGuardCopies[GUARD_COPIES];
static int sGuardNext;

const void* portRemakeGuardTex(const void* data, int width, int height, int fmt) {
    int i, size, at = -1;
    if (!sGuardNow || data == NULL || fmt != 0xE /* GX_TF_CMPR */ || width <= 0 || height <= 0 ||
        !portRemakeUiHas(data, width, height, fmt)) {
        return data;
    }
    size = ((width + 7) & ~7) * ((height + 7) & ~7) / 2;
    for (i = 0; i < GUARD_COPIES; i++) {
        if (sGuardCopies[i].data == data && sGuardCopies[i].size == size) {
            if (memcmp(sGuardCopies[i].was, data, (size_t)size) == 0) {
                /* (the copy only where the set has it in the guards' colours: an older set, the letter) */
                return sGuardCopies[i].copy != NULL &&
                               portRemakeUiHas(sGuardCopies[i].copy, width, height, fmt)
                           ? sGuardCopies[i].copy
                           : data;
            }
            at = i; /* (the address reused by another texture: made again) */
            break;
        }
    }
    if (at < 0) {
        at = sGuardNext;
        sGuardNext = (sGuardNext + 1) % GUARD_COPIES;
    }
    free(sGuardCopies[at].was);
    free(sGuardCopies[at].copy);
    sGuardCopies[at].was = (unsigned char*)malloc((size_t)size);
    sGuardCopies[at].copy = (unsigned char*)malloc((size_t)size);
    if (sGuardCopies[at].was == NULL || sGuardCopies[at].copy == NULL) {
        free(sGuardCopies[at].was);
        free(sGuardCopies[at].copy);
        memset(&sGuardCopies[at], 0, sizeof(sGuardCopies[at]));
        return data;
    }
    memcpy(sGuardCopies[at].was, data, (size_t)size);
    memcpy(sGuardCopies[at].copy, data, (size_t)size);
    sGuardCopies[at].data = data;
    sGuardCopies[at].size = size;
    if (!portRemakeGuardMark(sGuardCopies[at].copy, size)) {
        free(sGuardCopies[at].copy); /* (no clear block: the letter as it is) */
        sGuardCopies[at].copy = NULL;
        return data;
    }
    return portRemakeUiHas(sGuardCopies[at].copy, width, height, fmt) ? sGuardCopies[at].copy : data;
}

/* the bingo reels' panel (slot_base) behind a big reel: centred on the reel's matrix (as the game draws the reel's
 * card, btlDispTexPlane2), w x h */
int portRemakeSlotBaseDisp(const void* mtx, float w, float h, int alpha) {
    ParlorWindow* pw = &sParlor[40];
    Mtx v;
    if (mtx == NULL || w <= 0.0f || h <= 0.0f || !parlorReady(pw)) {
        return 0;
    }
    sheetState(pw);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, *(Mtx*)mtx, v);
    GXLoadPosMtxImm(v, 0);
    {
        GXColor k = {0xFF, 0xFF, 0xFF, (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha)};
        GXSetTevColor(GX_TEVREG0, k);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f * w, 0.5f * h, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-0.5f * w, -0.5f * h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f * w, -0.5f * h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f * w, 0.5f * h, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    return 1;
}

/* Each remake 2D piece added after the bingo panel can be turned back to the GameCube's look alone, for comparing:
 * the environment variable set (to anything but "0") keeps the game's own drawing */
static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* a glow (41, 42) added on: the picture times alpha, added to what is under it */
static void glowState(ParlorWindow* pw, int alpha) {
    GXColor k = {0xFF, 0xFF, 0xFF, (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha)};
    sheetState(pw);
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}

static void centredQuad(float w, float h) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-0.5f * w, 0.5f * h, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-0.5f * w, -0.5f * h, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(0.5f * w, -0.5f * h, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(0.5f * w, 0.5f * h, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* the BINGO's glow round a big reel (slot_glow), centred on the reel's matrix like the panel; TTYD_REMAKE_GC_SLOTGLOW
 * keeps the game's bare reels */
int portRemakeSlotGlowDisp(const void* mtx, float w, float h, int alpha) {
    ParlorWindow* pw = &sParlor[41];
    Mtx v;
    if (mtx == NULL || w <= 0.0f || h <= 0.0f || alpha <= 0 || gcLook("TTYD_REMAKE_GC_SLOTGLOW") ||
        !parlorReady(pw)) {
        return 0;
    }
    glowState(pw, alpha);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, *(Mtx*)mtx, v);
    GXLoadPosMtxImm(v, 0);
    centredQuad(w, h);
    return 1;
}

/* a small card's glow (minislot_glow) centred on (x, y) of the 2D camera, size units square; the same switch */
int portRemakeMiniSlotGlowDisp(float x, float y, float size, int alpha) {
    ParlorWindow* pw = &sParlor[42];
    Mtx t, v;
    if (size <= 0.0f || alpha <= 0 || gcLook("TTYD_REMAKE_GC_SLOTGLOW") || !parlorReady(pw)) {
        return 0;
    }
    glowState(pw, alpha);
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, t, v);
    GXLoadPosMtxImm(v, 0);
    centredQuad(size, size);
    return 1;
}

/* the battle results' frames the GameCube has none of (battle_seq_end.c): 0 the Star Points balloon, 1 the boss
 * bonus's frame, centred on (x, y) of the 2D camera, w x h, times alpha; TTYD_REMAKE_GC_RESULTS keeps the game's
 * screen (neither drawn) */
int portRemakeResultFrameDisp(int which, float x, float y, float w, float h, int alpha) {
    ParlorWindow* pw = &sParlor[which ? 44 : 43];
    Mtx t, v;
    if (w <= 0.0f || h <= 0.0f || alpha <= 0 || gcLook("TTYD_REMAKE_GC_RESULTS") || !parlorReady(pw)) {
        return 0;
    }
    sheetState(pw);
    {
        GXColor k = {0xFF, 0xFF, 0xFF, (u8)(alpha > 0xFF ? 0xFF : alpha)};
        GXSetTevColor(GX_TEVREG0, k);
        GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
        GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
        GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
        GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    }
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, t, v);
    GXLoadPosMtxImm(v, 0);
    centredQuad(w, h);
    return 1;
}

/* a sheet centred on (x, y) of the 2D camera, w x h, times alpha */
static void centredSheet(ParlorWindow* pw, float x, float y, float w, float h, int alpha) {
    Mtx t, v;
    GXColor k = {0xFF, 0xFF, 0xFF, (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha)};
    sheetState(pw);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, t, v);
    GXLoadPosMtxImm(v, 0);
    centredQuad(w, h);
}

/* Showstopper's row of count (3-7) button holes centred on (x, y), its holes spacing units apart; count 0 only asks
 * whether the rows are there. TTYD_REMAKE_GC_SPKEYS keeps the game's panel */
int portRemakeSpKeyRowDisp(int count, float x, float y, float spacing, int alpha) {
    static const f32 cutW[5] = {356.0f, 465.0f, 574.0f, 683.0f, 792.0f};
    int i;
    if (gcLook("TTYD_REMAKE_GC_SPKEYS")) {
        return 0;
    }
    if (count == 0) {
        for (i = 45; i <= 49; i++) {
            if (!parlorReady(&sParlor[i])) {
                return 0;
            }
        }
        return 1;
    }
    if (count < 3 || count > 7 || spacing <= 0.0f || !parlorReady(&sParlor[45 + count - 3])) {
        return 0;
    }
    {
        const f32 k = spacing / 109.0f;
        centredSheet(&sParlor[45 + count - 3], x, y, cutW[count - 3] * k, 138.0f * k, alpha);
    }
    return 1;
}

/* Clock Out's blue disc under a button, centred on (x, y), size units across; the same switch */
int portRemakeSpKeyBaseDisp(float x, float y, float size, int alpha) {
    ParlorWindow* pw = &sParlor[50];
    if (size <= 0.0f || gcLook("TTYD_REMAKE_GC_SPKEYS") || !parlorReady(pw)) {
        return 0;
    }
    centredSheet(pw, x, y, size, size, alpha);
    return 1;
}

/* the own words' language, as the game's text is in: 0 English, 1 French, 2 German, 3 Italian, 4 Spanish,
 * 5 Japanese (the US build's Text language first: its text is then the European disc's; else gp->language: 0
 * Japanese, 1 English, 2 German, 3 French, 4 Spanish, 5 Italian) */
static int ownWordLanguage(void) {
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

/* a word the game has no picture of, in the remake's lettering and wording, centred on (x, y), w x h, times alpha:
 * 0 the results' boss bonus title (the remake's "Clear Bonus!"; TTYD_REMAKE_GC_RESULTS keeps the game's screen), 1-3
 * Clock Out's Party, Enemy, Audience labels (TTYD_REMAKE_GC_SPLABELS leaves them out). In the game's language
 * (ownWordLanguage), English when the set has none in it */
int portRemakeOwnWordDisp(int which, float x, float y, float w, float h, int alpha) {
    ParlorWindow* pw;
    int lang;
    if (which < 0 || which > 3 || w <= 0.0f || h <= 0.0f || alpha <= 0 ||
        gcLook(which == 0 ? "TTYD_REMAKE_GC_RESULTS" : "TTYD_REMAKE_GC_SPLABELS")) {
        return 0;
    }
    lang = ownWordLanguage();
    if (which == 0) {
        /* the title's shadow first (3 remake units up and behind it, at the results' 0.25 a
         * unit; its letters black, half see-through), in the title's language, else English */
        ParlorWindow* sdw = &sParlor[lang > 0 ? 75 + lang : 75];
        if (lang > 0 && !parlorReady(sdw)) {
            sdw = &sParlor[75];
        }
        if (parlorReady(sdw)) {
            centredSheet(sdw, x, y + 3.0f * 0.25f, w, h, alpha / 2);
        }
    }
    pw = &sParlor[lang > 0 ? 55 + (lang - 1) * 4 + which : 51 + which];
    if (lang > 0 && !parlorReady(pw)) {
        pw = &sParlor[51 + which];
    }
    if (!parlorReady(pw)) {
        return 0;
    }
    centredSheet(pw, x, y, w, h, alpha);
    return 1;
}

/* The heart block's price balloon (eff_batfukidashi.c) as the remake's Info_HealBlock: its balloon picture
 * (the bubble with the coin, 160 x 100 of its units, the middle 39 up from the tail's tip) and the price in its
 * price box (60 x 40 at the same middle), in heal_price's digits. mtx is the model-view at the tail's tip (the
 * game's balloon's foot), facing the camera; drawn at HEAL_K world units a remake unit. frame 0-8 is the remake's
 * way-in animation (its Out is the same eight frames backwards): the whole layout eases down from 6 units above
 * with a small dip below, fading in to the bubble's 0.85 and the price's 0.8. alpha is the game's own on top.
 * TTYD_REMAKE_GC_HEALBLOCK keeps the game's balloon */
#define HEAL_K 0.2f
/* a sheet's state for a world draw: times alpha, tested against the scene's depth (not written) */
static void healState(ParlorWindow* pw, int alpha) {
    GXColor k = {0xFF, 0xFF, 0xFF, (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha)};
    sheetState(pw);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_FALSE);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
}
int portRemakeHealBlockDisp(const void* mtx, int number, int frame, int alpha) {
    static const f32 kInY[9] = {6.0f, 5.407f, 3.926f, 2.0f, 0.074f, -1.407f, -2.0f, -1.0f, 0.0f};
    static const f32 kInOpacity[9] = {0.0f, 0.037f, 0.132f, 0.27f, 0.425f, 0.58f, 0.718f, 0.813f, 0.85f};
    ParlorWindow* base = &sParlor[81];
    ParlorWindow* digits = &sParlor[82];
    char text[12];
    int n, i, f;
    f32 y, op, cellW, cellH, x0;
    Mtx t, v;
    if (mtx == NULL || gcLook("TTYD_REMAKE_GC_HEALBLOCK") || !parlorReady(base)) {
        return 0;
    }
    f = frame < 0 ? 0 : frame > 8 ? 8 : frame;
    if (alpha <= 0 || f == 0) {
        return 1;
    }
    y = (39.0f + kInY[f]) * HEAL_K;
    op = kInOpacity[f] * (f32)(alpha > 0xFF ? 0xFF : alpha);
    /* the bubble */
    healState(base, (int)op);
    PSMTXTrans(t, 0.0f, y, 0.0f);
    PSMTXConcat(*(Mtx*)mtx, t, v);
    GXLoadPosMtxImm(v, 0);
    centredQuad(160.0f * HEAL_K, 100.0f * HEAL_K);
    /* the price, its digits 32 units tall (a cell 2:3), fitted inside the price box's 60 x 40 */
    if (!parlorReady(digits)) {
        return 1;
    }
    n = snprintf(text, sizeof(text), "%d", number < 0 ? 0 : number);
    if (n <= 0) {
        return 1;
    }
    cellH = 32.0f;
    cellW = cellH * (320.0f / 10.0f) / 48.0f;
    if (cellW * (f32)n > 60.0f) {
        cellW = 60.0f / (f32)n;
        cellH = cellW * 48.0f / (320.0f / 10.0f);
    }
    healState(digits, (int)(op * (0.8f / 0.85f)));
    PSMTXTrans(t, 0.0f, y, 0.01f);
    PSMTXConcat(*(Mtx*)mtx, t, v);
    GXLoadPosMtxImm(v, 0);
    x0 = -0.5f * cellW * (f32)n;
    for (i = 0; i < n; i++) {
        const f32 u0 = (f32)(text[i] - '0') / 10.0f, u1 = u0 + 0.1f;
        const f32 l = (x0 + cellW * (f32)i) * HEAL_K, r = (x0 + cellW * (f32)(i + 1)) * HEAL_K;
        const f32 hh = 0.5f * cellH * HEAL_K;
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        GXPosition3f32(l, hh, 0.0f);
        GXTexCoord2f32(u0, 0.0f);
        GXPosition3f32(l, -hh, 0.0f);
        GXTexCoord2f32(u0, 1.0f);
        GXPosition3f32(r, -hh, 0.0f);
        GXTexCoord2f32(u1, 1.0f);
        GXPosition3f32(r, hh, 0.0f);
        GXTexCoord2f32(u1, 0.0f);
    }
    return 1;
}

/* The shops (evt_shop.c; every shop, the badge shop and Charlieton) in the remake's own layouts. Those layouts are in
 * 1920 x 1080 units; drawn at SHOP_K units of the 2D camera a remake unit (the game's 480 lines over the remake's
 * 1080), so each piece keeps the remake's size against the screen. TTYD_REMAKE_GC_SHOPPRICE, _SHOPNAME and
 * _SHOPPOINT each keep the game's own drawing of that piece */
#define SHOP_K (480.0f / 1080.0f)
#define SHOP_SHADOW 0x2E2E2Eu /* the number shadow's 0.18 grey, 3 units right and down of the number */

/* number in a strip of ten even digit cells (2:3) on the 2D camera: align -1 its left at x, 0 its middle, 1 its
 * right; cellH tall (times sy, an In animation's squash), shrunk whole to fit maxW; the cells times rgb and alpha */
static void shopDigits(ParlorWindow* pw, int number, f32 x, f32 y, f32 cellH, f32 sy, f32 maxW, int align, u32 rgb,
                       int alpha) {
    char text[12];
    GXColor k;
    int n, i;
    f32 cellW, x0, hh;
    n = snprintf(text, sizeof(text), "%d", number < 0 ? 0 : number);
    if (n <= 0 || cellH <= 0.0f || sy <= 0.0f) {
        return;
    }
    cellW = cellH * (32.0f / 48.0f);
    if (maxW > 0.0f && cellW * (f32)n > maxW) {
        cellW = maxW / (f32)n;
        cellH = cellW * (48.0f / 32.0f);
    }
    x0 = align < 0 ? x : align > 0 ? x - cellW * (f32)n : x - 0.5f * cellW * (f32)n;
    hh = 0.5f * cellH * sy;
    k.r = (u8)(rgb >> 16);
    k.g = (u8)(rgb >> 8);
    k.b = (u8)rgb;
    k.a = (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha);
    sheetState(pw);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXBegin(GX_QUADS, GX_VTXFMT0, (u16)(4 * n));
    for (i = 0; i < n; i++) {
        const f32 u0 = (f32)(text[i] - '0') / 10.0f, u1 = u0 + 0.1f;
        const f32 l = x0 + cellW * (f32)i, r = l + cellW;
        GXPosition3f32(l, y + hh, 0.0f);
        GXTexCoord2f32(u0, 0.0f);
        GXPosition3f32(l, y - hh, 0.0f);
        GXTexCoord2f32(u0, 1.0f);
        GXPosition3f32(r, y - hh, 0.0f);
        GXTexCoord2f32(u1, 1.0f);
        GXPosition3f32(r, y + hh, 0.0f);
        GXTexCoord2f32(u1, 0.0f);
    }
}

/* (the shops and the token counter: remake_shop_aurora.c) */

/* The status bar (statuswindow.c) in the remake's own layout: its status row with its HP and FP units in it. Every
 * place is read from the player's remake files at run time (the status row, unit and Star Power gauge layouts;
 * port/include/port/remake_layout.h), in the remake's 1920 x 1080 units from the screen's
 * middle: the row's height (IO), the units (Mario's HP, the partner's HP, FP), the Star Power plate (its
 * orbs Sp1-Sp8, the filling one's gauge place), Star Points (Sp) and coins (Coin). In a unit the face is
 * Icon_Hp, the current number ends at the current number pane's right (right-aligned) and the maximum starts past the
 * slash painted in the plate, which begins where that pane ends and is HUD_SLASH_W wide (the HP/FP plate's slash: its
 * columns 229-255 of 374, units 43-69 from the plate's middle, the current pane's right at 43): the maximum runs from
 * there to the maximum pane's right (151, three digits' room). The maximum pane's left (51) lies inside the slash: the maximum started there hid the
 * slash's top under its first digit, and the slash's foot alone peeked out like a comma ("6,45"). Star Points end at
 * their number pane's right, coins at theirs. Every number is its text box's height tall (Txt_*'s 40: the remake's size for them; a
 * digit cell 50 tall stood over the slash, 36 tall in the plate). Each number has its shadow (Txt_*_Sdw) in 0.2
 * grey. The band behind the row (Sdw) is drawn at its material's 0.3.
 * Drawn at k 2D units a remake unit: the remake's 480/1080 when the frame is at least 16:9 (the left three units
 * then stand as far in from the frame's left edge as on the Switch, the right three from its right edge), less when
 * the frame is narrower, so the whole row fits it */
#define HUD_K_MAX (480.0f / 1080.0f)
#define HUD_SHADOW 0x333333u
#define HUD_SLASH_W 26.0f /* the plate's slash across, from the current number pane's right end (remake units) */
extern float gPortHudStatusScale; /* port/hud.h */
extern int gPortWideHud;          /* port/widescreen.h */
int portHudSplitPlace(float* tx, float* ty, float* edge);

typedef struct {
    f32 row;                         /* the row's middle below the frame's top */
    f32 hp, party, fp, sk, sp, coin; /* the units' and plates' middles across */
    f32 band, bandH;                 /* the band's middle below the top, its height */
    f32 faceX, faceY, faceSize;      /* Icon_Hp in a unit */
    f32 curX, curW, maxX, maxW, numY, sdwX, sdwY; /* the current pane's right, past the slash, their widths, the shadows' offset */
    f32 numH;                        /* the numbers' height (the current pane's box) */
    f32 spX, spW, coinX, coinW;      /* the Star Points' and coins' number panes' right from their plate, their widths */
    f32 orbX, orbY, orbStep, orbSize, gaugeY; /* Sp1 from the Star Power plate, the step to Sp2, its size, the gauge place above Sp1 */
    f32 gaugeBase, gaugeLine, gaugeFill; /* the gauge's Base and Line sizes, Fill's half */
} HudLayout;
static HudLayout sHud;
static int sHudState; /* 0 not read, 1 ready, -1 none */

/* bone's place, and its first shape's box (any of the outs NULL: not wanted) */
static int layBone(const PortRemakeLayout* l, const char* bone, f32* x, f32* y) {
    return portRemakeLayoutBone(l, bone, x, y);
}
static int layBox(const PortRemakeLayout* l, const char* bone, f32* x0, f32* y0, f32* x1, f32* y1) {
    return portRemakeLayoutBox(l, bone, x0, y0, x1, y1);
}

static int hudLayout(void) {
    if (sHudState == 0) {
        const PortRemakeLayout* is = portRemakeLayout("ui/cmn/#hb681c1ce2195a450.bfres.zst");
        const PortRemakeLayout* us = portRemakeLayout("ui/cmn/#ha9d90ea2ac294baa.bfres.zst");
        const PortRemakeLayout* g = portRemakeLayout("ui/cmn/#h500aa32fc3c6402f.bfres.zst");
        f32 io = 0, sdwY = 0, skY = 0, t2x = 0, t2y = 0, t2sx = 0, t2sy = 0, t1x = 0, tsx = 0, tcx = 0, o1x = 0, o1y = 0,
            o2x = 0, lsy = 0;
        f32 x0 = 0, x1 = 0, y0 = 0, y1 = 0, a0 = 0, a1 = 0, b0 = 0, b1 = 0, c0 = 0, c1 = 0, d0 = 0, d1 = 0, e0 = 0,
            e1 = 0, f0 = 0, f1 = 0, g0 = 0, g1 = 0, h0 = 0, h1 = 0, ty0 = 0, ty1 = 0;
        int ok = is != NULL && us != NULL && g != NULL;
        ok = ok && layBone(is, "IO", NULL, &io) && layBone(is, "#h1dbcdb6aa1a82b6a", &sHud.hp, NULL) &&
             layBone(is, "#h1178896ec61bd266", &sHud.party, NULL) && layBone(is, "#hf8fd54d0dd643b4f", &sHud.fp, NULL) &&
             layBone(is, "#hdd1cb1b409e7d3af", &sHud.sk, &skY) && layBone(is, "Sp", &sHud.sp, NULL) &&
             layBone(is, "Coin", &sHud.coin, NULL) && layBone(is, "Sdw", NULL, &sdwY) &&
             layBox(is, "Sdw", NULL, &y0, NULL, &y1) && layBone(is, "#ha31348c966734a8b", &tsx, NULL) &&
             layBox(is, "#ha31348c966734a8b", &a0, NULL, &a1, NULL) && layBone(is, "#hb49c70836841433d", &tcx, NULL) &&
             layBox(is, "#hb49c70836841433d", &b0, NULL, &b1, NULL) && layBone(is, "Sp1", &o1x, &o1y) &&
             layBone(is, "Sp2", &o2x, NULL) && layBox(is, "Sp1", &c0, NULL, &c1, NULL) &&
             layBone(is, "#hf92256d0dd835af2", NULL, &lsy);
        ok = ok && layBone(us, "Icon_Hp", &sHud.faceX, &sHud.faceY) && layBox(us, "Icon_Hp", &d0, NULL, &d1, NULL) &&
             layBone(us, "#h921dd860fa5912e6", &t2x, &t2y) && layBox(us, "#h921dd860fa5912e6", &e0, &ty0, &e1, &ty1) &&
             layBone(us, "#h1b646f48a669bad9", &t2sx, &t2sy) && layBone(us, "#h921dd760fa591133", &t1x, NULL) &&
             layBox(us, "#h921dd760fa591133", &f0, NULL, &f1, NULL);
        ok = ok && layBox(g, "Base", &g0, NULL, &g1, NULL) && layBox(g, "Line", &h0, NULL, &h1, NULL) &&
             layBox(g, "Fill", &x0, NULL, &x1, NULL);
        sHudState = -1;
        if (ok) {
            sHud.row = 540.0f - io;
            sHud.band = 540.0f - sdwY;
            sHud.bandH = y1 - y0;
            sHud.spX = tsx - sHud.sp;
            sHud.spW = a1 - a0;
            sHud.coinX = tcx - sHud.coin;
            sHud.coinW = b1 - b0;
            sHud.orbX = o1x - sHud.sk;
            sHud.orbY = o1y - skY;
            sHud.orbStep = o2x - o1x;
            sHud.orbSize = c1 - c0;
            sHud.gaugeY = lsy - o1y;
            sHud.faceSize = d1 - d0;
            sHud.curX = t2x;
            sHud.curW = e1 - e0;
            sHud.numY = t2y + (ty0 + ty1) / 2.0f;
            sHud.sdwX = t2sx - t2x;
            sHud.sdwY = t2sy - t2y;
            sHud.maxX = t2x + HUD_SLASH_W;
            sHud.maxW = t1x + f1 - sHud.maxX;
            sHud.numH = ty1 - ty0 > 0.0f ? ty1 - ty0 : 40.0f;
            (void)f0;
            sHud.gaugeBase = g1 - g0;
            sHud.gaugeLine = h1 - h0;
            sHud.gaugeFill = (x1 - x0) / 2.0f;
            sHudState = 1;
        }
        printf("[remake ui] status bar layout: %s (numbers %.0f tall, current to %.0f, maximum from %.0f)\n",
               sHudState == 1 ? "read" : "none (the game's bar)", sHud.numH, sHud.curX, sHud.maxX);
        fflush(stdout);
    }
    return sHudState == 1;
}

static int hudReady(void) {
    int i;
    for (i = 96; i <= 117; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    return parlorReady(&sParlor[87]) && hudLayout();
}

int portRemakeHudOn(void) {
    return !gcLook("TTYD_REMAKE_GC_HUD") && hudReady();
}

/* a unit's numbers: the current one ending at its pane's right, the maximum from its pane's left (either < 0: left out) */
static void hudPair(int cur, int max, f32 x, f32 y, f32 k, u32 rgb) {
    ParlorWindow* digits = &sParlor[87];
    const f32 cell = sHud.numH * k, sx = sHud.sdwX * k, sy = sHud.sdwY * k;
    y += sHud.numY * k;
    if (cur >= 0) {
        shopDigits(digits, cur, x + sHud.curX * k + sx, y + sy, cell, 1.0f, sHud.curW * k, 1, HUD_SHADOW, 0xFF);
        shopDigits(digits, cur, x + sHud.curX * k, y, cell, 1.0f, sHud.curW * k, 1, rgb, 0xFF);
    }
    if (max >= 0) {
        shopDigits(digits, max, x + sHud.maxX * k + sx, y + sy, cell, 1.0f, sHud.maxW * k, -1, HUD_SHADOW, 0xFF);
        shopDigits(digits, max, x + sHud.maxX * k, y, cell, 1.0f, sHud.maxW * k, -1, rgb, 0xFF);
    }
}

/* the filling orb's share (0-1) as a wedge from the top, clockwise, r across from (x, y), in c */
static void hudWedge(f32 x, f32 y, f32 r, f32 share, GXColor c) {
    enum { kSteps = 32 };
    int n = (int)(share * (f32)kSteps + 0.999f), i;
    if (n < 1) {
        n = 1;
    }
    sheetState(&sParlor[116]);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT0, (u16)(n + 2));
    GXPosition3f32(x, y, 0.0f);
    GXTexCoord2f32(0.5f, 0.5f);
    for (i = 0; i <= n; i++) {
        const f32 a = 1.5707964f - 6.2831855f * share * (f32)i / (f32)n;
        GXPosition3f32(x + r * cosf(a), y + r * sinf(a), 0.0f);
        GXTexCoord2f32(0.5f, 0.5f);
    }
}

int portRemakeHudDisp(PortRemakeHud* h, float dy) {
    f32 tx, ty, edge, halfW, k, top, y;
    f32 hpX, partyX, fpX, skX, spX, coinX;
    int i;
    if (h == NULL || !portRemakeHudOn()) {
        return 0;
    }
    portHudSplitPlace(&tx, &ty, &edge);
    if (!gPortWideHud || edge < 1.0f) {
        edge = 1.0f;
    }
    halfW = 304.0f * edge / (gPortHudStatusScale > 0.0f ? gPortHudStatusScale : 1.0f);
    k = halfW / 960.0f;
    if (k > HUD_K_MAX) {
        k = HUD_K_MAX;
    }
    top = 240.0f + dy;
    y = top - sHud.row * k;
    hpX = -halfW + (960.0f + sHud.hp) * k;
    partyX = -halfW + (960.0f + sHud.party) * k;
    fpX = -halfW + (960.0f + sHud.fp) * k;
    skX = halfW - (960.0f - sHud.sk) * k;
    spX = halfW - (960.0f - sHud.sp) * k;
    coinX = halfW - (960.0f - sHud.coin) * k;
    h->k = k;
    h->rowY = y;
    /* the lowest edge drawn, for what goes under the bar (statuswindow.c portRowsNote): the plates (128 tall, centred
       on the row), the band behind them and the Star Power's orbs. A guessed 44 under the row's middle stopped 20
       short of the plates: the Star Piece tracker sat over the Star Points and coin plates (Thor playtest 3) */
    h->low = y - 64.0f * k;
    if (top - (sHud.band + 0.5f * sHud.bandH) * k < h->low) {
        h->low = top - (sHud.band + 0.5f * sHud.bandH) * k;
    }
    if (h->stars > 0 && y + (sHud.orbY - 0.5f * sHud.orbSize) * k < h->low) {
        h->low = y + (sHud.orbY - 0.5f * sHud.orbSize) * k;
    }
    h->faceSize = sHud.faceSize * k;
    h->faceX[0] = hpX + sHud.faceX * k;
    h->faceY[0] = y + sHud.faceY * k;
    h->faceX[1] = partyX + sHud.faceX * k;
    h->faceY[1] = y + sHud.faceY * k;

    /* the band behind the row (its picture cut to 136 of its 140) */
    centredSheet(&sParlor[106], 0.0f, top - sHud.band * k, 2.0f * halfW, sHud.bandH * (136.0f / 140.0f) * k, 77);
    /* the plates' shadows, then the plates (the pictures' own sizes, cut to whole 4 x 4 blocks) */
    centredSheet(&sParlor[97], hpX, y, 372.0f * k, 128.0f * k, 0xFF);
    if (h->party) {
        centredSheet(&sParlor[97], partyX, y, 372.0f * k, 128.0f * k, 0xFF);
    }
    centredSheet(&sParlor[99], fpX, y, 372.0f * k, 128.0f * k, 0xFF);
    if (h->stars > 0) {
        centredSheet(&sParlor[101], skX, y, 516.0f * k, 128.0f * k, 0xFF);
    }
    centredSheet(&sParlor[103], spX, y, 220.0f * k, 128.0f * k, 0xFF);
    centredSheet(&sParlor[105], coinX, y, 300.0f * k, 128.0f * k, 0xFF);
    centredSheet(&sParlor[96], hpX, y, 372.0f * k, 128.0f * k, 0xFF);
    if (h->party) {
        centredSheet(&sParlor[96], partyX, y, 372.0f * k, 128.0f * k, 0xFF);
    }
    centredSheet(&sParlor[98], fpX, y, 372.0f * k, 128.0f * k, 0xFF);
    if (h->stars > 0) {
        centredSheet(&sParlor[100], skX, y, 516.0f * k, 128.0f * k, 0xFF);
    }
    centredSheet(&sParlor[102], spX, y, 220.0f * k, 128.0f * k, 0xFF);
    centredSheet(&sParlor[104], coinX, y, 300.0f * k, 128.0f * k, 0xFF);

    /* the Star Power: an orb per crystal star, its own colour when full, empty otherwise; the one filling a wedge
     * (the gauge layout: its faint disc, the wedge in its gauge material's orange, its ring over it) */
    if (h->stars > 0 && !(h->hide & 4)) {
        const int stars = h->stars > 8 ? 8 : h->stars;
        const int ap = h->ap < 0 ? 0 : h->ap > stars * 100 ? stars * 100 : h->ap;
        const int full = ap / 100, part = ap % 100;
        const f32 oy = y + sHud.orbY * k;
        for (i = 0; i < stars; i++) {
            const f32 ox = skX + (sHud.orbX + sHud.orbStep * (f32)i) * k;
            centredSheet(&sParlor[i < full ? 107 + i : 115], ox, oy, sHud.orbSize * k, sHud.orbSize * k, 0xFF);
        }
        if (part > 0 && full < stars) {
            const f32 ox = skX + (sHud.orbX + sHud.orbStep * (f32)full) * k, gy = oy + sHud.gaugeY * k;
            centredSheet(&sParlor[117], ox, gy, sHud.gaugeBase * k, sHud.gaugeBase * k, 0xFF);
            hudWedge(ox, gy, sHud.gaugeFill * k, (f32)part / 100.0f, (GXColor){0xF0, 0x9E, 0x00, 0xFF});
            centredSheet(&sParlor[116], ox, gy, sHud.gaugeLine * k, sHud.gaugeLine * k, 0xFF);
        }
    }

    /* the numbers */
    hudPair(h->hide & 1 ? -1 : h->hp, h->maxHp, hpX, y, k, 0xEBEBEBu);
    if (h->party) {
        hudPair(h->hide & 8 ? -1 : h->partyHp, h->partyMaxHp, partyX, y, k, 0xEBEBEBu);
    }
    hudPair(h->hide & 2 ? -1 : h->fp, h->maxFp, fpX, y, k, 0xEBEBEBu);
    {
        const f32 ny = y + sHud.numY * k, sx = sHud.sdwX * k, sy = sHud.sdwY * k, cell = sHud.numH * k;
        shopDigits(&sParlor[87], h->starPoints, spX + sHud.spX * k + sx, ny + sy, cell, 1.0f, sHud.spW * k, 1,
                   HUD_SHADOW, 0xFF);
        shopDigits(&sParlor[87], h->starPoints, spX + sHud.spX * k, ny, cell, 1.0f, sHud.spW * k, 1, 0xFFFFFFu, 0xFF);
        if (!(h->hide & 0x10)) {
            shopDigits(&sParlor[87], h->coins, coinX + sHud.coinX * k + sx, ny + sy, cell, 1.0f, sHud.coinW * k, 1,
                       HUD_SHADOW, 0xFF);
            shopDigits(&sParlor[87], h->coins, coinX + sHud.coinX * k, ny, cell, 1.0f, sHud.coinW * k, 1, 0xFFFFFFu,
                       0xFF);
        }
    }
    return 1;
}

/* The choice (msgdrv.c selectWindow_Disp) in the remake's own layout, its places read from the player's remake files
 * at run time (the choice window, button and finger layouts; port/include/port/remake_layout.h), drawn at
 * K = 480/1080 of the 2D camera, as the remake sets them up:
 * - the window (Wdw_<size><rows>'s box), centred on the layout's middle; the size from the widest row's text: S while
 *   it fits the small text pane's box, M while it fits the middle one's, L past it;
 * - the buttons (the window's button places 1-6, the group moved down half a step a row missing below 6: rows centred
 *   on the middle): a button each, its face Btn_Default's box on its bone, its sides on its left and right joints moved
 *   out by the size's Btn_Select_Talk_Size_<size>; its default look on the rows not chosen, its chosen look on the
 *   chosen;
 * - the text (the small, middle or large text pane by size) from its bone moved with the size's Text, each row centred in its box (the
 *   room right of it is the cancel key's, Txt_Key) and on the button's face;
 * - the cancel row's key mark (Txt_Key at the size's place, its box);
 * - the chosen button's push (its face flashes red and back over 16 frames) as it is picked;
 * - the finger (the finger cursor at the size's Lct_C_), poking left and back once a second
 *   (its loop's Lct, 30 frames). */
#define SEL_K (480.0f / 1080.0f)
typedef struct {
    f32 winW[3], winH2, rowStep;   /* the windows' widths (S, M, L), the two-row window's height, a row's step */
    f32 textW[3], textX[3];        /* the small / middle / large text panes: their widths and left edges from a button's middle */
    f32 side[3];                   /* the buttons' sides moved out (the right joint past S's) */
    f32 key[3], keyW;              /* Txt_Key's right edge from a button's middle, its size */
    f32 finger[3];                 /* Lct_C_ from a button's middle */
    f32 faceY, faceTop, faceBottom, faceHalf; /* Btn_Default: its bone below the middle, its box */
    f32 fingerX, fingerY, fingerW, fingerH;   /* the finger on Lct, its box */
    const PortRemakeLayout* finger1;
} SelLayout;
static SelLayout sSel;
static int sSelState; /* 0 not read, 1 ready, -1 none */

static int selLayout(void) {
    static const char* const kSize[3] = {"#he2510113da0eced3", "#he2511f13da0f01cd", "#he2511e13da0f001a"};
    static const char* const kWdw[3] = {"#h6432a238af7cb565", "#h64032a38af5478bb", "#h63ffa838af5165fe"};
    static const char* const kTxt[3] = {"Txt_", "#h921e5360fa59e3e7", "#h921e5260fa59e234"};
    if (sSelState == 0) {
        const PortRemakeLayout* w = portRemakeLayout("ui/cmn/#h9807ddc348ec5053.bfres.zst");
        const PortRemakeLayout* b = portRemakeLayout("ui/cmn/#hfeddc3120515f467.bfres.zst");
        const PortRemakeLayout* f = portRemakeLayout("ui/cmn/#hdef4d70a4b72ea08.bfres.zst");
        f32 x0 = 0, x1 = 0, y0 = 0, y1 = 0, b1 = 0, b2 = 0, jr = 0, jr0 = 0, txt = 0, text = 0, key = 0;
        int ok = w != NULL && b != NULL && f != NULL, i;
        ok = ok && layBone(w, "#h30bf3568afb58f9e", NULL, &b1) && layBone(w, "#h30bf3468afb58deb", NULL, &b2) &&
             layBox(w, "#h6432a238af7cb565", NULL, &y0, NULL, &y1) && portRemakeLayoutAnim(b, kSize[0], "#hf52fbbddfe520f6a", 7, 0.0f, &jr0);
        sSel.rowStep = b1 - b2;
        sSel.winH2 = y1 - y0;
        for (i = 0; ok && i < 3; i++) {
            ok = layBox(w, kWdw[i], &x0, NULL, &x1, NULL) && (sSel.winW[i] = x1 - x0, 1) &&
                 layBone(b, kTxt[i], &txt, NULL) && layBox(b, kTxt[i], &x0, NULL, &x1, NULL) &&
                 portRemakeLayoutAnim(b, kSize[i], "Text", 7, 0.0f, &text) &&
                 portRemakeLayoutAnim(b, kSize[i], "#hf52fbbddfe520f6a", 7, 0.0f, &jr) &&
                 portRemakeLayoutAnim(b, kSize[i], "Txt_Key", 7, 0.0f, &key) &&
                 portRemakeLayoutAnim(b, kSize[i], "Lct_C_", 7, 0.0f, &sSel.finger[i]);
            sSel.textW[i] = x1 - x0;
            sSel.textX[i] = txt + text + x0;
            sSel.side[i] = jr - jr0;
            sSel.key[i] = key;
        }
        ok = ok && layBox(b, "Txt_Key", &x0, NULL, &x1, NULL) && (sSel.keyW = x1 - x0, 1) &&
             layBone(b, "Btn_Default", NULL, &sSel.faceY) &&
             layBox(b, "Btn_Default", &x0, &sSel.faceBottom, &x1, &sSel.faceTop) && (sSel.faceHalf = x1, 1) &&
             layBone(f, "#h59d9734320c6cd12", &sSel.fingerX, &sSel.fingerY) && layBox(f, "#h59d9734320c6cd12", &x0, &y0, &x1, &y1);
        sSel.fingerW = x1 - x0;
        sSel.fingerH = y1 - y0;
        sSel.finger1 = f;
        sSelState = ok && sSel.rowStep > 0.0f ? 1 : -1;
        printf("[remake ui] choice layout: %s\n", sSelState == 1 ? "read" : "none (the game's window)");
        fflush(stdout);
    }
    return sSelState == 1;
}

static int selReady(void) {
    return parlorReady(&sParlor[133]) && parlorReady(&sParlor[134]) && parlorReady(&sParlor[135]) && selLayout();
}

int portRemakeChoiceLayout(PortRemakeChoice* c) {
    f32 halfH, halfW, side, mid;
    int i;
    if (c == NULL || c->rows < 2 || c->rows > 6 || gcLook("TTYD_REMAKE_GC_CHOICE") || !selReady()) {
        return 0;
    }
    c->size = c->textW <= sSel.textW[0] * SEL_K ? 0 : c->textW <= sSel.textW[1] * SEL_K ? 1 : 2;
    if (!parlorReady(&sParlor[118 + 5 * c->size + (c->rows - 2)])) {
        return 0;
    }
    halfW = 0.5f * sSel.winW[c->size] * SEL_K;
    halfH = 0.5f * (sSel.winH2 + sSel.rowStep * (f32)(c->rows - 2)) * SEL_K;
    /* (kept on the picture: 240 up and down, the 4:3 frame's 304 across) */
    if (c->cy + halfH > 236.0f) {
        c->cy = 236.0f - halfH;
    }
    if (c->cy - halfH < -236.0f) {
        c->cy = -236.0f + halfH;
    }
    if (c->cx + halfW > 300.0f) {
        c->cx = 300.0f - halfW;
    }
    if (c->cx - halfW < -300.0f) {
        c->cx = -300.0f + halfW;
    }
    c->x0 = c->cx - halfW;
    c->x1 = c->cx + halfW;
    c->y0 = c->cy - halfH;
    c->y1 = c->cy + halfH;
    side = sSel.side[c->size];
    for (i = 0; i < c->rows; i++) {
        mid = sSel.rowStep * (0.5f * (f32)(c->rows - 1) - (f32)i);
        c->rowY[i] = c->cy + mid * SEL_K;
        c->textY[i] = c->rowY[i] + sSel.faceY * SEL_K;
    }
    c->textBoxW = sSel.textW[c->size] * SEL_K;
    c->btnX0 = c->cx - (sSel.faceHalf + side) * SEL_K;
    c->btnX1 = c->cx + (sSel.faceHalf + side) * SEL_K;
    c->textX = c->cx + sSel.textX[c->size] * SEL_K;
    c->fingerX = c->cx + sSel.finger[c->size] * SEL_K;
    c->keyX = c->cx + (sSel.key[c->size] - sSel.keyW / 2.0f) * SEL_K;
    c->keySize = sSel.keyW * SEL_K;
    return 1;
}

/* a button (133 or 134) from x0 to x1, its face's middle at y: the picture's 40-texel ends kept, its middle stretched
 * (the remake's mesh: its sides on the two joints); the face's box from Btn_Default (above and below its bone) */
static void selButton(ParlorWindow* pw, f32 x0, f32 x1, f32 y, int alpha, u32 rgb) {
    const f32 cap = 40.0f * SEL_K, u = 40.0f / 448.0f, top = y + sSel.faceTop * SEL_K,
              bottom = y + sSel.faceBottom * SEL_K;
    const f32 xs[4] = {x0, x0 + cap, x1 - cap, x1}, us[4] = {0.0f, u, 1.0f - u, 1.0f};
    GXColor k = {(u8)(rgb >> 16), (u8)(rgb >> 8), (u8)rgb, (u8)(alpha < 0 ? 0 : alpha > 0xFF ? 0xFF : alpha)};
    Mtx v;
    int i;
    sheetState(pw);
    GXSetTevColor(GX_TEVREG0, k);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    PSMTXCopy(camGetPtr(CAMERA_2D)->view, v);
    GXLoadPosMtxImm(v, 0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 12);
    for (i = 0; i < 3; i++) {
        GXPosition3f32(xs[i], top, 0.0f);
        GXTexCoord2f32(us[i], 0.0f);
        GXPosition3f32(xs[i], bottom, 0.0f);
        GXTexCoord2f32(us[i], 1.0f);
        GXPosition3f32(xs[i + 1], bottom, 0.0f);
        GXTexCoord2f32(us[i + 1], 1.0f);
        GXPosition3f32(xs[i + 1], top, 0.0f);
        GXTexCoord2f32(us[i + 1], 0.0f);
    }
}

/* the push animation's face material diffuse at frame f of its 16 (the face flashes red and comes back to white),
 * read from the remake's file (white when it isn't there) */
static u32 selPushRgb(f32 f) {
    const PortRemakeLayout* l = portRemakeLayout("ui/cmn/#hfeddc3120515f467.bfres.zst");
    f32 v[3] = {1.0f, 1.0f, 1.0f};
    int i;
    for (i = 0; i < 3; i++) {
        portRemakeLayoutMatAnim(l, "#hc138e8e24480d2dc", "#h4ceb8415b26a74f4", "diffuse", i, f, &v[i]);
        v[i] = v[i] < 0.0f ? 0.0f : v[i] > 1.0f ? 1.0f : v[i];
    }
    return ((u32)(v[0] * 255.0f) << 16) | ((u32)(v[1] * 255.0f) << 8) | (u32)(v[2] * 255.0f);
}

int portRemakeChoiceDisp(const PortRemakeChoice* c, int sel, int alpha, float push) {
    int i;
    if (c == NULL || c->rows < 2 || c->rows > 6) {
        return 0;
    }
    centredSheet(&sParlor[118 + 5 * c->size + (c->rows - 2)], c->cx, c->cy, c->x1 - c->x0, c->y1 - c->y0, alpha);
    for (i = 0; i < c->rows; i++) {
        const u32 rgb = i == sel && push >= 0.0f ? selPushRgb(push * 16.0f) : 0xFFFFFFu;
        selButton(&sParlor[i == sel ? 134 : 133], c->btnX0, c->btnX1, c->rowY[i] - 15.0f * SEL_K, alpha, rgb);
    }
    return 1;
}

void portRemakeChoiceFinger(const PortRemakeChoice* c, float y, int alpha) {
    /* the finger loop's Lct across, at its frame (30 a second) */
    const u32 ms = (u32)OSTicksToMilliseconds(OSGetTime());
    f32 poke = 0.0f;
    if (c == NULL) {
        return;
    }
    portRemakeLayoutAnim(sSel.finger1, "#ha22fb36b5f32b5db", "Lct", 7, (f32)((ms / 33u) % 30u), &poke);
    centredSheet(&sParlor[135], c->fingerX + (poke + sSel.fingerX) * SEL_K, y + sSel.fingerY * SEL_K,
                 sSel.fingerW * SEL_K, sSel.fingerH * SEL_K, alpha);
}

/* The Start menu's tabs in the remake's layout (portRemakeTabsDisp). Every place is read from the player's remake
 * files at run time (ui/menu/Tab: the card hanging from IO, its box, its word's line Txt_, the Ctrl bone's height in
 * the Tab_Stt_* states and its bounce in its select animation, the drop in its way-in animation; the menu's common
 * layout: the row's ends from its first and last tab places, the L / R keys). The remake's five cards and gear span the row edge to
 * edge; with Paper Cut's two more the cards share the row, narrower (their ends kept, the middle drawn narrower), so
 * the row's ends and the keys stay where the remake has them. Drawn at k 2D units a remake unit from the frame's
 * top, k the remake's 480/1080 when the frame is 16:9 or wider and less when narrower, as the status bar's. */
typedef struct {
    f32 io, ctrl;                     /* IO's height; Ctrl's at rest (the card's top is Ctrl's plus the state's) */
    f32 cardW, cardH, cardTop, gearW; /* the card's box (Tab, its top cardTop above Ctrl), the gear card's width */
    f32 txt, txtH;                    /* the word's middle below Ctrl, its line's height */
    f32 rowL, rowR;                   /* the row's ends */
    f32 drop;                         /* the way-in animation's drop (IO's first height above its rest) */
    f32 keyX, keyY, keyW, keyH, keyTxtX, keyTxtY, keyTxtH; /* the L key (the R key its mirror) and its letter */
    f32 stDefault, stSelect;          /* Ctrl's height in the default and chosen states */
    int toSelectFrames;
    const PortRemakeLayout* tab;
} TabLayout;
static TabLayout sTab;
static int sTabState; /* 0 not read, 1 ready, -1 none */
#define TAB_ROW_MAX 12
#define TAB_END 40.0f /* the card's rounded ends kept when it is drawn narrower (the remake's units) */

static int tabLayout(void) {
    if (sTabState == 0) {
        const PortRemakeLayout* t = portRemakeLayout("ui/menu/Tab.bfres.zst");
        const PortRemakeLayout* c = portRemakeLayout("ui/menu/#ha170f356dee125c9.bfres.zst");
        f32 cx0, cy0, cx1, cy1, gx0, gx1, tx, ty, mx, sx, kx0, ky0, kx1, ky1, iy, wy0, wy1, ly0, ly1, in0, rest;
        sTabState = -1;
        if (t != NULL && c != NULL && portRemakeLayoutBone(t, "IO", NULL, &iy) &&
            portRemakeLayoutBone(t, "Ctrl", NULL, &sTab.ctrl) && portRemakeLayoutBox(t, "Tab", &cx0, &cy0, &cx1, &cy1) &&
            portRemakeLayoutBox(t, "Setting", &gx0, NULL, &gx1, NULL) && portRemakeLayoutBone(t, "Txt_", &tx, &ty) &&
            portRemakeLayoutBox(t, "Txt_", NULL, &wy0, NULL, &wy1) &&
            portRemakeLayoutBone(c, "#h34a8c958eea693cb", &mx, NULL) && portRemakeLayoutBone(c, "#h817e43bad6b4d92b", &sx, NULL) &&
            portRemakeLayoutBone(c, "#h8ba2d2fde96ad17f", &sTab.keyX, &sTab.keyY) &&
            portRemakeLayoutBox(c, "#h8ba2d2fde96ad17f", &kx0, &ky0, &kx1, &ky1) &&
            portRemakeLayoutBone(c, "#hf3f1720e4b279a14", &sTab.keyTxtX, &sTab.keyTxtY) &&
            portRemakeLayoutBox(c, "#hf3f1720e4b279a14", NULL, &ly0, NULL, &ly1) &&
            portRemakeLayoutAnim(t, "#h40af889132967334", "Ctrl", 8, 0.0f, &sTab.stDefault) &&
            portRemakeLayoutAnim(t, "#h5c81de631ce81d73", "Ctrl", 8, 0.0f, &sTab.stSelect) &&
            portRemakeLayoutAnim(t, "#hda7ae8ebde8f6a0a", "IO", 8, 0.0f, &in0) &&
            portRemakeLayoutAnim(t, "#h40af889132967334", "IO", 8, 0.0f, &rest)) {
            sTab.io = iy;
            sTab.cardW = cx1 - cx0;
            sTab.cardH = cy1 - cy0;
            sTab.cardTop = cy1;
            sTab.gearW = gx1 - gx0;
            sTab.txt = ty - sTab.ctrl; /* (Ctrl's world height) */
            sTab.txtH = wy1 - wy0;
            sTab.rowL = mx + cx0;
            sTab.rowR = sx + gx1;
            sTab.drop = in0 - rest;
            sTab.keyW = kx1 - kx0;
            sTab.keyH = ky1 - ky0;
            sTab.keyTxtH = ly1 - ly0;
            sTab.toSelectFrames = portRemakeLayoutAnimFrames(t, "#hdcdd83bd90c98616");
            sTab.tab = t;
            sTabState = sTab.cardW > 0.0f && sTab.rowR > sTab.rowL && sTab.drop > 0.0f ? 1 : -1;
            printf("[remake ui] tabs: row %.0f..%.0f, card %.0f x %.0f, gear %.0f, drop %.0f, states %.0f / %.0f\n",
                   sTab.rowL, sTab.rowR, sTab.cardW, sTab.cardH, sTab.gearW, sTab.drop, sTab.stDefault, sTab.stSelect);
            fflush(stdout);
        }
    }
    return sTabState == 1;
}

int portRemakeTabsOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_MENU")) {
        return 0;
    }
    for (i = 136; i <= 144; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    return tabLayout();
}

/* k for the row (2D units a remake unit) */
static f32 tabK(void) {
    f32 tx, ty, edge, k;
    portHudSplitPlace(&tx, &ty, &edge);
    if (edge < 1.0f) {
        edge = 1.0f;
    }
    k = 304.0f * edge / 960.0f; /* (the game's 608-wide picture, as the status bar's: at 320 the L / R keys left it) */
    return k > HUD_K_MAX ? HUD_K_MAX : k;
}

/* Paper Cut's Quit (kind 8, port/include/port/pause_settings.h): a small card at the row's end, the gear card's
   width, never narrower than its two rounded ends and its X */
static f32 quitW(void) {
    /* (half as wide again as the gear's: the X was missed; the word cards give the room) */
    const f32 w = sTab.gearW * 1.5f;
    return w > 2.0f * TAB_END + 16.0f ? w : 2.0f * TAB_END + 16.0f;
}

/* the row's cards: each one's middle and width (the remake's units) */
static int tabRow(int n, const int* kinds, f32* mid, f32* width) {
    f32 gears = 0.0f, cw, x;
    int cards = 0, i;
    if (n <= 0 || n > TAB_ROW_MAX) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        if (kinds[i] == 5 || kinds[i] == 8) {
            gears += kinds[i] == 5 ? sTab.gearW : quitW();
        } else {
            cards++;
        }
    }
    cw = cards > 0 ? (sTab.rowR - sTab.rowL - gears) / (f32)cards : sTab.cardW;
    if (cw > sTab.cardW) {
        cw = sTab.cardW;
    }
    x = sTab.rowL;
    for (i = 0; i < n; i++) {
        width[i] = kinds[i] == 5 ? sTab.gearW : kinds[i] == 8 ? quitW() : cw;
        mid[i] = x + width[i] / 2.0f;
        x += width[i];
    }
    return 1;
}

/* the chosen tab's bounce: its select animation's frame (30 a second) since it was chosen */
static int sTabSel = -1;
static u32 sTabSelAt, sTabDrawn;

static f32 tabCtrlY(int selected) {
    f32 y = selected ? sTab.stSelect : sTab.stDefault;
    if (selected) {
        const f32 f = (f32)((u32)OSTicksToMilliseconds(OSGetTime()) - sTabSelAt) * 0.03f;
        if (f < (f32)sTab.toSelectFrames) {
            portRemakeLayoutAnim(sTab.tab, "#hdcdd83bd90c98616", "Ctrl", 8, f, &y);
        }
    }
    return y;
}

/* the card's top (the remake's units) for the game's tab height gameY (185 settled, 300 before it drops in) */
static f32 tabTop(f32 gameY, int selected) {
    return sTab.io + (gameY - 185.0f) / 115.0f * sTab.drop + tabCtrlY(selected) + sTab.cardTop;
}

int portRemakeTabPlace(int n, const int* kinds, int i, float gameY, int selected, float* x, float* halfW, float* top,
                       float* bottom) {
    f32 mid[TAB_ROW_MAX], width[TAB_ROW_MAX], k;
    if (!tabLayout() || !tabRow(n, kinds, mid, width) || i < 0 || i >= n) {
        return 0;
    }
    k = tabK();
    *x = mid[i] * k;
    *halfW = width[i] * k / 2.0f;
    *top = 240.0f - (540.0f - tabTop(gameY, selected)) * k;
    *bottom = *top - sTab.cardH * k;
    return 1;
}

/* one card: kind's picture, its middle x, top t, width w and height h (2D units), its word */
static void tabCard(int kind, f32 x, f32 t, f32 w, f32 h, f32 k, const char* word) {
    /* (Quit's, kind 8: the Mario card's red, its X on it) */
    ParlorWindow* pw = &sParlor[kind >= 0 && kind <= 4 ? 136 + kind : kind == 5 ? 141 : kind == 6 ? 143 : kind == 8 ? 136 : 144];
    const f32 b = t - h;
    if (kind == 5 || w >= sTab.cardW * k - 0.01f) {
        sheetQuad(pw, x - w / 2.0f, t, x + w / 2.0f, b, 0.0f, 1.0f);
    } else {
        const f32 e = TAB_END * k, u = TAB_END / sTab.cardW;
        sheetQuad(pw, x - w / 2.0f, t, x - w / 2.0f + e, b, 0.0f, u);
        sheetQuad(pw, x - w / 2.0f + e, t, x + w / 2.0f - e, b, u, 1.0f - u);
        sheetQuad(pw, x + w / 2.0f - e, t, x + w / 2.0f, b, 1.0f - u, 1.0f);
    }
    if (word != NULL && word[0] != '\0') {
        /* the word in white (Mt_Txt_'s 0.8) on Txt_'s line, narrowed and then made smaller to fit the card's middle */
        const f32 full = (f32)FontGetMessageWidth(word);
        const f32 room = w - 2.0f * (TAB_END - 5.0f) * k;
        f32 sy = 0.86f * sTab.txtH * k / LABEL_LINE, sx = sy;
        if (full <= 0.0f || room <= 0.0f) {
            return;
        }
        if (full * sx > room) {
            sx = room / full;
            if (sx < sy * LABEL_SQUEEZE) {
                sy = sx / LABEL_SQUEEZE;
            }
        }
        winFontInit();
        winFontSet((Vec){x - full * sx / 2.0f, t + (sTab.txt - sTab.cardTop) * k + LABEL_LINE * sy / 2.0f, 0.0f},
                   (Vec){sx, sy, sy}, (GXColor){0xFF, 0xFF, 0xFF, 0xCC}, "%s", word);
    }
}

void portRemakeTabsDisp(int n, const int* kinds, const char* const* words, const float* gameY, int sel) {
    f32 mid[TAB_ROW_MAX], width[TAB_ROW_MAX], k, drop;
    const u32 now = VIGetRetraceCount();
    int i, side;
    if (!portRemakeTabsOn() || !tabRow(n, kinds, mid, width)) {
        return;
    }
    if (sel != sTabSel || now - sTabDrawn > 4u) {
        sTabSel = sel;
        sTabSelAt = (u32)OSTicksToMilliseconds(OSGetTime());
    }
    sTabDrawn = now;
    k = tabK();
    /* the others, then the chosen one in front (its select animation lifts Ctrl's z) */
    for (i = 0; i <= n; i++) {
        const int j = i < n ? i : sel;
        if ((i < n && i == sel) || j < 0 || j >= n) {
            continue;
        }
        tabCard(kinds[j], mid[j] * k, 240.0f - (540.0f - tabTop(gameY[j], j == sel)) * k, width[j] * k,
                sTab.cardH * k, k, words != NULL ? words[j] : NULL);
    }
    /* the L / R keys (R: L mirrored), dropping in with the first tab */
    drop = (gameY[0] - 185.0f) / 115.0f * sTab.drop;
    for (side = -1; side <= 1; side += 2) {
        const f32 cx = -side * sTab.keyX * k, cy = 240.0f - (540.0f - sTab.keyY - drop) * k;
        const f32 hw = sTab.keyW * k / 2.0f, hh = sTab.keyH * k / 2.0f;
        const f32 lx = -side * sTab.keyTxtX * k, ly = 240.0f - (540.0f - sTab.keyTxtY - drop) * k;
        const f32 sy = 0.86f * sTab.keyTxtH * k / LABEL_LINE;
        const char* letter = side < 0 ? "L" : "R";
        sheetQuad(&sParlor[142], cx - hw, cy + hh, cx + hw, cy - hh, side < 0 ? 0.0f : 1.0f, side < 0 ? 1.0f : 0.0f);
        winFontInit();
        winFontSet((Vec){lx - (f32)FontGetMessageWidth(letter) * sy / 2.0f, ly + LABEL_LINE * sy / 2.0f, 0.0f},
                   (Vec){sy, sy, sy}, (GXColor){0x3C, 0x3C, 0x3C, 0xFF}, "%s", letter);
    }
}

/* The Start menu's pages in the remake's layouts (src/window/win_mario.c, ...): the places read from the player's
 * ui/menu/MainMenu_<page> at run time, drawn at the tabs' k from the frame's top (portRemakeTabsDisp), each page's
 * pictures from the remake set (sParlor 200-219 for the Mario page). The page's words are the game's own, drawn by
 * the page in the game's font where these boxes say. */
static const char* const kMenuFile[4] = {"ui/menu/MainMenu_MAR.bfres.zst", "ui/menu/MainMenu_Party.bfres.zst",
                                         "ui/menu/MainMenu_Item.bfres.zst", "ui/menu/MainMenu_Badge.bfres.zst"};

float portRemakeMenuK(void) {
    return tabK();
}

int portRemakeMarioPageOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_MENU") || !portRemakeTabsOn() || portRemakeLayout(kMenuFile[0]) == NULL) {
        return 0;
    }
    for (i = 200; i <= 219; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    return 1;
}

int portRemakeMenuBox(int page, const char* bone, float px, float* x0, float* y0, float* x1, float* y1) {
    const PortRemakeLayout* l = page >= 0 && page < 4 ? portRemakeLayout(kMenuFile[page]) : NULL;
    f32 bx, by, sx = 1.0f, sy = 1.0f, a0 = 0.0f, b0 = 0.0f, a1 = 0.0f, b1 = 0.0f;
    const f32 k = tabK();
    if (l == NULL || !portRemakeLayoutBone(l, bone, &bx, &by)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    portRemakeLayoutBox(l, bone, &a0, &b0, &a1, &b1); /* (none: the bone's point) */
    *x0 = px + (bx + a0 * sx) * k;
    *x1 = px + (bx + a1 * sx) * k;
    *y0 = 240.0f - (540.0f - (by + b0 * sy)) * k;
    *y1 = 240.0f - (540.0f - (by + b1 * sy)) * k;
    return 1;
}

int portRemakeMenuColour(int page, const char* material, unsigned char* rgba) {
    const PortRemakeLayout* l = page >= 0 && page < 4 ? portRemakeLayout(kMenuFile[page]) : NULL;
    f32 v[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    int i, n = portRemakeLayoutParam(l, material, "diffuse", v, 4);
    if (n < 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        rgba[i] = (u8)(v[i] < 0.0f ? 0 : v[i] > 1.0f ? 255 : v[i] * 255.0f + 0.5f);
    }
    if (n < 4) {
        rgba[3] = 0xFF;
    }
    return 1;
}

int portRemakePartyPageOn(void) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_MENU") || !portRemakeTabsOn() || portRemakeLayout(kMenuFile[1]) == NULL) {
        return 0;
    }
    for (i = 220; i <= 226; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    return 1;
}

void portRemakeMenuPicture(int which, float x0, float y0, float x1, float y1) {
    if (which < 0 || which > 55 || !parlorReady(&sParlor[200 + which])) {
        return;
    }
    sheetQuad(&sParlor[200 + which], x0 < x1 ? x0 : x1, y0 > y1 ? y0 : y1, x0 < x1 ? x1 : x0, y0 > y1 ? y1 : y0,
              0.0f, 1.0f);
}

/* text s in page's bone's box (its letters h of the remake's units high), narrowed to fit, align -1 left, 0 middle,
 * 1 right, in the material's colour (a dark shadow 4 right and 4 down when sdw) */
void portRemakeMenuText(int page, const char* bone, const char* material, float px, int align, float h, int sdw,
                        const char* s) {
    f32 x0, y0, x1, y1, sy, sx, width, left;
    u8 c[4] = {0x46, 0x2D, 0x28, 0xFF};
    const f32 k = tabK();
    if (s == NULL || s[0] == '\0' || !portRemakeMenuBox(page, bone, px, &x0, &y0, &x1, &y1)) {
        return;
    }
    portRemakeMenuColour(page, material, c);
    sy = 0.8f * h * k / LABEL_LINE;
    sx = sy;
    width = (f32)FontGetMessageWidth(s) * sx;
    {
        /* (a centred word narrowed to fit keeps 14 of the remake's units clear at each end: its box is the card's
           whole opening, so a full-width word ran under the rim and the hand: the Gear page's "Important Things",
           r2d8a) */
        const f32 room = (x1 - x0) - (align == 0 && x1 - x0 > 56.0f * k ? 28.0f * k : 0.0f);
        if (room > 1.0f && width > room) {
            sx *= room / width;
            width = room;
        }
    }
    left = align < 0 ? x0 : align > 0 ? x1 - width : (x0 + x1 - width) / 2.0f;
    winFontInit();
    if (sdw) {
        winFontSet((Vec){left + 4.0f * k, (y0 + y1) / 2.0f + LABEL_LINE * sy / 2.0f - 4.0f * k, 0.0f},
                   (Vec){sx, sy, sy}, (GXColor){0x32, 0x32, 0x32, 0xFF}, "%s", s);
    }
    winFontSet((Vec){left, (y0 + y1) / 2.0f + LABEL_LINE * sy / 2.0f, 0.0f}, (Vec){sx, sy, sy},
               (GXColor){c[0], c[1], c[2], c[3]}, "%s", s);
}

/* picture which over page's bone's box */
void portRemakeMenuPic(int page, int which, const char* bone, float px) {
    f32 x0, y0, x1, y1;
    if (portRemakeMenuBox(page, bone, px, &x0, &y0, &x1, &y1)) {
        portRemakeMenuPicture(which, x0, y0, x1, y1);
    }
}

/* the Gear page (page 2) and the Badges page (page 3): their layouts there and all their pictures made */
static int menuPageOn(int page, int first, int last) {
    int i;
    if (gcLook("TTYD_REMAKE_GC_MENU") || !portRemakeTabsOn() || portRemakeLayout(kMenuFile[page]) == NULL) {
        return 0;
    }
    for (i = first; i <= last; i++) {
        if (!parlorReady(&sParlor[i])) {
            return 0;
        }
    }
    return 1;
}
int portRemakeItemPageOn(void) {
    return menuPageOn(2, 227, 240) && portRemakeLayout("ui/cmn/Btn_Select_Item.bfres.zst") != NULL;
}
int portRemakeBadgePageOn(void) {
    return menuPageOn(3, 240, 251) && portRemakeLayout("ui/cmn/Btn_Select_Badge.bfres.zst") != NULL &&
           portRemakeLayout("ui/menu/Badge_BP_On.bfres.zst") != NULL;
}

/* a unit's (a row's layout: rel, "ui/cmn/Btn_Select_Item.bfres.zst") bone's box in 2D units, the unit's origin (its
 * Ctrl) at (cx, cy), at the pages' scale; no shape: the bone's point. 0 when there is no such bone */
int portRemakeUnitBox(const char* rel, const char* bone, float cx, float cy, float* x0, float* y0, float* x1,
                      float* y1) {
    const PortRemakeLayout* l = portRemakeLayout(rel);
    f32 bx, by, sx = 1.0f, sy = 1.0f, a0 = 0.0f, b0 = 0.0f, a1 = 0.0f, b1 = 0.0f;
    const f32 k = tabK();
    if (l == NULL || !portRemakeLayoutBone(l, bone, &bx, &by)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    portRemakeLayoutBox(l, bone, &a0, &b0, &a1, &b1);
    *x0 = cx + (bx + a0 * sx) * k;
    *x1 = cx + (bx + a1 * sx) * k;
    *y0 = cy + (by + b0 * sy) * k;
    *y1 = cy + (by + b1 * sy) * k;
    return 1;
}

/* a unit's material's diffuse (RGBA) */
int portRemakeUnitColour(const char* rel, const char* material, unsigned char* rgba) {
    f32 v[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    int i, n = portRemakeLayoutParam(portRemakeLayout(rel), material, "diffuse", v, 4);
    if (n < 3) {
        return 0;
    }
    for (i = 0; i < 4; i++) {
        rgba[i] = (u8)(v[i] < 0.0f ? 0 : v[i] > 1.0f ? 255 : v[i] * 255.0f + 0.5f);
    }
    if (n < 4) {
        rgba[3] = 0xFF;
    }
    return 1;
}

/* picture which over a box in three parts: its ends (end of its width each side, kept at the picture's own shape
 * for the box's height) kept, its middle stretched (a button whose picture is narrower than its box) */
void portRemakeMenuPicture3(int which, float x0, float y0, float x1, float y1, float end) {
    f32 l, r, t, b, ew;
    ParlorWindow* pw;
    if (which < 0 || which > 55 || !parlorReady(&sParlor[200 + which])) {
        return;
    }
    pw = &sParlor[200 + which];
    l = x0 < x1 ? x0 : x1;
    r = x0 < x1 ? x1 : x0;
    t = y0 > y1 ? y0 : y1;
    b = y0 > y1 ? y1 : y0;
    ew = end * (f32)pw->w * (t - b) / (f32)pw->h;
    if (2.0f * ew > r - l) {
        ew = 0.5f * (r - l);
    }
    sheetQuad(pw, l, t, l + ew, b, 0.0f, end);
    sheetQuad(pw, l + ew, t, r - ew, b, end, 1.0f - end);
    sheetQuad(pw, r - ew, t, r, b, 1.0f - end, 1.0f);
}

/* text s in a box (x0..x1, y0..y1: 2D units), its letters h of the remake's units high, narrowed to fit, align -1
 * left, 0 middle, 1 right, in rgba (a dark shadow 4 right and 4 down when sdw) */
void portRemakeMenuBoxText(float x0, float y0, float x1, float y1, int align, float h, int sdw,
                           const unsigned char* rgba, const char* s) {
    f32 sy, sx, width, left;
    const f32 lo = y0 < y1 ? y0 : y1, hi = y0 < y1 ? y1 : y0, k = tabK();
    if (s == NULL || s[0] == '\0') {
        return;
    }
    sy = 0.8f * h * k / LABEL_LINE;
    sx = sy;
    width = (f32)FontGetMessageWidth(s) * sx;
    if (x1 - x0 > 1.0f && width > x1 - x0) {
        sx *= (x1 - x0) / width;
        width = x1 - x0;
    }
    left = align < 0 ? x0 : align > 0 ? x1 - width : (x0 + x1 - width) / 2.0f;
    winFontInit();
    if (sdw) {
        winFontSet((Vec){left + 4.0f * k, (lo + hi) / 2.0f + LABEL_LINE * sy / 2.0f - 4.0f * k, 0.0f},
                   (Vec){sx, sy, sy}, (GXColor){0x32, 0x32, 0x32, 0xFF}, "%s", s);
    }
    winFontSet((Vec){left, (lo + hi) / 2.0f + LABEL_LINE * sy / 2.0f, 0.0f}, (Vec){sx, sy, sy},
               (GXColor){rgba[0], rgba[1], rgba[2], rgba[3]}, "%s", s);
}

/* The Start menu's dimmed field behind the remake's pages (the remake's Fade_Thin_Black: ui/cmn/Fade's fade material, its
 * wait animation's opacity, in its diffuse), at share t of it (0-1: the menu coming in) */
void portRemakeMenuDim(float t) {
    const PortRemakeLayout* l = portRemakeLayout("ui/cmn/Fade.bfres.zst");
    f32 op = 0.0f, c[4] = {0.0f, 0.0f, 0.0f, 1.0f}, tx, ty, edge, hw;
    if (l == NULL || !portRemakeTabsOn() || !portRemakeLayoutMatAnim(l, "#hb9cbec4bd2ab00dd", "#h739a32fb79ab8607", "opacity", 0,
                                                                     0.0f, &op)) {
        return;
    }
    portRemakeLayoutParam(l, "#h739a32fb79ab8607", "diffuse", c, 4);
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    portHudSplitPlace(&tx, &ty, &edge);
    hw = 330.0f * (edge < 1.0f ? 1.0f : edge);
    sheetState(&sParlor[136]);
    GXSetTevColor(GX_TEVREG0, (GXColor){(u8)(c[0] * 255.0f), (u8)(c[1] * 255.0f), (u8)(c[2] * 255.0f),
                                        (u8)(op * t * 255.0f)});
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_C0);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_A0);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-hw, 250.0f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-hw, -250.0f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(hw, -250.0f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(hw, 250.0f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}
