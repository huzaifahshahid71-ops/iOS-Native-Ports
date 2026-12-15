#include <metal_stdlib>
using namespace metal;

struct HwUniforms {
    float2 uInvSize;
    float2 uTexSize;
    float2 uTexDim;
    float2 uRtClamp;
    float2 uRtPx;
    float uPxScale;
    float uFix;
    float uZMax;
    float uZAliasMax;
    float uTa0;
    float uTa1;
    float uBlendScale;
    int uReinterp;
    int uDate;
    int uDatm;
    int uSwBlend;
    int uColClamp;
    int uZAlias;
    int uZAliasWrite;
    int uZTex;
    int uIndexed;
    int uLinear;
    int uTme;
    int uFst;
    int uTfx;
    int uTcc;
    int uIip;
    int uAniso;
    int uRtTex24;
    int uAem;
    int uAte;
    int uAtst;
    int uAref;
    int uFailTint;
    int uPass;
    int _pad0;
    int4 uAbcd;
    int4 uTexFmt;
    int4 uTexFmt2;
    int4 uRtFmt;
    int4 uRtFmt2;
    int4 uTex0;
    int4 uWrap;
};

struct ShuffleUniforms {
    float2 uInvSize;
    float uZMax;
    float uScale;
    int uSrcZ;
    int uHd;
    int4 uTexa;
};

struct PresentUniforms {
    int4 uSrcOffset;
    int uSrcEdge;
    int _pad0;
    int _pad1;
    int _pad2;
};

struct ClearUniforms {
    float4 color;
    float depth;
    float _pad0;
    float _pad1;
    float _pad2;
};

// ---------------------------------------------------------------------------
// Shared reinterpreting fetch helper
// ---------------------------------------------------------------------------
static inline uint hwTab(uint i, texture2d<uint, access::sample> uTables) {
    uint w = uTables.get_width();
    uint h = uTables.get_height();
    uint x = min(i & 2047u, w > 0u ? w - 1u : 0u);
    uint y = min(i >> 11u, h > 0u ? h - 1u : 0u);
    return uTables.read(uint2(x, y), 0).r;
}

