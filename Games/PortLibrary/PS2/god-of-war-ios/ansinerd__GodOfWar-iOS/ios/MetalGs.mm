#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

#include "gs/gpu/gs_gpu_packing.h"
#include "gs/gs_cpu_backend_internal.h"
#include "gs/gs_sprite_rules.h"
#include "gs/gs_triangle_rules.h"
#include "ios_host.h"
#include "runtime/gs/gs_sw_backend.h"
using GSCpuBackend = GSSwBackend;
#include "runtime/gs/ps2_gs_memory.h"
#include <algorithm>
#include <atomic>
#include <bitset>
#include <chrono>
#include <climits>
#include <cstring>

namespace {
using namespace GSGpuPacking;
using namespace GSCpuInternal;
using Pages = std::bitset<kPages>;

struct HiresScaleArgs {
  uint32_t scale;
  uint32_t debug;
};

struct VramLayoutParams {
  uint32_t wordOffset;
  uint32_t wordCount;
  uint32_t srcPlanes;
  uint32_t dstPlanes;
};

struct ClearParams {
  uint32_t frame[4];
  uint32_t rect[4];
};

struct CopyParams {
  uint32_t arg[4];
  uint32_t size[4];
};

struct UploadParams {
  uint32_t args[4];
};

struct ClutParams {
  uint32_t clutA[4];
  uint32_t clutB[4];
};

struct PresentParams {
  uint32_t out[4];
  uint32_t mode[4];
  uint32_t c1[12];
  uint32_t c2[12];
};

struct HwRasterParams {
  uint32_t vpOriginX;
  uint32_t vpOriginY;
  uint32_t vpWidth;
  uint32_t vpHeight;
  uint32_t scale;
  uint32_t hasHiresReads;
  uint32_t pad0;
  uint32_t pad1;
};

struct ClutOp {
  std::array<uint16_t, 32> writers{};
  uint32_t source = 0;
  uint32_t target = 0;
  uint32_t psm = 0;
  uint32_t cbp = 0;
  uint32_t packed = 0;
  uint32_t cbw = 0;
  uint32_t cou = 0;
  uint32_t cov = 0;
  uint32_t epoch = 0;
};

struct CrtcCircuit {
  bool enabled = false;
  uint32_t fbp = 0;
  uint32_t fbw = 1;
  uint8_t psm = 0;
  uint32_t dbx = 0;
  uint32_t dby = 0;
  int32_t dx = 0;
  int32_t dy = 0;
  int32_t dw = 0;
  int32_t dh = 0;
  int32_t hdiv = 1;
  int32_t vdiv = 1;
};

CrtcCircuit decodeCircuit(bool enabled, uint64_t dispfb, uint64_t display,
                          bool halfHeightBuffer) {
  CrtcCircuit c{};
  c.fbp = static_cast<uint32_t>(dispfb & 0x1FFu);
  c.fbw =
      std::max<uint32_t>(1u, static_cast<uint32_t>((dispfb >> 9) & 0x3Fu));
  c.psm = static_cast<uint8_t>((dispfb >> 15) & 0x1Fu);
  c.dbx = static_cast<uint32_t>((dispfb >> 32) & 0x7FFu);
  c.dby = static_cast<uint32_t>((dispfb >> 43) & 0x7FFu);
  c.dx = static_cast<int32_t>(display & 0xFFFu);
  c.dy = static_cast<int32_t>((display >> 12) & 0x7FFu);
  c.hdiv = static_cast<int32_t>((display >> 23) & 0xFu) + 1;
  c.vdiv = (static_cast<int32_t>((display >> 27) & 0x3u) + 1) *
           (halfHeightBuffer ? 2 : 1);
  c.dw = static_cast<int32_t>((display >> 32) & 0xFFFu) + 1;
  c.dh = static_cast<int32_t>((display >> 44) & 0x7FFu) + 1;
  c.enabled = enabled && display != 0u && c.dw >= c.hdiv && c.dh >= c.vdiv;
  return c;
}

uint32_t uploadBitsPerPixel(uint8_t dpsm) {
  switch (dpsm) {
  case GS_PSM_CT32:
  case GS_PSM_Z32:
    return 32u;
  case GS_PSM_CT24:
  case GS_PSM_Z24:
    return 24u;
  case GS_PSM_CT16:
  case GS_PSM_CT16S:
  case GS_PSM_Z16:
  case GS_PSM_Z16S:
    return 16u;
  case GS_PSM_T8:
  case GS_PSM_T8H:
    return 8u;
  case GS_PSM_T4:
  case GS_PSM_T4HL:
  case GS_PSM_T4HH:
    return 4u;
  default:
    return 0u;
  }
}

void packLocalToHostPixels(const uint32_t *pixels, uint32_t total,
                            uint32_t bpp, std::vector<uint8_t> &out) {
  out.reserve(out.size() + (static_cast<size_t>(total) * bpp + 7u) / 8u);
  for (uint32_t pixel = 0u; pixel < total; ++pixel) {
    const uint32_t value = pixels[pixel];
    switch (bpp) {
    case 32:
      out.push_back(static_cast<uint8_t>(value));
      out.push_back(static_cast<uint8_t>(value >> 8u));
      out.push_back(static_cast<uint8_t>(value >> 16u));
      out.push_back(static_cast<uint8_t>(value >> 24u));
      break;
    case 24:
      out.push_back(static_cast<uint8_t>(value));
      out.push_back(static_cast<uint8_t>(value >> 8u));
      out.push_back(static_cast<uint8_t>(value >> 16u));
      break;
    case 16:
      out.push_back(static_cast<uint8_t>(value));
      out.push_back(static_cast<uint8_t>(value >> 8u));
      break;
    case 8:
      out.push_back(static_cast<uint8_t>(value));
      break;
    case 4:
      if ((pixel & 1u) == 0u) {
        const uint32_t next = pixel + 1u < total ? pixels[pixel + 1u] : 0u;
        out.push_back(
            static_cast<uint8_t>((value & 0x0Fu) | ((next & 0x0Fu) << 4u)));
      }
      break;
    default:
      break;
    }
  }
}

// The GS worker serializes calls. GPU VRAM/swizzle/CLUT buffers reside in
// MTLResourceStorageModePrivate for full Apple GPU bandwidth & compression.
class MetalGs final : public GSCpuBackend {
  static constexpr unsigned kMaxScale = 3;
  static constexpr size_t kPlaneBytes = GSSwizzle::kMemorySize;
  static constexpr unsigned kClutSlots = 128;
  static constexpr unsigned kStagingSlots = 3;
  static constexpr unsigned kPresentSlots = 4;
  static constexpr size_t kStagingInitBytes = 8u * 1024u * 1024u;

  struct StagingSlot {
    id<MTLBuffer> buffer = nil;
    size_t capacity = 0;
    size_t used = 0;
    id<MTLCommandBuffer> cmd = nil;
  };

  struct PresentSlot {
    id<MTLBuffer> buffer = nil;
    id<MTLTexture> texture = nil;
    size_t capacity = 0;
    uint32_t texWidth = 0;
    uint32_t texHeight = 0;
    id<MTLCommandBuffer> cmd = nil;
  };

  struct DownloadSlot {
    id<MTLBuffer> buffer = nil;
    size_t capacity = 0;
    id<MTLCommandBuffer> cmd = nil;
    uint32_t total = 0;
    uint32_t bpp = 0;
    std::function<void(std::vector<uint8_t> &&)> done;
  };

  id<MTLDevice> device;
  id<MTLCommandQueue> queue;
  id<MTLSharedEvent> sharedEvent = nil;
  uint64_t presentEventSeq = 0;
  id<MTLComputePipelineState> pipeline, filteredPipeline;
  id<MTLComputePipelineState> uploadPipeline, clutLoadPipeline, clearPipeline,
      copyReadPipeline, presentPipeline;
  id<MTLComputePipelineState> hiresPipeline, hiresFilteredPipeline;
  id<MTLComputePipelineState> uploadHiresPipeline, clutLoadHiresPipeline,
      clearHiresPipeline, copyReadHiresPipeline, copyWriteHiresPipeline,
      presentHiresPipeline, presentHiresTexturePipeline;
  id<MTLComputePipelineState> hostToInterleavedPipeline,
      interleavedToHostPipeline, convertLayoutPipeline;
  id<MTLRenderPipelineState> hwRenderPipeline;
  id<MTLBuffer> memory, textureCopy, swizzle, clutBuffer, copyBuffer,
      hostVramMirror;
  size_t copyBufferSize = 0;
  std::array<StagingSlot, kStagingSlots> arenas{};
  unsigned arenaIndex = 0;
  std::array<PresentSlot, kPresentSlots> presentSlots{};
  id<MTLBuffer> presentReadbackBuffer = nil;
  size_t presentReadbackCapacity = 0;
  unsigned presentIndex = 0;
  std::array<DownloadSlot, 4> downloadSlots{};

  id<MTLCommandBuffer> commands, last;
  unsigned dispatches = 0;
  std::vector<uint32_t> prims, states, touched, headers, indices;
  uint32_t hwBatchX0 = 2048u, hwBatchY0 = 2048u, hwBatchX1 = 0u, hwBatchY1 = 0u;
  std::vector<uint32_t> clutOpWords;
  std::array<std::vector<uint32_t>, kTileGrid * kTileGrid> bins;
  std::array<uint32_t, kStateWords> lastState{};
  uint32_t primCount = 0, stateCount = 0, clutSlot = 0;
  bool cpuModeSynced = false;

  bool ensureCpuMode() {
    if (!ps2_ios_software_present()) {
      if (cpuModeSynced) {
        blitHostToPrivate(0, kPlaneBytes, scale > 1);
        cpuModeSynced = false;
      }
      return false;
    }
    if (!cpuModeSynced) {
      drain();
      syncPrivateToHost(0, kPlaneBytes);
      cpuModeSynced = true;
    }
    return true;
  }

  std::array<uint32_t, 2> clutCbp{};
  std::array<uint32_t, 6> clutKey{};
  bool clutKeyValid = false;
  Pages clutSourcePages, batchClutPages;
  std::vector<ClutOp> clutOps;
  std::array<uint16_t, 32> clutWriters{};

  bool gpuUploadActive = false;
  GSTransferCommand gpuUploadCmd{};
  uint32_t gpuUploadTotal = 0;
  uint32_t gpuUploadCopied = 0;

  unsigned scale = 1;
  unsigned maxScaleSupported = 1;
  unsigned traceHiresSteps = 0;
  bool hiresReady = false;
  bool hwRasterReady = false;
  bool forceHiresAf2Test = false;
  std::atomic<bool> gpuCommandError{false};
  static constexpr unsigned epoch = 0;
  bool hwEnabled = false;
  static constexpr bool fastTriangleSetup = true;
  static constexpr bool useDepthOffsets() { return true; }
  Pages reads, writes, outstandingWrites, outstandingReads, uploadPages;
  Pages hiresPages;
  std::array<uint64_t, 3> textureKey{};
  Pages texturePages;
  bool textureKeyValid = false;
  uint64_t target = 0;
  bool gpuTransferActive = false;
  GSTransferSnapshot gpuTransferSnapshot{};
  unsigned draws = 0, batches = 0, waits = 0;
  unsigned presentedFrames = 0;
  uint64_t feedbackBytes = 0;
  double waitMs = 0;
  std::chrono::steady_clock::time_point reportTime =
      std::chrono::steady_clock::now();

  bool inDrain = false;
  bool inEncode = false;

  void waitCmd(__strong id<MTLCommandBuffer> &cb) {
    if (!cb)
      return;
    auto start = std::chrono::steady_clock::now();
    [cb waitUntilCompleted];
    waitMs += std::chrono::duration<double, std::milli>(
                  std::chrono::steady_clock::now() - start)
                  .count();
    cb = nil;
    ++waits;
  }

  void commit() {
    if (!commands)
      return;
    std::atomic<bool> *errFlag = &gpuCommandError;
    [commands addCompletedHandler:^(id<MTLCommandBuffer> cb) {
      if (cb.error) {
        if (!ps2_ios_is_active()) {
          return;
        }
        if ([cb.error.domain isEqualToString:MTLCommandBufferErrorDomain] &&
            (cb.error.code == MTLCommandBufferErrorNotPermitted ||
             cb.error.code == 6)) {
          return;
        }
        NSString *desc = cb.error.localizedDescription;
        if (desc && ([desc containsString:@"BackgroundExecutionNotPermitted"] ||
                     [desc containsString:@"from background"])) {
          return;
        }
        errFlag->store(true, std::memory_order_relaxed);
        ps2_ios_perf_log("[metal-gs] command failed: %s\n",
                         desc ? desc.UTF8String : "unknown");
      }
    }];
    id<MTLCommandBuffer> committed = commands;
    arenas[arenaIndex].cmd = committed;
    [committed commit];
    last = committed;
    commands = nil;
    dispatches = 0;
  }

  bool advanceArena(size_t minCapacity) {
    unsigned next = (arenaIndex + 1u) % kStagingSlots;
    if (commands && arenas[next].cmd == commands)
      commit();
    StagingSlot &slot = arenas[next];
    if (slot.cmd) {
      id<MTLCommandBuffer> awaited = slot.cmd;
      waitCmd(slot.cmd);
      if (last == awaited)
        last = nil;
      for (auto &p : presentSlots)
        if (p.cmd == awaited)
          p.cmd = nil;
    }
    const size_t wanted = std::max(minCapacity, kStagingInitBytes);
    if (!slot.buffer || slot.capacity < wanted) {
      const size_t allocSize =
          slot.capacity ? std::max(wanted, slot.capacity * 2u) : wanted;
      id<MTLBuffer> nextBuf =
          [device newBufferWithLength:allocSize
                              options:MTLResourceStorageModeShared];
      if (!nextBuf) {
        ps2_ios_perf_log("[metal-gs] staging arena alloc failed (%zu bytes)\n",
                         allocSize);
        return false;
      }
      slot.buffer = nextBuf;
      slot.capacity = allocSize;
    }
    slot.used = 0;
    arenaIndex = next;
    return true;
  }

