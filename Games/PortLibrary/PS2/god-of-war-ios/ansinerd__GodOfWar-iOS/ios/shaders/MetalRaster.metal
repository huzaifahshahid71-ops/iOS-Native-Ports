#include <metal_stdlib>
using namespace metal;

// Must match GSGpuPacking / GSGpuShaders::kRaster constants bit-for-bit.
constant uint PRIM_WORDS = 40u;
constant uint STATE_WORDS = 32u;
constant uint PLANE_WORDS = 1048576u;

constant uint S_FBP = 0u;
constant uint S_FBW = 1u;
constant uint S_FPSM = 2u;
constant uint S_FBMSK = 3u;
constant uint S_ZBP = 4u;
constant uint S_ZPSM = 5u;
constant uint S_ZMASK = 6u;
constant uint S_SCISSOR_X = 7u;
constant uint S_SCISSOR_Y = 8u;
constant uint S_TBP0 = 9u;
constant uint S_TBW = 10u;
constant uint S_TPSM = 11u;
constant uint S_TEXMODE = 12u;
constant uint S_CSA = 13u;
constant uint S_TEXSIZE = 14u;
constant uint S_CLAMP_LO = 15u;
constant uint S_CLAMP_HI = 16u;
constant uint S_ALPHA = 17u;
constant uint S_ALPHA_FIX = 18u;
constant uint S_TEST = 19u;
constant uint S_FBA = 20u;
constant uint S_FLAGS = 21u;
constant uint S_TEXA = 22u;
constant uint S_FOGCOL = 23u;
constant uint S_CLUT = 24u;

constant uint F_IIP = 1u;
constant uint F_TME = 2u;
constant uint F_FGE = 4u;
constant uint F_ABE = 8u;
constant uint F_FST = 16u;
constant uint F_PABE = 32u;
constant uint F_LINEAR = 64u;
constant uint F_WRAP = 128u;

// Must match tools/ios/gs_metal.py _swizzle_defines() layout.
constant uint TABLE_C32 = 0u;
constant uint TABLE_Z32 = 65536u;
constant uint TABLE_C16 = 131072u;
constant uint TABLE_C16S = 262144u;
constant uint TABLE_Z16 = 393216u;
constant uint TABLE_Z16S = 524288u;
constant uint TABLE_P8 = 655360u;
constant uint TABLE_P4 = 917504u;

constant uint KIND_INVALID = 0u;
constant uint KIND_32 = 1u;
constant uint KIND_24 = 2u;
constant uint KIND_16 = 3u;
constant uint KIND_8 = 4u;
constant uint KIND_4 = 5u;

constant uint FMT_SX[14] = {6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u};
constant uint FMT_SY[14] = {5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u};
constant uint FMT_US[14] = {5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u};
constant uint FMT_BO[14] = {0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u};
constant uint FMT_MASK[14] = {0x3FFFFCu, 0x3FFFFCu, 0x3FFFFEu, 0x3FFFFEu, 0x3FFFFFu, 0x3FFFFFu, 0x3FFFFFu, 0x3FFFFFu, 0x3FFFFFu, 0x3FFFFCu, 0x3FFFFCu, 0x3FFFFEu, 0x3FFFFEu, 0u};
constant uint FMT_KIND[14] = {KIND_32, KIND_24, KIND_16, KIND_16, KIND_8, KIND_4, KIND_8, KIND_4, KIND_4, KIND_32, KIND_24, KIND_16, KIND_16, KIND_INVALID};
constant uint FMT_TABLE[14] = {TABLE_C32, TABLE_C32, TABLE_C16, TABLE_C16S, TABLE_P8, TABLE_P4, TABLE_C32, TABLE_C32, TABLE_C32, TABLE_Z32, TABLE_Z32, TABLE_Z16, TABLE_Z16S, 0u};

struct HwRasterParams {
    uint vpOriginX;     // native viewport min X
    uint vpOriginY;     // native viewport min Y
    uint vpWidth;       // native viewport width (1..2048)
    uint vpHeight;      // native viewport height (1..2048)
    uint scale;         // 1, 2, or 3
    uint hasHiresReads; // 1 if (reads & hiresPages).any(), else 0
    uint pad0;
    uint pad1;
};

struct HwVertexOut {
    float4 position [[position]];
    uint vPrim [[flat]];
};

