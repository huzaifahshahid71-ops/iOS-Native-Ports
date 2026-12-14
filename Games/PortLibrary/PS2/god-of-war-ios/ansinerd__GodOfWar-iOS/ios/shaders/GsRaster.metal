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

struct TextureVram
{
    uint textureVram[1];
};

struct ResType
{
    int _m0;
    int _m1;
};

struct ResType_1
{
    uint _m0;
    uint _m1;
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

constant spvUnsafeArray<uint, 14> _301 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _308 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _367 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _379 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _387 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _398 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _409 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
uint pw(thread const uint& p, thread const uint& i, device PrimBuffer& _748)
{
    return _748.prims[(p * 40u) + i];
}

static inline __attribute__((always_inline))
bool coversPixel(thread const uint& p, thread const int& x, thread const int& y, device PrimBuffer& _748)
{
    uint param = p;
    uint param_1 = 0u;
    uint header = pw(param, param_1, _748);
    uint type = header & 255u;
    uint param_2 = p;
    uint param_3 = 1u;
    uint xr = pw(param_2, param_3, _748);
    uint param_4 = p;
    uint param_5 = 2u;
    uint yr = pw(param_4, param_5, _748);
    if (type == 0u)
    {
        bool _3344 = x == int(xr);
        bool _3351;
        if (_3344)
        {
            _3351 = y == int(yr);
        }
        else
        {
            _3351 = _3344;
        }
        return _3351;
    }
    bool _3357 = x < int(xr & 65535u);
    bool _3366;
    if (!_3357)
    {
        _3366 = x > int(xr >> 16u);
    }
    else
    {
        _3366 = _3357;
    }
    bool _3375;
    if (!_3366)
    {
        _3375 = y < int(yr & 65535u);
    }
    else
    {
        _3375 = _3366;
    }
    bool _3384;
    if (!_3375)
    {
        _3384 = y > int(yr >> 16u);
    }
    else
    {
        _3384 = _3375;
    }
    if (_3384)
    {
        return false;
    }
    if (type != 2u)
    {
        return true;
    }
    uint param_6 = p;
    uint param_7 = 9u;
    int sgn = int(pw(param_6, param_7, _748));
    int sx = (x * 16) + 0;
    int sy = (y * 16) + 0;
    spvUnsafeArray<int, 3> vx;
    spvUnsafeArray<int, 3> vy;
    for (uint i = 0u; i < 3u; i++)
    {
        uint param_8 = p;
        uint param_9 = 3u + (i * 2u);
        vx[i] = int(pw(param_8, param_9, _748));
        uint param_10 = p;
        uint param_11 = 4u + (i * 2u);
        vy[i] = int(pw(param_10, param_11, _748));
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
        ResType _3490 = spvMulExtended<ResType, int>(ea, (sx - vxa));
        int lo1 = _3490._m0;
        int hi1 = _3490._m1;
        ResType _3499 = spvMulExtended<ResType, int>(eb, (sy - vya));
        int lo2 = _3499._m0;
        int hi2 = _3499._m1;
        uint _3504 = uint(lo1);
        uint _3506 = uint(lo2);
        ResType_1 _3508;
        _3508._m0 = _3504 + _3506;
        _3508._m1 = select(uint(1), uint(0), _3508._m0 >= max(_3504, _3506));
        uint carry = _3508._m1;
        uint lo = _3508._m0;
        int hi = (hi1 + hi2) + int(carry);
        bool _3520 = ea > 0;
        bool _3529;
        if (!_3520)
        {
            _3529 = (ea == 0) && (eb > 0);
        }
        else
        {
            _3529 = _3520;
        }
        bool bias0 = _3529;
        bool _3532 = hi > 0;
        bool _3541;
        if (!_3532)
        {
            _3541 = (hi == 0) && (lo != 0u);
        }
        else
        {
            _3541 = _3532;
        }
        bool positive = _3541;
        bool zero = (hi == 0) && (lo == 0u);
        bool _3555;
        if (!positive)
        {
            _3555 = zero && bias0;
        }
        else
        {
            _3555 = positive;
        }
        if (!_3555)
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
uint st(thread const uint& s, thread const uint& i, device StateBuffer& _736)
{
    return _736.states[(s * 32u) + i];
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _275)
{
    uint word = _275.swz[index >> 1u];
    uint _285;
    if ((index & 1u) != 0u)
    {
        _285 = word >> 16u;
    }
    else
    {
        _285 = word & 65535u;
    }
    return _285;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _275)
{
    uint sx = _301[f];
    uint sy = _308[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _367[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _275);
    uint bits = (pixel << _379[f]) + _387[f];
    return uint2((bits >> 3u) & _398[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_409[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, device VramBuffer& _461)
{
    uint param = _461.vram[min((loc.x >> 2u), 1048575u)];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _275, device VramBuffer& _461)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_409[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _275);
    return loadAt(param_6, param_7, _461);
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
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, device VramBuffer& _461)
{
    uint index = min((loc.x >> 2u), 1048575u);
    switch (_409[f])
    {
        case 1u:
        {
            _461.vram[index] = value;
            break;
        }
        case 2u:
        {
            _461.vram[index] = (_461.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _517 = atomic_fetch_and_explicit((device atomic_uint*)&_461.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _524 = atomic_fetch_or_explicit((device atomic_uint*)&_461.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _536 = atomic_fetch_and_explicit((device atomic_uint*)&_461.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _543 = atomic_fetch_or_explicit((device atomic_uint*)&_461.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _558 = atomic_fetch_and_explicit((device atomic_uint*)&_461.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _565 = atomic_fetch_or_explicit((device atomic_uint*)&_461.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, device SwizzleBuffer& _275, device VramBuffer& _461)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_409[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _275);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, _461);
}

static inline __attribute__((always_inline))
void writePixel(thread const uint& s, thread const int& x, thread const int& y, thread const uint& z, thread const uint4& c, thread const uint& fog, device SwizzleBuffer& _275, device VramBuffer& _461, device StateBuffer& _736)
{
    uint param = s;
    uint param_1 = 7u;
    uint sx = st(param, param_1, _736);
    uint param_2 = s;
    uint param_3 = 8u;
    uint sy = st(param_2, param_3, _736);
    bool _1822 = x < int(sx & 65535u);
    bool _1831;
    if (!_1822)
    {
        _1831 = x > int(sx >> 16u);
    }
    else
    {
        _1831 = _1822;
    }
    bool _1840;
    if (!_1831)
    {
        _1840 = y < int(sy & 65535u);
    }
    else
    {
        _1840 = _1831;
    }
    bool _1849;
    if (!_1840)
    {
        _1849 = y > int(sy >> 16u);
    }
    else
    {
        _1849 = _1840;
    }
    if (_1849)
    {
        return;
    }
    uint param_4 = s;
    uint param_5 = 21u;
    uint flags = st(param_4, param_5, _736);
    int r = int(c.x);
    int g = int(c.y);
    int b = int(c.z);
    int a = int(c.w);
    if ((flags & 4u) != 0u)
    {
        uint param_6 = s;
        uint param_7 = 23u;
        uint fogColor = st(param_6, param_7, _736);
        uint inverseFog = 255u - fog;
        r = int(((fog * uint(r)) >> 8u) + ((inverseFog * (fogColor & 255u)) >> 8u)) & 255;
        g = int(((fog * uint(g)) >> 8u) + ((inverseFog * ((fogColor >> 8u) & 255u)) >> 8u)) & 255;
        b = int(((fog * uint(b)) >> 8u) + ((inverseFog * ((fogColor >> 16u) & 255u)) >> 8u)) & 255;
    }
    uint param_8 = s;
    uint param_9 = 0u;
    uint fbp = st(param_8, param_9, _736);
    uint param_10 = s;
    uint param_11 = 1u;
    uint fbw = st(param_10, param_11, _736);
    uint param_12 = s;
    uint param_13 = 2u;
    uint fpsm = st(param_12, param_13, _736);
    uint param_14 = s;
    uint param_15 = 3u;
    uint fbmsk = st(param_14, param_15, _736);
    uint param_16 = s;
    uint param_17 = 4u;
    uint zbp = st(param_16, param_17, _736);
    uint param_18 = s;
    uint param_19 = 5u;
    uint zpsm = st(param_18, param_19, _736);
    uint param_20 = s;
    uint param_21 = 19u;
    uint test = st(param_20, param_21, _736);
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
    uint _2003;
    if (((test >> 16u) & 1u) != 0u)
    {
        _2003 = (test >> 17u) & 3u;
    }
    else
    {
        _2003 = 1u;
    }
    uint ztestMethod = _2003;
    bool abe = (flags & 8u) != 0u;
    bool preserveDestinationAlpha = (writeRgb && (!writeAlpha)) && (fpsm == 0u);
    bool _2028 = ((test >> 14u) & 1u) != 0u;
    bool _2039;
    if (_2028)
    {
        _2039 = ((fpsm == 0u) || (fpsm == 2u)) || (fpsm == 10u);
    }
    else
    {
        _2039 = _2028;
    }
    bool destinationAlphaTestNeedsRead = _2039;
    bool _2055;
    if (!destinationAlphaTestNeedsRead)
    {
        bool _2054;
        if (writesFramebuffer)
        {
            _2054 = ((fbmsk != 0u) || abe) || preserveDestinationAlpha;
        }
        else
        {
            _2054 = writesFramebuffer;
        }
        _2055 = _2054;
    }
    else
    {
        _2055 = destinationAlphaTestNeedsRead;
    }
    bool frmw = _2055;
    uint raw = 0u;
    uint fbrgba = 0u;
    if (frmw)
    {
        uint param_25 = fpsm;
        uint param_26 = fbp;
        uint param_27 = fbw;
        uint param_28 = uint(x);
        uint param_29 = uint(y);
        raw = readPixel(param_25, param_26, param_27, param_28, param_29, _275, _461);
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
            zpass = z >= readPixel(param_35, param_36, param_37, param_38, param_39, _275, _461);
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
                zpass = z > readPixel(param_40, param_41, param_42, param_43, param_44, _275, _461);
            }
        }
    }
    if (!zpass)
    {
        return;
    }
    if (writesFramebuffer)
    {
        bool _2170;
        if (abe)
        {
            bool _2161 = (flags & 32u) != 0u;
            bool _2168;
            if (_2161)
            {
                _2168 = (a & 128) == 0;
            }
            else
            {
                _2168 = _2161;
            }
            _2170 = !_2168;
        }
        else
        {
            _2170 = abe;
        }
        if (_2170)
        {
            int dr = int(fbrgba & 255u);
            int dg = int((fbrgba >> 8u) & 255u);
            int db = int((fbrgba >> 16u) & 255u);
            int da = int(fbrgba >> 24u);
            uint param_45 = s;
            uint param_46 = 17u;
            uint alphaReg = st(param_45, param_46, _736);
            uint asel = alphaReg & 3u;
            uint bsel = (alphaReg >> 2u) & 3u;
            uint csel = (alphaReg >> 4u) & 3u;
            uint dsel = (alphaReg >> 6u) & 3u;
            uint param_47 = s;
            uint param_48 = 18u;
            int fix = int(st(param_47, param_48, _736) & 255u);
            int _2222;
            if (csel == 0u)
            {
                _2222 = a;
            }
            else
            {
                _2222 = (csel == 1u) ? da : fix;
            }
            int cAlpha = _2222;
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
        bool _2347;
        if (writeAlpha)
        {
            uint param_79 = s;
            uint param_80 = 20u;
            _2347 = (st(param_79, param_80, _736) & 1u) != 0u;
        }
        else
        {
            _2347 = writeAlpha;
        }
        if (_2347 && (fpsm != 1u))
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
        writePixelRaw(param_83, param_84, param_85, param_86, param_87, param_88, _275, _461);
    }
    bool _2423;
    if (writeDepth)
    {
        uint param_89 = s;
        uint param_90 = 6u;
        _2423 = st(param_89, param_90, _736) == 0u;
    }
    else
    {
        _2423 = writeDepth;
    }
    if (_2423)
    {
        uint param_91 = zpsm;
        uint param_92 = zbp;
        uint param_93 = fbw;
        uint param_94 = uint(x);
        uint param_95 = uint(y);
        uint param_96 = z;
        writePixelRaw(param_91, param_92, param_93, param_94, param_95, param_96, _275, _461);
    }
}

static inline __attribute__((always_inline))
void drawPoint(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, device SwizzleBuffer& _275, device VramBuffer& _461, device StateBuffer& _736, device PrimBuffer& _748)
{
    uint param = p;
    uint param_1 = 1u;
    bool _2460 = x != int(pw(param, param_1, _748));
    bool _2471;
    if (!_2460)
    {
        uint param_2 = p;
        uint param_3 = 2u;
        _2471 = y != int(pw(param_2, param_3, _748));
    }
    else
    {
        _2471 = _2460;
    }
    if (_2471)
    {
        return;
    }
    uint param_4 = p;
    uint param_5 = 3u;
    uint param_6 = p;
    uint param_7 = 4u;
    uint param_8 = pw(param_6, param_7, _748);
    uint param_9 = p;
    uint param_10 = 5u;
    uint param_11 = s;
    int param_12 = x;
    int param_13 = y;
    uint param_14 = pw(param_4, param_5, _748);
    uint4 param_15 = unpackColor(param_8);
    uint param_16 = pw(param_9, param_10, _748);
    writePixel(param_11, param_12, param_13, param_14, param_15, param_16, _275, _461, _736);
}

static inline __attribute__((always_inline))
float pf(thread const uint& p, thread const uint& i, device PrimBuffer& _748)
{
    return as_type<float>(_748.prims[(p * 40u) + i]);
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
uint applyTexa(thread const uint& s, thread const uint& psm, thread const uint& texel, device StateBuffer& _736)
{
    if (psm == 0u)
    {
        return texel;
    }
    uint param = s;
    uint param_1 = 22u;
    uint texa = st(param, param_1, _736);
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
uint clutEntry(thread const uint& version, thread const uint& index, device ClutBuffer& _710)
{
    uint word = _710.clut[(version * 256u) + (index >> 1u)];
    uint _722;
    if ((index & 1u) != 0u)
    {
        _722 = word >> 16u;
    }
    else
    {
        _722 = word & 65535u;
    }
    return _722;
}

static inline __attribute__((always_inline))
uint lookupClut(thread const uint& s, thread const uint& index, device ClutBuffer& _710, device StateBuffer& _736)
{
    uint param = s;
    uint param_1 = 12u;
    uint mode = st(param, param_1, _736);
    uint cpsm = (mode >> 16u) & 255u;
    uint csm = (mode >> 24u) & 255u;
    uint param_2 = s;
    uint param_3 = 13u;
    uint csa = st(param_2, param_3, _736);
    uint param_4 = s;
    uint param_5 = 11u;
    uint sourcePsm = st(param_4, param_5, _736);
    uint param_6 = s;
    uint param_7 = 24u;
    uint version = st(param_6, param_7, _736);
    bool sixteenBit = (cpsm == 2u) || (cpsm == 10u);
    uint csaMask = sixteenBit ? 31u : 15u;
    uint clutBase = (csa & csaMask) << 4u;
    uint param_8 = sourcePsm;
    uint _1070;
    if (isFourBit(param_8))
    {
        _1070 = index & 15u;
    }
    else
    {
        _1070 = index;
    }
    uint sourceIndex = _1070;
    uint clutIndex = (clutBase + sourceIndex) & (sixteenBit ? 511u : 255u);
    bool _1090 = (!sixteenBit) && (csm == 0u);
    bool _1096;
    if (_1090)
    {
        uint param_9 = sourcePsm;
        _1096 = isEightBit(param_9);
    }
    else
    {
        _1096 = _1090;
    }
    if (_1096)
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
        uint param_16 = clutEntry(param_10, param_11, _710) | (clutEntry(param_12, param_13, _710) << 16u);
        return applyTexa(param_14, param_15, param_16, _736);
    }
    if (cpsm == 1u)
    {
        uint param_17 = version;
        uint param_18 = clutIndex;
        uint param_19 = version;
        uint param_20 = clutIndex + 256u;
        uint param_21 = s;
        uint param_22 = cpsm;
        uint param_23 = (clutEntry(param_17, param_18, _710) | (clutEntry(param_19, param_20, _710) << 16u)) & 16777215u;
        return applyTexa(param_21, param_22, param_23, _736);
    }
    if (sixteenBit)
    {
        uint param_24 = version;
        uint param_25 = clutIndex;
        uint param_26 = clutEntry(param_24, param_25, _710);
        uint param_27 = s;
        uint param_28 = cpsm;
        uint param_29 = rgba5551To8888(param_26);
        return applyTexa(param_27, param_28, param_29, _736);
    }
    return 4294902015u;
}

static inline __attribute__((always_inline))
uint samplePoint(thread const uint& s, thread int& u, thread int& v, device SwizzleBuffer& _275, device ClutBuffer& _710, device StateBuffer& _736, device TextureVram& _1291)
{
    uint param = s;
    uint param_1 = 14u;
    uint size = st(param, param_1, _736);
    int texW = int(size & 65535u);
    int texH = int(size >> 16u);
    uint param_2 = s;
    uint param_3 = 15u;
    uint lo = st(param_2, param_3, _736);
    uint param_4 = s;
    uint param_5 = 16u;
    uint hi = st(param_4, param_5, _736);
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
    uint psm = st(param_16, param_17, _736);
    uint raw = 0u;
    uint param_18 = psm;
    uint f = fmtOf(param_18);
    if (_409[f] != 0u)
    {
        uint param_19 = s;
        uint param_20 = 9u;
        uint param_21 = s;
        uint param_22 = 10u;
        uint param_23 = f;
        uint param_24 = st(param_19, param_20, _736);
        uint param_25 = st(param_21, param_22, _736);
        uint param_26 = uint(u);
        uint param_27 = uint(v);
        uint2 loc = locate(param_23, param_24, param_25, param_26, param_27, _275);
        uint param_28 = _1291.textureVram[min((loc.x >> 2u), 1048575u)];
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
            return applyTexa(param_31, param_32, param_33, _736);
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
            return applyTexa(param_35, param_36, param_37, _736);
        }
        case 19u:
        case 27u:
        case 20u:
        case 36u:
        case 44u:
        {
            uint param_38 = s;
            uint param_39 = raw & 255u;
            return lookupClut(param_38, param_39, _710, _736);
        }
    }
    return 4294902015u;
}

static inline __attribute__((always_inline))
uint lerpChannel(thread const uint& c00, thread const uint& c10, thread const uint& c01, thread const uint& c11, thread const float& fx, thread const float& fy)
{
    float top = float(c00) + ((float(c10) - float(c00)) * fx);
    float bottom = float(c01) + ((float(c11) - float(c01)) * fx);
    float value = top + ((bottom - top) * fy);
    float _1370;
    if (value >= 0.0)
    {
        _1370 = floor(value + 0.5);
    }
    else
    {
        _1370 = ceil(value - 0.5);
    }
    int param = int(_1370);
    return clampU8(param);
}

static inline __attribute__((always_inline))
uint sampleTexture(thread const uint& s, thread const float& ss, thread const float& tt, thread const float& q, thread const uint& u, thread const uint& v, device SwizzleBuffer& _275, device ClutBuffer& _710, device StateBuffer& _736, device TextureVram& _1291)
{
    uint param = s;
    uint param_1 = 14u;
    uint size = st(param, param_1, _736);
    float texW = float(size & 65535u);
    float texH = float(size >> 16u);
    uint param_2 = s;
    uint param_3 = 21u;
    uint flags = st(param_2, param_3, _736);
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
        uint param_5 = s;
        int param_6 = int(texUf);
        int param_7 = int(texVf);
        uint _1458 = samplePoint(param_5, param_6, param_7, _275, _710, _736, _1291);
        return _1458;
    }
    float sampleU = texUf - 0.5;
    float sampleV = texVf - 0.5;
    int u0 = int(floor(sampleU));
    int v0 = int(floor(sampleV));
    float fx = sampleU - float(u0);
    float fy = sampleV - float(v0);
    uint param_8 = s;
    int param_9 = u0;
    int param_10 = v0;
    uint _1491 = samplePoint(param_8, param_9, param_10, _275, _710, _736, _1291);
    uint c00 = _1491;
    uint param_11 = s;
    int param_12 = u0 + 1;
    int param_13 = v0;
    uint _1500 = samplePoint(param_11, param_12, param_13, _275, _710, _736, _1291);
    uint c10 = _1500;
    uint param_14 = s;
    int param_15 = u0;
    int param_16 = v0 + 1;
    uint _1509 = samplePoint(param_14, param_15, param_16, _275, _710, _736, _1291);
    uint c01 = _1509;
    uint param_17 = s;
    int param_18 = u0 + 1;
    int param_19 = v0 + 1;
    uint _1519 = samplePoint(param_17, param_18, param_19, _275, _710, _736, _1291);
    uint c11 = _1519;
    uint param_20 = c00 & 255u;
    uint param_21 = c10 & 255u;
    uint param_22 = c01 & 255u;
    uint param_23 = c11 & 255u;
    float param_24 = fx;
    float param_25 = fy;
    uint r = lerpChannel(param_20, param_21, param_22, param_23, param_24, param_25);
    uint param_26 = (c00 >> 8u) & 255u;
    uint param_27 = (c10 >> 8u) & 255u;
    uint param_28 = (c01 >> 8u) & 255u;
    uint param_29 = (c11 >> 8u) & 255u;
    float param_30 = fx;
    float param_31 = fy;
    uint g = lerpChannel(param_26, param_27, param_28, param_29, param_30, param_31);
    uint param_32 = (c00 >> 16u) & 255u;
    uint param_33 = (c10 >> 16u) & 255u;
    uint param_34 = (c01 >> 16u) & 255u;
    uint param_35 = (c11 >> 16u) & 255u;
    float param_36 = fx;
    float param_37 = fy;
    uint b = lerpChannel(param_32, param_33, param_34, param_35, param_36, param_37);
    uint param_38 = c00 >> 24u;
    uint param_39 = c10 >> 24u;
    uint param_40 = c01 >> 24u;
    uint param_41 = c11 >> 24u;
    float param_42 = fx;
    float param_43 = fy;
    uint a = lerpChannel(param_38, param_39, param_40, param_41, param_42, param_43);
    return ((r | (g << 8u)) | (b << 16u)) | (a << 24u);
}

static inline __attribute__((always_inline))
uint4 combineTexture(thread const uint& s, thread const uint4& vc, thread const uint& texel, device StateBuffer& _736)
{
    uint param = s;
    uint param_1 = 12u;
    uint mode = st(param, param_1, _736);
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
            uint _1684;
            if (tcc)
            {
                int param_5 = (ta * va) >> 7;
                _1684 = clampU8(param_5);
            }
            else
            {
                _1684 = uint(va);
            }
            return uint4(clampU8(param_2), clampU8(param_3), clampU8(param_4), _1684);
        }
        case 2u:
        {
            int param_6 = ((tr * vr) >> 7) + va;
            int param_7 = ((tg * vg) >> 7) + va;
            int param_8 = ((tb * vb) >> 7) + va;
            uint _1724;
            if (tcc)
            {
                int param_9 = ta + va;
                _1724 = clampU8(param_9);
            }
            else
            {
                _1724 = uint(va);
            }
            return uint4(clampU8(param_6), clampU8(param_7), clampU8(param_8), _1724);
        }
        case 3u:
        {
            int param_10 = ((tr * vr) >> 7) + va;
            int param_11 = ((tg * vg) >> 7) + va;
            int param_12 = ((tb * vb) >> 7) + va;
            uint _1763;
            if (tcc)
            {
                _1763 = uint(ta);
            }
            else
            {
                _1763 = uint(va);
            }
            return uint4(clampU8(param_10), clampU8(param_11), clampU8(param_12), _1763);
        }
    }
    uint _1782;
    if (tcc)
    {
        _1782 = uint(ta);
    }
    else
    {
        _1782 = uint(va);
    }
    return uint4(uint(tr), uint(tg), uint(tb), _1782);
}

static inline __attribute__((always_inline))
void drawSprite(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, device SwizzleBuffer& _275, device VramBuffer& _461, device ClutBuffer& _710, device StateBuffer& _736, device PrimBuffer& _748, device TextureVram& _1291)
{
    uint param = p;
    uint param_1 = 1u;
    uint xr = pw(param, param_1, _748);
    uint param_2 = p;
    uint param_3 = 2u;
    uint yr = pw(param_2, param_3, _748);
    int x0 = int(xr & 65535u);
    int x1 = int(xr >> 16u);
    int y0 = int(yr & 65535u);
    int y1 = int(yr >> 16u);
    if ((((x < x0) || (x > x1)) || (y < y0)) || (y > y1))
    {
        return;
    }
    uint param_4 = s;
    uint param_5 = 21u;
    uint flags = st(param_4, param_5, _736);
    uint param_6 = p;
    uint param_7 = 13u;
    uint z = pw(param_6, param_7, _748);
    uint param_8 = p;
    uint param_9 = 14u;
    uint param_10 = pw(param_8, param_9, _748);
    uint4 color = unpackColor(param_10);
    uint param_11 = p;
    uint param_12 = 15u;
    uint fog = pw(param_11, param_12, _748);
    if ((flags & 2u) == 0u)
    {
        uint param_13 = s;
        int param_14 = x;
        int param_15 = y;
        uint param_16 = z;
        uint4 param_17 = color;
        uint param_18 = fog;
        writePixel(param_13, param_14, param_15, param_16, param_17, param_18, _275, _461, _736);
        return;
    }
    uint param_19 = p;
    uint param_20 = 3u;
    float ox = pf(param_19, param_20, _748);
    uint param_21 = p;
    uint param_22 = 4u;
    float oy = pf(param_21, param_22, _748);
    uint param_23 = p;
    uint param_24 = 5u;
    float scaleX = pf(param_23, param_24, _748);
    uint param_25 = p;
    uint param_26 = 6u;
    float scaleY = pf(param_25, param_26, _748);
    uint param_27 = p;
    uint param_28 = 7u;
    float u0f = pf(param_27, param_28, _748);
    uint param_29 = p;
    uint param_30 = 8u;
    float v0f = pf(param_29, param_30, _748);
    uint param_31 = p;
    uint param_32 = 9u;
    float u1f = pf(param_31, param_32, _748);
    uint param_33 = p;
    uint param_34 = 10u;
    float v1f = pf(param_33, param_34, _748);
    float ty = (float(y) - oy) * scaleY;
    float texVf = v0f + ((v1f - v0f) * ty);
    float tx = (float(x) - ox) * scaleX;
    float texUf = u0f + ((u1f - u0f) * tx);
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
        texel = sampleTexture(param_35, param_36, param_37, param_38, param_39, param_40, _275, _710, _736, _1291);
    }
    else
    {
        uint param_41 = s;
        uint param_42 = 14u;
        uint size = st(param_41, param_42, _736);
        uint param_43 = s;
        float param_44 = texUf / float(size & 65535u);
        float param_45 = texVf / float(size >> 16u);
        float param_46 = 1.0;
        uint param_47 = 0u;
        uint param_48 = 0u;
        texel = sampleTexture(param_43, param_44, param_45, param_46, param_47, param_48, _275, _710, _736, _1291);
    }
    uint param_49 = s;
    uint4 param_50 = color;
    uint param_51 = texel;
    uint param_52 = s;
    int param_53 = x;
    int param_54 = y;
    uint param_55 = z;
    uint4 param_56 = combineTexture(param_49, param_50, param_51, _736);
    uint param_57 = fog;
    writePixel(param_52, param_53, param_54, param_55, param_56, param_57, _275, _461, _736);
}

static inline __attribute__((always_inline))
void drawTriangle(thread const uint& p, thread const uint& s, thread const int& x, thread const int& y, device SwizzleBuffer& _275, device VramBuffer& _461, device ClutBuffer& _710, device StateBuffer& _736, device PrimBuffer& _748, device TextureVram& _1291)
{
    uint param = p;
    uint param_1 = 1u;
    uint xr = pw(param, param_1, _748);
    uint param_2 = p;
    uint param_3 = 2u;
    uint yr = pw(param_2, param_3, _748);
    bool _2742 = x < int(xr & 65535u);
    bool _2751;
    if (!_2742)
    {
        _2751 = x > int(xr >> 16u);
    }
    else
    {
        _2751 = _2742;
    }
    bool _2760;
    if (!_2751)
    {
        _2760 = y < int(yr & 65535u);
    }
    else
    {
        _2760 = _2751;
    }
    bool _2769;
    if (!_2760)
    {
        _2769 = y > int(yr >> 16u);
    }
    else
    {
        _2769 = _2760;
    }
    if (_2769)
    {
        return;
    }
    spvUnsafeArray<int, 3> vx;
    spvUnsafeArray<int, 3> vy;
    for (uint i = 0u; i < 3u; i++)
    {
        uint param_4 = p;
        uint param_5 = 3u + (i * 2u);
        vx[i] = int(pw(param_4, param_5, _748));
        uint param_6 = p;
        uint param_7 = 4u + (i * 2u);
        vy[i] = int(pw(param_6, param_7, _748));
    }
    uint param_8 = p;
    uint param_9 = 9u;
    int sgn = int(pw(param_8, param_9, _748));
    uint param_10 = p;
    uint param_11 = 10u;
    float invArea = pf(param_10, param_11, _748);
    int sx = (x * 16) + 0;
    int sy = (y * 16) + 0;
    spvUnsafeArray<float, 3> e;
    for (uint i_1 = 0u; i_1 < 3u; i_1++)
    {
        uint a = (i_1 + 1u) % 3u;
        uint b = (i_1 + 2u) % 3u;
        int ea = (-(vy[b] - vy[a])) * sgn;
        int eb = (vx[b] - vx[a]) * sgn;
        ResType _2873 = spvMulExtended<ResType, int>(ea, (sx - vx[a]));
        int lo1 = _2873._m0;
        int hi1 = _2873._m1;
        ResType _2884 = spvMulExtended<ResType, int>(eb, (sy - vy[a]));
        int lo2 = _2884._m0;
        int hi2 = _2884._m1;
        uint _2889 = uint(lo1);
        uint _2891 = uint(lo2);
        ResType_1 _2894;
        _2894._m0 = _2889 + _2891;
        _2894._m1 = select(uint(1), uint(0), _2894._m0 >= max(_2889, _2891));
        uint carry = _2894._m1;
        uint lo = _2894._m0;
        int hi = (hi1 + hi2) + int(carry);
        bool _2906 = ea > 0;
        bool _2915;
        if (!_2906)
        {
            _2915 = (ea == 0) && (eb > 0);
        }
        else
        {
            _2915 = _2906;
        }
        bool bias0 = _2915;
        bool _2918 = hi > 0;
        bool _2927;
        if (!_2918)
        {
            _2927 = (hi == 0) && (lo != 0u);
        }
        else
        {
            _2927 = _2918;
        }
        bool positive = _2927;
        bool zero = (hi == 0) && (lo == 0u);
        bool _2941;
        if (!positive)
        {
            _2941 = zero && bias0;
        }
        else
        {
            _2941 = positive;
        }
        if (!_2941)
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
    float dzf = (pf(param_12, param_13, _748) * w1) + (pf(param_14, param_15, _748) * w2);
    float dzr = floor(dzf + 0.5);
    uint param_16 = p;
    uint param_17 = 33u;
    uint zbase = pw(param_16, param_17, _748);
    uint _3005;
    if (dzr >= 0.0)
    {
        uint _3013;
        if (dzr >= float(~zbase))
        {
            _3013 = 4294967295u;
        }
        else
        {
            _3013 = zbase + uint(dzr);
        }
        _3005 = _3013;
    }
    else
    {
        uint _3029;
        if ((-dzr) >= float(zbase))
        {
            _3029 = 0u;
        }
        else
        {
            _3029 = zbase - uint(-dzr);
        }
        _3005 = _3029;
    }
    uint zout = _3005;
    uint param_18 = s;
    uint param_19 = 21u;
    uint flags = st(param_18, param_19, _736);
    uint param_20 = p;
    uint param_21 = 17u;
    uint param_22 = pw(param_20, param_21, _748);
    uint4 c0 = unpackColor(param_22);
    uint param_23 = p;
    uint param_24 = 18u;
    uint param_25 = pw(param_23, param_24, _748);
    uint4 c1 = unpackColor(param_25);
    uint param_26 = p;
    uint param_27 = 19u;
    uint param_28 = pw(param_26, param_27, _748);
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
            uint uv0 = pw(param_33, param_34, _748);
            uint param_35 = p;
            uint param_36 = 30u;
            uint uv1 = pw(param_35, param_36, _748);
            uint param_37 = p;
            uint param_38 = 31u;
            uint uv2 = pw(param_37, param_38, _748);
            float fu = ((float(uv0 & 65535u) * w0) + (float(uv1 & 65535u) * w1)) + (float(uv2 & 65535u) * w2);
            float fv = ((float(uv0 >> 16u) * w0) + (float(uv1 >> 16u) * w1)) + (float(uv2 >> 16u) * w2);
            uint param_39 = s;
            float param_40 = 0.0;
            float param_41 = 0.0;
            float param_42 = 1.0;
            uint param_43 = uint(int(fu)) & 65535u;
            uint param_44 = uint(int(fv)) & 65535u;
            texel = sampleTexture(param_39, param_40, param_41, param_42, param_43, param_44, _275, _710, _736, _1291);
        }
        else
        {
            uint param_45 = p;
            uint param_46 = 20u;
            uint param_47 = p;
            uint param_48 = 23u;
            uint param_49 = p;
            uint param_50 = 26u;
            float is = ((pf(param_45, param_46, _748) * w0) + (pf(param_47, param_48, _748) * w1)) + (pf(param_49, param_50, _748) * w2);
            uint param_51 = p;
            uint param_52 = 21u;
            uint param_53 = p;
            uint param_54 = 24u;
            uint param_55 = p;
            uint param_56 = 27u;
            float it = ((pf(param_51, param_52, _748) * w0) + (pf(param_53, param_54, _748) * w1)) + (pf(param_55, param_56, _748) * w2);
            uint param_57 = p;
            uint param_58 = 22u;
            uint param_59 = p;
            uint param_60 = 25u;
            uint param_61 = p;
            uint param_62 = 28u;
            float iq = ((pf(param_57, param_58, _748) * w0) + (pf(param_59, param_60, _748) * w1)) + (pf(param_61, param_62, _748) * w2);
            uint param_63 = s;
            float param_64 = is;
            float param_65 = it;
            float param_66 = iq;
            uint param_67 = 0u;
            uint param_68 = 0u;
            texel = sampleTexture(param_63, param_64, param_65, param_66, param_67, param_68, _275, _710, _736, _1291);
        }
        uint param_69 = s;
        uint4 param_70 = color;
        uint param_71 = texel;
        color = combineTexture(param_69, param_70, param_71, _736);
    }
    uint param_72 = p;
    uint param_73 = 32u;
    uint fogs = pw(param_72, param_73, _748);
    float ffog = ((float(fogs & 255u) * w0) + (float((fogs >> 8u) & 255u) * w1)) + (float((fogs >> 16u) & 255u) * w2);
    int param_74 = int(ffog);
    uint fog = clampU8(param_74);
    uint param_75 = s;
    int param_76 = x;
    int param_77 = y;
    uint param_78 = zout;
    uint4 param_79 = color;
    uint param_80 = fog;
    writePixel(param_75, param_76, param_77, param_78, param_79, param_80, _275, _461, _736);
}

static inline __attribute__((always_inline))
void drawPrim(thread const uint& p, thread const int& x, thread const int& y, device SwizzleBuffer& _275, device VramBuffer& _461, device ClutBuffer& _710, device StateBuffer& _736, device PrimBuffer& _748, device TextureVram& _1291)
{
    uint param = p;
    uint param_1 = 0u;
    uint header = pw(param, param_1, _748);
    uint s = header >> 8u;
    switch (header & 255u)
    {
        case 0u:
        {
            uint param_2 = p;
            uint param_3 = s;
            int param_4 = x;
            int param_5 = y;
            drawPoint(param_2, param_3, param_4, param_5, _275, _461, _736, _748);
            break;
        }
        case 1u:
        {
            uint param_6 = p;
            uint param_7 = s;
            int param_8 = x;
            int param_9 = y;
            drawSprite(param_6, param_7, param_8, param_9, _275, _461, _710, _736, _748, _1291);
            break;
        }
        case 2u:
        {
            uint param_10 = p;
            uint param_11 = s;
            int param_12 = x;
            int param_13 = y;
            drawTriangle(param_10, param_11, param_12, param_13, _275, _461, _710, _736, _748, _1291);
            break;
        }
    }
}

kernel void gsRaster(device VramBuffer& _461 [[buffer(0)]], device SwizzleBuffer& _275 [[buffer(1)]], device ClutBuffer& _710 [[buffer(2)]], device PrimBuffer& _748 [[buffer(3)]], device StateBuffer& _736 [[buffer(4)]], device TileBuffer& _3613 [[buffer(5)]], device TileListBuffer& _3668 [[buffer(6)]], device TextureVram& _1291 [[buffer(7)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint4 tile = _3613.tiles[gl_WorkGroupID.x];
    int x = int((tile.x * 16u) + gl_LocalInvocationID.x);
    int y = int((tile.y * 16u) + gl_LocalInvocationID.y);
    for (uint base = 0u; base < tile.w; base += 32u)
    {
        uint count = min(32u, (tile.w - base));
        uint mask = 0u;
        for (uint k = 0u; k < count; k++)
        {
            uint param = _3668.tileList[(tile.z + base) + k];
            int param_1 = x;
            int param_2 = y;
            if (coversPixel(param, param_1, param_2, _748))
            {
                mask |= (1u << k);
            }
        }
        while (mask != 0u)
        {
            uint k_1 = uint(int(spvFindLSB(mask)));
            mask &= (mask - 1u);
            uint param_3 = _3668.tileList[(tile.z + base) + k_1];
            int param_4 = x;
            int param_5 = y;
            drawPrim(param_3, param_4, param_5, _275, _461, _710, _736, _748, _1291);
        }
    }
}

