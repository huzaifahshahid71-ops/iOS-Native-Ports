/* Remake menus and windows: the partner wheel in the remake's partner ring (port/include/port/remake_partywheel.h).
 * Paper Cut keeps none of the remake's numbers here: each place, size and motion is asked of the player's own
 * partner ring and ring icon layouts by bone and animation name (port/include/port/remake_layout.h);
 * the pictures are the set's (remake_ui_table.inc "partner wheel" rows, made at Prepare from the player's files).
 * The wheel's code (partner_wheel.cpp) places the ring and posts its pictures to the kit (port/ui_kit.h
 * portUiPostPic); they come back here to be drawn on the 2D camera, in the kit's order. */
#include "port/remake_partywheel.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "port/remake_toggle.h"
#include "port/pm64.h"
#include "port/spm.h"
#include "port/ui_kit.h"
#include "driver/camdrv.h"
#include "mario/mario_pouch.h"

#include <dolphin/gx.h>
#include <stdio.h>
#include <stdlib.h>

#define L_RING "ui/cmn/#he9169a606135390e.bfres.zst"
#define L_ICON "ui/cmn/#haca2b18a983cd582.bfres.zst"

/* ---- the set's pictures (kUiOwn rows), each asked of the set at the size given (whole 4 x 4 blocks, at most the
 * made picture's size) ---- */
typedef struct {
    const char* name;
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} WheelPic;

/* (then the stickers Paper Cut makes of the partners the remake has no faces of, from the player's other games' files:
   each Paper Mario 64 partner's head from the ROM, as shown and smiling (his glad row) as pointed at; each Pixl's icon
   from the Super Paper Mario disc, one picture for both, the one pointed at growing over its glow) */
#define GEN_SIZE 128
enum {
    P_FACE1 = 2,
    P_SMILE1 = P_FACE1 + 13,
    P_PM64 = P_SMILE1 + 13,                     /* 2 a partner: as shown, glad */
    P_PIXL = P_PM64 + 2 * (PM64_PARTNER_COUNT - 1), /* 1 a Pixl */
    P_COUNT = P_PIXL + PORT_SPM_PIXLS
};
static WheelPic sPic[P_COUNT] = {
    [PORT_RMPW_RING] = {"pw_ring", 420, 320},
    [PORT_RMPW_GLOW] = {"pw_glow", 168, 168},
    [P_FACE1] = {"pw_chara1", 188, 188},
    [P_FACE1 + 1] = {"pw_chara2", 188, 188},
    [P_FACE1 + 2] = {"pw_chara3", 188, 188},
    [P_FACE1 + 3] = {"pw_chara4", 188, 188},
    [P_FACE1 + 4] = {"pw_chara5", 188, 188},
    [P_FACE1 + 5] = {"pw_chara6", 188, 188},
    [P_FACE1 + 6] = {"pw_chara7", 188, 188},
    [P_FACE1 + 7] = {"pw_chara8", 188, 188},
    [P_FACE1 + 8] = {"pw_chara9", 188, 188},
    [P_FACE1 + 9] = {"pw_chara10", 188, 188},
    [P_FACE1 + 10] = {"pw_chara11", 188, 188},
    [P_FACE1 + 11] = {"pw_chara12", 188, 188},
    [P_FACE1 + 12] = {"pw_chara13", 188, 188},
    [P_SMILE1] = {"pw_smile1", 188, 188},
    [P_SMILE1 + 1] = {"pw_smile2", 188, 188},
    [P_SMILE1 + 2] = {"pw_smile3", 188, 188},
    [P_SMILE1 + 3] = {"pw_smile4", 188, 188},
    [P_SMILE1 + 4] = {"pw_smile5", 188, 188},
    [P_SMILE1 + 5] = {"pw_smile6", 188, 188},
    [P_SMILE1 + 6] = {"pw_smile7", 188, 188},
    [P_SMILE1 + 7] = {"pw_smile8", 188, 188},
    [P_SMILE1 + 8] = {"pw_smile9", 188, 188},
    [P_SMILE1 + 9] = {"pw_smile10", 188, 188},
    [P_SMILE1 + 10] = {"pw_smile11", 188, 188},
    [P_SMILE1 + 11] = {"pw_smile12", 188, 188},
    [P_SMILE1 + 12] = {"pw_smile13", 188, 188},
};

/* a sticker of P_PM64 .. on (made into rgba, GEN_SIZE square): from the user folder's copy (port/include/port/
   remake_icons.h portRemakeGenRead), else made now from the ROM or the disc and kept there; 1 made */
