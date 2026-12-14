#import <Metal/Metal.h>
#import <QuartzCore/QuartzCore.h>

#include "gs_gl.h"
#include "ios_host.h"
#include "runtime/gs/gs_shared_present.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cstddef>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

extern "C" void *ps2_ios_metal_device();
extern "C" void ps2_ios_present_gpu_latch(void *metalTexture, uint32_t width,
                                          uint32_t height, uint64_t signal);
extern "C" void ps2_ios_wait_texture_in_flight(void *metalTexture);

// Stubs for raylib's optional PNG texture-pack loader referenced by gs_hw_backend.cpp
extern "C" {
struct RlImage {
  void *data;
  int width, height, mipmaps, format;
};
RlImage LoadImage(const char *) { return {nullptr, 0, 0, 0, 0}; }
void UnloadImage(RlImage) {}
void ImageFormat(RlImage *, int) {}
}

namespace {

enum ProgramKind : uint32_t {
  kProgNone = 0,
  kProgMain = 1,
  kProgShuffle = 2,
  kProgPresent = 3,
  kProgClut = 4,
  kProgClear = 5,
};

struct alignas(16) HwUniforms {
  float uInvSize[2];
  float uTexSize[2];
  float uTexDim[2];
  float uRtClamp[2];
  float uRtPx[2];
  float uPxScale;
  float uFix;
  float uZMax;
  float uZAliasMax;
  float uTa0;
  float uTa1;
  float uBlendScale;
  int32_t uReinterp;
  int32_t uDate;
  int32_t uDatm;
  int32_t uSwBlend;
  int32_t uColClamp;
  int32_t uZAlias;
  int32_t uZAliasWrite;
  int32_t uZTex;
  int32_t uIndexed;
  int32_t uLinear;
  int32_t uTme;
  int32_t uFst;
  int32_t uTfx;
  int32_t uTcc;
  int32_t uIip;
  int32_t uAniso;
  int32_t uRtTex24;
  int32_t uAem;
  int32_t uAte;
  int32_t uAtst;
  int32_t uAref;
  int32_t uFailTint;
  int32_t uPass;
  int32_t _pad0;
  int32_t _pad1[3];
  alignas(16) int32_t uAbcd[4];
  alignas(16) int32_t uTexFmt[4];
  alignas(16) int32_t uTexFmt2[4];
  alignas(16) int32_t uRtFmt[4];
  alignas(16) int32_t uRtFmt2[4];
  alignas(16) int32_t uTex0[4];
  alignas(16) int32_t uWrap[4];
};
static_assert(offsetof(HwUniforms, uAbcd) == 176, "HwUniforms layout mismatch with HwGs.metal");
static_assert(sizeof(HwUniforms) == 288, "HwUniforms size mismatch with HwGs.metal");

struct alignas(16) ShuffleUniforms {
  float uInvSize[2];
  float uZMax;
  float uScale;
  int32_t uSrcZ;
  int32_t uHd;
  int32_t _pad[2];
  int32_t uTexa[4];
};

struct alignas(16) PresentUniforms {
  int32_t uSrcOffset[4];
  int32_t uSrcEdge;
  int32_t _pad[3];
};

struct alignas(16) ClearUniforms {
  float color[4];
  float depth;
  float _pad[3];
};

struct MetalBufferObj {
  id<MTLBuffer> buf = nil;
  size_t size = 0;
  void *mappedPtr = nullptr;
};

struct MetalTexObj {
  id<MTLTexture> tex = nil;
  MTLPixelFormat format = MTLPixelFormatRGBA8Unorm;
  uint32_t width = 0;
  uint32_t height = 0;
  uint32_t bytesPerPixel = 4;
  bool isDepth = false;
  bool linear = false;
  bool clampS = false;
  bool clampT = false;
  uint64_t lastUseSeq = 0;
};

struct MetalFboObj {
  uint32_t colorTex = 0;
  uint32_t depthTex = 0;
};

struct MetalShaderObj {
  GSGL::GLenum type = 0;
  std::string source;
};

struct MetalProgramObj {
  ProgramKind kind = kProgNone;
  HwUniforms hw{};
  ShuffleUniforms sh{};
  PresentUniforms pr{};
  // Texture unit bindings stored per program uniform
  int32_t unitTex = 0;
  int32_t unitIdxPal = 1;
  int32_t unitTables = 2;
  int32_t unitRtColor = 3;
  int32_t unitPalette = 4;
  int32_t unitDest = 5;
  int32_t unitSrc = 0;
  int32_t unitCoords = 0;
};

struct MetalSyncObj {
  id<MTLCommandBuffer> cmd = nil;
};

template <typename T> class HandleTable {
public:
  uint32_t alloc() {
    if (!freeIds_.empty()) {
      uint32_t id = freeIds_.back();
      freeIds_.pop_back();
      slots_[id].alive = true;
      slots_[id].val = T{};
      return id;
    }
    if (slots_.empty())
      slots_.resize(1); // ID 0 reserved
    uint32_t id = static_cast<uint32_t>(slots_.size());
    slots_.emplace_back();
    slots_.back().alive = true;
    return id;
  }
  T *find(uint32_t id) {
    if (id == 0 || id >= slots_.size() || !slots_[id].alive)
      return nullptr;
    return &slots_[id].val;
  }
  T &ensure(uint32_t id) {
    if (id >= slots_.size())
      slots_.resize(static_cast<size_t>(id) + 1u);
    slots_[id].alive = true;
    return slots_[id].val;
  }
  void erase(uint32_t id) {
    if (id == 0 || id >= slots_.size() || !slots_[id].alive)
      return;
    slots_[id].val = T{};
    slots_[id].alive = false;
    freeIds_.push_back(id);
  }
  void clear() {
    slots_.clear();
    freeIds_.clear();
  }

private:
  struct Slot {
    T val{};
    bool alive = false;
  };
  std::vector<Slot> slots_;
  std::vector<uint32_t> freeIds_;
};

static bool isSrc1Blend(GSGL::GLenum f) {
  return f == 0x8589u || f == 0x88FBu;
}

struct PipelineKey {
  uint32_t prog = 0;
  uint32_t colorFmt = 0;
  uint32_t depthFmt = 0;
  uint32_t flags = 0; // bit0: blend, bit1: dual, bits 2..5: colorMask
  uint32_t srcRgb = 1, dstRgb = 0, srcA = 1, dstA = 0;
  uint32_t eqRgb = 0x8006, eqA = 0x8006;
  bool operator==(const PipelineKey &o) const {
    return std::memcmp(this, &o, sizeof(*this)) == 0;
  }
};

struct PipelineKeyHash {
  size_t operator()(const PipelineKey &k) const {
    uint64_t h = 14695981039346656037ull;
    const uint8_t *p = reinterpret_cast<const uint8_t *>(&k);
    for (size_t i = 0; i < sizeof(k); ++i) {
      h ^= p[i];
      h *= 1099511628211ull;
    }
    return static_cast<size_t>(h);
  }
};

struct DepthKey {
  bool test = false;
  bool write = false;
  uint32_t func = 0x201;
  bool operator==(const DepthKey &o) const {
    return test == o.test && write == o.write && func == o.func;
  }
};

struct DepthKeyHash {
  size_t operator()(const DepthKey &k) const {
    return (k.func << 2) | (k.test ? 2u : 0u) | (k.write ? 1u : 0u);
  }
};

static MTLBlendFactor toMtlBlend(GSGL::GLenum f) {
  switch (f) {
  case 0:
    return MTLBlendFactorZero;
  case 1:
    return MTLBlendFactorOne;
  case 0x0302:
    return MTLBlendFactorSourceAlpha;
  case 0x0303:
    return MTLBlendFactorOneMinusSourceAlpha;
  case 0x0304:
    return MTLBlendFactorDestinationAlpha;
  case 0x0305:
    return MTLBlendFactorOneMinusDestinationAlpha;
  case 0x8001:
    return MTLBlendFactorBlendColor;
  case 0x8002:
    return MTLBlendFactorOneMinusBlendColor;
  case 0x8589:
    return MTLBlendFactorSource1Alpha;
  case 0x88FB:
    return MTLBlendFactorOneMinusSource1Alpha;
  default:
    return MTLBlendFactorOne;
  }
}

static MTLBlendOperation toMtlEq(GSGL::GLenum eq) {
  switch (eq) {
  case 0x800A:
    return MTLBlendOperationSubtract;
  case 0x800B:
    return MTLBlendOperationReverseSubtract;
  default:
    return MTLBlendOperationAdd;
  }
}

static MTLCompareFunction toMtlDepthFunc(GSGL::GLenum f) {
  switch (f) {
  case 0x200:
    return MTLCompareFunctionNever;
  case 0x201:
    return MTLCompareFunctionLess;
  case 0x202:
    return MTLCompareFunctionEqual;
  case 0x203:
    return MTLCompareFunctionLessEqual;
  case 0x204:
    return MTLCompareFunctionGreater;
  case 0x205:
    return MTLCompareFunctionNotEqual;
  case 0x206:
    return MTLCompareFunctionGreaterEqual;
  case 0x207:
  default:
    return MTLCompareFunctionAlways;
  }
}

struct MetalGlState {
  id<MTLDevice> device = nil;
  id<MTLCommandQueue> queue = nil;
  id<MTLLibrary> library = nil;
  id<MTLCommandBuffer> commands = nil;
  id<MTLRenderCommandEncoder> renc = nil;

  id<MTLFunction> fnMainVs = nil;
  id<MTLFunction> fnMainFs = nil;
  id<MTLFunction> fnMainFsDual = nil;
  id<MTLFunction> fnShuffleVs = nil;
  id<MTLFunction> fnShuffleFs = nil;
  id<MTLFunction> fnPresentVs = nil;
  id<MTLFunction> fnPresentFs = nil;
  id<MTLFunction> fnClutFs = nil;
  id<MTLFunction> fnClearVs = nil;
  id<MTLFunction> fnClearFs = nil;

  id<MTLTexture> dummyFloatTex = nil;
  id<MTLTexture> dummyUintTex = nil;
  id<MTLBuffer> readbackBuf = nil;
  size_t readbackCap = 0;

