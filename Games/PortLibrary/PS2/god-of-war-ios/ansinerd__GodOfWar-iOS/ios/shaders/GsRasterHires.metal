#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wmissing-prototypes"
#pragma clang diagnostic ignored "-Wmissing-braces"

#include <metal_stdlib>
#include <simd/simd.h>
#include <metal_atomic>

using namespace metal;

template<typename T, size_t Num>
struct spvUnsafeArray
{
    T elements[Num ? Num : 1];
    
    thread T& operator [] (size_t pos) thread
    {
        return elements[pos];
    }
    constexpr const thread T& operator [] (size_t pos) const thread
    {
        return elements[pos];
    }
    
    device T& operator [] (size_t pos) device
    {
        return elements[pos];
    }
    constexpr const device T& operator [] (size_t pos) const device
    {
        return elements[pos];
    }
    
    constexpr const constant T& operator [] (size_t pos) const constant
    {
        return elements[pos];
    }
    
    threadgroup T& operator [] (size_t pos) threadgroup
    {
        return elements[pos];
    }
    constexpr const threadgroup T& operator [] (size_t pos) const threadgroup
    {
        return elements[pos];
    }
};

// Implementation of the GLSL findLSB() function
template<typename T>
inline T spvFindLSB(T x)
{
    return select(ctz(x), T(-1), x == T(0));
}

template<typename T, typename U, typename V>
T spvMulExtended(V l, V r)
{
    return T{U(l * r), U(mulhi(l, r))};
}

struct ScaleBuffer
{
    uint gsScale;
    uint gsDebug;
};

struct SwizzleBuffer
{
    uint swz[1];
};

struct VramBuffer
{
    uint vram[1];
};

struct ClutBuffer
{
    uint clut[1];
};

struct StateBuffer
{
    uint states[1];
};

struct PrimBuffer
{
    uint prims[1];
};

struct HiresBuffer
{
    uint hiresPages[1];
};

struct TextureVram
{
    uint textureVram[1];
};

struct ResType
{
    int _m0;
    int _m1;
};

struct TileBuffer
{
    uint4 tiles[1];
};

struct TileListBuffer
{
    uint tileList[1];
};

struct PageMapBuffer
{
    uint pageMap[1];
};

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(16u, 16u, 1u);

constant spvUnsafeArray<uint, 14> _364 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _371 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _430 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _442 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _450 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _461 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _472 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _263)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _263.gsScale) * 16u) + (_263.gsScale / 2u)) / _263.gsScale);
    gSubY = int((((plane / _263.gsScale) * 16u) + (_263.gsScale / 2u)) / _263.gsScale);
}

static inline __attribute__((always_inline))
uint pw(thread const uint& p, thread const uint& i, device PrimBuffer& _827)
{
    return _827.prims[(p * 40u) + i];
}

static inline __attribute__((always_inline))
bool coversPixel(thread const uint& p, thread const int& x, thread const int& y, thread int& gSubX, thread int& gSubY, device PrimBuffer& _827)
{
    uint param = p;
    uint param_1 = 0u;
    uint header = pw(param, param_1, _827);
    uint type = header & 255u;
    uint param_2 = p;
    uint param_3 = 1u;
    uint xr = pw(param_2, param_3, _827);
    uint param_4 = p;
    uint param_5 = 2u;
    uint yr = pw(param_4, param_5, _827);
    if (type == 0u)
    {
        bool _3802 = x == int(xr);
        bool _3809;
        if (_3802)
        {
            _3809 = y == int(yr);
        }
        else
        {
            _3809 = _3802;
        }
        return _3809;
    }
    bool _3815 = x < int(xr & 65535u);
    bool _3824;
    if (!_3815)
    {
        _3824 = x > int(xr >> 16u);
    }
    else
    {
        _3824 = _3815;
    }
    bool _3833;
    if (!_3824)
    {
        _3833 = y < int(yr & 65535u);
    }
    else
    {
        _3833 = _3824;
    }
    bool _3842;
    if (!_3833)
    {
        _3842 = y > int(yr >> 16u);
    }
    else
    {
        _3842 = _3833;
    }
    if (_3842)
    {
        return false;
    }
    if (type != 2u)
    {
        return true;
    }
    uint param_6 = p;
    uint param_7 = 9u;
    int sgn = int(pw(param_6, param_7, _827));
    int sx = (x * 16) + gSubX;
    int sy = (y * 16) + gSubY;
    spvUnsafeArray<int, 3> vx;
    spvUnsafeArray<int, 3> vy;
    for (uint i = 0u; i < 3u; i++)
    {
        uint param_8 = p;
        uint param_9 = 3u + (i * 2u);
        vx[i] = int(pw(param_8, param_9, _827));
        uint param_10 = p;
        uint param_11 = 4u + (i * 2u);
        vy[i] = int(pw(param_10, param_11, _827));
    }
    for (uint i_1 = 0u; i_1 < 3u; i_1++)
    {
        uint a = (i_1 + 1u) % 3u;
        uint b = (i_1 + 2u) % 3u;
        int vxa = vx[a];
        int vya = vy[a];
        int vxb = vx[b];
        int vyb = vy[b];
        int ea = (-(vyb - vya)) * sgn;
        int eb = (vxb - vxa) * sgn;
        ResType _3950 = spvMulExtended<ResType, int>(ea, (sx - vxa));
        int lo1 = _3950._m0;
        int hi1 = _3950._m1;
        ResType _3959 = spvMulExtended<ResType, int>(eb, (sy - vya));
        int lo2 = _3959._m0;
        int hi2 = _3959._m1;
        uint _3964 = uint(lo1);
        uint _3966 = uint(lo2);
        ScaleBuffer _3968;
        _3968.gsScale = _3964 + _3966;
        _3968.gsDebug = select(uint(1), uint(0), _3968.gsScale >= max(_3964, _3966));
        uint carry = _3968.gsDebug;
        uint lo = _3968.gsScale;
        int hi = (hi1 + hi2) + int(carry);
        bool _3980 = ea > 0;
        bool _3989;
        if (!_3980)
        {
            _3989 = (ea == 0) && (eb > 0);
        }
        else
        {
            _3989 = _3980;
        }
        bool bias0 = _3989;
        bool _3992 = hi > 0;
        bool _4001;
        if (!_3992)
        {
            _4001 = (hi == 0) && (lo != 0u);
        }
        else
        {
            _4001 = _3992;
        }
        bool positive = _4001;
        bool zero = (hi == 0) && (lo == 0u);
        bool _4015;
        if (!positive)
        {
            _4015 = zero && bias0;
        }
        else
        {
            _4015 = positive;
        }
        if (!_4015)
        {
            return false;
        }
    }
    return true;
}

static inline __attribute__((always_inline))
uint4 unpackColor(thread const uint& c)
{
    return uint4(c & 255u, (c >> 8u) & 255u, (c >> 16u) & 255u, c >> 24u);
}

static inline __attribute__((always_inline))
uint st(thread const uint& s, thread const uint& i, device StateBuffer& _815)
{
    return _815.states[(s * 32u) + i];
}

static inline __attribute__((always_inline))
bool passesAlphaTest(thread const uint& test, thread const uint& alpha)
{
    if ((test & 1u) == 0u)
    {
        return true;
    }
    uint atst = (test >> 1u) & 7u;
    uint aref = (test >> 4u) & 255u;
    switch (atst)
    {
        case 0u:
        {
            return false;
        }
        case 1u:
        {
            return true;
        }
        case 2u:
        {
            return alpha < aref;
        }
        case 3u:
        {
            return alpha <= aref;
        }
        case 4u:
        {
            return alpha == aref;
        }
        case 5u:
        {
            return alpha >= aref;
        }
        case 6u:
        {
            return alpha > aref;
        }
        case 7u:
        {
            return alpha != aref;
        }
    }
    return true;
}

