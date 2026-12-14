#pragma once

#include "runtime/gs/gs_types.h"
#include "runtime/gs/gs_swizzle.h"
#include <algorithm>
#include <bitset>
#include <cstring>

namespace GSGpuPacking
{
    constexpr uint32_t kPrimWords = 40u;
    constexpr uint32_t kStateWords = 32u;
    constexpr uint32_t kTileSize = 16u;
    constexpr uint32_t kTileGrid = 128u;
    constexpr uint32_t kClutSlots = 1024u;
    constexpr uint32_t kPages = 512u;
    constexpr uint32_t kShadowPages = 512u;
    constexpr uint32_t kMaxEpochs = 256u;
    constexpr uint32_t kMaxPresentationWidth = 2048u;
    constexpr uint32_t kMaxPresentationHeight = 2048u;

    enum PrimType : uint32_t
    {
        PrimPoint = 0u,
        PrimSprite = 1u,
        PrimTriangle = 2u,
    };

    enum StateWord : uint32_t
    {
        SFbp = 0u,
        SFbw,
        SFpsm,
        SFbmsk,
        SZbp,
        SZpsm,
        SZmask,
        SScissorX,
        SScissorY,
        STbp0,
        STbw,
        STpsm,
        STexMode,
        SCsa,
        STexSize,
        SClampLo,
        SClampHi,
        SAlpha,
        SAlphaFix,
        STest,
        SFba,
        SFlags,
        STexa,
        SFogCol,
        SClut,
        SEpoch,
    };

    constexpr uint32_t FIip = 1u;
    constexpr uint32_t FTme = 2u;
    constexpr uint32_t FFge = 4u;
    constexpr uint32_t FAbe = 8u;
    constexpr uint32_t FFst = 16u;
    constexpr uint32_t FPabe = 32u;
    constexpr uint32_t FLinear = 64u;
    constexpr uint32_t FWrap = 128u;

    inline uint32_t fbits(float value)
    {
        uint32_t bits;
        std::memcpy(&bits, &value, sizeof(bits));
        return bits;
    }

    inline uint32_t packColor(const GSVertex &v)
    {
        return static_cast<uint32_t>(v.r) | (static_cast<uint32_t>(v.g) << 8u) | (static_cast<uint32_t>(v.b) << 16u) |
               (static_cast<uint32_t>(v.a) << 24u);
    }

    inline void markPages(std::bitset<kPages> &pages, uint32_t psm, uint32_t base, uint32_t bw, int x0, int y0, int x1, int y1)
    {
        const GSSwizzle::Format &format = GSSwizzle::GetFormat(psm);
        if (format.kind == GSSwizzle::Kind::Invalid || x1 < x0 || y1 < y0)
            return;
        const uint32_t pagesPerRow = (bw * 64u) >> format.pageShiftX;
        const uint32_t basePage = base >> 5u;
        const bool spill = (base & 31u) != 0u;
        const uint32_t px0 = static_cast<uint32_t>(std::max(x0, 0)) >> format.pageShiftX;
        const uint32_t px1 = static_cast<uint32_t>(std::max(x1, 0)) >> format.pageShiftX;
        const uint32_t py0 = static_cast<uint32_t>(std::max(y0, 0)) >> format.pageShiftY;
        const uint32_t py1 = static_cast<uint32_t>(std::max(y1, 0)) >> format.pageShiftY;
        if ((py1 - py0 + 1u) * (px1 - px0 + 1u) >= kPages)
        {
            pages.set();
            return;
        }
        for (uint32_t py = py0; py <= py1; ++py)
            for (uint32_t px = px0; px <= px1; ++px)
            {
                const uint32_t page = basePage + py * pagesPerRow + px;
                pages.set(page % kPages);
                if (spill)
                    pages.set((page + 1u) % kPages);
            }
    }
}
