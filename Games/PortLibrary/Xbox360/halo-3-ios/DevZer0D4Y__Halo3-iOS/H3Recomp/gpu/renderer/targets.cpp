// EDRAM render targets. Xenos renders into 10 MB of embedded memory (EDRAM)
// addressed by a tile base; the same EDRAM can be viewed in different
// formats and sample counts. Here each (base, format) pair gets its own host
// texture in sample space, and switching formats at one base carries the
// contents over (EDRAM aliasing).

#include "gpu/renderer/internal.h"

#include <algorithm>
#include <cstdio>
#include <map>
#include <unordered_set>

namespace h3::gpu::renderer::internal
{
    namespace
    {
        // EDRAM base used for the dummy target bound in unused color slots.
        constexpr uint32_t kScratchBase = kEdramBaseMask;

        std::unordered_map<uint64_t, RenderTarget> g_renderTargets;  // (base, format, depth) -> texture

        // EDRAM aliasing: the same EDRAM base can be drawn to or resolved
        // from in another format (Halo draws its final image as
        // 2_10_10_10_FLOAT and resolves it as 2_10_10_10). Each format has
        // its own host texture, so on a switch the contents move over to the
        // texture now in use. The console reinterprets the bits; this
        // converts values instead, which is close but not exact.
        std::unordered_map<uint32_t, RenderTarget*> g_colorAtBase;  // EDRAM base -> target last used there

        // Carrying the whole target over on every switch was most of the GPU
        // time at a render scale: Halo switches formats ~50 times a frame at
        // two bases (8_8_8_8 <-> 8_8_8_8_GAMMA and others), and each switch
        // converted all 2560x1280 sample-space texels (x9 at 3x: 2 Gpx a
        // frame). So each base keeps a log of the rectangles written to it,
        // numbered in order, and each target remembers the write number it
        // was last in sync at (RenderTarget::syncedWrite). On a switch, the
        // new target gets just the bounding box of what was written since
        // it was in sync, from the current target, which always holds
        // everything.
        struct BaseWrites
        {
            uint64_t next = 1;  // number of the next write
            std::vector<std::pair<uint64_t, SDL_Rect>> rects;  // (write number, rectangle), oldest first
        };
        std::unordered_map<uint32_t, BaseWrites> g_baseWrites;
        // Writes kept per base before the oldest are merged into one
        // (conservative: the merged rectangle covers them all).
        constexpr size_t kMaxBaseWrites = 256;

        // Union of two rectangles (an empty one is ignored).
        SDL_Rect Union(const SDL_Rect& a, const SDL_Rect& b)
        {
            if (a.w <= 0 || a.h <= 0)
                return b;
            if (b.w <= 0 || b.h <= 0)
                return a;
            int x0 = std::min(a.x, b.x), y0 = std::min(a.y, b.y);
            int x1 = std::max(a.x + a.w, b.x + b.w), y1 = std::max(a.y + a.h, b.y + b.h);
            return SDL_Rect{ x0, y0, x1 - x0, y1 - y0 };
        }

        // The rectangle a target at a base is missing: everything written
        // there after its last sync (the whole target if it never synced).
        // Per base: the extent used in the current and the previous window
        // of kExtentWindow swaps (what was used then still counts for a
        // while; the menu's 4x surfaces don't widen the campaign's for good).
        constexpr uint32_t kExtentWindow = 8;
        struct BaseExtent
        {
            uint32_t window = 0;
            int32_t current[2] = {}, previous[2] = {};
        };
        std::unordered_map<uint32_t, BaseExtent> g_baseExtents;
        BaseExtent& CurrentExtent(uint32_t base)
        {
            BaseExtent& extent = g_baseExtents[base];
            uint32_t window = g_swaps / kExtentWindow;
            if (extent.window != window)
            {
                bool adjacent = window == extent.window + 1;
                extent.previous[0] = adjacent ? extent.current[0] : 0, extent.previous[1] = adjacent ? extent.current[1] : 0;
                extent.current[0] = extent.current[1] = 0;
                extent.window = window;
            }
            return extent;
        }

        SDL_Rect StaleRect(uint32_t base, const RenderTarget& target)
        {
            SDL_Rect full{ 0, 0, int(TargetWidth()), int(TargetHeight()) };
            if (!target.synced)
                return ClipToBaseExtent(base, full);
            SDL_Rect stale{};
            for (const auto& [write, rect] : g_baseWrites[base].rects)
                if (write > target.syncedWrite)
                    stale = Union(stale, rect);
            return ClipToBaseExtent(base, stale);
        }

