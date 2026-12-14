/* The Star Spirits' powers' show (port/include/port/pm64_spirits.h PortSpiritShow), drawn over the battle on the 2D
 * camera at the stage's places (btlGetScreenPoint): the Spirit on its own animated battle sprite from the player's
 * ROM, in TTYD's paper look (portPm64RasterPaperTexture), flying in on an eased arc with a trail of sparkles,
 * hovering by Mario with a slow bob, casting in a burst of light, then leaving; and each power's own show, after
 * PM64's Star Spirit powers in TTYD's slower, eased motion:
 *
 *   Refresh     a golden glow welling up on Mario and his partner, rings rising, sparkles spiralling up
 *   Lullaby     a soft rose wash over the stage, notes drifting across it, Zs rising over every enemy
 *   Star Storm  stars falling across every enemy with their trails, a flash and a ring where each lands
 *   Chill Out   an icy wash, wind streaks blowing over the enemies, snowflakes turning, frost on each enemy
 *   Smooch      a rosy glow on the one chosen, a big heart popping and hearts rising round it
 *   Time Out    a cool grey wash, a clock face over the stage whose hands sweep and stop, ripples spreading
 *   Up & Away   a pillar of light on every enemy, sparkles rising up it (the script spins the sent away off)
 *
 * The glows, rings, sparkles, stars, hearts and notes are drawn in code here (generated textures); the Spirits'
 * sprites are read from the player's ROM on the device. Nothing shows without a ROM or in the headless build. */
#include "port/pm64.h"
#include "port/pm64_media.h"
#include "port/pm64_spirits.h"
#include "port/vfx_trace.h"
#include "battle/battle.h"
#include "battle/battle_disp.h"
#include "battle/battle_unit.h"
#include "driver/camdrv.h"
#include "driver/dispdrv.h"
#include "manager/fontmgr.h"
#include "mario/mariost.h"
#include <dolphin/gx.h>
#include <dolphin/mtx.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265f

/* the NPC sprite archive's battle Star Spirits (Eldstar 24 .. Kalmar 30) and their rows */
#define SPIRIT_SPRITE(k) (24 + (k))
static const int kIdleRow = 1;
static const int kCastRow = 2; /* (rows: 0 still, 1 idle, 2 talking: its call as it casts) */

/* each Spirit's colour (the show's light) */
static const unsigned kTint[PM64_SPIRITS] = {
    0xFFE070FFu, /* Eldstar: gold */
    0xFF9AD0FFu, /* Mamar: rose */
    0xC8A8FFFFu, /* Skolar: violet */
    0x9AE8FFFFu, /* Muskular: ice */
    0xFFA0C8FFu, /* Misstar: pink */
    0xFFE860FFu, /* Klevar: yellow */
    0xB0FF9AFFu, /* Kalmar: green */
};

/* --- generated textures (GX RGBA8, white with an alpha shape) --- */

enum { TX_GLOW, TX_RING, TX_SPARKLE, TX_STAR, TX_HEART, TX_NOTE, TX_FLAT, TX_COUNT };
#define TEX 64
static unsigned char sTex[TX_COUNT][TEX * TEX * 4];
static int sTexMade;

static float clampf(float v, float a, float b) {
    return v < a ? a : v > b ? b : v;
}

