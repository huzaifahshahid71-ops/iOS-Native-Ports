/* Remake mode, 2D: the battle command menu and the item get, in the remake's own layouts (docs/REMAKE_ICONS.md).
 *
 * Every place, box and motion here is read at run time from the player's own remake files through the layout reader
 * (port/include/port/remake_layout.h): ui/battle's main button (a command's round button and the chosen one's balloon),
 * sub button (a list row), Command_Layout (the rows' pitch, the help balloon's place), command help (the help
 * balloon), scroll arrows, and ui/cmn Info_GetItem (the name plate) and Info_GetItem_Icon (the burst behind the item).
 * The pictures are the remake set's own (remake_ui_table.inc "battle 2D" rows, kUiOwn, made at Prepare from the same
 * files). Nothing of the remake's is kept outside memory.
 *
 * What stays the game's: the ring's motion, its centre and the order of its commands (battle_menu_disp.c), the list's
 * rows, cursor and scrolling (so the mouse, touch and keys pick the same rows), the words and numbers (drawn by the
 * game in its font over these pictures), the item's own icon. The remake's draw order (which bones it shows when) is
 * ported from its code and its visibility tracks: a command not chosen is its round button with its icon; the chosen
 * one is the balloon with its name and its icon at the balloon's left (its select animation's Icon place).
 *
 * Each part turns back to the GameCube's look alone (for comparing): TTYD_REMAKE_GC_CMDMENU (ring, rows, help, scroll
 * arrows), TTYD_REMAKE_GC_GETITEM (the item get). */
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include "driver/camdrv.h"
#include "driver/icondrv.h"

#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/hud.h"

#include <dolphin/gx.h>
#include <dolphin/os.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* the 2D camera's units for one of the remake's (its screen is 1080 high, the game's 480) */
#define REMAKE_K (480.0f / 1080.0f)

/* The remake's command ring: its buttons go round an ellipse of these half axes in the remake's
 * units, the front one lowest. Ported from its code (two constants of the ring's motion, not a layout); the game's
 * ring keeps its own motion, and only its height follows (its width is the remake's already: 180 x K = 80). */
#define RING_RX 180.0f
#define RING_RY 101.25f

/* The list's layout (Command_Layout: the rows, the finger, the scroll arrows, the chosen command's waiting place) is
 * the remake's whole 1920-wide screen: drawn so its width fits the game's picture (304 x the frame's edge across
 * 960 remake units, as the status bar and the Start menu's tabs), never past the remake's own size (REMAKE_K). */
static f32 listK(void) {
    f32 tx, ty, edge = 1.0f, k;
    portHudSplitPlace(&tx, &ty, &edge);
    if (edge < 1.0f) {
        edge = 1.0f;
    }
    k = 304.0f * edge / 960.0f;
    return k > REMAKE_K ? REMAKE_K : k;
}

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

/* ---- the set's pictures ---- */

typedef struct {
    const char* name; /* the set's own picture (remake_ui_table.inc kUiOwn) */
    int w, h;         /* asked of the set (about half the remake's, whole 4 x 4 blocks) */
    u8* tex;          /* GX RGBA8, 32-aligned in mem */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} Pic;

enum {
    P_DISC, P_BALLOON,
    P_ROW1, P_ROW2, P_ROW3, P_ROWOFF1, P_ROWOFF2,
    P_ROWSEL1, P_ROWSEL2, P_ROWSEL3, P_ROWSELOFF1, P_ROWSELOFF2, P_ROWGLOW, P_ROWSHADOW,
    P_EXPLAIN, P_SCROLL_UP, P_SCROLL_DOWN,
    P_NAME_ITEM, P_NAME_BADGE,
    P_BURST_ITEM, P_BURST_BADGE, P_BURST_KEY, P_BURST_MAP, P_BURST_SHINE, P_BURST_STAR,
    P_FINGER,
    P_COUNT
};