static inline float4 hwReinterpretTexel(
    int2 p,
    float2 sub,
    constant HwUniforms &u,
    texture2d<uint, access::sample> uTables,
    texture2d<float, access::sample> uRtColor,
    texture2d<float, access::sample> uPalette)
{
    uint x = uint(p.x), y = uint(p.y);
    uint psx = uint(u.uTexFmt.x), psy = uint(u.uTexFmt.y);
    uint pagesPerRow = (uint(u.uTex0.y) * 64u) >> psx;
    uint page = (uint(u.uTex0.x) >> 5u) + (y >> psy) * pagesPerRow + (x >> psx);
    uint entry = ((uint(u.uTex0.x) & 31u) << (psx + psy)) +
                 ((y & ((1u << psy) - 1u)) << psx) +
                 (x & ((1u << psx) - 1u));
    uint pixelIndex = (page << uint(u.uTexFmt.z)) + hwTab(uint(u.uTexFmt2.z) + entry, uTables);
    uint bitpos = (pixelIndex << uint(u.uTexFmt.w)) + uint(u.uTexFmt2.x);
    uint B = uint(u.uRtFmt.w);
    uint rtIdx = bitpos / B;
    uint within = bitpos % B;
    uint rtBase = uint(u.uRtFmt2.y) << uint(u.uRtFmt.z);
    if (rtIdx < rtBase)
        return float4(1.0, 0.0, 1.0, 1.0);
    uint rel = rtIdx - rtBase;
    uint rpage = rel >> uint(u.uRtFmt.z);
    uint inpage = rel & ((1u << uint(u.uRtFmt.z)) - 1u);
    uint e = hwTab(uint(u.uRtFmt2.x) + inpage, uTables);
    uint rpsx = uint(u.uRtFmt.x), rpsy = uint(u.uRtFmt.y);
    uint fbw = uint(u.uRtFmt2.z);
    uint px = (rpage % fbw) * (1u << rpsx) + (e & ((1u << rpsx) - 1u));
    uint py = (rpage / fbw) * (1u << rpsy) + (e >> rpsx);
    int2 rtDim = int2(uRtColor.get_width(), uRtColor.get_height());
    float2 hs = float2(rtDim) / u.uRtPx;
    float2 own = float2(float(px), float(py));
    int2 lo = int2(floor(own * hs + 0.001));
    int2 hi = max(lo, int2(ceil((own + 1.0) * hs - 0.001)) - 1);
    int2 hp = clamp(int2(floor((own + clamp(sub, 0.0, 1.0)) * hs + 0.001)), lo, hi);
    hp = clamp(hp, int2(0), max(rtDim - 1, int2(0)));
    float4 c = uRtColor.read(uint2(hp), 0) * 255.0;
    c = floor(c + 0.5);
    uint word;
    if (B == 32u)
        word = uint(c.r) | (uint(c.g) << 8u) | (uint(c.b) << 16u) | (uint(c.a) << 24u);
    else
        word = (c.a >= 128.0 ? 0x8000u : 0u) | ((uint(c.b) >> 3u) << 10u) |
               ((uint(c.g) >> 3u) << 5u) | (uint(c.r) >> 3u);
    uint bits = uint(u.uTexFmt2.y);
    uint value = (bits >= 32u) ? (word >> within) : ((word >> within) & ((1u << bits) - 1u));
    int kind = u.uTexFmt2.w;
    if (kind == 0)
        return float4(float(value & 255u), float((value >> 8u) & 255u),
                      float((value >> 16u) & 255u), float((value >> 24u) & 255u)) / 255.0;
    if (kind == 1)
        return float4(float(value & 255u), float((value >> 8u) & 255u),
                      float((value >> 16u) & 255u), 128.0) / 255.0;
    if (kind == 2) {
        float3 rgb = float3(float(value & 31u), float((value >> 5u) & 31u),
                            float((value >> 10u) & 31u)) * 8.0;
        return float4(rgb, ((value & 0x8000u) != 0u) ? 128.0 : 0.0) / 255.0;
    }
    uint palW = max(uPalette.get_width(), 1u);
    return uPalette.read(uint2(min(value & 255u, palW - 1u), 0u), 0);
}

// ---------------------------------------------------------------------------
// Program 1: Main GS Rasterizer
// ---------------------------------------------------------------------------
struct HwVertexIn {
    float2 aPos [[attribute(0)]];
    float  aZ [[attribute(1)]];
    float4 aCol [[attribute(2)]];
    float3 aSTQ [[attribute(3)]];
    float2 aUV [[attribute(4)]];
    float4 aUVClamp [[attribute(5)]];
};

struct HwVaryings {
    float4 position [[position]];
    float4 vCol [[center_no_perspective]];
    float4 vColFlat [[flat]];
    float3 vSTQ [[center_no_perspective]];
    float2 vUV [[center_no_perspective]];
    float4 vUVClamp [[flat]];
};

struct HwFragOut {
    float4 oColor [[color(0), index(0)]];
    float4 oBlend [[color(0), index(1)]];
};

vertex HwVaryings hwMainVs(HwVertexIn in [[stage_in]], constant HwUniforms &u [[buffer(1)]]) {
    HwVaryings out;
    float2 ndc = in.aPos * u.uInvSize * 2.0 - 1.0;
    out.position = float4(ndc.x, -ndc.y, in.aZ, 1.0);
    out.vCol = in.aCol;
    out.vColFlat = in.aCol;
    out.vSTQ = in.aSTQ;
    out.vUV = in.aUV;
    out.vUVClamp = in.aUVClamp;
    return out;
}

