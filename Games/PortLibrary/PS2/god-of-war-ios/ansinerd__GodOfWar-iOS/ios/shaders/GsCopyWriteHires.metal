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

struct CopyWriteParams
{
    uint4 uDst;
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

constant spvUnsafeArray<uint, 14> _171 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _178 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _237 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _249 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _257 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _268 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _293 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _70)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _70.gsScale) * 16u) + (_70.gsScale / 2u)) / _70.gsScale);
    gSubY = int((((plane / _70.gsScale) * 16u) + (_70.gsScale / 2u)) / _70.gsScale);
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _148)
{
    uint word = _148.swz[index >> 1u];
    uint _156;
    if ((index & 1u) != 0u)
    {
        _156 = word >> 16u;
    }
    else
    {
        _156 = word & 65535u;
    }
    return _156;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _148)
{
    uint sx = _171[f];
    uint sy = _178[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _237[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _148);
    uint bits = (pixel << _249[f]) + _257[f];
    return uint2((bits >> 3u) & _268[f], bits & 7u);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _70, device VramBuffer& _307)
{
    uint index = (min((loc.x >> 2u), 1048575u) * (_70.gsScale * _70.gsScale)) + gPlane;
    switch (_293[f])
    {
        case 1u:
        {
            _307.vram[index] = value;
            break;
        }
        case 2u:
        {
            _307.vram[index] = (_307.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _334 = atomic_fetch_and_explicit((device atomic_uint*)&_307.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _341 = atomic_fetch_or_explicit((device atomic_uint*)&_307.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _354 = atomic_fetch_and_explicit((device atomic_uint*)&_307.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _361 = atomic_fetch_or_explicit((device atomic_uint*)&_307.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _377 = atomic_fetch_and_explicit((device atomic_uint*)&_307.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _384 = atomic_fetch_or_explicit((device atomic_uint*)&_307.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _70, device SwizzleBuffer& _148, device VramBuffer& _307)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_293[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _148);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, gPlane, _70, _307);
}

kernel void gsCopyWriteHires(device VramBuffer& _307 [[buffer(0)]], device SwizzleBuffer& _148 [[buffer(1)]], device DataBuffer& _495 [[buffer(7)]], device CopyWriteParams& _427 [[buffer(8)]], device ScaleBuffer& _70 [[buffer(12)]], uint3 gl_GlobalInvocationID [[thread_position_in_grid]])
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
    uint rrw = ((device uint*)&_427.uSize)[0u];
    uint rrh = ((device uint*)&_427.uSize)[1u];
    if (i >= (rrw * rrh))
    {
        return;
    }
    uint x = i % rrw;
    uint y = i / rrw;
    if ((((device uint*)&_427.uSize)[2u] & 2u) != 0u)
    {
        x = (rrw - x) - 1u;
    }
    if ((((device uint*)&_427.uSize)[2u] & 1u) != 0u)
    {
        y = (rrh - y) - 1u;
    }
    uint param = gl_GlobalInvocationID.y;
    setPlane(param, gPlaneBase, gSubX, gSubY, gPlane, _70);
    i += ((gl_GlobalInvocationID.y * rrw) * rrh);
    uint param_1 = ((device uint*)&_427.uDst)[2u];
    uint param_2 = ((device uint*)&_427.uDst)[0u];
    uint param_3 = ((device uint*)&_427.uDst)[1u];
    uint param_4 = x + (((device uint*)&_427.uDst)[3u] & 65535u);
    uint param_5 = y + (((device uint*)&_427.uDst)[3u] >> 16u);
    uint param_6 = _495.data[i];
    writePixelRaw(param_1, param_2, param_3, param_4, param_5, param_6, gPlane, _70, _148, _307);
}