static float smooth(float t) {
    t = clampf(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

static float easeOut(float t) {
    t = clampf(t, 0.0f, 1.0f);
    return 1.0f - (1.0f - t) * (1.0f - t) * (1.0f - t);
}

static float easeIn(float t) {
    t = clampf(t, 0.0f, 1.0f);
    return t * t * t;
}

/* a 5-point star's inside (u, v from -1..1): the point's distance against the star's edge at its angle */
static int inStar(float x, float y, float outer, float inner) {
    int i;
    int in = 0;
    float px[10], py[10];
    for (i = 0; i < 10; i++) {
        const float a = PI / 2.0f + (float)i * PI / 5.0f;
        const float r = (i & 1) ? inner : outer;
        px[i] = cosf(a) * r;
        py[i] = sinf(a) * r;
    }
    for (i = 0; i < 10; i++) {
        const int j = (i + 9) % 10;
        if (((py[i] > y) != (py[j] > y)) && (x < (px[j] - px[i]) * (y - py[i]) / (py[j] - py[i]) + px[i])) {
            in = !in;
        }
    }
    return in;
}

static float shapeAlpha(int kind, float x, float y) {
    /* x, y: -1..1, y up */
    const float r = sqrtf(x * x + y * y);
    switch (kind) {
        case TX_GLOW:
            return expf(-r * r * 4.0f) * (r < 1.0f ? 1.0f : 0.0f);
        case TX_RING: {
            const float d = (r - 0.72f) / 0.13f;
            return expf(-d * d);
        }
        case TX_SPARKLE: {
            const float ax = fabsf(x), ay = fabsf(y);
            const float a = expf(-ax * 9.0f - ay * ay * 140.0f) + expf(-ay * 9.0f - ax * ax * 140.0f);
            return clampf(a + expf(-r * r * 30.0f), 0.0f, 1.0f);
        }
        case TX_HEART: {
            /* (x^2 + y^2 - 1)^3 - x^2 y^3 <= 0, scaled into the square */
            const float hx = x * 1.25f, hy = y * 1.25f + 0.2f;
            const float q = hx * hx + hy * hy - 1.0f;
            return q * q * q - hx * hx * hy * hy * hy <= 0.0f ? 1.0f : 0.0f;
        }
        case TX_NOTE: {
            /* a quaver: an oval head low left, its stem up, a flag */
            const float hx = (x + 0.25f) / 0.42f, hy = (y + 0.55f) / 0.30f;
            const float rx = hx * 0.94f + hy * 0.34f, ry = -hx * 0.34f + hy * 0.94f;
            if (rx * rx + ry * ry <= 1.0f) {
                return 1.0f;
            }
            if (x >= 0.08f && x <= 0.22f && y >= -0.55f && y <= 0.85f) {
                return 1.0f;
            }
            if (x >= 0.15f && y <= 0.85f && y >= 0.85f - 0.55f * (x - 0.15f) / 0.5f - 0.28f &&
                y <= 0.85f - 0.55f * (x - 0.15f) / 0.5f && x <= 0.65f) {
                return 1.0f;
            }
            return 0.0f;
        }
        case TX_FLAT:
            return 1.0f;
        default:
            return 0.0f;
    }
}

static void makeTextures(void) {
    int k, x, y, sx, sy;
    if (sTexMade) {
        return;
    }
    for (k = 0; k < TX_COUNT; k++) {
        for (y = 0; y < TEX; y++) {
            for (x = 0; x < TEX; x++) {
                float a = 0.0f;
                /* (4 x 4 samples a texel: soft edges for the hard shapes) */
                for (sy = 0; sy < 4; sy++) {
                    for (sx = 0; sx < 4; sx++) {
                        const float u = ((float)x + ((float)sx + 0.5f) / 4.0f) / TEX * 2.0f - 1.0f;
                        const float v = 1.0f - ((float)y + ((float)sy + 0.5f) / 4.0f) / TEX * 2.0f;
                        a += k == TX_STAR ? (inStar(u, v, 0.98f, 0.42f) ? 1.0f : 0.0f) : shapeAlpha(k, u, v);
                    }
                }
                a /= 16.0f;
                {
                    const int t = (y & 3) * 4 + (x & 3);
                    unsigned char* tile = sTex[k] + ((size_t)(y >> 2) * (TEX / 4) + (x >> 2)) * 64;
                    unsigned char lum = 255;
                    if (k == TX_STAR) {
                        /* (a star: lighter in the middle) */
                        const float u = (float)x / TEX * 2.0f - 1.0f, v = 1.0f - (float)y / TEX * 2.0f;
                        lum = (unsigned char)(255.0f - clampf(sqrtf(u * u + v * v), 0.0f, 1.0f) * 70.0f);
                    }
                    tile[t * 2] = (unsigned char)(clampf(a, 0.0f, 1.0f) * 255.0f + 0.5f);
                    tile[t * 2 + 1] = lum;
                    tile[32 + t * 2] = lum;
                    tile[32 + t * 2 + 1] = lum;
                }
            }
        }
    }
    sTexMade = 1;
}

/* --- drawing --- */

enum { BL_ALPHA, BL_ADD };

static void quadSetup(const void* tex, int texW, int texH, int blend, unsigned rgba) {
    GXTexObj obj;
    const GXColor c = {(u8)(rgba >> 24), (u8)(rgba >> 16), (u8)(rgba >> 8), (u8)rgba};
    GXInitTexObj(&obj, (void*)tex, (u16)texW, (u16)texH, GX_TF_RGBA8, GX_CLAMP, GX_CLAMP, GX_FALSE);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    if (blend == BL_ADD) {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_ONE, GX_LO_CLEAR);
    } else {
        GXSetBlendMode(GX_BM_BLEND, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    }
    GXSetZCompLoc(GX_TRUE);
    GXSetAlphaCompare(GX_GREATER, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
    GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, (GXColor){0xFF, 0xFF, 0xFF, 0xFF});
    GXSetNumChans(0);
    GXSetNumIndStages(0);
    GXSetNumTevStages(1);
    GXSetTevDirect(GX_TEVSTAGE0);
    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
    GXSetTevColor(GX_TEVREG0, c);
    GXSetTevColorOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevAlphaOp(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, GX_TRUE, GX_TEVPREV);
    GXSetTevColorIn(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C0, GX_CC_ZERO);
    GXSetTevAlphaIn(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_A0, GX_CA_ZERO);
    GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
    GXSetCullMode(GX_CULL_NONE);
    GXClearVtxDesc();
    GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
    GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
    GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
}

/* a quad of texture tex (u, v its used share) centred at x, y (2D camera, y up), w x h, turned angle radians */
static void quadTex(const void* tex, int texW, int texH, float u, float v, float x, float y, float w, float h,
                    float angle, int blend, unsigned rgba) {
    Mtx m, r;
    if ((rgba & 0xFF) == 0 || w == 0.0f || h == 0.0f) {
        return;
    }
    quadSetup(tex, texW, texH, blend, rgba);
    PSMTXRotRad(r, 'z', angle);
    PSMTXTrans(m, x, y, 0.0f);
    PSMTXConcat(m, r, m);
    PSMTXConcat(camGetPtr(CAMERA_2D)->view, m, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    GXBegin(GX_QUADS, GX_VTXFMT0, 4);
    GXPosition3f32(-w / 2, h / 2, 0.0f);
    GXTexCoord2f32(0.0f, 0.0f);
    GXPosition3f32(-w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(0.0f, v);
    GXPosition3f32(w / 2, -h / 2, 0.0f);
    GXTexCoord2f32(u, v);
    GXPosition3f32(w / 2, h / 2, 0.0f);
    GXTexCoord2f32(u, 0.0f);
    GXEnd();
}

static void quad(int kind, float x, float y, float w, float h, float angle, int blend, unsigned rgb, float alpha) {
    const unsigned a = (unsigned)(clampf(alpha, 0.0f, 1.0f) * 255.0f + 0.5f);
    quadTex(sTex[kind], TEX, TEX, 1.0f, 1.0f, x, y, w, h, angle, blend, (rgb & 0xFFFFFF00u) | a);
}

static unsigned mix(unsigned a, unsigned b, float t) {
    unsigned out = 0;
    int s;
    for (s = 8; s < 32; s += 8) {
        const float ca = (float)((a >> s) & 0xFF), cb = (float)((b >> s) & 0xFF);
        out |= (unsigned)(ca + (cb - ca) * clampf(t, 0.0f, 1.0f)) << s;
    }
    return out | 0xFF;
}

/* a cheap repeatable random 0..1 (n, the serial's seed) */
static float rnd(unsigned n) {
    n = (n ^ 61u) ^ (n >> 16);
    n *= 9u;
    n ^= n >> 4;
    n *= 0x27d4eb2du;
    n ^= n >> 15;
    return (float)(n & 0xFFFF) / 65535.0f;
}

/* the stage's place (world x, y, z) on the 2D camera, and how many 2D units a world unit there is */
static void toScreen(float wx, float wy, float wz, float* sx, float* sy, float* per) {
    Vec a = {wx, wy, wz}, b = {wx, wy + 40.0f, wz}, oa, ob;
    btlGetScreenPoint(&a, &oa);
    btlGetScreenPoint(&b, &ob);
    *sx = oa.x;
    *sy = oa.y;
    if (per != NULL) {
        *per = fabsf(ob.y - oa.y) / 40.0f;
    }
}

/* the Spirit's sprite, each part in TTYD's paper look, its feet at x, y, a sprite pixel scale units, turned angle;
   mirrored when mirror (PM64's sprites face left: the show's Spirit, up by Mario, faces right at the enemies as Mario
   does; unmirrored it showed its back to them) */
static void drawAnim(const Pm64Anim* a, float x, float y, float scale, float angle, int mirror, unsigned rgba) {
    int i;
    const float c = cosf(angle), s = sinf(angle), m = mirror ? -1.0f : 1.0f;
    for (i = 0; i < a->count; i++) {
        const Pm64Part* p = &a->part[i];
        const void* tex;
        int w, h, tw, th;
        float px, py, pw, ph;
        if (p->raster < 0 || !portPm64SpriteRaster(a->sprite, p->raster, &w, &h, NULL) ||
            (tex = portPm64RasterPaperTexture(a->sprite, p->raster, p->palette, &tw, &th)) == NULL) {
            continue;
        }
        pw = (float)(w + 2 * PM64_PAPER_PAD);
        ph = (float)(h + 2 * PM64_PAPER_PAD);
        px = p->x * scale * m;
        py = (p->y + (float)h * p->sy / 2.0f) * scale;
        quadTex(tex, tw, th, pw / (float)tw, ph / (float)th, x + px * c - py * s, y + px * s + py * c,
                pw * p->sx * scale * m, ph * p->sy * scale, angle, BL_ALPHA, rgba);
    }
}

/* --- the show --- */

typedef struct {
    float x, y, per; /* on screen, the scale there */
    float h;         /* its height on screen */
} Spot;

/* the units the power is on: the enemies (every one standing), or Mario's side, or one */
static int spots(int side, int only, Spot* out, int most) {
    BattleWork* wp = _battleWorkPointer;
    int i, n = 0;
    if (wp == NULL) {
        return 0;
    }
    for (i = 0; i < BATTLE_UNIT_MAX && n < most; i++) {
        const BattleUnit* u = wp->units[i];
        if (u == NULL || (only >= 0 ? i != only : (u->alliance != side || u->currentHp <= 0))) {
            continue;
        }
        if (only < 0 && side == 0 && u->currentKind != UNIT_MARIO &&
            (u->currentKind < TYPE_PARTNER_MIN || u->currentKind >= TYPE_PARTNER_MAX)) {
            continue; /* (Mario's side: Mario and his partner) */
        }
        toScreen(u->position.x, u->position.y, u->position.z, &out[n].x, &out[n].y, &out[n].per);
        out[n].h = (float)(u->height > 0 ? u->height : 30) * out[n].per;
        n++;
    }
    return n;
}

static Pm64Anim sAnim;
static int sAnimRow = -1, sAnimSpirit = -1;
static unsigned sAnimGen, sAnimFrame;
static unsigned sLastSerial;
static int sShown;

/* the Spirit's place on screen for its phase (t frames in), and its turn and alpha */
static void spiritPlace(const PortSpiritShow* s, float t, float* x, float* y, float* scale, float* angle,
                        float* alpha) {
    float hx, hy, per;
    toScreen(s->home[0] - 18.0f, s->home[1] + 78.0f, s->home[2] - 10.0f, &hx, &hy, &per);
    /* (the Specials' close camera makes a world unit big: the Spirit no bigger than 1.5 there, and all of it on the
       screen: its head under the top, its side in from the left) */
    *scale = clampf(per * 1.1f, 0.8f, 1.5f);
    hy = hy + 62.0f * *scale > 205.0f ? 205.0f - 62.0f * *scale : hy;
    hx = hx < -250.0f ? -250.0f : hx;
    *angle = 0.0f;
    *alpha = 1.0f;
    hy += sinf(t * 0.07f) * 4.0f; /* (a slow bob) */
    if (s->phase == PM64_SHOW_ARRIVE) {
        /* in from the upper left on an eased arc, leaning into it, upright as it settles */
        const float k = easeOut(t / 60.0f);
        const float sx = hx - 260.0f, sy = hy + 190.0f, cx = hx - 150.0f, cy = hy - 20.0f;
        const float a = 1.0f - k;
        *x = a * a * sx + 2.0f * a * k * cx + k * k * hx;
        *y = a * a * sy + 2.0f * a * k * cy + k * k * hy;
        *angle = -0.35f * (1.0f - smooth(t / 50.0f));
        *alpha = smooth(t / 12.0f);
    } else if (s->phase == PM64_SHOW_LEAVE) {
        /* up and away to the upper right, slowly at first */
        const float k = easeIn(t / 45.0f);
        *x = hx + 220.0f * k;
        *y = hy + 260.0f * k;
        *angle = -0.3f * smooth(t / 30.0f);
        *alpha = 1.0f - smooth((t - 25.0f) / 20.0f);
    } else {
        *x = hx;
        *y = hy;
    }
}

static void drawSparkleTrail(const PortSpiritShow* s, float t, unsigned tint) {
    int i;
    for (i = 1; i <= 10; i++) {
        float x, y, sc, an, al;
        const float back = t - (float)i * 2.5f;
        if (back < 0.0f) {
            break;
        }
        spiritPlace(s, back, &x, &y, &sc, &an, &al);
        {
            const float f = 1.0f - (float)i / 11.0f;
            const float j = (rnd((unsigned)(s->serial * 97 + i * 13 + (int)(back / 3.0f))) - 0.5f) * 14.0f;
            quad(TX_SPARKLE, x + j, y + 18.0f * sc + j * 0.6f, 22.0f * f, 22.0f * f, back * 0.05f, BL_ADD, tint,
                 0.85f * f * al);
        }
    }
}

/* the light round the Spirit, and the cast's burst */
static void drawSpiritLight(const PortSpiritShow* s, float t, float x, float y, float sc, float alpha, unsigned tint) {
    const float cy = y + 22.0f * sc;
    quad(TX_GLOW, x, cy, 120.0f * sc, 120.0f * sc, 0.0f, BL_ADD, tint, 0.45f * alpha);
    if (s->phase == PM64_SHOW_CAST) {
        int i;
        const float k = easeOut(t / 40.0f);
        quad(TX_GLOW, x, cy, (90.0f + 140.0f * k) * sc, (90.0f + 140.0f * k) * sc, 0.0f, BL_ADD, 0xFFFFFFFFu,
             0.9f * (1.0f - k));
        quad(TX_RING, x, cy, (40.0f + 260.0f * k) * sc, (40.0f + 260.0f * k) * sc, 0.0f, BL_ADD, tint,
             1.0f * (1.0f - k));
        for (i = 0; i < 10; i++) {
            const float a = (float)i * 2.0f * PI / 10.0f + t * 0.02f;
            const float r = (20.0f + 110.0f * k) * sc;
            quad(TX_SPARKLE, x + cosf(a) * r, cy + sinf(a) * r, 26.0f, 26.0f, t * 0.06f, BL_ADD, 0xFFFFFFFFu,
                 1.0f - k);
        }
    }
}

/* the stage's wash (a colour over the whole of it), faded with env */
static void wash(unsigned rgb, float alpha) {
    quad(TX_FLAT, 0.0f, 0.0f, 1400.0f, 1000.0f, 0.0f, BL_ALPHA, rgb, alpha);
}

static void showRefresh(const PortSpiritShow* s, float t, float env, int smooch) {
    Spot sp[4];
    int n, i, j;
    const unsigned tint = smooch ? 0xFF8EC0FFu : 0xFFE070FFu;
    n = smooch ? spots(0, s->target, sp, 1) : spots(0, -1, sp, 4);
    for (i = 0; i < n; i++) {
        const float cx = sp[i].x, cy = sp[i].y + sp[i].h * 0.5f, k = sp[i].per;
        const float pulse = 0.75f + 0.25f * sinf(t * 0.09f + (float)i);
        quad(TX_GLOW, cx, cy, 120.0f * k * pulse, 150.0f * k * pulse, 0.0f, BL_ADD, tint, 0.42f * env);
        /* rings rising from the feet */
        for (j = 0; j < 3; j++) {
            const float ph = fmodf(t / 70.0f + (float)j / 3.0f, 1.0f);
            quad(TX_RING, cx, sp[i].y + ph * sp[i].h * 1.3f, (70.0f + 30.0f * ph) * k, (20.0f + 8.0f * ph) * k, 0.0f,
                 BL_ADD, tint, env * sinf(ph * PI) * 0.9f);
        }
        /* sparkles (Smooch: hearts) spiralling up */
        for (j = 0; j < 10; j++) {
            const float ph = fmodf(t / 90.0f + (float)j / 10.0f, 1.0f);
            const float a = (float)j * 2.4f + t * 0.05f;
            const float r = (34.0f - 14.0f * ph) * k;
            const float x = cx + cosf(a) * r, y = sp[i].y + ph * sp[i].h * 1.6f;
            const float al = env * sinf(ph * PI);
            if (smooch) {
                quad(TX_HEART, x, y, 12.0f * k, 12.0f * k, sinf(t * 0.08f + (float)j) * 0.3f, BL_ALPHA, 0xFF5A9AFFu,
                     0.85f * al);
            } else {
                quad(TX_SPARKLE, x, y, 20.0f * k, 20.0f * k, t * 0.05f, BL_ADD, 0xFFFFFFFFu, al);
            }
        }
        if (smooch) {
            /* the kiss: a big heart pops (overshoots, settles, fades) */
            const float k2 = clampf(t / 24.0f, 0.0f, 1.0f);
            const float pop = k2 < 1.0f ? 1.25f * sinf(k2 * PI * 0.5f) + 0.0f : 1.0f + 0.25f * expf(-(t - 24.0f) * 0.1f);
            quad(TX_HEART, cx, sp[i].y + sp[i].h + 26.0f * k + t * 0.15f * k, 36.0f * k * pop, 36.0f * k * pop,
                 0.0f, BL_ALPHA, 0xFF4A8AFFu, env * (1.0f - smooth((t - 60.0f) / 50.0f)));
        }
    }
}

static void showLullaby(const PortSpiritShow* s, float t, float env) {
    Spot sp[8];
    int n, i;
    wash(0xE070B0FFu, 0.22f * env);
    /* notes drifting across the stage on soft waves */
    for (i = 0; i < 14; i++) {
        const float sp0 = 0.6f + rnd((unsigned)(s->serial * 31 + i)) * 0.5f;
        const float x = fmodf(-380.0f + (float)i * 57.0f + t * sp0, 760.0f) - 380.0f;
        const float y = -40.0f + rnd((unsigned)(s->serial * 17 + i)) * 200.0f + sinf(t * 0.04f + (float)i) * 22.0f;
        quad(TX_GLOW, x, y - 6.0f, 50.0f, 50.0f, 0.0f, BL_ADD, 0xFF9AD0FFu, 0.35f * env);
        quad(TX_NOTE, x, y, 46.0f, 46.0f, sinf(t * 0.05f + (float)i) * 0.25f, BL_ALPHA,
             (i & 1) ? 0xFFFFFFFFu : 0xFFD8F0FFu, env);
    }
    /* Zs rising over every enemy */
    n = spots(1, -1, sp, 8);
    FontDrawStart();
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < 3; j++) {
            const float ph = fmodf(t / 80.0f + (float)j / 3.0f, 1.0f);
            const float al = env * sinf(ph * PI);
            GXColor c = {0x60, 0x30, 0x80, (u8)(al * 255.0f)};
            FontDrawColor(c);
            FontDrawScale(0.7f + ph * 0.7f);
            FontDrawString(sp[i].x + 10.0f + ph * 24.0f + sinf(ph * 6.0f) * 6.0f,
                           sp[i].y + sp[i].h + 10.0f + ph * 60.0f, "Z");
        }
    }
}

static void showStarStorm(const PortSpiritShow* s, float t, float env) {
    Spot sp[8];
    int n, i;
    n = spots(1, -1, sp, 8);
    wash(0x302060FFu, 0.25f * env);
    if (n == 0) {
        return;
    }
    for (i = 0; i < 36; i++) {
        const Spot* to = &sp[i % n];
        const float born = (float)i * 3.5f + rnd((unsigned)(s->serial * 7 + i)) * 4.0f;
        const float life = 34.0f;
        const float k = (t - born) / life;
        const float tx = to->x + (rnd((unsigned)(s->serial * 11 + i)) - 0.5f) * 70.0f;
        const float ty = to->y + rnd((unsigned)(s->serial * 13 + i)) * to->h * 0.8f;
        if (k < 0.0f || k > 1.6f) {
            continue;
        }
        if (k <= 1.0f) {
            /* falling from the upper left, its trail behind it */
            const float e = easeIn(k * 0.7f + 0.3f);
            const float x = tx - 240.0f * (1.0f - e), y = ty + 380.0f * (1.0f - e);
            int j;
            for (j = 4; j >= 1; j--) {
                const float b = 1.0f - (float)j * 0.05f;
                quad(TX_GLOW, x - 240.0f * (b - 1.0f) * -0.06f * (float)j * 3.0f,
                     y + 380.0f * 0.06f * (float)j * 0.35f, 20.0f - (float)j * 2.0f, 20.0f - (float)j * 2.0f, 0.0f,
                     BL_ADD, 0xC8A8FFFFu, 0.5f * env * (1.0f - (float)j / 5.0f));
            }
            quad(TX_GLOW, x, y, 54.0f, 54.0f, 0.0f, BL_ADD, 0xFFF4B0FFu, 0.6f * env);
            quad(TX_STAR, x, y, 34.0f, 34.0f, t * 0.12f + (float)i, BL_ALPHA, (i % 3) ? 0xFFE860FFu : 0xFFFFFFFFu,
                 env);
        } else {
            /* the landing: a flash and a ring */
            const float f = (k - 1.0f) / 0.6f;
            quad(TX_GLOW, tx, ty, 46.0f + 34.0f * f, 46.0f + 34.0f * f, 0.0f, BL_ADD, 0xFFF4B0FFu,
                 0.6f * env * (1.0f - f));
            quad(TX_RING, tx, ty, 24.0f + 70.0f * f, 24.0f + 70.0f * f, 0.0f, BL_ADD, 0xFFE860FFu,
                 0.8f * env * (1.0f - f));
        }
    }
}

static void showChillOut(const PortSpiritShow* s, float t, float env) {
    Spot sp[8];
    int n, i;
    wash(0x80D8FFFFu, 0.22f * env);
    /* wind streaks blowing left to right */
    for (i = 0; i < 16; i++) {
        const float speed = 9.0f + rnd((unsigned)(s->serial * 5 + i)) * 6.0f;
        const float x = fmodf((float)i * 97.0f + t * speed, 900.0f) - 450.0f;
        const float y = -110.0f + rnd((unsigned)(s->serial * 3 + i)) * 230.0f + sinf(t * 0.05f + (float)i) * 8.0f;
        quad(TX_GLOW, x, y, 190.0f, 7.0f, 0.03f, BL_ADD, 0xE8FAFFFFu, 0.55f * env);
    }
    /* snowflakes turning as they drift */
    for (i = 0; i < 22; i++) {
        const float x = fmodf((float)i * 71.0f + t * (2.0f + rnd((unsigned)i * 7u)), 800.0f) - 400.0f;
        const float y = 240.0f - fmodf((float)i * 43.0f + t * (1.0f + rnd((unsigned)i * 3u)), 420.0f);
        quad(TX_SPARKLE, x, y, 20.0f, 20.0f, t * 0.04f + (float)i, BL_ADD, 0xFFFFFFFFu, 0.8f * env);
    }
    /* frost on each enemy */
    n = spots(1, -1, sp, 8);
    for (i = 0; i < n; i++) {
        quad(TX_GLOW, sp[i].x, sp[i].y + sp[i].h * 0.5f, 90.0f * sp[i].per, 110.0f * sp[i].per, 0.0f, BL_ADD,
             0x9AE8FFFFu, 0.32f * env * (0.8f + 0.2f * sinf(t * 0.1f)));
    }
}

static void showTimeOut(const PortSpiritShow* s, float t, float env) {
    int i;
    const float cx = 60.0f, cy = 40.0f, R = 120.0f;
    (void)s;
    wash(0x405070FFu, 0.3f * env);
    /* ripples spreading from the clock */
    for (i = 0; i < 3; i++) {
        const float ph = fmodf(t / 90.0f + (float)i / 3.0f, 1.0f);
        quad(TX_RING, cx, cy, 2.0f * R * (0.6f + ph * 2.2f), 2.0f * R * (0.6f + ph * 2.2f), 0.0f, BL_ADD, 0xFFF4B0FFu,
             0.3f * env * (1.0f - ph));
    }
    /* the clock face: a ring, twelve marks, its hands sweeping round and slowing to a stop */
    quad(TX_GLOW, cx, cy, 2.6f * R, 2.6f * R, 0.0f, BL_ADD, 0xFFE860FFu, 0.14f * env);
    quad(TX_RING, cx, cy, 2.25f * R, 2.25f * R, 0.0f, BL_ADD, 0xFFF0A0FFu, 0.55f * env);
    for (i = 0; i < 12; i++) {
        const float a = (float)i * PI / 6.0f;
        quad(TX_GLOW, cx + cosf(a) * R * 0.86f, cy + sinf(a) * R * 0.86f, (i % 3) ? 12.0f : 20.0f,
             (i % 3) ? 12.0f : 20.0f, 0.0f, BL_ADD, 0xFFFFFFFFu, env);
    }
    {
        const float k = easeOut(t / 150.0f);
        const float big = PI / 2.0f - k * 6.0f * PI, small = PI / 2.0f - k * PI;
        quad(TX_GLOW, cx + cosf(big) * R * 0.38f, cy + sinf(big) * R * 0.38f, R * 0.85f, 12.0f, big, BL_ADD,
             0xFFFFFFFFu, env);
        quad(TX_GLOW, cx + cosf(small) * R * 0.25f, cy + sinf(small) * R * 0.25f, R * 0.6f, 16.0f, small, BL_ADD,
             0xFFF0A0FFu, env);
        quad(TX_GLOW, cx, cy, 26.0f, 26.0f, 0.0f, BL_ADD, 0xFFFFFFFFu, env);
        if (t > 150.0f) {
            /* stopped: the face flashes once */
            const float f = clampf((t - 150.0f) / 30.0f, 0.0f, 1.0f);
            quad(TX_GLOW, cx, cy, 2.4f * R * (1.0f + f), 2.4f * R * (1.0f + f), 0.0f, BL_ADD, 0xFFFFFFFFu,
                 env * (1.0f - f) * 0.45f);
        }
    }
}

static void showUpAndAway(const PortSpiritShow* s, float t, float env) {
    Spot sp[8];
    int n, i, j;
    n = spots(1, -1, sp, 8);
    wash(0x203018FFu, 0.2f * env);
    for (i = 0; i < n; i++) {
        const float k = smooth((t - (float)i * 12.0f) / 30.0f);
        const float w = 70.0f * sp[i].per;
        quad(TX_GLOW, sp[i].x, sp[i].y + 160.0f, w * (0.6f + 0.4f * k), 520.0f, 0.0f, BL_ADD, 0xD8FFB0FFu,
             0.65f * k * env);
        quad(TX_GLOW, sp[i].x, sp[i].y + sp[i].h * 0.5f, 90.0f * sp[i].per, 90.0f * sp[i].per, 0.0f, BL_ADD,
             0xFFFFFFFFu, 0.28f * k * env);
        for (j = 0; j < 8; j++) {
            const float ph = fmodf(t / 50.0f + (float)j / 8.0f + (float)i * 0.13f, 1.0f);
            quad(TX_SPARKLE, sp[i].x + sinf((float)j * 2.1f + t * 0.05f) * w * 0.35f, sp[i].y + ph * 260.0f,
                 22.0f, 22.0f, t * 0.05f, BL_ADD, 0xFFFFFFFFu, k * env * sinf(ph * PI));
        }
    }
    (void)s;
}

static void showDisp(CameraId camId, void* param) {
    const PortSpiritShow* s = portPm64SpiritShowState();
    const float now = (float)(gp->retraceCount - s->start);
    const unsigned tint = kTint[s->spirit];
    float x, y, sc, an, al;
    (void)camId;
    (void)param;
    makeTextures();
    /* the power's show: in over 30 frames, out over the leave's first 25 */
    if (s->phase == PM64_SHOW_POWER || s->phase == PM64_SHOW_LEAVE) {
        const float pt = (float)(gp->retraceCount - s->powerStart);
        const float env = smooth(pt / 30.0f) * (s->phase == PM64_SHOW_LEAVE ? 1.0f - smooth(now / 25.0f) : 1.0f);
        if (env > 0.0f) {
            switch (s->spirit) {
                case 0:
                    showRefresh(s, pt, env, 0);
                    break;
                case 1:
                    showLullaby(s, pt, env);
                    break;
                case 2:
                    showStarStorm(s, pt, env);
                    break;
                case 3:
                    showChillOut(s, pt, env);
                    break;
                case 4:
                    showRefresh(s, pt, env, 1);
                    break;
                case 5:
                    showTimeOut(s, pt, env);
                    break;
                default:
                    showUpAndAway(s, pt, env);
                    break;
            }
        }
    }
    /* the Spirit */
    spiritPlace(s, now, &x, &y, &sc, &an, &al);
    if (s->phase == PM64_SHOW_ARRIVE || s->phase == PM64_SHOW_LEAVE) {
        drawSparkleTrail(s, now, tint);
    }
    drawSpiritLight(s, now, x, y, sc, al, tint);
    drawAnim(&sAnim, x, y, sc, an, 1, 0xFFFFFF00u | (unsigned)(al * 255.0f));
}

/* ===== The Star Beam's show (port/pm64_spirits.h PortBeamShow) ===================================================
 *
 * StarBeamSupport.inc.c's choreography in TTYD's time (each Paper Mario frame two here) and the effect's own art from
 * the ROM (EFFECT_PEACH_STAR_BEAM's graphics: the seven Spirits, Twink, the beam's texture; portPm64StarBeamPicture),
 * the Spirits in TTYD's sticker look: they come down in a slowly turning ring over Mario's head (circleRadius 48,
 * rotSpeed 5), the ring draws in to 24, they fly one by one (SpiritsFlyDelay: 5 apart, Twink last) on an arc to a
 * ring of 48 over the enemies, the beam comes down (the effect's column: its texture wrapped once round, five times
 * up, scrolling; prim 255/255/120, the Peach Beam's 240/80/200) with its shimmer bursts and the energy orb's wave,
 * fades, and they fly up and away; on a foe beyond it they scatter. Without the effect's art (a cache linked
 * before), the Spirits are their battle sprites and the beam a glow. */

#define BEAM_PICS 9 /* 0..6 the Spirits, 7 Twink, 8 the beam */
#define BEAM_STICKER 96
static unsigned char sBeamTex[BEAM_PICS][BEAM_STICKER * BEAM_STICKER * 4];
static int sBeamTexW[BEAM_PICS], sBeamOk[BEAM_PICS];
static unsigned sBeamGen;
static Pm64Anim sBeamAnim[PM64_SPIRITS]; /* (without the effect's art: each Spirit's idle row) */
static int sBeamAnimOk;
static unsigned sBeamAnimFrame;
static int sBeamShown;

/* straight RGBA (top row first) as a GX RGBA8 texture (4 x 4 tiles: AR then GB), side a multiple of 4 */
static void beamTiled(const unsigned char* rgba, int side, unsigned char* out) {
    int x, y;
    for (y = 0; y < side; y++) {
        for (x = 0; x < side; x++) {
            const int t = (y & 3) * 4 + (x & 3);
            unsigned char* tile = out + ((size_t)(y >> 2) * (side / 4) + (x >> 2)) * 64;
            const unsigned char* p = rgba + ((size_t)y * side + x) * 4;
            tile[t * 2] = p[3];
            tile[t * 2 + 1] = p[0];
            tile[32 + t * 2] = p[1];
            tile[32 + t * 2 + 1] = p[2];
        }
    }
}

static void beamTextures(void) {
    static unsigned char px[64 * 64 * 4], sticker[BEAM_STICKER * BEAM_STICKER * 4];
    int i, w, h, made = 0;
    makeTextures(); /* (the glow, sparkle and ring sheets the Spirit moves share: none until made) */
    if (sBeamGen == portPm64Generation() + 1) {
        return;
    }
    sBeamGen = portPm64Generation() + 1;
    for (i = 0; i < BEAM_PICS; i++) {
        sBeamOk[i] = 0;
        if (!portPm64StarBeamPicture(i, px, &w, &h)) {
            continue;
        }
        if (i == 8) {
            beamTiled(px, 32, sBeamTex[i]); /* (the beam's texture as it is, wrapped) */
            sBeamTexW[i] = 32;
        } else if (portStickerFromPictureFill(px, w, h, BEAM_STICKER, i == 7 ? 0.7f : 0.9f, sticker)) {
            beamTiled(sticker, BEAM_STICKER, sBeamTex[i]); /* (TTYD's sticker edge round the Spirit) */
            sBeamTexW[i] = BEAM_STICKER;
        } else {
            continue;
        }
        sBeamOk[i] = 1;
        made++;
    }
    printf("[starbeam] the effect's art from the ROM: %d of %d pictures\n", made, BEAM_PICS);
    fflush(stdout);
    sBeamAnimOk = 0;
    for (i = 0; i < PM64_SPIRITS; i++) {
        const Pm64Sprite* sp = portPm64NpcSprite(SPIRIT_SPRITE(i));
        if (sp != NULL && portPm64SpriteAnimCount(sp) > kIdleRow) {
            portPm64AnimStart(&sBeamAnim[i], sp, kIdleRow);
            sBeamAnimOk |= 1 << i;
        }
    }
}

/* the beam's texture wrapped (repeat both ways), added in colour rgba */
static void beamTexSetup(unsigned rgba) {
    GXTexObj obj;
    const GXColor c = {(u8)(rgba >> 24), (u8)(rgba >> 16), (u8)(rgba >> 8), (u8)rgba};
    GXInitTexObj(&obj, sBeamTex[8], 32, 32, GX_TF_RGBA8, GX_REPEAT, GX_REPEAT, GX_FALSE);
    GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
    quadSetup(sBeamTex[8], 32, 32, BL_ADD, rgba);
    GXLoadTexObj(&obj, GX_TEXMAP0);
    GXSetTevColor(GX_TEVREG0, c);
}

/* the column: x its middle, from ground gy up to ty (2D), half width hw; its texture wrapped once round the cylinder
   (the front half seen) and five times up its 1000 units (wy: world units it spans), scrolling down by scroll */
static void beamColumn(float x, float gy, float ty, float hw, float wy, float scroll, unsigned rgb, float alpha) {
    enum { STRIPS = 14 };
    int j;
    Mtx m;
    const float vTiles = wy / 1000.0f * 5.0f;
    if (alpha <= 0.0f || !sBeamOk[8]) {
        return;
    }
    beamTexSetup((rgb & 0xFFFFFF00u) | 0xFFu);
    PSMTXCopy(camGetPtr(CAMERA_2D)->view, m);
    GXLoadPosMtxImm(m, 0);
    GXSetCurrentMtx(0);
    for (j = 0; j < STRIPS; j++) {
        /* (each strip its own alpha: the cylinder's sides dimmer, as its edge-on faces; the foot fades in) */
        const float a0 = -PI / 2.0f + PI * (float)j / STRIPS, a1 = -PI / 2.0f + PI * (float)(j + 1) / STRIPS;
        const float x0 = x + sinf(a0) * hw, x1 = x + sinf(a1) * hw;
        const float u0 = (a0 + PI / 2.0f) / (2.0f * PI), u1 = (a1 + PI / 2.0f) / (2.0f * PI);
        const float side = 0.08f + 0.92f * cosf((a0 + a1) / 2.0f);
        const float foot = gy + (ty - gy) * 0.12f;
        const GXColor c = {(u8)(rgb >> 24), (u8)(rgb >> 16), (u8)(rgb >> 8),
                           (u8)(clampf(alpha * side, 0.0f, 1.0f) * 255.0f)};
        GXSetTevColor(GX_TEVREG0, c);
        GXBegin(GX_QUADS, GX_VTXFMT0, 4);
        /* the column above its foot */
        GXPosition3f32(x0, ty, 0.0f);
        GXTexCoord2f32(u0, scroll);
        GXPosition3f32(x0, foot, 0.0f);
        GXTexCoord2f32(u0, scroll + vTiles * 0.88f);
        GXPosition3f32(x1, foot, 0.0f);
        GXTexCoord2f32(u1, scroll + vTiles * 0.88f);
        GXPosition3f32(x1, ty, 0.0f);
        GXTexCoord2f32(u1, scroll);
        GXEnd();
        {
            const GXColor cf = {c.r, c.g, c.b, (u8)(c.a / 2)};
            GXSetTevColor(GX_TEVREG0, cf);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            GXPosition3f32(x0, foot, 0.0f);
            GXTexCoord2f32(u0, scroll + vTiles * 0.88f);
            GXPosition3f32(x0, gy, 0.0f);
            GXTexCoord2f32(u0, scroll + vTiles);
            GXPosition3f32(x1, gy, 0.0f);
            GXTexCoord2f32(u1, scroll + vTiles);
            GXPosition3f32(x1, foot, 0.0f);
            GXTexCoord2f32(u1, scroll + vTiles * 0.88f);
            GXEnd();
        }
    }
}

/* PM64's delays (frames, its), Twink (index 7 here, the effect's 0) last */
static const float kFlyDelay[8] = {0.0f, 5.0f, 10.0f, 15.0f, 20.0f, 25.0f, 30.0f, 35.0f};

/* where spirit i (0..6, 7 Twink) is now (world), its scale share and alpha; t frames into the phase */
static void beamSpirit(const PortBeamShow* b, int i, float t, int n, float out[3], float* alpha) {
    const float ringHome = 44.0f, ringTarget = 52.0f;
    float rot, r, cx, cy, cz, a;
    const float homeY = b->home[1] + 30.0f, targetY = b->target[1] + 46.0f;
    *alpha = 1.0f;
    rot = (float)(gp->retraceCount - b->start + (unsigned)b->serial * 37u) * (2.5f * PI / 180.0f);
    if (i == 7) {
        /* Twink: over the ring's middle (twinkYOffset 30) */
        a = 0.0f;
    } else {
        a = rot + (float)i * 2.0f * PI / (float)n;
    }
    cx = b->home[0];
    cy = homeY;
    cz = b->home[2];
    r = ringHome;
    switch (b->phase) {
        case PM64_BEAM_SHOW_APPEAR: {
            const float k = easeOut(t / 70.0f);
            cy = homeY + 150.0f * (1.0f - k);
            *alpha = smooth(t / 20.0f);
            break;
        }
        case PM64_BEAM_SHOW_SHRINK:
            r = ringHome + (24.0f - ringHome) * smooth(t / 30.0f);
            break;
        case PM64_BEAM_SHOW_FLY: {
            /* one by one, 5 (PM64) apart: up and over on an arc to the ring over the enemies */
            const float k = smooth((t - kFlyDelay[i] * 2.0f) / 60.0f);
            const float hx = cx + cosf(a) * 24.0f, hy = cy + (i == 7 ? 30.0f : sinf(a) * 24.0f * 0.42f),
                        hz = cz + sinf(a) * 24.0f * 0.3f;
            const float tx = b->target[0] + cosf(a) * ringTarget,
                        ty = targetY + (i == 7 ? 30.0f : sinf(a) * ringTarget * 0.42f),
                        tz = b->target[2] + sinf(a) * ringTarget * 0.3f;
            const float dist = fabsf(tx - hx);
            out[0] = hx + (tx - hx) * k;
            out[1] = hy + (ty - hy) * k + sinf(k * PI) * dist * 0.28f;
            out[2] = hz + (tz - hz) * k;
            return;
        }
        default:
            break;
    }
    if (b->phase >= PM64_BEAM_SHOW_FIRE) {
        cx = b->target[0];
        cy = targetY;
        cz = b->target[2];
        r = ringTarget;
    }
    /* (the ring seen from the stage's camera, a little from above: its far side higher, its near side lower) */
    out[0] = cx + (i == 7 ? 0.0f : cosf(a) * r);
    out[1] = cy + (i == 7 ? 30.0f : sinf(a) * r * 0.42f);
    out[2] = cz + (i == 7 ? 0.0f : sinf(a) * r * 0.3f);
    if (b->phase == PM64_BEAM_SHOW_LEAVE) {
        /* up 170 and away, 5 apart (SpiritsFlyAwayDelay) */
        const float k = easeIn((t - kFlyDelay[i] * 2.0f) / 40.0f);
        out[1] += 170.0f * k * 1.6f;
        *alpha = 1.0f - smooth(((t - kFlyDelay[i] * 2.0f) - 25.0f) / 15.0f);
    } else if (b->phase == PM64_BEAM_SHOW_SCATTER) {
        /* beyond it: flung out from the ring and up, fading (PEACH_STAR_BEAM_SPIRITS_SCATTER) */
        const float k = easeOut(t / 50.0f);
        out[0] += cosf(a) * 220.0f * k;
        out[1] += (90.0f + 60.0f * sinf((float)i * 1.7f)) * k;
        out[2] += sinf(a) * 60.0f * k;
        *alpha = 1.0f - smooth((t - 30.0f) / 40.0f);
    }
}

static void beamDisp(CameraId camId, void* param) {
    const PortBeamShow* b = portPm64BeamShowState();
    const float t = (float)(gp->retraceCount - b->start);
    const int peach = b->beam == PM64_BEAM_PEACH;
    const unsigned prim = peach ? 0xF050C8FFu : 0xFFFF78FFu;
    const int n = PM64_SPIRITS;
    float beamAlpha = 0.0f, gx, gy, per, topX, topY, perTop;
    int i, pass;
    (void)camId;
    (void)param;
    /* the beam: up over FIRE (30 a Paper Mario frame of 255: 17 here), down over FADE; out at once in SCATTER */
    if (b->phase == PM64_BEAM_SHOW_FIRE) {
        beamAlpha = smooth(t / 17.0f);
    } else if (b->phase == PM64_BEAM_SHOW_FADE) {
        beamAlpha = 1.0f - smooth(t / 18.0f);
    } else if (b->phase == PM64_BEAM_SHOW_SCATTER) {
        beamAlpha = 1.0f - smooth(t / 8.0f);
    }
    toScreen(b->target[0], 0.0f, b->target[2], &gx, &gy, &per);
    toScreen(b->target[0], 1000.0f, b->target[2], &topX, &topY, &perTop);
    if (beamAlpha > 0.0f) {
        const float hw = clampf(b->spread * 0.9f + 10.0f, 40.0f, 170.0f) * per;
        const float scroll = (float)(gp->retraceCount - b->fireStart) * -0.018f;
        /* its wide soft light (the effect's glow sheet, alpha 128 in the middle), then the column, a white core */
        quad(TX_GLOW, gx, gy + (topY - gy) * 0.3f, hw * 3.2f, (topY - gy) * 1.1f, 0.0f, BL_ADD, prim,
             0.3f * beamAlpha);
        if (sBeamOk[8]) {
            beamColumn(gx, gy, topY, hw, 1000.0f, scroll, prim, beamAlpha);
            beamColumn(gx, gy, topY, hw * 0.92f, 1000.0f, scroll * 0.7f + 0.37f, prim, beamAlpha);
            beamColumn(gx, gy, topY, hw * 0.45f, 1000.0f, scroll * 1.6f, 0xFFFFFFFFu, beamAlpha);
        } else {
            /* (a cache without the effect's art: a column of soft light, glow sheets stacked up from the ground
               past the screen's top, the beam's colour round a white core, scrolling up as the column does) */
            const float step = hw * 0.8f, off = fmodf(-scroll * 600.0f, step);
            float y;
            for (y = gy + off; y < 300.0f + step && y < topY + step; y += step) { /* (CAMERA_2D: y up) */
                const float fade = clampf((y - gy) / (hw * 1.5f), 0.25f, 1.0f);
                quad(TX_GLOW, gx, y, hw * 2.4f, step * 2.2f, 0.0f, BL_ADD, prim, 0.55f * fade * beamAlpha);
                quad(TX_GLOW, gx, y, hw * 1.0f, step * 2.2f, 0.0f, BL_ADD, 0xFFFFFFFFu, 0.5f * fade * beamAlpha);
            }
        }
        /* where it lands: a pool of light */
        quad(TX_GLOW, gx, gy, hw * 3.0f, hw * 0.9f, 0.0f, BL_ADD, prim, 0.8f * beamAlpha);
    }
    if (b->phase == PM64_BEAM_SHOW_FIRE) {
        /* the shimmer bursts at its middle (two, the Peach Beam three, 10 apart), then the energy orb's wave (at 40) */
        float mx, my, mp;
        toScreen(b->target[0], b->target[1] * 0.5f, b->target[2], &mx, &my, &mp);
        for (pass = 0; pass < (peach ? 3 : 2); pass++) {
            const float bt = t - (float)pass * 10.0f, k = easeOut(bt / 36.0f);
            if (bt < 0.0f || bt > 36.0f) {
                continue;
            }
            quad(TX_GLOW, mx, my, (40.0f + 160.0f * k) * mp, (40.0f + 160.0f * k) * mp, 0.0f, BL_ADD, 0xFFFFFFFFu,
                 0.8f * (1.0f - k));
            for (i = 0; i < 12; i++) {
                const float a = (float)i * 2.0f * PI / 12.0f + (float)pass * 0.26f;
                const float rr = (10.0f + 90.0f * k) * mp;
                quad(TX_SPARKLE, mx + cosf(a) * rr, my + sinf(a) * rr, 22.0f * mp, 22.0f * mp, bt * 0.08f, BL_ADD,
                     prim, 1.0f - k);
            }
        }
        {
            const float wt = t - 40.0f, k = easeOut(wt / 50.0f);
            if (wt >= 0.0f && wt <= 50.0f) {
                quad(TX_RING, gx, gy + 6.0f * per, (60.0f + 360.0f * k) * per, (18.0f + 100.0f * k) * per, 0.0f,
                     BL_ADD, prim, 0.9f * (1.0f - k));
            }
        }
    }
    /* the Spirits (the back of the ring first), Twink with them for the Peach Beam */
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < (peach ? 8 : 7); i++) {
            float w[3], alpha, sx, sy, sper, a, size;
            beamSpirit(b, i, t, n, w, &alpha);
            a = i == 7 ? 0.0f : (float)(gp->retraceCount - b->start + (unsigned)b->serial * 37u) * (2.5f * PI / 180.0f) +
                                    (float)i * 2.0f * PI / (float)n;
            if ((sinf(a) > 0.0f) != (pass == 0) && i != 7) {
                continue; /* (sin > 0: the far side, drawn first) */
            }
            if (i == 7 && pass == 0) {
                continue;
            }
            toScreen(w[0], w[1], w[2], &sx, &sy, &sper);
            size = (i == 7 ? 20.0f : 27.0f) * sper * (1.0f - 0.15f * (i == 7 ? 0.0f : sinf(a)));
            if (alpha <= 0.0f) {
                continue;
            }
            /* a soft light behind each, and the misc particles' twinkles round it (every 20 PM64 frames) */
            quad(TX_GLOW, sx, sy, size * 2.0f, size * 2.0f, 0.0f, BL_ADD, i == 7 ? 0xFFF0A0FFu : kTint[i],
                 0.45f * alpha);
            {
                const float ph = fmodf(t / 40.0f + rnd((unsigned)(b->serial * 13 + i)), 1.0f);
                const float jx = (rnd((unsigned)(b->serial * 7 + i * 3 + (int)(t / 40.0f))) - 0.5f) * size;
                quad(TX_SPARKLE, sx + jx, sy + size * (0.2f + ph * 0.6f), 14.0f * sper, 14.0f * sper, t * 0.1f,
                     BL_ADD, 0xFFFFFFFFu, alpha * sinf(ph * PI));
            }
            if (sBeamOk[i]) {
                quadTex(sBeamTex[i], BEAM_STICKER, BEAM_STICKER, 1.0f, 1.0f, sx, sy, size, size,
                        sinf(t * 0.06f + (float)i) * 0.08f, BL_ALPHA, 0xFFFFFF00u | (unsigned)(alpha * 255.0f));
            } else if (i < 7 && (sBeamAnimOk & (1 << i))) {
                drawAnim(&sBeamAnim[i], sx, sy - size * 0.5f, size / 80.0f, 0.0f, 1, /* (an NPC sprite: twice the effect's) */
                         0xFFFFFF00u | (unsigned)(alpha * 255.0f));
            }
        }
    }
}