static inline float4 indexedTexel(
    int2 p,
    constant HwUniforms &u,
    texture2d<float, access::sample> uTex,
    texture2d<float, access::sample> uIdxPalette)
{
    int2 size = max(int2(u.uTexDim), int2(1));
    if (u.uWrap.x == 0) {
        p.x = ((size.x & (size.x - 1)) == 0) ? (p.x & (size.x - 1)) : (((p.x % size.x) + size.x) % size.x);
    } else {
        p.x = clamp(p.x, 0, size.x - 1);
    }
    if (u.uWrap.y == 0) {
        p.y = ((size.y & (size.y - 1)) == 0) ? (p.y & (size.y - 1)) : (((p.y % size.y) + size.y) % size.y);
    } else {
        p.y = clamp(p.y, 0, size.y - 1);
    }
    int2 texDim = max(int2(uTex.get_width(), uTex.get_height()), int2(1));
    int2 tp = clamp(p, int2(0), texDim - 1);
    int idx = int(uTex.read(uint2(tp), 0).r * 255.0 + 0.5);
    int palW = max(int(uIdxPalette.get_width()), 1);
    return uIdxPalette.read(uint2(clamp(idx, 0, palW - 1), 0), 0);
}

static inline float clamp255(float v) { return clamp(floor(v), 0.0, 255.0); }

static inline bool alphaPasses(float a, int atst, int aref) {
    int ai = int(a);
    switch (atst) {
        case 0: return false;
        case 1: return true;
        case 2: return ai < aref;
        case 3: return ai <= aref;
        case 4: return ai == aref;
        case 5: return ai >= aref;
        case 6: return ai > aref;
        default: return ai != aref;
    }
}

static inline float3 blendSel(int sel, float3 cs, float3 cd) {
    return sel == 0 ? cs : sel == 1 ? cd : float3(0.0);
}