static Pic sPic[P_COUNT] = {
    [P_DISC] = {"cmd_disc", 100, 100},
    [P_BALLOON] = {"cmd_balloon", 192, 120},
    [P_ROW1] = {"cmd_row1", 412, 40},
    [P_ROW2] = {"cmd_row2", 412, 40},
    [P_ROW3] = {"cmd_row3", 412, 40},
    [P_ROWOFF1] = {"cmd_rowoff1", 412, 40},
    [P_ROWOFF2] = {"cmd_rowoff2", 412, 40},
    [P_ROWSEL1] = {"cmd_rowsel1", 412, 40},
    [P_ROWSEL2] = {"cmd_rowsel2", 412, 40},
    [P_ROWSEL3] = {"cmd_rowsel3", 412, 40},
    [P_ROWSELOFF1] = {"cmd_rowseloff1", 412, 40},
    [P_ROWSELOFF2] = {"cmd_rowseloff2", 412, 40},
    [P_ROWGLOW] = {"cmd_rowglow", 412, 40},
    [P_ROWSHADOW] = {"cmd_rowshadow", 420, 76},
    [P_EXPLAIN] = {"cmd_explain", 540, 120},
    [P_SCROLL_UP] = {"cmd_scroll_up", 72, 44},
    [P_SCROLL_DOWN] = {"cmd_scroll_down", 72, 44},
    [P_NAME_ITEM] = {"get_name_item", 508, 76},
    [P_NAME_BADGE] = {"get_name_badge", 568, 76},
    [P_BURST_ITEM] = {"get_burst_item", 184, 184},
    [P_BURST_BADGE] = {"get_burst_badge", 184, 184},
    [P_BURST_KEY] = {"get_burst_key", 184, 184},
    [P_BURST_MAP] = {"get_burst_map", 184, 184},
    [P_BURST_SHINE] = {"get_burst_shine", 184, 184},
    [P_BURST_STAR] = {"get_burst_star", 184, 184},
    /* (the choice window's finger: the same picture the remake's list points with) */
    [P_FINGER] = {"sel_finger", 108, 100},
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
    Pic* pc = &sPic[i];
    if (pc->generation != portRemakeUiGeneration()) {
        pc->generation = portRemakeUiGeneration();
        if (pc->state == 1) {
            GXInvalidateTexAll();
        }
        pc->state = 0;
    }
    if (pc->state == 0) {
        const size_t bytes = (size_t)pc->w * (size_t)pc->h * 4;
        unsigned char* rgba = (unsigned char*)malloc(bytes);
        pc->state = -1;
        if (pc->mem == NULL) {
            pc->mem = malloc(bytes + 32);
            pc->tex = pc->mem != NULL ? (u8*)(((size_t)pc->mem + 31) & ~(size_t)31) : NULL;
        }
        if (rgba != NULL && pc->tex != NULL && portRemakeUiOwn(pc->name, pc->w, pc->h, rgba)) {
            toRgba8(rgba, pc->w, pc->h, pc->tex);
            GXInitTexObj(&pc->obj, pc->tex, (u16)pc->w, (u16)pc->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pc->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pc->state = 1;
        }
        free(rgba);
    }
    return pc->state == 1;
}

/* the picture drawn through mtx (already times the 2D camera's view), times colour k; additive adds it on */
static void picState(int i, Mtx mtx, GXColor k, int additive) {
    GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, additive ? GX_BL_ONE : GX_BL_INVSRCALPHA, GX_LO_CLEAR);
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
    GXLoadPosMtxImm(mtx, 0);
    GXSetCurrentMtx(0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
}

/* picture i over the box x0..x1, y0..y1 (y up) in mtx's units */
static void picBox(int i, Mtx mtx, f32 x0, f32 y0, f32 x1, f32 y1, GXColor k, int additive);

/* One quad of picture i showing only its rows v0..v1 (0 its top) */
static void picQuadV(f32 x0, f32 y0, f32 x1, f32 y1, f32 v0, f32 v1) {
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, v0);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, v1);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, v1);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, v0);
}

/* Picture i drawn at its own height (y1 - y0) and grown upward by grow (its bottom stays): the top and bottom halves keep their
 * scale and the body's middle rows extend across the added height, so the border and corners never stretch */
static void picBoxGrow(int i, Mtx mtx, f32 x0, f32 y0, f32 x1, f32 y1, f32 grow, GXColor k) {
    f32 h = y1 - y0;
    f32 mid;
    if (!picReady(i) || x1 <= x0 || h <= 0.0f || k.a == 0) {
        return;
    }
    if (grow <= 0.0f) {
        picBox(i, mtx, x0, y0, x1, y1, k, 0);
        return;
    }
    picState(i, mtx, k, 0);
    {
        static f32 sLogged;
        if (grow != sLogged) {
            sLogged = grow;
            printf("[remake help] balloon %.0f taller: top and bottom at scale, body extended\n", grow);
        }
    }
    mid = y0 + h * 0.5f;
    picQuadV(x0, mid + grow, x1, y1 + grow, 0.0f, 0.49f);
    picQuadV(x0, mid, x1, mid + grow, 0.49f, 0.51f);
    picQuadV(x0, y0, x1, mid, 0.51f, 1.0f);
}

static void picBox(int i, Mtx mtx, f32 x0, f32 y0, f32 x1, f32 y1, GXColor k, int additive) {
    if (!picReady(i) || x1 <= x0 || y1 <= y0 || k.a == 0) {
        return;
    }
    picState(i, mtx, k, additive);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
}

/* the box of bone's first shape in the layout's units, where the bone stands (rest pose, its scale applied),
 * moved by (dx, dy): 1 found */
static int boneBox(const PortRemakeLayout* l, const char* bone, f32 dx, f32 dy, f32 box[4]) {
    f32 x, y, sx = 1.0f, sy = 1.0f, x0, y0, x1, y1;
    if (l == NULL || !portRemakeLayoutBone(l, bone, &x, &y) || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0;
    }
    portRemakeLayoutScale(l, bone, &sx, &sy);
    box[0] = x + dx + x0 * sx;
    box[1] = y + dy + y0 * sy;
    box[2] = x + dx + x1 * sx;
    box[3] = y + dy + y1 * sy;
    return 1;
}

