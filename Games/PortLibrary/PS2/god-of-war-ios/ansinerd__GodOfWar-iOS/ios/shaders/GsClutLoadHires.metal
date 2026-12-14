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

struct ClutOpBuffer
{
    uint clutOps[1];
};

struct ClutParams
{
    uint4 uClutA;
    uint4 uClutB;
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

constant spvUnsafeArray<uint, 14> _182 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _189 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _248 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _260 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _268 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _279 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _290 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

static inline __attribute__((always_inline))
void setPlane(thread const uint& plane, thread uint& gPlaneBase, thread int& gSubX, thread int& gSubY, thread uint& gPlane, device ScaleBuffer& _81)
{
    gPlane = plane;
    gPlaneBase = plane * 1048576u;
    gSubX = int((((plane % _81.gsScale) * 16u) + (_81.gsScale / 2u)) / _81.gsScale);
    gSubY = int((((plane / _81.gsScale) * 16u) + (_81.gsScale / 2u)) / _81.gsScale);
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
uint swzAt(thread const uint& index, device SwizzleBuffer& _159)
{
    uint word = _159.swz[index >> 1u];
    uint _167;
    if ((index & 1u) != 0u)
    {
        _167 = word >> 16u;
    }
    else
    {
        _167 = word & 65535u;
    }
    return _167;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _159)
{
    uint sx = _182[f];
    uint sy = _189[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _248[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _159);
    uint bits = (pixel << _260[f]) + _268[f];
    return uint2((bits >> 3u) & _279[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_290[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, thread uint& gPlane, device ScaleBuffer& _81, device VramBuffer& _342)
{
    uint param = _342.vram[(min((loc.x >> 2u), 1048575u) * (_81.gsScale * _81.gsScale)) + gPlane];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixelEpoch(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& epoch, thread const uint& finalEpoch, thread uint& gPlane, device ScaleBuffer& _81, device SwizzleBuffer& _159, device VramBuffer& _342)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_290[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint2 loc = locate(param_1, param_2, param_3, param_4, param_5, _159);
    uint param_6 = f;
    uint2 param_7 = loc;
    return loadAt(param_6, param_7, gPlane, _81, _342);
}

static inline __attribute__((always_inline))
uint clutHalf(thread const uint& op, thread const uint& hw, thread uint& gPlane, device ScaleBuffer& _81, device SwizzleBuffer& _159, device VramBuffer& _342, device ClutOpBuffer& _405, device ClutParams& _537)
{
    uint p = op * 24u;
    bool fourBit = _405.clutOps[p + 1u] != 0u;
    uint cbp = _405.clutOps[p + 2u];
    uint mode = _405.clutOps[p + 3u];
    uint cbw = _405.clutOps[p + 4u];
    uint cou = _405.clutOps[p + 5u];
    uint cov = _405.clutOps[p + 6u];
    uint cpsm = mode & 255u;
    uint csm = (mode >> 8u) & 255u;
    uint csa = (mode >> 16u) & 255u;
    bool sixteenBit = (cpsm == 2u) || (cpsm == 10u);
    uint csaMask = sixteenBit ? 31u : 15u;
    uint destinationBase = (csa & csaMask) << 4u;
    bool loadCsm1Suffix = ((csm == 0u) && (!sixteenBit)) && (!fourBit);
    uint shift = 0u;
    uint entry;
    if (sixteenBit)
    {
        entry = (hw - destinationBase) & 511u;
    }
    else
    {
        uint destination = hw & 255u;
        shift = (hw >> 8u) * 16u;
        uint _488;
        if (loadCsm1Suffix)
        {
            _488 = destination;
        }
        else
        {
            _488 = (destination - destinationBase) & 255u;
        }
        entry = _488;
    }
    uint sourceWidth = 1u;
    uint sourceX;
    uint sourceY;
    if (csm == 0u)
    {
        uint sourceIndex = ((entry & 4294967271u) | ((entry & 8u) << 1u)) | ((entry & 16u) >> 1u);
        sourceX = sourceIndex & 15u;
        sourceY = sourceIndex >> 4u;
    }
    else
    {
        sourceWidth = (cbw != 0u) ? cbw : 1u;
        sourceX = (cou << 4u) + entry;
        sourceY = cov;
    }
    uint param = cpsm;
    uint param_1 = cbp;
    uint param_2 = sourceWidth;
    uint param_3 = sourceX;
    uint param_4 = sourceY;
    uint param_5 = _405.clutOps[p + 7u];
    uint param_6 = ((device uint*)&_537.uClutA)[1u];
    uint raw = readPixelEpoch(param, param_1, param_2, param_3, param_4, param_5, param_6, gPlane, _81, _159, _342);
    return (raw >> shift) & 65535u;
}

kernel void gsClutLoadHires(device VramBuffer& _342 [[buffer(0)]], device SwizzleBuffer& _159 [[buffer(1)]], device ClutBuffer& _620 [[buffer(2)]], device ClutOpBuffer& _405 [[buffer(8)]], device ClutParams& _537 [[buffer(10)]], device ScaleBuffer& _81 [[buffer(12)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint gPlaneBase = 0u;
    int gSubX = 0;
    int gSubY = 0;
    uint gTexPlane = 0u;
    uint gPlane = 0u;
    bool gCorner = false;
    float gCornerU = 0.0;
    float gCornerV = 0.0;
    uint param = 0u;
    setPlane(param, gPlaneBase, gSubX, gSubY, gPlane, _81);
    uint op = gl_WorkGroupID.x;
    uint lid = gl_LocalInvocationID.x;
    uint p = op * 24u;
    uint target = _405.clutOps[p];
    uint word = 0u;
    uint _614;
    for (uint part = 0u; part < 2u; part++)
    {
        uint hw = (lid * 2u) + part;
        uint block = hw >> 4u;
        uint writer = (_405.clutOps[(p + 8u) + (block >> 1u)] >> ((block & 1u) * 16u)) & 65535u;
        if (writer == 65535u)
        {
            _614 = (_620.clut[(((device uint*)&_537.uClutA)[0u] * 256u) + lid] >> (part * 16u)) & 65535u;
        }
        else
        {
            uint param_1 = writer;
            uint param_2 = hw;
            _614 = clutHalf(param_1, param_2, gPlane, _81, _159, _342, _405, _537);
        }
        uint value = _614;
        word |= (value << (part * 16u));
    }
    _620.clut[(target * 256u) + lid] = word;
}