  bool ensureStagingSpace(size_t bytes) {
    if (bytes == 0)
      return true;
    const size_t aligned = (bytes + 255u) & ~size_t(255u);
    StagingSlot &cur = arenas[arenaIndex];
    if (cur.buffer && cur.used + aligned <= cur.capacity)
      return true;
    if (commands)
      commit();
    return advanceArena(aligned);
  }

  bool stageAlloc(size_t size, __strong id<MTLBuffer> &outBuf, size_t &outOffset,
                  void **outPtr) {
    if (size == 0)
      return false;
    const size_t aligned = (size + 255u) & ~size_t(255u);
    if (!ensureStagingSpace(aligned))
      return false;
    StagingSlot &active = arenas[arenaIndex];
    outBuf = active.buffer;
    outOffset = active.used;
    *outPtr = static_cast<uint8_t *>(active.buffer.contents) + active.used;
    active.used += aligned;
    return true;
  }

  bool bind(id<MTLComputeCommandEncoder> enc, unsigned index, const void *src,
            size_t size) {
    if (size == 0)
      return false;
    if (size <= 4096) {
      [enc setBytes:src length:size atIndex:index];
      return true;
    }
    id<MTLBuffer> buf = nil;
    size_t offset = 0;
    void *dst = nullptr;
    if (!stageAlloc(size, buf, offset, &dst))
      return false;
    std::memcpy(dst, src, size);
    [enc setBuffer:buf offset:offset atIndex:index];
    return true;
  }

  bool ensureCopyBuffer(size_t needed) {
    if (copyBuffer && copyBufferSize >= needed)
      return true;
    const size_t allocSize = std::max<size_t>(needed, 4u * 1024u * 1024u);
    id<MTLBuffer> next = [device newBufferWithLength:allocSize
                                             options:MTLResourceStorageModePrivate];
    if (!next) {
      ps2_ios_perf_log("[metal-gs] copyBuffer alloc failed (%zu bytes)\n", allocSize);
      return false;
    }
    copyBuffer = next;
    copyBufferSize = allocSize;
    return true;
  }

  bool ensurePresentSlot(PresentSlot &slot, size_t needed, uint32_t w,
                         uint32_t h, bool directTexture) {
    if (directTexture) {
      slot.buffer = nil;
      slot.capacity = 0;
    } else if (!slot.buffer || slot.capacity < needed) {
      const size_t allocSize = std::max<size_t>(needed, 4u * 1024u * 1024u);
      id<MTLBuffer> next = [device newBufferWithLength:allocSize
                                               options:MTLResourceStorageModePrivate];
      if (!next) {
        ps2_ios_perf_log("[metal-gs] presentBuffer alloc failed (%zu bytes)\n", allocSize);
        return false;
      }
      slot.buffer = next;
      slot.capacity = allocSize;
    }
    if (!slot.texture || slot.texWidth != w || slot.texHeight != h) {
      MTLTextureDescriptor *td = [MTLTextureDescriptor
          texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                       width:w
                                      height:h
                                   mipmapped:NO];
      td.usage = MTLTextureUsageShaderRead | MTLTextureUsageShaderWrite |
                 MTLTextureUsageRenderTarget;
      td.storageMode = MTLStorageModePrivate;
      id<MTLTexture> tex = [device newTextureWithDescriptor:td];
      if (!tex) {
        ps2_ios_perf_log("[metal-gs] presentTexture alloc failed (%ux%u)\n", w, h);
        return false;
      }
      slot.texture = tex;
      slot.texWidth = w;
      slot.texHeight = h;
    }
    return true;
  }

  bool ensurePresentReadback(size_t needed) {
    if (presentReadbackBuffer && presentReadbackCapacity >= needed)
      return true;
    const size_t allocSize = std::max<size_t>(needed, 256u * 1024u);
    id<MTLBuffer> next = [device newBufferWithLength:allocSize
                                             options:MTLResourceStorageModeShared];
    if (!next)
      return false;
    presentReadbackBuffer = next;
    presentReadbackCapacity = allocSize;
    return true;
  }

  void pollDownloads() {
    for (DownloadSlot &slot : downloadSlots) {
      if (!slot.cmd)
        continue;
      const MTLCommandBufferStatus st = slot.cmd.status;
      if (st != MTLCommandBufferStatusCompleted &&
          st != MTLCommandBufferStatusError)
        continue;
      slot.cmd = nil;
      std::vector<uint8_t> bytes;
      if (slot.buffer && slot.total > 0)
        packLocalToHostPixels(static_cast<const uint32_t *>(slot.buffer.contents),
                              slot.total, slot.bpp, bytes);
      auto done = std::move(slot.done);
      slot.done = nullptr;
      if (done)
        done(std::move(bytes));
    }
  }