// Conservative hardware vertex shader (adapted from GSGpuShaders::kHwVertex for Metal top-left NDC).
vertex HwVertexOut gsHwVertex(
    uint vid [[vertex_id]],
    device const uint *prims [[buffer(3)]],
    constant HwRasterParams &rp [[buffer(8)]])
{
    HwVertexOut out;
    uint p = vid / 6u;
    uint c = vid % 6u;
    device const uint *prim = prims + p * PRIM_WORDS;
    uint header = prim[0];
    uint type = header & 0xFFu;
    out.vPrim = p;

    float ox = float(rp.vpOriginX);
    float oy = float(rp.vpOriginY);
    float vw = float(rp.vpWidth);
    float vh = float(rp.vpHeight);

    if (type == 2u) {
        float centerShift = 0.5f / float(max(rp.scale, 1u));
        float2 v[3];
        for (uint i = 0u; i < 3u; ++i) {
            v[i] = float2(float(int(prim[3u + i * 2u])), float(int(prim[4u + i * 2u]))) / 16.0f + centerShift;
        }
        float2 e0 = v[1] - v[0];
        float2 e1 = v[2] - v[0];
        float orient = (e0.x * e1.y - e0.y * e1.x) >= 0.0f ? 1.0f : -1.0f;
        float2 n[3];
        bool usable = true;
        for (uint i = 0u; i < 3u; ++i) {
            float2 d = v[(i + 1u) % 3u] - v[i];
            float len = length(d);
            usable = usable && (len > 1.0e-3f);
            n[i] = (len > 1.0e-3f) ? (float2(d.y, -d.x) * (orient / len)) : float2(0.0f);
        }
        float2 corner[3];
        for (uint i = 0u; i < 3u; ++i) {
            float2 a = n[(i + 2u) % 3u];
            float2 b = n[i];
            float denom = 1.0f + dot(a, b);
            usable = usable && (denom > 0.1f);
            corner[i] = v[i] + (a + b) * (0.35f / max(denom, 0.1f));
        }
        if (usable) {
            if (c >= 3u) {
                out.position = float4(0.0f, 0.0f, 0.0f, 1.0f);
                return out;
            }
            float2 q = corner[c];
            out.position = float4(((q.x - ox) / vw) * 2.0f - 1.0f, 1.0f - ((q.y - oy) / vh) * 2.0f, 0.0f, 1.0f);
            return out;
        }
    }

    uint xr = prim[1u];
    uint yr = prim[2u];
    float x0, x1, y0, y1;
    if (type == 0u) {
        x0 = float(xr);
        x1 = x0 + 1.0f;
        y0 = float(yr);
        y1 = y0 + 1.0f;
    } else {
        x0 = float(xr & 0xFFFFu);
        x1 = float(xr >> 16u) + 1.0f;
        y0 = float(yr & 0xFFFFu);
        y1 = float(yr >> 16u) + 1.0f;
    }
    bool right = (c == 1u || c == 3u || c == 4u);
    bool bottom = (c == 2u || c == 4u || c == 5u);
    float px = right ? x1 : x0;
    float py = bottom ? y1 : y0;
    out.position = float4(((px - ox) / vw) * 2.0f - 1.0f, 1.0f - ((py - oy) / vh) * 2.0f, 0.0f, 1.0f);
    return out;
}

inline uint fmtOf(uint psm) {
    switch (psm & 0x3Fu) {
    case 0x00u: return 0u;
    case 0x01u: return 1u;
    case 0x02u: return 2u;
    case 0x0Au: return 3u;
    case 0x13u: return 4u;
    case 0x14u: return 5u;
    case 0x1Bu: return 6u;
    case 0x24u: return 7u;
    case 0x2Cu: return 8u;
    case 0x30u: return 9u;
    case 0x31u: return 10u;
    case 0x32u: return 11u;
    case 0x3Au: return 12u;
    }
    return 13u;
}

inline uint swzAt(device const uint *swz, uint index) {
    uint word = swz[index >> 1u];
    return (index & 1u) != 0u ? (word >> 16u) : (word & 0xFFFFu);
}

