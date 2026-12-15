#pragma clang diagnostic ignored "-Wmissing-prototypes"
#pragma clang diagnostic ignored "-Wmissing-braces"

#include <metal_stdlib>
#include <simd/simd.h>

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

struct CopyReadParams
{
    uint4 uSrc;
    uint4 uSize;
};

struct DataBuffer
{
    uint data[1];
};

struct ClutBuffer
{
    uint clut[1];
};

struct PageMapBuffer
{
    uint pageMap[1];
};

struct HiresBuffer
{
    uint hiresPages[1];
};

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(256u, 1u, 1u);

constant spvUnsafeArray<uint, 14> _175 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _182 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _241 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _253 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _261 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _272 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _283 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _74)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _74.gsScale) * 16u) + (_74.gsScale / 2u)) / _74.gsScale);
    gSubY = int((((plane / _74.gsScale) * 16u) + (_74.gsScale / 2u)) / _74.gsScale);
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _152)
{
    uint word = _152.swz[index >> 1u];
    uint _160;
    if ((index & 1u) != 0u)
    {
        _160 = word >> 16u;
    }
    else
    {
        _160 = word & 65535u;
    }
    return _160;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _152)
{
    uint sx = _175[f];
    uint sy = _182[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _241[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _152);
    uint bits = (pixel << _253[f]) + _261[f];
    return uint2((bits >> 3u) & _272[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_283[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, thread uint& gPlane, device ScaleBuffer& _74, device VramBuffer& _335)
{
    uint param = _335.vram[(min((loc.x >> 2u), 1048575u) * (_74.gsScale * _74.gsScale)) + gPlane];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread uint& gPlane, device ScaleBuffer& _74, device SwizzleBuffer& _152, device VramBuffer& _335)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_283[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _152);
    return loadAt(param_6, param_7, gPlane, _74, _335);
}

kernel void gsCopyReadHires(device VramBuffer& _335 [[buffer(0)]], device SwizzleBuffer& _152 [[buffer(1)]], device DataBuffer& _457 [[buffer(7)]], device CopyReadParams& _399 [[buffer(8)]], device ScaleBuffer& _74 [[buffer(12)]], uint3 gl_GlobalInvocationID [[thread_position_in_grid]])
{
    uint gPlaneBase = 0u;
    int gSubX = 0;
    int gSubY = 0;
    uint gTexPlane = 0u;
    uint gPlane = 0u;
    bool gCorner = false;
    float gCornerU = 0.0;
    float gCornerV = 0.0;
    uint i = gl_GlobalInvocationID.x;
    uint rrw = ((device uint*)&_399.uSize)[0u];
    uint rrh = ((device uint*)&_399.uSize)[1u];
    if (i >= (rrw * rrh))
    {
        return;
    }
    uint x = i % rrw;
    uint y = i / rrw;
    if ((((device uint*)&_399.uSize)[2u] & 2u) != 0u)
    {
        x = (rrw - x) - 1u;
    }
    if ((((device uint*)&_399.uSize)[2u] & 1u) != 0u)
    {
        y = (rrh - y) - 1u;
    }
    uint param = gl_GlobalInvocationID.y;
    setPlane(param, gPlaneBase, gSubX, gSubY, gPlane, _74);
    i += ((gl_GlobalInvocationID.y * rrw) * rrh);
    uint param_1 = ((device uint*)&_399.uSrc)[2u];
    uint param_2 = ((device uint*)&_399.uSrc)[0u];
    uint param_3 = ((device uint*)&_399.uSrc)[1u];
    uint param_4 = x + (((device uint*)&_399.uSrc)[3u] & 65535u);
    uint param_5 = y + (((device uint*)&_399.uSrc)[3u] >> 16u);
    _457.data[i] = readPixel(param_1, param_2, param_3, param_4, param_5, gPlane, _74, _152, _335);
}

