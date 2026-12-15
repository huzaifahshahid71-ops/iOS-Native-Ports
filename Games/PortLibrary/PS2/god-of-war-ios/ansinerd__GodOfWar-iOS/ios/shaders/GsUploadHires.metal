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

struct HiresBuffer
{
    uint hiresPages[1];
};

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(256u, 1u, 1u);

constant spvUnsafeArray<uint, 14> _176 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _183 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _242 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _254 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _262 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _273 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _298 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
uint dataByte(thread const uint& base, thread const uint& index, device DataBuffer& _424)
{
    return (_424.data[base + (index >> 2u)] >> ((index & 3u) * 8u)) & 255u;
}

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _75)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _75.gsScale) * 16u) + (_75.gsScale / 2u)) / _75.gsScale);
    gSubY = int((((plane / _75.gsScale) * 16u) + (_75.gsScale / 2u)) / _75.gsScale);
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _153)
{
    uint word = _153.swz[index >> 1u];
    uint _161;
    if ((index & 1u) != 0u)
    {
        _161 = word >> 16u;
    }
    else
    {
        _161 = word & 65535u;
    }
    return _161;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _153)
{
    uint sx = _176[f];
    uint sy = _183[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _242[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _153);
    uint bits = (pixel << _254[f]) + _262[f];
    return uint2((bits >> 3u) & _273[f], bits & 7u);
}

static inline __attribute__((always_inline))
void storeAt(thread const uint& f, thread const uint2& loc, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _75, device VramBuffer& _312)
{
    uint index = (min((loc.x >> 2u), 1048575u) * (_75.gsScale * _75.gsScale)) + gPlane;
    switch (_298[f])
    {
        case 1u:
        {
            _312.vram[index] = value;
            break;
        }
        case 2u:
        {
            _312.vram[index] = (_312.vram[index] & 4278190080u) | (value & 16777215u);
            break;
        }
        case 3u:
        {
            uint shift = (loc.x & 2u) * 8u;
            uint _339 = atomic_fetch_and_explicit((device atomic_uint*)&_312.vram[index], ~(65535u << shift), memory_order_relaxed);
            uint _346 = atomic_fetch_or_explicit((device atomic_uint*)&_312.vram[index], (value & 65535u) << shift, memory_order_relaxed);
            break;
        }
        case 4u:
        {
            uint shift_1 = (loc.x & 3u) * 8u;
            uint _359 = atomic_fetch_and_explicit((device atomic_uint*)&_312.vram[index], ~(255u << shift_1), memory_order_relaxed);
            uint _366 = atomic_fetch_or_explicit((device atomic_uint*)&_312.vram[index], (value & 255u) << shift_1, memory_order_relaxed);
            break;
        }
        case 5u:
        {
            uint shift_2 = ((loc.x & 3u) * 8u) + loc.y;
            uint _382 = atomic_fetch_and_explicit((device atomic_uint*)&_312.vram[index], ~(15u << shift_2), memory_order_relaxed);
            uint _389 = atomic_fetch_or_explicit((device atomic_uint*)&_312.vram[index], (value & 15u) << shift_2, memory_order_relaxed);
            break;
        }
    }
}

static inline __attribute__((always_inline))
void writePixelRaw(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& value, thread uint& gPlane, device ScaleBuffer& _75, device SwizzleBuffer& _153, device VramBuffer& _312)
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
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _153);
    uint param_8 = value;
    storeAt(param_6, param_7, param_8, gPlane, _75, _312);
}

kernel void gsUploadHires(device VramBuffer& _312 [[buffer(0)]], device SwizzleBuffer& _153 [[buffer(1)]], device DataBuffer& _424 [[buffer(7)]], device UploadParams& _442 [[buffer(8)]], device ScaleBuffer& _75 [[buffer(12)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint gPlaneBase = 0u;
    int gSubX = 0;
    int gSubY = 0;
    uint gTexPlane = 0u;
    uint gPlane = 0u;
    bool gCorner = false;
    float gCornerU = 0.0;
    float gCornerV = 0.0;
    uint entry = _424.data[((device uint*)&_442.uUpload)[0u] + gl_WorkGroupID.x];
    uint d = (entry & 65535u) * 9u;
    uint i = ((entry >> 16u) * 256u) + gl_LocalInvocationID.x;
    if (i >= _424.data[d + 5u])
    {
        return;
    }
    uint dbp = _424.data[d];
    uint dbw = _424.data[d + 1u];
    uint dpsm = _424.data[d + 2u];
    uint rrw = _424.data[d + 3u];
    uint pixel = _424.data[d + 4u] + i;
    uint x = _424.data[d + 6u] + (pixel % rrw);
    uint y = _424.data[d + 7u] + (pixel / rrw);
    uint base = _424.data[d + 8u];
    uint value;
    switch (dpsm)
    {
        case 0u:
        case 48u:
        {
            value = _424.data[base + i];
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
            value = (dataByte(param, param_1, _424) | (dataByte(param_2, param_3, _424) << 8u)) | (dataByte(param_4, param_5, _424) << 16u);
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
            value = dataByte(param_6, param_7, _424) | (dataByte(param_8, param_9, _424) << 8u);
            break;
        }
        case 19u:
        case 27u:
        {
            uint param_10 = base;
            uint param_11 = i;
            value = dataByte(param_10, param_11, _424);
            break;
        }
        default:
        {
            uint param_12 = base;
            uint param_13 = i >> 1u;
            value = (dataByte(param_12, param_13, _424) >> ((i & 1u) * 4u)) & 15u;
            break;
        }
    }
    for (uint plane = 0u; plane < (_75.gsScale * _75.gsScale); plane++)
    {
        uint param_14 = plane;
        setPlane(param_14, gPlaneBase, gSubX, gSubY, gPlane, _75);
        uint param_15 = dpsm;
        uint param_16 = dbp;
        uint param_17 = dbw;
        uint param_18 = x;
        uint param_19 = y;
        uint param_20 = value;
        writePixelRaw(param_15, param_16, param_17, param_18, param_19, param_20, gPlane, _75, _153, _312);
    }
}