static void beamFrame(void) {
    const PortBeamShow* b = portPm64BeamShowState();
    static const char* const kName[PM64_BEAM_SHOW_SCATTER + 1] = {
        "", "StarBeamAppear", "StarBeamShrink", "StarBeamFly", "StarBeamFire", "StarBeamFade", "StarBeamLeave",
        "StarBeamScatter"};
    int i;
    if (gp == NULL || !gp->inBattle || b->phase == PM64_BEAM_SHOW_NONE || b->phase > PM64_BEAM_SHOW_SCATTER ||
        gp->retraceCount - b->start > 1800u) {
        sBeamShown = 0;
        return;
    }
    beamTextures();
    if (sBeamAnimFrame != gp->retraceCount) {
        const unsigned d = gp->retraceCount - sBeamAnimFrame;
        for (i = 0; i < PM64_SPIRITS; i++) {
            if (sBeamAnimOk & (1 << i)) {
                portPm64AnimStep(&sBeamAnim[i], (float)(d > 4 ? 4 : d));
            }
        }
        sBeamAnimFrame = gp->retraceCount;
    }
    /* (the log's proof, and the tests' wait_vfx: StarBeamAppear .. StarBeamScatter) */
    portVfxDrawn(&sBeamShown, (const void*)(size_t)(b->serial * 8 + b->phase), kName[b->phase], b->beam, 1);
    sBeamShown = 1;
    dispEntry(CAMERA_2D, 449.0f, 1, beamDisp, NULL);
}