static inline HwFragOut hwMainEval(
    HwVaryings in,
    constant HwUniforms &u,
    texture2d<float, access::sample> uTex,
    texture2d<float, access::sample> uIdxPalette,
    texture2d<uint, access::sample> uTables,
    texture2d<float, access::sample> uRtColor,
    texture2d<float, access::sample> uPalette,
    texture2d<float, access::sample> uDest,
    sampler sTex)
{
    uint zFrag = uint(clamp(in.position.z, 0.0, 1.0) * u.uZAliasMax + 0.5);
    int2 fragPx = int2(in.position.xy);
    if (u.uZAlias != 0) {
        int2 dDim = max(int2(uDest.get_width(), uDest.get_height()), int2(1));
        float4 d = floor(uDest.read(uint2(clamp(fragPx, int2(0), dDim - 1)), 0) * 255.0 + 0.5);
        uint zd = uint(d.r) | (uint(d.g) << 8u) | (uint(d.b) << 16u);
        int ztst = u.uZAlias - 1;
        bool pass = ztst == 1 || (ztst == 2 && zFrag >= zd) || (ztst == 3 && zFrag > zd);
        if (!pass) discard_fragment();
    }
    if (u.uDate != 0) {
        int2 dDim = max(int2(uDest.get_width(), uDest.get_height()), int2(1));
        bool bit = uDest.read(uint2(clamp(fragPx, int2(0), dDim - 1)), 0).a >= 0.5;
        if (bit != (u.uDatm != 0)) discard_fragment();
    }
    float4 v = (u.uIip != 0) ? in.vCol : in.vColFlat;
    float3 rgb = v.rgb;
    float a = v.a;
    if (u.uTme != 0) {
        float q = (abs(in.vSTQ.z) < 1e-30) ? 1e-30 : in.vSTQ.z;
        float2 uv = (u.uFst != 0) ? in.vUV : (in.vSTQ.xy / q) * u.uTexDim;
        uv = clamp(uv, in.vUVClamp.xy, in.vUVClamp.zw);
        bool needSubPx = (u.uReinterp != 0) || (u.uZTex != 0) || (u.uIndexed == 0 && u.uLinear == 0);
        bool needAniso = (u.uAniso > 1) && (u.uReinterp == 0) && (u.uZTex == 0) && (u.uLinear != 0);
        float2 uvPs2 = uv;
        float2 subPx = float2(0.0);
        float2 anisoAxis = float2(0.0);
        int anisoTaps = 1;
        if (needSubPx || needAniso) {
            float2 stepX = dfdx(uv) * u.uPxScale;
            float2 stepY = dfdy(uv) * u.uPxScale;
            if (needSubPx) {
                float2 hostPx = in.position.xy - 0.5;
                float2 ps2Px = floor(hostPx / u.uPxScale + 0.001);
                float2 inPx = (hostPx - ps2Px * u.uPxScale) / u.uPxScale;
                float2 dIn = inPx.x * stepX + inPx.y * stepY;
                subPx = clamp(select(dIn, 1.0 + dIn, dIn < float2(0.0)), 0.0, 0.999);
                uvPs2 = floor((uv - dIn) * 16.0 + 0.015625) / 16.0;
            }
            if (needAniso) {
                bool anisoX = dot(stepX, stepX) >= dot(stepY, stepY);
                anisoAxis = (anisoX ? stepX : stepY) / u.uPxScale;
                float anisoMinor = length(anisoX ? stepY : stepX) / u.uPxScale;
                anisoTaps = clamp(int(ceil(length(anisoAxis) / max(anisoMinor, 1.0) - 0.01)), 1, u.uAniso);
            }
        }
        if (u.uLinear == 0)
            uv = floor(uv * 16.0 + 0.015625) / 16.0;
        float4 t;
        if (u.uReinterp != 0) {
            bool pt = u.uLinear == 0;
            int2 ip = int2(floor(pt ? uvPs2 : uv));
            ip = int2(clamp(ip.x, 0, u.uTex0.z - 1), clamp(ip.y, 0, u.uTex0.w - 1));
            t = hwReinterpretTexel(ip, pt ? subPx : uv - floor(uv), u, uTables, uRtColor, uPalette) * 255.0;
        } else if (u.uIndexed != 0) {
            if (u.uLinear != 0) {
                if (anisoTaps <= 1) {
                    float2 f = uv - 0.5;
                    int2 i0 = int2(floor(f));
                    float2 w = f - float2(i0);
                    t = mix(mix(indexedTexel(i0, u, uTex, uIdxPalette),
                                indexedTexel(i0 + int2(1, 0), u, uTex, uIdxPalette), w.x),
                            mix(indexedTexel(i0 + int2(0, 1), u, uTex, uIdxPalette),
                                indexedTexel(i0 + int2(1, 1), u, uTex, uIdxPalette), w.x), w.y) * 255.0;
                } else {
                    t = float4(0.0);
                    for (int i = 0; i < anisoTaps; ++i) {
                        float2 f = uv + anisoAxis * ((float(i) + 0.5) / float(anisoTaps) - 0.5) - 0.5;
                        int2 i0 = int2(floor(f));
                        float2 w = f - float2(i0);
                        t += mix(mix(indexedTexel(i0, u, uTex, uIdxPalette),
                                     indexedTexel(i0 + int2(1, 0), u, uTex, uIdxPalette), w.x),
                                 mix(indexedTexel(i0 + int2(0, 1), u, uTex, uIdxPalette),
                                     indexedTexel(i0 + int2(1, 1), u, uTex, uIdxPalette), w.x), w.y);
                    }
                    t = t / float(anisoTaps) * 255.0;
                }
            } else {
                t = indexedTexel(int2(floor(uv)), u, uTex, uIdxPalette) * 255.0;
            }
        } else if (u.uZTex != 0) {
            float2 zhost = float2(uTex.get_width(), uTex.get_height());
            float2 zk = zhost / u.uTexSize;
            float2 zp = (zk.x > 1.0 || zk.y > 1.0) ? floor((floor(uvPs2) + subPx) * zk + 0.001) : floor(uv * zk + 0.001);
            float zf = uTex.sample(sTex, (zp + 0.5) / zhost).r;
            uint zi = uint(clamp(zf, 0.0, 1.0) * u.uZMax + 0.5);
            if (u.uZTex == 16) {
                float3 zrgb = float3(float(zi & 31u), float((zi >> 5u) & 31u), float((zi >> 10u) & 31u)) * 8.0;
                t = float4(zrgb, ((zi & 0x8000u) != 0u) ? 128.0 : 0.0);
            } else {
                t = float4(float(zi & 255u), float((zi >> 8u) & 255u), float((zi >> 16u) & 255u), 128.0);
            }
        } else if (u.uLinear == 0) {
            float2 host = float2(uTex.get_width(), uTex.get_height());
            float2 k = host / u.uTexSize;
            float2 hp;
            if (k.x > 1.0 || k.y > 1.0) {
                float2 tp = floor(mix(uvPs2, clamp(uvPs2, float2(0.0), u.uTexDim - 1.0 / 64.0), u.uRtClamp));
                hp = floor((tp + subPx) * k + 0.001);
            } else {
                hp = floor(uv * k + 0.001);
            }
            t = uTex.sample(sTex, (hp + 0.5) / host) * 255.0;
        } else {
            uv = mix(uv, clamp(uv, float2(0.5), u.uTexDim - 0.5), u.uRtClamp);
            float2 host = float2(uTex.get_width(), uTex.get_height());
            float2 k = host / u.uTexSize;
            if (anisoTaps > 1) {
                t = float4(0.0);
                for (int i = 0; i < anisoTaps; ++i)
                    t += uTex.sample(sTex, (uv + anisoAxis * ((float(i) + 0.5) / float(anisoTaps) - 0.5)) / u.uTexSize, level(0.0));
                t = t / float(anisoTaps) * 255.0;
            } else {
                t = uTex.sample(sTex, (uv - 0.5 + 0.5 / k) / u.uTexSize) * 255.0;
            }
        }
        t = floor(t + 0.5);
        if (u.uRtTex24 == 1)
            t.a = (u.uAem != 0 && t.r + t.g + t.b == 0.0) ? 0.0 : u.uTa0;
        else if (u.uRtTex24 == 2)
            t.a = (u.uAem != 0 && t.r + t.g + t.b == 0.0) ? 0.0 : ((t.a >= 128.0) ? u.uTa1 : u.uTa0);
        float ta = (u.uTcc != 0) ? t.a : v.a;
        if (u.uTfx == 0) {
            rgb = float3(clamp255(t.r * v.r / 128.0), clamp255(t.g * v.g / 128.0), clamp255(t.b * v.b / 128.0));
            a = (u.uTcc != 0) ? clamp255(t.a * v.a / 128.0) : v.a;
        } else if (u.uTfx == 1) {
            rgb = t.rgb;
            a = ta;
        } else if (u.uTfx == 2) {
            rgb = float3(clamp255(t.r * v.r / 128.0 + v.a), clamp255(t.g * v.g / 128.0 + v.a), clamp255(t.b * v.b / 128.0 + v.a));
            a = (u.uTcc != 0) ? clamp255(t.a + v.a) : v.a;
        } else {
            rgb = float3(clamp255(t.r * v.r / 128.0 + v.a), clamp255(t.g * v.g / 128.0 + v.a), clamp255(t.b * v.b / 128.0 + v.a));
            a = ta;
        }
    }
    if (u.uPass != 0) {
        bool pass = (u.uAte == 0) || alphaPasses(a, u.uAtst, u.uAref);
        if (u.uPass == 1 && !pass) discard_fragment();
        if (u.uPass == 2 && pass) discard_fragment();
        if (u.uPass == 2 && u.uFailTint != 0) { rgb = float3(255.0, 0.0, 255.0); a = 128.0; }
    }
    if (u.uSwBlend != 0) {
        int2 dDim = max(int2(uDest.get_width(), uDest.get_height()), int2(1));
        float4 d = floor(uDest.read(uint2(clamp(fragPx, int2(0), dDim - 1)), 0) * 255.0 + 0.5);
        float3 cs = floor(rgb);
        float c = u.uAbcd.z == 0 ? a : u.uAbcd.z == 1 ? d.a : u.uFix;
        float3 r = floor((blendSel(u.uAbcd.x, cs, d.rgb) - blendSel(u.uAbcd.y, cs, d.rgb)) * c / 128.0) + blendSel(u.uAbcd.w, cs, d.rgb);
        rgb = (u.uColClamp != 0) ? clamp(r, 0.0, 255.0) : r - 256.0 * floor(r / 256.0);
    }
    if (u.uZAlias != 0 && u.uZAliasWrite != 0)
        rgb = float3(float(zFrag & 255u), float((zFrag >> 8u) & 255u), float((zFrag >> 16u) & 255u));
    HwFragOut out;
    out.oColor = float4(rgb / 255.0, a / 255.0);
    float f = min(a * u.uBlendScale, 1.0);
    out.oBlend = float4(f);
    return out;
}

