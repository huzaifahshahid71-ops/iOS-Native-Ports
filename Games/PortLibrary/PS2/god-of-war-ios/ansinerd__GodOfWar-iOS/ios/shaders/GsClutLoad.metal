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

constant uint3 gl_WorkGroupSize [[maybe_unused]] = uint3(256u, 1u, 1u);

constant spvUnsafeArray<uint, 14> _130 = spvUnsafeArray<uint, 14>({ 6u, 6u, 6u, 6u, 7u, 7u, 6u, 6u, 6u, 6u, 6u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _137 = spvUnsafeArray<uint, 14>({ 5u, 5u, 6u, 6u, 6u, 7u, 5u, 5u, 5u, 5u, 5u, 6u, 6u, 0u });
constant spvUnsafeArray<uint, 14> _196 = spvUnsafeArray<uint, 14>({ 0u, 0u, 131072u, 262144u, 655360u, 917504u, 0u, 0u, 0u, 65536u, 65536u, 393216u, 524288u, 0u });
constant spvUnsafeArray<uint, 14> _208 = spvUnsafeArray<uint, 14>({ 5u, 5u, 4u, 4u, 3u, 2u, 5u, 5u, 5u, 5u, 5u, 4u, 4u, 0u });
constant spvUnsafeArray<uint, 14> _216 = spvUnsafeArray<uint, 14>({ 0u, 0u, 0u, 0u, 0u, 0u, 24u, 24u, 28u, 0u, 0u, 0u, 0u, 0u });
constant spvUnsafeArray<uint, 14> _227 = spvUnsafeArray<uint, 14>({ 4194300u, 4194300u, 4194302u, 4194302u, 4194303u, 4194303u, 4194303u, 4194303u, 4194303u, 4194300u, 4194300u, 4194302u, 4194302u, 0u });
constant spvUnsafeArray<uint, 14> _238 = spvUnsafeArray<uint, 14>({ 1u, 2u, 3u, 3u, 4u, 5u, 4u, 5u, 5u, 1u, 2u, 3u, 3u, 0u });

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
uint swzAt(thread const uint& index, device SwizzleBuffer& _102)
{
    uint word = _102.swz[index >> 1u];
    uint _114;
    if ((index & 1u) != 0u)
    {
        _114 = word >> 16u;
    }
    else
    {
        _114 = word & 65535u;
    }
    return _114;
}

static inline __attribute__((always_inline))
uint2 locate(thread const uint& f, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, device SwizzleBuffer& _102)
{
    uint sx = _130[f];
    uint sy = _137[f];
    uint pagesPerRow = (bw * 64u) >> sx;
    uint page = ((base >> 5u) + ((y >> sy) * pagesPerRow)) + (x >> sx);
    uint entry = (((base & 31u) << (sx + sy)) + ((y & ((1u << sy) - 1u)) << sx)) + (x & ((1u << sx) - 1u));
    uint param = _196[f] + entry;
    uint pixel = (page << (sx + sy)) + swzAt(param, _102);
    uint bits = (pixel << _208[f]) + _216[f];
    return uint2((bits >> 3u) & _227[f], bits & 7u);
}

static inline __attribute__((always_inline))
uint unpackAt(thread const uint& word, thread const uint& f, thread const uint2& loc)
{
    switch (_238[f])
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
uint loadAt(thread const uint& f, thread const uint2& loc, device VramBuffer& _290)
{
    uint param = _290.vram[min((loc.x >> 2u), 1048575u)];
    uint param_1 = f;
    uint2 param_2 = loc;
    return unpackAt(param, param_1, param_2);
}

static inline __attribute__((always_inline))
uint readPixelEpoch(thread const uint& psm, thread const uint& base, thread const uint& bw, thread const uint& x, thread const uint& y, thread const uint& epoch, thread const uint& finalEpoch, device SwizzleBuffer& _102, device VramBuffer& _290)
{
    uint param = psm;
    uint f = fmtOf(param);
    if (_238[f] == 0u)
    {
        return 0u;
    }
    uint param_1 = f;
    uint param_2 = base;
    uint param_3 = bw;
    uint param_4 = x;
    uint param_5 = y;
    uint2 loc = locate(param_1, param_2, param_3, param_4, param_5, _102);
    uint param_6 = f;
    uint2 param_7 = loc;
    return loadAt(param_6, param_7, _290);
}

static inline __attribute__((always_inline))
uint clutHalf(thread const uint& op, thread const uint& hw, device SwizzleBuffer& _102, device VramBuffer& _290, device ClutOpBuffer& _345, device ClutParams& _477)
{
    uint p = op * 24u;
    bool fourBit = _345.clutOps[p + 1u] != 0u;
    uint cbp = _345.clutOps[p + 2u];
    uint mode = _345.clutOps[p + 3u];
    uint cbw = _345.clutOps[p + 4u];
    uint cou = _345.clutOps[p + 5u];
    uint cov = _345.clutOps[p + 6u];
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
        uint _428;
        if (loadCsm1Suffix)
        {
            _428 = destination;
        }
        else
        {
            _428 = (destination - destinationBase) & 255u;
        }
        entry = _428;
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
    uint param_5 = _345.clutOps[p + 7u];
    uint param_6 = ((device uint*)&_477.uClutA)[1u];
    uint raw = readPixelEpoch(param, param_1, param_2, param_3, param_4, param_5, param_6, _102, _290);
    return (raw >> shift) & 65535u;
}

kernel void gsClutLoad(device VramBuffer& _290 [[buffer(0)]], device SwizzleBuffer& _102 [[buffer(1)]], device ClutBuffer& _558 [[buffer(2)]], device ClutOpBuffer& _345 [[buffer(8)]], device ClutParams& _477 [[buffer(10)]], uint3 gl_WorkGroupID [[threadgroup_position_in_grid]], uint3 gl_LocalInvocationID [[thread_position_in_threadgroup]])
{
    uint op = gl_WorkGroupID.x;
    uint lid = gl_LocalInvocationID.x;
    uint p = op * 24u;
    uint target = _345.clutOps[p];
    uint word = 0u;
    uint _552;
    for (uint part = 0u; part < 2u; part++)
    {
        uint hw = (lid * 2u) + part;
        uint block = hw >> 4u;
        uint writer = (_345.clutOps[(p + 8u) + (block >> 1u)] >> ((block & 1u) * 16u)) & 65535u;
        if (writer == 65535u)
        {
            _552 = (_558.clut[(((device uint*)&_477.uClutA)[0u] * 256u) + lid] >> (part * 16u)) & 65535u;
        }
        else
        {
            uint param = writer;
            uint param_1 = hw;
            _552 = clutHalf(param, param_1, _102, _290, _345, _477);
        }
        uint value = _552;
        word |= (value << (part * 16u));
    }
    _558.clut[(target * 256u) + lid] = word;
}

