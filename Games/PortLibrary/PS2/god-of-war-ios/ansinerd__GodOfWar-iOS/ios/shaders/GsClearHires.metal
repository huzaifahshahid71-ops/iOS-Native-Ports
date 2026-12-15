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

struct ClearParams
{
    uint4 uFrame;
    uint4 uRect;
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

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(16u, 16u, 1u);

constant spvUnsafeArray<uint, 14> _190 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _197 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _256 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _268 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _276 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _287 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _298 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _89)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _89.gsScale) * 16u) + (_89.gsScale / 2u)) / _89.gsScale);
    gSubY = int((((plane / _89.gsScale) * 16u) + (_89.gsScale / 2u)) / _89.gsScale);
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _167)
{
    uint word = _167.swz[index >> 1u];
    uint _175;
    if ((index & 1u) != 0u)
    {
        _175 = word >> 16u;
    }
    else
    {
        _175 = word & 65535u;
    }
    return _175;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _167)
{
    uint sx = _190[f];
    uint sy = _197[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _256[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _167);
    uint bits = (pixel << _268[f]) + _276[f];
    return uint2((bits >> 3u) & _287[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_298[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, thread uint& gPlane, device ScaleBuffer& _89, device VramBuffer& _350)
{
    uint param = _350.vram[(min((loc.x >> 2u), 1048575u) * (_89.gsScale * _89.gsScale)) + gPlane];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread uint& gPlane, device ScaleBuffer& _89, device SwizzleBuffer& _167, device VramBuffer& _350)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_298[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _167);
    return loadAt(param_6, param_7, gPlane, _89, _350);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _89, device VramBuffer& _350)
{
    uint index = (min((loc.x >> 2u), 1048575u) * (_89.gsScale * _89.gsScale)) + gPlane;
    switch (_298[f])
    {
        case 1u:
        {
            _350.vram[index] = value;
            break;
        }
        case 2u:
        {
            _350.vram[index] = (_350.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _422 = atomic_fetch_and_explicit((device atomic_uint*)&_350.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _429 = atomic_fetch_or_explicit((device atomic_uint*)&_350.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _441 = atomic_fetch_and_explicit((device atomic_uint*)&_350.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _448 = atomic_fetch_or_explicit((device atomic_uint*)&_350.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _463 = atomic_fetch_and_explicit((device atomic_uint*)&_350.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _470 = atomic_fetch_or_explicit((device atomic_uint*)&_350.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _89, device SwizzleBuffer& _167, device VramBuffer& _350)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_298[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _167);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, gPlane, _89, _350);
}

kernel void gsClearHires(device VramBuffer& _350 [[buffer(0)]], device SwizzleBuffer& _167 [[buffer(1)]], device ClearParams& _535 [[buffer(8)]], device ScaleBuffer& _89 [[buffer(12)]], uint3 gl_GlobalInvocationID [[thread_position_in_grid]])
{
    uint gPlaneBase = 0u;
    int gSubX = 0;
    int gSubY = 0;
    uint gTexPlane = 0u;
    uint gPlane = 0u;
    bool gCorner = false;
    float gCornerU = 0.0;
    float gCornerV = 0.0;
    uint x = ((device uint*)&_535.uRect)[0u] + gl_GlobalInvocationID.x;
    uint y = ((device uint*)&_535.uRect)[1u] + gl_GlobalInvocationID.y;
    bool _555 = x > ((device uint*)&_535.uRect)[2u];
    bool _563;
    if (!_555)
    {
        _563 = y > ((device uint*)&_535.uRect)[3u];
    }
    else
    {
        _563 = _555;
    }
    if (_563)
    {
        return;
    }
    uint fbp = ((device uint*)&_535.uFrame)[0u];
    uint fbw = ((device uint*)&_535.uFrame)[1u] & 65535u;
    uint psm = ((device uint*)&_535.uFrame)[1u] >> 16u;
    uint mask = ((device uint*)&_535.uFrame)[2u];
    uint source = ((device uint*)&_535.uFrame)[3u];
    uint pixel = source;
    if (gl_GlobalInvocationID.z >= (_89.gsScale * _89.gsScale))
    {
        return;
    }
    uint param = gl_GlobalInvocationID.z;
    setPlane(param, gPlaneBase, gSubX, gSubY, gPlane, _89);
    if (mask != 0u)
    {
        uint param_1 = psm;
        uint param_2 = fbp;
        uint param_3 = fbw;
        uint param_4 = x;
        uint param_5 = y;
        pixel = (pixel & (~mask)) | (readPixel(param_1, param_2, param_3, param_4, param_5, gPlane, _89, _167, _350) & mask);
    }
    uint param_6 = psm;
    uint param_7 = fbp;
    uint param_8 = fbw;
    uint param_9 = x;
    uint param_10 = y;
    uint param_11 = pixel;
    writePixelRaw(param_6, param_7, param_8, param_9, param_10, param_11, gPlane, _89, _167, _350);
}