  std::array<id<MTLSamplerState>, 16> samplers{};
  std::unordered_map<PipelineKey, id<MTLRenderPipelineState>, PipelineKeyHash>
      pipelines;
  std::unordered_map<DepthKey, id<MTLDepthStencilState>, DepthKeyHash>
      depthStates;
  MTLVertexDescriptor *mainVdesc = nil;
  MTLVertexDescriptor *shuffleVdesc = nil;
  bool loggedPsoErr = false;

  uint32_t nextMiscId = 1;
  uint64_t drawSeq = 0;
  std::atomic<uint64_t> completedSeq{0};
  HandleTable<MetalBufferObj> buffers;
  HandleTable<MetalTexObj> textures;
  HandleTable<MetalFboObj> fbos;
  HandleTable<MetalProgramObj> programs;
  std::unordered_map<uint32_t, MetalShaderObj> shaders;
  std::unordered_map<uint32_t, std::vector<uint32_t>> programAttachments;

  // Encoder state cache (reset on endPass)
  id<MTLRenderPipelineState> encPso = nil;
  id<MTLDepthStencilState> encDepth = nil;
  std::array<id<MTLTexture>, 6> encTex{};
  id<MTLSamplerState> encSampler0 = nil;
  id<MTLBuffer> encVbo = nil;
  size_t encVboOff = ~0ull;
  bool encHasBlend = false;
  float encBlend[4]{0, 0, 0, 0};
  bool encHasVp = false;
  int encVp[4]{0, 0, 0, 0};
  bool encHasSc = false;
  int encSc[4]{0, 0, 0, 0};

  // GL state
  uint32_t activeTexUnit = 0;
  std::array<uint32_t, 16> boundTex{};
  uint32_t boundArrayBuf = 0;
  uint32_t boundUnpackBuf = 0;
  uint32_t boundCopyReadBuf = 0;
  uint32_t boundCopyWriteBuf = 0;
  uint32_t boundFbo = 0;
  uint32_t activeFboInPass = 0xFFFFFFFFu;
  uint32_t activeProgram = 0;
  uint32_t vboId = 0;
  size_t vboOffset = 0;
  size_t vboStride = 64;

  bool blendEnable = false;
  bool depthEnable = false;
  bool scissorEnable = false;
  bool depthWrite = true;
  uint32_t depthFunc = 0x201;
  uint32_t srcRgb = 1, dstRgb = 0, srcA = 1, dstA = 0;
  uint32_t eqRgb = 0x8006, eqA = 0x8006;
  float blendColor[4]{0, 0, 0, 0};
  uint8_t colorMask = 0xF;

  int vpX = 0, vpY = 0, vpW = 0, vpH = 0;
  int scX = 0, scY = 0, scW = 0, scH = 0;
  float clearColor[4]{0, 0, 0, 0};
  double clearDepth = 0.0;
  bool pendingClearColor = false;
  bool pendingClearDepth = false;

  // Present ring
  static constexpr unsigned kPresentSlots = 4;
  struct PresentSlot {
    id<MTLTexture> tex = nil;
    uint32_t w = 0, h = 0;
  };
  std::array<PresentSlot, kPresentSlots> presentSlots{};
  unsigned presentIdx = 0;
  uint64_t presentSignal = 0;

  bool init() {
    device = (__bridge id<MTLDevice>)ps2_ios_metal_device();
    if (!device)
      device = MTLCreateSystemDefaultDevice();
    if (!device)
      return false;
    queue = [device newCommandQueue];
    NSError *err = nil;
    NSString *libPath =
        [[NSBundle mainBundle] pathForResource:@"default" ofType:@"metallib"];
    if (libPath) {
      NSURL *url = [NSURL fileURLWithPath:libPath];
      library = [device newLibraryWithURL:url error:&err];
    }
    if (!library)
      library = [device newDefaultLibrary];
    if (!library || !queue)
      return false;

    fnMainVs = [library newFunctionWithName:@"hwMainVs"];
    fnMainFs = [library newFunctionWithName:@"hwMainFs"];
    fnMainFsDual = [library newFunctionWithName:@"hwMainFsDual"];
    fnShuffleVs = [library newFunctionWithName:@"hwShuffleVs"];
    fnShuffleFs = [library newFunctionWithName:@"hwShuffleFs"];
    fnPresentVs = [library newFunctionWithName:@"hwPresentVs"];
    fnPresentFs = [library newFunctionWithName:@"hwPresentFs"];
    fnClutFs = [library newFunctionWithName:@"hwClutFs"];
    fnClearVs = [library newFunctionWithName:@"hwClearVs"];
    fnClearFs = [library newFunctionWithName:@"hwClearFs"];
    if (!fnMainVs || !fnMainFs || !fnMainFsDual || !fnShuffleVs || !fnShuffleFs ||
        !fnPresentVs || !fnPresentFs || !fnClutFs || !fnClearVs || !fnClearFs) {
      ps2_ios_perf_log("[metal-hw] ERROR: missing shader entry point in default.metallib\n");
      return false;
    }

    {
      MTLTextureDescriptor *df = [MTLTextureDescriptor
          texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                       width:1 height:1 mipmapped:NO];
      df.storageMode = MTLStorageModeShared;
      df.usage = MTLTextureUsageShaderRead;
      dummyFloatTex = [device newTextureWithDescriptor:df];
      uint32_t zero = 0;
      if (dummyFloatTex)
        [dummyFloatTex replaceRegion:MTLRegionMake2D(0, 0, 1, 1)
                         mipmapLevel:0 withBytes:&zero bytesPerRow:4];

      MTLTextureDescriptor *du = [MTLTextureDescriptor
          texture2DDescriptorWithPixelFormat:MTLPixelFormatR16Uint
                                       width:1 height:1 mipmapped:NO];
      du.storageMode = MTLStorageModeShared;
      du.usage = MTLTextureUsageShaderRead;
      dummyUintTex = [device newTextureWithDescriptor:du];
      uint16_t zero16 = 0;
      if (dummyUintTex)
        [dummyUintTex replaceRegion:MTLRegionMake2D(0, 0, 1, 1)
                        mipmapLevel:0 withBytes:&zero16 bytesPerRow:2];
    }

    for (uint32_t i = 0; i < 16; ++i) {
      MTLSamplerDescriptor *sd = [[MTLSamplerDescriptor alloc] init];
      const bool lin = (i & 1u) != 0u;
      const bool cs = (i & 2u) != 0u;
      const bool ct = (i & 4u) != 0u;
      sd.minFilter = lin ? MTLSamplerMinMagFilterLinear
                         : MTLSamplerMinMagFilterNearest;
      sd.magFilter = lin ? MTLSamplerMinMagFilterLinear
                         : MTLSamplerMinMagFilterNearest;
      sd.mipFilter = MTLSamplerMipFilterNotMipmapped;
      sd.sAddressMode =
          cs ? MTLSamplerAddressModeClampToEdge : MTLSamplerAddressModeRepeat;
      sd.tAddressMode =
          ct ? MTLSamplerAddressModeClampToEdge : MTLSamplerAddressModeRepeat;
      samplers[i] = [device newSamplerStateWithDescriptor:sd];
    }

    mainVdesc = [[MTLVertexDescriptor alloc] init];
    // HwVertex: x,y(0), z(8), r,g,b,a(12), s,t,q(28), u,v(40), cu0..cv1(48)
    mainVdesc.attributes[0].format = MTLVertexFormatFloat2;
    mainVdesc.attributes[0].offset = 0;
    mainVdesc.attributes[0].bufferIndex = 0;
    mainVdesc.attributes[1].format = MTLVertexFormatFloat;
    mainVdesc.attributes[1].offset = 8;
    mainVdesc.attributes[1].bufferIndex = 0;
    mainVdesc.attributes[2].format = MTLVertexFormatFloat4;
    mainVdesc.attributes[2].offset = 12;
    mainVdesc.attributes[2].bufferIndex = 0;
    mainVdesc.attributes[3].format = MTLVertexFormatFloat3;
    mainVdesc.attributes[3].offset = 28;
    mainVdesc.attributes[3].bufferIndex = 0;
    mainVdesc.attributes[4].format = MTLVertexFormatFloat2;
    mainVdesc.attributes[4].offset = 40;
    mainVdesc.attributes[4].bufferIndex = 0;
    mainVdesc.attributes[5].format = MTLVertexFormatFloat4;
    mainVdesc.attributes[5].offset = 48;
    mainVdesc.attributes[5].bufferIndex = 0;
    mainVdesc.layouts[0].stride = 64;

    shuffleVdesc = [[MTLVertexDescriptor alloc] init];
    // ShuffleVertex: x,y(0), ox,oy(8), hs(16)
    shuffleVdesc.attributes[0].format = MTLVertexFormatFloat2;
    shuffleVdesc.attributes[0].offset = 0;
    shuffleVdesc.attributes[0].bufferIndex = 0;
    shuffleVdesc.attributes[1].format = MTLVertexFormatFloat2;
    shuffleVdesc.attributes[1].offset = 8;
    shuffleVdesc.attributes[1].bufferIndex = 0;
    shuffleVdesc.attributes[2].format = MTLVertexFormatFloat;
    shuffleVdesc.attributes[2].offset = 16;
    shuffleVdesc.attributes[2].bufferIndex = 0;
    shuffleVdesc.layouts[0].stride = 20;

    return true;
  }

  void resetEncoderCache() {
    encPso = nil;
    encDepth = nil;
    encTex.fill(nil);
    encSampler0 = nil;
    encVbo = nil;
    encVboOff = ~0ull;
    encHasBlend = false;
    encHasVp = false;
    encHasSc = false;
  }

  void endPass() {
    if (renc) {
      [renc endEncoding];
      renc = nil;
    }
    activeFboInPass = 0xFFFFFFFFu;
    resetEncoderCache();
  }

  id<MTLCommandBuffer> ensureCmd() {
    if (!commands)
      commands = [queue commandBuffer];
    return commands;
  }