static inline __attribute__((always_inline))
uint3 classifyAlphaTest(thread const uint& test, thread const uint& alpha, thread const uint& framePsm)
{
    uint param = test;
    uint param_1 = alpha;
    if (passesAlphaTest(param, param_1))
    {
        return uint3(1u);
    }
    switch ((test >> 12u) & 3u)
    {
        case 1u:
        {
            return uint3(1u, 1u, 0u);
        }
        case 2u:
        {
            return uint3(0u, 0u, 1u);
        }
        case 3u:
        {
            if (framePsm == 0u)
            {
                return uint3(1u, 0u, 0u);
            }
            return uint3(1u, 1u, 0u);
        }
    }
    return uint3(0u);
}

static inline __attribute__((always_inline))
uint fmtOf(thread const uint& psm)
{
    switch (psm & 63u)
    {
        case 0u:
        {
            return 0u;
        }
        case 1u:
        {
            return 1u;
        }
        case 2u:
        {
            return 2u;
        }
        case 10u:
        {
            return 3u;
        }
        case 19u:
        {
            return 4u;
        }
        case 20u:
        {
            return 5u;
        }
        case 27u:
        {
            return 6u;
        }
        case 36u:
        {
            return 7u;
        }
        case 44u:
        {
            return 8u;
        }
        case 48u:
        {
            return 9u;
        }
        case 49u:
        {
            return 10u;
        }
        case 50u:
        {
            return 11u;
        }
        case 58u:
        {
            return 12u;
        }
    }
    return 13u;
}

