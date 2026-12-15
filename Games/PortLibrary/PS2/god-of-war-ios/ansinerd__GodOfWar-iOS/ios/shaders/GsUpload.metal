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

struct DataBuffer
{
    uint data[1];
};

struct UploadParams
{
    uint4 uUpload;
};

struct ClutBuffer
{
    uint clut[1];
};

struct PageMapBuffer
{
    uint pageMap[1];
};

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(256u, 1u, 1u);

constant spvUnsafeArray<uint, 14> _124 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _131 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _190 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _202 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _210 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _221 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _238 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
uint dataByte(thread const uint& base, thread const uint& index, device DataBuffer& _364)
{
    return (_364.data[base + (index >> 2u)] >> ((index & 3u) * 8u)) & 255u;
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _96)
{
    uint word = _96.swz[index >> 1u];
    uint _108;
    if ((index & 1u) != 0u)
    {
        _108 = word >> 16u;
    }
    else
    {
        _108 = word & 65535u;
    }
    return _108;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _96)
{
    uint sx = _124[f];
    uint sy = _131[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _190[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _96);
    uint bits = (pixel << _202[f]) + _210[f];
    return uint2((bits >> 3u) & _221[f], bits & 7u);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, device VramBuffer& _252)
{
    uint index = min((loc.x >> 2u), 1048575u);
    switch (_238[f])
    {
        case 1u:
        {
            _252.vram[index] = value;
            break;
        }
        case 2u:
        {
            _252.vram[index] = (_252.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _279 = atomic_fetch_and_explicit((device atomic_uint*)&_252.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _286 = atomic_fetch_or_explicit((device atomic_uint*)&_252.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _299 = atomic_fetch_and_explicit((device atomic_uint*)&_252.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _306 = atomic_fetch_or_explicit((device atomic_uint*)&_252.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _322 = atomic_fetch_and_explicit((device atomic_uint*)&_252.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _329 = atomic_fetch_or_explicit((device atomic_uint*)&_252.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, device SwizzleBuffer& _96, device VramBuffer& _252)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_238[f] == 0u)
    {
        return;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _96);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, _252);
}

kernel void gsUpload(device VramBuffer& _252 [[buffer(0)]], device SwizzleBuffer& _96 [[buffer(1)]], device DataBuffer& _364 [[buffer(7)]], device UploadParams& _382 [[buffer(8)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint entry = _364.data[((device uint*)&_382.uUpload)[0u] + gl_WorkGroupID.x];
    uint d = (entry & 65535u) * 9u;
    uint i = ((entry >> 16u) * 256u) + gl_LocalInvocationID.x;
    if (i >= _364.data[d + 5u])
    {
        return;
    }
    uint dbp = _364.data[d];
    uint dbw = _364.data[d + 1u];
    uint dpsm = _364.data[d + 2u];
    uint rrw = _364.data[d + 3u];
    uint pixel = _364.data[d + 4u] + i;
    uint x = _364.data[d + 6u] + (pixel % rrw);
    uint y = _364.data[d + 7u] + (pixel / rrw);
    uint base = _364.data[d + 8u];
    uint value;
    switch (dpsm)
    {
        case 0u:
        case 48u:
        {
            value = _364.data[base + i];
            break;
        }
        case 1u:
        case 49u:
        {
            uint param = base;
            uint param_1 = i * 3u;
            uint param_2 = base;
            uint param_3 = (i * 3u) + 1u;
            uint param_4 = base;
            uint param_5 = (i * 3u) + 2u;
            value = (dataByte(param, param_1, _364) | (dataByte(param_2, param_3, _364) << 8u)) | (dataByte(param_4, param_5, _364) << 16u);
            break;
        }
        case 2u:
        case 10u:
        case 50u:
        case 58u:
        {
            uint param_6 = base;
            uint param_7 = i * 2u;
            uint param_8 = base;
            uint param_9 = (i * 2u) + 1u;
            value = dataByte(param_6, param_7, _364) | (dataByte(param_8, param_9, _364) << 8u);
            break;
        }
        case 19u:
        case 27u:
        {
            uint param_10 = base;
            uint param_11 = i;
            value = dataByte(param_10, param_11, _364);
            break;
        }
        default:
        {
            uint param_12 = base;
            uint param_13 = i >> 1u;
            value = (dataByte(param_12, param_13, _364) >> ((i & 1u) * 4u)) & 15u;
            break;
        }
    }
    uint param_14 = dpsm;
    uint param_15 = dbp;
    uint param_16 = dbw;
    uint param_17 = x;
    uint param_18 = y;
    uint param_19 = value;
    writePixelRaw(param_14, param_15, param_16, param_17, param_18, param_19, _96, _252);
}