static u8 clampU8(f32 v) {
    return (u8)(v < 0.0f ? 0 : v > 255.0f ? 255 : (int)(v + 0.5f));
}

/* ---- the command menu ---- */

static int cmdOn(void) {
    return !gcLook("TTYD_REMAKE_GC_CMDMENU") && portRemakeUiHasNamed("cmd_disc") && portRemakeUiHasNamed("cmd_row1");
}

int portRemakeCmdOn(void) {
    return cmdOn();
}

float portRemakeCmdRingHeight(float gcHalf) {
    if (!cmdOn()) {
        return gcHalf;
    }
    return RING_RY * REMAKE_K;
}

/* The main button's layout, its places relative to the button's root bone in the remake's units */
static struct {
    int state; /* 0 not read, 1 read, -1 not there */
    int generation;
    const PortRemakeLayout* l;
    f32 circle[4], balloon[4];
    f32 iconX, iconY, iconSize;       /* a command not chosen: its icon's middle and width */
    f32 selIconX, selIconY;            /* the chosen one's (its select animation's) */
    f32 textX, textY, textW;           /* the chosen one's name (its text pane) */
    int defaultFrames;                 /* the default animation: the button's size by its place round the ring */
} sBtn;

static int btnRead(void) {
    if (sBtn.generation != portRemakeUiGeneration()) {
        sBtn.generation = portRemakeUiGeneration();
        sBtn.state = 0;
    }
    if (sBtn.state == 0) {
        const PortRemakeLayout* l = portRemakeLayout("ui/battle/#ha9315615eaa5caf5.bfres.zst");
        f32 rx, ry, x, y, sx = 1.0f, sy = 1.0f, x0, y0, x1, y1, ax, ay;
        sBtn.state = -1;
        if (l != NULL && portRemakeLayoutBone(l, "#ha9315615eaa5caf5", &rx, &ry) &&
            boneBox(l, "#hb114f56a37d9f65c", -rx, -ry, sBtn.circle) && boneBox(l, "#hbbb78c53c4bafbaf", -rx, -ry, sBtn.balloon) &&
            portRemakeLayoutBone(l, "Icon", &x, &y) && portRemakeLayoutBox(l, "Icon", &x0, &y0, &x1, &y1) &&
            portRemakeLayoutBone(l, "#h42bdc1d383408bea", &sBtn.textX, &sBtn.textY) &&
            portRemakeLayoutBox(l, "#h42bdc1d383408bea", &ax, NULL, &ay, NULL) &&
            portRemakeLayoutAnim(l, "#hd80f06cd0c22e4c6", "Icon", 7, 0.0f, &sBtn.selIconX) &&
            portRemakeLayoutAnim(l, "#hd80f06cd0c22e4c6", "Icon", 8, 0.0f, &sBtn.selIconY)) {
            portRemakeLayoutScale(l, "Icon", &sx, &sy);
            sBtn.l = l;
            sBtn.iconX = x - rx;
            sBtn.iconY = y - ry;
            sBtn.iconSize = (x1 - x0) * sx;
            sBtn.textX -= rx;
            sBtn.textY -= ry;
            sBtn.textW = ay - ax;
            sBtn.defaultFrames = portRemakeLayoutAnimFrames(l, "#h57919584a57597e3");
            sBtn.state = 1;
        }
    }
    return sBtn.state == 1;
}

/* the game's icon, its middle at (x, y) of m (no camera), size wide */
static void iconAt(Mtx m, f32 x, f32 y, f32 size, u16 icon, int enabled, u8 shade, u8 alpha) {
    u16 w = 0, h = 0;
    f32 sc;
    Mtx t, s, out;
    iconGetWidthHight(&w, &h, icon);
    if (w == 0 || h == 0) {
        return;
    }
    sc = size / (f32)(w > h ? w : h);
    /* (the icon draws up from its place, centred across) */
    PSMTXTrans(t, x, y - 0.5f * sc * (f32)h, 0.0f);
    PSMTXScale(s, sc, sc, 1.0f);
    PSMTXConcat(m, t, out);
    PSMTXConcat(out, s, out);
    iconDispGxCol(out, ICON_DISP_2D | (enabled ? 0 : ICON_FLAG_GRAYSCALE), icon, (GXColor){shade, shade, shade, alpha});
}

