/* Remake menus and windows: an action command's own plate (port/include/port/remake_acplate.h). Paper Cut keeps none
 * of the remake's numbers: the plate's box and holes are its layout's bones, the size is the remake's light against the
 * game's; the pictures are the set's (remake_ui_table_p1.inc "action command plates" rows). */
#include "port/remake_acplate.h"
#include "port/remake_icons.h"
#include "port/remake_layout.h"
#include "driver/camdrv.h"

#include <dolphin/gx.h>
#include <stdio.h>
#include <stdlib.h>

#define L_HAMMER "ui/battle/#h56b4b2827089afb8.bfres.zst"
#define L_LIGHT "ui/battle/#h8bdb5f9ccb2fbe0c.bfres.zst"
#define L_STAR "ui/battle/#h8e00c26248d9ca40.bfres.zst"
#define L_STICK "ui/battle/#h9880d079100b2cbe.bfres.zst"

/* the game's pictures the holes take (icon.tpl): a light 24 units, the star 48, the stick 80 */
#define GC_LIGHT 24.0f
#define GC_STAR 48.0f
#define GC_STICK 80.0f

/* ---- the set's pictures (kUiOwn rows), each asked of the set at about half the remake's size (whole 4 x 4 blocks;
 * drawn at its layout box's size, so the half need not be exact) ---- */
typedef struct {
    const char* name;
    int kind;   /* PORT_AC_PLATE_* */
    int lights; /* the plate's small lights (its bones' N) */
    int w, h;
    u8* tex; /* GX RGBA8 (32-aligned in mem) */
    void* mem;
    GXTexObj obj;
    int state; /* 0 not looked for yet, 1 ready, -1 none */
    int generation;
} PlatePic;

static PlatePic sPlates[] = {
    {"ac_ham3", PORT_AC_PLATE_HAMMER, 3, 320, 100},
    {"ac_ham4", PORT_AC_PLATE_HAMMER, 4, 364, 100},
    {"ac_ham6", PORT_AC_PLATE_HAMMER, 6, 400, 100},
    {"ac_ham9", PORT_AC_PLATE_HAMMER, 9, 464, 100},
    {"ac_vva1", PORT_AC_PLATE_SIGNAL_KEY1, 3, 300, 92},
    {"ac_clda4", PORT_AC_PLATE_SIGNAL_STICK3, 2, 432, 92},
    {"ac_bomb3", PORT_AC_PLATE_SIGNAL_KEY3, 2, 360, 92},
};

/* a kind's layout file and how many signals follow its lights (the Hammer's: its star) */
static const char* kindFile(int kind) {
    switch (kind) {
        case PORT_AC_PLATE_HAMMER: return L_HAMMER;
        case PORT_AC_PLATE_SIGNAL_KEY1: return "ui/battle/#h08e05e2074b52f48.bfres.zst";
        case PORT_AC_PLATE_SIGNAL_STICK3: return "ui/battle/#h1cac5f1735cae7e2.bfres.zst";
        case PORT_AC_PLATE_SIGNAL_KEY3: return "ui/battle/#hf415be331ddac7cb.bfres.zst";
        default: return NULL;
    }
}

static int kindSignals(int kind) {
    return kind == PORT_AC_PLATE_SIGNAL_STICK3 || kind == PORT_AC_PLATE_SIGNAL_KEY3 ? 3 : 1;
}

/* the bone of hole which (remake_acplate.h's numbering) into bone; 0 when the kind has no such hole */
static int holeBone(int kind, int lights, int which, char* bone, size_t n) {
    if (kind == PORT_AC_PLATE_HAMMER) {
        if (which < 0) {
            snprintf(bone, n, "#hb01fae1e94082223");
        } else if (which < lights) {
            snprintf(bone, n, "Lct_Smalllight_%d_%d", lights, which + 1);
        } else {
            snprintf(bone, n, "Lct_Redstar_%d", lights);
        }
        return which >= -1 && which <= lights;
    }
    if (which < 0 || which >= lights + kindSignals(kind)) {
        return 0;
    }
    if (which < lights) {
        snprintf(bone, n, "Lct_Smalllight_%d", which + 1);
    } else if (kind == PORT_AC_PLATE_SIGNAL_KEY1) {
        snprintf(bone, n, "#h946ec3e83fd2b168");
    } else {
        snprintf(bone, n, kind == PORT_AC_PLATE_SIGNAL_STICK3 ? "Lct_Stick_%d" : "Lct_Key_%d", which - lights + 1);
    }
    return 1;
}