  id<MTLCommandBuffer> commitCmd() {
    endPass();
    if (!commands)
      return nil;
    id<MTLCommandBuffer> cb = commands;
    const uint64_t seq = drawSeq;
    [cb addCompletedHandler:^(id<MTLCommandBuffer>) {
      uint64_t prev = completedSeq.load(std::memory_order_relaxed);
      while (prev < seq &&
             !completedSeq.compare_exchange_weak(prev, seq,
                                                 std::memory_order_release)) {
      }
    }];
    [cb commit];
    commands = nil;
    return cb;
  }

  id<MTLRenderPipelineState> getPipeline(ProgramKind kind,
                                         MTLPixelFormat colorFmt,
                                         MTLPixelFormat depthFmt) {
    const bool dual =
        (kind == kProgMain) && blendEnable &&
        (isSrc1Blend(srcRgb) || isSrc1Blend(dstRgb) || isSrc1Blend(srcA) ||
         isSrc1Blend(dstA));
    const uint32_t flags = (blendEnable ? 1u : 0u) | (dual ? 2u : 0u) |
                           (static_cast<uint32_t>(colorMask & 0xFu) << 2u);
    PipelineKey key{static_cast<uint32_t>(kind),
                    static_cast<uint32_t>(colorFmt),
                    static_cast<uint32_t>(depthFmt),
                    flags,
                    srcRgb,
                    dstRgb,
                    srcA,
                    dstA,
                    eqRgb,
                    eqA};
    auto it = pipelines.find(key);
    if (it != pipelines.end())
      return it->second;

    MTLRenderPipelineDescriptor *desc =
        [[MTLRenderPipelineDescriptor alloc] init];
    if (kind == kProgMain) {
      desc.vertexFunction = fnMainVs;
      desc.fragmentFunction = dual ? fnMainFsDual : fnMainFs;
      desc.vertexDescriptor = mainVdesc;
    } else if (kind == kProgShuffle) {
      desc.vertexFunction = fnShuffleVs;
      desc.fragmentFunction = fnShuffleFs;
      desc.vertexDescriptor = shuffleVdesc;
    } else if (kind == kProgPresent) {
      desc.vertexFunction = fnPresentVs;
      desc.fragmentFunction = fnPresentFs;
    } else if (kind == kProgClear) {
      desc.vertexFunction = fnClearVs;
      desc.fragmentFunction = fnClearFs;
    } else {
      desc.vertexFunction = fnPresentVs;
      desc.fragmentFunction = fnClutFs;
    }

    MTLRenderPipelineColorAttachmentDescriptor *ca = desc.colorAttachments[0];
    ca.pixelFormat = colorFmt;
    ca.blendingEnabled = blendEnable;
    ca.sourceRGBBlendFactor = toMtlBlend(srcRgb);
    ca.destinationRGBBlendFactor = toMtlBlend(dstRgb);
    ca.rgbBlendOperation = toMtlEq(eqRgb);
    ca.sourceAlphaBlendFactor = toMtlBlend(srcA);
    ca.destinationAlphaBlendFactor = toMtlBlend(dstA);
    ca.alphaBlendOperation = toMtlEq(eqA);
    MTLColorWriteMask mask = MTLColorWriteMaskNone;
    if (colorMask & 1)
      mask |= MTLColorWriteMaskRed;
    if (colorMask & 2)
      mask |= MTLColorWriteMaskGreen;
    if (colorMask & 4)
      mask |= MTLColorWriteMaskBlue;
    if (colorMask & 8)
      mask |= MTLColorWriteMaskAlpha;
    ca.writeMask = mask;
    desc.depthAttachmentPixelFormat = depthFmt;

    NSError *err = nil;
    id<MTLRenderPipelineState> pso =
        [device newRenderPipelineStateWithDescriptor:desc error:&err];
    if (!pso && !loggedPsoErr) {
      loggedPsoErr = true;
      ps2_ios_perf_log("[metal-hw] PSO error (kind=%u dual=%d blend=%d): %s\n",
                       static_cast<unsigned>(kind), dual ? 1 : 0,
                       blendEnable ? 1 : 0,
                       err ? err.localizedDescription.UTF8String : "unknown");
    }
    pipelines.emplace(key, pso);
    return pso;
  }

  id<MTLDepthStencilState> getDepthState(bool hasDepth) {
    DepthKey key{hasDepth && depthEnable, hasDepth && depthWrite,
                 hasDepth ? depthFunc : 0x207u};
    auto it = depthStates.find(key);
    if (it != depthStates.end())
      return it->second;
    MTLDepthStencilDescriptor *dd = [[MTLDepthStencilDescriptor alloc] init];
    dd.depthCompareFunction =
        key.test ? toMtlDepthFunc(key.func) : MTLCompareFunctionAlways;
    dd.depthWriteEnabled = key.write;
    id<MTLDepthStencilState> ds = [device newDepthStencilStateWithDescriptor:dd];
    depthStates.emplace(key, ds);
    return ds;
  }

  void ensureRenderPass() {
    auto *fbo = fbos.find(boundFbo);
    if (!fbo)
      return;
    auto *ctex = textures.find(fbo->colorTex);
    if (!ctex || !ctex->tex)
      return;

    if (renc && activeFboInPass == boundFbo && !pendingClearColor &&
        !pendingClearDepth)
      return;

    endPass();
    ensureCmd();
    MTLRenderPassDescriptor *rpd =
        [MTLRenderPassDescriptor renderPassDescriptor];
    rpd.colorAttachments[0].texture = ctex->tex;
    rpd.colorAttachments[0].loadAction =
        pendingClearColor ? MTLLoadActionClear : MTLLoadActionLoad;
    rpd.colorAttachments[0].storeAction = MTLStoreActionStore;
    if (pendingClearColor) {
      rpd.colorAttachments[0].clearColor =
          MTLClearColorMake(clearColor[0], clearColor[1], clearColor[2],
                            clearColor[3]);
      pendingClearColor = false;
    }
    if (fbo->depthTex != 0) {
      auto *dtex = textures.find(fbo->depthTex);
      if (dtex && dtex->tex) {
        rpd.depthAttachment.texture = dtex->tex;
        rpd.depthAttachment.loadAction =
            pendingClearDepth ? MTLLoadActionClear : MTLLoadActionLoad;
        rpd.depthAttachment.storeAction = MTLStoreActionStore;
        if (pendingClearDepth) {
          rpd.depthAttachment.clearDepth = clearDepth;
          pendingClearDepth = false;
        }
      }
    }
    pendingClearDepth = false;
    renc = [commands renderCommandEncoderWithDescriptor:rpd];
    activeFboInPass = boundFbo;
    resetEncoderCache();
  }