/* $TTYD_SPIRIT_SHEET=k (development): every row of Spirit k's battle sprite side by side, numbered */
static Pm64Anim sSheet[24];
static int sSheetN = -1;
static void sheetDisp(CameraId camId, void* param) {
    int i;
    char num[8];
    (void)camId;
    (void)param;
    for (i = 0; i < sSheetN; i++) {
        const float x = -260.0f + (float)(i % 8) * 74.0f, y = 120.0f - (float)(i / 8) * 120.0f;
        drawAnim(&sSheet[i], x, y, 1.0f, 0.0f, 0, 0xFFFFFFFFu);
        snprintf(num, sizeof(num), "%d", i);
        FontDrawStart();
        FontDrawColor((GXColor){0xFF, 0xFF, 0xFF, 0xFF});
        FontDrawScale(0.6f);
        FontDrawString(x - 10.0f, y - 6.0f, num);
    }
}

static void sheetFrame(void) {
    const char* e = getenv("TTYD_SPIRIT_SHEET");
    int i;
    if (e == NULL || portPm64Linked() == PM64_NONE) {
        return;
    }
    if (sSheetN < 0) {
        const Pm64Sprite* sp = portPm64NpcSprite(SPIRIT_SPRITE(atoi(e)));
        sSheetN = sp != NULL ? portPm64SpriteAnimCount(sp) : 0;
        sSheetN = sSheetN > 24 ? 24 : sSheetN;
        for (i = 0; i < sSheetN; i++) {
            portPm64AnimStart(&sSheet[i], sp, i);
        }
        printf("[spirits] sheet of Spirit %s: %d rows\n", e, sSheetN);
        fflush(stdout);
    }
    for (i = 0; i < sSheetN; i++) {
        portPm64AnimStep(&sSheet[i], 1.0f);
    }
    dispEntry(CAMERA_2D, 451.0f, 1, sheetDisp, NULL);
}