static int gcLook(const char* env) {
    const char* e = getenv(env);
    return e != NULL && e[0] != 0 && !(e[0] == '0' && e[1] == 0);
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

static int picReady(PlatePic* pw) {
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

/* the picture as it is, on the 2D camera, no depth */
static void picState(PlatePic* pw) {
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

/* a bone's first shape's width in its own units (0 when none) */
static f32 boxW(const char* file, const char* bone) {
    float x0 = 0.0f, y0 = 0.0f, x1 = 0.0f, y1 = 0.0f;
    const PortRemakeLayout* l = portRemakeLayout(file);
    if (l == NULL || !portRemakeLayoutBox(l, bone, &x0, &y0, &x1, &y1)) {
        return 0.0f;
    }
    return x1 - x0;
}

/* 2D units a remake unit: the remake's light as big as the game's */
static f32 plateK(void) {
    const f32 w = boxW(L_LIGHT, "#h501aa069ee920510");
    return w > 0.0f ? GC_LIGHT / w : 0.0f;
}

/* the plate's picture and layout for that many lights, with its frame's box in the layout (x0, y0, x1, y1) */
static PlatePic* plateFor(int kind, int lights, const PortRemakeLayout** lay, f32* box) {
    char bone[32];
    float bx, by, x0, y0, x1, y1, sx = 1.0f, sy = 1.0f;
    PlatePic* pw = NULL;
    size_t i;
    if (kindFile(kind) == NULL || gcLook("TTYD_REMAKE_GC_ACPLATE") || gcLook("TTYD_REMAKE_GC_ACTRACK")) {
        return NULL;
    }
    for (i = 0; i < sizeof(sPlates) / sizeof(sPlates[0]); i++) {
        if (sPlates[i].kind == kind && sPlates[i].lights == lights) {
            pw = &sPlates[i];
        }
    }
    *lay = portRemakeLayout(kindFile(kind));
    if (kind == PORT_AC_PLATE_HAMMER) {
        snprintf(bone, sizeof(bone), "Light%d_Frame", lights);
    } else {
        snprintf(bone, sizeof(bone), "Frame");
    }
    if (pw == NULL || *lay == NULL || plateK() <= 0.0f || !portRemakeLayoutBone(*lay, bone, &bx, &by) ||
        !portRemakeLayoutBox(*lay, bone, &x0, &y0, &x1, &y1) || !picReady(pw)) {
        return NULL;
    }
    portRemakeLayoutScale(*lay, bone, &sx, &sy);
    box[0] = bx + x0 * sx;
    box[1] = by + y0 * sy;
    box[2] = bx + x1 * sx;
    box[3] = by + y1 * sy;
    return pw;
}

int portRemakeAcPlateDisp(int kind, int lights, float left, float midY) {
    const PortRemakeLayout* l;
    f32 b[4], k, w, h;
    static const PlatePic* sLogged; /* (tests: the plate last named in the log) */
    PlatePic* pw = plateFor(kind, lights, &l, b);
    if (pw == NULL) {
        return 0;
    }
    if (pw != sLogged) {
        printf("[remake ac plate] %s drawn\n", pw->name);
        fflush(stdout);
        sLogged = pw;
    }
    k = plateK();
    w = (b[2] - b[0]) * k;
    h = (b[3] - b[1]) * k;
    picState(pw);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(left, midY + h * 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(left, midY - h * 0.5f, 0.0f);
    GXTexCoord2f32(0.0f, 1.0f);
    GXPosition3f32(left + w, midY - h * 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 1.0f);
    GXPosition3f32(left + w, midY + h * 0.5f, 0.0f);
    GXTexCoord2f32(1.0f, 0.0f);
    GXEnd();
    return 1;
}

int portRemakeAcPlateHole(int kind, int lights, int which, float left, float midY, float* x, float* y) {
    const PortRemakeLayout* l;
    char bone[32];
    f32 b[4], k;
    float px, py;
    if (plateFor(kind, lights, &l, b) == NULL || !holeBone(kind, lights, which, bone, sizeof(bone)) ||
        !portRemakeLayoutBone(l, bone, &px, &py)) {
        return 0;
    }
    k = plateK();
    *x = left + (px - b[0]) * k;
    *y = midY + (py - 0.5f * (b[1] + b[3])) * k;
    return 1;
}

float portRemakeAcPlateWidth(int kind, int lights) {
    const PortRemakeLayout* l;
    f32 b[4];
    return plateFor(kind, lights, &l, b) != NULL ? (b[2] - b[0]) * plateK() : 0.0f;
}

int portRemakeAcPlatePlace(int kind, int lights, int which, float left, float midY, float* x, float* y, float* scale) {
    f32 k, s, gcH;
    float hx, hy;
    if (kind != PORT_AC_PLATE_HAMMER || !portRemakeAcPlateHole(kind, lights, which, left, midY, &hx, &hy)) {
        return 0;
    }
    k = plateK();
    if (which < 0) {
        gcH = GC_STICK;
        s = boxW(L_STICK, "#hd8c7a6bd29d8436d") * k / GC_STICK;
    } else if (which == lights) {
        gcH = GC_STAR;
        s = boxW(L_STAR, "#h560246ee0df654c4") * k / GC_STAR;
    } else {
        gcH = GC_LIGHT;
        s = 1.0f; /* (the light's own size: plateK's measure) */
    }
    s = s > 0.0f ? s : 1.0f;
    /* (iconDispGx's place: the picture's middle across, its foot up: half its height under the hole's middle) */
    *x = hx;
    *y = hy - 0.5f * gcH * s;
    *scale = s;
    return 1;
}
