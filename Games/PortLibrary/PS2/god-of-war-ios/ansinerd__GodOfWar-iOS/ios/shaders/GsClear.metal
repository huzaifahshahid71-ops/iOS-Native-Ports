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

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(16u, 16u, 1u);

constant spvUnsafeArray<uint, 14> _138 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _145 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _204 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _216 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _224 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _235 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _246 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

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
uint swzAt(thread const uint& index, device SwizzleBuffer& _110)
{
    uint word = _110.swz[index >> 1u];
    uint _122;
    if ((index & 1u) != 0u)
    {
        _122 = word >> 16u;
    }
    else
    {
        _122 = word & 65535u;
    }
    return _122;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _110)
{
    uint sx = _138[f];
    uint sy = _145[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _204[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _110);
    uint bits = (pixel << _216[f]) + _224[f];
    return uint2((bits >> 3u) & _235[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_246[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, device VramBuffer& _298)
{
    uint param = _298.vram[min((loc.x >> 2u), 1048575u)];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _110, device VramBuffer& _298)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_246[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _110);
    return loadAt(param_6, param_7, _298);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, device VramBuffer& _298)
{
    uint index = min((loc.x >> 2u), 1048575u);
    switch (_246[f])
    {
        case 1u:
        {
            _298.vram[index] = value;
            break;
        }
        case 2u:
        {
            _298.vram[index] = (_298.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _354 = atomic_fetch_and_explicit((device atomic_uint*)&_298.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _361 = atomic_fetch_or_explicit((device atomic_uint*)&_298.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _373 = atomic_fetch_and_explicit((device atomic_uint*)&_298.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _380 = atomic_fetch_or_explicit((device atomic_uint*)&_298.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _395 = atomic_fetch_and_explicit((device atomic_uint*)&_298.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _402 = atomic_fetch_or_explicit((device atomic_uint*)&_298.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, device SwizzleBuffer& _110, device VramBuffer& _298)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_246[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _110);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, _298);
}

kernel void gsClear(device VramBuffer& _298 [[buffer(0)]], device SwizzleBuffer& _110 [[buffer(1)]], device ClearParams& _467 [[buffer(8)]], uint3 gl_GlobalInvocationID [[thread_position_in_grid]])
{
    uint x = ((device uint*)&_467.uRect)[0u] + gl_GlobalInvocationID.x;
    uint y = ((device uint*)&_467.uRect)[1u] + gl_GlobalInvocationID.y;
    bool _487 = x > ((device uint*)&_467.uRect)[2u];
    bool _495;
    if (!_487)
    {
        _495 = y > ((device uint*)&_467.uRect)[3u];
    }
    else
    {
        _495 = _487;
    }
    if (_495)
    {
        return;
    }
    uint fbp = ((device uint*)&_467.uFrame)[0u];
    uint fbw = ((device uint*)&_467.uFrame)[1u] & 65535u;
    uint psm = ((device uint*)&_467.uFrame)[1u] >> 16u;
    uint mask = ((device uint*)&_467.uFrame)[2u];
    uint source = ((device uint*)&_467.uFrame)[3u];
    uint pixel = source;
    if (mask != 0u)
    {
        uint param = psm;
        uint param_1 = fbp;
        uint param_2 = fbw;
        uint param_3 = x;
        uint param_4 = y;
        pixel = (pixel & (~mask)) | (readPixel(param, param_1, param_2, param_3, param_4, _110, _298) & mask);
    }
    uint param_5 = psm;
    uint param_6 = fbp;
    uint param_7 = fbw;
    uint param_8 = x;
    uint param_9 = y;
    uint param_10 = pixel;
    writePixelRaw(param_5, param_6, param_7, param_8, param_9, param_10, _110, _298);
}