  void blitHostToPrivate(size_t offset, size_t size, bool replicateAllPlanes) {
    if (!memory || !hostVramMirror || size == 0)
      return;
    if (!commands)
      commands = [queue commandBuffer];
    if (!commands)
      return;
    if (scale == 1u) {
      id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
      [blit copyFromBuffer:hostVramMirror
               sourceOffset:offset
                   toBuffer:memory
          destinationOffset:offset
                       size:size];
      [blit endEncoding];
      ++dispatches;
      return;
    }
    if (!hostToInterleavedPipeline)
      return;
    const uint32_t wordOffset = static_cast<uint32_t>(offset >> 2u);
    const uint32_t wordCount = static_cast<uint32_t>((size + 3u) >> 2u);
    if (wordCount == 0)
      return;
    const unsigned planes = scale * scale;
    const VramLayoutParams lp{wordOffset, wordCount,
                              replicateAllPlanes ? planes : 1u, planes};
    id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
    [enc setComputePipelineState:hostToInterleavedPipeline];
    [enc setBuffer:hostVramMirror offset:0 atIndex:0];
    [enc setBuffer:memory offset:0 atIndex:1];
    [enc setBytes:&lp length:sizeof(lp) atIndex:8];
    [enc dispatchThreadgroups:MTLSizeMake((wordCount + 255u) / 256u, 1, 1)
        threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
    [enc endEncoding];
    ++dispatches;
  }

  void syncPrivateToHost(size_t offset, size_t size) {
    if (!memory || !hostVramMirror || size == 0) {
      drain();
      return;
    }
    encode();
    if (!commands)
      commands = [queue commandBuffer];
    if (commands) {
      if (scale == 1u) {
        id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
        [blit copyFromBuffer:memory
                 sourceOffset:offset
                     toBuffer:hostVramMirror
            destinationOffset:offset
                         size:size];
        [blit endEncoding];
      } else if (interleavedToHostPipeline) {
        const uint32_t wordOffset = static_cast<uint32_t>(offset >> 2u);
        const uint32_t wordCount = static_cast<uint32_t>((size + 3u) >> 2u);
        if (wordCount > 0) {
          const VramLayoutParams lp{wordOffset, wordCount, scale * scale, 1u};
          id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
          [enc setComputePipelineState:interleavedToHostPipeline];
          [enc setBuffer:memory offset:0 atIndex:0];
          [enc setBuffer:hostVramMirror offset:0 atIndex:1];
          [enc setBytes:&lp length:sizeof(lp) atIndex:8];
          [enc dispatchThreadgroups:MTLSizeMake((wordCount + 255u) / 256u, 1, 1)
              threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
          [enc endEncoding];
        }
      }
    }
    drain();
  }

  void dispatchClutOps() {
    id<MTLComputePipelineState> pipe =
        (scale > 1u && clutLoadHiresPipeline) ? clutLoadHiresPipeline : clutLoadPipeline;
    if (clutOps.empty() || !pipe || !clutBuffer)
      return;
    clutOpWords.assign(clutOps.size() * 24u, 0u);
    for (size_t i = 0; i < clutOps.size(); ++i) {
      const ClutOp &op = clutOps[i];
      uint32_t *w = clutOpWords.data() + i * 24u;
      w[0] = op.target;
      w[1] = isFourBitIndexedPsm(static_cast<uint8_t>(op.psm)) ? 1u : 0u;
      w[2] = op.cbp;
      w[3] = op.packed;
      w[4] = op.cbw;
      w[5] = op.cou;
      w[6] = op.cov;
      w[7] = op.epoch;
      for (uint32_t b = 0; b < 16u; ++b)
        w[8u + b] = static_cast<uint32_t>(op.writers[b * 2u]) |
                    (static_cast<uint32_t>(op.writers[b * 2u + 1u]) << 16u);
    }
    const size_t opBytes = clutOpWords.size() * 4u;
    if (opBytes > 4096u && !ensureStagingSpace(opBytes))
      return;
    if (!commands)
      commands = [queue commandBuffer];
    if (!commands)
      return;
    id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
    [enc setComputePipelineState:pipe];
    [enc setBuffer:memory offset:0 atIndex:0];
    [enc setBuffer:swizzle offset:0 atIndex:1];
    [enc setBuffer:clutBuffer offset:0 atIndex:2];
    const ClutParams cp{{clutOps.front().source, epoch, 0u, 0u}, {0u, 0u, 0u, 0u}};
    [enc setBytes:&cp length:sizeof(cp) atIndex:10];
    if (scale > 1u && clutLoadHiresPipeline) {
      const HiresScaleArgs scaleArgs{scale, 0u};
      [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
    }
    if (bind(enc, 8, clutOpWords.data(), opBytes)) {
      [enc dispatchThreadgroups:MTLSizeMake(clutOps.size(), 1, 1)
          threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
      ++dispatches;
    }
    [enc endEncoding];
    outstandingReads |= batchClutPages;
    batchClutPages.reset();
    clutOps.clear();
  }

  void packHiresWords(uint32_t out[kPages / 32u]) const {
    std::memset(out, 0, (kPages / 32u) * sizeof(uint32_t));
    for (size_t page = 0; page < kPages; ++page) {
      if (hiresPages.test(page))
        out[page >> 5u] |= 1u << (page & 31u);
    }
  }

  void encodeFeedbackBlit() {
    if (!commands || !memory || !textureCopy)
      return;
    id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
    const size_t pageStride = size_t(8192u) * size_t(scale) * size_t(scale);
    for (size_t p = 0; p < kPages;) {
      if (!reads[p]) {
        ++p;
        continue;
      }
      size_t begin = p++;
      while (p < kPages && reads[p])
        ++p;
      [blit copyFromBuffer:memory
               sourceOffset:begin * pageStride
                   toBuffer:textureCopy
          destinationOffset:begin * pageStride
                       size:(p - begin) * pageStride];
      feedbackBytes += (p - begin) * pageStride;
    }
    [blit endEncoding];
  }

  void encodeHw() {
    if ((!primCount && clutOps.empty()) || inEncode)
      return;
    inEncode = true;
    @autoreleasepool {
      dispatchClutOps();

      if (primCount) {
        const size_t primBytes = prims.size() * 4u;
        const size_t stateBytes = states.size() * 4u;
        const size_t neededStage = primBytes + stateBytes + 512u;
        const bool stageOk = ensureStagingSpace(neededStage);
        if (!commands && stageOk)
          commands = [queue commandBuffer];

        id<MTLBuffer> primBuf = nil, stateBuf = nil;
        size_t primOff = 0, stateOff = 0;
        void *primPtr = nullptr, *statePtr = nullptr;
        const bool allocOk =
            commands && stageOk && hwRenderPipeline &&
            stageAlloc(primBytes, primBuf, primOff, &primPtr) &&
            stageAlloc(stateBytes, stateBuf, stateOff, &statePtr);
        if (!allocOk) {
          ps2_ios_perf_log("[metal-gs] encodeHw staging/command alloc failed\n");
          prims.clear();
          states.clear();
          touched.clear();
          primCount = stateCount = 0;
          reads.reset();
          writes.reset();
          inEncode = false;
          return;
        }
        std::memcpy(primPtr, prims.data(), primBytes);
        std::memcpy(statePtr, states.data(), stateBytes);

        const bool feedback = (reads & writes).any();
        if (feedback)
          encodeFeedbackBlit();

        const bool validBox = hwBatchX0 <= hwBatchX1 && hwBatchY0 <= hwBatchY1;
        const uint32_t vpOriginX = validBox ? std::min(hwBatchX0, 2047u) : 0u;
        const uint32_t vpOriginY = validBox ? std::min(hwBatchY0, 2047u) : 0u;
        const uint32_t vpWidth =
            validBox ? std::clamp(std::min(hwBatchX1, 2047u) - vpOriginX + 1u,
                                  1u, 2048u - vpOriginX)
                     : 64u;
        const uint32_t vpHeight =
            validBox ? std::clamp(std::min(hwBatchY1, 2047u) - vpOriginY + 1u,
                                  1u, 2048u - vpOriginY)
                     : 64u;
        const uint32_t vpXEnd = vpOriginX + vpWidth;
        const uint32_t vpYEnd = vpOriginY + vpHeight;
        const uint32_t hasHiresReads = (reads & hiresPages).any() ? 1u : 0u;

        uint32_t hiresWords[kPages / 32u]{};
        packHiresWords(hiresWords);

        MTLRenderPassDescriptor *rpd =
            [MTLRenderPassDescriptor renderPassDescriptor];
        rpd.renderTargetWidth = vpWidth * scale;
        rpd.renderTargetHeight = vpHeight * scale;
        rpd.defaultRasterSampleCount = 1;

        id<MTLRenderCommandEncoder> renc =
            [commands renderCommandEncoderWithDescriptor:rpd];
        [renc setRenderPipelineState:hwRenderPipeline];
        [renc setCullMode:MTLCullModeNone];
        const MTLViewport vp{0.0, 0.0, double(vpWidth * scale),
                             double(vpHeight * scale), 0.0, 1.0};
        [renc setViewport:vp];
        const HwRasterParams rp{vpOriginX, vpOriginY, vpWidth, vpHeight,
                                scale,     hasHiresReads, 0u,  0u};
        [renc setVertexBuffer:primBuf offset:primOff atIndex:3];
        [renc setVertexBytes:&rp length:sizeof(rp) atIndex:8];
        [renc setFragmentBuffer:memory offset:0 atIndex:0];
        [renc setFragmentBuffer:swizzle offset:0 atIndex:1];
        [renc setFragmentBuffer:clutBuffer offset:0 atIndex:2];
        [renc setFragmentBuffer:primBuf offset:primOff atIndex:3];
        [renc setFragmentBuffer:stateBuf offset:stateOff atIndex:4];
        [renc setFragmentBuffer:(feedback ? textureCopy : memory)
                         offset:0
                        atIndex:5];
        [renc setFragmentBytes:&rp length:sizeof(rp) atIndex:8];
        [renc setFragmentBytes:hiresWords
                        length:sizeof(hiresWords)
                       atIndex:11];

        if (traceHiresSteps > 0) {
          --traceHiresSteps;
          ps2_ios_perf_log(
              "[metal-gs-hw] encodeHw %ux prims=%u vp=(%u,%u)+%ux%u feedback=%d hiresR=%u\n",
              scale, primCount, vpOriginX, vpOriginY, vpWidth, vpHeight,
              feedback ? 1 : 0, hasHiresReads);
        }

        uint32_t start = 0;
        while (start < primCount) {
          const uint32_t s0 = prims[start * kPrimWords] >> 8u;
          const uint32_t *st0 = states.data() + s0 * kStateWords;
          const uint32_t sx0 = st0[SScissorX];
          const uint32_t sy0 = st0[SScissorY];

          uint32_t end = start + 1u;
          while (end < primCount) {
            const uint32_t si = prims[end * kPrimWords] >> 8u;
            if (si != s0) {
              const uint32_t *sti = states.data() + si * kStateWords;
              if (sti[SScissorX] != sx0 || sti[SScissorY] != sy0)
                break;
            }
            ++end;
          }

          const uint32_t x0 = std::clamp(sx0 & 0xFFFFu, vpOriginX, vpXEnd);
          const uint32_t x1 = std::clamp((sx0 >> 16u) + 1u, vpOriginX, vpXEnd);
          const uint32_t y0 = std::clamp(sy0 & 0xFFFFu, vpOriginY, vpYEnd);
          const uint32_t y1 = std::clamp((sy0 >> 16u) + 1u, vpOriginY, vpYEnd);
          const NSUInteger sw = (x1 > x0) ? (x1 - x0) * scale : 0u;
          const NSUInteger sh = (y1 > y0) ? (y1 - y0) * scale : 0u;
          if (sw > 0 && sh > 0) {
            [renc setScissorRect:MTLScissorRect{(x0 - vpOriginX) * scale,
                                                (y0 - vpOriginY) * scale, sw, sh}];
            [renc drawPrimitives:MTLPrimitiveTypeTriangle
                     vertexStart:start * 6u
                     vertexCount:(end - start) * 6u];
          }
          start = end;
        }
        [renc endEncoding];

        outstandingWrites |= writes;
        outstandingReads |= reads;
        draws += primCount;
        ++batches;
        if (++dispatches >= 32u)
          commit();
      }
      prims.clear();
      states.clear();
      touched.clear();
      primCount = stateCount = 0;
      hwBatchX0 = hwBatchY0 = 2048u;
      hwBatchX1 = hwBatchY1 = 0u;
      reads.reset();
      writes.reset();
    }
    inEncode = false;
  }

  void encode() {
    if (hwEnabled) {
      encodeHw();
      return;
    }
    if ((!primCount && clutOps.empty()) || inEncode)
      return;
    inEncode = true;
    @autoreleasepool {
      dispatchClutOps();

      if (primCount) {
        headers.clear();
        indices.clear();
        for (uint32_t tile : touched) {
          auto &bin = bins[tile];
          headers.insert(headers.end(),
                         {tile % kTileGrid, tile / kTileGrid,
                          uint32_t(indices.size()), uint32_t(bin.size())});
          indices.insert(indices.end(), bin.begin(), bin.end());
          bin.clear();
        }
        const size_t neededStage =
            ((prims.size() * 4u > 4096u) ? prims.size() * 4u + 256u : 0u) +
            ((states.size() * 4u > 4096u) ? states.size() * 4u + 256u : 0u) +
            ((headers.size() * 4u > 4096u) ? headers.size() * 4u + 256u : 0u) +
            ((indices.size() * 4u > 4096u) ? indices.size() * 4u + 256u : 0u);
        const bool stageOk = ensureStagingSpace(neededStage);
        if (!commands && stageOk)
          commands = [queue commandBuffer];
        if (!commands || !stageOk) {
          ps2_ios_perf_log("[metal-gs] failed to allocate command buffer or staging in encode\n");
          prims.clear();
          states.clear();
          touched.clear();
          primCount = stateCount = 0;
          reads.reset();
          writes.reset();
          inEncode = false;
          return;
        }
        const bool feedback = (reads & writes).any();
        if (feedback)
          encodeFeedbackBlit();
        if (!touched.empty()) {
          id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
          const bool useAf2 =
              (scale == 1u && ps2_ios_anisotropy_enabled()) || forceHiresAf2Test;
          const bool useHires = (scale > 1 && hiresPipeline != nil);
          if (useHires) {
            [enc setComputePipelineState:(hiresFilteredPipeline && useAf2
                                              ? hiresFilteredPipeline
                                              : hiresPipeline)];
          } else {
            [enc setComputePipelineState:(filteredPipeline && useAf2
                                              ? filteredPipeline
                                              : pipeline)];
          }
          [enc setBuffer:memory offset:0 atIndex:0];
          [enc setBuffer:swizzle offset:0 atIndex:1];
          [enc setBuffer:clutBuffer offset:0 atIndex:2];
          bool boundOk =
              bind(enc, 3, prims.data(), prims.size() * 4) &&
              bind(enc, 4, states.data(), states.size() * 4) &&
              bind(enc, 5, headers.data(), headers.size() * 4) &&
              bind(enc, 6, indices.data(), indices.size() * 4);
          [enc setBuffer:(feedback ? textureCopy : memory) offset:0 atIndex:7];
          if (boundOk) {
            if (useHires) {
              if (traceHiresSteps > 0) {
                --traceHiresSteps;
                ps2_ios_perf_log(
                    "[metal-gs-2x] encode prims=%u tiles=%zu feedback=%d af2=%d hiresPages=%zu\n",
                    primCount, touched.size(), feedback ? 1 : 0, useAf2 ? 1 : 0,
                    hiresPages.count());
              }
              uint32_t hiresWords[kPages / 32u]{};
              for (size_t page = 0; page < kPages; ++page) {
                if (hiresPages.test(page))
                  hiresWords[page >> 5u] |= 1u << (page & 31u);
              }
              [enc setBytes:hiresWords length:sizeof(hiresWords) atIndex:11];
              const HiresScaleArgs scaleArgs{scale, 0u};
              [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
              [enc dispatchThreadgroups:MTLSizeMake(touched.size(), scale * scale, 1)
                  threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
            } else {
              [enc dispatchThreadgroups:MTLSizeMake(touched.size(), 1, 1)
                  threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
            }
            outstandingWrites |= writes;
            outstandingReads |= reads;
            ++batches;
            draws += primCount;
          }
          [enc endEncoding];
          ++dispatches;
        }
      }
      if (dispatches >= 32)
        commit();
    }
    prims.clear();
    states.clear();
    touched.clear();
    primCount = stateCount = 0;
    hwBatchX0 = hwBatchY0 = 2048u;
    hwBatchX1 = hwBatchY1 = 0u;
    reads.reset();
    writes.reset();
    inEncode = false;
  }

  void drain() {
    if (inDrain)
      return;
    inDrain = true;
    encode();
    commit();
    if (last)
      waitCmd(last);
    for (auto &a : arenas)
      a.cmd = nil;
    for (auto &p : presentSlots)
      p.cmd = nil;
    pollDownloads();
    outstandingWrites.reset();
    outstandingReads.reset();
    inDrain = false;
  }

  void applyScaleChange(unsigned nextScale) {
    nextScale = hiresReady ? std::clamp(nextScale, 1u, maxScaleSupported) : 1u;
    if (nextScale == scale)
      return;
    drain();
    if (memory && textureCopy && convertLayoutPipeline) {
      if (!commands)
        commands = [queue commandBuffer];
      if (commands) {
        const unsigned curPlanes = scale * scale;
        const unsigned nextPlanes = nextScale * nextScale;
        const size_t curBytes = size_t(curPlanes) * kPlaneBytes;
        id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
        [blit copyFromBuffer:memory
                 sourceOffset:0
                     toBuffer:textureCopy
            destinationOffset:0
                         size:curBytes];
        [blit endEncoding];
        const uint32_t wordCount = static_cast<uint32_t>(kPlaneBytes >> 2u);
        const VramLayoutParams lp{0u, wordCount, curPlanes, nextPlanes};
        id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
        [enc setComputePipelineState:convertLayoutPipeline];
        [enc setBuffer:textureCopy offset:0 atIndex:0];
        [enc setBuffer:memory offset:0 atIndex:1];
        [enc setBytes:&lp length:sizeof(lp) atIndex:8];
        [enc dispatchThreadgroups:MTLSizeMake((wordCount + 255u) / 256u, 1, 1)
            threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
        [enc endEncoding];
      }
    }
    hiresPages.reset();
    scale = nextScale;
    hwEnabled = (scale > 1u && hwRasterReady);
    traceHiresSteps = (scale > 1u) ? 12u : 0u;
    ps2_ios_perf_log(
        "[metal-gs] internal resolution set to %ux (%u planes, %zu MB, Metal %s)\n",
        scale, scale * scale,
        (size_t(scale) * scale * kPlaneBytes) / (1024u * 1024u),
        hwEnabled ? "ROG render pass" : "tile compute");
  }

  void lowerScaleLimit(const char *reason) {
    if (scale <= 1u)
      return;
    maxScaleSupported = scale - 1u;
    hiresReady = maxScaleSupported > 1u;
    ps2_ios_perf_log("[metal-gs] %s at %ux, limiting this run to %ux\n",
                     reason, scale, maxScaleSupported);
    ps2_ios_set_hires_max_scale(maxScaleSupported);
    applyScaleChange(maxScaleSupported);
  }

  void prepareTarget(const GSDrawState &state, int x0, int y0, int x1, int y1,
                     int texMinU = 0, int texMinV = 0, int texMaxU = -1,
                     int texMaxV = -1) {
    const auto &c = state.context;
    Pages r, w;
    unsigned width = std::max<unsigned>(1, c.frame.fbw);
    if (c.frame.fbmsk != 0xFFFFFFFFu)
      markPages(w, c.frame.psm, c.frame.fbp << 5, width, x0, y0, x1, y1);
    if (!c.zbuf.zmask)
      markPages(w, c.zbuf.psm, c.zbuf.zbp << 5, width, x0, y0, x1, y1);
    if (state.prim.tme) {
      const bool hasSpriteBounds = texMaxU >= 0 && texMaxV >= 0 &&
                                   texMinU <= texMaxU && texMinV <= texMaxV &&
                                   state.textureWidth > 0u &&
                                   state.textureHeight > 0u &&
                                   static_cast<int64_t>(texMaxU - texMinU) *
                                           static_cast<int64_t>(texMaxV - texMinV) <=
                                       16384;
      const uint32_t modeU = c.clamp & 3u;
      const uint32_t modeV = (c.clamp >> 2) & 3u;
      if (hasSpriteBounds && modeU <= 1u && modeV <= 1u) {
        const int maxTexU = static_cast<int>(state.textureWidth) - 1;
        const int maxTexV = static_cast<int>(state.textureHeight) - 1;
        const bool tightU =
            (modeU == 1u) || (texMinU >= 0 && texMaxU <= maxTexU);
        const bool tightV =
            (modeV == 1u) || (texMinV >= 0 && texMaxV <= maxTexV);
        const unsigned u0 =
            tightU ? static_cast<unsigned>(std::clamp(texMinU, 0, maxTexU)) : 0u;
        const unsigned u1 =
            tightU ? static_cast<unsigned>(std::clamp(texMaxU, 0, maxTexU))
                   : static_cast<unsigned>(maxTexU);
        const unsigned v0 =
            tightV ? static_cast<unsigned>(std::clamp(texMinV, 0, maxTexV)) : 0u;
        const unsigned v1 =
            tightV ? static_cast<unsigned>(std::clamp(texMaxV, 0, maxTexV))
                   : static_cast<unsigned>(maxTexV);
        markPages(r, c.tex0.psm, c.tex0.tbp0, c.tex0.tbw, u0, v0, u1, v1);
      } else {
        const std::array<uint64_t, 3> key = {
            c.clamp,
            uint64_t(c.tex0.tbp0) | uint64_t(c.tex0.tbw) << 32 |
                uint64_t(c.tex0.psm) << 40,
            uint64_t(state.textureWidth) | uint64_t(state.textureHeight) << 32};
        if (textureKeyValid && key == textureKey)
          r |= texturePages;
        else {
          const auto bounds = [](unsigned mode, unsigned low, unsigned high,
                                 unsigned extent) {
            if (mode == 2)
              return std::pair(low, std::max(low, high));
            if (mode == 3)
              return std::pair(high, low | high);
            return std::pair(0u, std::max(1u, extent) - 1u);
          };
          auto u = bounds(modeU, (c.clamp >> 4) & 1023,
                          (c.clamp >> 14) & 1023, state.textureWidth);
          auto v = bounds(modeV, (c.clamp >> 24) & 1023,
                          (c.clamp >> 34) & 1023, state.textureHeight);
          Pages tp;
          markPages(tp, c.tex0.psm, c.tex0.tbp0, c.tex0.tbw, u.first, v.first,
                    u.second, v.second);
          r |= tp;
          texturePages = tp;
          textureKey = key;
          textureKeyValid = true;
        }
      }
    }
    uint64_t key = uint64_t(c.frame.fbp) | uint64_t(c.frame.fbw) << 9 |
                   uint64_t(c.frame.psm) << 16 | uint64_t(c.zbuf.zbp) << 24 |
                   uint64_t(c.zbuf.psm) << 33;
    if (primCount && (target != key || (r & writes).any() ||
                      (w & reads).any() || (w & batchClutPages).any() ||
                      primCount >= 4096))
      encode();
    if (clutKeyValid && (w & clutSourcePages).any())
      clutKeyValid = false;
    target = key;
    const uint32_t bx0 = static_cast<uint32_t>(std::max(0, x0 - 1));
    const uint32_t by0 = static_cast<uint32_t>(std::max(0, y0 - 1));
    const uint32_t bx1 = static_cast<uint32_t>(std::min(2047, x1 + 1));
    const uint32_t by1 = static_cast<uint32_t>(std::min(2047, y1 + 1));
    if (bx0 < hwBatchX0) hwBatchX0 = bx0;
    if (by0 < hwBatchY0) hwBatchY0 = by0;
    if (bx1 > hwBatchX1) hwBatchX1 = bx1;
    if (by1 > hwBatchY1) hwBatchY1 = by1;
    reads |= r;
    writes |= w;
    if (scale > 1)
      hiresPages |= w;
  }
#include "gs/gpu/gs_gpu_primitives.inc"

  bool checkPipeline(uint8_t *original) {
    GSPrimitiveBatch draw{};
    draw.vertexCount = 3;
    draw.state.prim.type = GS_PRIM_TRIANGLE;
    draw.state.context.frame.fbw = 1;
    draw.state.context.zbuf.zmask = true;
    draw.state.context.scissor.x1 = draw.state.context.scissor.y1 = 31;
    draw.vertices[0].x = draw.vertices[0].y = 2;
    draw.vertices[1].x = 26;
    draw.vertices[1].y = 2;
    draw.vertices[2].x = 2;
    draw.vertices[2].y = 26;
    draw.vertices[2].r = 23;
    draw.vertices[2].g = 67;
    draw.vertices[2].b = 115;
    draw.vertices[2].a = 128;
    const auto &f = GSSwizzle::GetFormat(0);
    auto location = GSSwizzle::Locate(f, 0, 1, 7, 9);
    uint32_t zero = 0;
    std::memcpy(static_cast<uint8_t *>(hostVramMirror.contents) + location.byte,
                &zero, 4);
    blitHostToPrivate(0, 8192, false);
    Submit(draw);
    syncPrivateToHost(0, 8192);
    uint32_t actual = 0;
    std::memcpy(&actual,
                static_cast<uint8_t *>(hostVramMirror.contents) + location.byte,
                4);

    bool ok = actual == 0x80734317u && !gpuCommandError.load();

    if (ok && uploadPipeline && clutLoadPipeline) {
      GSTransferCommand up{};
      up.direction = 0;
      up.bitbltbuf.dbp = 0;
      up.bitbltbuf.dbw = 1;
      up.bitbltbuf.dpsm = GS_PSM_CT32;
      up.trxreg.rrw = 4;
      up.trxreg.rrh = 4;
      std::array<uint32_t, 16> px{};
      px.fill(0x80112233u);
      BeginTransfer(up);
      UploadImage(reinterpret_cast<const uint8_t *>(px.data()), sizeof(px));
      GSTex0Reg t0{};
      t0.tbp0 = 0;
      t0.tbw = 1;
      t0.psm = GS_PSM_T8;
      t0.cbp = 0;
      t0.cpsm = GS_PSM_CT32;
      t0.cld = 1;
      GSTexClutReg tc{};
      LoadClut(t0, tc);
      syncPrivateToHost(0, 8192);
      uint32_t upVal = 0;
      auto upLoc = GSSwizzle::Locate(f, 0, 1, 1, 1);
      std::memcpy(&upVal,
                  static_cast<uint8_t *>(hostVramMirror.contents) + upLoc.byte,
                  4);
      if (upVal != 0x80112233u || gpuCommandError.load()) {
        ps2_ios_perf_log("[metal-gs] gsUpload/gsClutLoad self-test failed (0x%08x)\n", upVal);
        uploadPipeline = nil;
        clutLoadPipeline = nil;
        gpuCommandError.store(false);
      }
      clutCbp.fill(0u);
      clutKeyValid = false;
      clutSourcePages.reset();
      batchClutPages.reset();
      clutOps.clear();
      clutSlot = 0;
      if (clutBuffer) {
        if (!commands)
          commands = [queue commandBuffer];
        if (commands) {
          id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
          [blit fillBuffer:clutBuffer range:NSMakeRange(0, kClutSlots * 1024u) value:0];
          [blit endEncoding];
        }
      }
    }

    std::memcpy(hostVramMirror.contents, original, 8192);
    blitHostToPrivate(0, 8192, false);
    drain();
    hiresPages.reset();
    return ok;
  }

  bool checkHiresPipeline(uint8_t *original, unsigned testScale) {
    if (!hiresPipeline || !uploadHiresPipeline || !clearHiresPipeline ||
        !copyReadHiresPipeline || !copyWriteHiresPipeline ||
        !presentHiresPipeline || maxScaleSupported < 2)
      return false;

    const unsigned savedScale = scale;
    scale = testScale;
    const unsigned planes = scale * scale;
    gpuCommandError.store(false);

    GSPrimitiveBatch draw{};
    draw.vertexCount = 3;
    draw.state.prim.type = GS_PRIM_TRIANGLE;
    draw.state.context.frame.fbw = 1;
    draw.state.context.zbuf.zmask = true;
    draw.state.context.scissor.x1 = draw.state.context.scissor.y1 = 31;
    draw.vertices[0].x = draw.vertices[0].y = 2;
    draw.vertices[1].x = 26;
    draw.vertices[1].y = 2;
    draw.vertices[2].x = 2;
    draw.vertices[2].y = 26;
    draw.vertices[2].r = 23;
    draw.vertices[2].g = 67;
    draw.vertices[2].b = 115;
    draw.vertices[2].a = 128;

    const auto &f = GSSwizzle::GetFormat(0);
    auto location = GSSwizzle::Locate(f, 0, 1, 7, 9);
    uint8_t *mirrorBase = static_cast<uint8_t *>(hostVramMirror.contents);
    uint32_t zero = 0;
    std::memcpy(mirrorBase + location.byte, &zero, 4);
    blitHostToPrivate(0, 8192, true);
    Submit(draw);
    drain();

    bool ok = !gpuCommandError.load();
    if (ok) {
      if (!commands)
        commands = [queue commandBuffer];
      if (commands) {
        id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
        [blit copyFromBuffer:memory
                 sourceOffset:size_t(location.byte & ~3u) * size_t(planes)
                     toBuffer:hostVramMirror
            destinationOffset:0
                         size:size_t(planes) * 4u];
        [blit endEncoding];
        drain();
        for (unsigned p = 0; p < planes && ok; ++p) {
          uint32_t actual = 0;
          std::memcpy(&actual, mirrorBase + p * 4u, 4);
          if (actual != 0x80734317u)
            ok = false;
        }
      } else {
        ok = false;
      }
    }

    if (ok) {
      GSTransferCommand up{};
      up.direction = 0;
      up.bitbltbuf.dbp = 0;
      up.bitbltbuf.dbw = 1;
      up.bitbltbuf.dpsm = GS_PSM_CT32;
      up.trxreg.rrw = 4;
      up.trxreg.rrh = 4;
      std::array<uint32_t, 16> px{};
      px.fill(0x80445566u);
      BeginTransfer(up);
      UploadImage(reinterpret_cast<const uint8_t *>(px.data()), sizeof(px));
      drain();
      auto upLoc = GSSwizzle::Locate(f, 0, 1, 2, 2);
      if (!commands)
        commands = [queue commandBuffer];
      if (commands) {
        id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
        [blit copyFromBuffer:memory
                 sourceOffset:size_t(upLoc.byte & ~3u) * size_t(planes)
                     toBuffer:hostVramMirror
            destinationOffset:0
                         size:size_t(planes) * 4u];
        [blit endEncoding];
        drain();
        for (unsigned p = 0; p < planes && ok; ++p) {
          uint32_t actual = 0;
          std::memcpy(&actual, mirrorBase + p * 4u, 4);
          if (actual != 0x80445566u)
            ok = false;
        }
      } else {
        ok = false;
      }
      if (gpuCommandError.load())
        ok = false;
    }

    if (ok) {
      GSContext clearCtx{};
      clearCtx.frame.fbw = 1;
      clearCtx.scissor.x0 = 8;
      clearCtx.scissor.y0 = 0;
      clearCtx.scissor.x1 = 15;
      clearCtx.scissor.y1 = 15;
      if (!ClearFramebuffer(clearCtx, 0x11223344u))
        ok = false;
      drain();
      if (gpuCommandError.load())
        ok = false;
    }

    if (ok) {
      GSTransferCommand copyCmd{};
      copyCmd.direction = 2;
      copyCmd.bitbltbuf.sbw = 1;
      copyCmd.bitbltbuf.dbw = 1;
      copyCmd.trxreg.rrw = 8;
      copyCmd.trxreg.rrh = 8;
      copyCmd.trxpos.dsax = 8;
      copyCmd.trxpos.dsay = 8;
      BeginTransfer(copyCmd);
      drain();
      gpuTransferActive = false;
      if (gpuCommandError.load())
        ok = false;
    }

    if (ok) {
      GSPresentationRequest req{};
      req.pmode = 0x2ull;
      req.display2 = (15ull << 32u) | (15ull << 44u);
      req.dispfb2 = 1ull << 9u;
      hiresReady = true;
      PresentationFrame frame = presentFrame(req, testScale, true);
      drain();
      hiresReady = false;
      scale = testScale;
      const unsigned size = 16u * testScale;
      ok = !gpuCommandError.load() && frame.width == size && frame.height == size &&
           frame.pixels.size() == size_t(size) * size * 4u;
      for (unsigned p = 0; p < planes && ok; ++p) {
        auto scanoutPixel = [&](unsigned x, unsigned y) {
          const unsigned row = y * testScale + p / testScale;
          const unsigned col = x * testScale + p % testScale;
          uint32_t pixel;
          std::memcpy(&pixel, frame.pixels.data() + 4u * (row * size + col), 4);
          return pixel;
        };
        ok = scanoutPixel(14, 2) == 0xff223344u &&
             scanoutPixel(9, 9) == 0xff445566u;
      }
    }

    if (ok && hiresFilteredPipeline) {
      GSPrimitiveBatch texDraw{};
      texDraw.vertexCount = 3;
      texDraw.state.prim.type = GS_PRIM_TRIANGLE;
      texDraw.state.prim.tme = true;
      texDraw.state.prim.fst = true;
      texDraw.state.linearFilter = true;
      texDraw.state.textureWidth = 16;
      texDraw.state.textureHeight = 16;
      texDraw.state.context.frame.fbw = 1;
      texDraw.state.context.zbuf.zmask = true;
      texDraw.state.context.scissor.x1 = texDraw.state.context.scissor.y1 = 31;
      texDraw.state.context.tex0.tbp0 = 0;
      texDraw.state.context.tex0.tbw = 1;
      texDraw.state.context.tex0.psm = GS_PSM_CT32;
      texDraw.vertices[0].x = texDraw.vertices[0].y = 2;
      texDraw.vertices[1].x = 26;
      texDraw.vertices[1].y = 2;
      texDraw.vertices[2].x = 2;
      texDraw.vertices[2].y = 26;
      texDraw.vertices[1].u = 256;
      texDraw.vertices[2].v = 256;

      forceHiresAf2Test = true;
      Submit(texDraw);
      drain();
      forceHiresAf2Test = false;
      if (gpuCommandError.load()) {
        ps2_ios_perf_log("[metal-gs] gsRasterHiresAF2 self-test failed, disabling AF2 in HIRES\n");
        hiresFilteredPipeline = nil;
        gpuCommandError.store(false);
      }
    }

    std::memcpy(mirrorBase, original, 8192);
    scale = savedScale;
    blitHostToPrivate(0, 8192, scale > 1u);
    drain();
    hiresPages.reset();
    traceHiresSteps = 0;
    gpuCommandError.store(false);
    return ok;
  }

  bool checkHwRasterPipeline(const uint8_t *original) {
    if (!hwRenderPipeline || !memory || !textureCopy || !hostVramMirror)
      return false;
    uint8_t *mirrorBase = static_cast<uint8_t *>(hostVramMirror.contents);
    drain();
    gpuCommandError.store(false);
    const unsigned savedScale = scale;
    scale = 2u;
    hwRasterReady = true;
    hwEnabled = true;
    hiresPages.reset();

    GSContext clearCtx{};
    clearCtx.frame.fbp = 0;
    clearCtx.frame.fbw = 1;
    clearCtx.frame.psm = GS_PSM_CT32;
    clearCtx.scissor.x0 = 0;
    clearCtx.scissor.y0 = 0;
    clearCtx.scissor.x1 = 63;
    clearCtx.scissor.y1 = 31;
    bool ok = ClearFramebuffer(clearCtx, 0x80443322u);

    // Clear Z buffer at zbp = 2 pages (block 64) via ClearFramebuffer (PS2 style).
    GSContext zClearCtx = clearCtx;
    zClearCtx.frame.fbp = 2;
    ok = ok && ClearFramebuffer(zClearCtx, 0x00000000u);

    // Upload a 4x4 CT32 texture at page 3 (block 96) to verify non-feedback sampleTexture.
    GSTransferCommand texUp{};
    texUp.direction = 0;
    texUp.bitbltbuf.dbp = 96;
    texUp.bitbltbuf.dbw = 1;
    texUp.bitbltbuf.dpsm = GS_PSM_CT32;
    texUp.trxreg.rrw = 4;
    texUp.trxreg.rrh = 4;
    std::array<uint32_t, 16> texPx{};
    texPx.fill(0x80AABBCCu);
    BeginTransfer(texUp);
    UploadImage(reinterpret_cast<const uint8_t *>(texPx.data()), sizeof(texPx));

    if (ok) {
      GSPrimitiveBatch tri{};
      tri.vertexCount = 3;
      tri.state.prim.type = GS_PRIM_TRIANGLE;
      tri.state.prim.iip = false;
      tri.state.context.frame.fbp = 0;
      tri.state.context.frame.fbw = 1;
      tri.state.context.frame.psm = GS_PSM_CT32;
      tri.state.context.zbuf.zbp = 2;
      tri.state.context.zbuf.psm = GS_PSM_Z24;
      tri.state.context.zbuf.zmask = false;
      tri.state.context.test = (1ull << 16u) | (2ull << 17u); // ZTE=1, ZTST=GEQUAL
      tri.state.context.scissor.x1 = 63;
      tri.state.context.scissor.y1 = 31;
      tri.vertices[0].x = 0;
      tri.vertices[0].y = 0;
      tri.vertices[1].x = 24;
      tri.vertices[1].y = 0;
      tri.vertices[2].x = 0;
      tri.vertices[2].y = 24;
      tri.vertices[0].z = tri.vertices[1].z = tri.vertices[2].z = 1000.0;
      tri.vertices[2].r = 0x11;
      tri.vertices[2].g = 0x55;
      tri.vertices[2].b = 0x99;
      tri.vertices[2].a = 0x80;
      Submit(tri);

      // Occluded triangle at z = 500 should fail GEQUAL depth test in ROG.
      tri.vertices[0].z = tri.vertices[1].z = tri.vertices[2].z = 500.0;
      tri.vertices[2].r = 0xFF;
      tri.vertices[2].g = 0x00;
      tri.vertices[2].b = 0x00;
      Submit(tri);

      // 2D textured sprite (non-feedback: memory at buffer(5)) at (16..23, 16..23).
      GSPrimitiveBatch spr{};
      spr.vertexCount = 2;
      spr.state.prim.type = GS_PRIM_SPRITE;
      spr.state.prim.tme = true;
      spr.state.prim.fst = true;
      spr.state.textureWidth = 4;
      spr.state.textureHeight = 4;
      spr.state.context.frame.fbp = 0;
      spr.state.context.frame.fbw = 1;
      spr.state.context.frame.psm = GS_PSM_CT32;
      spr.state.context.zbuf.zmask = true;
      spr.state.context.scissor.x1 = 63;
      spr.state.context.scissor.y1 = 31;
      spr.state.context.tex0.tbp0 = 96;
      spr.state.context.tex0.tbw = 1;
      spr.state.context.tex0.psm = GS_PSM_CT32;
      spr.state.context.tex0.tfx = 1; // DECAL
      spr.state.context.tex0.tcc = 1;
      spr.vertices[0].x = 16;
      spr.vertices[0].y = 16;
      spr.vertices[1].x = 24;
      spr.vertices[1].y = 24;
      spr.vertices[1].u = 64;
      spr.vertices[1].v = 64;
      spr.vertices[1].r = spr.vertices[1].g = spr.vertices[1].b = spr.vertices[1].a = 0x80;
      Submit(spr);

      // Feedback sprite (tbp0 == 0 == fbp: textureCopy at buffer(5)) copying (2..6, 2..6) -> (24..28, 16..20).
      spr.state.textureWidth = 64;
      spr.state.textureHeight = 32;
      spr.state.context.tex0.tbp0 = 0;
      spr.vertices[0].x = 24;
      spr.vertices[0].y = 16;
      spr.vertices[1].x = 28;
      spr.vertices[1].y = 20;
      spr.vertices[0].u = 2 * 16;
      spr.vertices[0].v = 2 * 16;
      spr.vertices[1].u = 6 * 16;
      spr.vertices[1].v = 6 * 16;
      Submit(spr);

      GSPresentationRequest req{};
      req.pmode = 0x2ull;
      req.display2 = (31ull << 32u) | (31ull << 44u);
      req.dispfb2 = 1ull << 9u;
      const bool savedHiresReady = hiresReady;
      hiresReady = true;
      PresentationFrame frame = presentFrame(req, 2u, true);
      drain();
      hiresReady = savedHiresReady;

      const unsigned outSz = 64u;
      ok = !gpuCommandError.load() && frame.width == outSz &&
           frame.height == outSz &&
           frame.pixels.size() == size_t(outSz) * outSz * 4u;
      if (ok) {
        uint32_t insidePx = 0, texSpritePx = 0, fbSpritePx = 0, outsidePx = 0;
        std::memcpy(&insidePx, frame.pixels.data() + 4u * (4u * outSz + 4u), 4);
        std::memcpy(&texSpritePx, frame.pixels.data() + 4u * (36u * outSz + 36u), 4);
        std::memcpy(&fbSpritePx, frame.pixels.data() + 4u * (36u * outSz + 52u), 4);
        std::memcpy(&outsidePx, frame.pixels.data() + 4u * (56u * outSz + 56u), 4);
        if (insidePx != 0xff995511u || texSpritePx != 0xffaabbccu ||
            fbSpritePx != 0xff995511u || outsidePx != 0xff443322u) {
          ps2_ios_perf_log(
              "[metal-gs] hwRaster self-test pixel mismatch: in=0x%08x tex=0x%08x fb=0x%08x out=0x%08x\n",
              insidePx, texSpritePx, fbSpritePx, outsidePx);
          ok = false;
        }
      }
    }

    for (auto &p : presentSlots)
      p.cmd = nil;
    std::memcpy(mirrorBase, original, 32768);
    scale = savedScale;
    blitHostToPrivate(0, 32768, scale > 1u);
    drain();
    hiresPages.reset();
    hwEnabled = false;
    hwRasterReady = false;
    traceHiresSteps = 0;
    gpuCommandError.store(false);
    return ok;
  }

public:
  ~MetalGs() override { drain(); }
  void Initialize(uint8_t *vram, uint32_t size) override {
    drain();
    @autoreleasepool {
      device = (__bridge id<MTLDevice>)ps2_ios_metal_device() ?: MTLCreateSystemDefaultDevice();
      queue = [device newCommandQueue];
      sharedEvent = (__bridge id<MTLSharedEvent>)ps2_ios_metal_shared_event();
      presentEventSeq = 0;
      NSError *error = nil;
      id<MTLLibrary> lib = [device newDefaultLibrary];
      id<MTLFunction> fn = lib ? [lib newFunctionWithName:@"gsRaster"] : nil;
      pipeline = fn ? [device newComputePipelineStateWithFunction:fn
                                                            error:&error]
                    : nil;
      filteredPipeline = nil;
      uploadPipeline = nil;
      clutLoadPipeline = nil;
      clearPipeline = nil;
      copyReadPipeline = nil;
      presentPipeline = nil;
      hiresPipeline = nil;
      hiresFilteredPipeline = nil;
      uploadHiresPipeline = nil;
      clutLoadHiresPipeline = nil;
      clearHiresPipeline = nil;
      copyReadHiresPipeline = nil;
      copyWriteHiresPipeline = nil;
      presentHiresPipeline = nil;
      presentHiresTexturePipeline = nil;
      hostToInterleavedPipeline = nil;
      interleavedToHostPipeline = nil;
      convertLayoutPipeline = nil;
      hwRenderPipeline = nil;
      memory = nil;
      textureCopy = nil;
      swizzle = nil;
      clutBuffer = nil;
      copyBuffer = nil;
      hostVramMirror = nil;
      copyBufferSize = 0;
      for (auto &a : arenas)
        a = {};
      for (auto &p : presentSlots)
        p = {};
      presentReadbackBuffer = nil;
      presentReadbackCapacity = 0;
      for (auto &d : downloadSlots)
        d = {};
      hwBatchX0 = hwBatchY0 = 2048u;
      hwBatchX1 = hwBatchY1 = 0u;
      arenaIndex = 0;
      presentIndex = 0;
      dispatches = 0;
      prims.clear();
      states.clear();
      touched.clear();
      headers.clear();
      indices.clear();
      clutOpWords.clear();
      for (auto &b : bins)
        b.clear();
      lastState.fill(0);
      primCount = 0;
      stateCount = 0;
      scale = 1;
      maxScaleSupported = 1;
      traceHiresSteps = 0;
      hiresReady = false;
      hwRasterReady = false;
      hwEnabled = false;
      gpuCommandError.store(false);
      reads.reset();
      writes.reset();
      outstandingWrites.reset();
      outstandingReads.reset();
      uploadPages.reset();
      hiresPages.reset();
      textureKey.fill(0);
      texturePages.reset();
      textureKeyValid = false;
      target = 0;
      gpuTransferActive = false;
      gpuTransferSnapshot = {};
      clutCbp.fill(0u);
      clutKey.fill(0u);
      clutKeyValid = false;
      clutSourcePages.reset();
      batchClutPages.reset();
      clutOps.clear();
      clutWriters.fill(0u);
      clutSlot = 0;
      gpuUploadActive = false;
      gpuUploadCmd = {};
      gpuUploadTotal = 0;
      gpuUploadCopied = 0;
      draws = 0;
      batches = 0;
      waits = 0;
      waitMs = 0;
      inDrain = false;
      inEncode = false;

      if (device && vram && size >= kPlaneBytes) {
        hostVramMirror = [device newBufferWithBytes:vram
                                             length:kPlaneBytes
                                            options:MTLResourceStorageModeShared];
        const size_t maxBuf = device.maxBufferLength;
        for (unsigned tryScale = kMaxScale; tryScale >= 1; --tryScale) {
          const size_t planes = size_t(tryScale) * tryScale;
          const size_t bytes = planes * kPlaneBytes;
          if (bytes > maxBuf)
            continue;
          id<MTLBuffer> mem =
              [device newBufferWithLength:bytes
                                  options:MTLResourceStorageModePrivate];
          id<MTLBuffer> copy =
              mem ? [device newBufferWithLength:bytes
                                        options:MTLResourceStorageModePrivate]
                  : nil;
          if (mem && copy) {
            memory = mem;
            textureCopy = copy;
            maxScaleSupported = tryScale;
            ps2_ios_perf_log(
                "[metal-gs] allocated %ux private VRAM (%zu MB x 2)\n",
                maxScaleSupported, bytes / (1024u * 1024u));
            break;
          }
          mem = nil;
          copy = nil;
        }
      }

      if (device) {
        clutBuffer = [device newBufferWithLength:kClutSlots * 1024u
                                         options:MTLResourceStorageModePrivate];
      }

      GSSwizzle::GetFormat(0);
      using P = GSMem::PixelStorageMode;
      const P modes[] = {P::C32, P::Z32,  P::C16, P::C16S,
                         P::Z16, P::Z16S, P::P8,  P::P4};
      const unsigned sizes[] = {65536,  65536,  131072, 131072,
                                131072, 131072, 262144, 524288};
      std::vector<uint16_t> table;
      for (unsigned i = 0; i < std::size(modes); ++i) {
        auto data = GSMem::PageTableData(modes[i]);
        table.insert(table.end(), data, data + sizes[i]);
      }
      if (device && !table.empty()) {
        const size_t swzBytes = table.size() * 2;
        id<MTLBuffer> swzStage =
            [device newBufferWithBytes:table.data()
                                length:swzBytes
                               options:MTLResourceStorageModeShared];
        swizzle = [device newBufferWithLength:swzBytes
                                      options:MTLResourceStorageModePrivate];
        if (queue && swzStage && swizzle) {
          id<MTLCommandBuffer> initCmd = [queue commandBuffer];
          id<MTLBlitCommandEncoder> blit = [initCmd blitCommandEncoder];
          [blit copyFromBuffer:swzStage
                   sourceOffset:0
                       toBuffer:swizzle
              destinationOffset:0
                           size:swzBytes];
          if (memory && hostVramMirror) {
            [blit copyFromBuffer:hostVramMirror
                     sourceOffset:0
                         toBuffer:memory
                destinationOffset:0
                             size:kPlaneBytes];
            if (memory.length > kPlaneBytes)
              [blit fillBuffer:memory
                         range:NSMakeRange(kPlaneBytes, memory.length - kPlaneBytes)
                         value:0];
          }
          if (clutBuffer)
            [blit fillBuffer:clutBuffer
                       range:NSMakeRange(0, kClutSlots * 1024u)
                       value:0];
          [blit endEncoding];
          [initCmd commit];
          [initCmd waitUntilCompleted];
        }
      }

      auto makePipe = [&](NSString *fnName, unsigned minThreads) {
        if (!lib)
          return (id<MTLComputePipelineState>)nil;
        NSError *pipeErr = nil;
        id<MTLFunction> f = [lib newFunctionWithName:fnName];
        if (!f) {
          ps2_ios_perf_log("[metal-gs] missing Metal function: %s\n",
                           fnName.UTF8String);
          return (id<MTLComputePipelineState>)nil;
        }
        id<MTLComputePipelineState> p =
            [device newComputePipelineStateWithFunction:f error:&pipeErr];
        if (!p) {
          ps2_ios_perf_log("[metal-gs] pipeline error for %s: %s\n",
                           fnName.UTF8String,
                           pipeErr.localizedDescription.UTF8String ?: "unknown");
          return (id<MTLComputePipelineState>)nil;
        }
        if (p.maxTotalThreadsPerThreadgroup < minThreads) {
          ps2_ios_perf_log(
              "[metal-gs] %s max threads %lu < %u\n", fnName.UTF8String,
              static_cast<unsigned long>(p.maxTotalThreadsPerThreadgroup),
              minThreads);
          return (id<MTLComputePipelineState>)nil;
        }
        return p;
      };

      if (pipeline && lib) {
        filteredPipeline = makePipe(@"gsRasterAF2", 256);
        uploadPipeline = makePipe(@"gsUpload", 256);
        clutLoadPipeline = makePipe(@"gsClutLoad", 256);
        clearPipeline = makePipe(@"gsClear", 256);
        copyReadPipeline = makePipe(@"gsCopyRead", 256);
        presentPipeline = makePipe(@"gsPresent", 256);
      }

      if (!queue || !memory || !textureCopy || !swizzle || !clutBuffer ||
          !hostVramMirror || !pipeline ||
          pipeline.maxTotalThreadsPerThreadgroup < 256) {
        pipeline = nil;
        ps2_ios_perf_log("[metal-gs] CPU fallback: %s\n",
                         error.localizedDescription.UTF8String
                             ?: "resources unavailable");
      } else if (!checkPipeline(vram)) {
        pipeline = nil;
        ps2_ios_perf_log(
            "[metal-gs] triangle readback failed, selecting CPU fallback\n");
      } else {
        ps2_ios_perf_log("[metal-gs] triangle readback passed, native tile "
                         "rasterizer on %s (private VRAM, async download=%d)\n",
                         device.name.UTF8String,
                         copyReadPipeline != nil ? 1 : 0);
      }

      if (pipeline && lib && maxScaleSupported >= 2) {
        hiresPipeline = makePipe(@"gsRasterHires", 256);
        hiresFilteredPipeline = makePipe(@"gsRasterHiresAF2", 256);
        uploadHiresPipeline = makePipe(@"gsUploadHires", 256);
        clutLoadHiresPipeline = makePipe(@"gsClutLoadHires", 256);
        clearHiresPipeline = makePipe(@"gsClearHires", 256);
        copyReadHiresPipeline = makePipe(@"gsCopyReadHires", 256);
        copyWriteHiresPipeline = makePipe(@"gsCopyWriteHires", 256);
        presentHiresPipeline = makePipe(@"gsPresentHires", 256);
        presentHiresTexturePipeline = makePipe(@"gsPresentHiresTexture", 256);
        hostToInterleavedPipeline = makePipe(@"gsHostToInterleaved", 256);
        interleavedToHostPipeline = makePipe(@"gsInterleavedToHost", 256);
        convertLayoutPipeline = makePipe(@"gsConvertVramLayout", 256);
        const bool layoutPipesReady = hostToInterleavedPipeline &&
                                      interleavedToHostPipeline &&
                                      convertLayoutPipeline &&
                                      clutLoadHiresPipeline;
        if (!layoutPipesReady) {
          ps2_ios_perf_log("[metal-gs] layout conversion pipelines missing\n");
        }
        const unsigned allocatedScale = layoutPipesReady ? maxScaleSupported : 1u;
        unsigned passedScale = 1;
        for (unsigned candidate = 2; candidate <= allocatedScale; ++candidate) {
          if (!checkHiresPipeline(vram, candidate)) {
            ps2_ios_perf_log("[metal-gs] %ux Metal tile readback failed\n", candidate);
            break;
          }
          passedScale = candidate;
          ps2_ios_perf_log("[metal-gs] %ux Metal tile readback passed\n", candidate);
        }
        maxScaleSupported = passedScale;
        if (passedScale > 1) {
          hiresReady = true;
          ps2_ios_perf_log("[metal-gs] HIRES self-test passed (up to %ux)\n",
                           maxScaleSupported);

          if (!device.rasterOrderGroupsSupported) {
            ps2_ios_perf_log(
                "[metal-gs] rasterOrderGroups unsupported on %s, using tile compute\n",
                device.name.UTF8String);
          } else {
            id<MTLFunction> vfn = [lib newFunctionWithName:@"gsHwVertex"];
            id<MTLFunction> ffn = [lib newFunctionWithName:@"gsHwFragment"];
            if (vfn && ffn) {
              MTLRenderPipelineDescriptor *rpd =
                  [MTLRenderPipelineDescriptor new];
              rpd.vertexFunction = vfn;
              rpd.fragmentFunction = ffn;
              rpd.rasterSampleCount = 1;
              rpd.inputPrimitiveTopology = MTLPrimitiveTopologyClassTriangle;
              NSError *rerr = nil;
              hwRenderPipeline =
                  [device newRenderPipelineStateWithDescriptor:rpd error:&rerr];
              if (hwRenderPipeline) {
                if (checkHwRasterPipeline(vram)) {
                  hwRasterReady = true;
                  ps2_ios_perf_log(
                      "[metal-gs] native Metal ROG hardware rasterizer self-test passed\n");
                } else {
                  hwRenderPipeline = nil;
                  ps2_ios_perf_log(
                      "[metal-gs] native Metal ROG hardware rasterizer self-test failed, using tile compute\n");
                }
              } else {
                ps2_ios_perf_log(
                    "[metal-gs] hwRenderPipeline error: %s\n",
                    rerr.localizedDescription.UTF8String ?: "unknown");
              }
            } else {
              ps2_ios_perf_log(
                  "[metal-gs] gsHwVertex/gsHwFragment missing in metallib\n");
            }
          }
        } else {
          maxScaleSupported = 1;
          ps2_ios_perf_log("[metal-gs] HIRES self-test failed, staying at 1x\n");
        }
      }
      ps2_ios_set_anisotropy_available(filteredPipeline != nil);
      ps2_ios_set_hires_max_scale(hiresReady ? maxScaleSupported : 1u);
    }
    GSCpuBackend::Initialize(
        pipeline ? static_cast<uint8_t *>(hostVramMirror.contents) : vram, size);
    if (hiresReady) {
      applyScaleChange(ps2_ios_internal_scale());
    }
  }

  void Submit(const GSPrimitiveBatch &b) override {
    if (!pipeline || ensureCpuMode()) {
      GSCpuBackend::Submit(b);
      return;
    }
    if (!b.vertexCount)
      return;
    switch (b.state.prim.type) {
    case GS_PRIM_TRIANGLE:
    case GS_PRIM_TRISTRIP:
    case GS_PRIM_TRIFAN:
      addTriangle(b);
      break;
    case GS_PRIM_SPRITE:
      addSprite(b);
      break;
    case GS_PRIM_LINE:
    case GS_PRIM_LINESTRIP:
      addLine(b);
      break;
    case GS_PRIM_POINT: {
      auto &v = b.vertices[0];
      auto &off = b.state.context.xyoffset;
      addPoint(b.state, int(v.x) - (off.ofx >> 4), int(v.y) - (off.ofy >> 4),
               uint32_t(v.z), v, v.fog);
      break;
    }
    }
  }

  void LoadClut(const GSTex0Reg &t, const GSTexClutReg &c) override {
    if (!pipeline || ensureCpuMode()) {
      GSCpuBackend::LoadClut(t, c);
      return;
    }
    if (!isFourBitIndexedPsm(t.psm) && !isEightBitIndexedPsm(t.psm))
      return;
    switch (t.cld) {
    case 1u:
      break;
    case 2u:
      clutCbp[0] = t.cbp;
      break;
    case 3u:
      clutCbp[1] = t.cbp;
      break;
    case 4u:
      if (clutCbp[0] == t.cbp)
        return;
      clutCbp[0] = t.cbp;
      break;
    case 5u:
      if (clutCbp[1] == t.cbp)
        return;
      clutCbp[1] = t.cbp;
      break;
    default:
      return;
    }
    const bool sixteenBit = t.cpsm == GS_PSM_CT16 || t.cpsm == GS_PSM_CT16S;
    const bool thirtyTwoBit = t.cpsm == GS_PSM_CT32 || t.cpsm == GS_PSM_CT24;
    if (!sixteenBit && !thirtyTwoBit)
      return;

    Pages source;
    if (!t.csm)
      markPages(source, t.cpsm, t.cbp, 1, 0, 0, 15, 15);
    else
      markPages(source, t.cpsm, t.cbp, std::max<unsigned>(1, c.cbw), c.cou * 16,
                c.cov, c.cou * 16 + 255, c.cov);

    if (clutLoadPipeline && clutBuffer) {
      if ((source & writes).any() || clutOps.size() + 2u >= kClutSlots)
        encode();
      const std::array<uint32_t, 6> key = {
          isFourBitIndexedPsm(t.psm) ? 1u : 0u, t.cbp,
          static_cast<uint32_t>(t.cpsm) | (static_cast<uint32_t>(t.csm) << 8u) |
              (static_cast<uint32_t>(t.csa) << 16u),
          c.cbw, c.cou, c.cov};
      if (clutKeyValid && key == clutKey)
        return;
      clutKey = key;
      clutKeyValid = true;
      clutSourcePages = source;
      if (clutOps.empty())
        clutWriters.fill(0xFFFFu);
      {
        const uint16_t index = static_cast<uint16_t>(clutOps.size());
        const bool fourBit = isFourBitIndexedPsm(t.psm);
        const uint32_t count = fourBit ? 16u : 256u;
        const uint32_t destinationBase =
            (t.csa & (sixteenBit ? 0x1Fu : 0x0Fu)) << 4u;
        const bool suffix = t.csm == 0u && !sixteenBit && !fourBit;
        for (uint32_t entry = suffix ? destinationBase : 0u; entry < count;
             entry += 16u) {
          if (sixteenBit)
            clutWriters[((destinationBase + entry) & 0x1FFu) >> 4u] = index;
          else {
            const uint32_t block =
                ((suffix ? entry : destinationBase + entry) & 0xFFu) >> 4u;
            clutWriters[block] = index;
            clutWriters[block + 16u] = index;
          }
        }
      }
      ClutOp op;
      op.writers = clutWriters;
      op.source = clutSlot;
      clutSlot = (clutSlot + 1u) % kClutSlots;
      op.target = clutSlot;
      op.psm = t.psm;
      op.cbp = t.cbp;
      op.packed = static_cast<uint32_t>(t.cpsm) |
                  (static_cast<uint32_t>(t.csm) << 8u) |
                  (static_cast<uint32_t>(t.csa) << 16u);
      op.cbw = c.cbw;
      op.cou = c.cou;
      op.cov = c.cov;
      op.epoch = epoch;
      clutOps.push_back(op);
      batchClutPages |= source;
      return;
    }

    syncPrivateToHost(0, kPlaneBytes);
    GSCpuBackend::TextureFlush();
    GSCpuBackend::LoadClut(t, c);
  }

  void Reset() override {
    drain();
    for (auto &d : downloadSlots) {
      d.cmd = nil;
      d.done = nullptr;
    }
    uploadPages.reset();
    hiresPages.reset();
    gpuTransferActive = false;
    gpuUploadActive = false;
    clutCbp.fill(0u);
    clutKeyValid = false;
    clutSourcePages.reset();
    batchClutPages.reset();
    clutOps.clear();
    clutSlot = 0;
    GSCpuBackend::Reset();
    if (memory && hostVramMirror) {
      if (!commands)
        commands = [queue commandBuffer];
      if (commands) {
        id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
        if (scale == 1u) {
          [blit copyFromBuffer:hostVramMirror
                   sourceOffset:0
                       toBuffer:memory
              destinationOffset:0
                           size:kPlaneBytes];
          if (memory.length > kPlaneBytes)
            [blit fillBuffer:memory
                       range:NSMakeRange(kPlaneBytes, memory.length - kPlaneBytes)
                       value:0];
        } else {
          [blit fillBuffer:memory
                     range:NSMakeRange(0, memory.length)
                     value:0];
        }
        if (clutBuffer)
          [blit fillBuffer:clutBuffer
                     range:NSMakeRange(0, kClutSlots * 1024u)
                     value:0];
        [blit endEncoding];
        if (scale > 1u) {
          blitHostToPrivate(0, kPlaneBytes, true);
        }
        drain();
      }
    }
  }
  void Flush() override {
    encode();
    commit();
  }
  void TextureFlush() override { GSCpuBackend::TextureFlush(); }
  void Sync(GSSyncReason r) override {
    if (r == GSSyncReason::Finish || r == GSSyncReason::Presentation)
      Flush();
    else
      drain();
  }

  bool BeginDownloadAsync(const GSTransferCommand &c,
                          std::function<void(std::vector<uint8_t> &&)> done) {
    pollDownloads();
    const bool useHiresCopy = (scale > 1u && copyReadHiresPipeline != nil);
    id<MTLComputePipelineState> pipe = useHiresCopy ? copyReadHiresPipeline : copyReadPipeline;
    if (!pipe || c.direction != 1u || !memory)
      return false;
    const uint32_t rrw = c.trxreg.rrw;
    const uint32_t rrh = c.trxreg.rrh;
    const uint32_t total = rrw * rrh;
    const uint32_t bpp = static_cast<uint32_t>(
        GSMem::BitsPerPixel(static_cast<GSMem::PixelStorageMode>(c.bitbltbuf.spsm)));
    DownloadSlot *slot = nullptr;
    for (DownloadSlot &cand : downloadSlots) {
      if (!cand.cmd) {
        slot = &cand;
        break;
      }
    }
    if (!slot || total == 0u || bpp == 0u)
      return false;

    encode();
    const size_t needed = size_t(total) * 4u;
    if (!slot->buffer || slot->capacity < needed) {
      const size_t cap = std::max<size_t>(needed, 4096u);
      id<MTLBuffer> buf =
          [device newBufferWithLength:cap options:MTLResourceStorageModeShared];
      if (!buf)
        return false;
      slot->buffer = buf;
      slot->capacity = cap;
    }
    if (!commands)
      commands = [queue commandBuffer];
    if (!commands)
      return false;
    const CopyParams readParams{
        {c.bitbltbuf.sbp, std::max<uint32_t>(c.bitbltbuf.sbw, 1u),
         c.bitbltbuf.spsm,
         uint32_t(c.trxpos.ssax) | (uint32_t(c.trxpos.ssay) << 16u)},
        {rrw, rrh, 0u, 0u}};
    id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
    [enc setComputePipelineState:pipe];
    [enc setBuffer:memory offset:0 atIndex:0];
    [enc setBuffer:swizzle offset:0 atIndex:1];
    [enc setBuffer:slot->buffer offset:0 atIndex:7];
    [enc setBytes:&readParams length:sizeof(readParams) atIndex:8];
    if (useHiresCopy) {
      const HiresScaleArgs scaleArgs{scale, 0u};
      [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
    }
    [enc dispatchThreadgroups:MTLSizeMake((total + 255u) / 256u, 1, 1)
        threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
    [enc endEncoding];
    commit();
    slot->cmd = last;
    slot->total = total;
    slot->bpp = bpp;
    slot->done = std::move(done);
    return true;
  }

  void BeginTransfer(const GSTransferCommand &c) override {
    if (ensureCpuMode()) {
      GSCpuBackend::BeginTransfer(c);
      return;
    }
    gpuTransferActive = false;
    gpuUploadActive = false;
    const auto &b = c.bitbltbuf;
    const auto &p = c.trxpos;
    int w = c.trxreg.rrw, h = c.trxreg.rrh;
    Pages source, destination;
    if (c.direction == 2 || c.direction == 1)
      markPages(source, b.spsm, b.sbp, std::max<unsigned>(1, b.sbw), p.ssax,
                p.ssay, p.ssax + w - 1, p.ssay + h - 1);
    if (c.direction == 2 || c.direction == 0)
      markPages(destination, b.dpsm, b.dbp, std::max<unsigned>(1, b.dbw),
                p.dsax, p.dsay, p.dsax + w - 1, p.dsay + h - 1);
    uploadPages = c.direction == 0 ? destination : Pages{};

    if (c.direction == 0 && uploadPipeline &&
        (scale == 1u || uploadHiresPipeline != nil)) {
      gpuUploadActive = true;
      gpuUploadCmd = c;
      gpuUploadTotal =
          (w > 0 && h > 0) ? static_cast<uint32_t>(w) * static_cast<uint32_t>(h)
                           : 0u;
      gpuUploadCopied = 0u;
      if (scale > 1u)
        hiresPages &= ~destination;
      if (clutKeyValid && (destination & clutSourcePages).any())
        clutKeyValid = false;
      return;
    }

    if (c.direction == 2 && scale > 1 && copyReadHiresPipeline &&
        copyWriteHiresPipeline) {
      const uint32_t total =
          (w > 0 && h > 0) ? uint32_t(w) * uint32_t(h) : 0u;
      encode();
      gpuTransferActive = true;
      gpuTransferSnapshot = {};
      gpuTransferSnapshot.direction = 3u;
      gpuTransferSnapshot.x = p.dsax;
      gpuTransferSnapshot.y = p.dsay;
      gpuTransferSnapshot.totalPixels = total;
      gpuTransferSnapshot.copiedPixels = total;
      if (clutKeyValid && (destination & clutSourcePages).any())
        clutKeyValid = false;
      if (total > 0) {
        @autoreleasepool {
          const size_t neededBytes =
              size_t(total) * 4u * size_t(scale) * size_t(scale);
          if (!ensureCopyBuffer(neededBytes)) {
            // Retry at a strictly smaller scale. The 1x transfer path also
            // uploads the CPU copy back to GPU VRAM before the next draw.
            lowerScaleLimit("copy buffer allocation failed");
            BeginTransfer(c);
            return;
          }
          if (!commands)
            commands = [queue commandBuffer];
          if (!commands) {
            gpuTransferActive = false;
            return;
          }

          const CopyParams readParams{
              {b.sbp, std::max<uint32_t>(b.sbw, 1u), b.spsm,
               uint32_t(p.ssax) | (uint32_t(p.ssay) << 16u)},
              {uint32_t(w), uint32_t(h), p.dir, 0u}};
          if (traceHiresSteps > 0) {
            --traceHiresSteps;
            ps2_ios_perf_log("[metal-gs-2x] localToLocal %dx%d\n", w, h);
          }
          const HiresScaleArgs scaleArgs{scale, 0u};
          id<MTLComputeCommandEncoder> encRead =
              [commands computeCommandEncoder];
          [encRead setComputePipelineState:copyReadHiresPipeline];
          [encRead setBuffer:memory offset:0 atIndex:0];
          [encRead setBuffer:swizzle offset:0 atIndex:1];
          [encRead setBuffer:copyBuffer offset:0 atIndex:7];
          [encRead setBytes:&readParams length:sizeof(readParams) atIndex:8];
          [encRead setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
          [encRead dispatchThreadgroups:MTLSizeMake((total + 255u) / 256u,
                                                    scale * scale, 1)
                  threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
          [encRead endEncoding];

          if ((source & hiresPages).any())
            hiresPages |= destination;
          else
            hiresPages &= ~destination;

          const CopyParams writeParams{
              {b.dbp, std::max<uint32_t>(b.dbw, 1u), b.dpsm,
               uint32_t(p.dsax) | (uint32_t(p.dsay) << 16u)},
              {uint32_t(w), uint32_t(h), p.dir, 0u}};
          id<MTLComputeCommandEncoder> encWrite =
              [commands computeCommandEncoder];
          [encWrite setComputePipelineState:copyWriteHiresPipeline];
          [encWrite setBuffer:memory offset:0 atIndex:0];
          [encWrite setBuffer:swizzle offset:0 atIndex:1];
          [encWrite setBuffer:copyBuffer offset:0 atIndex:7];
          [encWrite setBytes:&writeParams length:sizeof(writeParams) atIndex:8];
          [encWrite setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
          [encWrite dispatchThreadgroups:MTLSizeMake((total + 255u) / 256u,
                                                     scale * scale, 1)
                   threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
          [encWrite endEncoding];

          outstandingReads |= source;
          outstandingWrites |= destination;
          dispatches += 2u;
          if (dispatches >= 32u)
            commit();
        }
      }
      return;
    }

    syncPrivateToHost(0, kPlaneBytes);
    GSCpuBackend::BeginTransfer(c);
    if (c.direction == 2)
      blitHostToPrivate(0, kPlaneBytes, scale > 1);
  }

  void UploadImage(const uint8_t *data, uint32_t size) override {
    gpuTransferActive = false;
    if (!data || size == 0u)
      return;
    if (ensureCpuMode()) {
      GSCpuBackend::UploadImage(data, size);
      return;
    }

    id<MTLComputePipelineState> pipe =
        (scale > 1u) ? uploadHiresPipeline : uploadPipeline;
    if (gpuUploadActive && pipe) {
      const uint32_t rrw = gpuUploadCmd.trxreg.rrw;
      const uint32_t rrh = gpuUploadCmd.trxreg.rrh;
      const uint8_t dpsm = gpuUploadCmd.bitbltbuf.dpsm;
      const uint32_t bitsPer = uploadBitsPerPixel(dpsm);
      if (rrw == 0u || rrh == 0u || gpuUploadCopied >= gpuUploadTotal ||
          bitsPer == 0u) {
        gpuUploadActive = false;
        return;
      }
      const uint32_t remaining = gpuUploadTotal - gpuUploadCopied;
      const uint32_t available =
          static_cast<uint32_t>((static_cast<uint64_t>(size) * 8u) / bitsPer);
      const uint32_t count = std::min(remaining, available);
      if (count == 0u)
        return;

      if (((writes | reads | batchClutPages) & uploadPages).any())
        encode();
      if (clutKeyValid && (uploadPages & clutSourcePages).any())
        clutKeyValid = false;

      const size_t rawBytes =
          (static_cast<size_t>(count) * bitsPer + 7u) / 8u;
      const uint32_t dataWords = static_cast<uint32_t>((rawBytes + 3u) / 4u);
      const uint32_t groups = (count + 255u) / 256u;
      const uint32_t mapOffset = 9u;
      const uint32_t dataOffset = 9u + groups;
      const uint32_t dbw = std::max<uint32_t>(gpuUploadCmd.bitbltbuf.dbw, 1u);
      const size_t totalBytes =
          (static_cast<size_t>(dataOffset) + dataWords) * 4u;

      @autoreleasepool {
        id<MTLBuffer> stageBuf = nil;
        size_t stageOff = 0;
        void *stagePtr = nullptr;
        if (stageAlloc(totalBytes, stageBuf, stageOff, &stagePtr)) {
          if (!commands)
            commands = [queue commandBuffer];
          if (commands) {
            uint32_t *w = static_cast<uint32_t *>(stagePtr);
            w[0] = gpuUploadCmd.bitbltbuf.dbp;
            w[1] = dbw;
            w[2] = dpsm;
            w[3] = rrw;
            w[4] = gpuUploadCopied;
            w[5] = count;
            w[6] = gpuUploadCmd.trxpos.dsax;
            w[7] = gpuUploadCmd.trxpos.dsay;
            w[8] = dataOffset;
            for (uint32_t g = 0; g < groups; ++g)
              w[mapOffset + g] = g << 16u;
            w[dataOffset + dataWords - 1u] = 0u;
            std::memcpy(w + dataOffset, data, std::min<size_t>(rawBytes, size));

            const UploadParams up{mapOffset, 0u, 0u, 0u};
            id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
            [enc setComputePipelineState:pipe];
            [enc setBuffer:memory offset:0 atIndex:0];
            [enc setBuffer:swizzle offset:0 atIndex:1];
            [enc setBuffer:stageBuf offset:stageOff atIndex:7];
            [enc setBytes:&up length:sizeof(up) atIndex:8];
            if (scale > 1u) {
              const HiresScaleArgs scaleArgs{scale, 0u};
              [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
            }
            [enc dispatchThreadgroups:MTLSizeMake(groups, 1, 1)
                threadsPerThreadgroup:MTLSizeMake(256, 1, 1)];
            [enc endEncoding];

            outstandingWrites |= uploadPages;
            if (scale > 1u)
              hiresPages &= ~uploadPages;
            gpuUploadCopied += count;
            if (gpuUploadCopied >= gpuUploadTotal)
              gpuUploadActive = false;
            if (++dispatches >= 32u)
              commit();
            return;
          }
        }
      }
    }

    syncPrivateToHost(0, kPlaneBytes);
    GSCpuBackend::UploadImage(data, size);
    blitHostToPrivate(0, kPlaneBytes, scale > 1);
    if (scale > 1)
      hiresPages &= ~uploadPages;
  }

  bool ClearFramebuffer(const GSContext &c, uint32_t rgba) override {
    if (ensureCpuMode())
      return GSCpuBackend::ClearFramebuffer(c, rgba);
    id<MTLComputePipelineState> pipe =
        (scale > 1u) ? clearHiresPipeline : clearPipeline;
    if (pipe && c.frame.fbw != 0u) {
      const uint8_t psm = c.frame.psm;
      const bool full = psm == GS_PSM_CT32 || psm == GS_PSM_CT24;
      const bool half = psm == GS_PSM_CT16 || psm == GS_PSM_CT16S;
      if (!full && !half)
        return false;
      encode();
      uint8_t r = static_cast<uint8_t>(rgba);
      uint8_t g = static_cast<uint8_t>(rgba >> 8u);
      uint8_t b = static_cast<uint8_t>(rgba >> 16u);
      uint8_t a = static_cast<uint8_t>(rgba >> 24u);
      if ((c.fba & 1ull) != 0ull && psm != GS_PSM_CT24)
        a |= 0x80u;
      uint32_t source;
      uint32_t mask = c.frame.fbmsk;
      if (full)
        source = static_cast<uint32_t>(r) | (static_cast<uint32_t>(g) << 8u) |
                 (static_cast<uint32_t>(b) << 16u) |
                 (static_cast<uint32_t>(a) << 24u);
      else {
        source = ((r >> 3) & 0x1Fu) | (((g >> 3) & 0x1Fu) << 5) |
                 (((b >> 3) & 0x1Fu) << 10) | ((a >= 0x40u) ? 0x8000u : 0u);
        mask &= 0xFFFFu;
      }
      const uint32_t x0 = c.scissor.x0;
      const uint32_t x1 = std::max<uint32_t>(x0, c.scissor.x1);
      const uint32_t y0 = c.scissor.y0;
      const uint32_t y1 = std::max<uint32_t>(y0, c.scissor.y1);
      const uint32_t fbp = static_cast<uint32_t>(c.frame.fbp) << 5u;
      const uint32_t fbw = std::max<uint32_t>(c.frame.fbw, 1u);

      Pages clearPages;
      markPages(clearPages, psm, fbp, fbw, static_cast<int>(x0),
                static_cast<int>(y0), static_cast<int>(x1),
                static_cast<int>(y1));
      if (clutKeyValid && (clearPages & clutSourcePages).any())
        clutKeyValid = false;

      @autoreleasepool {
        if (!commands)
          commands = [queue commandBuffer];
        if (!commands)
          return false;
        const ClearParams cp{{fbp, fbw | (uint32_t(psm) << 16u), mask, source},
                             {x0, y0, x1, y1}};
        id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
        [enc setComputePipelineState:pipe];
        [enc setBuffer:memory offset:0 atIndex:0];
        [enc setBuffer:swizzle offset:0 atIndex:1];
        [enc setBytes:&cp length:sizeof(cp) atIndex:8];
        if (scale > 1u) {
          const HiresScaleArgs scaleArgs{scale, 0u};
          [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
          [enc dispatchThreadgroups:MTLSizeMake((x1 - x0 + 16u) / 16u,
                                                (y1 - y0 + 16u) / 16u,
                                                scale * scale)
              threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
          hiresPages |= clearPages;
        } else {
          [enc dispatchThreadgroups:MTLSizeMake((x1 - x0 + 16u) / 16u,
                                                (y1 - y0 + 16u) / 16u, 1)
              threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
        }
        [enc endEncoding];
        outstandingWrites |= clearPages;
        if (++dispatches >= 32)
          commit();
      }
      return true;
    }
    syncPrivateToHost(0, kPlaneBytes);
    const bool ok = GSCpuBackend::ClearFramebuffer(c, rgba);
    if (ok)
      blitHostToPrivate(0, kPlaneBytes, scale > 1);
    return ok;
  }
  void WriteVram(uint32_t p, uint32_t b, uint32_t w, uint32_t x, uint32_t y,
                 uint32_t v) override {
    syncPrivateToHost(0, kPlaneBytes);
    GSCpuBackend::WriteVram(p, b, w, x, y, v);
    Pages written;
    markPages(written, p, b, std::max<unsigned>(1, w), x, y, x, y);
    for (size_t pg = 0; pg < kPages; ++pg) {
      if (written[pg])
        blitHostToPrivate(pg * 8192u, 8192u, scale > 1);
    }
    if (scale > 1)
      hiresPages &= ~written;
  }
  uint32_t ReadVram(uint32_t p, uint32_t b, uint32_t w, uint32_t x,
                    uint32_t y) const override {
    const_cast<MetalGs *>(this)->syncPrivateToHost(0, kPlaneBytes);
    return GSCpuBackend::ReadVram(p, b, w, x, y);
  }
  void SnapshotVram(std::vector<uint8_t> &out) const override {
    const_cast<MetalGs *>(this)->syncPrivateToHost(0, kPlaneBytes);
    GSCpuBackend::SnapshotVram(out);
  }
  GSTransferSnapshot GetTransferSnapshot() const override {
    if (gpuTransferActive)
      return gpuTransferSnapshot;
    if (gpuUploadActive) {
      GSTransferSnapshot snap{};
      snap.direction = 0u;
      snap.x = gpuUploadCmd.trxpos.dsax +
               (gpuUploadCopied % std::max<uint32_t>(gpuUploadCmd.trxreg.rrw, 1u));
      snap.y = gpuUploadCmd.trxpos.dsay +
               (gpuUploadCopied / std::max<uint32_t>(gpuUploadCmd.trxreg.rrw, 1u));
      snap.totalPixels = gpuUploadTotal;
      snap.copiedPixels = gpuUploadCopied;
      return snap;
    }
    return GSCpuBackend::GetTransferSnapshot();
  }
  bool ExportState(GSBackendState &s) override {
    syncPrivateToHost(0, kPlaneBytes);
    return GSCpuBackend::ExportState(s);
  }
  bool ImportState(const GSBackendState &s) override {
    drain();
    bool ok = GSCpuBackend::ImportState(s);
    if (ok && memory && hostVramMirror) {
      blitHostToPrivate(0, kPlaneBytes, scale > 1);
      if (clutBuffer) {
        if (!commands)
          commands = [queue commandBuffer];
        if (commands) {
          id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
          [blit fillBuffer:clutBuffer range:NSMakeRange(0, kClutSlots * 1024u) value:0];
          [blit endEncoding];
        }
      }
      hiresPages.reset();
      clutCbp.fill(0u);
      clutKeyValid = false;
      clutSourcePages.reset();
      batchClutPages.reset();
      clutOps.clear();
      clutSlot = 0;
    }
    return ok;
  }
  PresentationFrame Present(const GSPresentationRequest &r) override {
    return presentFrame(r, ps2_ios_internal_scale(), false);
  }

private:
  PresentationFrame presentFrame(const GSPresentationRequest &r,
                                 unsigned requestedScale,
                                 bool capturePixels = false) {
    pollDownloads();
    PresentationFrame result{};
    if (!capturePixels && !ps2_ios_is_active()) {
      return result;
    }
    const bool directTexture = !capturePixels && scale > 1u && presentHiresTexturePipeline;
    id<MTLComputePipelineState> pipe = directTexture
        ? presentHiresTexturePipeline : (scale > 1u ? presentHiresPipeline : presentPipeline);
    if (pipe) {
      encode();
      const bool enable1 = (r.pmode & 0x1ull) != 0ull;
      const bool enable2 = (r.pmode & 0x2ull) != 0ull;
      const bool mmod = ((r.pmode >> 5) & 0x1ull) != 0ull;
      const bool slbg = ((r.pmode >> 7) & 0x1ull) != 0ull;
      const uint32_t alp = static_cast<uint32_t>((r.pmode >> 8) & 0xFFull);
      const bool halfHeightBuffer = (r.smode2 & 0x3ull) == 0x3ull;
      CrtcCircuit circuits[2] = {
          decodeCircuit(enable1, r.dispfb1, r.display1, halfHeightBuffer),
          decodeCircuit(enable2, r.dispfb2, r.display2, halfHeightBuffer)};
      if (circuits[0].enabled && r.hasPreferredSource && r.preferredDestFbp == circuits[0].fbp &&
          (r.preferredSource.fbw != 0u || r.preferredSource.fbp != circuits[0].fbp * 32u)) {
        circuits[0].fbp = r.preferredSource.fbp >> 5u;
        if (r.preferredSource.fbw != 0u) circuits[0].fbw = r.preferredSource.fbw;
        circuits[0].psm = r.preferredSource.psm;
        circuits[0].dbx = 0u;
        circuits[0].dby = 0u;
      }
      if (ensureCpuMode()) {
        return GSCpuBackend::Present(r);
      }
      if (!circuits[0].enabled && !circuits[1].enabled) {
        drain();
        applyScaleChange(requestedScale);
        return result;
      }

      int32_t x0 = INT32_MAX, y0 = INT32_MAX, x1 = INT32_MIN, y1 = INT32_MIN;
      int32_t hstep = INT32_MAX, vstep = INT32_MAX;
      for (const CrtcCircuit &c : circuits) {
        if (!c.enabled)
          continue;
        x0 = std::min(x0, c.dx);
        y0 = std::min(y0, c.dy);
        x1 = std::max(x1, c.dx + c.dw);
        y1 = std::max(y1, c.dy + c.dh);
        hstep = std::min(hstep, c.hdiv);
        vstep = std::min(vstep, c.vdiv);
      }

      const uint32_t width =
          std::min<uint32_t>(
              kMaxPresentationWidth,
              static_cast<uint32_t>((x1 - x0 + hstep - 1) / hstep)) *
          scale;
      const uint32_t height =
          std::min<uint32_t>(
              kMaxPresentationHeight,
              static_cast<uint32_t>((y1 - y0 + vstep - 1) / vstep)) *
          scale;

      if (width > 0 && height > 0) {
        @autoreleasepool {
          PresentSlot &cur = presentSlots[presentIndex];
          if (cur.cmd) {
            if (cur.cmd == last)
              last = nil;
            waitCmd(cur.cmd);
          }
          if (!capturePixels && cur.texture) {
            auto waitStart = std::chrono::steady_clock::now();
            ps2_ios_wait_texture_in_flight((__bridge void *)cur.texture);
            const double elapsedMs =
                std::chrono::duration<double, std::milli>(
                    std::chrono::steady_clock::now() - waitStart)
                    .count();
            waitMs += elapsedMs;
            if (elapsedMs > 0.05) {
              ++waits;
            }
          }

          const size_t bytes = size_t(width) * size_t(height) * 4u;
          const bool allocOk = capturePixels
                                   ? ensurePresentReadback(bytes)
                                   : ensurePresentSlot(cur, bytes, width, height, directTexture);
          if (!allocOk) {
            syncPrivateToHost(0, kPlaneBytes);
            lowerScaleLimit("scanout buffer allocation failed");
            return GSCpuBackend::Present(r);
          }
          if (!commands)
            commands = [queue commandBuffer];
          if (!commands) {
            drain();
            return result;
          }

          auto packCircuit = [](const CrtcCircuit &c, uint32_t out[12]) {
            out[0] = c.enabled ? 1u : 0u;
            out[1] = c.fbp;
            out[2] = c.fbw;
            out[3] = c.psm;
            out[4] = c.dbx;
            out[5] = c.dby;
            out[6] = static_cast<uint32_t>(c.dx);
            out[7] = static_cast<uint32_t>(c.dy);
            out[8] = static_cast<uint32_t>(c.dw);
            out[9] = static_cast<uint32_t>(c.dh);
            out[10] = static_cast<uint32_t>(c.hdiv);
            out[11] = static_cast<uint32_t>(c.vdiv);
          };

          PresentParams pp{};
          pp.out[0] = width;
          pp.out[1] = height;
          pp.out[2] = (static_cast<uint32_t>(x0) & 0xFFFFu) |
                      (static_cast<uint32_t>(y0) << 16u);
          pp.out[3] = static_cast<uint32_t>(hstep) |
                      (static_cast<uint32_t>(vstep) << 16u);
          pp.mode[0] = static_cast<uint32_t>(r.bgcolor & 0xFFFFFFu);
          pp.mode[1] = (slbg ? 1u : 0u) | (mmod ? 2u : 0u);
          pp.mode[2] = alp;
          pp.mode[3] = 0u;
          packCircuit(circuits[0], pp.c1);
          packCircuit(circuits[1], pp.c2);

          if (traceHiresSteps > 0) {
            --traceHiresSteps;
            ps2_ios_perf_log("[metal-gs-2x] Present dispatch %ux%u (hw=%d)\n",
                             width, height, hwEnabled ? 1 : 0);
          }

          id<MTLBuffer> dstBuf = capturePixels ? presentReadbackBuffer : cur.buffer;
          id<MTLComputeCommandEncoder> enc = [commands computeCommandEncoder];
          [enc setComputePipelineState:pipe];
          [enc setBuffer:memory offset:0 atIndex:0];
          [enc setBuffer:swizzle offset:0 atIndex:1];
          if (directTexture)
            [enc setTexture:cur.texture atIndex:0];
          else
            [enc setBuffer:dstBuf offset:0 atIndex:7];
          [enc setBytes:&pp length:sizeof(pp) atIndex:8];
          if (scale > 1u) {
            const HiresScaleArgs scaleArgs{scale, 0u};
            [enc setBytes:&scaleArgs length:sizeof(scaleArgs) atIndex:12];
          }
          [enc dispatchThreadgroups:MTLSizeMake((width + 15u) / 16u,
                                                (height + 15u) / 16u, 1)
              threadsPerThreadgroup:MTLSizeMake(16, 16, 1)];
          [enc endEncoding];

          if (!capturePixels && !directTexture) {
            id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
            [blit copyFromBuffer:cur.buffer
                     sourceOffset:0
                sourceBytesPerRow:width * 4u
              sourceBytesPerImage:bytes
                       sourceSize:MTLSizeMake(width, height, 1)
                        toTexture:cur.texture
                 destinationSlice:0
                 destinationLevel:0
                destinationOrigin:MTLOriginMake(0, 0, 0)];
            [blit endEncoding];
          }

          uint64_t signalVal = 0;
          if (!capturePixels && sharedEvent) {
            signalVal = ++presentEventSeq;
            [commands encodeSignalEvent:sharedEvent value:signalVal];
          }

          commit();
          if (capturePixels) {
            id<MTLCommandBuffer> waitRef = last;
            last = nil;
            waitCmd(waitRef);
          } else {
            cur.cmd = last;
          }
          pollDownloads();

          if (gpuCommandError.exchange(false)) {
            if (hwEnabled) {
              ps2_ios_perf_log(
                  "[metal-gs] hwRaster GPU command error at %ux, falling back to tile compute\n",
                  scale);
              hwRasterReady = false;
              hwEnabled = false;
              drain();
              syncPrivateToHost(0, kPlaneBytes);
              return GSCpuBackend::Present(r);
            }
            if (scale > 1u) {
              lowerScaleLimit("GPU command failed");
              syncPrivateToHost(0, kPlaneBytes);
              return GSCpuBackend::Present(r);
            }
          }

          const uint32_t displayFbp =
              circuits[0].enabled ? circuits[0].fbp : circuits[1].fbp;
          result.width = width;
          result.height = height;
          result.displayFbp = displayFbp;
          result.sourceFbp = displayFbp;
          result.usedPreferred = false;

          if (capturePixels) {
            result.pixels.resize(bytes);
            std::memcpy(result.pixels.data(), presentReadbackBuffer.contents, bytes);
          } else {
            ps2_ios_present_gpu_latch((__bridge void *)cur.texture, width, height, signalVal);
            result.gpuPresented = true;
            ++presentedFrames;
            presentIndex = (presentIndex + 1u) % kPresentSlots;
          }

          if (arenas[arenaIndex].used > 0)
            advanceArena(0);
        }
      } else {
        drain();
      }
    } else {
      syncPrivateToHost(0, kPlaneBytes);
      result = GSCpuBackend::Present(r);
    }

    auto now = std::chrono::steady_clock::now();
    if (now - reportTime >= std::chrono::seconds(3)) {
      const double elapsed = std::chrono::duration<double>(now - reportTime).count();
      ps2_ios_perf_log("[metal-gs] %ux internal (%s), %.1f scanouts/s (%s), "
                       "%u primitives, %u %s, %.1f MiB/s feedback copies, "
                       "%u host waits (%.1f ms total)\n",
                       scale, hwEnabled ? "hw-rog" : "tile-compute",
                       presentedFrames / elapsed, directTexture ? "direct texture" : "buffer",
                       draws, batches,
                       hwEnabled ? "render passes" : "tile dispatches",
                       feedbackBytes / (elapsed * 1024.0 * 1024.0), waits, waitMs);
      reportTime = now;
      draws = batches = waits = 0;
      presentedFrames = 0;
      feedbackBytes = 0;
      waitMs = 0;
    }

    applyScaleChange(requestedScale);
    return result;
  }
};
} // namespace

std::unique_ptr<GSRasterBackend> MakeMetalGsBackend() {
  return std::make_unique<MetalGs>();
}
