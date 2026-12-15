// Concurrent compute dispatches on Metal.
//
// SDL_GPU's Metal backend opens compute passes with -computeCommandEncoder,
// whose dispatches run one after another. Memory export batches are ~90
// tiny dispatches a frame (GPU particles: ~15 particles each), each a few
// hundred microseconds of latency on an otherwise idle GPU, so serial
// execution made them a third of a campaign frame. Every dispatch of one
// SDL compute pass here is independent by construction (memexport.cpp
// batches only dispatches that don't depend on each other, and a scatter
// that writes what another in its pass writes starts a new pass), so the
// encoder may run them concurrently. Passes stay ordered: Metal tracks
// hazards between encoders as before.
//
// SDL doesn't expose the dispatch type, so this replaces the method on the
// device's command buffer class, found by making one.

#include "gpu/renderer/internal.h"

#import <Metal/Metal.h>
#import <objc/runtime.h>

#include <algorithm>
#include <cstdio>
#include <array>
#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace
{
    // H3_LABEL_PASSES=1 (profiling): the next encoder made on this thread
    // gets this label (SetNextPassLabel), for Instruments' Metal traces.
    thread_local char t_label[128] = {};
    void ApplyLabel(id encoder)
    {
        if (t_label[0] && encoder)
        {
            [(id<MTLCommandEncoder>)encoder setLabel:[NSString stringWithUTF8String:t_label]];
            t_label[0] = 0;
        }
    }

    id ConcurrentComputeEncoder(id self, SEL)
    {
        // (No labels on compute encoders: Metal then asserts while
        // coalescing them, "A command encoder is already encoding".)
        t_label[0] = 0;
        return [(id<MTLCommandBuffer>)self computeCommandEncoderWithDispatchType:MTLDispatchTypeConcurrent];
    }

    // Render pass areas (SetNextRenderPassArea): Metal loads and stores the
    // whole attachment unless the pass descriptor's renderTargetWidth /
    // renderTargetHeight say less, and render targets here cover the
    // 2560x1280 sample space while the campaign's surfaces are 1152x640:
    // most of every pass's tile loads and stores were for texels no draw
    // touches (campaign 37.9 -> ~42 fps on an M1 with smaller targets).
    // SDL_GPU has no render area, so the encoder creation is wrapped: the
    // area set just before SDL_BeginGPURenderPass (same thread) goes into the
    // descriptor, and scissors are clamped to it (SDL starts each pass with
    // a whole-texture scissor; Metal wants scissors inside the area).
    thread_local uint32_t t_nextArea[2] = {};    // for the next encoder made on this thread
    thread_local uint32_t t_currentArea[2] = {};  // of the encoder this thread is filling (0: whole)
    IMP g_originalRenderEncoder = nullptr;
    IMP g_originalCommit = nullptr;
    thread_local std::string t_commitLabel;
    std::mutex g_cbTimesLock;
    struct CbInterval
    {
        double start, end;
        std::string label;
    };
    std::vector<CbInterval> g_cbIntervals;
    uint32_t g_cbTimesFrom = 0;

    // Splits the GPU timeline among the command buffers running at each
    // moment (they overlap: summing their spans counts time several times),
    // so the labels' shares add up to the GPU's busy time.
    void ReportCbTimes(uint32_t swaps)
    {
        struct Event { double time; int delta; size_t index; };
        std::vector<Event> events;
        for (size_t i = 0; i < g_cbIntervals.size(); i++)
            if (g_cbIntervals[i].end > g_cbIntervals[i].start)
                events.push_back({ g_cbIntervals[i].start, 1, i }), events.push_back({ g_cbIntervals[i].end, -1, i });
        std::sort(events.begin(), events.end(), [](const Event& a, const Event& b) { return a.time < b.time; });
        std::map<std::string, double> share;
        std::vector<size_t> active;
        double last = 0, busy = 0;
        for (const Event& e : events)
        {
            if (!active.empty())
            {
                double slice = (e.time - last) / double(active.size());
                for (size_t i : active)
                    share[g_cbIntervals[i].label] += slice;
                busy += e.time - last;
            }
            last = e.time;
            if (e.delta > 0)
                active.push_back(e.index);
            else
                active.erase(std::find(active.begin(), active.end(), e.index));
        }
        double frames = swaps - g_cbTimesFrom;
        std::vector<std::pair<double, std::string>> rows;
        for (const auto& [name, value] : share)
            rows.push_back({ value, name });
        std::sort(rows.rbegin(), rows.rend());
        fprintf(stderr, "[cb timing] frames %u-%u: GPU busy %.2f ms/frame (timed buffers);", g_cbTimesFrom, swaps, busy * 1000 / frames);
        for (size_t i = 0; i < rows.size() && i < 28; i++)
            fprintf(stderr, " [%s %.2f]", rows[i].second.c_str(), rows[i].first * 1000 / frames);
        fprintf(stderr, "\n");
        g_cbIntervals.clear();
        g_cbTimesFrom = swaps;
    }

    // H3_GPU_STAGE_TIMING=1 (profiling): each render pass records GPU
    // timestamps at the start and end of its vertex and fragment stages
    // (Metal counter sampling at stage boundaries) into a shared sample
    // buffer; command buffer completion handlers read them, and vertex and
    // fragment time are summed per pass label (draw passes by their place
    // in the frame) and logged every 300 swaps.
    bool g_stageTiming = false;
    id<MTLCounterSampleBuffer> g_samples = nil;
    constexpr uint32_t kSampleCount = 4096;  // 4 per pass (32 KB: Metal's limit)
    std::atomic<uint32_t> g_nextSample{ 0 };
    struct PassSamples
    {
        std::string label;
        uint32_t first;
    };
    thread_local std::vector<PassSamples> t_passSamples;  // since the last commit on this thread
    std::mutex g_stageLock;
    std::map<std::string, std::array<double, 3>> g_stageTimes;  // label -> vertex ns, fragment ns, passes
    uint32_t g_stageFrom = 0;

    void ReportStageTimes(uint32_t swaps)
    {
        double frames = swaps - g_stageFrom, vertex = 0, fragment = 0;
        std::vector<std::pair<double, std::string>> rows;
        for (const auto& [label, t] : g_stageTimes)
            rows.push_back({ t[0] + t[1], label }), vertex += t[0], fragment += t[1];
        std::sort(rows.rbegin(), rows.rend());
        fprintf(stderr, "[stage timing] frames %u-%u: vertex %.2f ms/frame, fragment %.2f ms/frame (summed per pass; passes overlap);", g_stageFrom, swaps,
            vertex / 1e6 / frames, fragment / 1e6 / frames);
        for (size_t i = 0; i < rows.size() && i < 30; i++)
        {
            const auto& t = g_stageTimes[rows[i].second];
            fprintf(stderr, " [%s v%.2f f%.2f x%.1f]", rows[i].second.c_str(), t[0] / 1e6 / frames, t[1] / 1e6 / frames, t[2] / frames);
        }
        fprintf(stderr, "\n");
        g_stageTimes.clear();
        g_stageFrom = swaps;
    }

    void TimedCommit(id self, SEL selector)
    {
        if (g_stageTiming && !t_passSamples.empty())
        {
            std::vector<PassSamples> passes = std::move(t_passSamples);
            t_passSamples.clear();
            [(id<MTLCommandBuffer>)self addCompletedHandler:^(id<MTLCommandBuffer>) {
                std::lock_guard<std::mutex> lock(g_stageLock);
                for (const PassSamples& pass : passes)
                {
                    NSData* data = [g_samples resolveCounterRange:NSMakeRange(pass.first, 4)];
                    if (!data || data.length < 4 * sizeof(MTLCounterResultTimestamp))
                        continue;
                    const MTLCounterResultTimestamp* t = static_cast<const MTLCounterResultTimestamp*>(data.bytes);
                    auto& total = g_stageTimes[pass.label];
                    if (t[0].timestamp != MTLCounterErrorValue && t[1].timestamp != MTLCounterErrorValue && t[1].timestamp > t[0].timestamp)
                        total[0] += double(t[1].timestamp - t[0].timestamp);
                    if (t[2].timestamp != MTLCounterErrorValue && t[3].timestamp != MTLCounterErrorValue && t[3].timestamp > t[2].timestamp)
                        total[1] += double(t[3].timestamp - t[2].timestamp);
                    total[2] += 1;
                }
                uint32_t swaps = h3::gpu::renderer::internal::g_swaps;
                if (swaps - g_stageFrom >= 300)
                    ReportStageTimes(swaps);
            }];
        }
        if (!t_commitLabel.empty())
        {
            std::string label = std::move(t_commitLabel);
            t_commitLabel.clear();
            [(id<MTLCommandBuffer>)self addCompletedHandler:^(id<MTLCommandBuffer> buffer) {
                std::lock_guard<std::mutex> lock(g_cbTimesLock);
                g_cbIntervals.push_back({ buffer.GPUStartTime, buffer.GPUEndTime, label });
                uint32_t swaps = h3::gpu::renderer::internal::g_swaps;
                if (swaps - g_cbTimesFrom >= 300)
                    ReportCbTimes(swaps);
            }];
        }
        ((void (*)(id, SEL))g_originalCommit)(self, selector);
    }
    IMP g_originalSetScissor = nullptr;

    id RenderEncoderWithArea(id self, SEL selector, MTLRenderPassDescriptor* descriptor)
    {
        t_currentArea[0] = t_currentArea[1] = 0;
        if (descriptor && t_nextArea[0] && t_nextArea[1])
        {
            id<MTLTexture> attachment = descriptor.colorAttachments[0].texture;
            if (!attachment)
                attachment = descriptor.depthAttachment.texture;
            if (attachment)
            {
                NSUInteger w = std::min<NSUInteger>(t_nextArea[0], attachment.width);
                NSUInteger h = std::min<NSUInteger>(t_nextArea[1], attachment.height);
                descriptor.renderTargetWidth = w;
                descriptor.renderTargetHeight = h;
                t_currentArea[0] = uint32_t(w), t_currentArea[1] = uint32_t(h);
            }
        }
        t_nextArea[0] = t_nextArea[1] = 0;
        // TEMP H3_LOG_RENDER_AREA=1: passes and texels per 2000 passes, with
        // and without an area, and the attachment sizes of those without.
        static const bool logArea = h3::EnvFlag("H3_LOG_RENDER_AREA");
        if (logArea && descriptor)
        {
            static uint64_t passes[2], texels[2];
            static std::map<std::pair<NSUInteger, NSUInteger>, uint32_t> fullSizes, bigAreas;
            id<MTLTexture> attachment = descriptor.colorAttachments[0].texture ?: descriptor.depthAttachment.texture;
            bool limited = t_currentArea[0] != 0;
            NSUInteger w = limited ? t_currentArea[0] : attachment.width, h = limited ? t_currentArea[1] : attachment.height;
            passes[limited]++, texels[limited] += uint64_t(w) * h;
            if (!limited)
                fullSizes[{ attachment.width, attachment.height }]++;
            else if (w * h > 1280 * 800)
                bigAreas[{ w, h }]++;
            if (passes[0] + passes[1] >= 2000)
            {
                fprintf(stderr, "[area] limited %llu passes %.1f Mtexels, whole %llu passes %.1f Mtexels; whole sizes:",
                    (unsigned long long)passes[1], texels[1] / 1e6, (unsigned long long)passes[0], texels[0] / 1e6);
                for (const auto& [size, n] : fullSizes)
                    fprintf(stderr, " %lux%lu x%u", (unsigned long)size.first, (unsigned long)size.second, n);
                fprintf(stderr, "; big areas:");
                for (const auto& [size, n] : bigAreas)
                    fprintf(stderr, " %lux%lu x%u", (unsigned long)size.first, (unsigned long)size.second, n);
                fprintf(stderr, "\n");
                passes[0] = passes[1] = texels[0] = texels[1] = 0;
                fullSizes.clear(), bigAreas.clear();
            }
        }
        if (g_stageTiming && descriptor)
        {
            uint32_t first = (g_nextSample.fetch_add(4) % kSampleCount) & ~3u;
            MTLRenderPassSampleBufferAttachmentDescriptor* attachment = descriptor.sampleBufferAttachments[0];
            attachment.sampleBuffer = g_samples;
            attachment.startOfVertexSampleIndex = first;
            attachment.endOfVertexSampleIndex = first + 1;
            attachment.startOfFragmentSampleIndex = first + 2;
            attachment.endOfFragmentSampleIndex = first + 3;
            std::string label = t_label[0] ? std::string(t_label) : std::string("(unlabelled)");
            size_t cut = label.find(" |");  // draw passes: aggregated by place in the frame
            if (cut != std::string::npos)
                label.resize(cut);
            t_passSamples.push_back({ label, first });
        }
        id encoder = ((id(*)(id, SEL, MTLRenderPassDescriptor*))g_originalRenderEncoder)(self, selector, descriptor);
        ApplyLabel(encoder);
        return encoder;
    }

    void ClampedScissor(id self, SEL selector, MTLScissorRect rect)
    {
        if (t_currentArea[0])
        {
            NSUInteger w = t_currentArea[0], h = t_currentArea[1];
            rect.x = std::min(rect.x, w - 1), rect.y = std::min(rect.y, h - 1);
            rect.width = std::max<NSUInteger>(std::min(rect.width, w - rect.x), 1);
            rect.height = std::max<NSUInteger>(std::min(rect.height, h - rect.y), 1);
        }
        ((void (*)(id, SEL, MTLScissorRect))g_originalSetScissor)(self, selector, rect);
    }
}