int portRemakeCmdButtonDisp(float (*m)[4], float turn, float depth, int chosen, int enabled, int icon,
                            const char* name, float move01) {
    Mtx rot, t, s, base, view;
    f32 size = 1.0f, k, io = 1.0f;
    GXColor col;
    int frames;
    if (!cmdOn() || !btnRead() || !picReady(chosen ? P_BALLOON : P_DISC)) {
        return 0;
    }
    /* on its way to Lct_Btn_Main_Moved: its move animation's IO scale (its little squash as it goes) */
    if (move01 >= 0.0f && move01 < 1.0f && (frames = portRemakeLayoutAnimFrames(sBtn.l, "#h4cfdca3303f3cecb")) > 0) {
        portRemakeLayoutAnim(sBtn.l, "#h4cfdca3303f3cecb", "IO", 0, move01 * (f32)frames, &io);
    }
    if (depth < 0.0f) {
        depth = 0.0f;
    } else if (depth > 1.0f) {
        depth = 1.0f;
    }
    /* the button's size by its place round the ring: the default animation's scale at its depth (front 0, back 1) */
    if (sBtn.defaultFrames > 0) {
        portRemakeLayoutAnim(sBtn.l, "#h57919584a57597e3", "#ha9315615eaa5caf5", 0, depth * (f32)sBtn.defaultFrames, &size);
    }
    if (chosen) {
        size = 1.0f;
    }
    /* (the waiting one, on its way and parked, takes the list's size: Command_Layout's place) */
    k = (move01 >= 0.0f ? REMAKE_K + (listK() - REMAKE_K) * (move01 > 1.0f ? 1.0f : move01) : REMAKE_K) * size * io;
    /* the game's button stands on (0, 20) of its matrix (its disc's middle). The game turns it about y as it comes
     * and goes; the remake's buttons never turn (their In/Out/Move are scales), so its words never read backwards */
    (void)turn;
    PSMTXIdentity(rot);
    PSMTXTrans(t, 0.0f, 20.0f, 0.0f);
    PSMTXScale(s, k, k, 1.0f);
    PSMTXConcat(m, rot, base);
    PSMTXConcat(base, t, base);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, base, view);
    PSMTXConcat(view, s, view);
    col = enabled ? (GXColor){0xFF, 0xFF, 0xFF, 0xFF} : (GXColor){0xB4, 0xB4, 0xB4, 0xFF};
    if (chosen) {
        Mtx tm, ts;
        f32 w, fs;
        picBox(P_BALLOON, view, sBtn.balloon[0], sBtn.balloon[1], sBtn.balloon[2], sBtn.balloon[3], col, 0);
        iconAt(base, sBtn.selIconX * k, sBtn.selIconY * k, sBtn.iconSize * k, (u16)icon, enabled, 0xFF, 0xFF);
        if (name != NULL && name[0] != 0) {
            /* the name in the balloon's text box, the game's 0.9 squeezed to fit its width */
            w = (f32)FontGetMessageWidth(name);
            fs = 0.9f;
            if (w * fs > sBtn.textW * k) {
                fs = sBtn.textW * k / w;
            }
            PSMTXTrans(tm, sBtn.textX * k, sBtn.textY * k + 13.0f * fs, 0.0f);
            PSMTXScale(ts, fs, 0.9f, 0.9f);
            PSMTXConcat(base, tm, tm);
            PSMTXConcat(tm, ts, tm);
            FontDrawStart();
            FontDrawColor(enabled ? (GXColor){0x00, 0x00, 0x00, 0xFF} : (GXColor){0x80, 0x80, 0x80, 0xFF});
            FontDrawStringCenterMtx(tm, (const s8*)name);
        }
    } else {
        picBox(P_DISC, view, sBtn.circle[0], sBtn.circle[1], sBtn.circle[2], sBtn.circle[3], col, 0);
        iconAt(base, sBtn.iconX * k, sBtn.iconY * k, sBtn.iconSize * k, (u16)icon, enabled, 0xFF, 0xFF);
    }
    return 1;
}

int portRemakeCmdButtonRect(int chosen, float* halfW, float* halfH, float* centreY) {
    const f32* b;
    if (!cmdOn() || !btnRead()) {
        return 0;
    }
    b = chosen ? sBtn.balloon : sBtn.circle;
    *halfW = 0.5f * (b[2] - b[0]) * REMAKE_K;
    *halfH = 0.5f * (b[3] - b[1]) * REMAKE_K;
    /* (the button's root stands on (0, 20) of the game's matrix, which stands on the game's place) */
    *centreY = 20.0f + 0.5f * (b[1] + b[3]) * REMAKE_K;
    return 1;
}

/* Where the chosen command waits while its list is up (the ring's first state: Command_Layout's
 * Lct_Btn_Main_Moved, eased there from the ring), in the 2D camera's units */
int portRemakeCmdMovedPlace(float* x, float* y) {
    const PortRemakeLayout* c;
    f32 mx, my;
    if (!cmdOn()) {
        return 0;
    }
    c = portRemakeLayout("ui/battle/Command_Layout.bfres.zst");
    if (c == NULL || !portRemakeLayoutBone(c, "Lct_Btn_Main_Moved", &mx, &my)) {
        return 0;
    }
    *x = mx * listK();
    *y = my * listK();
    return 1;
}

/* A list row (the sub button, rows Command_Layout Lct_Btn_Sub1/2 apart) */
static struct {
    int state;
    int generation;
    f32 row[4], shadow[4], glow[4];
    f32 iconX, textX, pointX; /* the icon's middle, the name's left, the cost's right */
    f32 unit;                 /* the game's units for one of the remake's: the game's row pitch / the remake's */
    f32 listX, listY, pitch;  /* the top row's middle (Lct_Btn_Sub1) and the rows' pitch, the remake's units */
    f32 cursorX;              /* the finger's place on a row (Lct_C_), from the row's middle */
} sRow;