inline uint2 locate(device const uint *swz, uint f, uint base, uint bw, uint x, uint y) {
    uint sx = FMT_SX[f];
    uint sy = FMT_SY[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = (base >> 5u) + (y >> sy) * pagesPerRow + (x >> sx);
    uint entry = ((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx) + (x & ((1u << sx) - 1u));
    uint pixel = (page << (sx + sy)) + swzAt(swz, FMT_TABLE[f] + entry);
    uint bits = (pixel << FMT_US[f]) + FMT_BO[f];
    return uint2((bits >> 3u) & FMT_MASK[f], bits & 7u);
}

inline uint unpackAt(uint word, uint f, uint2 loc) {
    switch (FMT_KIND[f]) {
    case KIND_32: return word;
    case KIND_24: return word & 0x00FFFFFFu;
    case KIND_16: return (word >> ((loc.x & 2u) * 8u)) & 0xFFFFu;
    case KIND_8: return (word >> ((loc.x & 3u) * 8u)) & 0xFFu;
    case KIND_4: return (word >> ((loc.x & 3u) * 8u + loc.y)) & 0x0Fu;
    }
    return 0u;
}

inline uint bitsPerPixel(uint psm) {
    switch (psm) {
    case 0x02u: case 0x0Au: case 0x32u: case 0x3Au: return 16u;
    case 0x13u: case 0x1Bu: return 8u;
    case 0x14u: case 0x24u: case 0x2Cu: return 4u;
    }
    return 32u;
}

inline uint clampU8(int v) {
    return uint(clamp(v, 0, 255));
}

inline uint rgba5551To8888(uint c) {
    uint r = (c & 0x1Fu) << 3u;
    uint g = ((c >> 5u) & 0x1Fu) << 3u;
    uint b = ((c >> 10u) & 0x1Fu) << 3u;
    uint a = ((c >> 15u) & 0x01u) << 7u;
    return r | (g << 8u) | (b << 16u) | (a << 24u);
}

inline uint rgba8888To5551(uint c) {
    uint r = (c & 0xFFu) >> 3u;
    uint g = ((c >> 8u) & 0xFFu) >> 3u;
    uint b = ((c >> 16u) & 0xFFu) >> 3u;
    uint a = ((c >> 24u) & 0xFFu) >> 7u;
    return r | (g << 5u) | (b << 10u) | (a << 15u);
}

inline uint4 unpackColor(uint c) {
    return uint4(c & 0xFFu, (c >> 8u) & 0xFFu, (c >> 16u) & 0xFFu, c >> 24u);
}

inline int wrapCoordinate(int coord, int size, uint mode, uint regionMin, uint regionMax) {
    switch (mode & 3u) {
    case 0u: return size > 0 ? int(uint(coord) & uint(size - 1)) : 0;
    case 1u: return clamp(coord, 0, max(size - 1, 0));
    case 2u: return min(max(coord, int(regionMin)), int(regionMax));
    case 3u: return int((uint(coord) & regionMin) | regionMax);
    }
    return coord;
}

inline uint applyTexa(device const uint *st, uint psm, uint texel) {
    if (psm == 0u) return texel;
    uint texa = st[S_TEXA];
    uint ta0 = texa & 0xFFu;
    bool aem = ((texa >> 8u) & 1u) != 0u;
    uint ta1 = (texa >> 16u) & 0xFFu;
    bool rgbZero = (texel & 0x00FFFFFFu) == 0u;
    uint a = texel >> 24u;
    if (psm == 1u) {
        a = (aem && rgbZero) ? 0u : ta0;
    } else if (psm == 2u || psm == 10u) {
        a = ((a & 0x80u) != 0u) ? ta1 : ((aem && rgbZero) ? 0u : ta0);
    }
    return (texel & 0x00FFFFFFu) | (a << 24u);
}

inline uint clutEntry(device const uint *clut, uint version, uint index) {
    uint word = clut[(version & 127u) * 256u + ((index & 511u) >> 1u)];
    return (index & 1u) != 0u ? (word >> 16u) : (word & 0xFFFFu);
}

inline bool isFourBit(uint psm) { return psm == 0x14u || psm == 0x24u || psm == 0x2Cu; }
inline bool isEightBit(uint psm) { return psm == 0x13u || psm == 0x1Bu; }

inline uint lookupClut(device const uint *st, device const uint *clut, uint index) {
    uint mode = st[S_TEXMODE];
    uint cpsm = (mode >> 16u) & 0xFFu;
    uint csm = (mode >> 24u) & 0xFFu;
    uint csa = st[S_CSA];
    uint sourcePsm = st[S_TPSM];
    uint version = st[S_CLUT];
    bool sixteenBit = (cpsm == 2u || cpsm == 10u);
    uint csaMask = sixteenBit ? 0x1Fu : 0x0Fu;
    uint clutBase = (csa & csaMask) << 4u;
    uint sourceIndex = isFourBit(sourcePsm) ? (index & 0x0Fu) : index;
    uint clutIndex = (clutBase + sourceIndex) & (sixteenBit ? 0x1FFu : 0x0FFu);
    if (!sixteenBit && csm == 0u && isEightBit(sourcePsm)) {
        uint block = min((sourceIndex & 0xF0u) + clutBase, 240u);
        clutIndex = block + (sourceIndex & 0x0Fu);
    }
    if (cpsm == 0u) {
        return applyTexa(st, cpsm, clutEntry(clut, version, clutIndex) | (clutEntry(clut, version, clutIndex + 256u) << 16u));
    }
    if (cpsm == 1u) {
        return applyTexa(st, cpsm, (clutEntry(clut, version, clutIndex) | (clutEntry(clut, version, clutIndex + 256u) << 16u)) & 0x00FFFFFFu);
    }
    if (sixteenBit) {
        return applyTexa(st, cpsm, rgba5551To8888(clutEntry(clut, version, clutIndex)));
    }
    return 0xFFFF00FFu;
}

inline bool isPageHires(
    constant uint *hiresPages,
    device const uint *swz,
    int texW, int texH, uint wrapU, uint wrapV, uint minU, uint maxU, uint minV, uint maxV,
    uint f, uint tbp0, uint tbw, int u, int v)
{
    if (FMT_KIND[f] == KIND_INVALID) return false;
    u = wrapCoordinate(u, texW, wrapU, minU, maxU);
    v = wrapCoordinate(v, texH, wrapV, minV, maxV);
    uint2 loc = locate(swz, f, tbp0, tbw, uint(u), uint(v));
    uint page = min(loc.x >> 13u, 511u);
    return ((hiresPages[page >> 5u] >> (page & 31u)) & 1u) != 0u;
}

inline uint sampleTexelRaw(
    device const uint *st,
    device const uint *textureVram,
    device const uint *swz,
    device const uint *clut,
    constant uint *hiresPages,
    bool checkHires,
    uint planes,
    uint texPlane,
    uint psm, uint f, uint tbp0, uint tbw, int u, int v)
{
    uint raw = 0u;
    if (FMT_KIND[f] != KIND_INVALID) {
        uint2 loc = locate(swz, f, tbp0, tbw, uint(u), uint(v));
        uint chosenPlane = 0u;
        if (checkHires) {
            uint page = min(loc.x >> 13u, 511u);
            if (((hiresPages[page >> 5u] >> (page & 31u)) & 1u) != 0u) {
                chosenPlane = texPlane;
            }
        }
        uint wordIdx = min(loc.x >> 2u, PLANE_WORDS - 1u);
        raw = unpackAt(textureVram[wordIdx * planes + chosenPlane], f, loc);
    }
    switch (psm) {
    case 0x00u: case 0x30u: case 0x01u: case 0x31u:
        return applyTexa(st, psm, raw);
    case 0x02u: case 0x0Au: case 0x32u: case 0x3Au:
        return applyTexa(st, psm, rgba5551To8888(raw));
    case 0x13u: case 0x1Bu: case 0x14u: case 0x24u: case 0x2Cu:
        return lookupClut(st, clut, raw & 0xFFu);
    }
    return 0xFFFF00FFu;
}

inline uint sampleGridTexel(
    device const uint *st,
    device const uint *textureVram,
    device const uint *swz,
    device const uint *clut,
    constant uint *hiresPages,
    uint planes,
    int texW, int texH, uint wrapU, uint wrapV, uint minU, uint maxU, uint minV, uint maxV,
    uint psm, uint f, uint tbp0, uint tbw, int hu, int hv, int grid)
{
    int u = hu >= 0 ? (hu / grid) : -((-hu + grid - 1) / grid);
    int v = hv >= 0 ? (hv / grid) : -((-hv + grid - 1) / grid);
    uint texPlane = uint(hu - u * grid) + uint(hv - v * grid) * uint(grid);
    u = wrapCoordinate(u, texW, wrapU, minU, maxU);
    v = wrapCoordinate(v, texH, wrapV, minV, maxV);
    return sampleTexelRaw(st, textureVram, swz, clut, hiresPages, true, planes, texPlane, psm, f, tbp0, tbw, u, v);
}

inline uint bilinearLerp4(uint c00, uint c10, uint c01, uint c11, float fx, float fy) {
    float4 f00 = float4(unpackColor(c00));
    float4 f10 = float4(unpackColor(c10));
    float4 f01 = float4(unpackColor(c01));
    float4 f11 = float4(unpackColor(c11));
    float4 top = f00 + (f10 - f00) * fx;
    float4 bot = f01 + (f11 - f01) * fx;
    float4 val = top + (bot - top) * fy;
    uint4 q = uint4(clamp(int4(floor(val + 0.5f)), 0, 255));
    return q.r | (q.g << 8u) | (q.b << 16u) | (q.a << 24u);
}

inline uint sampleTexture(
    device const uint *st,
    device const uint *textureVram,
    device const uint *swz,
    device const uint *clut,
    constant uint *hiresPages,
    uint scale,
    bool hasHiresReads,
    uint gPlane,
    bool gCorner,
    float gCornerU,
    float gCornerV,
    float ss, float tt, float q, uint u, uint v)
{
    uint size = st[S_TEXSIZE];
    int texWi = int(size & 0xFFFFu);
    int texHi = int(size >> 16u);
    uint flags = st[S_FLAGS];
    float texUf, texVf;
    if ((flags & F_FST) != 0u) {
        texUf = float(u) / 16.0f;
        texVf = float(v) / 16.0f;
    } else {
        float invQ = 1.0f / (abs(q) > 1.0e-8f ? q : 1.0f);
        texUf = ss * invQ * float(texWi);
        texVf = tt * invQ * float(texHi);
    }
    uint lo = st[S_CLAMP_LO];
    uint hi = st[S_CLAMP_HI];
    uint wrapU = lo & 3u;
    uint wrapV = (lo >> 2u) & 3u;
    uint minU = (lo >> 4u) & 0x3FFu;
    uint maxU = (lo >> 14u) & 0x3FFu;
    uint minV = (lo >> 24u) | ((hi & 0x3u) << 8u);
    uint maxV = (hi >> 2u) & 0x3FFu;
    uint psm = st[S_TPSM];
    uint f = fmtOf(psm);
    uint tbp0 = st[S_TBP0];
    uint tbw = st[S_TBW];
    uint planes = scale * scale;

    if ((flags & F_LINEAR) == 0u) {
        if (hasHiresReads && scale > 1u && gCorner &&
            isPageHires(hiresPages, swz, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV,
                        f, tbp0, tbw, int(gCornerU), int(gCornerV))) {
            int wu = wrapCoordinate(int(gCornerU), texWi, wrapU, minU, maxU);
            int wv = wrapCoordinate(int(gCornerV), texHi, wrapV, minV, maxV);
            return sampleTexelRaw(st, textureVram, swz, clut, hiresPages, true, planes, gPlane, psm, f, tbp0, tbw, wu, wv);
        }
        int nu = int(texUf);
        int nv = int(texVf);
        uint texPlane = 0u;
        if (hasHiresReads && scale > 1u) {
            uint su = uint(clamp(int((texUf - float(nu)) * float(scale)), 0, int(scale) - 1));
            uint sv = uint(clamp(int((texVf - float(nv)) * float(scale)), 0, int(scale) - 1));
            texPlane = su + sv * scale;
        }
        int wu = wrapCoordinate(nu, texWi, wrapU, minU, maxU);
        int wv = wrapCoordinate(nv, texHi, wrapV, minV, maxV);
        return sampleTexelRaw(st, textureVram, swz, clut, hiresPages, hasHiresReads, planes, texPlane, psm, f, tbp0, tbw, wu, wv);
    }

    int grid = (hasHiresReads && scale > 1u && isPageHires(hiresPages, swz, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV,
                                                           f, tbp0, tbw, int(floor(texUf)), int(floor(texVf))))
                   ? int(scale)
                   : 1;
    float sampleU = (grid > 1) ? ((texUf - 0.5f) * float(grid)) : (texUf - 0.5f);
    float sampleV = (grid > 1) ? ((texVf - 0.5f) * float(grid)) : (texVf - 0.5f);
    int u0 = int(floor(sampleU));
    int v0 = int(floor(sampleV));
    float fx = sampleU - float(u0);
    float fy = sampleV - float(v0);
    uint c00, c10, c01, c11;
    if (grid == 1) {
        int wu0 = wrapCoordinate(u0, texWi, wrapU, minU, maxU);
        int wu1 = wrapCoordinate(u0 + 1, texWi, wrapU, minU, maxU);
        int wv0 = wrapCoordinate(v0, texHi, wrapV, minV, maxV);
        int wv1 = wrapCoordinate(v0 + 1, texHi, wrapV, minV, maxV);
        c00 = sampleTexelRaw(st, textureVram, swz, clut, hiresPages, hasHiresReads, planes, 0u, psm, f, tbp0, tbw, wu0, wv0);
        c10 = sampleTexelRaw(st, textureVram, swz, clut, hiresPages, hasHiresReads, planes, 0u, psm, f, tbp0, tbw, wu1, wv0);
        c01 = sampleTexelRaw(st, textureVram, swz, clut, hiresPages, hasHiresReads, planes, 0u, psm, f, tbp0, tbw, wu0, wv1);
        c11 = sampleTexelRaw(st, textureVram, swz, clut, hiresPages, hasHiresReads, planes, 0u, psm, f, tbp0, tbw, wu1, wv1);
    } else {
        c00 = sampleGridTexel(st, textureVram, swz, clut, hiresPages, planes, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV, psm, f, tbp0, tbw, u0, v0, grid);
        c10 = sampleGridTexel(st, textureVram, swz, clut, hiresPages, planes, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV, psm, f, tbp0, tbw, u0 + 1, v0, grid);
        c01 = sampleGridTexel(st, textureVram, swz, clut, hiresPages, planes, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV, psm, f, tbp0, tbw, u0, v0 + 1, grid);
        c11 = sampleGridTexel(st, textureVram, swz, clut, hiresPages, planes, texWi, texHi, wrapU, wrapV, minU, maxU, minV, maxV, psm, f, tbp0, tbw, u0 + 1, v0 + 1, grid);
    }
    return bilinearLerp4(c00, c10, c01, c11, fx, fy);
}

inline uint4 combineTexture(device const uint *st, uint4 vc, uint texel) {
    uint mode = st[S_TEXMODE];
    bool tcc = (mode & 0xFFu) != 0u;
    uint tfx = (mode >> 8u) & 0xFFu;
    int tr = int(texel & 0xFFu);
    int tg = int((texel >> 8u) & 0xFFu);
    int tb = int((texel >> 16u) & 0xFFu);
    int ta = int(texel >> 24u);
    int vr = int(vc.r);
    int vg = int(vc.g);
    int vb = int(vc.b);
    int va = int(vc.a);
    switch (tfx) {
    case 0u:
        return uint4(clampU8((tr * vr) >> 7), clampU8((tg * vg) >> 7), clampU8((tb * vb) >> 7), tcc ? clampU8((ta * va) >> 7) : uint(va));
    case 2u:
        return uint4(clampU8(((tr * vr) >> 7) + va), clampU8(((tg * vg) >> 7) + va), clampU8(((tb * vb) >> 7) + va), tcc ? clampU8(ta + va) : uint(va));
    case 3u:
        return uint4(clampU8(((tr * vr) >> 7) + va), clampU8(((tg * vg) >> 7) + va), clampU8(((tb * vb) >> 7) + va), tcc ? uint(ta) : uint(va));
    }
    return uint4(uint(tr), uint(tg), uint(tb), tcc ? uint(ta) : uint(va));
}

inline int pickRgb(uint sel, int cs, int cd) {
    if (sel == 0u) return cs;
    if (sel == 1u) return cd;
    return 0;
}

inline bool passesAlphaTest(uint test, uint alpha) {
    if ((test & 1u) == 0u) return true;
    uint atst = (test >> 1u) & 7u;
    uint aref = (test >> 4u) & 0xFFu;
    switch (atst) {
    case 0u: return false;
    case 1u: return true;
    case 2u: return alpha < aref;
    case 3u: return alpha <= aref;
    case 4u: return alpha == aref;
    case 5u: return alpha >= aref;
    case 6u: return alpha > aref;
    case 7u: return alpha != aref;
    }
    return true;
}

inline uint3 classifyAlphaTest(uint test, uint alpha, uint framePsm) {
    if (passesAlphaTest(test, alpha)) return uint3(1u, 1u, 1u);
    switch ((test >> 12u) & 3u) {
    case 1u: return uint3(1u, 1u, 0u);
    case 2u: return uint3(0u, 0u, 1u);
    case 3u: return (framePsm == 0u) ? uint3(1u, 0u, 0u) : uint3(1u, 1u, 0u);
    }
    return uint3(0u, 0u, 0u);
}

inline bool passesDestinationAlphaTest(uint test, uint framePsm, uint raw) {
    if (((test >> 14u) & 1u) == 0u) return true;
    bool datm = ((test >> 15u) & 1u) != 0u;
    if (framePsm == 0u) return (((raw >> 31u) & 1u) != 0u) == datm;
    if (framePsm == 2u || framePsm == 10u) return (((raw >> 15u) & 1u) != 0u) == datm;
    return true;
}

inline void storeVramAt(device uint *vram, uint planes, uint gPlane, uint f, uint2 loc, uint value) {
    uint index = min(loc.x >> 2u, PLANE_WORDS - 1u) * planes + gPlane;
    switch (FMT_KIND[f]) {
    case KIND_32:
        vram[index] = value;
        break;
    case KIND_24:
        vram[index] = (vram[index] & 0xFF000000u) | (value & 0x00FFFFFFu);
        break;
    case KIND_16: {
        device atomic_uint *avram = (device atomic_uint *)vram;
        uint shift = (loc.x & 2u) * 8u;
        atomic_fetch_and_explicit(&avram[index], ~(0xFFFFu << shift), memory_order_relaxed);
        atomic_fetch_or_explicit(&avram[index], (value & 0xFFFFu) << shift, memory_order_relaxed);
        break;
    }
    case KIND_8: {
        device atomic_uint *avram = (device atomic_uint *)vram;
        uint shift = (loc.x & 3u) * 8u;
        atomic_fetch_and_explicit(&avram[index], ~(0xFFu << shift), memory_order_relaxed);
        atomic_fetch_or_explicit(&avram[index], (value & 0xFFu) << shift, memory_order_relaxed);
        break;
    }
    case KIND_4: {
        device atomic_uint *avram = (device atomic_uint *)vram;
        uint shift = (loc.x & 3u) * 8u + loc.y;
        atomic_fetch_and_explicit(&avram[index], ~(0x0Fu << shift), memory_order_relaxed);
        atomic_fetch_or_explicit(&avram[index], (value & 0x0Fu) << shift, memory_order_relaxed);
        break;
    }
    }
}

inline uint loadVramAt(device const uint *vram, uint planes, uint gPlane, uint f, uint2 loc) {
    return unpackAt(vram[min(loc.x >> 2u, PLANE_WORDS - 1u) * planes + gPlane], f, loc);
}

// Fast geometry coverage + depth computation (no texture or CLUT access yet).
inline bool evalGeometry(
    device const uint *prim,
    device const uint *st,
    int subX,
    int subY,
    int x,
    int y,
    thread uint &zout,
    thread float &w0,
    thread float &w1,
    thread float &w2)
{
    uint sxReg = st[S_SCISSOR_X];
    uint syReg = st[S_SCISSOR_Y];
    if (x < int(sxReg & 0xFFFFu) || x > int(sxReg >> 16u) || y < int(syReg & 0xFFFFu) || y > int(syReg >> 16u)) {
        return false;
    }

    uint type = prim[0] & 0xFFu;
    uint xr = prim[1u];
    uint yr = prim[2u];

    if (type == 0u) {
        if (x != int(xr) || y != int(yr)) return false;
        zout = prim[3u];
        return true;
    }

    if (x < int(xr & 0xFFFFu) || x > int(xr >> 16u) || y < int(yr & 0xFFFFu) || y > int(yr >> 16u)) {
        return false;
    }

    if (type == 1u) {
        zout = prim[13u];
        return true;
    }

    // type == 2u: Triangle — exact 64-bit integer edge equations
    int vx[3], vy[3];
    for (uint i = 0u; i < 3u; ++i) {
        vx[i] = int(prim[3u + i * 2u]);
        vy[i] = int(prim[4u + i * 2u]);
    }
    int sgn = int(prim[9u]);
    int sx = x * 16 + subX;
    int sy = y * 16 + subY;
    float e[3];
    for (uint i = 0u; i < 3u; ++i) {
        uint a = (i + 1u) % 3u;
        uint b = (i + 2u) % 3u;
        int ea = -(vy[b] - vy[a]) * sgn;
        int eb = (vx[b] - vx[a]) * sgn;
        long edge = long(ea) * long(sx - vx[a]) + long(eb) * long(sy - vy[a]);
        bool bias = (ea > 0) || (ea == 0 && eb > 0);
        if (!(edge > 0 || (edge == 0 && bias))) {
            return false;
        }
        e[i] = float(edge);
    }

    float invArea = as_type<float>(prim[10u]);
    w0 = e[0] * invArea;
    w1 = e[1] * invArea;
    w2 = e[2] * invArea;

    float dzf = as_type<float>(prim[34u]) * w1 + as_type<float>(prim[35u]) * w2;
    float dzr = floor(dzf + 0.5f);
    uint zbase = prim[33u];
    zout = dzr >= 0.0f ? (dzr >= float(~zbase) ? 0xFFFFFFFFu : (zbase + uint(dzr)))
                       : (-dzr >= float(zbase) ? 0u : (zbase - uint(-dzr)));
    return true;
}

inline void shadeColorAndFog(
    device const uint *prim,
    device const uint *st,
    device const uint *textureVram,
    device const uint *swz,
    device const uint *clut,
    constant uint *hiresPages,
    uint scale,
    bool hasHiresReads,
    uint gPlane,
    int subX,
    int subY,
    int x,
    int y,
    float w0,
    float w1,
    float w2,
    thread uint4 &color,
    thread uint &fog)
{
    uint type = prim[0] & 0xFFu;
    if (type == 0u) {
        color = unpackColor(prim[4u]);
        fog = prim[5u];
        return;
    }

    uint flags = st[S_FLAGS];
    if (type == 1u) {
        color = unpackColor(prim[14u]);
        fog = prim[15u];
        if ((flags & F_TME) != 0u) {
            float px = float(x) + float(subX) / 16.0f;
            float py = float(y) + float(subY) / 16.0f;
            float ox = as_type<float>(prim[3u]);
            float oy = as_type<float>(prim[4u]);
            float scaleX = as_type<float>(prim[5u]);
            float scaleY = as_type<float>(prim[6u]);
            float u0f = as_type<float>(prim[7u]);
            float v0f = as_type<float>(prim[8u]);
            float u1f = as_type<float>(prim[9u]);
            float v1f = as_type<float>(prim[10u]);
            float texUf = u0f + (u1f - u0f) * ((px - ox) * scaleX);
            float texVf = v0f + (v1f - v0f) * ((py - oy) * scaleY);
            float cornerU = u0f + (u1f - u0f) * ((float(x) - ox) * scaleX);
            float cornerV = v0f + (v1f - v0f) * ((float(y) - oy) * scaleY);
            if ((flags & F_FST) != 0u) {
                cornerU = float(clamp(int(cornerU * 16.0f + 0.5f), 0, 0xFFFF)) / 16.0f;
                cornerV = float(clamp(int(cornerV * 16.0f + 0.5f), 0, 0xFFFF)) / 16.0f;
                uint su = uint(clamp(int(texUf * 16.0f + 0.5f), 0, 0xFFFF));
                uint sv = uint(clamp(int(texVf * 16.0f + 0.5f), 0, 0xFFFF));
                uint texel = sampleTexture(st, textureVram, swz, clut, hiresPages, scale, hasHiresReads, gPlane, true, cornerU, cornerV, 0.0f, 0.0f, 1.0f, su, sv);
                color = combineTexture(st, color, texel);
            } else {
                uint size = st[S_TEXSIZE];
                uint texel = sampleTexture(st, textureVram, swz, clut, hiresPages, scale, hasHiresReads, gPlane, true, cornerU, cornerV,
                                           texUf / max(float(size & 0xFFFFu), 1.0f),
                                           texVf / max(float(size >> 16u), 1.0f),
                                           1.0f, 0u, 0u);
                color = combineTexture(st, color, texel);
            }
        }
        return;
    }

    if ((flags & F_IIP) != 0u) {
        float4 c0 = float4(unpackColor(prim[17u]));
        float4 c1 = float4(unpackColor(prim[18u]));
        float4 c2 = float4(unpackColor(prim[19u]));
        float4 mixed = c0 * w0 + c1 * w1 + c2 * w2;
        color = uint4(clampU8(int(mixed.r)), clampU8(int(mixed.g)), clampU8(int(mixed.b)), clampU8(int(mixed.a)));
    } else {
        color = unpackColor(prim[19u]);
    }

    if ((flags & F_TME) != 0u) {
        uint texel;
        if ((flags & F_FST) != 0u) {
            uint uv0 = prim[29u];
            uint uv1 = prim[30u];
            uint uv2 = prim[31u];
            float fu = float(uv0 & 0xFFFFu) * w0 + float(uv1 & 0xFFFFu) * w1 + float(uv2 & 0xFFFFu) * w2;
            float fv = float(uv0 >> 16u) * w0 + float(uv1 >> 16u) * w1 + float(uv2 >> 16u) * w2;
            texel = sampleTexture(st, textureVram, swz, clut, hiresPages, scale, hasHiresReads, gPlane, false, 0.0f, 0.0f,
                                  0.0f, 0.0f, 1.0f, uint(int(fu)) & 0xFFFFu, uint(int(fv)) & 0xFFFFu);
        } else {
            float is = as_type<float>(prim[20u]) * w0 + as_type<float>(prim[23u]) * w1 + as_type<float>(prim[26u]) * w2;
            float it = as_type<float>(prim[21u]) * w0 + as_type<float>(prim[24u]) * w1 + as_type<float>(prim[27u]) * w2;
            float iq = as_type<float>(prim[22u]) * w0 + as_type<float>(prim[25u]) * w1 + as_type<float>(prim[28u]) * w2;
            texel = sampleTexture(st, textureVram, swz, clut, hiresPages, scale, hasHiresReads, gPlane, false, 0.0f, 0.0f,
                                  is, it, iq, 0u, 0u);
        }
        color = combineTexture(st, color, texel);
    }

    uint fogs = prim[32u];
    float ffog = float(fogs & 0xFFu) * w0 + float((fogs >> 8u) & 0xFFu) * w1 + float((fogs >> 16u) & 0xFFu) * w2;
    fog = clampU8(int(ffog));
}

fragment void gsHwFragment(
    HwVertexOut in [[stage_in]],
    device uint *vram [[buffer(0), raster_order_group(0)]],
    device const uint *swz [[buffer(1)]],
    device const uint *clut [[buffer(2)]],
    device const uint *prims [[buffer(3)]],
    device const uint *states [[buffer(4)]],
    device const uint *textureVram [[buffer(5)]],
    constant HwRasterParams &rp [[buffer(8)]],
    constant uint *hiresPages [[buffer(11)]])
{
    uint scale = rp.scale;
    int hx = int(in.position.x) + int(rp.vpOriginX * scale);
    int hy = int(in.position.y) + int(rp.vpOriginY * scale);
    int x = hx / int(scale);
    int y = hy / int(scale);
    uint pxSub = uint(hx - x * int(scale));
    uint pySub = uint(hy - y * int(scale));
    uint gPlane = pxSub + pySub * scale;
    uint planes = scale * scale;
    int subX = (scale > 1u) ? int((pxSub * 16u + scale / 2u) / scale) : 0;
    int subY = (scale > 1u) ? int((pySub * 16u + scale / 2u) / scale) : 0;

    device const uint *prim = prims + in.vPrim * PRIM_WORDS;
    uint s = prim[0] >> 8u;
    device const uint *st = states + s * STATE_WORDS;

    uint z = 0u;
    float w0 = 0.0f, w1 = 0.0f, w2 = 0.0f;
    if (!evalGeometry(prim, st, subX, subY, x, y, z, w0, w1, w2)) {
        return;
    }

    uint test = st[S_TEST];
    uint ztestMethod = ((test >> 16u) & 1u) != 0u ? ((test >> 17u) & 3u) : 1u;
    if (ztestMethod == 0u) {
        return;
    }

    uint flags = st[S_FLAGS];
    uint fpsm = st[S_FPSM];
    uint fbp = st[S_FBP];
    uint fbw = st[S_FBW];
    uint fbmsk = st[S_FBMSK];
    uint zbp = st[S_ZBP];
    uint zpsm = st[S_ZPSM];
    uint zf = fmtOf(zpsm);
    bool zValid = FMT_KIND[zf] != KIND_INVALID;
    bool zChecked = false;

    // Early-Z before texture/CLUT fetch when depth testing is enabled on textured primitives,
    // saving massive swizzled DRAM traffic on occluded character & scene geometry.
    uint2 zLoc = uint2(0u);
    bool hasZLoc = false;
    if ((flags & F_TME) != 0u && (ztestMethod == 2u || ztestMethod == 3u) && zValid) {
        zLoc = locate(swz, zf, zbp, fbw, uint(x), uint(y));
        hasZLoc = true;
        uint zval = loadVramAt(vram, planes, gPlane, zf, zLoc);
        bool zpass = (ztestMethod == 2u) ? (z >= zval) : (z > zval);
        if (!zpass) {
            return;
        }
        zChecked = true;
    }

    uint4 c = uint4(0u);
    uint fog = 0u;
    shadeColorAndFog(prim, st, textureVram, swz, clut, hiresPages, scale, rp.hasHiresReads != 0u,
                     gPlane, subX, subY, x, y, w0, w1, w2, c, fog);

    int r = int(c.r);
    int g = int(c.g);
    int b = int(c.b);
    int a = int(c.a);
    if ((flags & F_FGE) != 0u) {
        uint fogColor = st[S_FOGCOL];
        uint inverseFog = 255u - fog;
        r = int(((fog * uint(r)) >> 8u) + ((inverseFog * (fogColor & 0xFFu)) >> 8u)) & 0xFF;
        g = int(((fog * uint(g)) >> 8u) + ((inverseFog * ((fogColor >> 8u) & 0xFFu)) >> 8u)) & 0xFF;
        b = int(((fog * uint(b)) >> 8u) + ((inverseFog * ((fogColor >> 16u) & 0xFFu)) >> 8u)) & 0xFF;
    }

    uint3 mask = classifyAlphaTest(test, uint(a), fpsm);
    bool writeRgb = mask.x != 0u;
    bool writeAlpha = mask.y != 0u;
    bool writeDepth = mask.z != 0u;
    bool writesFramebuffer = writeRgb || writeAlpha;
    if (!writesFramebuffer && !writeDepth) {
        return;
    }

    bool abe = (flags & F_ABE) != 0u;
    bool preserveDestinationAlpha = writeRgb && !writeAlpha && fpsm == 0u;
    bool dateNeedsRead = ((test >> 14u) & 1u) != 0u && (fpsm == 0u || fpsm == 2u || fpsm == 10u);
    bool frmw = dateNeedsRead || (writesFramebuffer && (fbmsk != 0u || abe || preserveDestinationAlpha));

    uint ff = fmtOf(fpsm);
    bool fbValid = FMT_KIND[ff] != KIND_INVALID;
    uint2 fbLoc = (fbValid && (frmw || writesFramebuffer)) ? locate(swz, ff, fbp, fbw, uint(x), uint(y)) : uint2(0u);

    bool needZAddr = zValid && ((ztestMethod >= 2u) || (writeDepth && st[S_ZMASK] == 0u));
    if (needZAddr && !hasZLoc) {
        zLoc = locate(swz, zf, zbp, fbw, uint(x), uint(y));
    }

    // === RASTER ORDER GROUP CRITICAL SECTION ===
    uint raw = 0u;
    if (dateNeedsRead) {
        if (fbValid) {
            raw = loadVramAt(vram, planes, gPlane, ff, fbLoc);
        }
        if (!passesDestinationAlphaTest(test, fpsm, raw)) {
            return;
        }
    }

    if (!zChecked && (ztestMethod == 2u || ztestMethod == 3u)) {
        uint zval = zValid ? loadVramAt(vram, planes, gPlane, zf, zLoc) : 0u;
        bool zpass = (ztestMethod == 2u) ? (z >= zval) : (z > zval);
        if (!zpass) {
            return;
        }
    }

    uint fbrgba = 0u;
    if (frmw) {
        if (!dateNeedsRead && fbValid) {
            raw = loadVramAt(vram, planes, gPlane, ff, fbLoc);
        }
        fbrgba = raw;
        if (bitsPerPixel(fpsm) == 16u) {
            fbrgba = rgba5551To8888(fbrgba);
        } else if (fpsm == 1u) {
            fbrgba |= 0x80000000u;
        }
    }

    if (writesFramebuffer && fbValid) {
        if (abe && !((flags & F_PABE) != 0u && (a & 0x80) == 0)) {
            int dr = int(fbrgba & 0xFFu);
            int dg = int((fbrgba >> 8u) & 0xFFu);
            int db = int((fbrgba >> 16u) & 0xFFu);
            int da = int(fbrgba >> 24u);
            uint alphaReg = st[S_ALPHA];
            uint asel = alphaReg & 3u;
            uint bsel = (alphaReg >> 2u) & 3u;
            uint csel = (alphaReg >> 4u) & 3u;
            uint dsel = (alphaReg >> 6u) & 3u;
            int fix = int(st[S_ALPHA_FIX] & 0xFFu);
            int cAlpha = (csel == 0u) ? a : ((csel == 1u) ? da : fix);
            int br = ((pickRgb(asel, r, dr) - pickRgb(bsel, r, dr)) * cAlpha >> 7) + pickRgb(dsel, r, dr);
            int bg = ((pickRgb(asel, g, dg) - pickRgb(bsel, g, dg)) * cAlpha >> 7) + pickRgb(dsel, g, dg);
            int bb = ((pickRgb(asel, b, db) - pickRgb(bsel, b, db)) * cAlpha >> 7) + pickRgb(dsel, b, db);
            if ((flags & F_WRAP) != 0u) {
                r = br & 0xFF;
                g = bg & 0xFF;
                b = bb & 0xFF;
            } else {
                r = int(clampU8(br));
                g = int(clampU8(bg));
                b = int(clampU8(bb));
            }
        }
        if (writeAlpha && (st[S_FBA] & 1u) != 0u && fpsm != 1u) {
            a = a | 0x80;
        }
        uint pixel = uint(r) | (uint(g) << 8u) | (uint(b) << 16u) | (uint(a & 0xFF) << 24u);
        if (fbmsk != 0u) {
            pixel = (pixel & ~fbmsk) | (fbrgba & fbmsk);
        }
        if (preserveDestinationAlpha) {
            pixel = (pixel & 0x00FFFFFFu) | (fbrgba & 0xFF000000u);
        }
        if (!writeRgb && writeAlpha) {
            pixel = (pixel & 0xFF000000u) | (fbrgba & 0x00FFFFFFu);
        }
        if (bitsPerPixel(fpsm) == 16u) {
            pixel = rgba8888To5551(pixel);
        }
        storeVramAt(vram, planes, gPlane, ff, fbLoc, pixel);
    }

    if (writeDepth && st[S_ZMASK] == 0u && zValid) {
        storeVramAt(vram, planes, gPlane, zf, zLoc, z);
    }
}

struct VramLayoutParams {
    uint wordOffset;
    uint wordCount;
    uint srcPlanes;
    uint dstPlanes;
};

kernel void gsHostToInterleaved(
    device const uint *src [[buffer(0)]],
    device uint *dst [[buffer(1)]],
    constant VramLayoutParams &p [[buffer(8)]],
    uint gid [[thread_position_in_grid]])
{
    if (gid >= p.wordCount) return;
    uint w = p.wordOffset + gid;
    uint val = src[w];
    uint dstBase = w * p.dstPlanes;
    for (uint k = 0u; k < p.srcPlanes; ++k) {
        dst[dstBase + k] = val;
    }
}

kernel void gsInterleavedToHost(
    device const uint *src [[buffer(0)]],
    device uint *dst [[buffer(1)]],
    constant VramLayoutParams &p [[buffer(8)]],
    uint gid [[thread_position_in_grid]])
{
    if (gid >= p.wordCount) return;
    uint w = p.wordOffset + gid;
    dst[w] = src[w * p.srcPlanes];
}

kernel void gsConvertVramLayout(
    device const uint *src [[buffer(0)]],
    device uint *dst [[buffer(1)]],
    constant VramLayoutParams &p [[buffer(8)]],
    uint gid [[thread_position_in_grid]])
{
    if (gid >= p.wordCount) return;
    uint w = p.wordOffset + gid;
    uint val = src[w * p.srcPlanes];
    uint dstBase = w * p.dstPlanes;
    for (uint k = 0u; k < p.dstPlanes; ++k) {
        dst[dstBase + k] = val;
    }
}