  void bindTexSlot(id<MTLRenderCommandEncoder> enc, uint32_t slot,
                   int32_t unit, bool isUintSlot = false) {
    id<MTLTexture> tex = isUintSlot ? dummyUintTex : dummyFloatTex;
    id<MTLSamplerState> samp = samplers[0];
    if (unit >= 0 && unit < 16) {
      uint32_t tid = boundTex[unit];
      if (auto *t = textures.find(tid); t && t->tex) {
        t->lastUseSeq = ++drawSeq;
        tex = t->tex;
        if (slot == 0) {
          uint32_t sIdx = (t->linear ? 1u : 0u) |
                          (t->clampS ? 2u : 0u) |
                          (t->clampT ? 4u : 0u);
          samp = samplers[sIdx];
        }
      }
    }
    if (slot < encTex.size() && encTex[slot] != tex) {
      [enc setFragmentTexture:tex atIndex:slot];
      encTex[slot] = tex;
    }
    if (slot == 0 && encSampler0 != samp) {
      [enc setFragmentSamplerState:samp atIndex:0];
      encSampler0 = samp;
    }
  }
};

static MetalGlState *g_gl = nullptr;

// Uniform location encoding: (programKind << 12) | fieldId
enum UniformId : int32_t {
  uInvSize = 1,
  uTex,
  uTexSize,
  uTexDim,
  uRtClamp,
  uRtPx,
  uPxScale,
  uFix,
  uZMax,
  uZAliasMax,
  uTa0,
  uTa1,
  uBlendScale,
  uReinterp,
  uDate,
  uDatm,
  uSwBlend,
  uColClamp,
  uZAlias,
  uZAliasWrite,
  uZTex,
  uIndexed,
  uLinear,
  uTme,
  uFst,
  uTfx,
  uTcc,
  uIip,
  uAniso,
  uRtTex24,
  uAem,
  uAte,
  uAtst,
  uAref,
  uFailTint,
  uPass,
  uAbcd,
  uTexFmt,
  uTexFmt2,
  uRtFmt,
  uRtFmt2,
  uTex0,
  uWrap,
  uTables,
  uRtColor,
  uPalette,
  uIdxPalette,
  uDest,
  uSrc,
  uSrcZ,
  uHd,
  uScale,
  uTexa,
  uSrcOffset,
  uSrcEdge,
  uCoords,
};

static GSGL::GLint glGetUniformLocation(GSGL::GLuint prog,
                                        const GSGL::GLchar *name) {
  if (!name)
    return -1;
  auto match = [&](const char *s, int32_t id) -> int32_t {
    return std::strcmp(name, s) == 0 ? id : -1;
  };
  static const struct {
    const char *n;
    int32_t id;
  } kMap[] = {
      {"uInvSize", uInvSize},     {"uTex", uTex},
      {"uTexSize", uTexSize},     {"uTexDim", uTexDim},
      {"uRtClamp", uRtClamp},     {"uRtPx", uRtPx},
      {"uPxScale", uPxScale},     {"uFix", uFix},
      {"uZMax", uZMax},           {"uZAliasMax", uZAliasMax},
      {"uTa0", uTa0},             {"uTa1", uTa1},
      {"uBlendScale", uBlendScale}, {"uReinterp", uReinterp},
      {"uDate", uDate},           {"uDatm", uDatm},
      {"uSwBlend", uSwBlend},     {"uColClamp", uColClamp},
      {"uZAlias", uZAlias},       {"uZAliasWrite", uZAliasWrite},
      {"uZTex", uZTex},           {"uIndexed", uIndexed},
      {"uLinear", uLinear},       {"uTme", uTme},
      {"uFst", uFst},             {"uTfx", uTfx},
      {"uTcc", uTcc},             {"uIip", uIip},
      {"uAniso", uAniso},         {"uRtTex24", uRtTex24},
      {"uAem", uAem},             {"uAte", uAte},
      {"uAtst", uAtst},           {"uAref", uAref},
      {"uFailTint", uFailTint},   {"uPass", uPass},
      {"uAbcd", uAbcd},           {"uTexFmt", uTexFmt},
      {"uTexFmt2", uTexFmt2},     {"uRtFmt", uRtFmt},
      {"uRtFmt2", uRtFmt2},       {"uTex0", uTex0},
      {"uWrap", uWrap},           {"uTables", uTables},
      {"uRtColor", uRtColor},     {"uPalette", uPalette},
      {"uIdxPalette", uIdxPalette}, {"uDest", uDest},
      {"uSrc", uSrc},             {"uSrcZ", uSrcZ},
      {"uHd", uHd},               {"uScale", uScale},
      {"uTexa", uTexa},           {"uSrcOffset", uSrcOffset},
      {"uSrcEdge", uSrcEdge},     {"uCoords", uCoords},
  };
  for (const auto &e : kMap) {
    if (match(e.n, e.id) >= 0)
      return (static_cast<int32_t>(prog) << 12) | e.id;
  }
  return -1;
}

static void glGenBuffers(GSGL::GLsizei n, GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    ids[i] = g_gl->buffers.alloc();
}
static void glDeleteBuffers(GSGL::GLsizei n, const GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    g_gl->buffers.erase(ids[i]);
}
static void glBindBuffer(GSGL::GLenum target, GSGL::GLuint id) {
  if (target == 0x8892)
    g_gl->boundArrayBuf = id;
  else if (target == GSGL::kPixelUnpackBuffer)
    g_gl->boundUnpackBuf = id;
  else if (target == GSGL::kCopyReadBuffer)
    g_gl->boundCopyReadBuf = id;
  else if (target == GSGL::kCopyWriteBuffer)
    g_gl->boundCopyWriteBuf = id;
}
static void glBufferData(GSGL::GLenum target, GSGL::GLsizeiptr size,
                         const void *data, GSGL::GLenum) {
  uint32_t id = (target == 0x8892) ? g_gl->boundArrayBuf : g_gl->boundUnpackBuf;
  auto *b = g_gl->buffers.find(id);
  if (!b)
    b = &g_gl->buffers.ensure(id);
  if (size > 0) {
    b->buf = [g_gl->device
        newBufferWithLength:static_cast<NSUInteger>(size)
                    options:MTLResourceStorageModeShared];
    b->size = static_cast<size_t>(size);
    if (data && b->buf)
      std::memcpy(b->buf.contents, data, b->size);
  }
}
static void glBufferStorage(GSGL::GLenum target, GSGL::GLsizeiptr size,
                            const void *data, GSGL::GLbitfield) {
  glBufferData(target, size, data, 0);
}
static void glBufferSubData(GSGL::GLenum target, GSGL::GLintptr off,
                            GSGL::GLsizeiptr size, const void *data) {
  uint32_t id = (target == 0x8892) ? g_gl->boundArrayBuf : g_gl->boundUnpackBuf;
  auto *b = g_gl->buffers.find(id);
  if (b && b->buf && data && size > 0)
    std::memcpy(static_cast<uint8_t *>(b->buf.contents) + off, data,
                static_cast<size_t>(size));
}
static void *glMapBufferRange(GSGL::GLenum target, GSGL::GLintptr off,
                              GSGL::GLsizeiptr, GSGL::GLbitfield) {
  uint32_t id = (target == 0x8892) ? g_gl->boundArrayBuf : g_gl->boundUnpackBuf;
  auto *b = g_gl->buffers.find(id);
  if (!b || !b->buf)
    return nullptr;
  return static_cast<uint8_t *>(b->buf.contents) + off;
}
static GSGL::GLboolean glUnmapBuffer(GSGL::GLenum) { return 1; }

static void glGenTextures(GSGL::GLsizei n, GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    ids[i] = g_gl->textures.alloc();
}
static void glDeleteTextures(GSGL::GLsizei n, const GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    g_gl->textures.erase(ids[i]);
}
static void glActiveTexture(GSGL::GLenum unit) {
  if (unit >= 0x84C0u && unit < 0x84D0u)
    g_gl->activeTexUnit = unit - 0x84C0u;
}
static void glBindTexture(GSGL::GLenum, GSGL::GLuint id) {
  g_gl->boundTex[g_gl->activeTexUnit] = id;
}
static void glTexParameteri(GSGL::GLenum, GSGL::GLenum pname, GSGL::GLint param) {
  auto *t = g_gl->textures.find(g_gl->boundTex[g_gl->activeTexUnit]);
  if (!t)
    return;
  if (pname == GSGL::kTextureMinFilter || pname == GSGL::kTextureMagFilter)
    t->linear = (param == GSGL::kLinear || param == 0x2703);
  else if (pname == GSGL::kTextureWrapS)
    t->clampS = (param == GSGL::kClampToEdge);
  else if (pname == GSGL::kTextureWrapT)
    t->clampT = (param == GSGL::kClampToEdge);
}
static void uploadTextureRegion(MetalTexObj &t, uint32_t x, uint32_t y,
                                uint32_t w, uint32_t h, const void *data) {
  const size_t rowBytes = static_cast<size_t>(w) * t.bytesPerPixel;
  const size_t totalBytes = rowBytes * h;
  const bool gpuInFlight =
      t.lastUseSeq > g_gl->completedSeq.load(std::memory_order_acquire);
  if (t.tex.storageMode == MTLStorageModePrivate || gpuInFlight) {
    // Queue a GPU blit so uncommitted/in-flight draws still read previous contents.
    g_gl->endPass();
    g_gl->ensureCmd();
    id<MTLBuffer> stage = [g_gl->device
        newBufferWithBytes:data
                    length:totalBytes
                   options:MTLResourceStorageModeShared];
    id<MTLBlitCommandEncoder> blit = [g_gl->commands blitCommandEncoder];
    if (blit && stage) {
      [blit copyFromBuffer:stage
                 sourceOffset:0
            sourceBytesPerRow:rowBytes
          sourceBytesPerImage:totalBytes
                   sourceSize:MTLSizeMake(w, h, 1)
                    toTexture:t.tex
             destinationSlice:0
             destinationLevel:0
            destinationOrigin:MTLOriginMake(x, y, 0)];
      [blit endEncoding];
    }
    return;
  }
  [t.tex replaceRegion:MTLRegionMake2D(x, y, w, h)
           mipmapLevel:0
             withBytes:data
           bytesPerRow:rowBytes];
}
static void glTexImage2D(GSGL::GLenum, GSGL::GLint, GSGL::GLint internalFmt,
                         GSGL::GLsizei w, GSGL::GLsizei h, GSGL::GLint,
                         GSGL::GLenum, GSGL::GLenum, const void *data) {
  const uint32_t tid = g_gl->boundTex[g_gl->activeTexUnit];
  auto *t = g_gl->textures.find(tid);
  if (!t)
    t = &g_gl->textures.ensure(tid);
  if (w <= 0 || h <= 0)
    return;
  MTLPixelFormat fmt = MTLPixelFormatRGBA8Unorm;
  uint32_t bpp = 4;
  bool depth = false;
  if (internalFmt == 0x8229) {
    fmt = MTLPixelFormatR8Unorm;
    bpp = 1;
  } else if (internalFmt == 0x8234) {
    fmt = MTLPixelFormatR16Uint;
    bpp = 2;
  } else if (internalFmt == 0x823A) {
    fmt = MTLPixelFormatRG16Uint;
    bpp = 4;
  } else if (internalFmt == static_cast<GSGL::GLint>(0x8CAC)) {
    fmt = MTLPixelFormatDepth32Float;
    bpp = 4;
    depth = true;
  }

  MTLTextureDescriptor *td =
      [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:fmt
                                                         width:static_cast<NSUInteger>(w)
                                                        height:static_cast<NSUInteger>(h)
                                                     mipmapped:NO];
  // 1-pixel-tall targets (paletteTex/clutTex/clutCoordTex) stay Shared so CPU writes & readbacks work directly.
  const bool rtUsage = (data == nullptr && (fmt == MTLPixelFormatRGBA8Unorm || depth));
  const bool usePrivate = rtUsage && h > 1;
  td.storageMode = usePrivate ? MTLStorageModePrivate : MTLStorageModeShared;
  td.usage = MTLTextureUsageShaderRead |
             (rtUsage ? MTLTextureUsageRenderTarget : 0u);
  t->tex = [g_gl->device newTextureWithDescriptor:td];
  t->format = fmt;
  t->width = static_cast<uint32_t>(w);
  t->height = static_cast<uint32_t>(h);
  t->bytesPerPixel = bpp;
  t->isDepth = depth;
  t->lastUseSeq = 0;
  if (data && !usePrivate && t->tex) {
    [t->tex replaceRegion:MTLRegionMake2D(0, 0, t->width, t->height)
              mipmapLevel:0
                withBytes:data
              bytesPerRow:static_cast<NSUInteger>(t->width * bpp)];
  }
}
static void glTexSubImage2D(GSGL::GLenum, GSGL::GLint, GSGL::GLint x,
                            GSGL::GLint y, GSGL::GLsizei w, GSGL::GLsizei h,
                            GSGL::GLenum, GSGL::GLenum, const void *data) {
  auto *t = g_gl->textures.find(g_gl->boundTex[g_gl->activeTexUnit]);
  if (!t || !t->tex || !data || w <= 0 || h <= 0)
    return;
  uploadTextureRegion(*t, static_cast<uint32_t>(x), static_cast<uint32_t>(y),
                      static_cast<uint32_t>(w), static_cast<uint32_t>(h), data);
}
static void glGenerateMipmap(GSGL::GLenum) {}
static void glPixelStorei(GSGL::GLenum, GSGL::GLint) {}

static void glGenFramebuffers(GSGL::GLsizei n, GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    ids[i] = g_gl->fbos.alloc();
}
static void glDeleteFramebuffers(GSGL::GLsizei n, const GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i) {
    if (ids[i] == g_gl->boundFbo || ids[i] == g_gl->activeFboInPass)
      g_gl->endPass();
    g_gl->fbos.erase(ids[i]);
  }
}
static void glBindFramebuffer(GSGL::GLenum, GSGL::GLuint id) {
  if (g_gl->boundFbo != id) {
    g_gl->endPass();
    g_gl->boundFbo = id;
  }
}
static void glFramebufferTexture2D(GSGL::GLenum, GSGL::GLenum attachment,
                                   GSGL::GLenum, GSGL::GLuint tex, GSGL::GLint) {
  if (g_gl->activeFboInPass == g_gl->boundFbo)
    g_gl->endPass();
  auto *f = g_gl->fbos.find(g_gl->boundFbo);
  if (!f)
    f = &g_gl->fbos.ensure(g_gl->boundFbo);
  if (attachment == 0x8CE0)
    f->colorTex = tex;
  else if (attachment == 0x8D00)
    f->depthTex = tex;
}
static void glDrawBuffers(GSGL::GLsizei, const GSGL::GLenum *) {}