fragment float4 hwMainFs(
    HwVaryings in [[stage_in]],
    constant HwUniforms &u [[buffer(1)]],
    texture2d<float, access::sample> uTex [[texture(0)]],
    texture2d<float, access::sample> uIdxPalette [[texture(1)]],
    texture2d<uint, access::sample> uTables [[texture(2)]],
    texture2d<float, access::sample> uRtColor [[texture(3)]],
    texture2d<float, access::sample> uPalette [[texture(4)]],
    texture2d<float, access::sample> uDest [[texture(5)]],
    sampler sTex [[sampler(0)]])
{
    return hwMainEval(in, u, uTex, uIdxPalette, uTables, uRtColor, uPalette, uDest, sTex).oColor;
}

fragment HwFragOut hwMainFsDual(
    HwVaryings in [[stage_in]],
    constant HwUniforms &u [[buffer(1)]],
    texture2d<float, access::sample> uTex [[texture(0)]],
    texture2d<float, access::sample> uIdxPalette [[texture(1)]],
    texture2d<uint, access::sample> uTables [[texture(2)]],
    texture2d<float, access::sample> uRtColor [[texture(3)]],
    texture2d<float, access::sample> uPalette [[texture(4)]],
    texture2d<float, access::sample> uDest [[texture(5)]],
    sampler sTex [[sampler(0)]])
{
    return hwMainEval(in, u, uTex, uIdxPalette, uTables, uRtColor, uPalette, uDest, sTex);
}