static int rowRead(void) {
    if (sRow.generation != portRemakeUiGeneration()) {
        sRow.generation = portRemakeUiGeneration();
        sRow.state = 0;
    }
    if (sRow.state == 0) {
        const PortRemakeLayout* l = portRemakeLayout("ui/battle/#hfed0eb6b8e04938a.bfres.zst");
        const PortRemakeLayout* c = portRemakeLayout("ui/battle/Command_Layout.bfres.zst");
        f32 rx, ry, x1, y1, y2, ix, tx, px, cx;
        sRow.state = -1;
        if (l != NULL && c != NULL && portRemakeLayoutBone(l, "#hfed0eb6b8e04938a", &rx, &ry) &&
            boneBox(l, "#h4f2a2c59a91fbfdc", -rx, -ry, sRow.row) &&
            boneBox(l, "#h10093ceb6b0cb192", -rx, -ry, sRow.shadow) &&
            boneBox(l, "#h987feb601e16ab77", -rx, -ry, sRow.glow) && portRemakeLayoutBone(l, "Icon", &ix, NULL) &&
            portRemakeLayoutBone(l, "#hafb5ddaada63dc0d", &tx, NULL) && portRemakeLayoutBone(l, "#hd6d542e3ac1059c6", &px, NULL) &&
            portRemakeLayoutBone(l, "Lct_C_", &cx, NULL) &&
            portRemakeLayoutBone(c, "Lct_Btn_Sub1", &x1, &y1) && portRemakeLayoutBone(c, "#h66b627b66a00abc4", NULL, &y2) &&
            y1 - y2 > 1.0f) {
            /* the game's rows are 24 apart: the remake's row at the size that keeps its own pitch */
            sRow.unit = 24.0f / (y1 - y2);
            sRow.iconX = (ix - rx) * sRow.unit;
            sRow.textX = (tx - rx) * sRow.unit;
            sRow.pointX = (px - rx) * sRow.unit;
            sRow.listX = x1;
            sRow.listY = y1;
            sRow.pitch = y1 - y2;
            sRow.cursorX = cx - rx;
            sRow.state = 1;
        }
    }
    return sRow.state == 1;
}

float portRemakeCmdRowX(int what, float gcX) {
    if (!cmdOn() || !rowRead()) {
        return gcX;
    }
    switch (what) {
        case 0: /* the icon (the game's place is its middle across) */
            return sRow.iconX;
        case 1:
            return sRow.textX;
        default:
            return gcX;
    }
}

int portRemakeCmdRowDisp(float (*m)[4], int kind, int chosen, int enabled, int alpha) {
    Mtx t, s, view;
    GXColor white;
    int pic;
    f32 u, pulse;
    if (!cmdOn() || !rowRead()) {
        return 0;
    }
    /* kind: 0 a plain row, 1 an FP cost (the remake's orange end), 2 a Star Power cost (its blue end) */
    if (kind < 0 || kind > 2) {
        kind = 0;
    }
    if (chosen) {
        pic = enabled ? P_ROWSEL1 + kind : (kind ? P_ROWSELOFF2 : P_ROWSELOFF1);
    } else {
        pic = enabled ? P_ROW1 + kind : (kind ? P_ROWOFF2 : P_ROWOFF1);
    }
    if (!picReady(pic)) {
        return 0;
    }
    u = sRow.unit;
    /* the game's row spans y 0..24 of its matrix: the remake's row on its middle */
    PSMTXTrans(t, 0.0f, 12.0f, 0.0f);
    PSMTXScale(s, u, u, 1.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, view);
    PSMTXConcat(view, t, view);
    PSMTXConcat(view, s, view);
    white = (GXColor){0xFF, 0xFF, 0xFF, clampU8((f32)alpha)};
    if (chosen) {
        /* the chosen row lifts off its shadow, a glow round it breathing (a second each way) */
        pulse = 0.5f + 0.5f * (f32)sin((f32)(gp != NULL ? gp->retraceCount : 0) * 3.14159265f / 60.0f);
        picBox(P_ROWSHADOW, view, sRow.shadow[0], sRow.shadow[1], sRow.shadow[2], sRow.shadow[3],
               (GXColor){0xFF, 0xFF, 0xFF, clampU8(0.6f * (f32)alpha)}, 0);
        picBox(P_ROWGLOW, view, sRow.glow[0], sRow.glow[1], sRow.glow[2], sRow.glow[3],
               (GXColor){0xFF, 0xFF, 0xFF, clampU8((0.35f + 0.65f * pulse) * (f32)alpha)}, 0);
    }
    picBox(pic, view, sRow.row[0], sRow.row[1], sRow.row[2], sRow.row[3], white, 0);
    return 1;
}