static GSGL::GLuint glCreateShader(GSGL::GLenum type) {
  uint32_t id = g_gl->nextMiscId++;
  g_gl->shaders[id] = {type, {}};
  return id;
}
static void glShaderSource(GSGL::GLuint id, GSGL::GLsizei count,
                           const GSGL::GLchar *const *str,
                           const GSGL::GLint *len) {
  auto &s = g_gl->shaders[id];
  s.source.clear();
  for (int i = 0; i < count; ++i) {
    if (!str[i])
      continue;
    if (len && len[i] >= 0)
      s.source.append(str[i], static_cast<size_t>(len[i]));
    else
      s.source.append(str[i]);
  }
}
static void glCompileShader(GSGL::GLuint) {}
static void glGetShaderiv(GSGL::GLuint, GSGL::GLenum pname, GSGL::GLint *out) {
  if (out)
    *out = (pname == GSGL::kCompileStatus) ? 1 : 0;
}
static void glGetShaderInfoLog(GSGL::GLuint, GSGL::GLsizei, GSGL::GLsizei *len,
                               GSGL::GLchar *) {
  if (len)
    *len = 0;
}
static void glDeleteShader(GSGL::GLuint id) { g_gl->shaders.erase(id); }

static GSGL::GLuint glCreateProgram() {
  return g_gl->programs.alloc();
}
static void glAttachShader(GSGL::GLuint prog, GSGL::GLuint sh) {
  g_gl->programAttachments[prog].push_back(sh);
}
static void glLinkProgram(GSGL::GLuint prog) {
  auto *p = g_gl->programs.find(prog);
  if (!p)
    return;
  p->kind = kProgMain;
  for (uint32_t sid : g_gl->programAttachments[prog]) {
    auto it = g_gl->shaders.find(sid);
    if (it == g_gl->shaders.end())
      continue;
    if (it->second.source.find("uSrcOffset") != std::string::npos)
      p->kind = kProgPresent;
    else if (it->second.source.find("uCoords") != std::string::npos)
      p->kind = kProgClut;
    else if (it->second.source.find("uSrcZ") != std::string::npos)
      p->kind = kProgShuffle;
  }
}
static void glGetProgramiv(GSGL::GLuint, GSGL::GLenum pname, GSGL::GLint *out) {
  if (out)
    *out = (pname == GSGL::kLinkStatus) ? 1 : 0;
}
static void glGetProgramInfoLog(GSGL::GLuint, GSGL::GLsizei, GSGL::GLsizei *len,
                                GSGL::GLchar *) {
  if (len)
    *len = 0;
}
static void glDeleteProgram(GSGL::GLuint id) {
  g_gl->programs.erase(id);
  g_gl->programAttachments.erase(id);
}
static void glUseProgram(GSGL::GLuint id) { g_gl->activeProgram = id; }

static void glUniform1i(GSGL::GLint loc, GSGL::GLint v) {
  if (loc < 0)
    return;
  uint32_t pid = static_cast<uint32_t>(loc >> 12);
  int32_t fid = loc & 0xFFF;
  auto *pPtr = g_gl->programs.find(pid);
  if (!pPtr)
    return;
  auto &p = *pPtr;
  switch (fid) {
  case uTex: p.unitTex = v; break;
  case uIdxPalette: p.unitIdxPal = v; break;
  case uTables: p.unitTables = v; break;
  case uRtColor: p.unitRtColor = v; break;
  case uPalette: p.unitPalette = v; break;
  case uDest: p.unitDest = v; break;
  case uSrc: p.unitSrc = v; break;
  case uCoords: p.unitCoords = v; break;
  case uReinterp: p.hw.uReinterp = v; break;
  case uDate: p.hw.uDate = v; break;
  case uDatm: p.hw.uDatm = v; break;
  case uSwBlend: p.hw.uSwBlend = v; break;
  case uColClamp: p.hw.uColClamp = v; break;
  case uZAlias: p.hw.uZAlias = v; break;
  case uZAliasWrite: p.hw.uZAliasWrite = v; break;
  case uZTex: p.hw.uZTex = v; break;
  case uIndexed: p.hw.uIndexed = v; break;
  case uLinear: p.hw.uLinear = v; break;
  case uTme: p.hw.uTme = v; break;
  case uFst: p.hw.uFst = v; break;
  case uTfx: p.hw.uTfx = v; break;
  case uTcc: p.hw.uTcc = v; break;
  case uIip: p.hw.uIip = v; break;
  case uAniso: p.hw.uAniso = v; break;
  case uRtTex24: p.hw.uRtTex24 = v; break;
  case uAem: p.hw.uAem = v; break;
  case uAte: p.hw.uAte = v; break;
  case uAtst: p.hw.uAtst = v; break;
  case uAref: p.hw.uAref = v; break;
  case uFailTint: p.hw.uFailTint = v; break;
  case uPass: p.hw.uPass = v; break;
  case uSrcZ: p.sh.uSrcZ = v; break;
  case uHd: p.sh.uHd = v; break;
  case uSrcEdge: p.pr.uSrcEdge = v; break;
  }
}

static void glUniform1f(GSGL::GLint loc, float v) {
  if (loc < 0)
    return;
  uint32_t pid = static_cast<uint32_t>(loc >> 12);
  int32_t fid = loc & 0xFFF;
  auto *pPtr = g_gl->programs.find(pid);
  if (!pPtr)
    return;
  auto &p = *pPtr;
  switch (fid) {
  case uPxScale: p.hw.uPxScale = v; break;
  case uFix: p.hw.uFix = v; break;
  case uZMax: p.hw.uZMax = v; p.sh.uZMax = v; break;
  case uZAliasMax: p.hw.uZAliasMax = v; break;
  case uTa0: p.hw.uTa0 = v; break;
  case uTa1: p.hw.uTa1 = v; break;
  case uBlendScale: p.hw.uBlendScale = v; break;
  case uScale: p.sh.uScale = v; break;
  }
}

static void glUniform2f(GSGL::GLint loc, float x, float y) {
  if (loc < 0)
    return;
  uint32_t pid = static_cast<uint32_t>(loc >> 12);
  int32_t fid = loc & 0xFFF;
  auto *pPtr = g_gl->programs.find(pid);
  if (!pPtr)
    return;
  auto &p = *pPtr;
  switch (fid) {
  case uInvSize:
    p.hw.uInvSize[0] = x; p.hw.uInvSize[1] = y;
    p.sh.uInvSize[0] = x; p.sh.uInvSize[1] = y;
    break;
  case uTexSize: p.hw.uTexSize[0] = x; p.hw.uTexSize[1] = y; break;
  case uTexDim: p.hw.uTexDim[0] = x; p.hw.uTexDim[1] = y; break;
  case uRtClamp: p.hw.uRtClamp[0] = x; p.hw.uRtClamp[1] = y; break;
  case uRtPx: p.hw.uRtPx[0] = x; p.hw.uRtPx[1] = y; break;
  }
}

static void glUniform4i(GSGL::GLint loc, GSGL::GLint a, GSGL::GLint b,
                        GSGL::GLint c, GSGL::GLint d) {
  if (loc < 0)
    return;
  uint32_t pid = static_cast<uint32_t>(loc >> 12);
  int32_t fid = loc & 0xFFF;
  auto *pPtr = g_gl->programs.find(pid);
  if (!pPtr)
    return;
  auto &p = *pPtr;
  int32_t *dst = nullptr;
  switch (fid) {
  case uAbcd: dst = p.hw.uAbcd; break;
  case uTexFmt: dst = p.hw.uTexFmt; break;
  case uTexFmt2: dst = p.hw.uTexFmt2; break;
  case uRtFmt: dst = p.hw.uRtFmt; break;
  case uRtFmt2: dst = p.hw.uRtFmt2; break;
  case uTex0: dst = p.hw.uTex0; break;
  case uWrap: dst = p.hw.uWrap; break;
  case uTexa: dst = p.sh.uTexa; break;
  case uSrcOffset: dst = p.pr.uSrcOffset; break;
  }
  if (dst) {
    dst[0] = a; dst[1] = b; dst[2] = c; dst[3] = d;
  }
}

static void glGenVertexArrays(GSGL::GLsizei n, GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    ids[i] = g_gl->nextMiscId++;
}
static void glDeleteVertexArrays(GSGL::GLsizei, const GSGL::GLuint *) {}
static void glBindVertexArray(GSGL::GLuint) {}
static void glBindVertexBuffer(GSGL::GLuint, GSGL::GLuint buf,
                               GSGL::GLintptr off, GSGL::GLsizei stride) {
  g_gl->vboId = buf;
  g_gl->vboOffset = static_cast<size_t>(off);
  g_gl->vboStride = static_cast<size_t>(stride);
}
static void glVertexAttribFormat(GSGL::GLuint, GSGL::GLint, GSGL::GLenum,
                                 GSGL::GLboolean, GSGL::GLuint) {}
