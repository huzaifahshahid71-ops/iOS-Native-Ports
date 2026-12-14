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

struct SwizzleBuffer
{
    uint swz[1];
};

struct VramBuffer
{
    uint vram[1];
};

struct PresentParams
{
    uint4 uOut;
    uint4 uMode;
    uint uC1[12];
    uint uC2[12];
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

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(16u, 16u, 1u);

constant spvUnsafeArray<uint, 14> _155 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _162 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _221 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _233 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _241 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _252 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _263 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
uint circuitVal(thread const uint& idx, thread const uint& field, device PresentParams& _430)
{
    uint _422;
    if (idx == 0u)
    {
        _422 = _430.uC1[field];
    }
    else
    {
        _422 = _430.uC2[field];
    }
    return _422;
}

static inline __attribute__((always_inline))
bool covers(thread const uint& idx, thread const int& rx, thread const int& ry, device PresentParams& _430)
{
    uint param = idx;
    uint param_1 = 6u;
    int dx = int(circuitVal(param, param_1, _430));
    uint param_2 = idx;
    uint param_3 = 7u;
    int dy = int(circuitVal(param_2, param_3, _430));
    uint param_4 = idx;
    uint param_5 = 8u;
    int dw = int(circuitVal(param_4, param_5, _430));
    uint param_6 = idx;
    uint param_7 = 9u;
    int dh = int(circuitVal(param_6, param_7, _430));
    uint param_8 = idx;
    uint param_9 = 0u;
    bool _475 = (circuitVal(param_8, param_9, _430) != 0u) && (rx >= dx);
    bool _483;
    if (_475)
    {
        _483 = rx < (dx + dw);
    }
    else
    {
        _483 = _475;
    }
    bool _487 = _483 && (ry >= dy);
    bool _495;
    if (_487)
    {
        _495 = ry < (dy + dh);
    }
    else
    {
        _495 = _487;
    }
    return _495;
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _129)
{
    uint word = _129.swz[index >> 1u];
    uint _139;
    if ((index & 1u) != 0u)
    {
        _139 = word >> 16u;
    }
    else
    {
        _139 = word & 65535u;
    }
    return _139;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _129)
{
    uint sx = _155[f];
    uint sy = _162[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _221[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _129);
    uint bits = (pixel << _233[f]) + _241[f];
    return uint2((bits >> 3u) & _252[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_263[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, device VramBuffer& _315)
{
    uint param = _315.vram[min((loc.x >> 2u), 1048575u)];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixel(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _129, device VramBuffer& _315)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_263[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint param_6 = f;
    uint2 param_7 = locate(param_1, param_2, param_3, param_4, param_5, _129);
    return loadAt(param_6, param_7, _315);
}

static inline __attribute__((always_inline))
uint displayToRgba(thread const uint& psm, thread const uint& raw)
{
    switch (psm & 15u)
    {
        case 0u:
        {
            return raw;
        }
        case 1u:
        {
            return (raw & 16777215u) | 2147483648u;
        }
        case 2u:
        case 10u:
        {
            uint r = raw & 31u;
            uint g = (raw >> 5u) & 31u;
            uint b = (raw >> 10u) & 31u;
            return ((((r << 3u) | (r >> 2u)) | (((g << 3u) | (g >> 2u)) << 8u)) | (((b << 3u) | (b >> 2u)) << 16u)) | (((raw & 32768u) != 0u) ? 2147483648u : 0u);
        }
    }
    return raw;
}

static inline __attribute__((always_inline))
uint readCircuit(thread const uint& idx, thread const int& rx, thread const int& ry, device SwizzleBuffer& _129, device VramBuffer& _315, device PresentParams& _430)
{
    uint param = idx;
    uint param_1 = 6u;
    int relX = rx - int(circuitVal(param, param_1, _430));
    uint param_2 = idx;
    uint param_3 = 7u;
    int relY = ry - int(circuitVal(param_2, param_3, _430));
    if (relX < 0)
    {
        relX = 0;
    }
    if (relY < 0)
    {
        relY = 0;
    }
    uint param_4 = idx;
    uint param_5 = 10u;
    uint hdiv = max(circuitVal(param_4, param_5, _430), 1u);
    uint param_6 = idx;
    uint param_7 = 11u;
    uint vdiv = max(circuitVal(param_6, param_7, _430), 1u);
    uint param_8 = idx;
    uint param_9 = 4u;
    uint bx = ((uint(relX) / hdiv) + circuitVal(param_8, param_9, _430)) & 2047u;
    uint param_10 = idx;
    uint param_11 = 5u;
    uint by = ((uint(relY) / vdiv) + circuitVal(param_10, param_11, _430)) & 2047u;
    uint param_12 = idx;
    uint param_13 = 3u;
    uint psm = circuitVal(param_12, param_13, _430);
    uint param_14 = idx;
    uint param_15 = 1u;
    uint param_16 = idx;
    uint param_17 = 2u;
    uint param_18 = psm;
    uint param_19 = circuitVal(param_14, param_15, _430) * 32u;
    uint param_20 = circuitVal(param_16, param_17, _430);
    uint param_21 = bx;
    uint param_22 = by;
    uint param_23 = psm;
    uint param_24 = readPixel(param_18, param_19, param_20, param_21, param_22, _129, _315);
    return displayToRgba(param_23, param_24);
}

static inline __attribute__((always_inline))
uint clampU8(thread const int& v)
{
    return uint(clamp(v, 0, 255));
}

static inline __attribute__((always_inline))
uint blendChannel(thread const uint& src, thread const uint& dst, thread const uint& factor)
{
    int delta = int(src) - int(dst);
    int param = int(dst) + ((delta * int(factor)) / 255);
    return clampU8(param);
}

kernel void gsPresent(device VramBuffer& _315 [[buffer(0)]], device SwizzleBuffer& _129 [[buffer(1)]], device DataBuffer& _801 [[buffer(7)]], device PresentParams& _430 [[buffer(8)]], uint3 gl_GlobalInvocationID [[thread_position_in_grid]])
{
    uint ox = gl_GlobalInvocationID.x;
    uint oy = gl_GlobalInvocationID.y;
    uint width = ((device uint*)&_430.uOut)[0u];
    uint height = ((device uint*)&_430.uOut)[1u];
    if ((ox >= width) || (oy >= height))
    {
        return;
    }
    int x0 = int(((device uint*)&_430.uOut)[2u] & 65535u);
    int y0 = int(((device uint*)&_430.uOut)[2u] >> 16u);
    int hstep = int(((device uint*)&_430.uOut)[3u] & 65535u);
    int vstep = int(((device uint*)&_430.uOut)[3u] >> 16u);
    int ry = (y0 + (int(oy) * vstep)) + (vstep / 2);
    int rx = (x0 + (int(ox) * hstep)) + (hstep / 2);
    uint param = 0u;
    int param_1 = rx;
    int param_2 = ry;
    bool in1 = covers(param, param_1, param_2, _430);
    uint param_3 = 1u;
    int param_4 = rx;
    int param_5 = ry;
    bool in2 = covers(param_3, param_4, param_5, _430);
    uint outPixel = 4278190080u;
    if (in1 || in2)
    {
        uint bg = ((device uint*)&_430.uMode)[0u];
        uint r = bg & 255u;
        uint g = (bg >> 8u) & 255u;
        uint b = (bg >> 16u) & 255u;
        bool slbg = (((device uint*)&_430.uMode)[1u] & 1u) != 0u;
        bool mmod = (((device uint*)&_430.uMode)[1u] & 2u) != 0u;
        uint alp = ((device uint*)&_430.uMode)[2u];
        if (in2 && (!slbg))
        {
            uint param_6 = 1u;
            int param_7 = rx;
            int param_8 = ry;
            uint color = readCircuit(param_6, param_7, param_8, _129, _315, _430);
            r = color & 255u;
            g = (color >> 8u) & 255u;
            b = (color >> 16u) & 255u;
        }
        if (in1)
        {
            uint param_9 = 0u;
            int param_10 = rx;
            int param_11 = ry;
            uint color_1 = readCircuit(param_9, param_10, param_11, _129, _315, _430);
            uint _754;
            if (mmod)
            {
                _754 = alp;
            }
            else
            {
                _754 = min(255u, ((color_1 >> 24u) * 2u));
            }
            uint factor = _754;
            uint param_12 = color_1 & 255u;
            uint param_13 = r;
            uint param_14 = factor;
            r = blendChannel(param_12, param_13, param_14);
            uint param_15 = (color_1 >> 8u) & 255u;
            uint param_16 = g;
            uint param_17 = factor;
            g = blendChannel(param_15, param_16, param_17);
            uint param_18 = (color_1 >> 16u) & 255u;
            uint param_19 = b;
            uint param_20 = factor;
            b = blendChannel(param_18, param_19, param_20);
        }
        outPixel = ((r | (g << 8u)) | (b << 16u)) | 4278190080u;
    }
    _801.data[(oy * width) + ox] = outPixel;
}