namespace h3::gpu::renderer::internal
{
    bool UnstoredAttachmentsKeepContents()
    {
        static const bool keep = [] {
            @autoreleasepool
            {
                id<MTLDevice> device = MTLCreateSystemDefaultDevice();
                bool apple7 = [device supportsFamily:MTLGPUFamilyApple7];
                bool apple8 = [device supportsFamily:MTLGPUFamilyApple8];
                fprintf(stderr, "[render] unstored attachments %s (%s)\n", apple7 && !apple8 ? "skipped" : "always stored",
                    device.name.UTF8String);
                return apple7 && !apple8;
            }
        }();
        return keep;
    }

    bool EnableConcurrentCompute()
    {
        @autoreleasepool
        {
            id<MTLDevice> device = MTLCreateSystemDefaultDevice();
            id<MTLCommandQueue> queue = [device newCommandQueue];
            id<MTLCommandBuffer> commands = [queue commandBuffer];
            if (!commands)
                return false;
            // SDL makes its command buffers the same way ([queue commandBuffer]).
            Class type = [commands class];
            SEL selector = @selector(computeCommandEncoder);
            Method method = class_getInstanceMethod(type, selector);
            if (!method || ![commands respondsToSelector:@selector(computeCommandEncoderWithDispatchType:)])
                return false;
            class_replaceMethod(type, selector, (IMP)ConcurrentComputeEncoder, method_getTypeEncoding(method));
            fprintf(stderr, "[render] concurrent compute dispatches (%s)\n", class_getName(type));

            // H3_GPU_CB_TIMING: time labelled command buffers.
            g_stageTiming = h3::EnvFlag("H3_GPU_STAGE_TIMING") && [device supportsCounterSampling:MTLCounterSamplingPointAtStageBoundary];
            if (g_stageTiming)
            {
                MTLCounterSampleBufferDescriptor* info = [MTLCounterSampleBufferDescriptor new];
                for (id<MTLCounterSet> set in device.counterSets)
                    if ([set.name isEqualToString:MTLCommonCounterSetTimestamp])
                        info.counterSet = set;
                info.storageMode = MTLStorageModeShared;
                info.sampleCount = kSampleCount;
                NSError* error = nil;
                g_samples = info.counterSet ? [device newCounterSampleBufferWithDescriptor:info error:&error] : nil;
                g_stageTiming = g_samples != nil;
                fprintf(stderr, "[render] stage timing %s\n", g_stageTiming ? "on" : "unavailable");
            }
            if (h3::EnvFlag("H3_GPU_CB_TIMING") || g_stageTiming)
            {
                Method commit = class_getInstanceMethod(type, @selector(commit));
                g_originalCommit = method_getImplementation(commit);
                class_replaceMethod(type, @selector(commit), (IMP)TimedCommit, method_getTypeEncoding(commit));
                fprintf(stderr, "[render] command buffer timing on\n");
            }

            // Render pass areas (H3_FULL_RENDER_AREA=1: off): the command
            // buffer's encoder creation and the encoder's scissor.
            if (!EnvFlag("H3_FULL_RENDER_AREA"))
            {
                SEL renderSelector = @selector(renderCommandEncoderWithDescriptor:);
                Method render = class_getInstanceMethod(type, renderSelector);
                MTLTextureDescriptor* textureInfo = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                                         width:4 height:4 mipmapped:NO];
                textureInfo.usage = MTLTextureUsageRenderTarget;
                textureInfo.storageMode = MTLStorageModePrivate;
                id<MTLTexture> texture = [device newTextureWithDescriptor:textureInfo];
                MTLRenderPassDescriptor* pass = [MTLRenderPassDescriptor renderPassDescriptor];
                pass.colorAttachments[0].texture = texture;
                pass.colorAttachments[0].loadAction = MTLLoadActionDontCare;
                pass.colorAttachments[0].storeAction = MTLStoreActionDontCare;
                id<MTLRenderCommandEncoder> encoder = render && texture ? [commands renderCommandEncoderWithDescriptor:pass] : nil;
                Class encoderType = encoder ? [encoder class] : nil;
                [encoder endEncoding];
                Method scissor = encoderType ? class_getInstanceMethod(encoderType, @selector(setScissorRect:)) : nullptr;
                if (render && scissor)
                {
                    g_originalRenderEncoder = method_getImplementation(render);
                    g_originalSetScissor = method_getImplementation(scissor);
                    class_replaceMethod(type, renderSelector, (IMP)RenderEncoderWithArea, method_getTypeEncoding(render));
                    class_replaceMethod(encoderType, @selector(setScissorRect:), (IMP)ClampedScissor, method_getTypeEncoding(scissor));
                    fprintf(stderr, "[render] render pass areas (%s)\n", class_getName(encoderType));
                }
            }
            return true;
        }
    }
}

namespace h3::gpu::renderer::internal
{
    void SetNextRenderPassArea(uint32_t width, uint32_t height)
    {
        t_nextArea[0] = width, t_nextArea[1] = height;
    }
}

namespace h3::gpu::renderer::internal
{
    bool PassLabels()
    {
        static const bool on = h3::EnvFlag("H3_LABEL_PASSES") || h3::EnvFlag("H3_GPU_STAGE_TIMING");
        return on;
    }

    void SetNextPassLabel(const char* label)
    {
        snprintf(t_label, sizeof(t_label), "%s", label);
    }
}

namespace h3::gpu::renderer::internal
{
    void SetNextCommitLabel(const char* label)
    {
        t_commitLabel = label;
    }
}