static void glVertexAttribBinding(GSGL::GLuint, GSGL::GLuint) {}
static void glVertexAttribPointer(GSGL::GLuint idx, GSGL::GLint, GSGL::GLenum,
                                  GSGL::GLboolean, GSGL::GLsizei stride,
                                  const void *) {
  if (idx == 0) {
    g_gl->vboId = g_gl->boundArrayBuf;
    g_gl->vboOffset = 0;
    g_gl->vboStride = static_cast<size_t>(stride);
  }
}
static void glEnableVertexAttribArray(GSGL::GLuint) {}

static void glEnable(GSGL::GLenum cap) {
  if (cap == 0x0BE2) g_gl->blendEnable = true;
  else if (cap == 0x0B71) g_gl->depthEnable = true;
  else if (cap == 0x0C11) g_gl->scissorEnable = true;
}
static void glDisable(GSGL::GLenum cap) {
  if (cap == 0x0BE2) g_gl->blendEnable = false;
  else if (cap == 0x0B71) g_gl->depthEnable = false;
  else if (cap == 0x0C11) g_gl->scissorEnable = false;
}
static void glBlendFuncSeparate(GSGL::GLenum sr, GSGL::GLenum dr,
                                GSGL::GLenum sa, GSGL::GLenum da) {
  g_gl->srcRgb = sr; g_gl->dstRgb = dr; g_gl->srcA = sa; g_gl->dstA = da;
}
static void glBlendEquationSeparate(GSGL::GLenum er, GSGL::GLenum ea) {
  g_gl->eqRgb = er; g_gl->eqA = ea;
}
static void glBlendColor(float r, float g, float b, float a) {
  g_gl->blendColor[0] = r; g_gl->blendColor[1] = g;
  g_gl->blendColor[2] = b; g_gl->blendColor[3] = a;
}
static void glColorMask(GSGL::GLboolean r, GSGL::GLboolean g, GSGL::GLboolean b,
                        GSGL::GLboolean a) {
  g_gl->colorMask = (r ? 1u : 0u) | (g ? 2u : 0u) | (b ? 4u : 0u) | (a ? 8u : 0u);
}
static void glDepthMask(GSGL::GLboolean m) { g_gl->depthWrite = (m != 0); }
static void glDepthFunc(GSGL::GLenum f) { g_gl->depthFunc = f; }
static void glViewport(GSGL::GLint x, GSGL::GLint y, GSGL::GLsizei w,
                       GSGL::GLsizei h) {
  g_gl->vpX = x; g_gl->vpY = y; g_gl->vpW = w; g_gl->vpH = h;
}
static void glScissor(GSGL::GLint x, GSGL::GLint y, GSGL::GLsizei w,
                      GSGL::GLsizei h) {
  g_gl->scX = x; g_gl->scY = y; g_gl->scW = w; g_gl->scH = h;
}
static void glClearColor(float r, float g, float b, float a) {
  g_gl->clearColor[0] = r; g_gl->clearColor[1] = g;
  g_gl->clearColor[2] = b; g_gl->clearColor[3] = a;
}
static void glClearDepth(double d) { g_gl->clearDepth = d; }
static void glClear(GSGL::GLbitfield mask) {
  const bool wantColor = (mask & 0x4000u) != 0u;
  const bool wantDepth = (mask & 0x0100u) != 0u;
  if (!wantColor && !wantDepth)
    return;
  const bool canLoadClear =
      !g_gl->scissorEnable &&
      (!wantColor || g_gl->colorMask == 0xF) &&
      (!wantDepth || g_gl->depthWrite);
  if (canLoadClear) {
    g_gl->endPass();
    if (wantColor) g_gl->pendingClearColor = true;
    if (wantDepth) g_gl->pendingClearDepth = true;
    g_gl->ensureRenderPass();
    return;
  }

  auto *fbo = g_gl->fbos.find(g_gl->boundFbo);
  if (!fbo)
    return;
  auto *ctex = g_gl->textures.find(fbo->colorTex);
  if (!ctex || !ctex->tex)
    return;
  MTLPixelFormat depthFmt = MTLPixelFormatInvalid;
  bool hasDepth = false;
  if (fbo->depthTex != 0) {
    if (auto *dtex = g_gl->textures.find(fbo->depthTex); dtex && dtex->tex) {
      depthFmt = dtex->format;
      hasDepth = true;
    }
  }

  g_gl->ensureRenderPass();
  id<MTLRenderCommandEncoder> enc = g_gl->renc;
  if (!enc)
    return;

  const bool savedBlend = g_gl->blendEnable;
  const bool savedDepthEnable = g_gl->depthEnable;
  const bool savedDepthWrite = g_gl->depthWrite;
  const uint32_t savedDepthFunc = g_gl->depthFunc;
  const uint8_t savedColorMask = g_gl->colorMask;

  g_gl->blendEnable = false;
  g_gl->depthEnable = hasDepth;
  g_gl->depthFunc = 0x207u; // Always
  g_gl->depthWrite = hasDepth && wantDepth && savedDepthWrite;
  g_gl->colorMask = wantColor ? savedColorMask : 0u;

  id<MTLRenderPipelineState> pso =
      g_gl->getPipeline(kProgClear, ctex->format, depthFmt);
  if (pso) {
    id<MTLDepthStencilState> ds = g_gl->getDepthState(hasDepth);
    if (g_gl->encPso != pso) {
      [enc setRenderPipelineState:pso];
      g_gl->encPso = pso;
    }
    if (g_gl->encDepth != ds) {
      [enc setDepthStencilState:ds];
      g_gl->encDepth = ds;
    }
    const int rtW = static_cast<int>(ctex->width);
    const int rtH = static_cast<int>(ctex->height);
    if (!g_gl->encHasVp || g_gl->encVp[0] != 0 || g_gl->encVp[1] != 0 ||
        g_gl->encVp[2] != rtW || g_gl->encVp[3] != rtH) {
      [enc setViewport:MTLViewport{0.0, 0.0, double(rtW), double(rtH), 0.0, 1.0}];
      g_gl->encVp[0] = 0; g_gl->encVp[1] = 0; g_gl->encVp[2] = rtW; g_gl->encVp[3] = rtH;
      g_gl->encHasVp = true;
    }
    int sx = 0, sy = 0, sw = rtW, sh = rtH;
    if (g_gl->scissorEnable) {
      sx = std::clamp(g_gl->scX, 0, rtW);
      sy = std::clamp(g_gl->scY, 0, rtH);
      sw = std::clamp(g_gl->scW, 0, rtW - sx);
      sh = std::clamp(g_gl->scH, 0, rtH - sy);
    }
    if (!g_gl->encHasSc || g_gl->encSc[0] != sx || g_gl->encSc[1] != sy ||
        g_gl->encSc[2] != sw || g_gl->encSc[3] != sh) {
      [enc setScissorRect:MTLScissorRect{static_cast<NSUInteger>(sx),
                                         static_cast<NSUInteger>(sy),
                                         static_cast<NSUInteger>(sw),
                                         static_cast<NSUInteger>(sh)}];
      g_gl->encSc[0] = sx; g_gl->encSc[1] = sy; g_gl->encSc[2] = sw; g_gl->encSc[3] = sh;
      g_gl->encHasSc = true;
    }
    ClearUniforms cu{
        {g_gl->clearColor[0], g_gl->clearColor[1], g_gl->clearColor[2],
         g_gl->clearColor[3]},
        static_cast<float>(g_gl->clearDepth),
        {0.f, 0.f, 0.f}};
    [enc setVertexBytes:&cu length:sizeof(cu) atIndex:1];
    [enc setFragmentBytes:&cu length:sizeof(cu) atIndex:1];
    [enc drawPrimitives:MTLPrimitiveTypeTriangle vertexStart:0 vertexCount:3];
  }

  g_gl->blendEnable = savedBlend;
  g_gl->depthEnable = savedDepthEnable;
  g_gl->depthWrite = savedDepthWrite;
  g_gl->depthFunc = savedDepthFunc;
  g_gl->colorMask = savedColorMask;
}