        // Host format for a ColorRenderTargetFormat.
        SDL_GPUTextureFormat ColorTargetFormat(uint32_t xenosFormat)
        {
            switch (xenosFormat)
            {
            case kColorFormat8888:
                return SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;
            case kColorFormat8888Gamma:
                if (GammaEncoded())
                    return SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM;  // encoded, as the console stores it
                // Linear values at 8 bits lost the darks (posterized shadows;
                // Halo's lighting relies on this target for them). The
                // console stores them gamma encoded; resolves encode.
                return SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
            case 2:   // k_2_10_10_10
            case 10:  // k_2_10_10_10_AS_10_10_10_10
                return SDL_GPU_TEXTUREFORMAT_R10G10B10A2_UNORM;
            case 4:   // k_16_16 (fixed point, -32..32)
            case 6:   // k_16_16_FLOAT
                return SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT;
            case 14:  // k_32_FLOAT
                return SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
            case 15:  // k_32_32_FLOAT
                return SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT;
            default:  // 16_16_16_16, the float variants, 2_10_10_10_FLOAT
                return SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT;
            }
        }

        // A full-scale rectangle in a target's own texels (H3_PIXEL_MSAA:
        // half-scale targets hold half as many; partly covered texels count).
        SDL_Rect InTargetTexels(const SDL_Rect& full, bool half)
        {
            if (!half || full.w <= 0 || full.h <= 0)
                return full;
            int x0 = full.x / 2, y0 = full.y / 2, x1 = (full.x + full.w + 1) / 2, y1 = (full.y + full.h + 1) / 2;
            return SDL_Rect{ x0, y0, x1 - x0, y1 - y0 };
        }

        // Scratch textures for carry-overs that change scale, per host format.
        std::unordered_map<uint32_t, SDL_GPUTexture*> g_scaleTemps;
        SDL_GPUTexture* ScaleTemp(SDL_GPUTextureFormat format)
        {
            SDL_GPUTexture*& texture = g_scaleTemps[uint32_t(format)];
            if (!texture)
            {
                SDL_GPUTextureCreateInfo info{};
                info.type = SDL_GPU_TEXTURETYPE_2D;
                info.format = format;
                info.usage = SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER;
                info.width = TargetWidth();
                info.height = TargetHeight();
                info.layer_count_or_depth = 1;
                info.num_levels = 1;
                texture = SDL_CreateGPUTexture(g_device, &info);
            }
            return texture;
        }

        void CarryOverSameScale(const RenderTarget& from, const RenderTarget& to, const SDL_Rect& rect);

        // Moves what `from` holds in a rectangle (full-scale units) into
        // `to`: an EDRAM format switch, or (H3_PIXEL_MSAA) a scale switch.
        void CarryOver(const RenderTarget& from, const RenderTarget& to, const SDL_Rect& full)
        {
            static const bool expNoCarry = EnvFlag("H3_EXP_NOCARRY");  // TEMP experiment (wrong output)
            if (expNoCarry)
                return;
            if (from.half == to.half)
            {
                CarryOverSameScale(from, to, InTargetTexels(full, from.half));
                return;
            }
            GpuTimedScope timed{ "carry over" };  // H3_GPU_TIMING
            SDL_Rect source = InTargetTexels(full, from.half), destination = InTargetTexels(full, to.half);
            // Formats first (at the source's scale, into a scratch texture of
            // the destination's format), then the scale.
            SDL_GPUTexture* staged = from.texture;
            if (from.format != to.format || from.xenosFormat != to.xenosFormat)
            {
                SDL_GPUTexture* temp = ScaleTemp(to.format);
                if (!temp)
                    return;
                RenderTarget scratch = to;
                scratch.texture = temp;
                scratch.half = from.half;
                CarryOverSameScale(from, scratch, source);
                staged = temp;
            }
            SDL_GPUBlitInfo blit{};
            blit.source = { staged, 0, 0, uint32_t(source.x), uint32_t(source.y), uint32_t(source.w), uint32_t(source.h) };
            blit.destination = { to.texture, 0, 0, uint32_t(destination.x), uint32_t(destination.y), uint32_t(destination.w),
                uint32_t(destination.h) };
            blit.load_op = SDL_GPU_LOADOP_LOAD;
            // Down: average each 2x2 block (bilinear at exactly half); up:
            // repeat each texel.
            blit.filter = to.half ? SDL_GPU_FILTER_LINEAR : SDL_GPU_FILTER_NEAREST;
            CountPass(PassKind::Blit, uint64_t(destination.w) * uint64_t(destination.h));
            if (PassLabels())
                SetNextPassLabel("blit carry");
            SetNextRenderPassArea(blit.destination.x + blit.destination.w, blit.destination.y + blit.destination.h);
            SDL_BlitGPUTexture(Commands(), &blit);
        }