static inline __attribute__((always_inline))
uint swzAt(thread const uint& index, device SwizzleBuffer& _341)
{
    uint word = _341.swz[index >> 1u];
    uint _349;
    if ((index & 1u) != 0u)
    {
        _349 = word >> 16u;
    }
    else
    {
        _349 = word & 65535u;
    }
    return _349;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _341)
{
    uint sx = _364[f];
    uint sy = _371[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _430[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _341);
    uint bits = (pixel << _442[f]) + _450[f];
    return uint2((bits >> 3u) & _461[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_472[f])
    {
        case 1u:
        {
            return word;
        }
        case 2u:
        {
            return word & 16777215u;
        }
        case 3u:
        {
            return (word >> ((loc.x & 2u) * 8u)) & 65535u;
        }
        case 4u:
        {
            return (word >> ((loc.x & 3u) * 8u)) & 255u;
        }
        case 5u:
        {
            return (word >> (((loc.x & 3u) * 8u) + loc.y)) & 15u;
        }
    }
    return 0u;
}

static inline __attribute__((always_inline))
uint loadAt(thread const uint& f, thread const uint2& loc, thread uint& gPlane, device ScaleBuffer& _263, device VramBuffer& _524)
{
    uint param = _524.vram[(min((loc.x >> 2u), 1048575u) * (_263.gsScale * _263.gsScale)) + gPlane];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread uint& gPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_472[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _341);
    return loadAt(param_6, param_7, gPlane, _263, _524);
}

static inline __attribute__((always_inline))
uint bitsPerPixel(thread const uint& psm)
{
    switch (psm)
    {
        case 2u:
        case 10u:
        case 50u:
        case 58u:
        {
            return 16u;
        }
        case 19u:
        case 27u:
        {
            return 8u;
        }
        case 20u:
        case 36u:
        case 44u:
        {
            return 4u;
        }
    }
    return 32u;
}

static inline __attribute__((always_inline))
uint rgba5551To8888(thread const uint& c)
{
    uint r = (c & 31u) << 3u;
    uint g = ((c >> 5u) & 31u) << 3u;
    uint b = ((c >> 10u) & 31u) << 3u;
    uint a = ((c >> 15u) & 1u) << 7u;
    return ((r | (g << 8u)) | (b << 16u)) | (a << 24u);
}

static inline __attribute__((always_inline))
bool passesDestinationAlphaTest(thread const uint& test, thread const uint& framePsm, thread const uint& raw)
{
    if (((test >> 14u) & 1u) == 0u)
    {
        return true;
    }
    bool datm = ((test >> 15u) & 1u) != 0u;
    if (framePsm == 0u)
    {
        return (((raw >> 31u) & 1u) != 0u) == datm;
    }
    if ((framePsm == 2u) || (framePsm == 10u))
    {
        return (((raw >> 15u) & 1u) != 0u) == datm;
    }
    return true;
}

static inline __attribute__((always_inline))
int pickRgb(thread const uint& sel, thread const int& cs, thread const int& cd)
{
    if (sel == 0u)
    {
        return cs;
    }
    if (sel == 1u)
    {
        return cd;
    }
    return 0;
}

static inline __attribute__((always_inline))
uint clampU8(thread const int& v)
{
    return uint(clamp(v, 0, 255));
}

static inline __attribute__((always_inline))
uint rgba8888To5551(thread const uint& c)
{
    uint r = (c & 255u) >> 3u;
    uint g = ((c >> 8u) & 255u) >> 3u;
    uint b = ((c >> 16u) & 255u) >> 3u;
    uint a = ((c >> 24u) & 255u) >> 7u;
    return ((r | (g << 5u)) | (b << 10u)) | (a << 15u);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _263, device VramBuffer& _524)
{
    uint index = (min((loc.x >> 2u), 1048575u) * (_263.gsScale * _263.gsScale)) + gPlane;
    switch (_472[f])
    {
        case 1u:
        {
            _524.vram[index] = value;
            break;
        }
        case 2u:
        {
            _524.vram[index] = (_524.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _596 = atomic_fetch_and_explicit((device atomic_uint*)&_524.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _603 = atomic_fetch_or_explicit((device atomic_uint*)&_524.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _615 = atomic_fetch_and_explicit((device atomic_uint*)&_524.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _622 = atomic_fetch_or_explicit((device atomic_uint*)&_524.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _637 = atomic_fetch_and_explicit((device atomic_uint*)&_524.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _644 = atomic_fetch_or_explicit((device atomic_uint*)&_524.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_472[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _341);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, gPlane, _263, _524);
}

static inline __attribute__((always_inline))
void writePixel(thread const uint& s, thread const int& x, thread const int& y, thread const uint& z, thread const uint4& c, thread const uint& fog, thread uint& gPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524, device StateBuffer& _815)
{
    uint param = s;
    uint param_1 = 7u;
    uint sx = st(param, param_1, _815);
    uint param_2 = s;
    uint param_3 = 8u;
    uint sy = st(param_2, param_3, _815);
    bool _2224 = x < int(sx & 65535u);
    bool _2233;
    if (!_2224)
    {
        _2233 = x > int(sx >> 16u);
    }
    else
    {
        _2233 = _2224;
    }
    bool _2242;
    if (!_2233)
    {
        _2242 = y < int(sy & 65535u);
    }
    else
    {
        _2242 = _2233;
    }
    bool _2251;
    if (!_2242)
    {
        _2251 = y > int(sy >> 16u);
    }
    else
    {
        _2251 = _2242;
    }
    if (_2251)
    {
        return;
    }
    uint param_4 = s;
    uint param_5 = 21u;
    uint flags = st(param_4, param_5, _815);
    int r = int(c.x);
    int g = int(c.y);
    int b = int(c.z);
    int a = int(c.w);
    if ((flags & 4u) != 0u)
    {
        uint param_6 = s;
        uint param_7 = 23u;
        uint fogColor = st(param_6, param_7, _815);
        uint inverseFog = 255u - fog;
        r = int(((fog * uint(r)) >> 8u) + ((inverseFog * (fogColor & 255u)) >> 8u)) & 255;
        g = int(((fog * uint(g)) >> 8u) + ((inverseFog * ((fogColor >> 8u) & 255u)) >> 8u)) & 255;
        b = int(((fog * uint(b)) >> 8u) + ((inverseFog * ((fogColor >> 16u) & 255u)) >> 8u)) & 255;
    }
    uint param_8 = s;
    uint param_9 = 0u;
    uint fbp = st(param_8, param_9, _815);
    uint param_10 = s;
    uint param_11 = 1u;
    uint fbw = st(param_10, param_11, _815);
    uint param_12 = s;
    uint param_13 = 2u;
    uint fpsm = st(param_12, param_13, _815);
    uint param_14 = s;
    uint param_15 = 3u;
    uint fbmsk = st(param_14, param_15, _815);
    uint param_16 = s;
    uint param_17 = 4u;
    uint zbp = st(param_16, param_17, _815);
    uint param_18 = s;
    uint param_19 = 5u;
    uint zpsm = st(param_18, param_19, _815);
    uint param_20 = s;
    uint param_21 = 19u;
    uint test = st(param_20, param_21, _815);
    uint param_22 = test;
    uint param_23 = uint(a);
    uint param_24 = fpsm;
    uint3 mask = classifyAlphaTest(param_22, param_23, param_24);
    bool writeRgb = mask.x != 0u;
    bool writeAlpha = mask.y != 0u;
    bool writeDepth = mask.z != 0u;
    bool writesFramebuffer = writeRgb || writeAlpha;
    if ((!writesFramebuffer) && (!writeDepth))
    {
        return;
    }
    uint _2405;
    if (((test >> 16u) & 1u) != 0u)
    {
        _2405 = (test >> 17u) & 3u;
    }
    else
    {
        _2405 = 1u;
    }
    uint ztestMethod = _2405;
    bool abe = (flags & 8u) != 0u;
    bool preserveDestinationAlpha = (writeRgb && (!writeAlpha)) && (fpsm == 0u);
    bool _2430 = ((test >> 14u) & 1u) != 0u;
    bool _2441;
    if (_2430)
    {
        _2441 = ((fpsm == 0u) || (fpsm == 2u)) || (fpsm == 10u);
    }
    else
    {
        _2441 = _2430;
    }
    bool destinationAlphaTestNeedsRead = _2441;
    bool _2457;
    if (!destinationAlphaTestNeedsRead)
    {
        bool _2456;
        if (writesFramebuffer)
        {
            _2456 = ((fbmsk != 0u) || abe) || preserveDestinationAlpha;
        }
        else
        {
            _2456 = writesFramebuffer;
        }
        _2457 = _2456;
    }
    else
    {
        _2457 = destinationAlphaTestNeedsRead;
    }
    bool frmw = _2457;
    uint raw = 0u;
    uint fbrgba = 0u;
    if (frmw)
    {
        uint param_25 = fpsm;
        uint param_26 = fbp;
        uint param_27 = fbw;
        uint param_28 = uint(x);
        uint param_29 = uint(y);
        raw = readPixel(param_25, param_26, param_27, param_28, param_29, gPlane, _263, _341, _524);
        fbrgba = raw;
        uint param_30 = fpsm;
        if (bitsPerPixel(param_30) == 16u)
        {
            uint param_31 = fbrgba;
            fbrgba = rgba5551To8888(param_31);
        }
        else
        {
            if (fpsm == 1u)
            {
                fbrgba |= 2147483648u;
            }
        }
    }
    uint param_32 = test;
    uint param_33 = fpsm;
    uint param_34 = raw;
    if (!passesDestinationAlphaTest(param_32, param_33, param_34))
    {
        return;
    }
    bool zpass = false;
    if (ztestMethod == 1u)
    {
        zpass = true;
    }
    else
    {
        if (ztestMethod == 2u)
        {
            uint param_35 = zpsm;
            uint param_36 = zbp;
            uint param_37 = fbw;
            uint param_38 = uint(x);
            uint param_39 = uint(y);
            zpass = z >= readPixel(param_35, param_36, param_37, param_38, param_39, gPlane, _263, _341, _524);
        }
        else
        {
            if (ztestMethod == 3u)
            {
                uint param_40 = zpsm;
                uint param_41 = zbp;
                uint param_42 = fbw;
                uint param_43 = uint(x);
                uint param_44 = uint(y);
                zpass = z > readPixel(param_40, param_41, param_42, param_43, param_44, gPlane, _263, _341, _524);
            }
        }
    }
    if (!zpass)
    {
        return;
    }
    if (writesFramebuffer)
    {
        bool _2572;
        if (abe)
        {
            bool _2563 = (flags & 32u) != 0u;
            bool _2570;
            if (_2563)
            {
                _2570 = (a & 128) == 0;
            }
            else
            {
                _2570 = _2563;
            }
            _2572 = !_2570;
        }
        else
        {
            _2572 = abe;
        }
        if (_2572)
        {
            int dr = int(fbrgba & 255u);
            int dg = int((fbrgba >> 8u) & 255u);
            int db = int((fbrgba >> 16u) & 255u);
            int da = int(fbrgba >> 24u);
            uint param_45 = s;
            uint param_46 = 17u;
            uint alphaReg = st(param_45, param_46, _815);
            uint asel = alphaReg & 3u;
            uint bsel = (alphaReg >> 2u) & 3u;
            uint csel = (alphaReg >> 4u) & 3u;
            uint dsel = (alphaReg >> 6u) & 3u;
            uint param_47 = s;
            uint param_48 = 18u;
            int fix = int(st(param_47, param_48, _815) & 255u);
            int _2624;
            if (csel == 0u)
            {
                _2624 = a;
            }
            else
            {
                _2624 = (csel == 1u) ? da : fix;
            }
            int cAlpha = _2624;
            uint param_49 = asel;
            int param_50 = r;
            int param_51 = dr;
            uint param_52 = bsel;
            int param_53 = r;
            int param_54 = dr;
            uint param_55 = dsel;
            int param_56 = r;
            int param_57 = dr;
            int br = (((pickRgb(param_49, param_50, param_51) - pickRgb(param_52, param_53, param_54)) * cAlpha) >> 7) + pickRgb(param_55, param_56, param_57);
            uint param_58 = asel;
            int param_59 = g;
            int param_60 = dg;
            uint param_61 = bsel;
            int param_62 = g;
            int param_63 = dg;
            uint param_64 = dsel;
            int param_65 = g;
            int param_66 = dg;
            int bg = (((pickRgb(param_58, param_59, param_60) - pickRgb(param_61, param_62, param_63)) * cAlpha) >> 7) + pickRgb(param_64, param_65, param_66);
            uint param_67 = asel;
            int param_68 = b;
            int param_69 = db;
            uint param_70 = bsel;
            int param_71 = b;
            int param_72 = db;
            uint param_73 = dsel;
            int param_74 = b;
            int param_75 = db;
            int bb = (((pickRgb(param_67, param_68, param_69) - pickRgb(param_70, param_71, param_72)) * cAlpha) >> 7) + pickRgb(param_73, param_74, param_75);
            if ((flags & 128u) != 0u)
            {
                r = br & 255;
                g = bg & 255;
                b = bb & 255;
            }
            else
            {
                int param_76 = br;
                r = int(clampU8(param_76));
                int param_77 = bg;
                g = int(clampU8(param_77));
                int param_78 = bb;
                b = int(clampU8(param_78));
            }
        }
        bool _2749;
        if (writeAlpha)
        {
            uint param_79 = s;
            uint param_80 = 20u;
            _2749 = (st(param_79, param_80, _815) & 1u) != 0u;
        }
        else
        {
            _2749 = writeAlpha;
        }
        if (_2749 && (fpsm != 1u))
        {
            a |= 128;
        }
        uint pixel = ((uint(r) | (uint(g) << 8u)) | (uint(b) << 16u)) | (uint(a & 255) << 24u);
        if (fbmsk != 0u)
        {
            pixel = (pixel & (~fbmsk)) | (fbrgba & fbmsk);
        }
        if (preserveDestinationAlpha)
        {
            pixel = (pixel & 16777215u) | (fbrgba & 4278190080u);
        }
        uint param_81 = fpsm;
        if (bitsPerPixel(param_81) == 16u)
        {
            uint param_82 = pixel;
            pixel = rgba8888To5551(param_82);
        }
        uint param_83 = fpsm;
        uint param_84 = fbp;
        uint param_85 = fbw;
        uint param_86 = uint(x);
        uint param_87 = uint(y);
        uint param_88 = pixel;
        writePixelRaw(param_83, param_84, param_85, param_86, param_87, param_88, gPlane, _263, _341, _524);
    }
    bool _2825;
    if (writeDepth)
    {
        uint param_89 = s;
        uint param_90 = 6u;
        _2825 = st(param_89, param_90, _815) == 0u;
    }
    else
    {
        _2825 = writeDepth;
    }
    if (_2825)
    {
        uint param_91 = zpsm;
        uint param_92 = zbp;
        uint param_93 = fbw;
        uint param_94 = uint(x);
        uint param_95 = uint(y);
        uint param_96 = z;
        writePixelRaw(param_91, param_92, param_93, param_94, param_95, param_96, gPlane, _263, _341, _524);
    }
}

static inline __attribute__((always_inline))
void drawPoint(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, thread uint& gPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524, device StateBuffer& _815, device PrimBuffer& _827)
{
    uint param = p;
    uint param_1 = 1u;
    bool _2862 = x != int(pw(param, param_1, _827));
    bool _2873;
    if (!_2862)
    {
        uint param_2 = p;
        uint param_3 = 2u;
        _2873 = y != int(pw(param_2, param_3, _827));
    }
    else
    {
        _2873 = _2862;
    }
    if (_2873)
    {
        return;
    }
    uint param_4 = p;
    uint param_5 = 3u;
    uint param_6 = p;
    uint param_7 = 4u;
    uint param_8 = pw(param_6, param_7, _827);
    uint param_9 = p;
    uint param_10 = 5u;
    uint param_11 = s;
    int param_12 = x;
    int param_13 = y;
    uint param_14 = pw(param_4, param_5, _827);
    uint4 param_15 = unpackColor(param_8);
    uint param_16 = pw(param_9, param_10, _827);
    writePixel(param_11, param_12, param_13, param_14, param_15, param_16, gPlane, _263, _341, _524, _815);
}

static inline __attribute__((always_inline))
float pf(thread const uint& p, thread const uint& i, device PrimBuffer& _827)
{
    return as_type<float>(_827.prims[(p * 40u) + i]);
}

static inline __attribute__((always_inline))
float fabsQ(thread const float& q)
{
    return (abs(q) > 9.9999999392252902907785028219223e-09) ? q : 1.0;
}

static inline __attribute__((always_inline))
int wrapCoordinate(thread const int& coordinate, thread const int& size, thread const uint& mode, thread const uint& regionMin, thread const uint& regionMax)
{
    switch (mode & 3u)
    {
        case 0u:
        {
            return int(uint(coordinate) & uint(size - 1));
        }
        case 1u:
        {
            return clamp(coordinate, 0, size - 1);
        }
        case 2u:
        {
            return min(max(coordinate, int(regionMin)), int(regionMax));
        }
        case 3u:
        {
            return int((uint(coordinate) & regionMin) | regionMax);
        }
    }
    return coordinate;
}

static inline __attribute__((always_inline))
bool texturePageHires(thread const uint& s, thread int& u, thread int& v, device SwizzleBuffer& _341, device StateBuffer& _815, device HiresBuffer& _1375)
{
    uint param = s;
    uint param_1 = 14u;
    uint size = st(param, param_1, _815);
    uint param_2 = s;
    uint param_3 = 15u;
    uint lo = st(param_2, param_3, _815);
    uint param_4 = s;
    uint param_5 = 16u;
    uint hi = st(param_4, param_5, _815);
    int param_6 = u;
    int param_7 = int(size & 65535u);
    uint param_8 = lo & 3u;
    uint param_9 = (lo >> 4u) & 1023u;
    uint param_10 = (lo >> 14u) & 1023u;
    u = wrapCoordinate(param_6, param_7, param_8, param_9, param_10);
    int param_11 = v;
    int param_12 = int(size >> 16u);
    uint param_13 = (lo >> 2u) & 3u;
    uint param_14 = (lo >> 24u) | ((hi & 3u) << 8u);
    uint param_15 = (hi >> 2u) & 1023u;
    v = wrapCoordinate(param_11, param_12, param_13, param_14, param_15);
    uint param_16 = s;
    uint param_17 = 11u;
    uint param_18 = st(param_16, param_17, _815);
    uint f = fmtOf(param_18);
    if (_472[f] == 0u)
    {
        return false;
    }
    uint param_19 = s;
    uint param_20 = 9u;
    uint param_21 = s;
    uint param_22 = 10u;
    uint param_23 = f;
    uint param_24 = st(param_19, param_20, _815);
    uint param_25 = st(param_21, param_22, _815);
    uint param_26 = uint(u);
    uint param_27 = uint(v);
    uint2 loc = locate(param_23, param_24, param_25, param_26, param_27, _341);
    uint page = loc.x >> 13u;
    return ((_1375.hiresPages[page >> 5u] >> (page & 31u)) & 1u) != 0u;
}

static inline __attribute__((always_inline))
uint applyTexa(thread const uint& s, thread const uint& psm, thread const uint& texel, device StateBuffer& _815)
{
    if (psm == 0u)
    {
        return texel;
    }
    uint param = s;
    uint param_1 = 22u;
    uint texa = st(param, param_1, _815);
    uint ta0 = texa & 255u;
    bool aem = ((texa >> 8u) & 1u) != 0u;
    uint ta1 = (texa >> 16u) & 255u;
    bool rgbZero = (texel & 16777215u) == 0u;
    uint a = texel >> 24u;
    if (psm == 1u)
    {
        a = (aem && rgbZero) ? 0u : ta0;
    }
    else
    {
        if ((psm == 2u) || (psm == 10u))
        {
            if ((a & 128u) != 0u)
            {
                a = ta1;
            }
            else
            {
                a = (aem && rgbZero) ? 0u : ta0;
            }
        }
    }
    return (texel & 16777215u) | (a << 24u);
}

static inline __attribute__((always_inline))
bool isFourBit(thread const uint& psm)
{
    return ((psm == 20u) || (psm == 36u)) || (psm == 44u);
}

static inline __attribute__((always_inline))
bool isEightBit(thread const uint& psm)
{
    return (psm == 19u) || (psm == 27u);
}

static inline __attribute__((always_inline))
uint clutEntry(thread const uint& version, thread const uint& index, device ClutBuffer& _789)
{
    uint word = _789.clut[(version * 256u) + (index >> 1u)];
    uint _801;
    if ((index & 1u) != 0u)
    {
        _801 = word >> 16u;
    }
    else
    {
        _801 = word & 65535u;
    }
    return _801;
}

static inline __attribute__((always_inline))
uint lookupClut(thread const uint& s, thread const uint& index, device ClutBuffer& _789, device StateBuffer& _815)
{
    uint param = s;
    uint param_1 = 12u;
    uint mode = st(param, param_1, _815);
    uint cpsm = (mode >> 16u) & 255u;
    uint csm = (mode >> 24u) & 255u;
    uint param_2 = s;
    uint param_3 = 13u;
    uint csa = st(param_2, param_3, _815);
    uint param_4 = s;
    uint param_5 = 11u;
    uint sourcePsm = st(param_4, param_5, _815);
    uint param_6 = s;
    uint param_7 = 24u;
    uint version = st(param_6, param_7, _815);
    bool sixteenBit = (cpsm == 2u) || (cpsm == 10u);
    uint csaMask = sixteenBit ? 31u : 15u;
    uint clutBase = (csa & csaMask) << 4u;
    uint param_8 = sourcePsm;
    uint _1148;
    if (isFourBit(param_8))
    {
        _1148 = index & 15u;
    }
    else
    {
        _1148 = index;
    }
    uint sourceIndex = _1148;
    uint clutIndex = (clutBase + sourceIndex) & (sixteenBit ? 511u : 255u);
    bool _1168 = (!sixteenBit) && (csm == 0u);
    bool _1174;
    if (_1168)
    {
        uint param_9 = sourcePsm;
        _1174 = isEightBit(param_9);
    }
    else
    {
        _1174 = _1168;
    }
    if (_1174)
    {
        uint block = min(((sourceIndex & 240u) + clutBase), 240u);
        clutIndex = block + (sourceIndex & 15u);
    }
    if (cpsm == 0u)
    {
        uint param_10 = version;
        uint param_11 = clutIndex;
        uint param_12 = version;
        uint param_13 = clutIndex + 256u;
        uint param_14 = s;
        uint param_15 = cpsm;
        uint param_16 = clutEntry(param_10, param_11, _789) | (clutEntry(param_12, param_13, _789) << 16u);
        return applyTexa(param_14, param_15, param_16, _815);
    }
    if (cpsm == 1u)
    {
        uint param_17 = version;
        uint param_18 = clutIndex;
        uint param_19 = version;
        uint param_20 = clutIndex + 256u;
        uint param_21 = s;
        uint param_22 = cpsm;
        uint param_23 = (clutEntry(param_17, param_18, _789) | (clutEntry(param_19, param_20, _789) << 16u)) & 16777215u;
        return applyTexa(param_21, param_22, param_23, _815);
    }
    if (sixteenBit)
    {
        uint param_24 = version;
        uint param_25 = clutIndex;
        uint param_26 = clutEntry(param_24, param_25, _789);
        uint param_27 = s;
        uint param_28 = cpsm;
        uint param_29 = rgba5551To8888(param_26);
        return applyTexa(param_27, param_28, param_29, _815);
    }
    return 4294902015u;
}

static inline __attribute__((always_inline))
uint samplePoint(thread const uint& s, thread int& u, thread int& v, thread uint& gTexPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device ClutBuffer& _789, device StateBuffer& _815, device HiresBuffer& _1375, device TextureVram& _1390)
{
    uint param = s;
    uint param_1 = 14u;
    uint size = st(param, param_1, _815);
    int texW = int(size & 65535u);
    int texH = int(size >> 16u);
    uint param_2 = s;
    uint param_3 = 15u;
    uint lo = st(param_2, param_3, _815);
    uint param_4 = s;
    uint param_5 = 16u;
    uint hi = st(param_4, param_5, _815);
    uint wrapU = lo & 3u;
    uint wrapV = (lo >> 2u) & 3u;
    uint minU = (lo >> 4u) & 1023u;
    uint maxU = (lo >> 14u) & 1023u;
    uint minV = (lo >> 24u) | ((hi & 3u) << 8u);
    uint maxV = (hi >> 2u) & 1023u;
    int param_6 = u;
    int param_7 = texW;
    uint param_8 = wrapU;
    uint param_9 = minU;
    uint param_10 = maxU;
    u = wrapCoordinate(param_6, param_7, param_8, param_9, param_10);
    int param_11 = v;
    int param_12 = texH;
    uint param_13 = wrapV;
    uint param_14 = minV;
    uint param_15 = maxV;
    v = wrapCoordinate(param_11, param_12, param_13, param_14, param_15);
    uint param_16 = s;
    uint param_17 = 11u;
    uint psm = st(param_16, param_17, _815);
    uint raw = 0u;
    uint param_18 = psm;
    uint f = fmtOf(param_18);
    if (_472[f] != 0u)
    {
        uint param_19 = s;
        uint param_20 = 9u;
        uint param_21 = s;
        uint param_22 = 10u;
        uint param_23 = f;
        uint param_24 = st(param_19, param_20, _815);
        uint param_25 = st(param_21, param_22, _815);
        uint param_26 = uint(u);
        uint param_27 = uint(v);
        uint2 loc = locate(param_23, param_24, param_25, param_26, param_27, _341);
        uint page = min((loc.x >> 13u), 511u);
        uint texPlane = (((_1375.hiresPages[page >> 5u] >> (page & 31u)) & 1u) != 0u) ? gTexPlane : 0u;
        uint param_28 = _1390.textureVram[(min((loc.x >> 2u), 1048575u) * (_263.gsScale * _263.gsScale)) + texPlane];
        uint param_29 = f;
        uint2 param_30 = loc;
        raw = unpackAt(param_28, param_29, param_30);
    }
    switch (psm)
    {
        case 0u:
        case 48u:
        case 1u:
        case 49u:
        {
            uint param_31 = s;
            uint param_32 = psm;
            uint param_33 = raw;
            return applyTexa(param_31, param_32, param_33, _815);
        }
        case 2u:
        case 10u:
        case 50u:
        case 58u:
        {
            uint param_34 = raw;
            uint param_35 = s;
            uint param_36 = psm;
            uint param_37 = rgba5551To8888(param_34);
            return applyTexa(param_35, param_36, param_37, _815);
        }
        case 19u:
        case 27u:
        case 20u:
        case 36u:
        case 44u:
        {
            uint param_38 = s;
            uint param_39 = raw & 255u;
            return lookupClut(param_38, param_39, _789, _815);
        }
    }
    return 4294902015u;
}

static inline __attribute__((always_inline))
uint sampleGrid(thread const uint& s, thread const int& hu, thread const int& hv, thread const int& grid, thread uint& gTexPlane, device ScaleBuffer& _263, device SwizzleBuffer& _341, device ClutBuffer& _789, device StateBuffer& _815, device HiresBuffer& _1375, device TextureVram& _1390)
{
    int _1552;
    if (hu >= 0)
    {
        _1552 = hu / grid;
    }
    else
    {
        _1552 = -((((-hu) + grid) - 1) / grid);
    }
    int u = _1552;
    int _1571;
    if (hv >= 0)
    {
        _1571 = hv / grid;
    }
    else
    {
        _1571 = -((((-hv) + grid) - 1) / grid);
    }
    int v = _1571;
    gTexPlane = uint(hu - (u * grid)) + (uint(hv - (v * grid)) * _263.gsScale);
    uint param = s;
    int param_1 = u;
    int param_2 = v;
    uint _1609 = samplePoint(param, param_1, param_2, gTexPlane, _263, _341, _789, _815, _1375, _1390);
    return _1609;
}

static inline __attribute__((always_inline))
uint lerpChannel(thread const uint& c00, thread const uint& c10, thread const uint& c01, thread const uint& c11, thread const float& fx, thread const float& fy)
{
    float top = float(c00) + ((float(c10) - float(c00)) * fx);
    float bottom = float(c01) + ((float(c11) - float(c01)) * fx);
    float value = top + ((bottom - top) * fy);
    float _1644;
    if (value >= 0.0)
    {
        _1644 = floor(value + 0.5);
    }
    else
    {
        _1644 = ceil(value - 0.5);
    }
    int param = int(_1644);
    return clampU8(param);
}

static inline __attribute__((always_inline))
uint sampleTexture(thread const uint& s, thread const float& ss, thread const float& tt, thread const float& q, thread const uint& u, thread const uint& v, thread uint& gTexPlane, thread uint& gPlane, thread bool& gCorner, thread float& gCornerU, thread float& gCornerV, device ScaleBuffer& _263, device SwizzleBuffer& _341, device ClutBuffer& _789, device StateBuffer& _815, device HiresBuffer& _1375, device TextureVram& _1390)
{
    if ((_263.gsDebug & 1u) != 0u)
    {
        return 2155905152u;
    }
    uint param = s;
    uint param_1 = 14u;
    uint size = st(param, param_1, _815);
    float texW = float(size & 65535u);
    float texH = float(size >> 16u);
    uint param_2 = s;
    uint param_3 = 21u;
    uint flags = st(param_2, param_3, _815);
    float texUf;
    float texVf;
    if ((flags & 16u) != 0u)
    {
        texUf = float(u) / 16.0;
        texVf = float(v) / 16.0;
    }
    else
    {
        float param_4 = q;
        float invQ = 1.0 / fabsQ(param_4);
        texUf = (ss * invQ) * texW;
        texVf = (tt * invQ) * texH;
    }
    if ((flags & 64u) == 0u)
    {
        bool _1744;
        if (gCorner)
        {
            uint param_5 = s;
            int param_6 = int(gCornerU);
            int param_7 = int(gCornerV);
            bool _1743 = texturePageHires(param_5, param_6, param_7, _341, _815, _1375);
            _1744 = _1743;
        }
        else
        {
            _1744 = gCorner;
        }
        if (_1744)
        {
            gTexPlane = gPlane;
            uint param_8 = s;
            int param_9 = int(gCornerU);
            int param_10 = int(gCornerV);
            uint _1756 = samplePoint(param_8, param_9, param_10, gTexPlane, _263, _341, _789, _815, _1375, _1390);
            return _1756;
        }
        int nu = int(texUf);
        int nv = int(texVf);
        uint su = uint(clamp(int((texUf - float(nu)) * float(_263.gsScale)), 0, int(_263.gsScale) - 1));
        uint sv = uint(clamp(int((texVf - float(nv)) * float(_263.gsScale)), 0, int(_263.gsScale) - 1));
        gTexPlane = su + (sv * _263.gsScale);
        uint param_11 = s;
        int param_12 = nu;
        int param_13 = nv;
        uint _1808 = samplePoint(param_11, param_12, param_13, gTexPlane, _263, _341, _789, _815, _1375, _1390);
        return _1808;
    }
    uint param_14 = s;
    int param_15 = int(floor(texUf));
    int param_16 = int(floor(texVf));
    bool _1821 = texturePageHires(param_14, param_15, param_16, _341, _815, _1375);
    int _1822;
    if (_1821)
    {
        _1822 = int(_263.gsScale);
    }
    else
    {
        _1822 = 1;
    }
    int grid = _1822;
    float _1833;
    if (grid > 1)
    {
        _1833 = (texUf - 0.5) * float(grid);
    }
    else
    {
        _1833 = texUf - 0.5;
    }
    float sampleU = _1833;
    float _1848;
    if (grid > 1)
    {
        _1848 = (texVf - 0.5) * float(grid);
    }
    else
    {
        _1848 = texVf - 0.5;
    }
    float sampleV = _1848;
    int u0 = int(floor(sampleU));
    int v0 = int(floor(sampleV));
    float fx = sampleU - float(u0);
    float fy = sampleV - float(v0);
    uint param_17 = s;
    int param_18 = u0;
    int param_19 = v0;
    int param_20 = grid;
    uint _1887 = sampleGrid(param_17, param_18, param_19, param_20, gTexPlane, _263, _341, _789, _815, _1375, _1390);
    uint c00 = _1887;
    uint param_21 = s;
    int param_22 = u0 + 1;
    int param_23 = v0;
    int param_24 = grid;
    uint _1898 = sampleGrid(param_21, param_22, param_23, param_24, gTexPlane, _263, _341, _789, _815, _1375, _1390);
    uint c10 = _1898;
    uint param_25 = s;
    int param_26 = u0;
    int param_27 = v0 + 1;
    int param_28 = grid;
    uint _1909 = sampleGrid(param_25, param_26, param_27, param_28, gTexPlane, _263, _341, _789, _815, _1375, _1390);
    uint c01 = _1909;
    uint param_29 = s;
    int param_30 = u0 + 1;
    int param_31 = v0 + 1;
    int param_32 = grid;
    uint _1921 = sampleGrid(param_29, param_30, param_31, param_32, gTexPlane, _263, _341, _789, _815, _1375, _1390);
    uint c11 = _1921;
    uint param_33 = c00 & 255u;
    uint param_34 = c10 & 255u;
    uint param_35 = c01 & 255u;
    uint param_36 = c11 & 255u;
    float param_37 = fx;
    float param_38 = fy;
    uint r = lerpChannel(param_33, param_34, param_35, param_36, param_37, param_38);
    uint param_39 = (c00 >> 8u) & 255u;
    uint param_40 = (c10 >> 8u) & 255u;
    uint param_41 = (c01 >> 8u) & 255u;
    uint param_42 = (c11 >> 8u) & 255u;
    float param_43 = fx;
    float param_44 = fy;
    uint g = lerpChannel(param_39, param_40, param_41, param_42, param_43, param_44);
    uint param_45 = (c00 >> 16u) & 255u;
    uint param_46 = (c10 >> 16u) & 255u;
    uint param_47 = (c01 >> 16u) & 255u;
    uint param_48 = (c11 >> 16u) & 255u;
    float param_49 = fx;
    float param_50 = fy;
    uint b = lerpChannel(param_45, param_46, param_47, param_48, param_49, param_50);
    uint param_51 = c00 >> 24u;
    uint param_52 = c10 >> 24u;
    uint param_53 = c01 >> 24u;
    uint param_54 = c11 >> 24u;
    float param_55 = fx;
    float param_56 = fy;
    uint a = lerpChannel(param_51, param_52, param_53, param_54, param_55, param_56);
    return ((r | (g << 8u)) | (b << 16u)) | (a << 24u);
}

static inline __attribute__((always_inline))
uint4 combineTexture(thread const uint& s, thread const uint4& vc, thread const uint& texel, device StateBuffer& _815)
{
    uint param = s;
    uint param_1 = 12u;
    uint mode = st(param, param_1, _815);
    bool tcc = (mode & 255u) != 0u;
    uint tfx = (mode >> 8u) & 255u;
    int tr = int(texel & 255u);
    int tg = int((texel >> 8u) & 255u);
    int tb = int((texel >> 16u) & 255u);
    int ta = int(texel >> 24u);
    int vr = int(vc.x);
    int vg = int(vc.y);
    int vb = int(vc.z);
    int va = int(vc.w);
    switch (tfx)
    {
        case 0u:
        {
            int param_2 = (tr * vr) >> 7;
            int param_3 = (tg * vg) >> 7;
            int param_4 = (tb * vb) >> 7;
            uint _2086;
            if (tcc)
            {
                int param_5 = (ta * va) >> 7;
                _2086 = clampU8(param_5);
            }
            else
            {
                _2086 = uint(va);
            }
            return uint4(clampU8(param_2), clampU8(param_3), clampU8(param_4), _2086);
        }
        case 2u:
        {
            int param_6 = ((tr * vr) >> 7) + va;
            int param_7 = ((tg * vg) >> 7) + va;
            int param_8 = ((tb * vb) >> 7) + va;
            uint _2126;
            if (tcc)
            {
                int param_9 = ta + va;
                _2126 = clampU8(param_9);
            }
            else
            {
                _2126 = uint(va);
            }
            return uint4(clampU8(param_6), clampU8(param_7), clampU8(param_8), _2126);
        }
        case 3u:
        {
            int param_10 = ((tr * vr) >> 7) + va;
            int param_11 = ((tg * vg) >> 7) + va;
            int param_12 = ((tb * vb) >> 7) + va;
            uint _2165;
            if (tcc)
            {
                _2165 = uint(ta);
            }
            else
            {
                _2165 = uint(va);
            }
            return uint4(clampU8(param_10), clampU8(param_11), clampU8(param_12), _2165);
        }
    }
    uint _2184;
    if (tcc)
    {
        _2184 = uint(ta);
    }
    else
    {
        _2184 = uint(va);
    }
    return uint4(uint(tr), uint(tg), uint(tb), _2184);
}

static inline __attribute__((always_inline))
void drawSprite(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, thread int& gSubX, thread int& gSubY, thread uint& gTexPlane, thread uint& gPlane, thread bool& gCorner, thread float& gCornerU, thread float& gCornerV, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524, device ClutBuffer& _789, device StateBuffer& _815, device PrimBuffer& _827, device HiresBuffer& _1375, device TextureVram& _1390)
{
    uint param = p;
    uint param_1 = 1u;
    uint xr = pw(param, param_1, _827);
    uint param_2 = p;
    uint param_3 = 2u;
    uint yr = pw(param_2, param_3, _827);
    int x0 = int(xr & 65535u);
    int x1 = int(xr >> 16u);
    int y0 = int(yr & 65535u);
    int y1 = int(yr >> 16u);
    if ((((x < x0) || (x > x1)) || (y < y0)) || (y > y1))
    {
        return;
    }
    float px = float(x) + (float(gSubX) / 16.0);
    float py = float(y) + (float(gSubY) / 16.0);
    uint param_4 = s;
    uint param_5 = 21u;
    uint flags = st(param_4, param_5, _815);
    uint param_6 = p;
    uint param_7 = 13u;
    uint z = pw(param_6, param_7, _827);
    uint param_8 = p;
    uint param_9 = 14u;
    uint param_10 = pw(param_8, param_9, _827);
    uint4 color = unpackColor(param_10);
    uint param_11 = p;
    uint param_12 = 15u;
    uint fog = pw(param_11, param_12, _827);
    if ((flags & 2u) == 0u)
    {
        uint param_13 = s;
        int param_14 = x;
        int param_15 = y;
        uint param_16 = z;
        uint4 param_17 = color;
        uint param_18 = fog;
        writePixel(param_13, param_14, param_15, param_16, param_17, param_18, gPlane, _263, _341, _524, _815);
        return;
    }
    uint param_19 = p;
    uint param_20 = 3u;
    float ox = pf(param_19, param_20, _827);
    uint param_21 = p;
    uint param_22 = 4u;
    float oy = pf(param_21, param_22, _827);
    uint param_23 = p;
    uint param_24 = 5u;
    float scaleX = pf(param_23, param_24, _827);
    uint param_25 = p;
    uint param_26 = 6u;
    float scaleY = pf(param_25, param_26, _827);
    uint param_27 = p;
    uint param_28 = 7u;
    float u0f = pf(param_27, param_28, _827);
    uint param_29 = p;
    uint param_30 = 8u;
    float v0f = pf(param_29, param_30, _827);
    uint param_31 = p;
    uint param_32 = 9u;
    float u1f = pf(param_31, param_32, _827);
    uint param_33 = p;
    uint param_34 = 10u;
    float v1f = pf(param_33, param_34, _827);
    float ty = (py - oy) * scaleY;
    float texVf = v0f + ((v1f - v0f) * ty);
    float tx = (px - ox) * scaleX;
    float texUf = u0f + ((u1f - u0f) * tx);
    gCorner = true;
    gCornerU = u0f + ((u1f - u0f) * ((float(x) - ox) * scaleX));
    gCornerV = v0f + ((v1f - v0f) * ((float(y) - oy) * scaleY));
    if ((flags & 16u) != 0u)
    {
        gCornerU = float(clamp(int((gCornerU * 16.0) + 0.5), 0, 65535)) / 16.0;
        gCornerV = float(clamp(int((gCornerV * 16.0) + 0.5), 0, 65535)) / 16.0;
    }
    uint texel;
    if ((flags & 16u) != 0u)
    {
        uint su = uint(clamp(int((texUf * 16.0) + 0.5), 0, 65535));
        uint sv = uint(clamp(int((texVf * 16.0) + 0.5), 0, 65535));
        uint param_35 = s;
        float param_36 = 0.0;
        float param_37 = 0.0;
        float param_38 = 1.0;
        uint param_39 = su;
        uint param_40 = sv;
        uint _3141 = sampleTexture(param_35, param_36, param_37, param_38, param_39, param_40, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _789, _815, _1375, _1390);
        texel = _3141;
    }
    else
    {
        uint param_41 = s;
        uint param_42 = 14u;
        uint size = st(param_41, param_42, _815);
        uint param_43 = s;
        float param_44 = texUf / float(size & 65535u);
        float param_45 = texVf / float(size >> 16u);
        float param_46 = 1.0;
        uint param_47 = 0u;
        uint param_48 = 0u;
        uint _3165 = sampleTexture(param_43, param_44, param_45, param_46, param_47, param_48, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _789, _815, _1375, _1390);
        texel = _3165;
    }
    gCorner = false;
    uint param_49 = s;
    uint4 param_50 = color;
    uint param_51 = texel;
    uint param_52 = s;
    int param_53 = x;
    int param_54 = y;
    uint param_55 = z;
    uint4 param_56 = combineTexture(param_49, param_50, param_51, _815);
    uint param_57 = fog;
    writePixel(param_52, param_53, param_54, param_55, param_56, param_57, gPlane, _263, _341, _524, _815);
}

static inline __attribute__((always_inline))
void drawTriangle(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, thread int& gSubX, thread int& gSubY, thread uint& gTexPlane, thread uint& gPlane, thread bool& gCorner, thread float& gCornerU, thread float& gCornerV, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524, device ClutBuffer& _789, device StateBuffer& _815, device PrimBuffer& _827, device HiresBuffer& _1375, device TextureVram& _1390)
{
    uint param = p;
    uint param_1 = 1u;
    uint xr = pw(param, param_1, _827);
    uint param_2 = p;
    uint param_3 = 2u;
    uint yr = pw(param_2, param_3, _827);
    bool _3199 = x < int(xr & 65535u);
    bool _3208;
    if (!_3199)
    {
        _3208 = x > int(xr >> 16u);
    }
    else
    {
        _3208 = _3199;
    }
    bool _3217;
    if (!_3208)
    {
        _3217 = y < int(yr & 65535u);
    }
    else
    {
        _3217 = _3208;
    }
    bool _3226;
    if (!_3217)
    {
        _3226 = y > int(yr >> 16u);
    }
    else
    {
        _3226 = _3217;
    }
    if (_3226)
    {
        return;
    }
    spvUnsafeArray<int, 3> vx;
    spvUnsafeArray<int, 3> vy;
    for (uint i = 0u; i < 3u; i++)
    {
        uint param_4 = p;
        uint param_5 = 3u + (i * 2u);
        vx[i] = int(pw(param_4, param_5, _827));
        uint param_6 = p;
        uint param_7 = 4u + (i * 2u);
        vy[i] = int(pw(param_6, param_7, _827));
    }
    uint param_8 = p;
    uint param_9 = 9u;
    int sgn = int(pw(param_8, param_9, _827));
    uint param_10 = p;
    uint param_11 = 10u;
    float invArea = pf(param_10, param_11, _827);
    int sx = (x * 16) + gSubX;
    int sy = (y * 16) + gSubY;
    spvUnsafeArray<float, 3> e;
    for (uint i_1 = 0u; i_1 < 3u; i_1++)
    {
        uint a = (i_1 + 1u) % 3u;
        uint b = (i_1 + 2u) % 3u;
        int ea = (-(vy[b] - vy[a])) * sgn;
        int eb = (vx[b] - vx[a]) * sgn;
        ResType _3332 = spvMulExtended<ResType, int>(ea, (sx - vx[a]));
        int lo1 = _3332._m0;
        int hi1 = _3332._m1;
        ResType _3343 = spvMulExtended<ResType, int>(eb, (sy - vy[a]));
        int lo2 = _3343._m0;
        int hi2 = _3343._m1;
        uint _3348 = uint(lo1);
        uint _3350 = uint(lo2);
        ScaleBuffer _3352;
        _3352.gsScale = _3348 + _3350;
        _3352.gsDebug = select(uint(1), uint(0), _3352.gsScale >= max(_3348, _3350));
        uint carry = _3352.gsDebug;
        uint lo = _3352.gsScale;
        int hi = (hi1 + hi2) + int(carry);
        bool _3364 = ea > 0;
        bool _3373;
        if (!_3364)
        {
            _3373 = (ea == 0) && (eb > 0);
        }
        else
        {
            _3373 = _3364;
        }
        bool bias0 = _3373;
        bool _3376 = hi > 0;
        bool _3385;
        if (!_3376)
        {
            _3385 = (hi == 0) && (lo != 0u);
        }
        else
        {
            _3385 = _3376;
        }
        bool positive = _3385;
        bool zero = (hi == 0) && (lo == 0u);
        bool _3399;
        if (!positive)
        {
            _3399 = zero && bias0;
        }
        else
        {
            _3399 = positive;
        }
        if (!_3399)
        {
            return;
        }
        e[i_1] = (float(hi) * 4294967296.0) + float(lo);
    }
    float w0 = e[0] * invArea;
    float w1 = e[1] * invArea;
    float w2 = e[2] * invArea;
    uint param_12 = p;
    uint param_13 = 34u;
    uint param_14 = p;
    uint param_15 = 35u;
    float dzf = (pf(param_12, param_13, _827) * w1) + (pf(param_14, param_15, _827) * w2);
    float dzr = floor(dzf + 0.5);
    uint param_16 = p;
    uint param_17 = 33u;
    uint zbase = pw(param_16, param_17, _827);
    uint _3463;
    if (dzr >= 0.0)
    {
        uint _3471;
        if (dzr >= float(~zbase))
        {
            _3471 = 4294967295u;
        }
        else
        {
            _3471 = zbase + uint(dzr);
        }
        _3463 = _3471;
    }
    else
    {
        uint _3487;
        if ((-dzr) >= float(zbase))
        {
            _3487 = 0u;
        }
        else
        {
            _3487 = zbase - uint(-dzr);
        }
        _3463 = _3487;
    }
    uint zout = _3463;
    uint param_18 = s;
    uint param_19 = 21u;
    uint flags = st(param_18, param_19, _815);
    uint param_20 = p;
    uint param_21 = 17u;
    uint param_22 = pw(param_20, param_21, _827);
    uint4 c0 = unpackColor(param_22);
    uint param_23 = p;
    uint param_24 = 18u;
    uint param_25 = pw(param_23, param_24, _827);
    uint4 c1 = unpackColor(param_25);
    uint param_26 = p;
    uint param_27 = 19u;
    uint param_28 = pw(param_26, param_27, _827);
    uint4 c2 = unpackColor(param_28);
    uint4 color;
    if ((flags & 1u) != 0u)
    {
        float4 mixed = ((float4(c0) * w0) + (float4(c1) * w1)) + (float4(c2) * w2);
        int param_29 = int(mixed.x);
        int param_30 = int(mixed.y);
        int param_31 = int(mixed.z);
        int param_32 = int(mixed.w);
        color = uint4(clampU8(param_29), clampU8(param_30), clampU8(param_31), clampU8(param_32));
    }
    else
    {
        color = c2;
    }
    if ((flags & 2u) != 0u)
    {
        uint texel;
        if ((flags & 16u) != 0u)
        {
            uint param_33 = p;
            uint param_34 = 29u;
            uint uv0 = pw(param_33, param_34, _827);
            uint param_35 = p;
            uint param_36 = 30u;
            uint uv1 = pw(param_35, param_36, _827);
            uint param_37 = p;
            uint param_38 = 31u;
            uint uv2 = pw(param_37, param_38, _827);
            float fu = ((float(uv0 & 65535u) * w0) + (float(uv1 & 65535u) * w1)) + (float(uv2 & 65535u) * w2);
            float fv = ((float(uv0 >> 16u) * w0) + (float(uv1 >> 16u) * w1)) + (float(uv2 >> 16u) * w2);
            uint param_39 = s;
            float param_40 = 0.0;
            float param_41 = 0.0;
            float param_42 = 1.0;
            uint param_43 = uint(int(fu)) & 65535u;
            uint param_44 = uint(int(fv)) & 65535u;
            uint _3649 = sampleTexture(param_39, param_40, param_41, param_42, param_43, param_44, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _789, _815, _1375, _1390);
            texel = _3649;
        }
        else
        {
            uint param_45 = p;
            uint param_46 = 20u;
            uint param_47 = p;
            uint param_48 = 23u;
            uint param_49 = p;
            uint param_50 = 26u;
            float is = ((pf(param_45, param_46, _827) * w0) + (pf(param_47, param_48, _827) * w1)) + (pf(param_49, param_50, _827) * w2);
            uint param_51 = p;
            uint param_52 = 21u;
            uint param_53 = p;
            uint param_54 = 24u;
            uint param_55 = p;
            uint param_56 = 27u;
            float it = ((pf(param_51, param_52, _827) * w0) + (pf(param_53, param_54, _827) * w1)) + (pf(param_55, param_56, _827) * w2);
            uint param_57 = p;
            uint param_58 = 22u;
            uint param_59 = p;
            uint param_60 = 25u;
            uint param_61 = p;
            uint param_62 = 28u;
            float iq = ((pf(param_57, param_58, _827) * w0) + (pf(param_59, param_60, _827) * w1)) + (pf(param_61, param_62, _827) * w2);
            uint param_63 = s;
            float param_64 = is;
            float param_65 = it;
            float param_66 = iq;
            uint param_67 = 0u;
            uint param_68 = 0u;
            uint _3726 = sampleTexture(param_63, param_64, param_65, param_66, param_67, param_68, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _789, _815, _1375, _1390);
            texel = _3726;
        }
        uint param_69 = s;
        uint4 param_70 = color;
        uint param_71 = texel;
        color = combineTexture(param_69, param_70, param_71, _815);
    }
    uint param_72 = p;
    uint param_73 = 32u;
    uint fogs = pw(param_72, param_73, _827);
    float ffog = ((float(fogs & 255u) * w0) + (float((fogs >> 8u) & 255u) * w1)) + (float((fogs >> 16u) & 255u) * w2);
    int param_74 = int(ffog);
    uint fog = clampU8(param_74);
    uint param_75 = s;
    int param_76 = x;
    int param_77 = y;
    uint param_78 = zout;
    uint4 param_79 = color;
    uint param_80 = fog;
    writePixel(param_75, param_76, param_77, param_78, param_79, param_80, gPlane, _263, _341, _524, _815);
}

static inline __attribute__((always_inline))
void drawPrim(thread const uint& p, thread const int& x, thread const int& y, thread int& gSubX, thread int& gSubY, thread uint& gTexPlane, thread uint& gPlane, thread bool& gCorner, thread float& gCornerU, thread float& gCornerV, device ScaleBuffer& _263, device SwizzleBuffer& _341, device VramBuffer& _524, device ClutBuffer& _789, device StateBuffer& _815, device PrimBuffer& _827, device HiresBuffer& _1375, device TextureVram& _1390)
{
    uint param = p;
    uint param_1 = 0u;
    uint header = pw(param, param_1, _827);
    uint s = header >> 8u;
    switch (header & 255u)
    {
        case 0u:
        {
            uint param_2 = p;
            uint param_3 = s;
            int param_4 = x;
            int param_5 = y;
            drawPoint(param_2, param_3, param_4, param_5, gPlane, _263, _341, _524, _815, _827);
            break;
        }
        case 1u:
        {
            uint param_6 = p;
            uint param_7 = s;
            int param_8 = x;
            int param_9 = y;
            drawSprite(param_6, param_7, param_8, param_9, gSubX, gSubY, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _524, _789, _815, _827, _1375, _1390);
            break;
        }
        case 2u:
        {
            uint param_10 = p;
            uint param_11 = s;
            int param_12 = x;
            int param_13 = y;
            drawTriangle(param_10, param_11, param_12, param_13, gSubX, gSubY, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _524, _789, _815, _827, _1375, _1390);
            break;
        }
    }
}

kernel void gsRasterHires(device VramBuffer& _524 [[buffer(0)]], device SwizzleBuffer& _341 [[buffer(1)]], device ClutBuffer& _789 [[buffer(2)]], device PrimBuffer& _827 [[buffer(3)]], device StateBuffer& _815 [[buffer(4)]], device TileBuffer& _4073 [[buffer(5)]], device TileListBuffer& _4132 [[buffer(6)]], device TextureVram& _1390 [[buffer(7)]], device HiresBuffer& _1375 [[buffer(11)]], device ScaleBuffer& _263 [[buffer(12)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint gPlaneBase = 0u;
    int gSubX = 0;
    int gSubY = 0;
    uint gTexPlane = 0u;
    uint gPlane = 0u;
    bool gCorner = false;
    float gCornerU = 0.0;
    float gCornerV = 0.0;
    uint4 tile = _4073.tiles[gl_WorkGroupID.x];
    int x = int((tile.x * 16u) + gl_LocalInvocationID.x);
    int y = int((tile.y * 16u) + gl_LocalInvocationID.y);
    uint param = gl_WorkGroupID.y;
    setPlane(param, gPlaneBase, gSubX, gSubY, gPlane, _263);
    for (uint base = 0u; base < tile.w; base += 32u)
    {
        uint count = min(32u, (tile.w - base));
        uint mask = 0u;
        for (uint k = 0u; k < count; k++)
        {
            uint param_1 = _4132.tileList[(tile.z + base) + k];
            int param_2 = x;
            int param_3 = y;
            if (coversPixel(param_1, param_2, param_3, gSubX, gSubY, _827))
            {
                mask |= (1u << k);
            }
        }
        while (mask != 0u)
        {
            uint k_1 = uint(int(spvFindLSB(mask)));
            mask &= (mask - 1u);
            uint param_4 = _4132.tileList[(tile.z + base) + k_1];
            int param_5 = x;
            int param_6 = y;
            drawPrim(param_4, param_5, param_6, gSubX, gSubY, gTexPlane, gPlane, gCorner, gCornerU, gCornerV, _263, _341, _524, _789, _815, _827, _1375, _1390);
        }
    }
}