/* The list in the remake's place: row i's middle at Lct_Btn_Sub1 less i pitches, moved up by the
 * scroll's fraction of a pitch; each row grows in with Btn_Sub_In. m gets the game's row matrix (its local units
 * the game's: the row's y 0..24, so the game's words and numbers land on the remake's row), rect the row on screen
 * (x0, y0, x1, y1, y up) for the mouse and touch. in01: the row's way in (0 starting, 1 in). */
int portRemakeCmdRowPlace(int i, float frac, float in01, float (*m)[4], float rect[4]) {
    const PortRemakeLayout* l;
    Mtx t, s, c;
    f32 cy, k, K, pop = 1.0f;
    int frames;
    if (!cmdOn() || !rowRead()) {
        return 0;
    }
    l = portRemakeLayout("ui/battle/#hfed0eb6b8e04938a.bfres.zst");
    frames = l != NULL ? portRemakeLayoutAnimFrames(l, "Btn_Sub_In") : -1;
    if (frames > 0 && in01 < 1.0f) {
        portRemakeLayoutAnim(l, "Btn_Sub_In", "#hfed0eb6b8e04938a", 0, (in01 < 0.0f ? 0.0f : in01) * (f32)frames, &pop);
    }
    K = listK();
    cy = (sRow.listY - sRow.pitch * (f32)i + sRow.pitch * frac) * K;
    k = sRow.pitch * K / 24.0f; /* the game's units on the remake's row */
    PSMTXTrans(t, sRow.listX * K, cy, 0.0f);
    PSMTXScale(s, k * pop, k * pop, 1.0f);
    PSMTXTrans(c, 0.0f, -12.0f, 0.0f);
    PSMTXConcat(t, s, m);
    PSMTXConcat(m, c, m);
    if (rect != NULL) {
        rect[0] = (sRow.listX + sRow.row[0]) * K;
        rect[2] = (sRow.listX + sRow.row[2]) * K;
        rect[1] = cy - 0.5f * sRow.pitch * K;
        rect[3] = cy + 0.5f * sRow.pitch * K;
    }
    return 1;
}

/* the list's way in: frames since a list was first drawn (the finger's slide, the list's way-in animation) */
static const void* sListWho;
static u32 sListLast;
static int sListAge;

/* The finger (the remake's finger cursor, the set's "sel_finger") on visible row n, at the row's Lct_C_,
 * sliding in from the left as the list's way-in animation moves it, poking as the finger's loop */