        // Format switch at one scale; rect in the targets' texels.
        void CarryOverSameScale(const RenderTarget& from, const RenderTarget& to, const SDL_Rect& rect)
        {
            GpuTimedScope timed{ "carry over" };  // H3_GPU_TIMING
            // 8_8_8_8_GAMMA keeps linear values on the host (as 16-bit
            // floats), other 8-bit formats the stored (encoded) ones.
            bool fromGamma = from.xenosFormat == kColorFormat8888Gamma, toGamma = to.xenosFormat == kColorFormat8888Gamma;
            SDL_GPUTextureFormat encodedFormat = fromGamma ? to.format : from.format;
            auto convert = [&](CopyMode mode) {
                ConvertCopy(from.texture, to.texture, to.format, TargetWidth(), TargetHeight(), rect.x, rect.y, rect.x, rect.y,
                    uint32_t(rect.w), uint32_t(rect.h), mode);
            };
            if (Is7e3(from.xenosFormat) && !IsFloatHostFormat(to.format))
                convert(CopyMode::FloatTo7e3);
            else if (fromGamma != toGamma && !IsFloatHostFormat(encodedFormat))
                convert(fromGamma ? CopyMode::LinearToGamma : CopyMode::GammaToLinear);
            else
            {
                SDL_GPUBlitInfo blit{};
                uint32_t x = uint32_t(rect.x), y = uint32_t(rect.y), w = uint32_t(rect.w), h = uint32_t(rect.h);
                blit.source = { from.texture, 0, 0, x, y, w, h };
                blit.destination = { to.texture, 0, 0, x, y, w, h };
                // Only part of the target is replaced: keep the rest.
                blit.load_op = SDL_GPU_LOADOP_LOAD;
                blit.filter = SDL_GPU_FILTER_NEAREST;
                CountPass(PassKind::Blit, uint64_t(w) * h);
                if (PassLabels())
                    SetNextPassLabel("blit carry");
                SetNextRenderPassArea(blit.destination.x + blit.destination.w, blit.destination.y + blit.destination.h);
                SDL_BlitGPUTexture(Commands(), &blit);
            }
        }
    }

    RenderTarget* GetRenderTarget(uint32_t base, uint32_t xenosFormat, bool depth, bool half)
    {
        // TEMP H3_LOG_MSAA_ALIAS=1: each use of an EDRAM base (color or
        // depth) in another MSAA mode than its previous use, counted per
        // (base, depth, format, from, to) and logged every 300 swaps.
        static const bool logAlias = EnvFlag("H3_LOG_MSAA_ALIAS");
        if (logAlias && base != kScratchBase)
        {
            static std::unordered_map<uint32_t, uint32_t> lastMsaa;  // (base << 1 | depth) -> mode
            static std::map<uint64_t, uint32_t> counts;
            static uint32_t loggedAt = 0;
            uint32_t msaa = SurfaceMsaa();
            uint32_t slot = base;  // color and depth views of one EDRAM base alike
            uint32_t z = (ReadRegister(kRegRbDepthControl) >> 1) & 3;  // test, write
            auto found = lastMsaa.find(slot);
            if (found != lastMsaa.end() && found->second != msaa)
                counts[(uint64_t(base) << 20) | (uint64_t(depth) << 18) | (uint64_t(z) << 16) | (uint64_t(xenosFormat) << 4) | (found->second << 2) | msaa]++;
            lastMsaa[slot] = msaa;
            if (g_swaps - loggedAt >= 300)
            {
                fprintf(stderr, "[msaa alias] frames %u-%u:", loggedAt, g_swaps);
                for (const auto& [k, n] : counts)
                    fprintf(stderr, " %s%03X fmt%u z%u %ux->%ux %.1f/f", (k >> 18) & 1 ? "d" : "c", uint32_t(k >> 20), uint32_t(k >> 4) & 0xFFF, uint32_t(k >> 16) & 3,
                        1u << ((k >> 2) & 3), 1u << (k & 3), double(n) / (g_swaps - loggedAt));
                fprintf(stderr, "\n");
                counts.clear();
                loggedAt = g_swaps;
            }
        }
        // (Gamma-encoded 8_8_8_8_GAMMA shares 8_8_8_8's texture.)
        if (!depth && xenosFormat == kColorFormat8888Gamma && GammaEncoded())
            xenosFormat = kColorFormat8888;
        uint64_t key = (uint64_t(base) << 9) | (uint64_t(xenosFormat) << 2) | (half ? 2 : 0) | (depth ? 1 : 0);
        auto it = g_renderTargets.find(key);
        if (it != g_renderTargets.end())
            return &it->second;

        RenderTarget target;
        target.format = depth ? g_depthFormat : ColorTargetFormat(xenosFormat);
        target.xenosFormat = xenosFormat;
        target.half = half;
        SDL_GPUTextureCreateInfo info{};
        info.type = SDL_GPU_TEXTURETYPE_2D;
        info.format = target.format;
        info.usage = depth ? (SDL_GPU_TEXTUREUSAGE_DEPTH_STENCIL_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER)
                           : (SDL_GPU_TEXTUREUSAGE_COLOR_TARGET | SDL_GPU_TEXTUREUSAGE_SAMPLER);
        info.width = TargetWidth();
        info.height = TargetHeight();
        info.layer_count_or_depth = 1;
        info.num_levels = 1;
        info.sample_count = SDL_GPU_SAMPLECOUNT_1;
        target.texture = SDL_CreateGPUTexture(g_device, &info);
        if (!target.texture)
        {
            LogOnce(std::string("render target creation failed: ") + SDL_GetError());
            return nullptr;
        }
        return &g_renderTargets.emplace(key, target).first->second;
    }