// ---------------------------------------------------------------------------
// Program 2: Channel Shuffle
// ---------------------------------------------------------------------------
struct ShuffleVertexIn {
    float2 aPos [[attribute(0)]];
    float2 aOff [[attribute(1)]];
    float  aHs  [[attribute(2)]];
};

struct ShuffleVaryings {
    float4 position [[position]];
    float2 vOff [[flat]];
    float  vHs  [[flat]];
};

vertex ShuffleVaryings hwShuffleVs(ShuffleVertexIn in [[stage_in]], constant ShuffleUniforms &u [[buffer(1)]]) {
    ShuffleVaryings out;
    float2 ndc = in.aPos * u.uInvSize * 2.0 - 1.0;
    out.position = float4(ndc.x, -ndc.y, 0.0, 1.0);
    out.vOff = in.aOff;
    out.vHs = in.aHs;
    return out;
}

fragment float4 hwShuffleFs(
    ShuffleVaryings in [[stage_in]],
    constant ShuffleUniforms &u [[buffer(1)]],
    texture2d<float, access::sample> uSrc [[texture(0)]])
{
    int2 sDim = max(int2(uSrc.get_width(), uSrc.get_height()), int2(1));
    int2 p = clamp(int2(in.position.xy) + int2(round(in.vOff * u.uScale)), int2(0), sDim - 1);
    float4 c;
    if (u.uSrcZ != 0) {
        uint z = uint(clamp(uSrc.read(uint2(p), 0).r, 0.0, 1.0) * u.uZMax + 0.5);
        c = float4(float(z & 255u), float((z >> 8u) & 255u), float((z >> 16u) & 255u), float(z >> 24u)) / 255.0;
    } else {
        c = uSrc.read(uint2(p), 0);
    }
    float2 h = (in.vHs < 0.5) ? c.rg : c.ba;
    uint v = uint(h.x * 255.0 + 0.5) | (uint(h.y * 255.0 + 0.5) << 8u);
    uint rgb = v & 0x7FFFu;
    uint a = (u.uTexa.z != 0 && rgb == 0u) ? 0u : uint((v & 0x8000u) != 0u ? u.uTexa.y : u.uTexa.x);
    v = rgb | (a << 15u);
    h = float2(float(v & 255u), float(v >> 8u)) / 255.0;
    return (u.uHd == 0) ? float4(h, 0.0, 0.0) : float4(0.0, 0.0, h);
}