static void glDrawArrays(GSGL::GLenum, GSGL::GLint first, GSGL::GLsizei count) {
  if (count <= 0)
    return;
  auto *fbo = g_gl->fbos.find(g_gl->boundFbo);
  auto *progPtr = g_gl->programs.find(g_gl->activeProgram);
  if (!fbo || !progPtr)
    return;
  auto *ctex = g_gl->textures.find(fbo->colorTex);
  if (!ctex || !ctex->tex)
    return;

  MTLPixelFormat depthFmt = MTLPixelFormatInvalid;
  bool hasDepth = false;
  if (fbo->depthTex != 0) {
    if (auto *dtex = g_gl->textures.find(fbo->depthTex); dtex && dtex->tex) {
      depthFmt = dtex->format;
      hasDepth = true;
    }
  }

  g_gl->ensureRenderPass();
  id<MTLRenderCommandEncoder> enc = g_gl->renc;
  if (!enc)
    return;

  const auto &prog = *progPtr;
  id<MTLRenderPipelineState> pso =
      g_gl->getPipeline(prog.kind, ctex->format, depthFmt);
  if (!pso)
    return;

  id<MTLDepthStencilState> ds = g_gl->getDepthState(hasDepth);
  if (g_gl->encPso != pso) {
    [enc setRenderPipelineState:pso];
    g_gl->encPso = pso;
  }
  if (g_gl->encDepth != ds) {
    [enc setDepthStencilState:ds];
    g_gl->encDepth = ds;
  }
  if (g_gl->blendEnable &&
      (!g_gl->encHasBlend ||
       std::memcmp(g_gl->encBlend, g_gl->blendColor, sizeof(g_gl->encBlend)) != 0)) {
    [enc setBlendColorRed:g_gl->blendColor[0]
                    green:g_gl->blendColor[1]
                     blue:g_gl->blendColor[2]
                    alpha:g_gl->blendColor[3]];
    std::memcpy(g_gl->encBlend, g_gl->blendColor, sizeof(g_gl->encBlend));
    g_gl->encHasBlend = true;
  }

  const int rtW = static_cast<int>(ctex->width);
  const int rtH = static_cast<int>(ctex->height);
  const int vx = std::clamp(g_gl->vpX, 0, std::max(0, rtW - 1));
  const int vy = std::clamp(g_gl->vpY, 0, std::max(0, rtH - 1));
  const int vw = std::clamp(g_gl->vpW, 1, std::max(1, rtW - vx));
  const int vh = std::clamp(g_gl->vpH, 1, std::max(1, rtH - vy));
  if (!g_gl->encHasVp || g_gl->encVp[0] != vx || g_gl->encVp[1] != vy ||
      g_gl->encVp[2] != vw || g_gl->encVp[3] != vh) {
    [enc setViewport:MTLViewport{double(vx), double(vy), double(vw), double(vh),
                                 0.0, 1.0}];
    g_gl->encVp[0] = vx; g_gl->encVp[1] = vy; g_gl->encVp[2] = vw; g_gl->encVp[3] = vh;
    g_gl->encHasVp = true;
  }
  int sx = 0, sy = 0, sw = rtW, sh = rtH;
  if (g_gl->scissorEnable) {
    sx = std::clamp(g_gl->scX, 0, rtW);
    sy = std::clamp(g_gl->scY, 0, rtH);
    sw = std::clamp(g_gl->scW, 0, rtW - sx);
    sh = std::clamp(g_gl->scH, 0, rtH - sy);
  }
  if (!g_gl->encHasSc || g_gl->encSc[0] != sx || g_gl->encSc[1] != sy ||
      g_gl->encSc[2] != sw || g_gl->encSc[3] != sh) {
    [enc setScissorRect:MTLScissorRect{static_cast<NSUInteger>(sx),
                                       static_cast<NSUInteger>(sy),
                                       static_cast<NSUInteger>(sw),
                                       static_cast<NSUInteger>(sh)}];
    g_gl->encSc[0] = sx; g_gl->encSc[1] = sy; g_gl->encSc[2] = sw; g_gl->encSc[3] = sh;
    g_gl->encHasSc = true;
  }

  if (prog.kind == kProgMain || prog.kind == kProgShuffle) {
    auto *b = g_gl->buffers.find(g_gl->vboId);
    if (!b || !b->buf)
      return;
    const size_t voff = g_gl->vboOffset + static_cast<size_t>(first) * g_gl->vboStride;
    if (g_gl->encVbo != b->buf || g_gl->encVboOff != voff) {
      [enc setVertexBuffer:b->buf offset:voff atIndex:0];
      g_gl->encVbo = b->buf;
      g_gl->encVboOff = voff;
    }
  }

  if (prog.kind == kProgMain) {
    [enc setVertexBytes:&prog.hw length:sizeof(prog.hw) atIndex:1];
    [enc setFragmentBytes:&prog.hw length:sizeof(prog.hw) atIndex:1];
    g_gl->bindTexSlot(enc, 0, prog.unitTex);
    g_gl->bindTexSlot(enc, 1, prog.unitIdxPal);
    g_gl->bindTexSlot(enc, 2, prog.unitTables, true);
    g_gl->bindTexSlot(enc, 3, prog.unitRtColor);
    g_gl->bindTexSlot(enc, 4, prog.unitPalette);
    g_gl->bindTexSlot(enc, 5, prog.unitDest);
    [enc drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:0
            vertexCount:static_cast<NSUInteger>(count)];
  } else if (prog.kind == kProgShuffle) {
    [enc setVertexBytes:&prog.sh length:sizeof(prog.sh) atIndex:1];
    [enc setFragmentBytes:&prog.sh length:sizeof(prog.sh) atIndex:1];
    g_gl->bindTexSlot(enc, 0, prog.unitSrc);
    [enc drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:0
            vertexCount:static_cast<NSUInteger>(count)];
  } else if (prog.kind == kProgPresent) {
    [enc setFragmentBytes:&prog.pr length:sizeof(prog.pr) atIndex:1];
    g_gl->bindTexSlot(enc, 0, prog.unitSrc);
    [enc drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:0
            vertexCount:static_cast<NSUInteger>(count)];
  } else {
    [enc setFragmentBytes:&prog.hw length:sizeof(prog.hw) atIndex:1];
    g_gl->bindTexSlot(enc, 0, prog.unitCoords, true);
    g_gl->bindTexSlot(enc, 2, prog.unitTables, true);
    g_gl->bindTexSlot(enc, 3, prog.unitRtColor);
    g_gl->bindTexSlot(enc, 4, prog.unitPalette);
    [enc drawPrimitives:MTLPrimitiveTypeTriangle
            vertexStart:0
            vertexCount:static_cast<NSUInteger>(count)];
  }
}

static void glTextureBarrier() { g_gl->endPass(); }

static void glCopyImageSubData(GSGL::GLuint src, GSGL::GLenum, GSGL::GLint,
                               GSGL::GLint sx, GSGL::GLint sy, GSGL::GLint,
                               GSGL::GLuint dst, GSGL::GLenum, GSGL::GLint,
                               GSGL::GLint dx, GSGL::GLint dy, GSGL::GLint,
                               GSGL::GLsizei w, GSGL::GLsizei h,
                               GSGL::GLsizei) {
  auto *stex = g_gl->textures.find(src);
  auto *dtex = g_gl->textures.find(dst);
  if (!stex || !dtex || !stex->tex || !dtex->tex || w <= 0 || h <= 0)
    return;
  g_gl->endPass();
  g_gl->ensureCmd();
  id<MTLBlitCommandEncoder> blit = [g_gl->commands blitCommandEncoder];
  [blit copyFromTexture:stex->tex
            sourceSlice:0
            sourceLevel:0
           sourceOrigin:MTLOriginMake(static_cast<NSUInteger>(sx),
                                      static_cast<NSUInteger>(sy), 0)
             sourceSize:MTLSizeMake(static_cast<NSUInteger>(w),
                                    static_cast<NSUInteger>(h), 1)
              toTexture:dtex->tex
       destinationSlice:0
       destinationLevel:0
      destinationOrigin:MTLOriginMake(static_cast<NSUInteger>(dx),
                                      static_cast<NSUInteger>(dy), 0)];
  [blit endEncoding];
}

static void glReadPixels(GSGL::GLint x, GSGL::GLint y, GSGL::GLsizei w,
                         GSGL::GLsizei h, GSGL::GLenum format, GSGL::GLenum,
                         void *out) {
  if (!out || w <= 0 || h <= 0)
    return;
  auto *fbo = g_gl->fbos.find(g_gl->boundFbo);
  if (!fbo)
    return;
  const bool isDepth = (format == 0x1902);
  auto *t = g_gl->textures.find(isDepth ? fbo->depthTex : fbo->colorTex);
  if (!t || !t->tex)
    return;
  const size_t rowBytes = static_cast<size_t>(w) * 4u;
  const size_t totalBytes = rowBytes * static_cast<size_t>(h);
  if (t->tex.storageMode == MTLStorageModeShared) {
    id<MTLCommandBuffer> cb = g_gl->commitCmd();
    if (cb)
      [cb waitUntilCompleted];
    [t->tex getBytes:out
         bytesPerRow:rowBytes
          fromRegion:MTLRegionMake2D(static_cast<NSUInteger>(x),
                                     static_cast<NSUInteger>(y),
                                     static_cast<NSUInteger>(w),
                                     static_cast<NSUInteger>(h))
         mipmapLevel:0];
    return;
  }
  g_gl->endPass();
  g_gl->ensureCmd();
  if (!g_gl->readbackBuf || g_gl->readbackCap < totalBytes) {
    const size_t cap = std::max<size_t>(totalBytes, 65536u);
    g_gl->readbackBuf = [g_gl->device
        newBufferWithLength:cap
                    options:MTLResourceStorageModeShared];
    g_gl->readbackCap = g_gl->readbackBuf ? cap : 0u;
  }
  if (!g_gl->readbackBuf)
    return;
  id<MTLBlitCommandEncoder> blit = [g_gl->commands blitCommandEncoder];
  [blit copyFromTexture:t->tex
                 sourceSlice:0
                 sourceLevel:0
                sourceOrigin:MTLOriginMake(static_cast<NSUInteger>(x),
                                           static_cast<NSUInteger>(y), 0)
                  sourceSize:MTLSizeMake(static_cast<NSUInteger>(w),
                                         static_cast<NSUInteger>(h), 1)
                    toBuffer:g_gl->readbackBuf
           destinationOffset:0
      destinationBytesPerRow:rowBytes
    destinationBytesPerImage:totalBytes];
  [blit endEncoding];
  id<MTLCommandBuffer> cb = g_gl->commitCmd();
  if (cb)
    [cb waitUntilCompleted];
  std::memcpy(out, g_gl->readbackBuf.contents, totalBytes);
}

static void glFlush() { g_gl->endPass(); }
static void glFinish() {
  id<MTLCommandBuffer> cb = g_gl->commitCmd();
  if (cb)
    [cb waitUntilCompleted];
}
static GSGL::GLsync glFenceSync(GSGL::GLenum, GSGL::GLbitfield) {
  auto *s = new MetalSyncObj{g_gl->commitCmd()};
  return reinterpret_cast<GSGL::GLsync>(s);
}
static GSGL::GLenum glClientWaitSync(GSGL::GLsync sync, GSGL::GLbitfield,
                                     GSGL::GLuint64 timeout) {
  auto *s = reinterpret_cast<MetalSyncObj *>(sync);
  if (!s || !s->cmd || s->cmd.status >= MTLCommandBufferStatusCompleted)
    return GSGL::kAlreadySignaled;
  if (timeout == 0u)
    return GSGL::kTimeoutExpired;
  [s->cmd waitUntilCompleted];
  return GSGL::kConditionSatisfied;
}
static void glDeleteSync(GSGL::GLsync sync) {
  delete reinterpret_cast<MetalSyncObj *>(sync);
}
static GSGL::GLenum glGetError() { return 0; }
static const unsigned char *glGetString(GSGL::GLenum name) {
  if (name == GSGL::kRenderer)
    return reinterpret_cast<const unsigned char *>(
        g_gl && g_gl->device ? g_gl->device.name.UTF8String : "Apple Metal");
  return reinterpret_cast<const unsigned char *>("Apple Metal GS");
}
static void glGenQueries(GSGL::GLsizei n, GSGL::GLuint *ids) {
  for (int i = 0; i < n; ++i)
    ids[i] = g_gl->nextMiscId++;
}
static void glQueryCounter(GSGL::GLuint, GSGL::GLenum) {}
static void glGetQueryObjectui64v(GSGL::GLuint, GSGL::GLenum,
                                  GSGL::GLuint64 *out) {
  if (out)
    *out = 0;
}

} // namespace