    RenderTarget* GetColorTarget(uint32_t base, uint32_t xenosFormat, bool half)
    {
        RenderTarget* target = GetRenderTarget(base, xenosFormat, false, half);
        if (!target)
            return nullptr;
        RenderTarget*& current = g_colorAtBase[base];
        BaseWrites& writes = g_baseWrites[base];
        if (current && current != target)
        {
            // H3_FULL_CARRYOVER=1: copy whole targets on a switch (the old
            // behaviour), to compare.
            static const bool fullCarry = EnvFlag("H3_FULL_CARRYOVER");
            SDL_Rect stale = fullCarry ? SDL_Rect{ 0, 0, int(TargetWidth()), int(TargetHeight()) } : StaleRect(base, *target);
            // (Write rectangles are in full-scale units: CarryOver scales.)
            static const bool logCarry = EnvFlag("H3_LOG_CARRYOVER");
            if (logCarry)
                fprintf(stderr, "[carry] frame %u base %03X %u%s -> %u%s: %dx%d at %d,%d\n", g_swaps, base, current->xenosFormat,
                    current->half ? "h" : "", xenosFormat, half ? "h" : "", stale.w, stale.h, stale.x, stale.y);
            if (stale.w > 0 && stale.h > 0)
            {
                Flush();
                CarryOver(*current, *target, stale);
            }
            // The outgoing target holds everything up to now too.
            current->synced = true;
            current->syncedWrite = writes.next - 1;
        }
        target->synced = true;
        target->syncedWrite = writes.next - 1;
        current = target;
        return target;
    }

    void NoteBaseExtent(uint32_t base, int32_t right, int32_t bottom)
    {
        BaseExtent& extent = CurrentExtent(base);
        extent.current[0] = std::max(extent.current[0], right), extent.current[1] = std::max(extent.current[1], bottom);
    }

    SDL_Rect ClipToBaseExtent(uint32_t base, const SDL_Rect& rect)
    {
        static const bool off = EnvFlag("H3_NO_BASE_EXTENT");
        if (off || rect.w <= 0 || rect.h <= 0 || !g_baseExtents.count(base))
            return rect;
        const BaseExtent& extent = CurrentExtent(base);
        int32_t right = std::max(extent.current[0], extent.previous[0]), bottom = std::max(extent.current[1], extent.previous[1]);
        if (right <= 0 || bottom <= 0)
            return rect;  // nothing used lately: leave it be
        int32_t x1 = std::min(rect.x + rect.w, right), y1 = std::min(rect.y + rect.h, bottom);
        if (x1 <= rect.x || y1 <= rect.y)
            return SDL_Rect{};
        return SDL_Rect{ rect.x, rect.y, x1 - rect.x, y1 - rect.y };
    }