// ---------------------------------------------------------------------------
// Program 3: CRTC Present
// ---------------------------------------------------------------------------
struct PresentVaryings {
    float4 position [[position]];
};

vertex PresentVaryings hwPresentVs(uint vid [[vertex_id]]) {
    PresentVaryings out;
    float2 p = float2(float((vid << 1u) & 2u), float(vid & 2u));
    float2 ndc = p * 2.0 - 1.0;
    out.position = float4(ndc.x, -ndc.y, 0.0, 1.0);
    return out;
}

fragment float4 hwPresentFs(
    PresentVaryings in [[stage_in]],
    constant PresentUniforms &u [[buffer(1)]],
    texture2d<float, access::sample> uSrc [[texture(0)]])
{
    int2 p = max(int2(in.position.xy) + u.uSrcOffset.xy, int2(u.uSrcEdge));
    int2 size = int2(uSrc.get_width(), uSrc.get_height());
    float4 c = (p.x < size.x && p.y < size.y) ? uSrc.read(uint2(p), 0) : float4(0.0);
    float a = (u.uSrcOffset.z != 0) ? 128.0 / 255.0 : c.a;
    return float4(c.rgb, (u.uSrcOffset.w != 0) ? min(1.0, a * 2.0) : a);
}

// ---------------------------------------------------------------------------
// Program 4: CLUT Fetch
// ---------------------------------------------------------------------------
fragment float4 hwClutFs(
    PresentVaryings in [[stage_in]],
    constant HwUniforms &u [[buffer(1)]],
    texture2d<uint, access::sample> uCoords [[texture(0)]],
    texture2d<uint, access::sample> uTables [[texture(2)]],
    texture2d<float, access::sample> uRtColor [[texture(3)]],
    texture2d<float, access::sample> uPalette [[texture(4)]])
{
    uint cw = max(uCoords.get_width(), 1u);
    uint2 c = uCoords.read(uint2(min(uint(in.position.x), cw - 1u), 0u), 0).rg;
    return hwReinterpretTexel(int2(c), float2(0.5), u, uTables, uRtColor, uPalette);
}

// ---------------------------------------------------------------------------
// Program 5: Scissored / Masked Clear
// ---------------------------------------------------------------------------
vertex PresentVaryings hwClearVs(uint vid [[vertex_id]], constant ClearUniforms &u [[buffer(1)]]) {
    PresentVaryings out;
    float2 p = float2(float((vid << 1u) & 2u), float(vid & 2u));
    float2 ndc = p * 2.0 - 1.0;
    out.position = float4(ndc.x, -ndc.y, u.depth, 1.0);
    return out;
}

fragment float4 hwClearFs(constant ClearUniforms &u [[buffer(1)]]) {
    return u.color;
}