static int genPic(int i, unsigned char* rgba) {
    char name[64];
    int ok, kept;
    if (i >= P_PM64 && i < P_PIXL) {
        const int p = 1 + (i - P_PM64) / 2, glad = (i - P_PM64) & 1;
        if (portPm64Linked() == PM64_NONE) {
            return 0;
        }
        snprintf(name, sizeof(name), "pw_pm64_%d_%s_r%d", p, glad ? "glad" : "face", (int)portPm64Linked());
        kept = portRemakeGenRead(name, GEN_SIZE, GEN_SIZE, rgba);
        ok = kept || portPm64StickerFace(p, glad, GEN_SIZE, rgba);
    } else if (i >= P_PIXL && i < P_COUNT) {
        const int which = 1 + (i - P_PIXL);
        if (!portSpmLinked() || portSpmGameId() == NULL) {
            return 0;
        }
        snprintf(name, sizeof(name), "pw_pixl_%d_%s", which, portSpmGameId());
        kept = portRemakeGenRead(name, GEN_SIZE, GEN_SIZE, rgba);
        ok = kept || portSpmPixlSticker(which, GEN_SIZE, rgba);
    } else {
        return 0;
    }
    printf("[rmwheel] sticker %s %s\n", name,
           kept ? "read from the user folder" : ok ? "made from the player's files" : "not made");
    fflush(stdout);
    if (ok && !kept) {
        portRemakeGenWrite(name, GEN_SIZE, GEN_SIZE, rgba);
    }
    return ok;
}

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
    WheelPic* pw;
    if (i < 0 || i >= P_COUNT) {
        return 0;
    }
    pw = &sPic[i];
    if (i >= P_PM64 && pw->w == 0) {
        pw->name = "(made)";
        pw->w = pw->h = GEN_SIZE; /* (a sticker Paper Cut makes: genPic) */
    }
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
        if (rgba != NULL && pw->tex != NULL &&
            (i >= P_PM64 ? genPic(i, rgba) : portRemakeUiOwn(pw->name, pw->w, pw->h, rgba))) {
            toRgba8(rgba, pw->w, pw->h, pw->tex);
            GXInitTexObj(&pw->obj, pw->tex, (u16)pw->w, (u16)pw->h, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
            GXInitTexObjLOD(&pw->obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
            pw->state = 1;
        }
        free(rgba);
    }
    return pw->state == 1;
}