    void RecordColorWrite(uint32_t base, const SDL_Rect& texels, bool clear)
    {
        if (texels.w <= 0 || texels.h <= 0)
            return;
        // In full-scale units (texels of the target now current there).
        SDL_Rect rect = texels;
        if (RenderTarget* current = ColorTargetAt(base); current && current->half)
            rect = SDL_Rect{ texels.x * 2, texels.y * 2, texels.w * 2, texels.h * 2 };
        if (!clear)
            NoteBaseExtent(base, rect.x + rect.w, rect.y + rect.h);
        BaseWrites& writes = g_baseWrites[base];
        writes.rects.push_back({ writes.next++, rect });
        if (writes.rects.size() > kMaxBaseWrites)
        {
            // Merge the older half into one write numbered as the newest of
            // them: anything that needed one of them gets all of them.
            size_t half = writes.rects.size() / 2;
            SDL_Rect merged{};
            for (size_t i = 0; i < half; i++)
                merged = Union(merged, writes.rects[i].second);
            uint64_t number = writes.rects[half - 1].first;
            writes.rects.erase(writes.rects.begin(), writes.rects.begin() + half);
            writes.rects.insert(writes.rects.begin(), { number, merged });
        }
    }

    namespace
    {
        // H3_PIXEL_MSAA (internal.h): half-scale base -> last frame a 4x
        // draw used it.
        std::unordered_map<uint32_t, uint32_t> g_halfScaleBases;
    }

    bool BaseHalfScale(uint32_t base)
    {
        return PixelMsaa() && g_halfScaleBases.count(base) != 0;
    }

    void MarkBaseHalfScale(uint32_t base)
    {
        if (!PixelMsaa() || base == kScratchBase)
            return;
        auto [it, added] = g_halfScaleBases.insert({ base, g_swaps });
        it->second = g_swaps;
        if (added)
            fprintf(stderr, "[render] EDRAM base %03X: 4x surfaces, one texel per pixel (frame %u)\n", base, g_swaps);
    }

    void ExpireHalfScaleBases()
    {
        std::erase_if(g_halfScaleBases, [](const auto& item) {
            if (g_swaps - item.second <= kHalfScaleHoldFrames)
                return false;
            fprintf(stderr, "[render] EDRAM base %03X: no 4x draws, full scale again (frame %u)\n", item.first, g_swaps);
            return true;
        });
    }

    RenderTarget* ColorTargetAt(uint32_t base)
    {
        auto it = g_colorAtBase.find(base);
        return it != g_colorAtBase.end() ? it->second : nullptr;
    }

    VideoMemoryUse RenderTargetMemory()
    {
        VideoMemoryUse use;
        for (const auto& [key, target] : g_renderTargets)
        {
            use.count++;
            use.bytes += HostTextureBytes(target.format, TargetWidth(), TargetHeight());
        }
        return use;
    }

    bool IsFloatHostFormat(SDL_GPUTextureFormat format)
    {
        return format == SDL_GPU_TEXTUREFORMAT_R16G16B16A16_FLOAT || format == SDL_GPU_TEXTUREFORMAT_R16G16_FLOAT ||
            format == SDL_GPU_TEXTUREFORMAT_R32_FLOAT || format == SDL_GPU_TEXTUREFORMAT_R32G32_FLOAT ||
            format == SDL_GPU_TEXTUREFORMAT_R11G11B10_UFLOAT;
    }

    TargetSet CurrentTargets(const Shader& ps, uint32_t colorMask, uint32_t depthControl, uint32_t edramMode)
    {
        TargetSet targets;
        if (edramMode == kEdramModeColorDepth)
        {
            for (uint32_t i = 0; i < 4; i++)
            {
                // Skip targets that are masked off or that the shader doesn't write.
                if (!((colorMask >> (4 * i)) & 0xF) || !(ps.info.colorTargetMask & (1u << i)))
                    continue;
                uint32_t info = ReadRegister(kRegColorInfo[i]);
                RenderTarget* target = GetColorTarget(EdramBase(info), ColorFormat(info), g_drawHalf);
                if (!target)
                    continue;
                targets.color[i] = target->texture;
                targets.colorFormat[i] = target->format;
                targets.colorCount = i + 1;
            }
            // Gaps below the highest target: bind something of the right
            // kind (writes are masked off).
            for (uint32_t i = 0; i < targets.colorCount; i++)
            {
                if (!targets.color[i])
                {
                    RenderTarget* scratch = GetRenderTarget(kScratchBase, kColorFormat8888, false, false);
                    targets.color[i] = scratch->texture;
                    targets.colorFormat[i] = scratch->format;
                }
            }
        }
        if (depthControl & (kDepthControlStencilEnable | kDepthControlZEnable | kDepthControlZWriteEnable))
        {
            uint32_t info = ReadRegister(kRegRbDepthInfo);
            if (RenderTarget* target = GetRenderTarget(EdramBase(info), DepthIsFloat(info), true, BaseHalfScale(EdramBase(info))))
                targets.depth = target->texture;
        }
        return targets;
    }
}