int portRemakeCmdFingerDisp(const void* list, int n) {
    const PortRemakeLayout* c;
    const PortRemakeLayout* f;
    const u32 now = gp != NULL ? gp->retraceCount : 0;
    f32 b[4], io, ioEnd, poke = 0.0f, x, y, K;
    int frames;
    if (!cmdOn() || !rowRead() || !picReady(P_FINGER)) {
        return 0;
    }
    c = portRemakeLayout("ui/battle/Command_Layout.bfres.zst");
    f = portRemakeLayout("ui/cmn/#hdef4d70a4b72ea08.bfres.zst");
    if (c == NULL || f == NULL || !boneBox(f, "#h59d9734320c6cd12", 0.0f, 0.0f, b)) {
        return 0;
    }
    if (list != sListWho || now - sListLast > 2) {
        sListWho = list;
        sListAge = 0;
    } else if (now != sListLast) {
        sListAge += (int)(now - sListLast);
    }
    sListLast = now;
    io = ioEnd = 0.0f;
    frames = portRemakeLayoutAnimFrames(c, "#h1e2ded1478404817");
    if (frames > 0 &&
        portRemakeLayoutAnim(c, "#h1e2ded1478404817", "#h70a462d1c86eea83", 7, (f32)frames, &ioEnd)) {
        portRemakeLayoutAnim(c, "#h1e2ded1478404817", "#h70a462d1c86eea83", 7,
                             (f32)(sListAge < frames ? sListAge : frames), &io);
    }
    frames = portRemakeLayoutAnimFrames(f, "#ha22fb36b5f32b5db");
    if (frames > 0) {
        portRemakeLayoutAnim(f, "#ha22fb36b5f32b5db", "Lct", 7, (f32)(sListAge % frames), &poke);
    }
    K = listK();
    x = (sRow.listX + sRow.cursorX + (io - ioEnd) + poke) * K;
    y = (sRow.listY - sRow.pitch * (f32)n) * K;
    picBox(P_FINGER, camGetPtr(CAMERA_2D)->view, x + b[0] * K, y + b[1] * K, x + b[2] * K, y + b[3] * K,
           (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0);
    return 1;
}

/* The help balloon (the command help at Command_Layout's help place) */
static struct {
    int state;
    int generation;
    f32 box[4];  /* the balloon, the game's units */
    f32 textX, textY;
} sHelp;

static int helpRead(void) {
    if (sHelp.generation != portRemakeUiGeneration()) {
        sHelp.generation = portRemakeUiGeneration();
        sHelp.state = 0;
    }
    if (sHelp.state == 0) {
        const PortRemakeLayout* e = portRemakeLayout("ui/battle/#h0233db853f7fc89e.bfres.zst");
        const PortRemakeLayout* c = portRemakeLayout("ui/battle/Command_Layout.bfres.zst");
        f32 lx, ly, tx, ty, b[4];
        sHelp.state = -1;
        if (e != NULL && c != NULL && portRemakeLayoutBone(c, "#h27afca4e3328ec88", &lx, &ly) &&
            boneBox(e, "#h0b207f2cdd0853d3", lx, ly, b) && portRemakeLayoutBone(e, "#hed8ea7da2fa7bee2", &tx, &ty)) {
            sHelp.box[0] = b[0] * REMAKE_K;
            sHelp.box[1] = b[1] * REMAKE_K;
            sHelp.box[2] = b[2] * REMAKE_K;
            sHelp.box[3] = b[3] * REMAKE_K;
            /* (the text box's top left) */
            sHelp.textX = (lx + tx) * REMAKE_K;
            sHelp.textY = (ly + ty) * REMAKE_K;
            sHelp.state = 1;
        }
    }
    return sHelp.state == 1;
}

int portRemakeCmdHelpPlace(float* x, float* y) {
    if (!cmdOn() || !helpRead() || !picReady(P_EXPLAIN)) {
        return 0;
    }
    /* the game writes its lines from (x + 20, y - 4) */
    *x = sHelp.textX - 20.0f;
    *y = sHelp.textY + 4.0f;
    return 1;
}

/* Exact numbers' line: the balloon's top this much higher (portRemakeCmdHelpGrow) */
static f32 sHelpGrow;

void portRemakeCmdHelpGrow(float h) {
    sHelpGrow = h > 0.0f ? h : 0.0f;
}

int portRemakeCmdHelpDisp(void) {
    if (!cmdOn() || !helpRead()) {
        return 0;
    }
    /* (box[1] its bottom: y0 under y1); a longer help extends the body, never scales the whole balloon */
    picBoxGrow(P_EXPLAIN, camGetPtr(CAMERA_2D)->view, sHelp.box[0], sHelp.box[1], sHelp.box[2], sHelp.box[3], sHelpGrow,
               (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    return picReady(P_EXPLAIN);
}

/* The list's scroll arrows (the up and down arrows' boxes, at the rows' size) */
int portRemakeCmdScrollDisp(int up) {
    const PortRemakeLayout* l;
    const PortRemakeLayout* c;
    f32 b[4], ax, ay, bob = 0.0f, K;
    int frames;
    if (!cmdOn() || !rowRead() || !picReady(up ? P_SCROLL_UP : P_SCROLL_DOWN)) {
        return 0;
    }
    l = portRemakeLayout("ui/battle/#ha9cb2f0c974a6632.bfres.zst");
    c = portRemakeLayout("ui/battle/Command_Layout.bfres.zst");
    if (l == NULL || c == NULL || !portRemakeLayoutBone(c, "#h30b769dead2fe3e9", &ax, &ay) ||
        !boneBox(l, up ? "#h92a65ccb6dc792ce" : "#h2cf42e0537e3d797", ax, ay, b)) {
        return 0;
    }
    /* the arrows' loop: each arrow bobs away from the list and back */
    frames = portRemakeLayoutAnimFrames(l, "#h2855449720bae5fd");
    if (frames > 0) {
        portRemakeLayoutAnim(l, "#h2855449720bae5fd", up ? "Up" : "Down", 8,
                             (f32)((gp != NULL ? gp->retraceCount : 0) % (u32)frames), &bob);
    }
    K = listK();
    picBox(up ? P_SCROLL_UP : P_SCROLL_DOWN, camGetPtr(CAMERA_2D)->view, b[0] * K, (b[1] + bob) * K, b[2] * K,
           (b[3] + bob) * K, (GXColor){0xFF, 0xFF, 0xFF, 0xFF}, 0);
    return 1;
}

/* ---- the item get ---- */

static int getOn(void) {
    return !gcLook("TTYD_REMAKE_GC_GETITEM") && portRemakeUiHasNamed("get_name_item");
}

int portRemakeGetItemOn(void) {
    return getOn();
}

/* the In animations run on the window's age: frames since it was first drawn */
static const void* sGetWho;
static u32 sGetLast;
static int sGetAge;

static int getAge(const void* who) {
    const u32 now = gp != NULL ? gp->retraceCount : 0;
    if (who != sGetWho || now - sGetLast > 2) {
        sGetWho = who;
        sGetAge = 0;
    } else if (now != sGetLast) {
        sGetAge += (int)(now - sGetLast);
    }
    sGetLast = now;
    return sGetAge;
}

/* one value of an In animation at age (its end's after it ends); fallback where it has none */
static f32 animAt(const PortRemakeLayout* l, const char* anim, const char* bone, int value, int age, f32 fallback) {
    f32 v;
    int n = portRemakeLayoutAnimFrames(l, anim);
    f32 f = (f32)age;
    if (n >= 0 && f > (f32)n) {
        f = (f32)n;
    }
    if (n < 0 || !portRemakeLayoutAnim(l, anim, bone, value, f, &v)) {
        return fallback;
    }
    return v;
}

int portRemakeGetItemDisp(const void* who, int badge, int alpha, float textW, int lines, float* textTop) {
    const PortRemakeLayout* l;
    f32 b[4], ty, sx, sy, cx, cy, grow, half;
    Mtx t, s, view;
    int pic = badge ? P_NAME_BADGE : P_NAME_ITEM;
    int age;
    if (!getOn() || !picReady(pic)) {
        return 0;
    }
    l = portRemakeLayout("ui/cmn/Info_GetItem.bfres.zst");
    if (l == NULL || !boneBox(l, badge ? "#hd1d638f1cd83cc7a" : "#h5a269c73659e34fc", 0.0f, 0.0f, b) ||
        !portRemakeLayoutBone(l, "Txt_Name", NULL, &ty)) {
        return 0;
    }
    age = getAge(who);
    sx = animAt(l, "#h92c9ae7b9ceca735", "IO", 0, age, 1.0f);
    sy = animAt(l, "#h92c9ae7b9ceca735", "IO", 1, age, sx);
    cx = 0.5f * (b[0] + b[2]) * REMAKE_K;
    cy = 0.5f * (b[1] + b[3]) * REMAKE_K;
    /* a name wider than the plate's text box widens the plate (its ends kept by the stretch's few pixels) */
    half = 0.5f * (b[2] - b[0]) * REMAKE_K;
    grow = textW + 40.0f > 2.0f * half ? (textW + 40.0f) / (2.0f * half) : 1.0f;
    PSMTXTrans(t, cx, cy, 0.0f);
    PSMTXScale(s, sx * grow, sy, 1.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, t, view);
    PSMTXConcat(view, s, view);
    picBox(pic, view, (b[0] * REMAKE_K) - cx, (b[1] * REMAKE_K) - cy, (b[2] * REMAKE_K) - cx,
           (b[3] * REMAKE_K) - cy, (GXColor){0xFF, 0xFF, 0xFF, clampU8((f32)alpha)}, 0);
    if (textTop != NULL) {
        /* the game's lines (24 apart) centred on the remake's text line */
        *textTop = ty * REMAKE_K + 12.0f * (f32)(lines > 0 ? lines : 1);
    }
    return sx >= 0.98f && sy >= 0.98f;
}

int portRemakeGetItemIconDisp(const void* who, int kind, float x, float y, int icon, int alpha) {
    static const int kBurst[6] = {P_BURST_ITEM, P_BURST_BADGE, P_BURST_KEY, P_BURST_MAP, P_BURST_SHINE, P_BURST_STAR};
    static const char* const kBone[6] = {"#h027f102cc60560c6", "#h6c1455d241ee8438", "#hd51fd3e334d5a663", "#h2c4aeb6089b2cbb1", "#h84eae2995804d44c",
                                         "#hde9c39264caa8be9"};
    static const char* const kType[6] = {"#h41c7b4178957394e", "#h67257650e159ab70",
                                         "#h01b653c641ce779b", "#h1e090abe0f06beb9",
                                         "#h35eb92941d1fa5d4", "#h9b27a8dd587cdf71"};
    const PortRemakeLayout* l;
    f32 io[2], ms = 1.0f, sc, b[4], ix, iy, i0, i1;
    Mtx t, s, view, at;
    int age;
    (void)who;
    if (!getOn() || kind < 0 || kind > 5 || !picReady(kBurst[kind])) {
        return 0;
    }
    l = portRemakeLayout("ui/cmn/Info_GetItem_Icon.bfres.zst");
    if (l == NULL || !portRemakeLayoutBone(l, "IO", &io[0], &io[1]) || !boneBox(l, kBone[kind], -io[0], -io[1], b) ||
        !portRemakeLayoutBone(l, "Icon", &ix, &iy) || !portRemakeLayoutBox(l, "Icon", &i0, NULL, &i1, NULL)) {
        return 0;
    }
    age = getAge(who);
    sc = animAt(l, "#h359495b9b647fc27", "IO", 0, age, 1.0f);
    /* the item's kind sets the icon's scale bone (the Icon's parent: the map's icon a little larger) */
    portRemakeLayoutAnim(l, kType[kind], "#he3a1785573750ee0", 0, 0.0f, &ms);
    /* (x, y): the item's middle on screen; the layout's IO is that middle */
    PSMTXTrans(t, x, y, 0.0f);
    PSMTXScale(s, sc * REMAKE_K, sc * REMAKE_K, 1.0f);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, t, view);
    PSMTXConcat(view, s, view);
    picBox(kBurst[kind], view, b[0], b[1], b[2], b[3], (GXColor){0xFF, 0xFF, 0xFF, clampU8((f32)alpha)}, 0);
    PSMTXTrans(at, x, y, 0.0f);
    iconAt(at, (ix - io[0]) * sc * REMAKE_K, (iy - io[1]) * sc * REMAKE_K, (i1 - i0) * ms * sc * REMAKE_K,
           (u16)icon, 1, 0xFF, clampU8((f32)alpha));
    return 1;
}