void portPm64SpiritShowFrame(void) {
    const PortSpiritShow* s = portPm64SpiritShowState();
    int row;
    static const char* const kName[PM64_SHOW_LEAVE + 1] = {"", "SpiritArrive", "SpiritCast", "SpiritPower",
                                                          "SpiritLeave"};
    sheetFrame();
    beamFrame(); /* (the Star Beam's own show) */
    if (gp == NULL || !gp->inBattle || s->spirit < 0 || s->spirit >= PM64_SPIRITS || s->phase == PM64_SHOW_NONE ||
        portPm64Linked() == PM64_NONE || gp->retraceCount - s->start > 1800u) {
        sShown = 0;
        return;
    }
    row = s->phase == PM64_SHOW_CAST || s->phase == PM64_SHOW_POWER ? kCastRow : kIdleRow;
    if (sAnimSpirit != s->spirit || sAnimRow != row || sAnimGen != portPm64Generation() || sLastSerial != (unsigned)s->serial) {
        const Pm64Sprite* sp = portPm64NpcSprite(SPIRIT_SPRITE(s->spirit));
        if (sp == NULL || portPm64SpriteAnimCount(sp) <= row) {
            return;
        }
        portPm64AnimStart(&sAnim, sp, row);
        sAnimSpirit = s->spirit;
        sAnimRow = row;
        sAnimGen = portPm64Generation();
        sAnimFrame = gp->retraceCount;
        sLastSerial = (unsigned)s->serial;
    }
    if (sAnimFrame != gp->retraceCount) {
        const unsigned d = gp->retraceCount - sAnimFrame;
        portPm64AnimStep(&sAnim, (float)(d > 4 ? 4 : d));
        sAnimFrame = gp->retraceCount;
    }
    {
        /* (the log's proof, and the tests' wait_vfx: SpiritArrive, SpiritCast, SpiritPower, SpiritLeave) */
        portVfxDrawn(&sShown, (const void*)(size_t)(s->serial * 8 + s->phase), kName[s->phase], s->spirit, 1);
    }
    sShown = 1;
    dispEntry(CAMERA_2D, 449.0f, 1, showDisp, NULL);
}