/* the picture times alpha, on the 2D camera, no depth, w x h centred on (cx, cy) */
static void picDraw(int i, float cx, float cy, float w, float h, float alpha) {
    const u8 a = (u8)(alpha <= 0.0f ? 0 : alpha >= 1.0f ? 255 : (int)(alpha * 255.0f));
    const f32 x0 = cx - w * 0.5f, x1 = cx + w * 0.5f, y0 = cy - h * 0.5f, y1 = cy + h * 0.5f;
    if (a == 0 || !picReady(i)) {
        return;
    }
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
    GXSetTevKColor(GX_KCOLOR0, (GXColor){0xFF, 0xFF, 0xFF, a});
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_ZERO, GX_CC_ZERO, GX_CC_TEXC);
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
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(x0, y1, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(x0, y0, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(x1, y0, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(x1, y1, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
    GXSetTevKAlphaSel(GX_TEVSTAGE0, GX_TEV_KASEL_1); /* (the kit's next pieces set their own; konst left plain) */
    GXSetTevKColorSel(GX_TEVSTAGE0, GX_TEV_KCSEL_1);
}

/* ---- the layouts ---- */
static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
}

int portRemakePartyWheelOn(void) {
    static int sDrawerSet;
    int i;
    if (gcLook("TTYD_REMAKE_GC_PARTYWHEEL") || !portRemakeUiChosen() || portRemakeLookHeld() ||
        portRemakeLayout(L_RING) == NULL || portRemakeLayout(L_ICON) == NULL) {
        return 0;
    }
    /* the ring, the glow and the seven partners' faces (Yoshi's other colours, when worn, are asked as drawn) */
    for (i = 0; i < P_SMILE1 + 7; i++) {
        if ((i < P_FACE1 + 7 || i >= P_SMILE1) && !picReady(i)) {
            return 0;
        }
    }
    if (!sDrawerSet) {
        portUiSetPicDraw(picDraw);
        sDrawerSet = 1;
    }
    return 1;
}

/* a bone's first shape's box in its own units (0: none) */
static int shapeBox(const PortRemakeLayout* l, const char* bone, float* b) {
    return portRemakeLayoutBox(l, bone, &b[0], &b[1], &b[2], &b[3]);
}

int portRemakePartyWheelGeom(PortRemakePartyWheelGeom* g) {
    const PortRemakeLayout* l = portRemakeLayout(L_RING);
    const PortRemakeLayout* ic = portRemakeLayout(L_ICON);
    float rgx, rgy, lx, ly, rx, ry, tx, ty, bx, by, ring[4], icon[4], glow[4], cy, sDef = 1.0f, sSel = 1.0f;
    if (l == NULL || ic == NULL || !portRemakeLayoutBone(l, "Ring", &rgx, &rgy) ||
        !portRemakeLayoutBone(l, "#had115fbc30103fec", &lx, &ly) || !portRemakeLayoutBone(l, "#hb93afa7adbc4f959", &rx, &ry) ||
        !portRemakeLayoutBone(l, "#hf1da7de874351630", &tx, &ty) || !portRemakeLayoutBone(l, "#hbd619827fcae038e", &bx, &by) ||
        !shapeBox(l, "Ring", ring) || !shapeBox(ic, "Icon", icon) || !shapeBox(ic, "#h071dc899521a4814", glow)) {
        return 0;
    }
    (void)lx;
    (void)ry;
    (void)tx;
    (void)bx;
    /* the partners go round the four places' ellipse (the top, bottom, left and right locators), its middle between the top
       and the bottom; the ring's picture about the Ring bone */
    cy = 0.5f * (ty + by);
    g->rx = 0.5f * (rx - lx);
    g->ry = 0.5f * (ty - by);
    g->box[0] = ring[0];
    g->box[1] = ring[1] + rgy - cy;
    g->box[2] = ring[2];
    g->box[3] = ring[3] + rgy - cy;
    /* a face as the icon's default pose holds it, the one pointed at as its select pose does */
    portRemakeLayoutAnim(ic, "#h3b2dd455a1f23390", "Icon", 0, 0.0f, &sDef);
    portRemakeLayoutAnim(ic, "#h3ad6d36dd2cf1347", "Icon", 0, 0.0f, &sSel);
    g->face = (icon[2] - icon[0]) * sDef;
    g->faceChosen = (icon[2] - icon[0]) * sSel;
    g->glow = glow[2] - glow[0];
    return g->rx > 0.0f && g->ry > 0.0f && g->face > 0.0f;
}

float portRemakePartyWheelOpen(float frame) {
    const PortRemakeLayout* l = portRemakeLayout(L_RING);
    const int n = l != NULL ? portRemakeLayoutAnimFrames(l, "#hdfb5d1bfba5032d0") : -1;
    float sy = 1.0f;
    if (n <= 0 || frame >= (float)n) {
        return 1.0f;
    }
    portRemakeLayoutAnim(l, "#hdfb5d1bfba5032d0", "Ring", 1, frame < 0.0f ? 0.0f : frame, &sy);
    return sy < 0.0f ? 0.0f : sy > 1.0f ? 1.0f : sy;
}

int portRemakePartyWheelFace(int id, int smile) {
    int pic;
    if (id > PM64_WHEEL_BASE && id < PM64_WHEEL_BASE + PM64_PARTNER_COUNT) {
        /* a Paper Mario 64 partner: his sticker (smiling: glad; none glad, his face as shown) */
        const int at = P_PM64 + 2 * (id - PM64_WHEEL_BASE - 1);
        return smile && picReady(at + 1) ? at + 1 : picReady(at) ? at : -1;
    }
    if (id > PORT_PIXL_WHEEL_BASE && id <= PORT_PIXL_WHEEL_BASE + PORT_SPM_PIXLS) {
        /* a Pixl: its sticker (one for both: the one pointed at grows over its glow) */
        const int at = P_PIXL + (id - PORT_PIXL_WHEEL_BASE - 1);
        return picReady(at) ? at : -1;
    }
    if (id < PARTNER_GOOMBELLA || id > PARTNER_MSMOWZ) {
        return -1;
    }
    pic = (smile ? P_SMILE1 : P_FACE1) + (id - PARTNER_GOOMBELLA);
    if (id == PARTNER_YOSHI) {
        /* (Yoshi in his colour, 0-6 green, red, blue, orange, pink, black, white: the file select's faces' order) */
        const PouchData* pouch = pouchGetPtr();
        const int colour = pouch != NULL ? (pouch->partyData[PARTNER_YOSHI].flags >> 13) & 7 : 0;
        if (colour >= 1 && colour <= 6 && picReady((smile ? P_SMILE1 : P_FACE1) + 7 + (colour - 1))) {
            pic = (smile ? P_SMILE1 : P_FACE1) + 7 + (colour - 1);
        }
    }
    return picReady(pic) ? pic : -1;
}