namespace GSGL {

Context::~Context() { Destroy(); }

bool Context::Create(std::string &error) {
  if (!g_gl) {
    auto s = std::make_unique<MetalGlState>();
    if (!s->init()) {
      error = "Metal device/library initialization failed";
      ps2_ios_perf_log("[metal-hw] Context::Create FAILED: %s\n", error.c_str());
      return false;
    }
    g_gl = s.release();
    ps2_ios_perf_log("[metal-hw] Context::Create OK (device=%s)\n",
                     g_gl->device ? g_gl->device.name.UTF8String : "nil");
  }
  ps2_ios_set_hires_max_scale(3u);
  m_context = g_gl;
  m_shared = true;
  m_api.GenBuffers = glGenBuffers;
  m_api.DeleteBuffers = glDeleteBuffers;
  m_api.BindBuffer = glBindBuffer;
  m_api.BufferData = glBufferData;
  m_api.BufferSubData = glBufferSubData;
  m_api.BindBufferBase = nullptr;
  m_api.BindBufferRange = nullptr;
  m_api.ClearBufferData = nullptr;
  m_api.CopyBufferSubData = nullptr;
  m_api.BufferStorage = glBufferStorage;
  m_api.MapBufferRange = glMapBufferRange;
  m_api.UnmapBuffer = glUnmapBuffer;
  m_api.GenQueries = glGenQueries;
  m_api.QueryCounter = glQueryCounter;
  m_api.GetQueryObjectui64v = glGetQueryObjectui64v;
  m_api.CreateShader = glCreateShader;
  m_api.ShaderSource = glShaderSource;
  m_api.CompileShader = glCompileShader;
  m_api.GetShaderiv = glGetShaderiv;
  m_api.GetShaderInfoLog = glGetShaderInfoLog;
  m_api.DeleteShader = glDeleteShader;
  m_api.CreateProgram = glCreateProgram;
  m_api.AttachShader = glAttachShader;
  m_api.LinkProgram = glLinkProgram;
  m_api.GetProgramiv = glGetProgramiv;
  m_api.GetProgramInfoLog = glGetProgramInfoLog;
  m_api.DeleteProgram = glDeleteProgram;
  m_api.UseProgram = glUseProgram;
  m_api.GetUniformLocation = glGetUniformLocation;
  m_api.Uniform1i = glUniform1i;
  m_api.Uniform1f = glUniform1f;
  m_api.Uniform2f = glUniform2f;
  m_api.Uniform4i = glUniform4i;
  m_api.BindVertexBuffer = glBindVertexBuffer;
  m_api.VertexAttribFormat = glVertexAttribFormat;
  m_api.VertexAttribBinding = glVertexAttribBinding;
  m_api.FenceSync = glFenceSync;
  m_api.ClientWaitSync = glClientWaitSync;
  m_api.DeleteSync = glDeleteSync;
  m_api.Finish = glFinish;
  m_api.Flush = glFlush;
  m_api.GetError = glGetError;
  m_api.GetString = glGetString;
  m_api.GenTextures = glGenTextures;
  m_api.DeleteTextures = glDeleteTextures;
  m_api.BindTexture = glBindTexture;
  m_api.TexParameteri = glTexParameteri;
  m_api.TexImage2D = glTexImage2D;
  m_api.TexSubImage2D = glTexSubImage2D;
  m_api.GenerateMipmap = glGenerateMipmap;
  m_api.GenFramebuffers = glGenFramebuffers;
  m_api.DeleteFramebuffers = glDeleteFramebuffers;
  m_api.BindFramebuffer = glBindFramebuffer;
  m_api.Viewport = glViewport;
  m_api.DrawArrays = glDrawArrays;
  m_api.GenVertexArrays = glGenVertexArrays;
  m_api.DeleteVertexArrays = glDeleteVertexArrays;
  m_api.BindVertexArray = glBindVertexArray;
  m_api.Enable = glEnable;
  m_api.Disable = glDisable;
  m_api.ActiveTexture = glActiveTexture;
  m_api.FramebufferTexture2D = glFramebufferTexture2D;
  m_api.BlendFuncSeparate = glBlendFuncSeparate;
  m_api.BlendEquationSeparate = glBlendEquationSeparate;
  m_api.BlendColor = glBlendColor;
  m_api.ColorMask = glColorMask;
  m_api.DepthMask = glDepthMask;
  m_api.DepthFunc = glDepthFunc;
  m_api.ClearColor = glClearColor;
  m_api.ClearDepth = glClearDepth;
  m_api.Clear = glClear;
  m_api.Scissor = glScissor;
  m_api.VertexAttribPointer = glVertexAttribPointer;
  m_api.EnableVertexAttribArray = glEnableVertexAttribArray;
  m_api.DrawBuffers = glDrawBuffers;
  m_api.ReadPixels = glReadPixels;
  m_api.TextureBarrier = glTextureBarrier;
  m_api.CopyImageSubData = glCopyImageSubData;
  m_api.PixelStorei = glPixelStorei;
  m_api.hwRaster = true;
  m_api.graphics = true;
  return true;
}

void Context::Destroy() {
  if (m_context == g_gl && g_gl) {
    delete g_gl;
    g_gl = nullptr;
  }
  m_context = nullptr;
}

void *Context::CreateWorker() const { return m_context; }
bool Context::MakeWorkerCurrent(void *) const { return true; }
void Context::DestroyWorker(void *) {}

bool PublishShared(const Api &, GLuint, uint32_t, uint32_t, uint64_t, uint32_t,
                   uint32_t, bool, bool, uint64_t, GLuint, GLint) {
  return false;
}

bool PublishSharedTexture(const Api &, GLuint source, uint32_t width,
                          uint32_t height, uint64_t, uint32_t, uint32_t,
                          uint64_t) {
  if (!g_gl || !ps2_ios_is_active() || source == 0u || width == 0u || height == 0u)
    return false;
  auto *srcTex = g_gl->textures.find(source);
  if (!srcTex || !srcTex->tex)
    return false;

  auto &slot = g_gl->presentSlots[g_gl->presentIdx];
  if (!slot.tex || slot.w != width || slot.h != height) {
    MTLTextureDescriptor *td = [MTLTextureDescriptor
        texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                     width:width
                                    height:height
                                 mipmapped:NO];
    td.storageMode = MTLStorageModePrivate;
    td.usage = MTLTextureUsageShaderRead | MTLTextureUsageRenderTarget;
    slot.tex = [g_gl->device newTextureWithDescriptor:td];
    slot.w = width;
    slot.h = height;
  }
  if (!slot.tex)
    return false;

  ps2_ios_wait_texture_in_flight((__bridge void *)slot.tex);
  g_gl->endPass();
  id<MTLCommandBuffer> commands = g_gl->ensureCmd();
  id<MTLBlitCommandEncoder> blit = [commands blitCommandEncoder];
  if (!blit)
    return false;
  [blit copyFromTexture:srcTex->tex
            sourceSlice:0
            sourceLevel:0
           sourceOrigin:MTLOriginMake(0, 0, 0)
             sourceSize:MTLSizeMake(width, height, 1)
              toTexture:slot.tex
       destinationSlice:0
       destinationLevel:0
      destinationOrigin:MTLOriginMake(0, 0, 0)];
  [blit endEncoding];
  id<MTLSharedEvent> readyEvent =
      (__bridge id<MTLSharedEvent>)ps2_ios_metal_shared_event();
  const uint64_t signal = readyEvent ? ++g_gl->presentSignal : 0u;
  if (readyEvent)
    [commands encodeSignalEvent:readyEvent value:signal];
  [commands addCompletedHandler:^(id<MTLCommandBuffer> completed) {
    if (completed.status == MTLCommandBufferStatusError) {
      if (ps2_ios_is_active() &&
          !([completed.error.domain isEqualToString:MTLCommandBufferErrorDomain] && completed.error.code == MTLCommandBufferErrorNotPermitted))
        ps2_ios_perf_log("[metal-hw] scanout command failed: %s\n",
                         completed.error.localizedDescription.UTF8String ?: "unknown");
      // A failed producer may never execute its signal. Release any queued UI wait.
      @synchronized (readyEvent) {
        if (readyEvent.signaledValue < signal)
          readyEvent.signaledValue = signal;
      }
    }
  }];
  g_gl->commitCmd();
  if (!readyEvent) {
    [commands waitUntilCompleted];
    if (commands.status != MTLCommandBufferStatusCompleted)
      return false;
  }
  ps2_ios_present_gpu_latch((__bridge void *)slot.tex, width, height,
                            signal);
  if (signal == 1u)
    ps2_ios_perf_log("[metal-hw] first scanout submitted: %ux%u, event=%llu\n",
                     width, height, static_cast<unsigned long long>(signal));
  g_gl->presentIdx = (g_gl->presentIdx + 1u) % MetalGlState::kPresentSlots;
  return true;
}

bool SharedAvailable(const Api &) { return g_gl != nullptr; }
void DestroyShared(const Api &) {}

} // namespace GSGL

namespace GSSharedPresent {
static RendererFailure g_failure = RendererFailure::None;
void CaptureHostContext() {}
void RestoreHostContext() {}
bool Active() { return true; }
bool Acquire(Frame &) { return false; }
void ShutdownHost() {}
void SetRendererFailure(RendererFailure failure) { g_failure = failure; }
RendererFailure GetRendererFailure() { return g_failure; }
} // namespace GSSharedPresent
