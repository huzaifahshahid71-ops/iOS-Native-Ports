// The remake look's deferred path (port/include/port/room_deferred.h). Game thread: the surfaces the scene drew
// this frame (offer), their meshes and textures registered once (their bytes copied the first time they are seen),
// one packet per frame handed to the render worker. Render worker: the meshes and textures uploaded, the G-buffer
// drawn (an encoder task, its own targets: the lighting notes' Q18 layout), then, inside the room light's HDR task
// (roomDeferredApply), the G-buffer's pixels that are the scene's own (the same depth: integration rule 4.6) taken
// over in the HDR frame. Every formula is port/include/port/remake_deferred_math.h's, mirrored in the WGSL below.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/room_deferred.h"
#include "port/remake_nmap_math.h" // (the normal maps)

#include <aurora/gfx.hpp>
#include <aurora/scene.h>
#include <dolphin/gx.h>
#include <webgpu/webgpu_cpp.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <chrono> // (room_chars.inc: the logic clock)
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include "port/flight.h"
#include "port/remake_chars_math.h" // (room_chars.inc)
#include "port/remake_decal_math.h" // (the decals' projection: room_decal.inc)
#include "port/remake_deferred_math.h"
#include "port/remake_leaf_math.h" // (the tracing-paper leaves)
#include "port/room_cascades.h"
#include "port/room_deferred_lamps.h" // (the lamps: room_lamps.cpp)
#include "port/worker_pipelines.h"
#include "room_coating_pass.h" // (the coatings: room_coating.cpp)
#include "room_stage_tap.h"  // (the check's taps: the passes in room_chars.inc, room_decal.inc)

extern "C" int portRoomLightSceneSize(uint32_t* w, uint32_t* h); // (room_light.cpp: this frame's scene snapshot)
extern "C" float portWidescreenScaleX(void);                     // (widescreen_aurora.c: < 0 mirrored)
// (room_light.cpp) its uniform block's WGSL (struct U at group 0 binding 0, VsOut, vs_main, the encodes) and size
const char* roomLightUniformWgsl();
uint64_t roomLightUniformSize();
// (room_refl.cpp, render worker) this frame's blurred trace and the two specular cubes
bool roomReflViews(wgpu::TextureView& trace, wgpu::TextureView& spec, wgpu::TextureView& metal);
// (room_refl.cpp, render worker) the deferred path's screen-space reflection: its lit-colour target this frame (none:
// no trace), the trace over it (the light pass's binding 18), the end-of-pass stencil filter
wgpu::TextureView roomSsrLit(const wgpu::Device& dev, uint32_t w, uint32_t h);
wgpu::TextureView roomSsrRun(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                             const wgpu::TextureView& gdepth, const wgpu::TextureView& t1,
                             const wgpu::TextureView& t2, const wgpu::TextureView& t4, uint32_t w, uint32_t h);
void roomSsrStencilFilter(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                          const wgpu::Texture& t4, const wgpu::TextureView& t4v, uint32_t w, uint32_t h);
// (room_refl.cpp and room_post.cpp, render worker, the release tick: releaseTask) their full-screen targets freed
// when unused since the last tick
void roomSsrRelease();
void roomPostRelease();
// (room_refl.cpp, game thread) the trace's pipelines asked for; true once built (the room transition's hold)
bool roomSsrWarm();
// (room_post.cpp, render worker) the screen fog over the HDR frame by the scene's depth
bool roomPostFog(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& depth, uint64_t rlOffset, uint32_t w,
                 uint32_t h);

#define DLOG(...) (std::printf("[rmdeferred] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rdef {
namespace {
// (the texture check's counts: texMissDraw / texMissMap on the render worker, texCheckSay on the game thread)
std::atomic<uint32_t> sMissDraws{0}, sMissMaps{0};
// (a 3x4 model-view's rows as a 4x4)
rdm::M4 rowsOf(const float m[3][4]) {
  rdm::M4 r = rdm::m4Id();
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      r.m[i][j] = m[i][j];
    }
  }
  return r;
}

bool envOnK(const char* k) {
  const char* v = std::getenv(k);
  return v != nullptr && v[0] != '\0' && v[0] != '0';
}

// ------------------------------------------------------------------------------------------ the formats ---
// Q18 / the decomp's encodings: t0 RGBA8 linear albedo + O, t1 RGB10A2 spheremap + emission + z sign, t2 RGBA8 F0 /
// roughness / 1 - bake sun / row; t3 (ours) RGBA16F the bake's numbers at float precision (l, g, O) and the
// shadow decals' result (w, Q25a)
constexpr wgpu::TextureFormat kT0 = wgpu::TextureFormat::RGBA8Unorm;
constexpr wgpu::TextureFormat kT1 = wgpu::TextureFormat::RGB10A2Unorm;
constexpr wgpu::TextureFormat kT2 = wgpu::TextureFormat::RGBA8Unorm;
constexpr wgpu::TextureFormat kT3 = wgpu::TextureFormat::RGBA16Float;
constexpr wgpu::TextureFormat kT4 = wgpu::TextureFormat::R8Uint; // (the stencil bits: rdm kSt*)
constexpr wgpu::TextureFormat kDepth = wgpu::TextureFormat::Depth32Float;
constexpr wgpu::TextureFormat kHdr = wgpu::TextureFormat::RGBA16Float; // (room_light.cpp's kHdrFormat)
constexpr wgpu::TextureFormat kXw = wgpu::TextureFormat::RGBA16Float;
constexpr wgpu::TextureFormat kLeafLayer = wgpu::TextureFormat::RGBA8Unorm; // (the leaves' layer pass: g, coverage)
constexpr wgpu::TextureFormat kAo = wgpu::TextureFormat::R16Float; // (the SSAO, Q30-3)   // the light pass's x and w (light decals)
// the sun's cascades (Q26b 3): casters' depth into 16 bits, the moments and their blur as 32-bit floats
constexpr wgpu::TextureFormat kCasDepth = wgpu::TextureFormat::Depth16Unorm;
constexpr wgpu::TextureFormat kCasMap = wgpu::TextureFormat::RG32Float;

constexpr size_t kVertFloats = 18; // pos 3, nrm 3, uv0..uv3 2 each, the tangent xyzw 4 (room_deferred.h kVertBytes)
static_assert(kVertFloats * 4 == kVertBytes && kVertTanOffset == 14 * 4);
constexpr int kDecalKinds = 12;
constexpr uint64_t kTapVec4s = 43; // (39..42: the lamps, room_lamps.cpp)
constexpr uint64_t kTapBytes = 16 * kTapVec4s * 16;
constexpr uint64_t kFwdTapVec4s = 16; // (12: the lamps; 13-15: the normal map)
constexpr uint64_t kFwdTapBytes = 16 * kFwdTapVec4s * 16; // (the forward draws' tap: 16 pixels x 12 vec4s) // (the check's tap: 16 pixels x 36 vec4s)     // 0 surfaces, 1..5 the decals (Item::decal), 6 a detail decal's replaces,
                                   // 7 a forward draw's mark, 8 a light decal (Item::decal; drawn in the apply)
constexpr size_t kMaxItems = 8192;

// one item as the shaders read it (std430: vec4s)
struct GpuItem {
  float mv[3][4];
  float nm[3][4];
  float srt[2][4];
  float p1v[4];  // rgb param_1v, w k
  float edge[4]; // rgb edge colour, w alpha ref
  float misc[4]; // x emission.x, y row, z the reflectance map's UV set, w a decal's strength
  uint32_t flags[4];
  // the normal map's UV (remake_nmap_math.h): rows (m0, m2, m4, 1 for _u0 / 0 for _u1) and (m1, m3, m5, 0)
  float nmap[2][4];
};
static_assert(sizeof(GpuItem) == 14 * 16);
enum : uint32_t {
  kFAlpha = 1,
  kFPattern = 2,
  kFEdge = 4,
  kFM0 = 8,
  kFOcc = 16,
  kFShadow = 32,
  kFLum = 64,
  kFSrt = 128,
  kFFace = 16384, // (bits 8-11 hold the decal kind)
  kFAr = 8192,
  kFNss = 32768,
  kFAdditive = 4096,
  kFNoRecv = 65536, // (the character passes: a stencil-shadow caster's shape, the stencil bit 0x10)
  // ---- the decals' projection (room_decal.inc): a surface's stencil bits for the decals' tests: the map model
  // (0x80), no paper bit on a card (0x40 left off: an after-reflection field item), a decal receiver (0x20)
  kFMap = 131072,
  kFNoPaper = 262144,
  kFRecv = 524288,
  kFNmap = 1048576, // (the normal map: n0 bound, the mesh's tangents)
  kFAurora = 2097152, // (an aurora sheet: Item::aurora)
  kFExEmit = 4194304, // (the emissive pattern program: Item::exEmit; its emission.y in flags.w's high 16 bits)
};

struct ViewU {
  float proj[16];
  float misc[4];
  float toRoom[3][4]; // rows: view directions into the remake room's axes (the aurora sheet's world V, Q37a 3)
  // the aurora sheet's noise gradients (Q37a 2.7), precomputed on the CPU: corners cx kAuX0.., cy kAuY0.., two a vec4
  float auG[256][4];
};
constexpr int kAuX0 = -8, kAuY0 = -8, kAuW = 32, kAuH = 16;

// the light pass's own values (room_deferred.h Light), one push a frame
struct LightU {
  float mode[4];        // x the debug view, y the depth tolerance (relative), z, w the target size
  float toRoom[3][4];   // rows: view directions into the remake room's axes
  float toRoomPos[3][4];
  float sun[4];         // toward the sun (view); w the cascade on
  float sunRgb[4];
  float ambient[4];
  float diffMul[4];     // w: a cube
  float rot[4];         // the cube's turns (radians)
  float giOrg[4];       // w: probes
  float giStep[4];      // w: floor heights
  float giN[4];         // nx, ny, nz; w the indirect gain
  float giMisc[4];      // x the saturation
  float shadow[4];      // darkness, toOcclusion (percent), the multiply ratio, aoAlbedoMix
  float ibl[4];         // k, its exponent
  float specMul[4];     // Env3 (rgb)
  float metalMul[4];    // Env12 (rgb)
  float rot2[4];        // the metal cube's turns (radians)
  float ssrA[4];        // x the trace on, y the up threshold, z toward its absolute value, w the rayZThreshold
  float up[4];          // the world's up (view); w the direct colour ratio (<= 0: none)
  float rows[64][4][4];
  // the sun's cascades (Q26b, Q27)
  float cas[2][4][4];    // view points to each cascade's map clip (rows)
  float casInv[2][4][4]; // each cascade's map clip back to the room's points (rows: the occluder, Q10)
  float casSplit[4];     // split0, split1, the fade band (far.w), the room's units per view unit
  float casMisc[4];      // the receivers' bias in cascade 0 and 1, cascadeBorderBlendBand
  float casOn[4];        // cascade 0 and 1 drawn; the distance fade's t0 and t1 (t1 <= 0: off)
  float layer[4];        // x the forward trace (Q29); y: kept GameCube parts lit (their mark); z, w each cascade's
                         // map side
  float ssao[4];         // the SSAO (Q30-3): on, radius, bias, power_exponent
  float chk[4];          // the check's grid shifted by xy cells ($TTYD_REMAKE_DEFERRED_CHECK_SHIFT=x,y)
  float sl0[4];          // the baked shade b (Q30-2): shadowLight on, P (signed: AsBright negative), EL, EH
  float sl1[4];          // Ipera, W
  float shc[4];          // the shadow colour SC (rgb)
  float shl[4];          // the lift: BS, t
  // the reflection coating (room_deferred.h Light::Coat): the view to the plane's volume (rows); the intensity
  // (rgb), w on; the bake and dynamic shadows' strengths, the detail's share, w no sun lobe
  float coatM[3][4];
  float coatI[4];
  float coatK[4];
};
static_assert(sizeof(LightU) % 16 == 0);

// ------------------------------------------------------------------------------- the packet (worker side) ---
struct MeshUp {
  uint32_t id = 0;
  std::vector<float> verts;
  std::vector<uint32_t> idx;
};
struct TexUp {
  uint32_t id = 0;
  TexDesc d;
  std::vector<uint8_t> bytes;      // (a copy, when nothing keeps the bytes: TexDesc::keep)
  std::shared_ptr<const void> keep; // (or the owner keeping them, read in place)
  const uint8_t* ptr = nullptr;
  size_t n = 0;
};
struct Draw {
  uint32_t mesh = 0;           // its cached mesh (indices always; vertices unless dyn)
  uint32_t dynOff = 0, dynSize = 0; // this frame's vertices (posed) in the packet's pool (bytes), or size 0
  uint32_t a0 = 0, d0 = 0, m0 = 0, p0 = 0;
  uint32_t n0 = 0; // (the normal map, kTexBc5Snorm: bindings 8 and 9 of the maps' group)
  int wrap[5][2]{};
  int cull = 0;                // 0 none, 1 front, 2 back (after the mirror)
  int decal = 0;               // Item::decal
  uint8_t cast = 0;            // the cascades it is drawn into (bit 0, bit 1: Q27 a)
  bool castOnly = false;       // Item::castOnly: a shadow model's shape, drawn only into the casters' passes
  // a forward translucent (Q29): its class, its depth write, the sort's keys (the rank, translucency_render_order,
  // its box centre's view z)
  int fwdClass = 0;
  bool fwdDepth = false;
  int fwdRank = 0, fwdOrder = -1;
  float fwdZ = 0.0f;
  const void* fwdModel = nullptr;
  int fwdFlag = 0;
  bool leaf = false; // (a tracing-paper leaf: drawn into the layer pass too)
  uint32_t tm = 0; // (a coated surface's tangent map: room_coating.cpp)
  // (the character passes, room_chars.inc: the silhouette's source role; a fading shape's blend class)
  uint8_t silRole = 0;
  int fadeClass = 0;
  // (the decals' projection, room_decal.inc: drawn as its box, not its mesh; left out this frame: culled, past the
  // frame's 80, or forward only)
  bool box = false, boxOff = false;
};
struct CharsFrame; // (room_chars.inc: this frame's stencil casters, silhouette and fades)
struct Packet {
  uint64_t seq = 0;
  std::vector<std::shared_ptr<MeshUp>> meshUps;
  std::vector<std::shared_ptr<TexUp>> texUps;
  std::vector<uint32_t> meshFree, texFree;
  std::vector<Draw> draws;
  std::vector<uint32_t> fwd; // the forward translucents' draws, sorted (Q29 5)
  rcoat::Part coat;          // the coated surfaces (room_coating.cpp)
  aurora::gfx::Range items{}, view{}, light{};
  std::vector<float> dynVerts; // the posed shapes' vertices this frame, one pool (the worker's own buffer)
  std::shared_ptr<LightU> lu; // (a copy, for the check)
  uint32_t coatTex = 0;       // (the reflection coating's plane picture, 0 none)
  std::shared_ptr<rlmp::Frame> lamps; // (this frame's lamps: room_lamps.cpp)
  // the cascades this frame: each one's view (its matrix as the casters' projection), the moments' offset, the
  // maps' side (0: none: the maps white), each one's winding against the camera's (the casters' cull turned)
  aurora::gfx::Range casView[2]{}, casUc[2]{};
  bool casFlip[2]{};
  int casSize = 0;           // (the maps' array side: the larger final side)
  int casDepth[2]{}, casBlur = 0, casFinal[2]{};
  uint32_t w = 0, h = 0;
  float viewport[4]{};
  float depthRange[2]{0, 1};
  std::shared_ptr<CharsFrame> chars; // (room_chars.inc)
  aurora::gfx::Range decalU{};       // (room_decal.inc: the pixels' inverse projection)
};
// (room_chars.inc, game thread) this frame's character passes into the packet, once its view and light are pushed
void charsFrame(const Light& L, const AuroraSceneView& view, Packet& p);
// (room_decal.inc) the decals' boxes this frame: their screen rects, the cull and the cap (game thread, before the
// items go); the G-buffer decals right after the G-buffer pass; the light decals in the apply
void decalsFrame(const AuroraSceneView& view, Packet& p);
void boxDecals(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const Packet& p,
               const wgpu::BindGroup& viewGroup);
void boxLightDecals(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                    const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                    const std::shared_ptr<Packet>& p);
std::mutex sPacketMutex;
std::map<uint64_t, std::shared_ptr<Packet>> sPackets; // (by seq; the worker takes its own)

struct TaskPayload {
  uint64_t seq;
};

// ---------------------------------------------------------------------------------- the game thread side ---
struct MeshKey {
  const void* key;
  const float* pos;
  const uint32_t* idx;
  size_t nv, ni;
  bool operator==(const MeshKey& o) const {
    return key == o.key && pos == o.pos && idx == o.idx && nv == o.nv && ni == o.ni;
  }
};
struct MeshKeyHash {
  size_t operator()(const MeshKey& k) const {
    size_t h = std::hash<const void*>()(k.key);
    h ^= std::hash<const void*>()(k.pos) + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
    h ^= std::hash<const void*>()(k.idx) + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
    h ^= std::hash<size_t>()(k.nv * 31 + k.ni) + 0x9e3779b97f4a7c15ull + (h << 6) + (h >> 2);
    return h;
  }
};
struct Seen {
  uint32_t id = 0;
  uint32_t last = 0; // the frame it was last offered
  float lo[3]{}, hi[3]{}; // (a mesh's: its positions' box)
};
// a sun caster this frame (Q27 a, Q28-6): its draw, its box (the model's units): a rigid shape its submesh's box, a
// posed one a cube about its sphere (REMAKE_GAP: fixed-bounds models' designer box, animated bounds' collect box)
struct CastRec {
  uint32_t draw = 0;
  float lo[3]{}, hi[3]{};
};
struct TexKey {
  const void* key;
  const uint8_t* bytes;
  size_t size;
  bool operator==(const TexKey& o) const { return key == o.key && bytes == o.bytes && size == o.size; }
};
struct TexKeyHash {
  size_t operator()(const TexKey& k) const {
    return std::hash<const void*>()(k.key) ^ (std::hash<const void*>()(k.bytes) << 1) ^ (k.size * 2654435761u);
  }
};

struct Game {
  std::unordered_map<MeshKey, Seen, MeshKeyHash> meshes;
  std::unordered_map<TexKey, Seen, TexKeyHash> texs;
  std::unordered_map<uint32_t, int> texWrap; // (id -> wrapS | wrapT << 4)
  uint32_t nextMesh = 1, nextTex = 1;
  uint32_t frame = ~0u;
  std::shared_ptr<Packet> cur;
  std::vector<GpuItem> items;
  std::vector<CastRec> casts;
  uint64_t seq = 0;
  uint32_t lastSweep = 0;
  std::vector<std::shared_ptr<TexUp>> texWait; // (new maps not sent yet: a few MB a frame, uploadBudget)
  size_t texWaitBytes = 0;
};
Game sG;

// the new maps' bytes sent to the GPU a frame: all of them, in the frame that first draws them. A map not sent yet
// leaves its surface out of the G-buffer, and the rule is that a texture never pops, swaps or fades in on
// screen: a room's whole set goes in its first frame, behind the transition's black. (Phones sent 32 MB a
// frame on one phone: a room's 93 MB took three frames, its surfaces showing one by one.) The staging that
// costs (Dawn's copy until the GPU has it) is one room's set for a frame or two, the last room's already let go
// (roomChanged). $TTYD_REMAKE_DEFERRED_UPLOAD_MB sets a cap (tests). At least one map a frame
size_t uploadBudget() {
  static const size_t v = [] {
    if (const char* e = std::getenv("TTYD_REMAKE_DEFERRED_UPLOAD_MB"); e != nullptr && std::atoi(e) > 0) {
      return size_t(std::atoi(e)) << 20;
    }
    return SIZE_MAX;
  }();
  return v;
}

// While a room's transition is held closed (litHold, armed by roomChanged), the new maps go in batches of this many
// bytes a frame and the G-buffer draws nothing until the last batch is sent, so the room's first lit frame has every
// map: still none shows late, and the staging (Dawn's copies until the GPU has them, a phone's shared memory) is a
// batch, not the room's whole set at once (gor_03 on an iPhone: 635 maps, 121 MB, sent in one frame on top of its
// load, and the system ended the game, 12-04). Out of the hold (a map first drawn later in a room) all go at once,
// as before. $TTYD_REMAKE_DEFERRED_HOLD_MB sets it; 0: the room's set at once (as before)
size_t holdUploadBudget() {
  static const size_t v = [] {
    if (const char* e = std::getenv("TTYD_REMAKE_DEFERRED_HOLD_MB"); e != nullptr && e[0] != '\0') {
      return std::atoi(e) > 0 ? size_t(std::atoi(e)) << 20 : SIZE_MAX;
    }
    return size_t(24) << 20;
  }();
  return v;
}

// the probe volumes and the diffuse cube, made on the game thread, uploaded by the worker when their generation is new
struct GiData {
  unsigned gen = 0;
  int nx = 0, ny = 0, nz = 0; // (0: none)
  std::vector<uint16_t> vol[4]; // (nx + 2) x (nz + 2) x ny RGBA16F, the black border padded across x and z
  std::vector<uint16_t> yoff;   // nx x nz R16F (empty: none)
  std::vector<uint16_t> sl;     // shadowLight (Q30-2): (nx + 2) x (nz + 2) x ny R16F, the zero border across x and z
                                // (empty: none)
};
struct CubeData {
  unsigned gen = 0;
  int size = 0, mips = 0; // (0: none)
  std::vector<uint32_t> texels;
};
std::mutex sDataMutex;
std::shared_ptr<const GiData> sGiData;
std::shared_ptr<const CubeData> sCubeData;
// (game thread) the grid as the light uniform needs it
struct GiGrid {
  bool on = false, yoff = false, sl = false;
  int n[3]{};
  float org[3]{}, step[3]{1, 1, 1};
};
GiGrid sGrid;
bool sCubeHeld = false; // (game thread) the diffuse cube given has texels

uint16_t half(float f) {
  uint32_t x;
  std::memcpy(&x, &f, 4);
  const uint32_t sign = (x >> 16) & 0x8000u;
  const int e = int((x >> 23) & 0xFF) - 127 + 15;
  uint32_t m = x & 0x7FFFFFu;
  if (((x >> 23) & 0xFF) == 0xFF) {
    return uint16_t(sign | 0x7C00u | (m != 0 ? 0x200u : 0u));
  }
  if (e >= 31) {
    return uint16_t(sign | 0x7C00u);
  }
  if (e <= 0) {
    if (e < -10) {
      return uint16_t(sign);
    }
    m |= 0x800000u;
    const int shift = 14 - e;
    uint32_t hm = m >> shift;
    const uint32_t rest = m & ((1u << shift) - 1u), halfway = 1u << (shift - 1);
    if (rest > halfway || (rest == halfway && (hm & 1u))) {
      hm++;
    }
    return uint16_t(sign | hm);
  }
  uint32_t hv = sign | uint32_t(e) << 10 | m >> 13;
  const uint32_t rest = m & 0x1FFFu;
  if (rest > 0x1000u || (rest == 0x1000u && (hv & 1u))) {
    hv++;
  }
  return uint16_t(hv);
}

// the aurora sheet's noise gradients at the integer corners (Q37a 2.2-2.3, What to do 2): fp32 products, true FMAs,
// the sin's reduction r = fp32(a x fp32(1/2pi)) rounded toward zero, then sin(2 pi r) accurately; h = fract(fp32(sin x
// 43758.5469)), g = 2h - 1. Matches the spec's 2.7 table (checked: (1, 0) (0.746094, 0.695312))
float auHash(float a) {
  const float k = float(1.0 / 6.283185307179586);
  const double exact = double(a) * double(k); // (exact: two floats' product fits a double)
  float r = float(exact);
  if (std::fabs(double(r)) > std::fabs(exact)) {
    r = std::nextafter(r, 0.0f);
  }
  const float sn = float(std::sin(6.283185307179586 * double(r)));
  const float s = sn * 43758.5469f;
  return s - std::floor(s);
}
void auTable(float (*out)[4]) {
  static float tab[256][4];
  static bool made = false;
  if (!made) {
    made = true;
    for (int iy = 0; iy < kAuH; iy++) {
      for (int ix = 0; ix < kAuW; ix++) {
        const float X = float(ix + kAuX0), Y = float(iy + kAuY0);
        const float m = X * 12.9898005f;
        const float a1 = std::fma(Y, 56.7869987f, m);
        const float a2 = std::fma(Y + 10.0f, 56.7869987f, std::fma(X + 10.0f, 12.9898005f, 782.330017f));
        const int k = iy * kAuW + ix;
        tab[k / 2][(k & 1) * 2 + 0] = std::fma(2.0f, auHash(a1), -1.0f);
        tab[k / 2][(k & 1) * 2 + 1] = std::fma(2.0f, auHash(a2), -1.0f);
      }
    }
  }
  std::memcpy(out, tab, sizeof tab);
}

uint32_t frameNow() { return aurora::gfx::current_frame(); }

Packet& packet() {
  const uint32_t f = frameNow();
  if (!sG.cur || sG.frame != f) {
    // (a frame whose packet never went: its uploads and frees go with the next one, its draws are dropped)
    std::shared_ptr<Packet> old = std::move(sG.cur);
    sG.cur = std::make_shared<Packet>();
    if (old) {
      sG.cur->meshUps = std::move(old->meshUps);
      sG.cur->texUps = std::move(old->texUps);
      sG.cur->meshFree = std::move(old->meshFree);
      sG.cur->texFree = std::move(old->texFree);
    }
    sG.items.clear();
    sG.casts.clear();
    sG.frame = f;
  }
  return *sG.cur;
}

// positions' box
void boxOf(const float* pos, size_t nv, float lo[3], float hi[3]) {
  for (int k = 0; k < 3; k++) {
    lo[k] = nv > 0 ? 3e38f : 0.0f;
    hi[k] = nv > 0 ? -3e38f : 0.0f;
  }
  for (size_t v = 0; v < nv; v++) {
    for (int k = 0; k < 3; k++) {
      lo[k] = std::min(lo[k], pos[v * 3 + size_t(k)]);
      hi[k] = std::max(hi[k], pos[v * 3 + size_t(k)]);
    }
  }
}

void interleave(const MeshDesc& m, std::vector<float>& out) {
  out.assign(m.nv * kVertFloats, 0.0f);
  for (size_t v = 0; v < m.nv; v++) {
    float* o = &out[v * kVertFloats];
    if (m.pos != nullptr) {
      std::memcpy(o, m.pos + v * 3, 12);
    }
    if (m.nrm != nullptr) {
      std::memcpy(o + 3, m.nrm + v * 3, 12);
    } else {
      o[5] = 1.0f;
    }
    for (int u = 0; u < 4; u++) {
      if (m.uv[u] != nullptr) {
        std::memcpy(o + 6 + 2 * u, m.uv[u] + v * 2, 8);
      }
    }
    if (m.tan != nullptr) {
      std::memcpy(o + 14, m.tan + v * 4, 16); // (the normal maps: the tangent, w 0 none)
    }
  }
}

// the normal matrix: the inverse transpose of mv's 3x3 (rows)
void normalMatrix(const float mv[3][4], float nm[3][4]) {
  const float a = mv[0][0], b = mv[0][1], c = mv[0][2];
  const float d = mv[1][0], e = mv[1][1], f = mv[1][2];
  const float g = mv[2][0], h = mv[2][1], i = mv[2][2];
  const float A = e * i - f * h, B = -(d * i - f * g), C = d * h - e * g;
  const float D = -(b * i - c * h), E = a * i - c * g, F = -(a * h - b * g);
  const float G = b * f - c * e, H = -(a * f - c * d), I = a * e - b * d;
  const float det = a * A + b * B + c * C;
  const float k = std::fabs(det) > 1e-20f ? 1.0f / det : 0.0f;
  // inverse = (1/det) adj^T; its transpose = (1/det) cofactor matrix
  const float m[3][3] = {{A * k, B * k, C * k}, {D * k, E * k, F * k}, {G * k, H * k, I * k}};
  for (int r = 0; r < 3; r++) {
    for (int q = 0; q < 3; q++) {
      nm[r][q] = m[r][q];
    }
    nm[r][3] = 0.0f;
  }
}

} // namespace

bool on() {
  // (on by default; $TTYD_REMAKE_DEFERRED=0 turns it off, a debugging switch: the remake surfaces then show their
  // drawn colour, unlit)
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_DEFERRED");
    return e == nullptr || e[0] != '0';
  }();
  return v && deviceOk();
}

namespace {
// ---- the room transition held until the room is lit: a remake room's first frames drew it unlit (the light pass's
// pipelines built one a frame, 0.6-2.2 s each the first time, worker_pipelines.h; its G-buffer not drawn until
// then) and lit it on screen a moment later. roomChanged arms the hold; the fade into the room (fadedrv.c) stays
// closed while litHold says so: until the first lit frame, at most kHoldAsked frames from the first ask while the
// room never draws (drawn GameCube after all), kHoldDrawn from the first ask once it does. Counted in frames, not
// asks (the fade asks from several entries a frame), and from the one start, so the field never runs on under a
// closed fade longer than the one cap
std::atomic<uint32_t> sLitCount{0}; // (render worker: roomDeferredApply's lit frames)
bool sHoldArmed = false;            // (game thread, from here)
bool sCovered = false;              // (game thread) the room's cover held for its loads too (coverHeld)
bool sHoldOffered = false;
uint32_t sHoldLit = 0, sHoldAsked = 0; // (sHoldAsked: the first ask's frame + 1, 0 none yet)
constexpr uint32_t kHoldDrawn = 150, kHoldAsked = 90;

// the light pass's sampled textures in its fragment stage (sApplyLayout, ensureShared below: bindings 2 to 14, 16
// to 18, 20 to 26). WebGPU's default limit is 16; Aurora asks for the adapter's own (desktop and Vulkan/Metal
// phones give 31 and up, a GLES device 16)
constexpr uint32_t kApplyTextures = 23;
} // namespace

bool litHold() {
  if (!sHoldArmed) {
    return false;
  }
  // (every pipeline the room can draw with asked for, so none is first used later in the room, on screen: built
  // at this frame's end, behind the transition, the first time a run meets a remake room; ahead at the title after)
  const bool warm = pipelinesWarm();
  if (sLitCount.load(std::memory_order_acquire) != sHoldLit && warm && sG.texWait.empty()) {
    sHoldArmed = false; // (lit, nothing left to build and every map sent: the fade goes on)
    return false;
  }
  const uint32_t now = frameNow();
  if (sHoldAsked == 0) {
    sHoldAsked = now + 1;
  }
  const bool over = now + 1 - sHoldAsked > (sHoldOffered ? kHoldDrawn : kHoldAsked);
  if (over) {
    sHoldArmed = false;
    DLOG("room transition: not lit after %u frames, the fade goes on", sHoldOffered ? kHoldDrawn : kHoldAsked);
    return false;
  }
  return true;
}

void coverHeld(bool held) { sCovered = held; }

bool mapsWaiting() { return !sG.texWait.empty(); }

bool deviceOk() {
  static std::atomic<int> known{-1}; // (-1: not yet, 0 no, 1 yes)
  const int k = known.load(std::memory_order_acquire);
  if (k >= 0) {
    return k != 0;
  }
  const wgpu::Device dev = aurora::gfx::device();
  if (!dev) {
    return false; // (no device yet: asked again)
  }
  wgpu::Limits lim{};
  const bool limOk = static_cast<bool>(dev.GetLimits(&lim));
  const bool core = dev.HasFeature(wgpu::FeatureName::CoreFeaturesAndLimits);
  const bool ok = core && limOk && lim.maxSampledTexturesPerShaderStage >= kApplyTextures;
  int expect = -1;
  if (known.compare_exchange_strong(expect, ok ? 1 : 0, std::memory_order_acq_rel) && !ok) {
    DLOG("off on this device: %s (%u sampled textures per stage, the light pass needs %u); the remake rooms stay "
         "GameCube",
         !core ? "a compatibility-mode device" : "too few textures per stage",
         limOk ? lim.maxSampledTexturesPerShaderStage : 0u, kApplyTextures);
  }
  return ok;
}

// $TTYD_REMAKE_DEFERRED_CHECK=1: the shader-equals-spec gate (checkTap): every term of 16 pixels recomputed from the
// G-buffer and the inputs with remake_deferred_math.h, a few frames in
bool checkOn() {
  static const bool v = envOnK("TTYD_REMAKE_DEFERRED_CHECK");
  return v;
}

int debugView() {
  static const int v = [] {
    const char* e = std::getenv("TTYD_REMAKE_DEFERRED_DEBUG");
    return e != nullptr ? std::atoi(e) : 0;
  }();
  return v;
}

uint32_t tex(const TexDesc& t) {
  if (!on() || t.key == nullptr || t.bytes == nullptr || t.size == 0 || t.w <= 0 || t.h <= 0) {
    return 0;
  }
  Packet& p = packet();
  const TexKey k{t.key, t.bytes, t.size};
  auto it = sG.texs.find(k);
  if (it == sG.texs.end()) {
    auto up = std::make_shared<TexUp>();
    up->id = sG.nextTex++;
    up->d = t;
    if (t.keep) {
      up->keep = t.keep;
      up->ptr = t.bytes;
    } else {
      up->bytes.assign(t.bytes, t.bytes + t.size);
      up->ptr = up->bytes.data();
    }
    up->n = t.size;
    up->d.bytes = nullptr;
    up->d.keep.reset();
    sG.texWaitBytes += up->n;
    it = sG.texs.emplace(k, Seen{up->id, sG.frame}).first;
    sG.texWrap[up->id] = (t.wrapS & 15) | (t.wrapT & 15) << 4;
    sG.texWait.push_back(std::move(up));
    (void)p;
  }
  it->second.last = sG.frame;
  return it->second.id;
}

// the worker's GPU meshes' and maps' bytes (memStats; changed on the worker, read on the game thread)
std::atomic<size_t> sGpuMeshBytes{0}, sGpuTexBytes{0}, sGpuMeshN{0}, sGpuTexN{0};

void memStats(size_t& meshBytes, size_t& texBytes, size_t& meshes, size_t& texs) {
  meshBytes = sGpuMeshBytes.load(std::memory_order_relaxed);
  texBytes = sGpuTexBytes.load(std::memory_order_relaxed);
  meshes = sGpuMeshN.load(std::memory_order_relaxed);
  texs = sGpuTexN.load(std::memory_order_relaxed);
}

void sendFrees(); // (below, with frame: a packet of frees alone, now)
void pushPacket(std::shared_ptr<Packet> p);
void charsRoomChanged(); // (room_chars.inc)

void roomChanged() {
  charsRoomChanged();
  // the next room's transition held closed until its light is drawn (litHold)
  sHoldArmed = on();
  sHoldLit = sLitCount.load(std::memory_order_acquire);
  sHoldOffered = false;
  sHoldAsked = 0;
  if (sHoldArmed) {
    (void)pipelinesWarm(); // (asked for now: built behind the transition, while the room loads)
  }
  if (sG.meshes.empty() && sG.texs.empty() && sG.texWait.empty()) {
    return;
  }
  Packet& p = packet();
  for (const auto& [k, s] : sG.meshes) {
    p.meshFree.push_back(s.id);
  }
  for (const auto& [k, s] : sG.texs) {
    p.texFree.push_back(s.id);
  }
  // (sent ones' and waiting ones' alike: a map still waiting is dropped from the queue, and the worker's erase of
  // an id it never made is nothing)
  sG.meshes.clear();
  sG.texs.clear();
  sG.texWrap.clear();
  sG.texWait.clear();
  sG.texWaitBytes = 0;
  // (this frame's uploads so far were the old keys': the worker frees before it uploads, so they'd stand)
  p.meshUps.clear();
  p.texUps.clear();
  sendFrees();
}

bool offer(const MeshDesc& mesh, bool dynamic, const Item& item) {
  if (!on() || mesh.pos == nullptr || mesh.idx == nullptr || mesh.nv == 0 || mesh.ni < 3 ||
      (item.a0 == 0 && !item.castOnly) || (item.castOnly && (!item.casts || item.decal != 0))) {
    return false;
  }
  static const bool noDyn = envOnK("TTYD_REMAKE_DEFERRED_NODYN"); // (tests: posed shapes left out)
  if (dynamic && noDyn) {
    return false;
  }
  Packet& p = packet();
  if (sG.items.size() >= kMaxItems) {
    return false;
  }
  // ---- the decals' projection (room_decal.inc): a decal drawn as its box (its mesh never drawn): B and B^-1
  const bool boxDecal = item.box && ((item.decal >= 1 && item.decal <= 5) || item.decal == 8);
  rdcl::A34 bx, bxInv;
  if (boxDecal) {
    std::memcpy(bx.m, item.boxMv, sizeof bx.m);
    if (!rdcl::inverse(bx, bxInv)) {
      return false; // (a flat box: nothing inside it)
    }
  }
  // ---- (the decals' projection)
  // the mesh: cached by its key and arrays (a posed one by its rest arrays: its indices and UVs never change)
  const MeshKey k{mesh.key, dynamic ? nullptr : mesh.pos, mesh.idx, mesh.nv, mesh.ni};
  auto it = sG.meshes.find(k);
  if (it == sG.meshes.end()) {
    auto up = std::make_shared<MeshUp>();
    up->id = sG.nextMesh++;
    interleave(mesh, up->verts);
    up->idx.assign(mesh.idx, mesh.idx + mesh.ni);
    p.meshUps.push_back(up);
    Seen sn{up->id, sG.frame};
    boxOf(mesh.pos, mesh.nv, sn.lo, sn.hi);
    it = sG.meshes.emplace(k, sn).first;
  }
  it->second.last = sG.frame;
  if (item.casts && item.decal == 0) {
    CastRec cr;
    cr.draw = uint32_t(p.draws.size());
    if (dynamic) {
      boxOf(mesh.pos, mesh.nv, cr.lo, cr.hi);
      float r2 = 0.0f, mid[3];
      for (int k = 0; k < 3; k++) {
        mid[k] = 0.5f * (cr.lo[k] + cr.hi[k]);
        r2 += 0.25f * (cr.hi[k] - cr.lo[k]) * (cr.hi[k] - cr.lo[k]);
      }
      const float rr = std::sqrt(r2);
      for (int k = 0; k < 3; k++) {
        cr.lo[k] = mid[k] - rr;
        cr.hi[k] = mid[k] + rr;
      }
    } else {
      std::copy(it->second.lo, it->second.lo + 3, cr.lo);
      std::copy(it->second.hi, it->second.hi + 3, cr.hi);
    }
    sG.casts.push_back(cr);
  }
  Draw d;
  d.mesh = it->second.id;
  if (dynamic && !boxDecal) {
    std::vector<float> v;
    interleave(mesh, v);
    d.dynOff = uint32_t(p.dynVerts.size() * 4);
    d.dynSize = uint32_t(v.size() * 4);
    p.dynVerts.insert(p.dynVerts.end(), v.begin(), v.end());
  }
  d.a0 = item.a0;
  d.d0 = item.d0;
  d.m0 = item.m0;
  d.p0 = item.p0;
  d.n0 = mesh.tan != nullptr ? item.n0 : 0;
  d.castOnly = item.castOnly;
  const uint32_t ids[5] = {d.a0, d.d0, d.m0, d.p0, d.n0};
  for (int s = 0; s < 5; s++) {
    const auto w = sG.texWrap.find(ids[s]);
    const int wv = w != sG.texWrap.end() ? w->second : (1 | 1 << 4);
    d.wrap[s][0] = wv & 15;
    d.wrap[s][1] = wv >> 4;
  }
  // (GX culls by its winding; a mirrored projection turns every triangle around: Aurora's own rule)
  const bool mirror = portWidescreenScaleX() < 0.0f;
  d.cull = item.cull == 0 ? 0 : mirror ? 3 - item.cull : item.cull;
  GpuItem g{};
  std::memcpy(g.mv, item.mv, sizeof g.mv);
  normalMatrix(item.mv, g.nm);
  std::memcpy(g.srt, item.srt, sizeof g.srt);
  for (int c = 0; c < 3; c++) {
    g.p1v[c] = item.param1v[c];
    g.edge[c] = item.edgeColour[c];
  }
  g.p1v[3] = item.k;
  g.edge[3] = item.alphaRef;
  g.misc[0] = item.emission;
  g.misc[1] = float(item.row);
  g.misc[2] = float(item.d0Uv);
  g.misc[3] = item.decalStrength;
  d.decal = item.decal == 10 || item.decal == 11 || item.decal == 12 ? item.decal
            : std::clamp(item.decal, 0, 8) == 6 ? 0
                                                : std::clamp(item.decal, 0, 8);
  // ---- the character passes (room_chars.inc): the silhouette's role; a fading shape's class and sort depth ----
  d.silRole = uint8_t(d.decal == 0 ? std::clamp(item.silRole, 0, 2) : 0);
  if (d.decal == 12) {
    d.fadeClass = item.fadeClass;
    float lo[3], hi[3];
    if (dynamic) {
      boxOf(mesh.pos, mesh.nv, lo, hi);
    } else {
      std::copy(it->second.lo, it->second.lo + 3, lo);
      std::copy(it->second.hi, it->second.hi + 3, hi);
    }
    float z = item.mv[2][3];
    for (int k = 0; k < 3; k++) {
      z += item.mv[2][k] * 0.5f * (lo[k] + hi[k]);
    }
    d.fwdZ = z;
    d.fwdRank = item.fadeClass == 0 ? 0 : item.fadeClass == 1 ? 1 : 2;
  }
  // ---- (end of the character passes' block) ----
  if (d.decal == 10) {
    // (Q29 5: the class, the depth write, the rank, translucency_render_order, the box centre's view z)
    d.fwdClass = std::clamp(item.fwdClass, 0, 3);
    d.fwdDepth = rdm::fwdDepthWrite(d.fwdClass, item.fwdBlendString);
    d.fwdRank = rdm::fwdRank(d.fwdClass, item.fwdBlendString);
    d.fwdOrder = item.renderOrder;
    d.fwdModel = item.model;
    d.fwdFlag = item.flagRank;
    float lo[3], hi[3];
    if (dynamic) {
      boxOf(mesh.pos, mesh.nv, lo, hi);
    } else {
      std::copy(it->second.lo, it->second.lo + 3, lo);
      std::copy(it->second.hi, it->second.hi + 3, hi);
    }
    float z = item.mv[2][3];
    for (int k = 0; k < 3; k++) {
      z += item.mv[2][k] * 0.5f * (lo[k] + hi[k]);
    }
    d.fwdZ = z;
  }
  if (d.decal == 8) {
    g.p1v[0] = item.decalI;
    g.p1v[1] = item.decalShadow;
  }
  uint32_t f = 0;
  f |= item.alphaTest ? kFAlpha : 0;
  f |= item.pattern && item.p0 != 0 ? kFPattern : 0;
  f |= item.aurora ? kFAurora : 0;
  f |= item.edge ? kFEdge : 0;
  f |= item.m0 != 0 ? kFM0 : 0;
  f |= item.bakeOcc ? kFOcc : 0;
  f |= item.bakeShadow ? kFShadow : 0;
  f |= item.bakeLum ? kFLum : 0;
  f |= item.srtOn ? kFSrt : 0;
  f |= item.face ? kFFace : 0;
  f |= item.ar ? kFAr : 0;
  f |= item.noSunShadow ? kFNss : 0;
  f |= uint32_t(d.decal) << 8;
  f |= item.additive ? kFAdditive : 0;
  f |= item.noStencilRecv ? kFNoRecv : 0;
  // (the emissive pattern program, a surface or its fade: its pattern in p0, emission.y in flags.w's high half)
  if (item.exEmit && item.p0 != 0 && !boxDecal && (d.decal == 0 || d.decal == 12)) {
    f |= kFExEmit;
    g.flags[3] = uint32_t(std::clamp(item.exEmitY, 0.0f, 1.0f) * 65535.0f + 0.5f) << 16;
  }
  // ---- the decals' projection (room_decal.inc): a surface's stencil bits; a decal's box (mv B, nm B^-1, srt0 the
  // rect (DP6 - DP4, DP7 - DP5, DP4, DP5), srt1 A (the box's +y in view space) and the paste type, flags.w the
  // exclusion state, after grass (16), the distance ramp (32); edge its screen rect, decalsFrame's)
  f |= item.mapModel ? kFMap : 0;
  f |= item.noPaperBit ? kFNoPaper : 0;
  f |= item.decalReceiver ? kFRecv : 0;
  if (boxDecal) {
    d.box = true;
    std::memcpy(g.mv, bx.m, sizeof g.mv);
    std::memcpy(g.nm, bxInv.m, sizeof g.nm);
    rdcl::rectOf(item.rect, g.srt[0]);
    const rdcl::V3 a = rdcl::boxUp(bxInv);
    g.srt[1][0] = a.x;
    g.srt[1][1] = a.y;
    g.srt[1][2] = a.z;
    g.srt[1][3] = item.paste == 1 ? 1.0f : 0.0f;
    g.edge[0] = g.edge[1] = -1.0f;
    g.edge[2] = g.edge[3] = 1.0f;
    g.flags[3] = uint32_t(std::clamp(item.excl, 0, 15)) | (item.afterGrass ? 16u : 0u) | (item.distAtten ? 32u : 0u);
    f &= ~kFSrt; // (texsrt0 dropped: the identity in all the data)
  }
  // ---- (the decals' projection)
  // ---- the normal map (remake_nmap_math.h): its UV's 2x3 and set
  f |= d.n0 != 0 && (d.decal == 0 || d.decal == 10) ? kFNmap : 0;
  g.nmap[0][0] = item.nmSrt[0];
  g.nmap[0][1] = item.nmSrt[2];
  g.nmap[0][2] = item.nmSrt[4];
  g.nmap[0][3] = item.nmUv0 ? 1.0f : 0.0f;
  g.nmap[1][0] = item.nmSrt[1];
  g.nmap[1][1] = item.nmSrt[3];
  g.nmap[1][2] = item.nmSrt[5];
  g.nmap[1][3] = 0.0f;
  // ---- (the normal map)
  g.flags[0] = f;
  g.flags[1] = item.fwdOpts;
  if (d.decal == 10) {
    g.p1v[0] = item.bloomMask;
  }
  // ---- the coating (room_coating.cpp): a coated surface recorded, its record's index + 1 in the item's flags.z
  if (item.coat.on && d.decal == 0 && rcoat::on()) {
    float lo[3], hi[3];
    if (dynamic) {
      boxOf(mesh.pos, mesh.nv, lo, hi);
    } else {
      std::copy(it->second.lo, it->second.lo + 3, lo);
      std::copy(it->second.hi, it->second.hi + 3, hi);
    }
    float z = item.mv[2][3];
    for (int k = 0; k < 3; k++) {
      z += item.mv[2][k] * 0.5f * (lo[k] + hi[k]);
    }
    g.flags[2] = rcoat::add(p.coat, uint32_t(p.draws.size()), z, item.coat, item.tm != 0);
    d.tm = item.tm;
  }
  // ---- (the coating)
  // ---- the tracing-paper leaves (remake_leaf_math.h): after every other forward draw (rank 3), blended over, no
  // depth write; the pictures' mapping in nmap0 (no normal map), its group in nmap1.x and the rest in nmap1.yzw,
  // the option bit 256; first into the layer pass (forwardPass)
  if (d.decal == 10 && item.leaf) {
    d.fwdRank = 3;
    d.fwdClass = rdm::kFwdOver;
    d.fwdDepth = false;
    d.n0 = 0;
    g.flags[0] &= ~uint32_t(kFNmap);
    std::copy(item.leafMap, item.leafMap + 4, g.nmap[0]);
    g.nmap[1][0] = float(item.leafGroup);
    g.nmap[1][1] = item.leafRest[0], g.nmap[1][2] = item.leafRest[1], g.nmap[1][3] = item.leafRest[2];
    g.p1v[1] = item.leafFloor;      // (1 - maxLayerAlpha: the back light's least weight)
    g.p1v[2] = item.leafAlphaScale; // (layerAlphaScale: the layer pass's thickness scale)
    g.flags[1] |= 256u;
    d.leaf = true;
  }
  // ---- (the tracing-paper leaves)
  if (d.decal == 12) {
    // (the model fade's constants: f, the type-4 flag, the element program, the opacity; its light options)
    g.p1v[0] = item.fadeF;
    g.p1v[1] = item.fadeT4;
    g.p1v[2] = float(item.fadeProgram);
    g.p1v[3] = item.fadeOpacity;
    g.misc[3] = item.fadeOpacity;
    g.flags[1] = item.fadeOpts;
  }
  sG.items.push_back(g);
  p.draws.push_back(d);
  return true;
}

namespace {
aurora::gfx::EncoderTaskId sTask = aurora::gfx::InvalidEncoderTask;

// the moments pass's uniform
struct CasU {
  float moment[4]; // x: 0.001 + extNewMethod (extShadowBias - 0.001) (Q26b 3); y the blur's side; z the final side
};

float det3(const rdm::M4& a, int r0, int r1, int r2, int c0, int c1, int c2) {
  return a.m[r0][c0] * (a.m[r1][c1] * a.m[r2][c2] - a.m[r1][c2] * a.m[r2][c1]) -
         a.m[r0][c1] * (a.m[r1][c0] * a.m[r2][c2] - a.m[r1][c2] * a.m[r2][c0]) +
         a.m[r0][c2] * (a.m[r1][c0] * a.m[r2][c1] - a.m[r1][c1] * a.m[r2][c0]);
}
float det4(const rdm::M4& a) {
  return a.m[0][0] * det3(a, 1, 2, 3, 1, 2, 3) - a.m[0][1] * det3(a, 1, 2, 3, 0, 2, 3) +
         a.m[0][2] * det3(a, 1, 2, 3, 0, 1, 3) - a.m[0][3] * det3(a, 1, 2, 3, 0, 1, 2);
}

// (game thread) the cascades (Q26b 1-5, Q27, Q28): the fit and the casters' cull are room_cascades.cpp's
// (rcas::fit); here their matrices into the view, the casters' draw bits, the receive's numbers into lu
void cascadeFrame(const Light& L, const AuroraSceneView& view, Packet& p, LightU& lu) {
  using namespace rdm;
  p.casSize = 0;
  if (!L.sunShadow) {
    return;
  }
  const Light::Shadow& sh = L.shadow;
  std::vector<rcas::Caster> casters;
  std::vector<uint32_t> castDraw;
  casters.reserve(sG.casts.size());
  castDraw.reserve(sG.casts.size());
  for (const CastRec& cr : sG.casts) {
    if (cr.draw >= p.draws.size() || cr.draw >= sG.items.size()) {
      continue;
    }
    rcas::Caster c;
    c.mv = sG.items[cr.draw].mv;
    std::copy(cr.lo, cr.lo + 3, c.lo);
    std::copy(cr.hi, cr.hi + 3, c.hi);
    casters.push_back(c);
    castDraw.push_back(cr.draw);
  }
  rcas::Frame fr;
  rcas::fit(sh, L.viewToRoomPos, view.proj, casters, fr);
  if (!fr.ok) {
    return;
  }
  const Splits& sp = fr.sp;
  M4 pr;
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 4; j++) {
      pr.m[i][j] = view.proj[i * 4 + j];
    }
  }
  const float detCam = det4(pr);
  for (int c = 0; c < 2; c++) {
    const rcas::Cascade& k = fr.c[c];
    if (!k.on) {
      continue;
    }
    const M4 mv = k.room * fr.viewToRoom;
    std::memcpy(lu.cas[c], mv.m, sizeof lu.cas[c]);
    std::memcpy(lu.casInv[c], k.roomInv.m, sizeof lu.casInv[c]);
    lu.casOn[c] = 1.0f;
    ViewU vu{};
    std::memcpy(vu.proj, mv.m, sizeof vu.proj);
    vu.misc[0] = sp.clamp ? 1.0f : 0.0f;
    p.casView[c] = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&vu), sizeof vu);
    p.casFlip[c] = (det4(mv) < 0.0f) != (detCam < 0.0f);
  }
  for (size_t i = 0; i < castDraw.size(); i++) {
    p.draws[castDraw[i]].cast |= fr.cast[i];
  }
  const float units = fr.units;
  lu.casSplit[0] = sp.range[1];
  lu.casSplit[1] = sp.range[2];
  lu.casSplit[2] = sh.far[3];
  lu.casSplit[3] = units;
  lu.casMisc[0] = sh.bias[0]; // (Q28-5: the preset's receiver-bias flag never read)
  lu.casMisc[1] = sh.bias[1];
  lu.casMisc[2] = sh.blendBand;
  p.casSize = 0;
  for (int c = 0; c < 2; c++) {
    shadowMapSizes(sh.mapSet, c, p.casDepth[c], p.casBlur, p.casFinal[c]);
    lu.layer[2 + c] = float(p.casFinal[c]);
    p.casSize = std::max(p.casSize, p.casFinal[c]);
  }
  lu.casOn[2] = sh.ddT0;
  lu.casOn[3] = sh.ddT1;
  for (int c = 0; c < 2; c++) {
    CasU cu{};
    cu.moment[0] = 0.001f + sh.extNew * (sh.extBias - 0.001f);
    cu.moment[1] = float(p.casBlur);
    cu.moment[2] = float(p.casFinal[c]);
    p.casUc[c] = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&cu), sizeof cu);
  }
  static int told = 0;
  static int toldPreset = -1;
  if (told < 2 || toldPreset != sp.preset) {
    told++;
    toldPreset = sp.preset;
    DLOG("cascades: preset %d, splits %.2f %.2f %.2f, extrude %.2f, %s box %s, %zu casters, maps %d, warp %s %s",
         sp.preset, sp.range[0], sp.range[1], sp.range[2], sp.extrude, fr.fixedBox ? "fixed" : "casters'",
         fr.clip ? "clipping" : "not clipping", casters.size(), p.casSize, fr.c[0].warped ? "on" : "off",
         fr.c[1].warped ? "on" : "off");
  }
}
void gbufTask(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
              size_t size, void*);
} // namespace

void gi(unsigned gen, int nx, int ny, int nz, const float org[3], const float step[3], const float* lobes,
        const float* yoff, const float* shadowLight) {
  if (!on()) {
    return;
  }
  auto d = std::make_shared<GiData>();
  d->gen = gen + 1; // (0: never uploaded)
  sGrid = {};
  if (nx > 0 && ny > 0 && nz > 0 && lobes != nullptr) {
    d->nx = nx, d->ny = ny, d->nz = nz;
    const size_t px = size_t(nx) + 2, pz = size_t(nz) + 2;
    for (auto& v : d->vol) {
      v.assign(px * pz * size_t(ny) * 4, 0);
    }
    for (int y = 0; y < ny; y++) {
      for (int z = 0; z < nz; z++) {
        for (int x = 0; x < nx; x++) {
          const float* l = lobes + ((size_t(y) * size_t(nz) + size_t(z)) * size_t(nx) + size_t(x)) * 12;
          const size_t at = ((size_t(y) * pz + size_t(z) + 1) * px + size_t(x) + 1) * 4;
          for (int a = 0; a < 4; a++) {
            for (int k = 0; k < 3; k++) {
              d->vol[a][at + size_t(k)] = half(l[a * 3 + k]);
            }
            d->vol[a][at + 3] = half(1.0f);
          }
        }
      }
    }
    if (shadowLight != nullptr) {
      d->sl.assign(px * pz * size_t(ny), 0);
      for (int y = 0; y < ny; y++) {
        for (int z = 0; z < nz; z++) {
          for (int x = 0; x < nx; x++) {
            d->sl[(size_t(y) * pz + size_t(z) + 1) * px + size_t(x) + 1] =
                half(shadowLight[(size_t(y) * size_t(nz) + size_t(z)) * size_t(nx) + size_t(x)]);
          }
        }
      }
    }
    if (yoff != nullptr) {
      d->yoff.resize(size_t(nx) * size_t(nz));
      for (size_t i = 0; i < d->yoff.size(); i++) {
        d->yoff[i] = half(yoff[i]);
      }
    }
    sGrid.on = true;
    sGrid.yoff = yoff != nullptr;
    sGrid.sl = shadowLight != nullptr;
    sGrid.n[0] = nx, sGrid.n[1] = ny, sGrid.n[2] = nz;
    std::copy(org, org + 3, sGrid.org);
    std::copy(step, step + 3, sGrid.step);
  }
  std::lock_guard lock{sDataMutex};
  sGiData = d;
}

void diffuseCube(const char*, int size, int mips, const uint32_t* texels) {
  if (!on()) {
    return;
  }
  static unsigned gen = 0;
  auto d = std::make_shared<CubeData>();
  d->gen = ++gen;
  sCubeHeld = texels != nullptr && size > 0 && mips > 0;
  if (sCubeHeld) {
    size_t n = 0;
    for (int m = 0; m < mips; m++) {
      const size_t s = size_t(std::max(1, size >> m));
      n += s * s;
    }
    d->size = size;
    d->mips = mips;
    d->texels.assign(texels, texels + 6 * n);
  }
  std::lock_guard lock{sDataMutex};
  sCubeData = d;
}

void frame(const Light& L) {
  if (!on() || !sG.cur || sG.frame != frameNow()) {
    return;
  }
  std::shared_ptr<Packet> p = std::move(sG.cur);
  sG.cur.reset();
  // (meshes and textures not offered for $TTYD_REMAKE_DEFERRED_KEEP frames: freed on the worker. 0, the default: kept
  // for the room, let go all at once by roomChanged. At 600 a house's inside, drawn alone, let the town's maps go after
  // 10 seconds, and walking out sent them all again in one frame (a building entry or exit with the
  // remake rooms on held frames, on a phone and on a desktop GPU))
  static const uint32_t keepFrames = [] {
    const char* e = std::getenv("TTYD_REMAKE_DEFERRED_KEEP");
    return e != nullptr && std::atoi(e) > 0 ? uint32_t(std::atoi(e)) : 0u;
  }();
  if (keepFrames > 0 && sG.frame - sG.lastSweep > 120) {
    sG.lastSweep = sG.frame;
    for (auto it = sG.meshes.begin(); it != sG.meshes.end();) {
      if (sG.frame - it->second.last > keepFrames) {
        p->meshFree.push_back(it->second.id);
        it = sG.meshes.erase(it);
      } else {
        ++it;
      }
    }
    for (auto it = sG.texs.begin(); it != sG.texs.end();) {
      if (sG.frame - it->second.last > keepFrames) {
        const uint32_t id = it->second.id;
        p->texFree.push_back(id);
        sG.texWrap.erase(id);
        for (auto w = sG.texWait.begin(); w != sG.texWait.end(); ++w) {
          if ((*w)->id == id) {
            sG.texWaitBytes -= (*w)->n;
            sG.texWait.erase(w);
            break;
          }
        }
        it = sG.texs.erase(it);
      } else {
        ++it;
      }
    }
  }
  {
    // the texture check (texMissDraw): what the worker's last frames drew without its mesh or a map, said at most
    // once a second (the flicker sweep's rows fail on it)
    static uint32_t draws = 0, maps = 0;
    static auto last = std::chrono::steady_clock::time_point{};
    draws += sMissDraws.exchange(0, std::memory_order_relaxed);
    maps += sMissMaps.exchange(0, std::memory_order_relaxed);
    const auto now = std::chrono::steady_clock::now();
    if ((draws != 0 || maps != 0) && now - last >= std::chrono::seconds(1)) {
      last = now;
      DLOG("texcheck: %u draw(s) left out and %u map(s) stood in: not on the GPU when drawn (a pop or a swap on "
           "screen)", draws, maps);
      draws = maps = 0;
    }
  }
  // the new maps sent, a few MB a frame (uploadBudget; a map not there yet: its surface waits a frame or two)
  // (in a room's held transition: in batches, the room's draws held back until the last is sent, holdUploadBudget)
  bool holdDraws = false;
  if (!sG.texWait.empty()) {
    // (and while the room's cover holds for its other loads, past litHold's own few seconds: remake_3d.cpp
    // coverHeld; and a set begun behind the cover goes on in batches to its end if the cover lifts first: the rest
    // in one frame, on screen, was a stall of seconds, 12-05)
    const bool held = sHoldArmed || sCovered;
    static bool sTail = false;
    sTail = sTail || held;
    const bool batched = sTail && uploadBudget() == SIZE_MAX && holdUploadBudget() != SIZE_MAX;
    const size_t budget = batched ? holdUploadBudget() : uploadBudget();
    static size_t sSaid = 0; // (a big set said once in the flight record: what a room's load asked for)
    if (sG.texWaitBytes >= (size_t(64) << 20) && sG.texWaitBytes > sSaid * 2) {
      sSaid = sG.texWaitBytes;
      portFlightMark("remake G-buffer maps: %zu new (%zu MB), sent %s", sG.texWait.size(), sG.texWaitBytes >> 20,
                     batched                    ? "in batches behind the transition"
                     : budget == SIZE_MAX       ? "at once"
                                                : "a few MB a frame ($TTYD_REMAKE_DEFERRED_UPLOAD_MB)");
      DLOG("G-buffer maps: %zu new (%zu MB), sent %s", sG.texWait.size(), sG.texWaitBytes >> 20,
           batched ? "in batches behind the transition" : "at once");
    }
    size_t sent = 0, k = 0;
    while (k < sG.texWait.size() && (k == 0 || sent + sG.texWait[k]->n <= budget)) {
      sent += sG.texWait[k]->n;
      p->texUps.push_back(std::move(sG.texWait[k]));
      k++;
    }
    sG.texWait.erase(sG.texWait.begin(), sG.texWait.begin() + std::ptrdiff_t(k));
    sG.texWaitBytes -= sent;
    if (sG.texWait.empty()) {
      sG.texWaitBytes = 0;
      sSaid = 0;
    } else {
      holdDraws = batched && held; // (behind the black: the G-buffer drawn once every map is there; shown, a
                                   // surface whose map isn't sent yet waits a frame or two, as before)
    }
    if (sG.texWait.empty()) {
      sTail = false;
    }
  }
  if (p->draws.empty() && p->meshUps.empty() && p->texUps.empty() && p->meshFree.empty() && p->texFree.empty()) {
    return;
  }
  AuroraSceneView view;
  uint32_t w = 0, h = 0;
  if (holdDraws || !aurora_scene_view(&view) || !portRoomLightSceneSize(&w, &h) || w == 0 || h == 0) {
    p->draws.clear(); // (uploads and frees still go)
  }
  if (sTask == aurora::gfx::InvalidEncoderTask) {
    sTask = aurora::gfx::register_encoder_task_type({.label = "Remake G-buffer", .callback = gbufTask});
    if (sTask == aurora::gfx::InvalidEncoderTask) {
      return;
    }
  }
  if (!p->draws.empty()) {
    if (sHoldArmed && !sHoldOffered) { // (the room drawn: the transition's hold may run to kHoldDrawn, litHold)
      sHoldOffered = true;
    }
    charsFrame(L, view, *p); // (room_chars.inc: before the items go, it sets the silhouette's slots in them)
    decalsFrame(view, *p);   // (room_decal.inc: the decals' rects, cull and cap, in the items too)
    ViewU vu{};
    std::memcpy(vu.proj, view.proj, sizeof vu.proj);
    vu.misc[1] = L.shadeW; // (W: t2's bake packing, the rooms spec 2.4)
    std::memcpy(vu.toRoom, L.viewToRoom, sizeof vu.toRoom);
    auTable(vu.auG);
    p->view = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&vu), sizeof vu);
    p->items = aurora::gfx::push_storage(reinterpret_cast<const uint8_t*>(sG.items.data()),
                                         sG.items.size() * sizeof(GpuItem));
    LightU lu{};
    static const float tol = [] {
      const char* e = std::getenv("TTYD_REMAKE_DEFERRED_DTOL");
      return e != nullptr ? float(std::atof(e)) : 2e-5f;
    }();
    lu.mode[0] = float(debugView());
    lu.mode[1] = tol;
    lu.mode[2] = float(w);
    lu.mode[3] = float(h);
    std::memcpy(lu.toRoom, L.viewToRoom, sizeof lu.toRoom);
    std::memcpy(lu.toRoomPos, L.viewToRoomPos, sizeof lu.toRoomPos);
    for (int k = 0; k < 3; k++) {
      lu.sun[k] = L.sunView[k];
      lu.sunRgb[k] = L.sunRgb[k];
      lu.ambient[k] = L.ambient[k];
      lu.diffMul[k] = L.diffMul[k];
      lu.giOrg[k] = sGrid.org[k];
      lu.giStep[k] = sGrid.step[k];
      lu.giN[k] = float(sGrid.n[k]);
    }
    lu.sun[3] = L.sunShadow ? 1.0f : 0.0f;
    lu.diffMul[3] = sCubeHeld ? 1.0f : 0.0f;
    lu.rot[0] = L.rotH;
    lu.rot[1] = L.rotV;
    lu.giOrg[3] = sGrid.on ? 1.0f : 0.0f;
    lu.giStep[3] = sGrid.yoff ? 1.0f : 0.0f;
    lu.giN[3] = L.indirect;
    lu.giMisc[0] = L.indirectSat;
    lu.shadow[0] = L.darkness;
    lu.shadow[1] = L.toOcclusion;
    lu.shadow[2] = L.mulRatio;
    lu.shadow[3] = L.aoMix;
    lu.ibl[0] = L.iblK;
    lu.ibl[1] = L.iblKexp;
    std::memcpy(lu.rows, L.rows, sizeof lu.rows);
    for (int k = 0; k < 3; k++) {
      lu.specMul[k] = L.specMul[k];
      lu.metalMul[k] = L.metalMul[k];
      lu.up[k] = L.upView[k];
    }
    lu.rot[2] = L.exposure;
    lu.rot2[0] = L.rotHMetal;
    lu.rot2[1] = L.rotVMetal;
    lu.ssrA[0] = L.ssr ? 1.0f : 0.0f;
    lu.ssrA[1] = L.ssrNy;
    lu.ssrA[2] = L.ssrNyAbs;
    lu.ssrA[3] = L.ssrRayZ;
    lu.up[3] = L.ssrDirect;
    lu.rot[3] = checkOn() ? 1.0f : 0.0f;
    lu.layer[0] = L.ssrForward ? 1.0f : 0.0f;
    lu.ssao[0] = L.ssao ? 1.0f : 0.0f;
    lu.ssao[1] = L.ssaoRadius;
    lu.ssao[2] = L.ssaoBias;
    lu.ssao[3] = L.ssaoPower;
    for (int c = 0; c < 3; c++) {
      lu.shc[c] = L.shadowColor[c];
    }
    lu.shl[0] = L.shadeBs;
    lu.shl[1] = L.shadeBegin;
    lu.sl0[0] = sGrid.sl ? 1.0f : 0.0f;
    lu.sl0[1] = L.shadeBright ? -L.shadeP : L.shadeP;
    lu.sl0[2] = L.shadeEl;
    lu.sl0[3] = L.shadeEh;
    lu.sl1[0] = L.shadeIpera;
    lu.sl1[1] = L.shadeW;
    {
      static const std::pair<float, float> shift = [] {
        float x = 0.0f, y = 0.0f;
        if (const char* e = std::getenv("TTYD_REMAKE_DEFERRED_CHECK_SHIFT")) {
          std::sscanf(e, "%f,%f", &x, &y);
        }
        return std::pair<float, float>{x, y};
      }();
      lu.chk[0] = shift.first;
      lu.chk[1] = shift.second;
    }
    lu.layer[1] = L.gcParts ? 1.0f : 0.0f;
    // the reflection coating (its plane this frame and a picture for it)
    std::memcpy(lu.coatM, L.coat.toPlane, sizeof lu.coatM);
    for (int c = 0; c < 3; c++) {
      lu.coatI[c] = L.coat.intensity[c];
    }
    lu.coatI[3] = L.coat.on && L.coat.tex != 0 ? 1.0f : 0.0f;
    lu.coatK[0] = L.coat.bakeK;
    lu.coatK[1] = L.coat.dynK;
    lu.coatK[2] = L.coat.useDetail;
    lu.coatK[3] = L.skipSun ? 1.0f : 0.0f;
    p->coatTex = lu.coatI[3] > 0.5f ? L.coat.tex : 0;
    cascadeFrame(L, view, *p, lu);
    // ---- the lamps (room_lamps.cpp): this frame's list and shadow slots; each sun caster also a lamp caster of the
    // slots its sphere (its box through its model-view, view space) meets (Draw::cast bits 2, 3)
    p->lamps = rlmp::take(view.proj);
    if (p->lamps) {
      for (const CastRec& cr : sG.casts) {
        if (cr.draw >= p->draws.size() || cr.draw >= sG.items.size()) {
          continue;
        }
        const rdm::M4 m = rowsOf(sG.items[cr.draw].mv);
        rdm::V3 lo = rdm::v3(3e38f), hi = rdm::v3(-3e38f);
        for (int k = 0; k < 8; k++) {
          const rdm::V3 q = rdm::xformDiv(m, rdm::v3((k & 1) ? cr.hi[0] : cr.lo[0], (k & 2) ? cr.hi[1] : cr.lo[1],
                                                     (k & 4) ? cr.hi[2] : cr.lo[2]));
          lo = rdm::v3(std::min(lo.x, q.x), std::min(lo.y, q.y), std::min(lo.z, q.z));
          hi = rdm::v3(std::max(hi.x, q.x), std::max(hi.y, q.y), std::max(hi.z, q.z));
        }
        const float c[3] = {0.5f * (lo.x + hi.x), 0.5f * (lo.y + hi.y), 0.5f * (lo.z + hi.z)};
        p->draws[cr.draw].cast |= uint8_t(rlmp::casterSlots(*p->lamps, c, rdm::len(hi - lo) * 0.5f) << 2);
      }
    }
    // ---- (the lamps)
    p->light = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(&lu), sizeof lu);
    p->lu = std::make_shared<LightU>(lu);
    p->w = w;
    p->h = h;
    std::memcpy(p->viewport, view.viewport, sizeof p->viewport);
    p->depthRange[0] = view.depthRange[0];
    p->depthRange[1] = view.depthRange[1];
    if (p->view.size == 0 || p->items.size == 0 || p->light.size == 0) {
      p->draws.clear();
    }
  }
  // the forward translucents' order (Q29 5, Q31 3), per shape: the rank (addmul, blend, the rest),
  // translucency_render_order descending, within one model the 0x400 / 0x200 flags' rank descending, the box centre
  // back to front (the view's z ascending: GX looks down -z)
  p->fwd.clear();
  for (size_t i = 0; i < p->draws.size(); i++) {
    if (p->draws[i].decal == 10) {
      p->fwd.push_back(uint32_t(i));
    }
  }
  std::stable_sort(p->fwd.begin(), p->fwd.end(), [&](uint32_t a, uint32_t b) {
    const Draw& x = p->draws[a];
    const Draw& y = p->draws[b];
    if (x.fwdRank != y.fwdRank) {
      return x.fwdRank < y.fwdRank;
    }
    if (x.fwdOrder != y.fwdOrder) {
      return x.fwdOrder > y.fwdOrder;
    }
    if (x.fwdModel == y.fwdModel && x.fwdFlag != y.fwdFlag) {
      return x.fwdFlag > y.fwdFlag; // (Q31 3: 100 for 0x400 + 10 for 0x200, within one model)
    }
    return x.fwdZ < y.fwdZ;
  });
  // ---- the coating (room_coating.cpp): its order and records (none when the draws went)
  if (p->draws.empty()) {
    p->coat = {};
  }
  rcoat::finish(p->coat);
  // ---- (the coating)
  pushPacket(std::move(p));
}

// a packet to the worker. A task never replayed leaves its packet behind: the oldest past six is dropped, its draws
// with it, but its uploads and frees go with this one (dropped, a map was never made though its key stood, its surface
// never drawn again; a free, the last room's GPU copy held for the run)
void pushPacket(std::shared_ptr<Packet> p) {
  p->seq = ++sG.seq;
  {
    std::lock_guard lock{sPacketMutex};
    sPackets[p->seq] = p;
    while (sPackets.size() > 6) {
      std::shared_ptr<Packet> old = std::move(sPackets.begin()->second);
      sPackets.erase(sPackets.begin());
      const std::set<uint32_t> freedMesh(p->meshFree.begin(), p->meshFree.end()),
          freedTex(p->texFree.begin(), p->texFree.end());
      for (auto& m : old->meshUps) {
        if (freedMesh.count(m->id) == 0) { // (made, then freed by this one: neither)
          p->meshUps.push_back(std::move(m));
        }
      }
      for (auto& t : old->texUps) {
        if (freedTex.count(t->id) == 0) {
          p->texUps.push_back(std::move(t));
        }
      }
      p->meshFree.insert(p->meshFree.end(), old->meshFree.begin(), old->meshFree.end());
      p->texFree.insert(p->texFree.end(), old->texFree.begin(), old->texFree.end());
    }
  }
  const TaskPayload tp{p->seq};
  if (!aurora::gfx::push_encoder_task(sTask, &tp, sizeof tp)) {
    std::lock_guard lock{sPacketMutex};
    // (keep the uploads and frees for the next packet: re-queue them)
    sPackets.erase(tp.seq);
    Packet& next = packet();
    for (auto& m : p->meshUps) {
      next.meshUps.push_back(m);
    }
    for (auto& t : p->texUps) {
      next.texUps.push_back(t);
    }
    next.meshFree.insert(next.meshFree.end(), p->meshFree.begin(), p->meshFree.end());
    next.texFree.insert(next.texFree.end(), p->texFree.begin(), p->texFree.end());
  }
}

void sendFrees() {
  if (sTask == aurora::gfx::InvalidEncoderTask || !sG.cur) {
    return; // (no task made yet: nothing on the GPU; else they go with the next frame's packet)
  }
  std::shared_ptr<Packet> p = std::move(sG.cur);
  sG.cur.reset();
  p->draws.clear(); // (the frame's draws so far, for the last room's keys)
  sG.items.clear();
  sG.casts.clear();
  pushPacket(std::move(p));
}

// ------------------------------------------------------------------------------------- the render worker ---
namespace {

constexpr const char* kGbufWgsl = R"(
struct View {
  proj: mat4x4f,
  misc: vec4f,
  to_room0: vec4f, to_room1: vec4f, to_room2: vec4f,
  au_g: array<vec4f, 256>,
};
struct Item {
  mv0: vec4f, mv1: vec4f, mv2: vec4f,
  nm0: vec4f, nm1: vec4f, nm2: vec4f,
  srt0: vec4f, srt1: vec4f,
  p1v: vec4f,
  edge: vec4f,
  misc: vec4f,
  flags: vec4u,
  nmap0: vec4f, nmap1: vec4f,
};
@group(0) @binding(0) var<uniform> view: View;
@group(0) @binding(1) var<storage, read> items: array<Item>;
@group(1) @binding(0) var a0_t: texture_2d<f32>;
@group(1) @binding(1) var a0_s: sampler;
@group(1) @binding(2) var d0_t: texture_2d<f32>;
@group(1) @binding(3) var d0_s: sampler;
@group(1) @binding(4) var m0_t: texture_2d<f32>;
@group(1) @binding(5) var m0_s: sampler;
@group(1) @binding(6) var p0_t: texture_2d<f32>;
@group(1) @binding(7) var p0_s: sampler;
@group(1) @binding(8) var n0_t: texture_2d<f32>; // (the normal map: BC5 SNORM, -1..1 as sampled)
@group(1) @binding(9) var n0_s: sampler;

const F_ALPHA = 1u;
const F_PATTERN = 2u;
const F_EDGE = 4u;
const F_M0 = 8u;
const F_OCC = 16u;
const F_SHADOW = 32u;
const F_LUM = 64u;
const F_SRT = 128u;
const F_FACE = 16384u;
const F_AR = 8192u;
const F_NSS = 32768u;
const F_ADDITIVE = 4096u;
const F_NMAP = 1048576u;
const F_AURORA = 2097152u;
const F_EXEMIT = 4194304u;

struct VIn {
  @location(0) pos: vec3f,
  @location(1) nrm: vec3f,
  @location(2) uv0: vec2f,
  @location(3) uv1: vec2f,
  @location(4) uv2: vec2f,
  @location(5) uv3: vec2f,
  @location(6) tan: vec4f,
  @builtin(instance_index) inst: u32,
};
struct VOut {
  @builtin(position) clip: vec4f,
  @location(0) n: vec3f,
  @location(1) uv0: vec2f,
  @location(2) uv1: vec2f,
  @location(3) uv2: vec2f,
  @location(4) uv3: vec2f,
  @location(5) @interpolate(flat) inst: u32,
  @location(6) vp: vec3f,
  @location(7) t: vec4f,
};

// the normal map's UV (remake_nmap_math.h nmUv): _u0 or _u1 through its texsrt's 2x3
fn nmap_uv(it: Item, uv0: vec2f, uv1: vec2f) -> vec2f {
  let s = select(uv1, uv0, it.nmap0.w > 0.5);
  return vec2f(dot(it.nmap0.xyz, vec3f(s, 1.0)), dot(it.nmap1.xyz, vec3f(s, 1.0)));
}
// the bent normal (remake_nmap_math.h perturb): N and T each normalised, B = cross(N, T) w, nz = sqrt(sat(1 - x^2 -
// y^2)), n = x T + y B + nz N, not normalised after
fn nmap_n(nn: vec3f, t: vec4f, x: vec2f) -> vec3f {
  let tt = normalize(t.xyz);
  let b = cross(nn, tt) * select(-1.0, 1.0, t.w >= 0.0);
  return tt * x.x + b * x.y + nn * sqrt(clamp(1.0 - x.x * x.x - x.y * x.y, 0.0, 1.0));
}

// (rows uploaded as vec4s: v * M is M (row-major) times v, as room_light.cpp's)
@vertex
fn vs_main(in: VIn) -> VOut {
  let it = items[in.inst];
  let p = vec4f(in.pos, 1.0);
  let v = vec3f(dot(it.mv0, p), dot(it.mv1, p), dot(it.mv2, p));
  var o: VOut;
  o.clip = vec4f(v, 1.0) * view.proj;
  o.n = vec3f(dot(it.nm0.xyz, in.nrm), dot(it.nm1.xyz, in.nrm), dot(it.nm2.xyz, in.nrm));
  o.uv0 = in.uv0;
  o.uv1 = in.uv1;
  o.uv2 = in.uv2;
  o.uv3 = in.uv3;
  o.inst = in.inst;
  o.vp = v;
  // (the tangent by the model-view's own 3x3, no inverse transpose; w passed on)
  o.t = vec4f(dot(it.mv0.xyz, in.tan.xyz), dot(it.mv1.xyz, in.tan.xyz), dot(it.mv2.xyz, in.tan.xyz), in.tan.w);
  return o;
}

// the sun's casters (Q26b 3): view.proj is the cascade's (view points to its map); depth clamp (view.misc.x):
// the rasteriser keeps what lies nearer the light than the near side, its depth written clamped to 0..1 below
struct COut {
  @builtin(position) clip: vec4f,
  @location(0) uv0: vec2f,
  @location(1) zw: vec2f,
  @location(2) @interpolate(flat) inst: u32,
};
@vertex
fn vs_cast(in: VIn) -> COut {
  let it = items[in.inst];
  let p = vec4f(in.pos, 1.0);
  let v = vec3f(dot(it.mv0, p), dot(it.mv1, p), dot(it.mv2, p));
  let c = vec4f(v, 1.0) * view.proj;
  var o: COut;
  o.clip = c;
  o.zw = c.zw;
  if (view.misc.x > 0.5) {
    o.clip.z = clamp(c.z, 0.0, max(c.w, 0.0));
  }
  o.uv0 = in.uv0;
  o.inst = in.inst;
  return o;
}
@fragment
fn fs_cast(in: COut) -> @builtin(frag_depth) f32 {
  let it = items[in.inst];
  let f = it.flags.x;
  var uv = in.uv0;
  if ((f & F_SRT) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let a = textureSample(a0_t, a0_s, uv);
  let ab = textureSampleBias(a0_t, a0_s, uv, -0.5);
  let card = (f & F_FACE) != 0u;
  if ((card && ab.a <= it.edge.w) || (!card && (f & F_ALPHA) != 0u && a.a < it.edge.w)) {
    discard; // (a paper card's caster: its hard cut, Q30-1)
  }
  return clamp(in.zw.x / in.zw.y, 0.0, 1.0);
}

// the pattern lerp's S (Q20d): f = p < 0.5 ? p : 1 - p; c = 0.5 (2f)^k; S = p < 0.5 ? c : 1 - c
fn pattern_s(p: f32, k: f32) -> f32 {
  let f = select(1.0 - p, p, p < 0.5);
  let c = 0.5 * pow(max(2.0 * f, 0.0), k);
  return select(1.0 - c, c, p < 0.5);
}

struct FOut {
  @location(0) t0: vec4f,
  @location(1) t1: vec4f,
  @location(2) t2: vec4f,
  @location(3) t3: vec4f,
  @location(4) t4: u32,
};

// the aurora sheet's gradient noise (relay 489: at UV0 x param_1v.xy; its hash and gradients not stated: ours, a
// standard 2D gradient noise, about -0.7..0.7)
// the aurora sheet's gradient noise (Q37a 2, program 97): each corner's gradient from the CPU's table (fp32 FMA hash,
// the sin with its round-toward-zero reduction); a corner outside the table (cx -8..23, cy -8..7) from the same hash in
// the shader (REMAKE_GAP(Q37a 2.3): this GPU's sin, not the RZ model: other patches there)
fn au_hash(a: f32) -> f32 {
  let s = sin(a) * 43758.5469;
  return s - floor(s);
}
fn au_corner(c: vec2f) -> vec2f {
  let ix = i32(c.x) + 8;
  let iy = i32(c.y) + 8;
  if (ix >= 0 && ix < 32 && iy >= 0 && iy < 16) {
    let k = iy * 32 + ix;
    let q = view.au_g[k / 2];
    return select(q.xy, q.zw, (k & 1) == 1);
  }
  let a1 = fma(c.y, 56.7869987, c.x * 12.9898005);
  let a2 = fma(c.y + 10.0, 56.7869987, fma(c.x + 10.0, 12.9898005, 782.330017));
  return vec2f(fma(2.0, au_hash(a1), -1.0), fma(2.0, au_hash(a2), -1.0));
}
fn au_noise(p: vec2f) -> f32 {
  let c = floor(p);
  let fr = p - c;
  let sv = fr * fr * (3.0 - 2.0 * fr);
  // (the dot products take the FADED offsets s - corner, Q37a 2.4; blended in y by sy, then in x by sx, 2.5)
  let n00 = dot(sv, au_corner(c));
  let n01 = dot(sv - vec2f(0.0, 1.0), au_corner(c + vec2f(0.0, 1.0)));
  let n10 = dot(sv - vec2f(1.0, 0.0), au_corner(c + vec2f(1.0, 0.0)));
  let n11 = dot(sv - vec2f(1.0, 1.0), au_corner(c + vec2f(1.0, 1.0)));
  let a = n00 + sv.y * (n01 - n00);
  let b = n10 + sv.y * (n11 - n10);
  return a + sv.x * (b - a);
}

@fragment
fn fs_main(in: VOut) -> FOut {
  let it = items[in.inst];
  let f = it.flags.x;
  // _a0 through texsrt0 (sRGB decoded by its view: Q1, I-7.1)
  var uv = in.uv0;
  if ((f & F_SRT) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  // (every map sampled in uniform control flow, chosen after)
  let a_plain = textureSample(a0_t, a0_s, uv);
  let a_bias = textureSampleBias(a0_t, a0_s, uv, -0.5); // (a paper card's: LOD bias -0.5, Q30-1)
  let card = (f & F_FACE) != 0u;
  let a = select(a_plain, a_bias, card);
  let p = textureSample(p0_t, p0_s, in.uv3).r; // (Q20d: _p0 at the raw UV3, repeat)
  let pe = textureSample(p0_t, p0_s, uv); // (the emissive pattern program's _p0: on the albedo's own UVs)
  let duv = select(select(in.uv1, in.uv0, it.misc.z < 0.5), in.uv3, it.misc.z > 2.5);
  let d = textureSample(d0_t, d0_s, duv);
  let m = textureSample(m0_t, m0_s, in.uv1);
  let ntx = textureSample(n0_t, n0_s, nmap_uv(it, in.uv0, in.uv1)).rg; // (the normal map's texel, -1..1)
  // (a paper card: the hard cut, discarded at alpha <= alpha_ref, Q30-1; else the alpha test's own)
  if ((card && a.a <= it.edge.w) || (!card && (f & F_ALPHA) != 0u && a.a < it.edge.w)) {
    discard;
  }
  var alb = a.rgb;
  if ((f & F_PATTERN) != 0u) {
    alb = mix(it.p1v.rgb, alb, pattern_s(p, it.p1v.w));
  }
  // the paper edge (Q20c): _u2.x >= 0.5, its colour linear as stored
  let edge = (f & F_EDGE) != 0u && in.uv2.x >= 0.5;
  // an aurora sheet (relay 489, Q20b): _a0's RGB a palette (strips at u 0.125 and 0.375, the base at 0.625), its
  // alpha the leaf pattern: albedo = mix(base, mix(colA, colB, w), leaf), colA at v = UV0.v 2 k, colB at
  // v = 1.5 - fract(param_1v.z (0.5 - 0.5 V.x)) + 0.5 x the gradient noise at UV0 x param_1v.xy (Q37a 2), V the
  // WORLD direction to the eye (Q37a 3), UV0 texsrt0's; w the UV3 mask (_p0, white
  // without one); F0 / gloss _d0's two tones at (0.25, 0.5) ground and (0.75, 0.5) leaf, mixed by the leaf alpha
  var dd = d;
  if ((f & F_AURORA) != 0u) {
    let ve = -in.vp;
    let vdir = normalize(vec3f(dot(view.to_room0.xyz, ve), dot(view.to_room1.xyz, ve), dot(view.to_room2.xyz, ve)));
    let base_c = textureSampleLevel(a0_t, a0_s, vec2f(0.625, 0.5), 0.0).rgb;
    let col_a = textureSampleLevel(a0_t, a0_s, vec2f(0.125, uv.y * 2.0 * it.p1v.w), 0.0).rgb;
    let nz = select(0.0, au_noise(uv * it.p1v.xy), any(it.p1v.xy != vec2f(0.0)));
    let col_b = textureSampleLevel(a0_t, a0_s, vec2f(0.375, 1.5 - fract(it.p1v.z * (0.5 - 0.5 * vdir.x)) + 0.5 * nz),
                                   0.0).rgb;
    alb = mix(base_c, mix(col_a, col_b, p), a.a);
    if (edge) {
      alb = it.edge.rgb;
    }
    let d_ground = textureSampleLevel(d0_t, d0_s, vec2f(0.25, 0.5), 0.0);
    let d_leaf = textureSampleLevel(d0_t, d0_s, vec2f(0.75, 0.5), 0.0);
    dd = mix(d_ground, d_leaf, a.a);
  }
  if (edge) {
    alb = it.edge.rgb;
  }
  // the emissive pattern program (rooms spec 2.2, 12.2): where its pattern's alpha is, the pattern's colour painted in
  // by alpha x emission.y, and the glow alpha x emission.x (0..10); none on the paper edge. Elsewhere the surface is
  // plain lit: the whole surface taking emission.x blew the Pianta Parlor's crowd stands out white
  var emi = it.misc.x;
  if ((f & F_EXEMIT) != 0u) {
    let we = select(pe.a, 0.0, edge);
    alb = mix(alb, pe.rgb, we * f32(it.flags.w >> 16u) / 65535.0);
    emi = clamp(we * it.misc.x, 0.0, 10.0);
  }
  let has_m = (f & F_M0) != 0u;
  let occ = select(1.0, m.r, has_m && (f & F_OCC) != 0u);
  let g = select(1.0, m.g, has_m && (f & F_SHADOW) != 0u);
  let l = select(0.0, m.b, has_m && (f & F_LUM) != 0u);
  // t1 (Q18): the view normal's spheremap of |z|, its z sign in the 2-bit alpha; blue 0.1 x emission.x
  var n = normalize(in.n);
  if ((f & F_NMAP) != 0u) {
    n = nmap_n(n, in.t, ntx); // (the normal map, in view space: the view's rows a rotation; encoded unnormalised)
  }
  if ((f & F_FACE) != 0u && dot(n, in.vp) > 0.0) {
    n = -n; // (a paper card: its lit side is the camera's, 6.2)
  }
  let k = 1.0 / sqrt(8.0 * abs(n.z) + 8.0);
  var o: FOut;
  o.t0 = vec4f(clamp(alb, vec3f(0.0), vec3f(1.0)), occ);
  // (its alpha's two bits: the z sign (>= 0.5 non-negative) and the after-reflection bit, 1/3 or 2/3: Q30-4)
  let arb = (f & F_AR) != 0u;
  o.t1 = vec4f(n.xy * k + vec2f(0.5), clamp(0.1 * emi, 0.0, 1.0),
               select(select(1.0, 2.0 / 3.0, arb), select(0.0, 1.0 / 3.0, arb), n.z < 0.0));
  // t2 (Q16, Q18): F0, 1 - gloss (the roughness), the bake's packed sun z, the row; edge pixels F0 0, roughness 1.
  // z (rooms spec 2.4): the bake's G + B (each behind its option: off G 1, B 0), s = 1 - (G + B) / 2,
  // z = (2s - 1)(1 - W) + W when s >= 0.5, else 2sW (W = BufferLevel / 255 with highLuminance, else 0: z = 1 - min(G + B, 1))
  let hw = view.misc.y;
  let bs = 1.0 - 0.5 * (g + l);
  let bz = clamp(select(2.0 * bs * hw, (2.0 * bs - 1.0) * (1.0 - hw) + hw, bs >= 0.5), 0.0, 1.0);
  o.t2 = vec4f(select(dd.r, 0.0, edge), select(1.0 - dd.g, 1.0, edge), bz, it.misc.y / 255.0);
  o.t3 = vec4f(l, g, occ, 1.0);
  // the stencil bits (Q30-3, Q30-4): 0x01 no sun shadow, 0x08 after reflection, 0x40 a paper card
  o.t4 = select(0u, 1u, (f & F_NSS) != 0u) | select(0u, 8u, arb) |
         select(0u, 64u, (f & F_FACE) != 0u && (f & 262144u) == 0u) |
         select(0u, 16u, (f & 65536u) != 0u) | // (0x10: a stencil-shadow caster's shape, room_chars.inc)
         select(0u, 128u, (f & 131072u) != 0u) | select(0u, 32u, (f & 524288u) != 0u); // (the decals' map, receiver)
  return o;
}

// a decal over the surfaces (Q22(1)): its picture through texsrt0, its strength; the blend states do the over / min /
// max per target (gbufBuild). kind 1 base, 2 detail, 3 occlusion, 4 shadow, 5 multimap; 6 the detail decal's second
// draw (its hard replaces)
fn fs_decal_body(in: VOut, rep: bool) -> FOut {
  let it = items[in.inst];
  let f = it.flags.x;
  var uv = in.uv0;
  if ((f & F_SRT) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let a = textureSample(a0_t, a0_s, uv);
  let duv = select(select(in.uv1, in.uv0, it.misc.z < 0.5), in.uv3, it.misc.z > 2.5);
  let d = textureSample(d0_t, d0_s, duv);
  // (an eye's: the LOD bias -0.5 fetch and the texture's LOD, from the UV's derivatives in texels)
  let ab = textureSampleBias(a0_t, a0_s, uv, -0.5);
  let tsz = vec2f(textureDimensions(a0_t));
  let ddx = dpdx(uv * tsz);
  let ddy = dpdy(uv * tsz);
  let lod = 0.5 * log2(max(max(dot(ddx, ddx), dot(ddy, ddy)), 1e-12));
  let kind = select((f >> 8u) & 15u, 6u, rep);
  let k = clamp(it.misc.w, 0.0, 1.0);
  var o: FOut;
  if (kind == 11u) {
    // a paper eye (Q30-1: g_trans after the opaque cards, farthest first, no depth write): its coverage
    // sat((a' - 0.5 + w) / 2w), a' = sat(a (1 + 0.25 max(f, 0))), w = 0.45 / max(1 - f, 1) + 0.05; only the albedo
    // blends, by coverage x opacity
    let ap = clamp(ab.a * (1.0 + 0.25 * max(lod, 0.0)), 0.0, 1.0);
    let w = 0.45 / max(1.0 - lod, 1.0) + 0.05;
    let cov = clamp((ap - 0.5 + w) / (2.0 * w), 0.0, 1.0);
    if (cov <= 0.0) {
      discard;
    }
    o.t0 = vec4f(ab.rgb, cov * k);
    return o;
  }
  // a = tex.a x opacity (Q25c)
  let al = a.a * k;
  if (kind == 7u) {
    // a forward draw over the surfaces (blended, never in the G-buffer: integration 3.4): its pixels marked (row
    // 255) where it shows, as GX's alpha test (> 2/255) or, added, its colour; the light pass keeps the scene's light
    // there until the forward pass is the deferred path's own
    let shows = select(al, max(a.r, max(a.g, a.b)) * k, (f & F_ADDITIVE) != 0u);
    if (shows <= 2.0 / 255.0) {
      discard;
    }
    o.t0 = vec4f(0.0);
    o.t1 = vec4f(0.0);
    o.t2 = vec4f(0.0, 0.0, 0.0, 1.0);
    o.t3 = vec4f(0.0);
    return o;
  }
  if (kind == 1u || kind == 2u || kind == 6u) {
    if (al < 0.5 / 255.0) {
      discard;
    }
    if (kind == 6u) {
      // the detail decal's replaces on every surviving fragment (Q25b): t2.a 0 (row 0), t1.b its emission
      // _a0.a x opacity x emission.x x 0.1
      o.t0 = vec4f(0.0);
      o.t1 = vec4f(0.0, 0.0, clamp(al * it.misc.x * 0.1, 0.0, 1.0), 0.0);
      o.t2 = vec4f(0.0);
      o.t3 = vec4f(0.0);
      return o;
    }
    o.t0 = vec4f(a.rgb, al);
    o.t1 = vec4f(0.0);
    o.t2 = vec4f(d.r, 1.0 - d.g, 0.0, al);
    o.t3 = vec4f(0.0, 0.0, 1.0, al);
    return o;
  }
  // (min / max targets: 1 / 0 leave them as they are)
  var occ = 1.0;
  var sun = 1.0;
  var sh = 1.0;
  if (kind == 3u) {
    occ = 1.0 - al * (1.0 - a.r);
  } else if (kind == 4u) {
    sh = 1.0 - al * (1.0 - a.r); // (Q25a: g into the shadow result, t3.w)
  } else {
    occ = mix(1.0, a.r, k);
    sun = mix(1.0, a.g, k);
  }
  o.t0 = vec4f(0.0, 0.0, 0.0, occ);
  o.t1 = vec4f(0.0);
  o.t2 = vec4f(0.0, 0.0, 1.0 - sun, 0.0);
  o.t3 = vec4f(1.0, sun, occ, sh);
  return o;
}

// (the detail decal's second draw, its hard replaces: kind 6 by its own entry point; the item's flags say 2)
@fragment
fn fs_decal(in: VOut) -> FOut {
  return fs_decal_body(in, false);
}

@fragment
fn fs_decal_rep(in: VOut) -> FOut {
  return fs_decal_body(in, true);
}

struct L {
  mode: vec4f,
  to_room: array<vec4f, 3>,
  to_room_pos: array<vec4f, 3>,
  sun: vec4f,
  sun_rgb: vec4f,
  ambient: vec4f,
  diff_mul: vec4f,
  rot: vec4f,
  gi_org: vec4f,
  gi_step: vec4f,
  gi_n: vec4f,
  gi_misc: vec4f,
  shadow: vec4f,
  ibl: vec4f,
  spec_mul: vec4f,
  metal_mul: vec4f,
  rot2: vec4f,
  ssr_a: vec4f,
  up: vec4f,
  rows: array<vec4f, 256>,
};
@group(2) @binding(0) var<uniform> ld: L;
@group(2) @binding(1) var lt0: texture_2d<f32>;
@group(2) @binding(2) var lt2: texture_2d<f32>;
@group(2) @binding(3) var lt3: texture_2d<f32>;
@group(2) @binding(4) var lxw: texture_2d<f32>;
@group(2) @binding(5) var lgd: texture_depth_2d;
@group(2) @binding(6) var lsd: texture_2d<f32>;

// a light decal (Q26a): added into the HDR frame after the light, on the deferred surfaces under it (the G-buffer's
// and the scene's depth the same there, it on or in front of them): tex_c x I x tex.a x opacity x dA_c x e24 x Sh x
// AO, then the frame's exposure; r0 1, facing 1, W 0
@fragment
fn fs_light_decal(in: VOut) -> @location(0) vec4f {
  let it = items[in.inst];
  let f = it.flags.x;
  var uv = in.uv0;
  if ((f & F_SRT) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let tex = textureSampleLevel(a0_t, a0_s, uv, 0.0);
  let p = vec2i(in.clip.xy);
  let gd = textureLoad(lgd, p, 0);
  let sd = textureLoad(lsd, p, 0).r;
  let tol = max(1e-7, ld.mode.y * sd);
  if (gd <= 0.0 || abs(gd - sd) > tol || in.clip.z < gd - tol) {
    discard;
  }
  let g0 = textureLoad(lt0, p, 0);
  let g2 = textureLoad(lt2, p, 0);
  let g3 = textureLoad(lt3, p, 0);
  let xw = textureLoad(lxw, p, 0);
  let row_raw = u32(g2.a * 255.0 + 1e-3);
  if (row_raw == 255u) {
    discard;
  }
  let r0 = ld.rows[min(row_raw, 63u) * 4u];
  let da = g0.rgb * (1.0 - g2.r * r0.x);
  let vb = select(1.0, min(1.0, (1.0 - g2.b) / (1.0 - view.misc.y)), view.misc.y < 1.0); // (2.4: (1 - z) / (1 - W))
  let vg = 1.0 + r0.y * (vb - 1.0);
  let sh = clamp(1.0 - it.p1v.y * (1.0 - min(vg, xw.x)), 0.0, 1.0);
  let ao = min(xw.y, g3.z);
  let add = tex.rgb * da * (it.p1v.x * tex.a * clamp(it.misc.w, 0.0, 1.0) * r0.w * sh * ao * ld.rot.z);
  return vec4f(max(add, vec3f(0.0)), 0.0);
}
)";

// the cascades' full-screen passes (Q26b 3-4): depth to moments, then the 7-tap Gaussian across, then down
constexpr const char* kCasWgsl = R"(
struct CU {
  moment: vec4f,
};
@group(0) @binding(0) var dsrc: texture_depth_2d;
@group(0) @binding(1) var<uniform> cu: CU;
@group(1) @binding(0) var src: texture_2d<f32>;
@vertex
fn vs_full(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  let p = vec2f(f32((i << 1u) & 2u), f32(i & 2u));
  return vec4f(p * 2.0 - 1.0, 0.0, 1.0);
}
// every pass reads with a white border (Q28-3): off the map, depth 1 / moments (1, 1)
fn moment_at(q: vec2i) -> vec2f {
  if (any(q < vec2i(0)) || any(q >= vec2i(textureDimensions(dsrc)))) {
    return vec2f(1.0);
  }
  let m = min(textureLoad(dsrc, q, 0) + cu.moment.x, 1.0);
  return vec2f(m, m * m);
}
// a copy at the same size, else the 2 x 2 gather about the texel's centre, averaged (Q28-1)
@fragment
fn fs_moments(@builtin(position) q: vec4f) -> @location(0) vec4f {
  let ds = vec2f(textureDimensions(dsrc));
  if (u32(ds.x) == u32(cu.moment.y)) {
    return vec4f(moment_at(vec2i(q.xy)), 0.0, 0.0);
  }
  let t = q.xy / cu.moment.y * ds - vec2f(0.5);
  let i0 = vec2i(floor(t));
  let m = 0.25 * (moment_at(i0) + moment_at(i0 + vec2i(1, 0)) + moment_at(i0 + vec2i(0, 1)) + moment_at(i0 + vec2i(1, 1)));
  return vec4f(m, 0.0, 0.0);
}
fn src_at(q: vec2i) -> vec2f {
  if (any(q < vec2i(0)) || any(q >= vec2i(textureDimensions(src)))) {
    return vec2f(1.0);
  }
  return textureLoad(src, q, 0).rg;
}
const W = array<f32, 4>(0.196, 0.179, 0.136, 0.087);
fn blur(q: vec2i, step: vec2i) -> vec4f {
  var s = vec2f(0.0);
  for (var i = -3; i <= 3; i++) {
    s += W[abs(i)] * src_at(q + step * i);
  }
  return vec4f(s, 0.0, 0.0);
}
// the up-scale (Q28-1): the blurred map read linear at the final map's texel centres
@fragment
fn fs_up(@builtin(position) q: vec4f) -> @location(0) vec4f {
  let n = vec2f(textureDimensions(src));
  let t = q.xy / cu.moment.z * n - vec2f(0.5);
  let i0 = vec2i(floor(t));
  let f = t - floor(t);
  let m = mix(mix(src_at(i0), src_at(i0 + vec2i(1, 0)), f.x), mix(src_at(i0 + vec2i(0, 1)), src_at(i0 + vec2i(1, 1)), f.x), f.y);
  return vec4f(m, 0.0, 0.0);
}
@fragment
fn fs_blur_h(@builtin(position) q: vec4f) -> @location(0) vec4f {
  return blur(vec2i(q.xy), vec2i(1, 0));
}
@fragment
fn fs_blur_v(@builtin(position) q: vec4f) -> @location(0) vec4f {
  return blur(vec2i(q.xy), vec2i(0, 1));
}
)";

constexpr const char* kApplyWgsl = R"(
// (after room_light.cpp's uniform block: u, VsOut, vs_main, to_linear, to_display)
struct L {
  mode: vec4f,
  to_room: array<vec4f, 3>,
  to_room_pos: array<vec4f, 3>,
  sun: vec4f,
  sun_rgb: vec4f,
  ambient: vec4f,
  diff_mul: vec4f,
  rot: vec4f,
  gi_org: vec4f,
  gi_step: vec4f,
  gi_n: vec4f,
  gi_misc: vec4f,
  shadow: vec4f,
  ibl: vec4f,
  spec_mul: vec4f,
  metal_mul: vec4f,
  rot2: vec4f,
  ssr_a: vec4f,
  up: vec4f,
  rows: array<vec4f, 256>,
  cas: array<mat4x4f, 2>,
  cas_inv: array<mat4x4f, 2>,
  cas_split: vec4f,
  cas_misc: vec4f,
  cas_on: vec4f,
  layer: vec4f,
  ssao: vec4f,
  chk: vec4f,
  sl0: vec4f,
  sl1: vec4f,
  shc: vec4f,
  shl: vec4f,
  coat_m: array<vec4f, 3>,
  coat_i: vec4f,
  coat_k: vec4f,
};

// the probe shadow (shadowLight, the probe set's): its sample at a view point (trilinear; the padded zero border
// across x and z, clamped up and down; 0 with no shadowLight)
fn probe_s(v: vec3f) -> f32 {
  if (lu.sl0.x <= 0.5) {
    return 0.0;
  }
  let rp = room_pos(v);
  let nn = lu.gi_n.xyz;
  let fx = (rp.x - lu.gi_org.x) / lu.gi_step.x;
  let fz = (rp.z - lu.gi_org.z) / lu.gi_step.z;
  var yo = 0.0;
  if (lu.gi_step.w > 0.5) {
    yo = textureSampleLevel(giy, lin, vec2f((fx + 0.5) / nn.x, (fz + 0.5) / nn.z), 0.0).r;
  }
  let fy = (rp.y - yo - lu.gi_org.y) / lu.gi_step.y;
  return textureSampleLevel(slt, lin, vec3f((fx + 1.5) / (nn.x + 2.0), (fz + 1.5) / (nn.z + 2.0), (fy + 0.5) / nn.y),
                            0.0).r;
}

// its curve: x by the signed intensity P0 (> 0 shadow, < 0 bright, 0 none), then the enhance (EL, EH); r
fn probe_curve(s: f32) -> f32 {
  let x0 = clamp(s, 0.0, 1.0);
  let pp = select(0.0, lu.sl0.y, lu.sl0.x > 0.5);
  let ii = abs(pp);
  var x = 1.0;
  if (pp > 0.0) {
    x = clamp(1.0 - ii * (1.0 - x0), 0.0, 1.0);
  } else if (pp < 0.0) {
    x = clamp(ii * x0, 0.0, 1.0);
  }
  let el = lu.sl0.z;
  let eh = lu.sl0.w;
  let lraw = x + el * (x * x - x);
  let lo = lraw + max(0.0, el - 1.0) * (x * x * x * x - lraw);
  let y = 1.0 - x;
  let hraw = y + eh * (y * y - y);
  let hi = hraw + max(0.0, eh - 1.0) * (y * y * y * y - hraw);
  let cl = 0.25 * clamp(el - 1.0, 0.0, 1.0);
  let ch = 0.25 * clamp(eh - 1.0, 0.0, 1.0);
  let tt = clamp((x - cl) / (1.0 - cl - ch), 0.0, 1.0);
  return lo + tt * tt * (3.0 - 2.0 * tt) * (1.0 - lo - hi);
}

fn probe_r(v: vec3f) -> f32 {
  return probe_curve(probe_s(v));
}

// the shadow factor per channel: 1 + SC (V - 1), plus with the lift step(V >= t) (max(BS, 1) - 1) ((V - t)/(1 - t))^3
fn shade_f(vv: f32, lift: bool) -> vec3f {
  var f = vec3f(1.0) + lu.shc.rgb * (vv - 1.0);
  let t = lu.shl.y;
  if (lift && vv >= t) {
    let c = (vv - t) / (1.0 - t);
    f += vec3f((max(lu.shl.x, 1.0) - 1.0) * c * c * c);
  }
  return f;
}
@group(0) @binding(1) var<uniform> lu: L;
@group(0) @binding(2) var t0: texture_2d<f32>;
@group(0) @binding(3) var t1: texture_2d<f32>;
@group(0) @binding(4) var t2: texture_2d<f32>;
@group(0) @binding(5) var t3: texture_2d<f32>;
@group(0) @binding(6) var gdepth: texture_depth_2d;
@group(0) @binding(7) var sdepth: texture_2d<f32>;
@group(0) @binding(8) var cmaps: texture_2d_array<f32>;
@group(0) @binding(9) var dcube: texture_cube<f32>;
@group(0) @binding(10) var gi0: texture_3d<f32>;
@group(0) @binding(11) var gi1: texture_3d<f32>;
@group(0) @binding(12) var gi2: texture_3d<f32>;
@group(0) @binding(13) var gi3: texture_3d<f32>;
@group(0) @binding(14) var giy: texture_2d<f32>;
@group(0) @binding(15) var lin: sampler;
@group(0) @binding(16) var scube: texture_cube<f32>;
@group(0) @binding(17) var mcube: texture_cube<f32>;
@group(0) @binding(18) var trace: texture_2d<f32>;
// the check's tap ($TTYD_REMAKE_DEFERRED_CHECK): 16 pixels on a 4 x 4 grid, 36 vec4s each (inputs and every term)
@group(0) @binding(19) var<storage, read_write> tap: array<vec4f>;
@group(0) @binding(21) var scol: texture_2d<f32>;   // (the scene as GX drew it: a kept GameCube part's texture)
@group(0) @binding(22) var snrm: texture_2d<f32>;   // (the scene's normals)
@group(0) @binding(23) var aot: texture_2d<f32>;    // (the SSAO, Q30-3)
@group(0) @binding(24) var stn: texture_2d<u32>;    // (the G-buffer's stencil bits: rdm kSt*)
@group(0) @binding(25) var slt: texture_3d<f32>;    // (shadowLight, Q30-2)
@group(0) @binding(20) var coat_t: texture_2d<f32>; // (the reflection coating's plane picture)
var<private> t_lobe: array<vec4f, 4>;
var<private> t_dif = vec3f(0.0);
var<private> t_cs = vec3f(0.0);
var<private> t_tr = vec4f(0.0);
var<private> t_tg = 0.0;
var<private> t_c0 = vec4f(0.0);
var<private> t_c1 = vec4f(0.0);
var<private> t_c2 = vec4f(0.0);
var<private> t_c3 = vec4f(0.0);

fn unpack_normal(t: vec4f) -> vec3f {
  let e = t.xy - vec2f(0.5);
  let az = clamp(1.0 - 8.0 * dot(e, e), 0.0, 1.0);
  let s = sqrt(8.0 * az + 8.0);
  return vec3f(e * s, select(az, -az, t.w < 0.5));
}

fn reversed() -> bool {
  return u.misc.x > 0.5;
}

// (rows uploaded as vec4s: v * M is M (row-major) times v)
fn view_at(px: vec2f, d: f32) -> vec3f {
  let ndc = vec2f((px.x - u.viewport.x) / u.viewport.z * 2.0 - 1.0,
                  1.0 - (px.y - u.viewport.y) / u.viewport.w * 2.0);
  let z = (d - u.tgt.z) / max(u.tgt.w - u.tgt.z, 1e-6);
  let h = vec4f(ndc, z, 1.0) * u.inv_proj;
  return h.xyz / h.w;
}

fn room_dir(d: vec3f) -> vec3f {
  return vec3f(dot(lu.to_room[0].xyz, d), dot(lu.to_room[1].xyz, d), dot(lu.to_room[2].xyz, d));
}
fn room_pos(v: vec3f) -> vec3f {
  let h = vec4f(v, 1.0);
  return vec3f(dot(lu.to_room_pos[0], h), dot(lu.to_room_pos[1], h), dot(lu.to_room_pos[2], h));
}

// the cube's turn (4.5): about X by -V, about Y by H, z flipped (room_refl.cpp's cube_dir)
fn cube_dir(r: vec3f, h: f32, v: f32) -> vec3f {
  let cv = cos(-v);
  let sv = sin(-v);
  let y1 = r.y * cv - r.z * sv;
  let z1 = r.y * sv + r.z * cv;
  let ch = cos(h);
  let sh = sin(h);
  return vec3f(r.x * ch + z1 * sh, y1, -(-r.x * sh + z1 * ch));
}

// the probes (4.2): four volumes trilinear, a transparent black border across x and z (one black texel padded
// round them), the edge kept up and down; heights from the column's floor (Q22 yoffset); the HL2 basis
fn gi_at(p: vec3f, n: vec3f) -> vec3f {
  if (lu.gi_org.w < 0.5) {
    return vec3f(0.0);
  }
  let nn = lu.gi_n.xyz;
  let fx = (p.x - lu.gi_org.x) / lu.gi_step.x;
  let fz = (p.z - lu.gi_org.z) / lu.gi_step.z;
  var yo = 0.0;
  if (lu.gi_step.w > 0.5) {
    yo = textureSampleLevel(giy, lin, vec2f((fx + 0.5) / nn.x, (fz + 0.5) / nn.z), 0.0).r;
  }
  let fy = (p.y - yo - lu.gi_org.y) / lu.gi_step.y;
  let c = vec3f((fx + 1.5) / (nn.x + 2.0), (fz + 1.5) / (nn.z + 2.0), (fy + 0.5) / nn.y);
  let a0 = textureSampleLevel(gi0, lin, c, 0.0).rgb;
  let a1 = textureSampleLevel(gi1, lin, c, 0.0).rgb;
  let a2 = textureSampleLevel(gi2, lin, c, 0.0).rgb;
  let a3 = textureSampleLevel(gi3, lin, c, 0.0).rgb;
  t_lobe = array<vec4f, 4>(vec4f(a0, 1.0), vec4f(a1, 1.0), vec4f(a2, 1.0), vec4f(a3, 1.0));
  let s6 = 0.40824829;
  let s3 = 0.57735027;
  let s2 = 0.70710678;
  let d0 = -s6 * n.x + s3 * n.y - s2 * n.z;
  let d1 = -s6 * n.x + s3 * n.y + s2 * n.z;
  let d2 = 2.0 * s6 * n.x + s3 * n.y;
  return a0 * (d0 * clamp(d0, 0.0, 1.0)) + a1 * (d1 * clamp(d1, 0.0, 1.0)) + a2 * (d2 * clamp(d2, 0.0, 1.0)) +
         a3 * (0.5 - 0.5 * n.y);
}

fn gi_saturate(c: vec3f, s: f32) -> vec3f {
  let mx = max(c.x, max(c.y, c.z));
  if (s < 0.0) {
    return mix(c, vec3f(mx), -s);
  }
  if (s > 0.0) {
    let mn = min(c.x, min(c.y, c.z));
    let k = mx / max(mx - mn, 1e-4);
    return mix(c, (c - vec3f(mn)) * k, s);
  }
  return c;
}

// the cascades (Q26b 3-5, Q27; Q7, Q10). One bilinear fetch of the blurred moments, the border white
fn cas_moments(c: i32, uv: vec2f) -> vec2f {
  let sz = lu.layer[2 + c];
  let t = vec2f(uv.x * sz - 0.5, (1.0 - uv.y) * sz - 0.5);
  let i0 = vec2i(floor(t));
  let f = t - floor(t);
  var m: array<vec2f, 4>;
  for (var k = 0; k < 4; k++) {
    let q = i0 + vec2i(k & 1, k >> 1);
    if (any(q < vec2i(0)) || any(q >= vec2i(i32(sz)))) {
      m[k] = vec2f(1.0);
    } else {
      m[k] = textureLoad(cmaps, q, c, 0).rg;
    }
  }
  return mix(mix(m[0], m[1], f.x), mix(m[2], m[3], f.x), f.y);
}
// one cascade's p at the receiver pv (after its normal offset): d = sat(z / w + bias), Chebyshev with variance at
// least 1e-4, then the distance fade with the occluder rebuilt at the receiver's texel through the inverse (Q10)
fn cas_one(c: i32, pv: vec3f) -> f32 {
  let h = vec4f(pv, 1.0) * lu.cas[c];
  if (h.w <= 0.0) {
    // behind the warp's eye: off the map, the white border (Q26b: p = 1); tapped as d = 0, moments (1, 1)
    t_c0 = vec4f(1.0, 1.0, 0.0, f32(c));
    t_c1 = vec4f(1.0, 0.0, 1.0, 1.0);
    return 1.0;
  }
  let ndc = h.xyz / h.w;
  let d = clamp(ndc.z + lu.cas_misc[c], 0.0, 1.0);
  let m = cas_moments(c, ndc.xy * 0.5 + vec2f(0.5));
  var p = 1.0;
  if (d > m.x) {
    let vv = max(m.y - m.x * m.x, 1e-4);
    let t = d - m.x;
    p = vv / (vv + t * t);
  }
  let pc = p;
  var dist = 0.0;
  let t1 = lu.cas_on.w;
  if (t1 > 0.0 && p < 1.0) {
    let o4 = vec4f(ndc.xy, m.x, 1.0) * lu.cas_inv[c];
    dist = length(o4.xyz / o4.w - room_pos(pv));
    let t0 = lu.cas_on.z;
    p = p + clamp((dist - t0) / (t1 - t0), 0.0, 1.0) * (1.0 - p);
  }
  t_c0 = vec4f(m, d, f32(c));
  t_c1 = vec4f(pc, dist, p, 0.0);
  return p;
}
// the pick (Q26b 5) by the view depth before the normal offset (the remake's units), strict: cascade 0 (into 1
// only with cascadeBorderBlendBand > 0), cascade 1 faded to lit over the band, beyond it lit
fn cascade_p(v: vec3f, off: vec3f) -> f32 {
  let depth = -v.z * lu.cas_split.w;
  let band = lu.cas_split.z;
  let pv = v + off;
  t_c3 = vec4f(pv, 1.0);
  var p = 1.0;
  var fade = 0.0;
  var blend = 0.0;
  if (depth < lu.cas_split.x) {
    p = cas_one(0, pv);
    if (lu.cas_misc.z > 0.0) {
      blend = clamp((depth - (lu.cas_split.x - band)) / band, 0.0, 1.0);
      p = mix(p, cas_one(1, pv), blend);
    }
  } else if (depth < lu.cas_split.y) {
    let p1 = cas_one(1, pv);
    fade = clamp((depth - (lu.cas_split.y - band)) / band, 0.0, 1.0);
    p = p1 + fade * (1.0 - p1);
  } else {
    t_c0 = vec4f(0.0, 0.0, 0.0, -1.0);
  }
  t_c2 = vec4f(depth, fade, p, blend);
  return p;
}

// the screen fog over view point v, on exposed linear light (room_light.cpp's fog_amount and fogged, lin)
fn fog_amount(v: vec3f) -> f32 {
  var a = 0.0;
  let rel = v - u.fog_from.xyz;
  if (u.fog_d.w > 0.5) {
    var range = u.fog_d.y - u.fog_d.x;
    if (abs(range) < 1.0) {
      range = 1.0;
    }
    let s = clamp((length(rel) - u.fog_d.x) / range, 0.0, 1.0);
    let e = u.fog_d.z;
    a = select(1.0 - pow(1.0 - s, -e), pow(max(s, 1e-6), e), e >= 0.0);
  }
  if (u.fog_h.w > 0.5 && dot(rel, u.fog_up.xyz) >= u.fog_from.w) {
    var range = u.fog_h.y - u.fog_h.x;
    if (abs(range) < 1e-4) {
      range = 1e-4;
    }
    let h = dot(rel, u.fog_up.xyz) + u.fog_up.w;
    let t = clamp((h - u.fog_h.x) / range, 0.0, 1.0);
    a = max(a, pow(max(t, 1e-6), u.fog_h.z));
  }
  return clamp(a, 0.0, 1.0);
}
fn fogged(rgb: vec3f, v: vec3f) -> vec3f {
  if (u.fog_c.w < 0.5) {
    return rgb;
  }
  let a = fog_amount(v);
  return select(mix(rgb, u.fog_l.rgb, a), rgb + u.fog_l.rgb * a, u.fog_c.w > 1.5);
}

// the split sum's directional albedo for F0 0 (A) and 1 (B): Karis's analytic fit (room_refl.cpp's dfg)
fn dfg(nv: f32, rough: f32) -> vec2f {
  let c0 = vec4f(-1.0, -0.0275, -0.572, 0.022);
  let c1 = vec4f(1.0, 0.0425, 1.04, -0.04);
  let r = rough * c0 + c1;
  let a004 = min(r.x * r.x, exp2(-9.28 * nv)) * r.x + r.y;
  let ab = vec2f(-1.04, 1.04) * a004 + r.zw;
  return vec2f(ab.y, ab.x + ab.y);
}

// the trace's gates (room_refl.cpp's trace_gate, Q21-10): the up component past the threshold, the ray's view z
fn trace_gate(n: vec3f, r: vec3f) -> f32 {
  let ny0 = dot(n, lu.up.xyz);
  let ny = mix(ny0, abs(ny0), lu.ssr_a.z);
  let t = max(lu.ssr_a.w, -0.999);
  let wz = min(max(0.3 * (1.0 - 0.9 * abs(t)), 0.01), t + 1.0);
  return clamp(20.0 * (ny - lu.ssr_a.y), 0.0, 1.0) * clamp((t - r.z) / max(wz, 1e-4), 0.0, 1.0);
}

// the sun lobe (Q19c): GGX D (rho floor 0.04, alpha rho^2, 1/pi in), height-correlated Smith, Schlick F with f90
// sat(25 F0 e28); f = clamp(F D Vis) before N.L
fn sun_lobe_f(n: vec3f, v: vec3f, l: vec3f, f0: f32, rho: f32, e28: f32) -> f32 {
  let h = normalize(v + l);
  let nl = max(dot(n, l), 0.0) + 1e-5;
  let nv = max(dot(n, v), 0.0) + 1e-5;
  let nh = clamp(dot(n, h), 0.0, 1.0);
  let vh = clamp(dot(v, h), 0.0, 1.0);
  let rr = max(rho, 0.04);
  let al = rr * rr;
  let a2 = al * al;
  let den = nh * nh * (a2 - 1.0) + 1.0;
  let d = a2 / (den * den) / 3.14159265;
  let vis = 0.5 / (nl * (al + nv * (1.0 - al)) + nv * (al + nl * (1.0 - al)));
  let f90 = clamp(25.0 * f0 * e28, 0.0, 1.0);
  let f = f0 + (f90 - f0) * pow(1.0 - vh, 5.0);
  return clamp(f * d * vis, 0.0, 1.0);
}

// the SSAO (Q30-3) into its own target (cleared 1): on the paper characters' pixels (the G-buffer's surface the
// scene's, rows 14 / 15), 20 depth taps of the scene's depth (the world occludes the characters): 5 centres (0, 0),
// (-0.5, 0), (0, 0.5), (0.5, 0), (0, -0.5) x R px, each with 4 taps 4 texels away across and down; R = max(26.08
// radius (1 / (1 + 0.005 z^2) + 0.1 c), 12), c = (ix & 1) + (iy & 1); a tap max(0, n.dir - bias) / (1 + 5 d^2), d
// and z in the remake's units; A = sat(1 - 0.1 S), the SSAO A^(2 power). Above 900 lines the pixel sizes x h / 900
// (the spec's advice). Every number here is the behaviour the rooms' SSAO spec (Q30(3)) states: the radius formula
// with its 26.08, 0.005 and 12 px floor, the checker c, the 1 + 5 d^2 tap weight, the 0.1 sum scale; the code is ours
const SSAO_C = array<vec2f, 5>(vec2f(0.0, 0.0), vec2f(-0.5, 0.0), vec2f(0.0, 0.5), vec2f(0.5, 0.0), vec2f(0.0, -0.5));
const SSAO_T = array<vec2f, 4>(vec2f(4.0, 0.0), vec2f(-4.0, 0.0), vec2f(0.0, 4.0), vec2f(0.0, -4.0));
@fragment
fn fs_ssao(in: VsOut) -> @location(0) vec4f {
  let p = vec2i(in.pos.xy);
  if (lu.ssao.x < 0.5) {
    return vec4f(1.0);
  }
  let dg = textureLoad(gdepth, p, 0);
  let ds = textureLoad(sdepth, p, 0).r;
  let same = dg > 0.0 && abs(dg - ds) <= max(1e-7, lu.mode.y * ds);
  if (!same || (textureLoad(stn, p, 0).r & 64u) == 0u) {
    return vec4f(1.0); // (the paper cards' bit, 0x40)
  }
  let n = unpack_normal(textureLoad(t1, p, 0));
  let size = lu.mode.zw;
  let units = length(lu.to_room_pos[0].xyz);
  let v = view_at(in.pos.xy, ds);
  let z = -v.z * units;
  let sc = max(size.y / 900.0, 1.0);
  let c = f32((p.x & 1) + (p.y & 1));
  let r = max(26.08 * sc * lu.ssao.y * (1.0 / (1.0 + 0.005 * z * z) + 0.1 * c), 12.0 * sc);
  let lim = vec2i(size) - vec2i(1);
  var sum = 0.0;
  for (var k = 0; k < 5; k++) {
    let cuv = (vec2f(p) + vec2f(0.5)) / size + SSAO_C[k] * r / size;
    for (var j = 0; j < 4; j++) {
      let tuv = clamp(cuv + SSAO_T[j] * sc / size, vec2f(0.0), vec2f(1.0));
      let q = clamp(vec2i(tuv * size), vec2i(0), lim);
      let d = textureLoad(sdepth, q, 0).r;
      if (d <= 0.0) {
        continue; // (nothing drawn there: no occluder)
      }
      let dv = (view_at(tuv * size, d) - v) * units;
      let dl = length(dv);
      if (dl > 0.0) {
        sum += max(0.0, dot(n, dv / dl) - lu.ssao.z) / (1.0 + 5.0 * dl * dl);
      }
    }
  }
  let a = clamp(1.0 - 0.1 * sum, 0.0, 1.0);
  let ao = pow(a, 2.0 * lu.ssao.w);
  if (lu.rot.w > 0.5) {
    let cell = vec2i(floor((vec2f(p) + vec2f(0.5)) / size * 4.0 - lu.chk.xy));
    let mid = vec2i(floor((vec2f(cell) + vec2f(0.5) + lu.chk.xy) * size / 4.0));
    if (all(p == mid) && all(cell >= vec2i(0)) && all(cell < vec2i(4))) {
      let b = u32(cell.y * 4 + cell.x) * 43u;
      tap[b + 37u] = vec4f(z, c, r, sum);
      tap[b + 38u] = vec4f(ao, 1.0, sc, 0.0);
    }
  }
  return vec4f(ao, 0.0, 0.0, 1.0);
}

// (the light pass's second target: the shadow result x and w, for the light decals)
var<private> o_xw = vec2f(1.0);
// (its blue: the row's bloom mask (e8) where the light pass lit the pixel, the forward draws blending over it; the
// bloom's bright pass keeps a pixel out by it, room_light.cpp)
var<private> o_mask = 0.0;
struct AOut {
  @location(0) c: vec4f,
  @location(1) xw: vec4f,
};
@fragment
fn fs_main(in: VsOut) -> AOut {
  var o: AOut;
  o.c = light_px(in);
  o.xw = vec4f(o_xw, o_mask, 0.0);
  return o;
}

// ---- the screen-space reflection's source (room_refl.cpp roomSsrRun): this frame's lit colour before any specular
// (the remake's lit buffer at its reflection pass), unfogged and exposed, at every G-buffer pixel, also those a
// GameCube draw covers in the scene ----
var<private> o_lit_on = false;
var<private> o_lit = vec3f(0.0);
@fragment
fn fs_lit(in: VsOut) -> AOut {
  o_lit_on = true;
  var o: AOut;
  _ = light_px(in);
  o.c = vec4f(o_lit, 1.0);
  o.xw = vec4f(o_xw, o_mask, 0.0);
  return o;
}
// ----

// the reflection coating's plane: where the ray from view point vp along rd meets the plane's picture (its local
// z = 0, x and y within +-0.5, facing +z; lu.coat_m the view to its local volume): xy its uv (x + 0.5, 0.5 - y),
// z 1 when it counts (in front, heading toward it, inside)
fn coat_hit(vp: vec3f, rd: vec3f) -> vec3f {
  let p4 = vec4f(vp, 1.0);
  let a = vec3f(dot(lu.coat_m[0], p4), dot(lu.coat_m[1], p4), dot(lu.coat_m[2], p4));
  let d = normalize(vec3f(dot(lu.coat_m[0].xyz, rd), dot(lu.coat_m[1].xyz, rd), dot(lu.coat_m[2].xyz, rd)));
  let t = abs(a.z) / max(abs(d.z), 1e-6);
  let h = a.xy + d.xy * t;
  let ok = abs(h.x) <= 0.5 && abs(h.y) <= 0.5 && a.z >= 0.0 && sign(a.z) == sign(-d.z);
  return vec3f(h.x + 0.5, 0.5 - h.y, select(0.0, 1.0, ok));
}
var<private> t_coat = vec3f(0.0);

fn light_px(in: VsOut) -> vec4f {
  let p = vec2i(in.pos.xy);
  let dg = textureLoad(gdepth, p, 0);
  let ds = textureLoad(sdepth, p, 0).r;
  // (integration rule 4.6: the G-buffer's surface is the scene's own here only at the same depth)
  let same = dg > 0.0 && (o_lit_on || abs(dg - ds) <= max(1e-7, lu.mode.y * ds));
  let mode = i32(lu.mode.x + 0.5);
  if (mode == 5) {
    if (same) {
      return vec4f(0.0, 0.6, 0.0, 0.0);
    }
    if (dg > 0.0) {
      return vec4f(0.6, 0.0, 0.0, 0.0);
    }
    discard;
  }
  // a kept GameCube part (integration Q-4): no G-buffer surface of its own, its mark in the scene's alpha: the
  // G-buffer's numbers made here, as its draw would write them on row 0: its texture as linear albedo, O 1, the
  // Dummy _d0 (F0 2.5 / 255, roughness 252.5 / 255), no bake, no emission; its normal the scene's (REMAKE_GAP: from
  // the depth where the scene has none)
  // A GameCube-drawn character (mark 112, remake_3d_deferred.inc portRemakeDeferredCharBegin: the port's own
  // characters, any with no remake model) the same, as the remake's characters are: on row 14, after reflection, with
  // the paper bit (its occlusion and baked shade)
  var gc = false;
  var gch = false;
  if (!same && lu.layer.y > 0.5) {
    let mk = i32(round(textureLoad(scol, p, 0).a * 255.0));
    gch = mk == 112;
    gc = mk == 96 || gch;
  }
  if (!same && !gc) {
    discard;
  }
  var g0 = textureLoad(t0, p, 0);
  var g1 = textureLoad(t1, p, 0);
  var g2 = textureLoad(t2, p, 0);
  var g3 = textureLoad(t3, p, 0);
  if (gc) {
    g0 = vec4f(to_linear(textureLoad(scol, p, 0).rgb), 1.0);
    let n4 = textureLoad(snrm, p, 0);
    var gn = normalize(n4.xyz * 2.0 - vec3f(1.0));
    if (n4.a <= 0.5) {
      let lim = vec2i(textureDimensions(sdepth)) - vec2i(1);
      let px = min(p + vec2i(1, 0), lim);
      let py = min(p + vec2i(0, 1), lim);
      let v0 = view_at(vec2f(p) + vec2f(0.5), ds);
      let vx = view_at(vec2f(px) + vec2f(0.5), textureLoad(sdepth, px, 0).r);
      let vy = view_at(vec2f(py) + vec2f(0.5), textureLoad(sdepth, py, 0).r);
      gn = normalize(cross(vx - v0, vy - v0));
      if (dot(gn, v0) > 0.0) {
        gn = -gn;
      }
    }
    let k = 1.0 / sqrt(8.0 * abs(gn.z) + 8.0);
    g1 = vec4f(gn.xy * k + vec2f(0.5), 0.0, select(select(1.0, 2.0 / 3.0, gch), select(0.0, 1.0 / 3.0, gch), gn.z < 0.0));
    g2 = vec4f(2.5 / 255.0, 252.5 / 255.0, 0.0, select(0.0, 14.0 / 255.0, gch));
    g3 = vec4f(0.0, 1.0, 1.0, 1.0);
  }
  // (alpha 0: the tone step leaves these as they are; the frame's encode shows the linear numbers)
  if (mode == 12) { // (the character rows, 14 and 15, magenta: the gate's mask of characters)
    let rid = u32(g2.a * 255.0 + 0.5);
    return vec4f(select(vec3f(0.0), vec3f(1.0, 0.0, 1.0), rid == 14u || rid == 15u), 0.0); // (magenta: apart from the forward draws over it)
  }
  if (mode == 1) {
    return vec4f(g0.rgb, 0.0);
  }
  if (mode == 2) {
    return vec4f(unpack_normal(g1) * 0.5 + vec3f(0.5), 0.0);
  }
  if (mode == 3) {
    return vec4f(g2.rgb, 0.0);
  }
  if (mode == 4) {
    return vec4f(g3.rgb, 0.0);
  }
  // the light (the lighting notes 2.2; Q1-Q4, Q7, Q22(2)); linear, then exposed. (The lamps: the dark-flame
  // program's albedo recolour, room_lamps.cpp; the albedo as it is in every other program)
  let a = lamps_albedo(g0.rgb, unpack_normal(g1), view_at(in.pos.xy, ds), u32(g2.a * 255.0 + 1e-3));
  let n = unpack_normal(g1);
  let e = g1.b; // (0.1 x emission.x: the term multiplies by 10, 2.2 step 7)
  let f0 = g2.r;
  let row_raw = u32(g2.a * 255.0 + 1e-3);
  if (row_raw == 255u) {
    discard; // (a forward draw over it: the scene's light kept)
  }
  let row = min(row_raw, 63u);
  let r0 = lu.rows[row * 4u];
  let r1 = lu.rows[row * 4u + 1u];
  let r2 = lu.rows[row * 4u + 2u];
  let r3 = lu.rows[row * 4u + 3u];
  let metal = r0.x;
  let da = select(a, a * (1.0 - f0), metal > 0.5);
  let vdz = select(ds, dg, o_lit_on && dg > 0.0);
  let v = view_at(in.pos.xy, vdz); // (fs_lit: the G-buffer's own surface)
  let nl = dot(n, lu.sun.xyz);
  // the cascade: no N.L test before it (Q7); the receiver's normal offset sat(1 - N.L) along N
  var pc = 1.0;
  if (lu.sun.w > 0.5 && (lu.cas_on.x > 0.5 || lu.cas_on.y > 0.5)) {
    var off = vec3f(0.0);
    if (u.shadow_n.x > 0.5) {
      off = n * u.shadow_n.y * clamp(1.0 - nl, 0.0, 1.0);
    }
    pc = cascade_p(v, off);
  }
  let vr = 1.0 - lu.shadow.x / 100.0 * (1.0 - pc);
  // the SSAO (Q30-3): received by the paper characters' pixels only (rows 14 / 15, their stencil 0x40), one bilinear
  // fetch half a texel past the pixel's middle (the 2 x 2 box, not depth aware); 1 elsewhere
  var ssao = 1.0;
  let st = select(textureLoad(stn, p, 0).r, select(0u, 72u, gch), gc); // (a character: after reflection 0x08, paper 0x40)
  if ((st & 64u) != 0u) {
    ssao = textureSampleLevel(aot, lin, (vec2f(p) + vec2f(1.0)) / lu.mode.zw, 0.0).r;
  }
  // (a no-sun-shadow surface, 0x01: w 1)
  let w = select(1.0 - max(1.0 - ssao, max(nl, 0.0) * (1.0 - pc) * lu.shadow.y / 100.0), 1.0, (st & 1u) != 0u);
  // the characters' baked shade b (Q30-2): a character's card (rows 14 / 15, the paper bit) takes it from shadowLight at
  // its point (trilinear, the zero border across x and z, clamped up and down) for both its Vbake readings (as stored
  // in target 2's z, 8 bits, with W), not its bake's
  var vbx = min(g3.y + g3.x, 1.0);
  var vbsx = select(1.0, min((1.0 - g2.b) / (1.0 - lu.sl1.y), 1.0), lu.sl1.y < 1.0); // (2.4: (1 - z) / (1 - W))
  var sl_s = -1.0;
  if ((st & 64u) != 0u && (row == 14u || row == 15u)) {
    let s = probe_s(v);
    sl_s = s;
    let r = probe_curve(s);
    let b = 1.0 + lu.sl1.x * (r - 1.0);
    let ww = lu.sl1.y;
    let z = round(clamp(ww * (1.0 - max(0.0, b - 1.0)) + (1.0 - ww) * max(0.0, 1.0 - b), 0.0, 1.0) * 255.0) / 255.0;
    vbx = min((1.0 - z) / max(1.0 - ww, 1e-6), 1.0);
    vbsx = vbx;
  }
  let vb = 1.0 + r0.y * (vbx - 1.0);
  let ratio_m = lu.shadow.z;
  // the shadow decals' result (Q25a): x = min(Vrt, g) for the sun and the diffuse IBL (not w, not GI)
  let x = min(vr, g3.w);
  let v_sun = mix(min(vb, x), vb * x, ratio_m);
  let k = lu.ibl.x;
  let q = pow(max(0.0, (k - 1.0) + (2.0 - k) * (0.5 * nl + 0.5)), lu.ibl.y);
  let si = 1.0 + q * (x - 1.0);
  let v_ibl = mix(min(vb, si), vb * si, ratio_m);
  // the terms
  let h = r1.z;
  let cl = max(nl, 0.0);
  let hl = 0.5 * cl + 0.5;
  let wrap = mix(cl, hl * hl, h);
  let sun = da * lu.sun_rgb.rgb * ((1.0 - h / 4.0) * r0.w * wrap) * shade_f(v_sun, true);
  let rn = normalize(room_dir(n));
  let gi = da * gi_saturate(gi_at(room_pos(v), rn), lu.gi_misc.x) * (lu.gi_n.w * r1.w);
  let amb = da * lu.ambient.rgb;
  var ibl = vec3f(0.0);
  if (lu.diff_mul.w > 0.5) {
    t_dif = textureSampleLevel(dcube, lin, cube_dir(rn, lu.rot.x, lu.rot.y), 0.0).rgb;
    ibl = da * t_dif * lu.diff_mul.rgb * shade_f(v_ibl, true);
  }
  let f0c = vec3f(f0) * mix(vec3f(1.0), a, metal);
  let emis = 10.0 * e * mix(da, f0c, metal);
  // (+ the lamps, room_lamps.cpp: no Vbake, boost, sun shadow or outer e24; e24 inside their diffuse)
  let lit = sun + emis + (gi + amb + ibl) * r0.w + r2.rgb + lamps_px(v, n, da, f0c, g2, row, r0, r3);
  let ao = min(w, g3.z);
  o_xw = vec2f(x, w);
  let aot = mix(vec3f(ao), vec3f(1.0), clamp(a * lu.shadow.w, vec3f(0.0), vec3f(1.0)));
  let ex = u.hdr_p.x;
  // the specular (Q16, Q16-4, Q19c, Q21-3, Q21-6): the cube along the lobe's dominant direction, its shadow, the
  // trace's blend, the sun lobe; x aoT, added after the diffuse (exposed, as the trace's colour is)
  let rough = clamp(g2.g, 0.0, 1.0);
  let ev = normalize(v);
  let vv = -ev;
  let nv = dot(n, vv);
  let rr = select(reflect(ev, n), ev, nv <= 0.0);
  // the reflection coating (the remake's coating draw, done here per pixel): a coated surface's row (r2.w 1 + its
  // detail map's red x 256 + green, as bytes) takes the plane's picture where R meets it: its colour (sRGB decoded,
  // added: rgb (1 - a) + picture over nothing) and alpha; its level from the hits of the pixels beside it (the same
  // depth and normal), as the remake's implicit derivatives
  var c_rgb = vec3f(0.0);
  var c_a = 0.0;
  var c_det = vec2f(0.0);
  let coated = lu.coat_i.w > 0.5 && r2.w > 0.5;
  if (coated) {
    let kd = u32(r2.w - 1.0 + 0.5);
    c_det = vec2f(f32(kd >> 8u), f32(kd & 255u)) / 255.0;
    let h0 = coat_hit(v, rr);
    if (h0.z > 0.5) {
      let vx = view_at(in.pos.xy + vec2f(1.0, 0.0), vdz);
      let vy = view_at(in.pos.xy + vec2f(0.0, 1.0), vdz);
      let hx = coat_hit(vx, reflect(normalize(vx), n)).xy;
      let hy = coat_hit(vy, reflect(normalize(vy), n)).xy;
      let fp = max(length(hx - h0.xy), length(hy - h0.xy)) * f32(textureDimensions(coat_t).x);
      let lod = clamp(log2(max(fp, 1e-6)), 0.0, f32(textureNumLevels(coat_t)) - 1.0);
      let ct = textureSampleLevel(coat_t, lin, h0.xy, lod);
      c_rgb = ct.rgb;
      c_a = ct.a;
    }
  }
  let r2s = rough * rough;
  let dd = n + (rr - n) * (1.0 - r2s) * (sqrt(1.0 - r2s) + r2s); // (unnormalised)
  let rdd = room_dir(dd);
  var cs = vec3f(0.0);
  if (metal > 0.5) {
    let lod = min(5.0 * rough, f32(textureNumLevels(mcube)) - 1.0);
    t_cs = textureSampleLevel(mcube, lin, cube_dir(rdd, lu.rot2.x, lu.rot2.y), lod).rgb;
    cs = t_cs * lu.metal_mul.rgb;
  } else {
    let lod = min(5.0 * rough, f32(textureNumLevels(scube)) - 1.0);
    t_cs = textureSampleLevel(scube, lin, cube_dir(rdd, lu.rot.x, lu.rot.y), lod).rgb;
    cs = t_cs * lu.spec_mul.rgb;
  }
  var ls = cs * r3.x * mix(vec3f(1.0), a, r3.z);
  // its shadow (Q21-3): min(Vbake, 1 + qR (x - 1)), qR by D.L (D unnormalised), Vbake from t2.b through e4
  let vbs = 1.0 + r0.y * (vbsx - 1.0);
  let qr = pow(max(0.0, (k - 1.0) + (2.0 - k) * (0.5 * dot(dd, lu.sun.xyz) + 0.5)), lu.ibl.y);
  ls *= shade_f(min(vbs, 1.0 + qr * (x - 1.0)), false);
  ls += r3.y * (vec3f(0.33 * (ls.r + ls.g + ls.b)) - ls);
  ls *= ex;
  ls *= 1.0 - c_a; // (the coating's alpha dims the cube, not the trace or the coating)
  let ab = dfg(max(nv, 1e-4), rough);
  let f90s = mix(clamp(16.5 * (f0c.r + f0c.g + f0c.b), 0.0, 1.0), 1.0, metal);
  let em = f90s * (vec3f(ab.x) + f0c * (ab.y - ab.x));
  let ms = vec3f(1.0) + f0c * (1.0 / max(ab.y, 1e-3) - 1.0);
  var spec = em * ms * ls;
  var wssr = 0.0;
  // (the characters' rows 14 / 15 are the after-reflection pass's: no trace, no sun lobe; design 6, Q19a-2)
  let ar = g1.w > 0.1 && g1.w < 0.9; // (Q30-4: t1's after-reflection bit)
  if (lu.ssr_a.x > 0.5 && lu.mode.z > 0.0 && !ar) {
    let tuv = (in.pos.xy) / lu.mode.zw;
    let t = textureSampleLevel(trace, lin, tuv, 0.0);
    t_tr = t;
    t_tg = trace_gate(n, rr);
    wssr = clamp(t.a, 0.0, 1.0) * t_tg;
    let dr = max(lu.up.w, 0.0);
    spec = (1.0 - wssr) * em * ms * ls + wssr * ((1.0 - dr) * em * ms * t.rgb + dr * f90s * t.rgb);
    if (lu.up.w <= 0.0) {
      // (directColorRatio <= 0: the traced colour through the IBL's desaturation too, E M desat((1 - w) L + w S))
      spec = em * ms * ((1.0 - wssr) * ls + wssr * (t.rgb + r3.y * (vec3f(0.33 * (t.r + t.g + t.b)) - t.rgb)));
    }
  }
  // the coating's term, after the IBL / trace mix: (1 - w) C E(N.V, r_c) M rmap_intensity rmap_intensity_v x the
  // bake and dynamic shadows' factors (then aoT, with the rest): F0_c, r_c the detail map's over the surface's by
  // useDetailTex; each factor 1 - min(u min(k, 1) + max(0, k - 1) u^2, 1), u = e4 (1 - Vbake), or 1 - Vrt
  t_coat = vec3f(0.0);
  if (coated) {
    let ud = lu.coat_k.z;
    let f0k = mix(f0, c_det.x, ud);
    let rk = clamp(mix(rough, 1.0 - c_det.y, ud), 0.0, 1.0);
    let abk = dfg(max(nv, 1e-4), rk);
    let emk = clamp(16.5 * 3.0 * f0k, 0.0, 1.0) * (abk.x + f0k * (abk.y - abk.x));
    let msk = 1.0 + f0k * (1.0 / max(abk.y, 1e-3) - 1.0);
    let ub = 1.0 - vbs;
    let kb = lu.coat_k.x;
    let fb = 1.0 - min(ub * min(kb, 1.0) + max(0.0, kb - 1.0) * ub * ub, 1.0);
    let uy = 1.0 - vr;
    let ky = lu.coat_k.y;
    let fy = 1.0 - min(uy * min(ky, 1.0) + max(0.0, ky - 1.0) * uy * uy, 1.0);
    t_coat = (1.0 - wssr) * c_rgb * emk * msk * lu.coat_i.rgb * fb * fy;
    spec += t_coat * ex;
  }
  // the sun lobe x min(Vbake, Vrt) x (1 - w) (Q19c); none where the set skips the sun's specular
  // (/ssr/new/skipSunSpecular)
  let lobe = sun_lobe_f(n, vv, lu.sun.xyz, f0, rough, r3.w) * max(nl, 0.0) * 3.14159265 * min(vbs, vr) *
             (1.0 - wssr) * select(1.0, 0.0, ar) * select(1.0, 0.0, lu.coat_k.w > 0.5);
  // (the resolve's tint by albedo over the lobe too: tint = the row's specular tint x mix(1, a, e72))
  let ltint = r3.x * mix(vec3f(1.0), a, r3.z);
  spec += lu.sun_rgb.rgb * ltint * lobe * ex;
  let outc = mix(a * aot * r1.y, aot * lit, r1.x) + spec * aot / max(ex, 1e-6);
  o_lit = mix(a * aot * r1.y, aot * lit, r1.x) * ex; // (fs_lit: the screen-space reflection's source)
  if (lu.rot.w > 0.5 && !o_lit_on) {
    // (the check's tap: this pixel on the 4 x 4 grid at the cells' middles; not from fs_lit)
    let cell = vec2i(floor((vec2f(p) + vec2f(0.5)) / lu.mode.zw * 4.0 - lu.chk.xy));
    let mid = vec2i(floor((vec2f(cell) + vec2f(0.5) + lu.chk.xy) * lu.mode.zw / 4.0));
    if (all(p == mid) && all(cell >= vec2i(0)) && all(cell < vec2i(4))) {
      let b = u32(cell.y * 4 + cell.x) * 43u;
      tap[b + 0u] = g0;
      tap[b + 1u] = g1;
      tap[b + 2u] = g2;
      tap[b + 3u] = g3;
      tap[b + 4u] = vec4f(v, ds);
      tap[b + 5u] = vec4f(n, nl);
      tap[b + 6u] = t_lobe[0];
      tap[b + 7u] = t_lobe[1];
      tap[b + 8u] = t_lobe[2];
      tap[b + 9u] = t_lobe[3];
      tap[b + 10u] = vec4f(rn, pc);
      tap[b + 11u] = vec4f(t_dif, 0.0);
      tap[b + 12u] = vec4f(t_cs, 0.0);
      tap[b + 13u] = t_tr;
      tap[b + 14u] = vec4f(t_tg, wssr, 0.0, 0.0);
      tap[b + 15u] = vec4f(sun, 0.0);
      tap[b + 16u] = vec4f(gi, 0.0);
      tap[b + 17u] = vec4f(amb, 0.0);
      tap[b + 18u] = vec4f(ibl, 0.0);
      tap[b + 19u] = vec4f(emis, 0.0);
      tap[b + 20u] = vec4f(lit, 0.0);
      tap[b + 21u] = vec4f(aot, 0.0);
      tap[b + 22u] = vec4f(ls, 0.0);
      tap[b + 23u] = vec4f(spec - lu.sun_rgb.rgb * ltint * lobe * ex, 0.0);
      tap[b + 24u] = vec4f(lu.sun_rgb.rgb * ltint * lobe * ex, 0.0);
      tap[b + 25u] = vec4f(outc * ex, 0.0);
      tap[b + 26u] = vec4f(vr, x, w, v_sun);
      tap[b + 27u] = vec4f(v_ibl, q, vbs, qr);
      tap[b + 28u] = vec4f(dd, 0.0);
      tap[b + 29u] = vec4f(da, metal);
      tap[b + 30u] = vec4f(f0c, 0.0);
      tap[b + 31u] = vec4f(1.0, f32(row), ex, select(0.0, 1.0, ar));
      tap[b + 36u] = vec4f(ssao, f32(st), sl_s, vbx);
      tap[b + 32u] = t_c0;
      tap[b + 33u] = t_c1;
      tap[b + 34u] = t_c2;
      tap[b + 35u] = t_c3;
      // (the lamps, room_lamps.cpp: their sum and count, the shadow layers' fetched moments, the shadow results, the
      // albedo after the dark-flame recolour)
      tap[b + 39u] = vec4f(t_lmp, t_lsh.w);
      tap[b + 40u] = t_lmom;
      tap[b + 41u] = vec4f(t_lsh.xy, 0.0, 0.0);
      tap[b + 42u] = vec4f(t_lalb, 0.0);
    }
  }
  if (mode == 6) {
    return vec4f(pc, v_sun, v_ibl, 0.0);
  }
  if (mode == 7) {
    return vec4f(gi * ex, 1.0);
  }
  if (mode == 8) {
    return vec4f(ibl * ex, 1.0);
  }
  if (mode == 9) {
    return vec4f(sun * ex, 1.0);
  }
  if (mode == 10) {
    return vec4f(spec * aot, 1.0);
  }
  if (mode == 11) {
    return vec4f(t_lmp * ex, 1.0); // (the lamps alone)
  }
  // alpha 1: toned; 4: toned, kept out of the bloom (the row's mask, e8). (The screen fog is its own pass after the
  // light decals, room_post.cpp)
  o_mask = select(0.0, 1.0, r0.z > 0.5);
  return vec4f(outc * ex, select(1.0, 4.0, r0.z > 0.5));
}
)";

constexpr const char* kFwdWgsl = R"(
// the forward translucents (Q29), after the light pass's own WGSL (its bindings, group 0, and functions)
var<private> t_lobe_f = 0.0;
var<private> t_lamps_f = vec3f(0.0);
var<private> t_probe_f = 1.0;
var<private> t_leaf = vec4f(0.0);   // (a leaf: its picture's light, its group)
var<private> t_leaf_p = vec4f(0.0); // (a leaf: its room position)
struct FView {
  proj: mat4x4f,
  misc: vec4f,
};
struct FItem {
  mv0: vec4f, mv1: vec4f, mv2: vec4f,
  nm0: vec4f, nm1: vec4f, nm2: vec4f,
  srt0: vec4f, srt1: vec4f,
  p1v: vec4f,
  edge: vec4f,
  misc: vec4f,
  flags: vec4u,
  nmap0: vec4f, nmap1: vec4f,
};
@group(1) @binding(0) var<uniform> fview: FView;
@group(1) @binding(1) var<storage, read> fitems: array<FItem>;
@group(2) @binding(0) var fa0_t: texture_2d<f32>;
@group(2) @binding(1) var fa0_s: sampler;
@group(2) @binding(2) var fd0_t: texture_2d<f32>;
@group(2) @binding(3) var fd0_s: sampler;
@group(2) @binding(4) var fm0_t: texture_2d<f32>;
@group(2) @binding(5) var fm0_s: sampler;
@group(2) @binding(6) var fp0_t: texture_2d<f32>; // (a leaf: the back light's picture)
@group(2) @binding(7) var fp0_s: sampler;
@group(2) @binding(8) var fn0_t: texture_2d<f32>; // (the normal map: BC5 SNORM, -1..1 as sampled)
@group(2) @binding(9) var fn0_s: sampler;
// the leaves' layer pass result (green: the thickness g; alpha: what the cards in front let through)
@group(0) @binding(28) var leaf_l: texture_2d<f32>;
// the check's tap for the forward draws ($TTYD_REMAKE_DEFERRED_CHECK): 16 pixels, 12 vec4s each
@group(0) @binding(20) var<storage, read_write> ftap: array<vec4f>;

struct FVIn {
  @location(0) pos: vec3f,
  @location(1) nrm: vec3f,
  @location(2) uv0: vec2f,
  @location(3) uv1: vec2f,
  @location(4) uv2: vec2f,
  @location(5) uv3: vec2f,
  @location(6) tan: vec4f,
  @builtin(instance_index) inst: u32,
};
struct FVOut {
  @builtin(position) clip: vec4f,
  @location(0) n: vec3f,
  @location(1) uv0: vec2f,
  @location(2) uv1: vec2f,
  @location(3) uv3: vec2f,
  @location(4) @interpolate(flat) inst: u32,
  @location(5) vp: vec3f,
  @location(6) t: vec4f,
};

@vertex
fn vs_fwd(in: FVIn) -> FVOut {
  let it = fitems[in.inst];
  let p = vec4f(in.pos, 1.0);
  let v = vec3f(dot(it.mv0, p), dot(it.mv1, p), dot(it.mv2, p));
  var o: FVOut;
  o.clip = vec4f(v, 1.0) * fview.proj;
  o.n = vec3f(dot(it.nm0.xyz, in.nrm), dot(it.nm1.xyz, in.nrm), dot(it.nm2.xyz, in.nrm));
  o.uv0 = in.uv0;
  o.uv1 = in.uv1;
  o.uv3 = in.uv3;
  o.inst = in.inst;
  o.vp = v;
  // (the tangent by the model-view's own 3x3, no inverse transpose; w passed on: the normal map)
  o.t = vec4f(dot(it.mv0.xyz, in.tan.xyz), dot(it.mv1.xyz, in.tan.xyz), dot(it.mv2.xyz, in.tan.xyz), in.tan.w);
  return o;
}

// the copy of the scene's depth the forward draws test against (and blend / addmul write)
@fragment
fn fs_fwd_depth(in: VsOut) -> @builtin(frag_depth) f32 {
  return textureLoad(sdepth, vec2i(in.pos.xy), 0).r;
}

// the forward sun lobe (Q31 1): sat(F D' Vis / pi), F0' = F0 x e28 inside Schlick with F90 sat(25 F0'), alpha
// max(r, 0.04)^2, Smith-joint with nv' = sat(|N.V|) + 1e-5
fn fwd_lobe(n: vec3f, v: vec3f, l: vec3f, f0: f32, rough: f32, e28: f32) -> f32 {
  let h = normalize(v + l);
  let nl = clamp(dot(n, l), 0.0, 1.0) + 1e-5;
  let nv = clamp(abs(dot(n, v)), 0.0, 1.0) + 1e-5;
  let nh = clamp(dot(n, h), 0.0, 1.0);
  let vh = clamp(dot(v, h), 0.0, 1.0);
  let r = max(rough, 0.04);
  let al = r * r;
  let a2 = al * al;
  let den = nh * nh * (a2 - 1.0) + 1.0;
  let d = a2 / (den * den) / 3.14159265;
  let vis = 0.5 / (nl * (al + nv * (1.0 - al)) + nv * (al + nl * (1.0 - al)));
  let fz = f0 * e28;
  let f90 = clamp(25.0 * fz, 0.0, 1.0);
  let f = fz + (f90 - fz) * pow(1.0 - vh, 5.0);
  return clamp(f * d * vis, 0.0, 1.0);
}

const FO_SUN = 1u;
const FO_SHADOW = 2u;
const FO_SPEC = 4u;
const FO_SSR = 8u;
const FO_LEAF = 256u; // (a tracing-paper leaf: remake_leaf_math.h)

struct FOut2 {
  @location(0) c: vec4f,
  @location(1) mask: vec4f,
};

// one forward fragment (Q29 1-4): its colour, linear. Q29 4 says the forward colour is not exposed (the exposure
// comes in the bright pass and the tone map); our HDR frame holds exposed light (the light pass writes x 2^bias), so
// it is exposed here to match, unless it multiplies (mul). The blend state does the class's over / add / multiply,
// the frame's alpha (its codes) kept
fn fwd_shade(in: FVOut, mul: bool) -> vec4f {
  let it = fitems[in.inst];
  let f = it.flags.x;
  let opts = it.flags.y;
  var uv = in.uv0;
  if ((f & 128u) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let tex = textureSample(fa0_t, fa0_s, uv);
  let duv = select(select(in.uv1, in.uv0, it.misc.z < 0.5), in.uv3, it.misc.z > 2.5);
  let d = textureSample(fd0_t, fd0_s, duv);
  let m = textureSample(fm0_t, fm0_s, in.uv1);
  // (the normal map's texel on its own UVs (remake_nmap_math.h nmUv), -1..1 as sampled)
  let nsel = select(in.uv1, in.uv0, it.nmap0.w > 0.5);
  let ntx = textureSample(fn0_t, fn0_s, vec2f(dot(it.nmap0.xyz, vec3f(nsel, 1.0)),
                                              dot(it.nmap1.xyz, vec3f(nsel, 1.0)))).rg;
  let pe = textureSample(fp0_t, fp0_s, uv); // (the emissive pattern program's _p0, on the albedo's UVs)
  if ((f & 1u) != 0u && tex.a < it.edge.w) {
    discard;
  }
  // (output alpha _a0.a x opacity.x)
  let al = tex.a * clamp(it.misc.w, 0.0, 1.0);
  var a = tex.rgb;
  let row = min(u32(it.misc.y + 0.5), 63u);
  let r0 = lu.rows[row * 4u];
  let r1 = lu.rows[row * 4u + 1u];
  let r3 = lu.rows[row * 4u + 3u];
  let ex = u.hdr_p.x;
  var emx = it.misc.x;
  // (the emissive pattern program fading (the G-buffer's rule, fs_main): its pattern's colour in by alpha x
  // emission.y, the glow alpha x emission.x)
  if ((f & 4194304u) != 0u) {
    a = mix(a, pe.rgb, pe.a * f32(it.flags.w >> 16u) / 65535.0);
    emx = clamp(pe.a * it.misc.x, 0.0, 10.0);
  }
  var c = vec3f(0.0);
  // the normal: the vertex normal, or with the normal map (option 64, flag 1048576) the bent one
  // (remake_nmap_math.h perturb): N and T each normalised, B = cross(N, T) w, n = x T + y B + nz N, not normalised
  // after; used for every term below. Ours in view space (the light pass's): the view's rows a rotation
  let n_geo = normalize(in.n);
  let has_nm = (f & 1048576u) != 0u;
  let t_geo = select(vec3f(1.0, 0.0, 0.0), normalize(in.t.xyz), has_nm && dot(in.t.xyz, in.t.xyz) > 0.0);
  let w_geo = select(-1.0, 1.0, in.t.w >= 0.0);
  var n = n_geo;
  if (has_nm) {
    n = t_geo * ntx.x + cross(n_geo, t_geo) * w_geo * ntx.y +
        n_geo * sqrt(clamp(1.0 - ntx.x * ntx.x - ntx.y * ntx.y, 0.0, 1.0));
  }
  let v = in.vp;
  var nl = 0.0;
  var p = 1.0;
  var g = vec3f(0.0);
  var dif = vec3f(0.0);
  var cs = vec3f(0.0);
  var tr = vec4f(0.0);
  var tg = 0.0;
  // the probe shadow (apply_probe_shadow, option 32): r from shadowLight at the point, V_probe = min(r, 1); with the
  // bake map (use_bakeshadow_map) V = min(g, V_probe) takes the bake's and the cascade's slots; never with apply_shadow
  let probe = (opts & 32u) != 0u;
  let bake_p = probe && (f & 8u) != 0u && (f & 32u) != 0u;
  var rp = 1.0;
  if (probe) {
    rp = min(probe_r(v), 1.0);
  }
  t_probe_f = rp;
  if ((opts & FO_LEAF) != 0u) {
    // a tracing-paper leaf (remake_leaf_math.h): its layer lights' light from its group's two pictures over the box
    // (the light depends on the room's y and z alone), read at the fragment's room position: (z - zlo) / (zhi - zlo)
    // across, (y - ylo) / (yhi - ylo) down; each holds albedo x its light / 2, sRGB. clamp(front + back x max(g,
    // 1 - maxLayerAlpha)) + the rest, g the layer pass's thickness here. No normal, shadow, bake or occlusion; its
    // alpha _a0's x opacity
    let rq = room_pos(v);
    let luv = vec2f((rq.z - it.nmap0.x) * it.nmap0.y, (rq.y - it.nmap0.z) * it.nmap0.w);
    let lfront = textureSampleLevel(fd0_t, fd0_s, luv, 0.0).rgb * 2.0;
    let lback = textureSampleLevel(fp0_t, fp0_s, luv, 0.0).rgb * 2.0;
    let lg = textureLoad(leaf_l, vec2i(in.clip.xy), 0).g;
    c = clamp(lfront + lback * max(lg, it.p1v.y), vec3f(0.0), vec3f(1.0)) + it.nmap1.yzw;
    t_leaf = vec4f(c, it.nmap1.x);
    t_leaf_p = vec4f(rq, lg);
  } else if ((opts & FO_SUN) == 0u) {
    // unlit: mix(a e40, a (1 + emission.x), e36); with the probe shadow lit = a F_sun + a emission.x
    let vp0 = select(rp, min(select(1.0, m.g, (f & 8u) != 0u && (f & 32u) != 0u), rp), bake_p);
    let ul = select(a * (1.0 + emx), a * shade_f(vp0, true) + a * emx, probe);
    c = mix(a * r1.y, ul, r1.x);
  } else {
    nl = dot(n, lu.sun.xyz);
    if ((opts & FO_SHADOW) != 0u && lu.sun.w > 0.5 && (lu.cas_on.x > 0.5 || lu.cas_on.y > 0.5)) {
      var off = vec3f(0.0);
      if (u.shadow_n.x > 0.5) {
        off = n * u.shadow_n.y * clamp(1.0 - nl, 0.0, 1.0);
      }
      p = cascade_p(v, off); // (raw: no sunDarkness)
    }
    let metal = r0.x;
    let f0 = d.r;
    let rough = clamp(1.0 - d.g, 0.0, 1.0);
    let da = select(a, a * (1.0 - f0), metal > 0.5);
    // (Q31 1, 2: g the bake's sun (_m0 green); V_sun g, or with apply_shadow mix(min(g, p), g p, the ratio), p raw;
    // F = 1 + ShadowColor (V - 1) + the shadowCorrect lift (shade_f; SC white at rest, the lift 0 in most sets))
    let g_b = select(1.0, m.g, (f & 8u) != 0u && (f & 32u) != 0u);
    var v_sun = select(g_b, mix(min(g_b, p), g_b * p, lu.shadow.z), (opts & FO_SHADOW) != 0u);
    if (probe) {
      v_sun = select(rp, min(g_b, rp), bake_p);
    }
    // (the V_ibl / V_spec bake reading: g, or with the probe and the bake map V)
    let g_i = select(g_b, v_sun, bake_p);
    let f_sun = shade_f(v_sun, true);
    let hl = 0.5 * max(nl, 0.0) + 0.5;
    let sun = lu.sun_rgb.rgb * a * (0.75 * hl * hl * r0.w);
    let rn = normalize(room_dir(n));
    g = gi_at(room_pos(v), rn);
    let gi = da * gi_saturate(g, lu.gi_misc.x) * (lu.gi_n.w * r1.w);
    let amb = da * lu.ambient.rgb;
    var ibl = vec3f(0.0);
    if (lu.diff_mul.w > 0.5) {
      dif = textureSampleLevel(dcube, lin, cube_dir(rn, lu.rot.x, lu.rot.y), 0.0).rgb;
      let q = pow(max(0.0, (lu.ibl.x - 1.0) + (2.0 - lu.ibl.x) * (0.5 * nl + 0.5)), max(lu.ibl.y, 1e-4));
      let si = 1.0 + q * (v_sun - 1.0);
      let v_ibl = mix(min(g_i, si), g_i * si, lu.shadow.z);
      // (the probe shadow without the bake map: no V_ibl, the diffuse IBL unshadowed)
      ibl = da * dif * lu.diff_mul.rgb * select(shade_f(v_ibl, true), vec3f(1.0), probe && !bake_p);
    }
    let f0c = vec3f(f0) * mix(vec3f(1.0), a, metal);
    let emis = emx * mix(da, f0c, metal);
    // the lobe (Q31 1): x N.L x Env1 (the sun's colour x pi) / max(A_tex, 0.01); no e24, albedo or row tint
    let lobe = fwd_lobe(n, -normalize(v), lu.sun.xyz, f0, rough, r3.w) * max(nl, 0.0) * 3.14159265 /
               max(tex.a, 0.01);
    t_lobe_f = lobe;
    // (the lamps with apply_dynamic_light, option 16: room_lamps.cpp)
    var lf = vec3f(0.0);
    if ((opts & 16u) != 0u) {
      lf = lamps_fwd(v, n, a, f0, rough, r0.w, r3.w);
    }
    t_lamps_f = lf;
    let lit = (sun + lu.sun_rgb.rgb * lobe) * f_sun + emis + (gi + amb + ibl) * r0.w + lf;
    let occ = select(1.0, m.r, (f & 8u) != 0u && (f & 16u) != 0u);
    let aot = mix(vec3f(occ), vec3f(1.0), clamp(a * lu.shadow.w, vec3f(0.0), vec3f(1.0)));
    c = mix(a * aot * r1.y, aot * lit, r1.x);
    // the specular IBL in the after-reflection form (its own cube, the row's tint and desaturation; no shadow
    // result), the trace only with /ssr/isActiveOnForward, the sun lobe over the texture's alpha
    let ev = normalize(v);
    let vv = -ev;
    let nv = dot(n, vv);
    var spec = vec3f(0.0);
    if ((opts & FO_SPEC) != 0u) {
      let rr = select(reflect(ev, n), ev, nv <= 0.0);
      let r2s = rough * rough;
      let dd = n + (rr - n) * (1.0 - r2s) * (sqrt(1.0 - r2s) + r2s);
      let rdd = room_dir(dd);
      if (metal > 0.5) {
        let lod = min(5.0 * rough, f32(textureNumLevels(mcube)) - 1.0);
        cs = textureSampleLevel(mcube, lin, cube_dir(rdd, lu.rot2.x, lu.rot2.y), lod).rgb * lu.metal_mul.rgb;
      } else {
        let lod = min(5.0 * rough, f32(textureNumLevels(scube)) - 1.0);
        cs = textureSampleLevel(scube, lin, cube_dir(rdd, lu.rot.x, lu.rot.y), lod).rgb * lu.spec_mul.rgb;
      }
      var ls = cs * r3.x * mix(vec3f(1.0), a, r3.z);
      // (Q31 2: V_spec = min(g, 1 + qR (V_sun - 1)), qR by D.L; x 1 + ShadowColor (V_spec - 1))
      let qr = pow(max(0.0, (lu.ibl.x - 1.0) + (2.0 - lu.ibl.x) * (0.5 * dot(dd, lu.sun.xyz) + 0.5)),
                   max(lu.ibl.y, 1e-4));
      ls *= select(shade_f(min(g_i, 1.0 + qr * (v_sun - 1.0)), false), vec3f(1.0), probe && !bake_p);
      ls += r3.y * (vec3f(0.33 * (ls.r + ls.g + ls.b)) - ls);
      ls *= ex;
      let ab = dfg(max(nv, 1e-4), rough);
      let f90s = mix(clamp(16.5 * (f0c.r + f0c.g + f0c.b), 0.0, 1.0), 1.0, metal);
      let em = f90s * (vec3f(ab.x) + f0c * (ab.y - ab.x));
      let ms = vec3f(1.0) + f0c * (1.0 / max(ab.y, 1e-3) - 1.0);
      spec = em * ms * ls;
      if ((opts & FO_SSR) != 0u && lu.layer.x > 0.5 && lu.ssr_a.x > 0.5 && lu.mode.z > 0.0) {
        tr = textureSampleLevel(trace, lin, in.clip.xy / lu.mode.zw, 0.0);
        tg = trace_gate(n, rr);
        let wssr = clamp(tr.a, 0.0, 1.0) * tg;
        let dr = max(lu.up.w, 0.0);
        spec = (1.0 - wssr) * em * ms * ls + wssr * ((1.0 - dr) * em * ms * tr.rgb + dr * f90s * tr.rgb);
      }
    }
    c += spec * aot / max(ex, 1e-6);
  }
  let outc = select(c * ex, c, mul);
  if (lu.rot.w > 0.5) {
    let px = vec2i(in.clip.xy);
    let cell = vec2i(floor((vec2f(px) + vec2f(0.5)) / lu.mode.zw * 4.0 - lu.chk.xy));
    let mid = vec2i(floor((vec2f(cell) + vec2f(0.5) + lu.chk.xy) * lu.mode.zw / 4.0));
    if (all(px == mid) && all(cell >= vec2i(0)) && all(cell < vec2i(4))) {
      let b = u32(cell.y * 4 + cell.x) * 16u;
      ftap[b + 0u] = vec4f(f32(in.inst) + 1.0, f32(row), f32(opts), select(0.0, 1.0, mul));
      ftap[b + 1u] = tex;
      ftap[b + 2u] = d;
      ftap[b + 3u] = m;
      ftap[b + 4u] = vec4f(n, nl);
      ftap[b + 5u] = vec4f(v, p);
      ftap[b + 6u] = vec4f(g, ex);
      ftap[b + 7u] = vec4f(dif, emx);
      ftap[b + 8u] = vec4f(cs, clamp(tr.a, 0.0, 1.0) * tg);
      ftap[b + 9u] = vec4f(tr.rgb, t_lobe_f);
      ftap[b + 10u] = vec4f(outc, al);
      ftap[b + 11u] = vec4f(f32(in.inst) + 1.0, f32(f), it.misc.w, it.edge.w);
      ftap[b + 12u] = vec4f(t_lamps_f, 0.0);
      ftap[b + 13u] = vec4f(n_geo, w_geo); // (the normal map's inputs: N, w; T, on; the texel)
      ftap[b + 14u] = vec4f(t_geo, select(0.0, 1.0, has_nm));
      ftap[b + 15u] = vec4f(ntx, t_probe_f, 0.0); // (z: the probe shadow's V_probe)
      if ((opts & FO_LEAF) != 0u) {
        ftap[b + 2u] = t_leaf;   // (a leaf: its picture's light, its group)
        ftap[b + 3u] = t_leaf_p; // (and its room position)
      }
    }
  }
  return vec4f(outc, al);
}
// (the second target: the bloom mask (Q29 7: target1.z = e8 a + behind (1 - a)), by the same blend state)
@fragment
fn fs_fwd(in: FVOut) -> FOut2 {
  var o: FOut2;
  o.c = fwd_shade(in, false);
  o.mask = vec4f(0.0, 0.0, fitems[in.inst].p1v.x, o.c.a);
  return o;
}
// the leaves' layer pass (remake_leaf_math.h): cards front to back into a buffer cleared to green 1, alpha 1; each
// (0, t, 0, c), t = _a0's G byte / 255 x layerAlphaScale (the G re-encoded: _a0 is read sRGB), c = _a0's A x
// opacity, its alpha test as its draw's; the blend takes green to green - t (1 - alpha) and alpha to alpha (1 - c)
@fragment
fn fs_leaf_layer(in: FVOut) -> @location(0) vec4f {
  let it = fitems[in.inst];
  var uv = in.uv0;
  if ((it.flags.x & 128u) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let tex = textureSample(fa0_t, fa0_s, uv);
  if ((it.flags.x & 1u) != 0u && tex.a < it.edge.w) {
    discard;
  }
  let gl = clamp(tex.g, 0.0, 1.0);
  let gb = select(1.055 * pow(gl, 1.0 / 2.4) - 0.055, gl * 12.92, gl <= 0.0031308);
  return vec4f(0.0, gb * it.p1v.z, 0.0, tex.a * clamp(it.misc.w, 0.0, 1.0));
}
@fragment
fn fs_fwd_mul(in: FVOut) -> FOut2 {
  var o: FOut2;
  o.c = fwd_shade(in, true);
  o.mask = vec4f(0.0, 0.0, fitems[in.inst].p1v.x, o.c.a);
  return o;
}
)";

struct GpuMesh {
  wgpu::Buffer vb, ib;
  uint32_t ni = 0;
  size_t bytes = 0; // (memStats)
};
struct GpuTex {
  wgpu::Texture tex;
  wgpu::TextureView view;
  size_t bytes = 0; // (memStats)
};
std::mutex sGpuMutex;
std::unordered_map<uint32_t, GpuMesh> sMeshes;
std::unordered_map<uint32_t, GpuTex> sTexs;
// (the worker's maps changed: memStats' counts kept with them)
void meshGone(uint32_t id) {
  if (auto it = sMeshes.find(id); it != sMeshes.end()) {
    sGpuMeshBytes -= it->second.bytes;
    sGpuMeshN--;
    sMeshes.erase(it);
  }
}
void texGone(uint32_t id) {
  if (auto it = sTexs.find(id); it != sTexs.end()) {
    sGpuTexBytes -= it->second.bytes;
    sGpuTexN--;
    sTexs.erase(it);
  }
}

wgpu::BindGroupLayout sViewLayout, sTexLayout, sApplyLayout, sDecalLayout, sFwdLayout, sFwdDepthLayout;
wgpu::ShaderModule sGbufModule, sApplyModule, sFwdModule;
std::map<int, wgpu::Sampler> sSamplers;
wgpu::TextureView sDummyD0, sWhite;
wgpu::Texture sDummyD0Tex, sWhiteTex;

struct Targets {
  uint32_t w = 0, h = 0;
  wgpu::Texture t[5], depth, xw, fdepth, ao, leaf;
  wgpu::TextureView v[5], depthV, xwV, fdepthV, aoV, leafV; // (fdepth: the forward draws' copy of the scene's depth;
                                                             // ao the SSAO's; leaf the leaves' layer pass)
};
Targets sT;
// the cascades' targets (Q26b 3-4): the casters' depth, the moments, the horizontal blur, the two maps (layers)
struct CasTargets {
  uint32_t depthSize[2]{}, blur = 0, size = 0;
  wgpu::Texture depth[2], blur0, blur1, maps;
  wgpu::TextureView depthV[2], blur0V, blur1V, mapsV, layerV[2];
};
CasTargets sC;
wgpu::Texture sWhiteMaps;
wgpu::TextureView sWhiteMapsV;
wgpu::BindGroupLayout sMomLayout, sBlurLayout;
wgpu::ShaderModule sCasModule;
bool sDrawn = false; // (render worker) a G-buffer drawn since the last apply
bool sMaskDrawn = false; // (render worker) the apply's bloom mask this frame
// (render worker) the full-screen targets (sT, sC, the character passes') asked for since the last release tick
// (releaseTask: let go when a tick finds them unused, made again by the next frame that draws)
bool sTargetsUsed = false;
aurora::gfx::Range sLight{}; // (render worker) the light uniform of the G-buffer drawn
wgpu::Buffer sDyn;           // (render worker) the posed vertices' pool
// (render worker) the probe volumes, their floor heights and the diffuse cube as uploaded; stand-ins black
struct LightTex {
  unsigned giGen = 0, cubeGen = 0;
  wgpu::Texture gi[4], yoff, cube, sl;
  wgpu::TextureView giV[4], yoffV, cubeV, slV;
};
LightTex sL;
wgpu::Texture sBlack3, sBlackCube, sZero2, sZero4;
wgpu::TextureView sBlack3V, sBlackCubeV, sZero2V, sZero4V;
wgpu::Sampler sLinClamp;
unsigned sFailures = 0;

const aurora::gfx::RenderTargetLayout& gbufLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4742554632ull; // (ours: no Aurora layout has it)
    l.colorAttachmentCount = 5;
    const wgpu::TextureFormat f[5] = {kT0, kT1, kT2, kT3, kT4};
    for (int i = 0; i < 5; i++) {
      l.colorAttachments[size_t(i)].format = f[i];
    }
    l.depthStencilFormat = kDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& castLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4341535431ull;
    l.colorAttachmentCount = 0;
    l.depthStencilFormat = kCasDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& casFullLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4341534D31ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kCasMap;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& applyLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4150504C31ull;
    l.colorAttachmentCount = 2;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdr;
    l.colorAttachments[1].format = kXw;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

wgpu::ShaderModule moduleOf(const wgpu::Device& dev, const char* code, const char* label) {
  wgpu::ShaderSourceWGSL source{};
  source.code = code;
  const wgpu::ShaderModuleDescriptor md{.nextInChain = &source, .label = label};
  return dev.CreateShaderModule(&md);
}

wgpu::TextureView texel1(const wgpu::Device& dev, wgpu::Texture& t, wgpu::TextureFormat fmt, uint32_t rgba,
                         const char* label) {
  const wgpu::TextureDescriptor td{
      .label = label,
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {1, 1, 1},
      .format = fmt,
  };
  t = dev.CreateTexture(&td);
  const wgpu::TexelCopyTextureInfo dst{.texture = t};
  const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = 4, .rowsPerImage = 1};
  const wgpu::Extent3D ext{1, 1, 1};
  dev.GetQueue().WriteTexture(&dst, &rgba, 4, &layout, &ext);
  return t.CreateView();
}

// a texture of the light's (2D, 3D or a cube) with its levels from `data` (tightly packed, level by level; a cube's
// faces each with all their levels, face by face, as the cube files hold them)
wgpu::Texture lightTex(const wgpu::Device& dev, const wgpu::Queue& q, wgpu::TextureDimension dim, wgpu::TextureFormat fmt,
                       uint32_t w, uint32_t h, uint32_t d, uint32_t levels, uint32_t bpt, const void* data,
                       bool cube, const char* label) {
  wgpu::TextureDescriptor td{
      .label = label,
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .dimension = dim,
      .size = {w, h, d},
      .format = fmt,
      .mipLevelCount = levels,
  };
  wgpu::TextureBindingViewDimension cubeHint{};
  if (cube) {
    wpipe::cubeHintFor(dev, td, cubeHint);
  }
  wgpu::Texture t = dev.CreateTexture(&td);
  if (!t || data == nullptr) {
    return t;
  }
  const uint8_t* src = static_cast<const uint8_t*>(data);
  if (cube) {
    size_t off = 0;
    for (uint32_t f = 0; f < 6; f++) {
      for (uint32_t m = 0; m < levels; m++) {
        const uint32_t s = std::max(1u, w >> m);
        const wgpu::TexelCopyTextureInfo dst{.texture = t, .mipLevel = m, .origin = {0, 0, f}};
        const wgpu::TexelCopyBufferLayout lay{.bytesPerRow = s * bpt, .rowsPerImage = s};
        const wgpu::Extent3D ext{s, s, 1};
        q.WriteTexture(&dst, src + off, size_t(s) * s * bpt, &lay, &ext);
        off += size_t(s) * s * bpt;
      }
    }
    return t;
  }
  const wgpu::TexelCopyTextureInfo dst{.texture = t};
  const wgpu::TexelCopyBufferLayout lay{.bytesPerRow = w * bpt, .rowsPerImage = h};
  const wgpu::Extent3D ext{w, h, d};
  q.WriteTexture(&dst, src, size_t(w) * h * d * bpt, &lay, &ext);
  return t;
}

// (under sGpuMutex) the light's black stand-ins and its sampler
void standIns(const wgpu::Device& dev) {
  const uint64_t zero8[6] = {};
  const auto q = dev.GetQueue();
  sBlack3 = lightTex(dev, q, wgpu::TextureDimension::e3D, wgpu::TextureFormat::RGBA16Float, 1, 1, 1, 1, 8, zero8, false,
                     "Remake probes (none)");
  sBlack3V = sBlack3.CreateView();
  sBlackCube = lightTex(dev, q, wgpu::TextureDimension::e2D, wgpu::TextureFormat::RG11B10Ufloat, 1, 1, 6, 1, 4, zero8,
                        true, "Remake diffuse cube (none)");
  const wgpu::TextureViewDescriptor cv{.dimension = wgpu::TextureViewDimension::Cube};
  sBlackCubeV = sBlackCube.CreateView(&cv);
  sZero2 = lightTex(dev, q, wgpu::TextureDimension::e2D, wgpu::TextureFormat::R16Float, 1, 1, 1, 1, 2, zero8, false,
                    "Remake floor heights (none)");
  sZero2V = sZero2.CreateView();
  sZero4 = lightTex(dev, q, wgpu::TextureDimension::e2D, wgpu::TextureFormat::RGBA16Float, 1, 1, 1, 1, 8, zero8, false,
                    "Remake trace (none)");
  sZero4V = sZero4.CreateView();
  const wgpu::SamplerDescriptor sd{
      .label = "Remake light",
      .addressModeU = wgpu::AddressMode::ClampToEdge,
      .addressModeV = wgpu::AddressMode::ClampToEdge,
      .addressModeW = wgpu::AddressMode::ClampToEdge,
      .magFilter = wgpu::FilterMode::Linear,
      .minFilter = wgpu::FilterMode::Linear,
      .mipmapFilter = wgpu::MipmapFilterMode::Linear,
  };
  sLinClamp = dev.CreateSampler(&sd);
}

// (render worker) the probe volumes and the cube uploaded when new
void lightUploads(const wgpu::Device& dev, const wgpu::Queue& q) {
  std::shared_ptr<const GiData> g;
  std::shared_ptr<const CubeData> c;
  {
    std::lock_guard lock{sDataMutex};
    g = sGiData;
    c = sCubeData;
  }
  if (g && g->gen != sL.giGen) {
    sL.giGen = g->gen;
    for (int a = 0; a < 4; a++) {
      sL.gi[a] = {};
      sL.giV[a] = {};
    }
    sL.yoff = {};
    sL.yoffV = {};
    sL.sl = {};
    sL.slV = {};
    if (g->nx > 0) {
      if (!g->sl.empty()) {
        sL.sl = lightTex(dev, q, wgpu::TextureDimension::e3D, wgpu::TextureFormat::R16Float, uint32_t(g->nx + 2),
                         uint32_t(g->nz + 2), uint32_t(g->ny), 1, 2, g->sl.data(), false, "Remake shadowLight");
        sL.slV = sL.sl ? sL.sl.CreateView() : wgpu::TextureView{};
      }
      for (int a = 0; a < 4; a++) {
        sL.gi[a] = lightTex(dev, q, wgpu::TextureDimension::e3D, wgpu::TextureFormat::RGBA16Float, uint32_t(g->nx + 2),
                            uint32_t(g->nz + 2), uint32_t(g->ny), 1, 8, g->vol[a].data(), false, "Remake probes");
        sL.giV[a] = sL.gi[a] ? sL.gi[a].CreateView() : wgpu::TextureView{};
      }
      if (!g->yoff.empty()) {
        sL.yoff = lightTex(dev, q, wgpu::TextureDimension::e2D, wgpu::TextureFormat::R16Float, uint32_t(g->nx),
                           uint32_t(g->nz), 1, 1, 2, g->yoff.data(), false, "Remake floor heights");
        sL.yoffV = sL.yoff ? sL.yoff.CreateView() : wgpu::TextureView{};
      }
      DLOG("light: probes %dx%dx%d%s", g->nx, g->ny, g->nz, g->yoff.empty() ? "" : " (floor heights)");
    }
  }
  if (c && c->gen != sL.cubeGen) {
    sL.cubeGen = c->gen;
    sL.cube = {};
    sL.cubeV = {};
    if (c->size > 0) {
      sL.cube = lightTex(dev, q, wgpu::TextureDimension::e2D, wgpu::TextureFormat::RG11B10Ufloat, uint32_t(c->size),
                         uint32_t(c->size), 6, uint32_t(c->mips), 4, c->texels.data(), true, "Remake diffuse cube");
      const wgpu::TextureViewDescriptor cv{.dimension = wgpu::TextureViewDimension::Cube};
      sL.cubeV = sL.cube ? sL.cube.CreateView(&cv) : wgpu::TextureView{};
    }
  }
}

// (main thread, under sGpuMutex) the layouts, modules and stand-ins both pipelines share
void ensureShared(const wgpu::Device& dev) {
  if (sGbufModule) {
    return;
  }
  {
    const wgpu::BindGroupLayoutEntry e[2] = {
        {.binding = 0,
         .visibility = wgpu::ShaderStage::Vertex | wgpu::ShaderStage::Fragment,
         .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(ViewU)}},
        {.binding = 1,
         .visibility = wgpu::ShaderStage::Vertex | wgpu::ShaderStage::Fragment,
         .buffer = {.type = wgpu::BufferBindingType::ReadOnlyStorage, .minBindingSize = sizeof(GpuItem)}},
    };
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake G-buffer view", .entryCount = 2, .entries = e};
    sViewLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    wgpu::BindGroupLayoutEntry e[10] = {};
    for (uint32_t s = 0; s < 5; s++) { // (a0, d0, m0, p0; 4: the normal map)
      e[2 * s] = {.binding = 2 * s,
                  .visibility = wgpu::ShaderStage::Fragment,
                  .texture = {.sampleType = wgpu::TextureSampleType::Float,
                              .viewDimension = wgpu::TextureViewDimension::e2D}};
      e[2 * s + 1] = {.binding = 2 * s + 1,
                      .visibility = wgpu::ShaderStage::Fragment,
                      .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    }
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake G-buffer maps", .entryCount = 10, .entries = e};
    sTexLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    using TS = wgpu::TextureSampleType;
    using VD = wgpu::TextureViewDimension;
    wgpu::BindGroupLayoutEntry e[28] = {}; // (by binding; 22 to 25 moved down past the unused 20 below)
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = roomLightUniformSize()}};
    e[1] = {.binding = 1,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(LightU)}};
    auto tex = [&](uint32_t b, TS t, VD d) {
      e[b] = {.binding = b, .visibility = wgpu::ShaderStage::Fragment, .texture = {.sampleType = t, .viewDimension = d}};
    };
    for (uint32_t b = 2; b <= 5; b++) {
      tex(b, TS::UnfilterableFloat, VD::e2D);
    }
    tex(6, TS::Depth, VD::e2D);
    tex(7, TS::UnfilterableFloat, VD::e2D);
    tex(8, TS::UnfilterableFloat, VD::e2DArray);
    tex(9, TS::Float, VD::Cube);
    for (uint32_t b = 10; b <= 13; b++) {
      tex(b, TS::Float, VD::e3D);
    }
    tex(14, TS::Float, VD::e2D);
    e[15] = {.binding = 15,
             .visibility = wgpu::ShaderStage::Fragment,
             .sampler = {.type = wgpu::SamplerBindingType::Filtering}};
    tex(16, TS::Float, VD::Cube);
    tex(17, TS::Float, VD::Cube);
    tex(18, TS::Float, VD::e2D);
    e[19] = {.binding = 19,
             .visibility = wgpu::ShaderStage::Fragment,
             .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = kTapBytes}};
    tex(21, TS::UnfilterableFloat, VD::e2D);
    tex(22, TS::UnfilterableFloat, VD::e2D);
    tex(23, TS::Float, VD::e2D);
    tex(24, TS::Uint, VD::e2D);
    tex(25, TS::Float, VD::e3D);
    e[20] = e[22];
    e[22] = e[23];
    e[23] = e[24];
    e[24] = e[25];
    // (the lamps, room_lamps.cpp: their block, their shadow layers)
    e[25] = {.binding = rlmp::kBindLamps,
             .visibility = wgpu::ShaderStage::Fragment,
             .buffer = {.type = wgpu::BufferBindingType::ReadOnlyStorage, .minBindingSize = 16}};
    e[26] = {.binding = rlmp::kBindOmni,
             .visibility = wgpu::ShaderStage::Fragment,
             .texture = {.sampleType = TS::UnfilterableFloat, .viewDimension = VD::e2DArray}};
    // (the reflection coating's plane picture)
    e[27] = {.binding = 20,
             .visibility = wgpu::ShaderStage::Fragment,
             .texture = {.sampleType = TS::Float, .viewDimension = VD::e2D}};
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake deferred apply", .entryCount = 28, .entries = e};
    sApplyLayout = dev.CreateBindGroupLayout(&ld);
    // the forward draws' frame inputs (Q29): the apply's lights (no G-buffer, no scene colour), their own tap
    wgpu::BindGroupLayoutEntry fe[18] = {};
    size_t n = 0;
    for (size_t k = 0; k < 27; k++) {
      const auto& x = e[k];
      if (x.binding <= 1 || (x.binding >= 8 && x.binding <= 18) || x.binding == 25 || x.binding == rlmp::kBindLamps) {
        fe[n++] = x;
      }
    }
    fe[n++] = {.binding = 20,
               .visibility = wgpu::ShaderStage::Fragment,
               .buffer = {.type = wgpu::BufferBindingType::Storage, .minBindingSize = kFwdTapBytes}};
    fe[n++] = {.binding = 28, // (the leaves' layer pass result)
               .visibility = wgpu::ShaderStage::Fragment,
               .texture = {.sampleType = TS::Float, .viewDimension = VD::e2D}};
    const wgpu::BindGroupLayoutDescriptor fld{.label = "Remake forward", .entryCount = n, .entries = fe};
    sFwdLayout = dev.CreateBindGroupLayout(&fld);
    const wgpu::BindGroupLayoutDescriptor dld{.label = "Remake forward depth", .entryCount = 1, .entries = &e[7]};
    sFwdDepthLayout = dev.CreateBindGroupLayout(&dld);
  }
  {
    // the light decals' frame inputs: the light uniform, t0, t2, t3, x and w, the G-buffer's and the scene's depth
    wgpu::BindGroupLayoutEntry e[7] = {};
    e[0] = {.binding = 0,
            .visibility = wgpu::ShaderStage::Fragment,
            .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(LightU)}};
    for (uint32_t b = 1; b <= 6; b++) {
      e[b] = {.binding = b,
              .visibility = wgpu::ShaderStage::Fragment,
              .texture = {.sampleType = b == 5 ? wgpu::TextureSampleType::Depth
                                               : wgpu::TextureSampleType::UnfilterableFloat,
                          .viewDimension = wgpu::TextureViewDimension::e2D}};
    }
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake light decals", .entryCount = 7, .entries = e};
    sDecalLayout = dev.CreateBindGroupLayout(&ld);
  }
  {
    const wgpu::BindGroupLayoutEntry e[2] = {
        {.binding = 0,
         .visibility = wgpu::ShaderStage::Fragment,
         .texture = {.sampleType = wgpu::TextureSampleType::Depth, .viewDimension = wgpu::TextureViewDimension::e2D}},
        {.binding = 1,
         .visibility = wgpu::ShaderStage::Fragment,
         .buffer = {.type = wgpu::BufferBindingType::Uniform, .minBindingSize = sizeof(CasU)}},
    };
    const wgpu::BindGroupLayoutDescriptor ld{.label = "Remake cascade moments", .entryCount = 2, .entries = e};
    sMomLayout = dev.CreateBindGroupLayout(&ld);
    const wgpu::BindGroupLayoutEntry b{
        .binding = 0,
        .visibility = wgpu::ShaderStage::Fragment,
        .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                    .viewDimension = wgpu::TextureViewDimension::e2D}};
    const wgpu::BindGroupLayoutDescriptor bd{.label = "Remake cascade blur", .entryCount = 1, .entries = &b};
    sBlurLayout = dev.CreateBindGroupLayout(&bd);
    sCasModule = moduleOf(dev, kCasWgsl, "Remake cascades");
    // (the maps' stand-in: two white layers, p 1)
    const wgpu::TextureDescriptor td{.label = "Remake cascades (none)",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {1, 1, 2},
                                     .format = kCasMap};
    sWhiteMaps = dev.CreateTexture(&td);
    const float one[4] = {1, 1, 1, 1};
    const wgpu::TexelCopyTextureInfo dst{.texture = sWhiteMaps};
    const wgpu::TexelCopyBufferLayout lay{.bytesPerRow = 8, .rowsPerImage = 1};
    const wgpu::Extent3D ext{1, 1, 2};
    dev.GetQueue().WriteTexture(&dst, one, sizeof one, &lay, &ext);
    const wgpu::TextureViewDescriptor av{.dimension = wgpu::TextureViewDimension::e2DArray};
    sWhiteMapsV = sWhiteMaps.CreateView(&av);
  }
  sGbufModule = moduleOf(dev, kGbufWgsl, "Remake G-buffer");
  {
    static const std::string code = std::string(roomLightUniformWgsl()) + kApplyWgsl + rlmp::wgsl(); // (+ the lamps)
    sApplyModule = moduleOf(dev, code.c_str(), "Remake deferred apply");
    static const std::string fcode = code + kFwdWgsl;
    sFwdModule = moduleOf(dev, fcode.c_str(), "Remake forward");
  }
  standIns(dev);
  // the Dummy reflectance (Q16: BC7 sRGB texels 25, 25: F0 0.0097, roughness 0.990) as one sRGB texel; white
  sDummyD0 = texel1(dev, sDummyD0Tex, wgpu::TextureFormat::RGBA8UnormSrgb, 0xFFFF1919u, "Remake Dummy reflectance");
  sWhite = texel1(dev, sWhiteTex, wgpu::TextureFormat::RGBA8Unorm, 0xFFFFFFFFu, "Remake white");
}

// variants: the cull (0 none, 1 front, 2 back) + 3 x the decal kind (0 a surface)
wgpu::RenderPipeline gbufBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6}, // (the tangent: the normal maps)
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  const int cull = variant % 3, decal = variant / 3;
  using BF = wgpu::BlendFactor;
  using BO = wgpu::BlendOperation;
  using BC = decltype(wgpu::BlendState::color);
  using CW = wgpu::ColorWriteMask;
  const BC over{.operation = BO::Add, .srcFactor = BF::SrcAlpha, .dstFactor = BF::OneMinusSrcAlpha};
  const BC raise{.operation = BO::Add, .srcFactor = BF::One, .dstFactor = BF::OneMinusSrcAlpha};
  const BC mn{.operation = BO::Min, .srcFactor = BF::One, .dstFactor = BF::One};
  const BC mx{.operation = BO::Max, .srcFactor = BF::One, .dstFactor = BF::One};
  const wgpu::BlendState sOver{.color = over, .alpha = raise};   // t0 base: albedo over, O' = a + O (1 - a)
  const wgpu::BlendState sOverRgb{.color = over, .alpha = over}; // t0 detail, t2 rg, t3 z: over
  const wgpu::BlendState sMin{.color = mn, .alpha = mn};
  const wgpu::BlendState sMax{.color = mx, .alpha = mx};
  wgpu::ColorTargetState targets[5] = {{.format = kT0}, {.format = kT1}, {.format = kT2}, {.format = kT3},
                                       {.format = kT4}};
  if (decal != 0) {
    targets[4].writeMask = CW::None; // (the stencil bits: the surfaces' own)
  }
  switch (decal) {
  case 1: // base
    targets[0].blend = &sOver;
    targets[1].writeMask = CW::None;
    targets[2].writeMask = CW::None;
    targets[3].blend = &sOverRgb;
    targets[3].writeMask = CW::Blue;
    break;
  case 2: // detail: albedo over, F0 / roughness over (its replaces: kind 6)
    targets[0].blend = &sOverRgb;
    targets[0].writeMask = CW::Red | CW::Green | CW::Blue;
    targets[1].writeMask = CW::None;
    targets[2].blend = &sOverRgb;
    targets[2].writeMask = CW::Red | CW::Green;
    targets[3].writeMask = CW::None;
    break;
  case 6: // detail's replaces (Q25b): t2.a 0, t1.b the emission. REMAKE_GAP: its _n0 normal in the decal box's frame
    targets[0].writeMask = CW::None;
    targets[1].writeMask = CW::Blue;
    targets[2].writeMask = CW::Alpha;
    targets[3].writeMask = CW::None;
    break;
  case 11: // a paper eye: the albedo over by its coverage x opacity, the rest kept (Q30-1)
    targets[0].blend = &sOverRgb;
    targets[0].writeMask = CW::Red | CW::Green | CW::Blue;
    targets[1].writeMask = CW::None;
    targets[2].writeMask = CW::None;
    targets[3].writeMask = CW::None;
    break;
  case 7: // a forward draw's mark: row 255
    targets[0].writeMask = CW::None;
    targets[1].writeMask = CW::None;
    targets[2].writeMask = CW::Alpha;
    targets[3].writeMask = CW::None;
    break;
  case 3: // occlusion: the smaller O
  case 4: // shadow: the smaller shadow result (t3.w, Q25a)
  case 5: // multimap: the smaller O and bake sun
    targets[0].blend = &sMin;
    targets[0].writeMask = decal == 4 ? CW::None : CW::Alpha;
    targets[1].writeMask = CW::None;
    targets[2].blend = &sMax;
    targets[2].writeMask = decal == 5 ? CW::Blue : CW::None;
    targets[3].blend = &sMin;
    targets[3].writeMask = decal == 3 ? CW::Blue : decal == 4 ? CW::Alpha : CW::Green | CW::Blue;
    break;
  default:
    break;
  }
  const wgpu::FragmentState fragment{
      .module = sGbufModule, .entryPoint = decal == 0 ? "fs_main" : decal == 6 ? "fs_decal_rep" : "fs_decal",
      .targetCount = 5, .targets = targets};
  const wgpu::BindGroupLayout groups[2] = {sViewLayout, sTexLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 2, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  // (reversed Z, as the scene: integration rule 4.1)
  // (decals: tested, never written)
  const wgpu::DepthStencilState depth{
      .format = kDepth,
      .depthWriteEnabled = decal == 0 ? wgpu::OptionalBool::True : wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::GreaterEqual,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake G-buffer",
      .layout = pl,
      .vertex = {.module = sGbufModule, .entryPoint = "vs_main", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = cull == 1   ? wgpu::CullMode::Front
                                : cull == 2 ? wgpu::CullMode::Back
                                            : wgpu::CullMode::None},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sGbufCache{"remake_gbuffer", gbufBuild};

// the sun's casters into a cascade's depth (Q26b 3): the G-buffer's vertices, depth only (16 bits, nearest the
// light kept), alpha-tested cut-outs. Variants: the cull (0 none, 1 front, 2 back)
wgpu::RenderPipeline castBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6}, // (the tangent: the normal maps)
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  const wgpu::FragmentState fragment{.module = sGbufModule, .entryPoint = "fs_cast", .targetCount = 0};
  const wgpu::BindGroupLayout groups[2] = {sViewLayout, sTexLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 2, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = kCasDepth,
      .depthWriteEnabled = wgpu::OptionalBool::True,
      .depthCompare = wgpu::CompareFunction::Less,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake cascade casters",
      .layout = pl,
      .vertex = {.module = sGbufModule, .entryPoint = "vs_cast", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = variant == 1   ? wgpu::CullMode::Front
                                : variant == 2 ? wgpu::CullMode::Back
                                               : wgpu::CullMode::None},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCastCache{"remake_cascade_casters", castBuild};

// variants: 0 the moments, 1 the blur across, 2 the blur down, 3 the up-scale
wgpu::RenderPipeline casFullBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::ColorTargetState target{.format = kCasMap};
  const char* entry = variant == 0 ? "fs_moments" : variant == 1 ? "fs_blur_h" : variant == 2 ? "fs_blur_v" : "fs_up";
  const wgpu::FragmentState fragment{.module = sCasModule, .entryPoint = entry, .targetCount = 1, .targets = &target};
  const wgpu::BindGroupLayout groups[2] = {sMomLayout, sBlurLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = variant == 0 ? 1u : 2u,
                                           .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake cascade maps",
      .layout = pl,
      .vertex = {.module = sCasModule, .entryPoint = "vs_full"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCasFullCache{"remake_cascade_maps", casFullBuild};

// (render worker) the cascades' targets at their side
bool casTargets(const wgpu::Device& dev, const Packet& p) {
  sTargetsUsed = true;
  const uint32_t size = uint32_t(p.casSize), blur = uint32_t(p.casBlur);
  if (sC.size == size && sC.blur == blur && sC.depthSize[0] == uint32_t(p.casDepth[0]) &&
      sC.depthSize[1] == uint32_t(p.casDepth[1]) && sC.mapsV) {
    return true;
  }
  sC = {};
  const auto mk = [&](wgpu::TextureFormat f, uint32_t side, uint32_t layers, const char* label) {
    const wgpu::TextureDescriptor td{.label = label,
                                     .usage = wgpu::TextureUsage::RenderAttachment |
                                              wgpu::TextureUsage::TextureBinding,
                                     .size = {side, side, layers},
                                     .format = f};
    return dev.CreateTexture(&td);
  };
  for (int c = 0; c < 2; c++) {
    sC.depth[c] = mk(kCasDepth, uint32_t(p.casDepth[c]), 1, "Remake cascade depth");
    if (!sC.depth[c]) {
      sC = {};
      return false;
    }
    sC.depthV[c] = sC.depth[c].CreateView();
    sC.depthSize[c] = uint32_t(p.casDepth[c]);
  }
  sC.blur0 = mk(kCasMap, blur, 1, "Remake cascade moments");
  sC.blur1 = mk(kCasMap, blur, 1, "Remake cascade blur");
  sC.maps = mk(kCasMap, size, 2, "Remake cascades");
  if (!sC.blur0 || !sC.blur1 || !sC.maps) {
    sC = {};
    return false;
  }
  sC.blur = blur;
  sC.blur0V = sC.blur0.CreateView();
  sC.blur1V = sC.blur1.CreateView();
  const wgpu::TextureViewDescriptor av{.dimension = wgpu::TextureViewDimension::e2DArray};
  sC.mapsV = sC.maps.CreateView(&av);
  for (uint32_t c = 0; c < 2; c++) {
    const wgpu::TextureViewDescriptor lv{
        .dimension = wgpu::TextureViewDimension::e2D, .baseArrayLayer = c, .arrayLayerCount = 1};
    sC.layerV[c] = sC.maps.CreateView(&lv);
  }
  sC.size = size;
  return true;
}
bool sCasDrawn = false; // (render worker) this frame's maps drawn (else the stand-in: lit)

wgpu::RenderPipeline applyBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::ColorTargetState target[2] = {{.format = kHdr}, {.format = kXw}};
  // (variant 1: fs_lit, the screen-space reflection's source)
  const wgpu::FragmentState fragment{
      .module = sApplyModule, .entryPoint = variant == 1 ? "fs_lit" : "fs_main", .targetCount = 2, .targets = target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sApplyLayout};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake deferred apply",
      .layout = pl,
      .vertex = {.module = sApplyModule, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sApplyCache{"remake_deferred_apply", applyBuild};

// the SSAO pass (Q30-3): the apply's group, its own target
const aurora::gfx::RenderTargetLayout& ssaoLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D5353414F31ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kAo;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
wgpu::RenderPipeline ssaoBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::ColorTargetState target{.format = kAo};
  const wgpu::FragmentState fragment{.module = sApplyModule, .entryPoint = "fs_ssao", .targetCount = 1, .targets = &target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sApplyLayout};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake SSAO",
      .layout = pl,
      .vertex = {.module = sApplyModule, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sSsaoCache{"remake_ssao", ssaoBuild};

// the light decals (Q26a): the G-buffer's vertices, added into the HDR frame (its alpha's codes kept), no depth
// target (tested in the shader against the G-buffer's and the scene's). Variants: the cull
const aurora::gfx::RenderTargetLayout& decalLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4C44434C31ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdr;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
wgpu::RenderPipeline decalBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6}, // (the tangent: the normal maps)
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  using BC = decltype(wgpu::BlendState::color);
  const BC add{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::One,
                 .dstFactor = wgpu::BlendFactor::One};
  const wgpu::BlendState blend{.color = add, .alpha = add};
  const wgpu::ColorTargetState target{.format = kHdr,
                                      .blend = &blend,
                                      .writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green |
                                                   wgpu::ColorWriteMask::Blue};
  const wgpu::FragmentState fragment{
      .module = sGbufModule, .entryPoint = "fs_light_decal", .targetCount = 1, .targets = &target};
  const wgpu::BindGroupLayout groups[3] = {sViewLayout, sTexLayout, sDecalLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake light decals",
      .layout = pl,
      .vertex = {.module = sGbufModule, .entryPoint = "vs_main", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = variant == 1   ? wgpu::CullMode::Front
                                : variant == 2 ? wgpu::CullMode::Back
                                               : wgpu::CullMode::None},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sDecalCache{"remake_light_decals", decalBuild};

// the forward translucents (Q29 4-5): into the HDR frame (its alpha's codes kept), tested Less against the scene's
// depth (ours reversed: Greater) in their own copy of it, written by blend and addmul only. Variants: the cull + 3 x
// the blend (0 over: src a + dst (1 - a), 1 added: src a + dst, 2 multiplied: dst src, unexposed) + 9 x the write
const aurora::gfx::RenderTargetLayout& fwdLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4657443032ull;
    l.colorAttachmentCount = 2;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdr;
    l.colorAttachments[1].format = kXw;
    l.depthStencilFormat = kDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& fwdDepthLayoutRt() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4657444431ull;
    l.colorAttachmentCount = 0;
    l.depthStencilFormat = kDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
wgpu::RenderPipeline fwdBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const int cull = variant % 3, mode = (variant / 3) % 3;
  const bool write = variant >= 9;
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6}, // (the tangent: the normal maps)
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  using BF = wgpu::BlendFactor;
  using BC = decltype(wgpu::BlendState::color);
  const BC col{.operation = wgpu::BlendOperation::Add,
                 .srcFactor = mode == 2 ? BF::Zero : BF::SrcAlpha,
                 .dstFactor = mode == 0 ? BF::OneMinusSrcAlpha : mode == 1 ? BF::One : BF::Src};
  const BC keep{.operation = wgpu::BlendOperation::Add, .srcFactor = BF::Zero, .dstFactor = BF::One};
  const wgpu::BlendState blend{.color = col, .alpha = keep};
  const wgpu::ColorTargetState target[2] = {
      {.format = kHdr,
       .blend = &blend,
       .writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Blue},
      {.format = kXw, .blend = &blend, .writeMask = wgpu::ColorWriteMask::Blue}};
  const wgpu::FragmentState fragment{.module = sFwdModule,
                                     .entryPoint = mode == 2 ? "fs_fwd_mul" : "fs_fwd",
                                     .targetCount = 2,
                                     .targets = target};
  const wgpu::BindGroupLayout groups[3] = {sFwdLayout, sViewLayout, sTexLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = kDepth,
      .depthWriteEnabled = write ? wgpu::OptionalBool::True : wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::Greater,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake forward",
      .layout = pl,
      .vertex = {.module = sFwdModule, .entryPoint = "vs_fwd", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = cull == 1   ? wgpu::CullMode::Front
                                : cull == 2 ? wgpu::CullMode::Back
                                            : wgpu::CullMode::None},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sFwdCache{"remake_forward", fwdBuild};
// ---- the leaves' layer pass (remake_leaf_math.h): into its buffer (green the thickness, alpha what the cards in
// front let through), tested against the forward depth, never written: green - t (1 - the buffer's alpha) (a reverse
// subtract), alpha x (1 - c). Variants: the cull
const aurora::gfx::RenderTargetLayout& leafLayerLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4C45414631ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kLeafLayer;
    l.depthStencilFormat = kDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
wgpu::RenderPipeline leafLayerBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const int cull = variant % 3;
  const wgpu::VertexAttribute attrs[7] = {
      {.format = wgpu::VertexFormat::Float32x3, .offset = 0, .shaderLocation = 0},
      {.format = wgpu::VertexFormat::Float32x3, .offset = 12, .shaderLocation = 1},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 24, .shaderLocation = 2},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 32, .shaderLocation = 3},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 40, .shaderLocation = 4},
      {.format = wgpu::VertexFormat::Float32x2, .offset = 48, .shaderLocation = 5},
      {.format = wgpu::VertexFormat::Float32x4, .offset = 56, .shaderLocation = 6},
  };
  const wgpu::VertexBufferLayout vbl{
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = kVertFloats * 4, .attributeCount = 7, .attributes = attrs};
  using BF = wgpu::BlendFactor;
  const wgpu::BlendState blend{
      .color = {.operation = wgpu::BlendOperation::ReverseSubtract, .srcFactor = BF::OneMinusDstAlpha,
                .dstFactor = BF::One},
      .alpha = {.operation = wgpu::BlendOperation::Add, .srcFactor = BF::Zero, .dstFactor = BF::OneMinusSrcAlpha}};
  const wgpu::ColorTargetState target{
      .format = kLeafLayer, .blend = &blend, .writeMask = wgpu::ColorWriteMask::Green | wgpu::ColorWriteMask::Alpha};
  const wgpu::FragmentState fragment{.module = sFwdModule, .entryPoint = "fs_leaf_layer", .targetCount = 1,
                                     .targets = &target};
  const wgpu::BindGroupLayout groups[3] = {sFwdLayout, sViewLayout, sTexLayout};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 3, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = kDepth,
      .depthWriteEnabled = wgpu::OptionalBool::False,
      .depthCompare = wgpu::CompareFunction::Greater,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake leaf layers",
      .layout = pl,
      .vertex = {.module = sFwdModule, .entryPoint = "vs_fwd", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = cull == 1   ? wgpu::CullMode::Front
                                : cull == 2 ? wgpu::CullMode::Back
                                            : wgpu::CullMode::None},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sLeafLayerCache{"remake_leaf_layer", leafLayerBuild};
// ---- (the leaves' layer pass)
wgpu::RenderPipeline fwdDepthBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int) {
  std::unique_lock lock{sGpuMutex};
  ensureShared(dev);
  const wgpu::FragmentState fragment{.module = sFwdModule, .entryPoint = "fs_fwd_depth", .targetCount = 0};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sFwdDepthLayout};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::DepthStencilState depth{
      .format = kDepth,
      .depthWriteEnabled = wgpu::OptionalBool::True,
      .depthCompare = wgpu::CompareFunction::Always,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake forward depth",
      .layout = pl,
      .vertex = {.module = sFwdModule, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  lock.unlock(); // (the build unlocked: under the lock, the render worker and game thread waited out each compile)
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sFwdDepthCache{"remake_forward_depth", fwdDepthBuild};

// (render worker) the packet the G-buffer drew from: its light decals drawn by the apply
std::shared_ptr<Packet> sDrawnPacket;

wgpu::Sampler samplerFor(const wgpu::Device& dev, int ws, int wt) {
  auto mode = [](int w) {
    return w == GX_CLAMP ? wgpu::AddressMode::ClampToEdge
           : w == GX_MIRROR ? wgpu::AddressMode::MirrorRepeat
                            : wgpu::AddressMode::Repeat;
  };
  const int key = ws * 16 + wt;
  auto it = sSamplers.find(key);
  if (it != sSamplers.end()) {
    return it->second;
  }
  const wgpu::SamplerDescriptor sd{
      .label = "Remake G-buffer",
      .addressModeU = mode(ws),
      .addressModeV = mode(wt),
      .magFilter = wgpu::FilterMode::Linear,
      .minFilter = wgpu::FilterMode::Linear,
      .mipmapFilter = wgpu::MipmapFilterMode::Linear,
      .maxAnisotropy = 4,
  };
  return sSamplers[key] = dev.CreateSampler(&sd);
}

// a packed PC format's WebGPU format (its sRGB variant when `srgb`), block size and bytes per block
bool packedFormat(uint32_t fmt, bool srgb, wgpu::TextureFormat& out, int& bw, int& bh, int& bpb) {
  using F = wgpu::TextureFormat;
  bw = bh = 4;
  bpb = 16;
  if (fmt == GX_TF_BC1_PC) {
    out = srgb ? F::BC1RGBAUnormSrgb : F::BC1RGBAUnorm;
    bpb = 8;
    return true;
  }
  if (fmt == GX_TF_BC3_PC) {
    out = srgb ? F::BC3RGBAUnormSrgb : F::BC3RGBAUnorm;
    return true;
  }
  if (fmt == GX_TF_BC7_PC) {
    out = srgb ? F::BC7RGBAUnormSrgb : F::BC7RGBAUnorm;
    return true;
  }
  if (fmt >= GX_TF_ASTC4x4_PC && fmt <= GX_TF_ASTC12x12_PC) {
    static const int kDim[14][2] = {{4, 4}, {5, 4}, {5, 5}, {6, 5}, {6, 6}, {8, 5}, {8, 6},
                                    {8, 8}, {10, 5}, {10, 6}, {10, 8}, {10, 10}, {12, 10}, {12, 12}};
    static const F kU[14] = {F::ASTC4x4Unorm,   F::ASTC5x4Unorm,   F::ASTC5x5Unorm,   F::ASTC6x5Unorm,
                             F::ASTC6x6Unorm,   F::ASTC8x5Unorm,   F::ASTC8x6Unorm,   F::ASTC8x8Unorm,
                             F::ASTC10x5Unorm,  F::ASTC10x6Unorm,  F::ASTC10x8Unorm,  F::ASTC10x10Unorm,
                             F::ASTC12x10Unorm, F::ASTC12x12Unorm};
    static const F kS[14] = {F::ASTC4x4UnormSrgb,   F::ASTC5x4UnormSrgb,   F::ASTC5x5UnormSrgb,
                             F::ASTC6x5UnormSrgb,   F::ASTC6x6UnormSrgb,   F::ASTC8x5UnormSrgb,
                             F::ASTC8x6UnormSrgb,   F::ASTC8x8UnormSrgb,   F::ASTC10x5UnormSrgb,
                             F::ASTC10x6UnormSrgb,  F::ASTC10x8UnormSrgb,  F::ASTC10x10UnormSrgb,
                             F::ASTC12x10UnormSrgb, F::ASTC12x12UnormSrgb};
    const int i = int(fmt - GX_TF_ASTC4x4_PC);
    out = srgb ? kS[i] : kU[i];
    bw = kDim[i][0];
    bh = kDim[i][1];
    return true;
  }
  return false;
}

// ---- the texture check (render worker): a draw left out, or a map of one stood in by the Dummy or white, because
// its mesh or texture isn't on the GPU. The rule: every remake texture a room uses is there before
// its first visible frame and stays put; such a draw pops, or its map swaps, on screen. Counted here, said by the game
// thread (texCheckSay: "[rmdeferred] texcheck: ..."), a row gate (flicker sweep, tools/port/flicker_sweep.py)
void texMissDraw() { sMissDraws.fetch_add(1, std::memory_order_relaxed); }
void texMissMap() { sMissMaps.fetch_add(1, std::memory_order_relaxed); }

// ---- the normal maps: a draw's maps' group entries (a0, d0, m0, p0, the normal map n0; a missing one the Dummy
// reflectance for d0, else white) and its key
void mapsEntries(const wgpu::Device& dev, const Draw& d, const wgpu::TextureView& dummy,
                 const wgpu::TextureView& white, wgpu::BindGroupEntry te[10]) {
  const uint32_t ids[5] = {d.a0, d.d0, d.m0, d.p0, d.n0};
  for (uint32_t s = 0; s < 5; s++) {
    auto t = ids[s] != 0 ? sTexs.find(ids[s]) : sTexs.end();
    if (ids[s] != 0 && (t == sTexs.end() || !t->second.view)) {
      texMissMap(); // (a map the draw has, not on the GPU: a stand-in now, the map later, a swap on screen)
    }
    wgpu::TextureView v = t != sTexs.end() && t->second.view ? t->second.view : s == 1 ? dummy : white;
    te[2 * s] = {.binding = 2 * s, .textureView = v};
    te[2 * s + 1] = {.binding = 2 * s + 1, .sampler = samplerFor(dev, d.wrap[s][0], d.wrap[s][1])};
  }
}
std::array<uint64_t, 5> mapsKey(const Draw& d) {
  const uint32_t ids[5] = {d.a0, d.d0, d.m0, d.p0, d.n0};
  std::array<uint64_t, 5> key{};
  for (int s = 0; s < 5; s++) {
    key[size_t(s)] = uint64_t(ids[s]) << 16 | uint64_t(d.wrap[s][0]) << 8 | uint64_t(d.wrap[s][1]);
  }
  return key;
}
// ---- (the normal maps)

void uploadTex(const wgpu::Device& dev, const wgpu::Queue& q, const TexUp& up) {
  const TexDesc& d = up.d;
  wgpu::TextureFormat f;
  int bw = 1, bh = 1, bpb = 4;
  const uint8_t* srcData = up.ptr;
  size_t srcSize = up.n;
  std::vector<uint8_t> dec; // (a BC5 SNORM normal map decoded here where the device samples no BC)
  if (d.fmt == kTexBc5Snorm) {
    if (dev.HasFeature(wgpu::FeatureName::TextureCompressionBC)) {
      f = wgpu::TextureFormat::BC5RGSnorm;
      bw = bh = 4;
      bpb = 16;
    } else {
      // (two channels, as BC5 itself samples: red and green, blue 0, alpha 1. RGBA8 was twice the memory for the
      // same values, and a phone without BC (an iPhone) keeps every normal map this way)
      f = wgpu::TextureFormat::RG8Snorm;
      bpb = 2;
      size_t at = 0;
      for (int l = 0; l < std::max(1, d.levels); l++) {
        const int lw = std::max(1, d.w >> l), lh = std::max(1, d.h >> l);
        const int bx = (lw + 3) / 4, by = (lh + 3) / 4;
        if (at + size_t(bx) * size_t(by) * 16 > up.n) {
          break;
        }
        const size_t base = dec.size();
        dec.resize(base + size_t(lw) * size_t(lh) * 2, 0);
        for (int y = 0; y < by; y++) {
          for (int x = 0; x < bx; x++) {
            int8_t px[16][2];
            rnmm::bc5sBlock(up.ptr + at + (size_t(y) * size_t(bx) + size_t(x)) * 16, px);
            for (int i = 0; i < 16; i++) {
              const int tx = x * 4 + i % 4, ty = y * 4 + i / 4;
              if (tx < lw && ty < lh) {
                int8_t* o = reinterpret_cast<int8_t*>(&dec[base + (size_t(ty) * size_t(lw) + size_t(tx)) * 2]);
                o[0] = px[i][0];
                o[1] = px[i][1];
              }
            }
          }
        }
        at += size_t(bx) * size_t(by) * 16;
      }
      srcData = dec.data();
      srcSize = dec.size();
    }
  } else if (d.fmt == GX_TF_RGBA8_PC) {
    f = d.srgb ? wgpu::TextureFormat::RGBA8UnormSrgb : wgpu::TextureFormat::RGBA8Unorm;
  } else if (!packedFormat(d.fmt, d.srgb, f, bw, bh, bpb)) {
    return;
  }
  const uint32_t levels = uint32_t(std::max(1, d.levels));
  const wgpu::TextureDescriptor td{
      .label = "Remake G-buffer map",
      .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
      .size = {uint32_t(d.w), uint32_t(d.h), 1},
      .format = f,
      .mipLevelCount = levels,
  };
  GpuTex g;
  g.tex = dev.CreateTexture(&td);
  if (!g.tex) {
    return;
  }
  size_t at = 0;
  for (uint32_t l = 0; l < levels; l++) {
    const uint32_t lw = std::max(1, d.w >> l), lh = std::max(1, d.h >> l);
    const uint32_t bx = (lw + uint32_t(bw) - 1) / uint32_t(bw), by = (lh + uint32_t(bh) - 1) / uint32_t(bh);
    const size_t n = size_t(bx) * by * uint32_t(bpb);
    if (at + n > srcSize) {
      break;
    }
    const wgpu::TexelCopyTextureInfo dst{.texture = g.tex, .mipLevel = l};
    const wgpu::TexelCopyBufferLayout layout{.bytesPerRow = bx * uint32_t(bpb), .rowsPerImage = by};
    const wgpu::Extent3D ext{bx * uint32_t(bw), by * uint32_t(bh), 1};
    q.WriteTexture(&dst, srcData + at, n, &layout, &ext);
    at += n;
  }
  g.view = g.tex.CreateView();
  g.bytes = at;
  texGone(up.id); // (an id made twice: the first let go)
  sGpuTexBytes += g.bytes;
  sGpuTexN++;
  sTexs[up.id] = std::move(g);
}

void uploadMesh(const wgpu::Device& dev, const wgpu::Queue& q, const MeshUp& up) {
  GpuMesh g;
  const wgpu::BufferDescriptor vd{.label = "Remake G-buffer mesh",
                                  .usage = wgpu::BufferUsage::Vertex | wgpu::BufferUsage::CopyDst,
                                  .size = (up.verts.size() * 4 + 3) & ~size_t(3)};
  const wgpu::BufferDescriptor id{.label = "Remake G-buffer mesh indices",
                                  .usage = wgpu::BufferUsage::Index | wgpu::BufferUsage::CopyDst,
                                  .size = (up.idx.size() * 4 + 3) & ~size_t(3)};
  g.vb = dev.CreateBuffer(&vd);
  g.ib = dev.CreateBuffer(&id);
  if (!g.vb || !g.ib) {
    return;
  }
  q.WriteBuffer(g.vb, 0, up.verts.data(), up.verts.size() * 4);
  q.WriteBuffer(g.ib, 0, up.idx.data(), up.idx.size() * 4);
  g.ni = uint32_t(up.idx.size());
  g.bytes = size_t(vd.size + id.size);
  meshGone(up.id); // (an id made twice: the first let go)
  sGpuMeshBytes += g.bytes;
  sGpuMeshN++;
  sMeshes[up.id] = std::move(g);
}

bool targets(const wgpu::Device& dev, uint32_t w, uint32_t h) {
  sTargetsUsed = true;
  if (sT.w == w && sT.h == h && sT.depthV) {
    return true;
  }
  sT = {};
  const wgpu::TextureFormat f[5] = {kT0, kT1, kT2, kT3, kT4};
  static const char* const kLabel[5] = {"Remake G-buffer t0", "Remake G-buffer t1", "Remake G-buffer t2",
                                        "Remake G-buffer t3", "Remake G-buffer stencil bits"};
  for (int i = 0; i < 5; i++) {
    const wgpu::TextureDescriptor td{
        .label = kLabel[i],
        .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding |
                 (i == 4 || i == 1 ? wgpu::TextureUsage::CopySrc
                                   : wgpu::TextureUsage::None), // (room_refl's stencil filter; the decals' normals)
        .size = {w, h, 1},
        .format = f[i],
    };
    sT.t[i] = dev.CreateTexture(&td);
    if (!sT.t[i]) {
      sT = {};
      return false;
    }
    sT.v[i] = sT.t[i].CreateView();
  }
  const wgpu::TextureDescriptor dd{
      .label = "Remake G-buffer depth",
      .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
      .size = {w, h, 1},
      .format = kDepth,
  };
  sT.depth = dev.CreateTexture(&dd);
  if (!sT.depth) {
    sT = {};
    return false;
  }
  sT.depthV = sT.depth.CreateView();
  const wgpu::TextureDescriptor xd{
      .label = "Remake deferred shadow result",
      .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
      .size = {w, h, 1},
      .format = kXw,
  };
  sT.xw = dev.CreateTexture(&xd);
  if (!sT.xw) {
    sT = {};
    return false;
  }
  sT.xwV = sT.xw.CreateView();
  const wgpu::TextureDescriptor fd{
      .label = "Remake forward depth",
      .usage = wgpu::TextureUsage::RenderAttachment,
      .size = {w, h, 1},
      .format = kDepth,
  };
  sT.fdepth = dev.CreateTexture(&fd);
  if (!sT.fdepth) {
    sT = {};
    return false;
  }
  sT.fdepthV = sT.fdepth.CreateView();
  const wgpu::TextureDescriptor lfd{
      .label = "Remake leaf layers",
      .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
      .size = {w, h, 1},
      .format = kLeafLayer,
  };
  sT.leaf = dev.CreateTexture(&lfd);
  if (!sT.leaf) {
    sT = {};
    return false;
  }
  sT.leafV = sT.leaf.CreateView();
  const wgpu::TextureDescriptor ad{
      .label = "Remake SSAO",
      .usage = wgpu::TextureUsage::RenderAttachment | wgpu::TextureUsage::TextureBinding,
      .size = {w, h, 1},
      .format = kAo,
  };
  sT.ao = dev.CreateTexture(&ad);
  if (!sT.ao) {
    sT = {};
    return false;
  }
  sT.aoV = sT.ao.CreateView();
  sT.w = w;
  sT.h = h;
  // (said in the flight record: these follow the scene's size, about 43 bytes a pixel here and as much again in the
  // light, reflection and post passes' own; an iPhone's supersampled scene made them a GB, 11-30)
  portFlightMark("remake G-buffer %ux%u: %llu MB", w, h, (unsigned long long)(uint64_t(w) * h * 43u >> 20));
  return true;
}

void gbufTask(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const void* data,
              size_t size, void*) {
  if (size != sizeof(TaskPayload)) {
    return;
  }
  TaskPayload tp;
  std::memcpy(&tp, data, sizeof tp);
  std::shared_ptr<Packet> p;
  {
    std::lock_guard lock{sPacketMutex};
    auto it = sPackets.find(tp.seq);
    if (it == sPackets.end()) {
      return;
    }
    p = it->second;
    sPackets.erase(it);
  }
  for (uint32_t id : p->meshFree) {
    meshGone(id);
  }
  for (uint32_t id : p->texFree) {
    texGone(id);
  }
  for (const auto& m : p->meshUps) {
    uploadMesh(ctx.device, ctx.queue, *m);
  }
  for (const auto& t : p->texUps) {
    uploadTex(ctx.device, ctx.queue, *t);
  }
  // (the uploads' CPU sides let go once given to the GPU: the packet is kept as the last drawn one (sDrawnPacket)
  // until the next, and with them the maps' copies and the textures read in place stood a frame longer; a phone's
  // GPU memory is its system memory, so both sides count)
  p->meshUps.clear();
  p->meshUps.shrink_to_fit();
  p->texUps.clear();
  p->texUps.shrink_to_fit();
  {
    std::lock_guard lock{sGpuMutex};
    if (sBlack3V) {
      lightUploads(ctx.device, ctx.queue);
    }
  }
  if (p->draws.empty()) {
    sDrawnPacket.reset();
    return;
  }
  if (!p->dynVerts.empty()) {
    const uint64_t bytes = p->dynVerts.size() * 4;
    if (!sDyn || sDyn.GetSize() < bytes) {
      const wgpu::BufferDescriptor bd{.label = "Remake G-buffer posed vertices",
                                      .usage = wgpu::BufferUsage::Vertex | wgpu::BufferUsage::CopyDst,
                                      .size = (bytes + 0xFFFF) & ~uint64_t(0xFFFF)};
      sDyn = ctx.device.CreateBuffer(&bd);
    }
    ctx.queue.WriteBuffer(sDyn, 0, p->dynVerts.data(), bytes);
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = gbufLayout();
  wgpu::RenderPipeline pl[3 * kDecalKinds];
  for (int v = 0; v < 3; v++) {
    pl[v] = sGbufCache.get(dc, v);
    if (!pl[v]) {
      return; // (built on the main thread at the frame's end)
    }
  }
  // (the surfaces first, then the decals in the order offered: Q22(1)'s table order)
  std::vector<uint32_t> order;
  order.reserve(p->draws.size());
  for (int pass = 0; pass < 2; pass++) {
    for (size_t i = 0; i < p->draws.size(); i++) {
      if ((p->draws[i].decal != 0) == (pass == 1)) {
        order.push_back(uint32_t(i));
      }
    }
  }
  if (!targets(ctx.device, p->w, p->h)) {
    static uint64_t sSaid = 0;
    if (sSaid != (uint64_t(p->w) << 32 | p->h)) {
      sSaid = uint64_t(p->w) << 32 | p->h;
      portFlightMark("remake G-buffer %ux%u: its targets could not be made", p->w, p->h);
    }
    if (++sFailures == 4) {
      DLOG("G-buffer: its targets could not be made (%ux%u)", p->w, p->h);
    }
    return;
  }
  wgpu::BindGroupLayout viewLayout, texLayout;
  wgpu::TextureView dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    dummy = sDummyD0;
    white = sWhite;
  }
  const wgpu::BindGroupEntry ve[2] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
  const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
  wgpu::RenderPassColorAttachment att[5];
  for (int i = 0; i < 5; i++) {
    att[i] = {.view = sT.v[i],
              .loadOp = wgpu::LoadOp::Clear,
              .storeOp = wgpu::StoreOp::Store,
              .clearValue = {0.0, 0.0, 0.0, 0.0}};
  }
  const wgpu::RenderPassDepthStencilAttachment da{
      .view = sT.depthV, .depthLoadOp = wgpu::LoadOp::Clear, .depthStoreOp = wgpu::StoreOp::Store, .depthClearValue = 0.0f};
  const wgpu::RenderPassDescriptor rp{
      .label = "Remake G-buffer", .colorAttachmentCount = 5, .colorAttachments = att, .depthStencilAttachment = &da};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                   std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, viewGroup, 0, nullptr);
  std::map<std::array<uint64_t, 5>, wgpu::BindGroup> groups;
  int bound = -1;
  uint32_t drawn = 0;
  for (const uint32_t i : order) {
    const Draw& d = p->draws[i];
    if (d.decal == 8 || d.decal == 10 || d.decal == 12 || d.box) {
      continue; // (a light decal, a forward translucent or a fading shape: the apply's, after the light; a decal's
                // box: room_decal.inc's, after this pass)
    }
    auto mi = sMeshes.find(d.mesh);
    auto ai = sTexs.find(d.a0);
    if (mi == sMeshes.end() || (!d.castOnly && (ai == sTexs.end() || !ai->second.view))) {
      texMissDraw();
      continue;
    }
    const std::array<uint64_t, 5> key = mapsKey(d);
    auto gi = groups.find(key);
    if (gi == groups.end()) {
      wgpu::BindGroupEntry te[10];
      mapsEntries(ctx.device, d, dummy, white, te);
      const wgpu::BindGroupDescriptor tgd{.layout = texLayout, .entryCount = 10, .entries = te};
      gi = groups.emplace(key, ctx.device.CreateBindGroup(&tgd)).first;
    }
    if (d.castOnly) {
      continue; // (a shadow model: its maps' group made for the casters' passes below, never drawn here)
    }
    const int v = std::clamp(d.cull, 0, 2) + 3 * d.decal;
    if (!pl[v]) {
      pl[v] = sGbufCache.get(dc, v);
      if (!pl[v]) {
        continue; // (its pipeline next frame)
      }
    }
    if (v != bound) {
      pass.SetPipeline(pl[v]);
      bound = v;
    }
    pass.SetBindGroup(1, gi->second, 0, nullptr);
    if (d.dynSize != 0) {
      pass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
    } else {
      pass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
    }
    pass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
    pass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
    if (d.decal == 2) {
      // (the detail decal's hard replaces, Q25b)
      const int v6 = std::clamp(d.cull, 0, 2) + 3 * 6;
      if (!pl[v6]) {
        pl[v6] = sGbufCache.get(dc, v6);
      }
      if (pl[v6]) {
        pass.SetPipeline(pl[v6]);
        bound = v6;
        pass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
      }
    }
    drawn++;
  }
  pass.End();
  boxDecals(ctx, cmd, *p, viewGroup); // (room_decal.inc: the decals by their boxes over the G-buffer)
  // the cascades (Q26b 3-4): per cascade the casters' depth, then moments, the blur across, the blur down into its
  // layer; a cascade not drawn this frame: its layer white (p 1)
  sCasDrawn = false;
  if (p->casSize > 0 && casTargets(ctx.device, *p)) {
    aurora::gfx::DrawContext cdc{};
    cdc.layout = castLayout();
    aurora::gfx::DrawContext fdc{};
    fdc.layout = casFullLayout();
    wgpu::RenderPipeline cp[3], fp[4];
    bool ready = true;
    for (int v = 0; v < 4; v++) {
      if (v < 3) {
        cp[v] = sCastCache.get(cdc, v);
        ready = ready && cp[v];
      }
      fp[v] = sCasFullCache.get(fdc, v);
      ready = ready && fp[v];
    }
    wgpu::BindGroupLayout momLayout, blurLayout;
    {
      std::lock_guard lock{sGpuMutex};
      momLayout = sMomLayout;
      blurLayout = sBlurLayout;
    }
    const auto full = [&](const wgpu::TextureView& dst, int v, const wgpu::BindGroup& g0, const wgpu::BindGroup& g1,
                          uint32_t side = 0) {
      const wgpu::RenderPassColorAttachment ca{
          .view = dst, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {1, 1, 1, 1}};
      const wgpu::RenderPassDescriptor fr{.label = "Remake cascade maps", .colorAttachmentCount = 1, .colorAttachments = &ca};
      const wgpu::RenderPassEncoder fpass = cmd.BeginRenderPass(&fr);
      if (v >= 0) {
        if (side > 0) {
          fpass.SetViewport(0, 0, float(side), float(side), 0, 1);
          fpass.SetScissorRect(0, 0, side, side);
        }
        fpass.SetPipeline(fp[v]);
        fpass.SetBindGroup(0, g0, 0, nullptr);
        if (g1) {
          fpass.SetBindGroup(1, g1, 0, nullptr);
        }
        fpass.Draw(3);
      }
      fpass.End();
    };
    for (int c = 0; c < 2; c++) {
      if (!ready || p->casView[c].size == 0 || p->casUc[c].size == 0) {
        full(sC.layerV[c], -1, {}, {});
        continue;
      }
      const wgpu::BindGroupEntry cve[2] = {
          {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->casView[c].offset, .size = sizeof(ViewU)},
          {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
      };
      const wgpu::BindGroupDescriptor cvd{.layout = viewLayout, .entryCount = 2, .entries = cve};
      const auto cvGroup = ctx.device.CreateBindGroup(&cvd);
      const wgpu::RenderPassDepthStencilAttachment cda{.view = sC.depthV[c],
                                                       .depthLoadOp = wgpu::LoadOp::Clear,
                                                       .depthStoreOp = wgpu::StoreOp::Store,
                                                       .depthClearValue = 1.0f};
      const wgpu::RenderPassDescriptor crp{.label = "Remake cascade casters", .depthStencilAttachment = &cda};
      const wgpu::RenderPassEncoder cpass = cmd.BeginRenderPass(&crp);
      cpass.SetBindGroup(0, cvGroup, 0, nullptr);
      int cb = -1;
      uint32_t cn = 0;
      for (const uint32_t i : order) {
        const Draw& d = p->draws[i];
        if (d.decal != 0 || (d.cast & (1u << c)) == 0) {
          continue;
        }
        auto mi = sMeshes.find(d.mesh);
        if (mi == sMeshes.end()) {
          continue;
        }
        const std::array<uint64_t, 5> key = mapsKey(d);
        auto gi = groups.find(key);
        if (gi == groups.end()) {
          continue; // (its maps never bound: not drawn in the G-buffer either)
        }
        int cull = std::clamp(d.cull, 0, 2);
        if (p->casFlip[c] && cull != 0) {
          cull = 3 - cull;
        }
        if (cull != cb) {
          cpass.SetPipeline(cp[cull]);
          cb = cull;
        }
        cpass.SetBindGroup(1, gi->second, 0, nullptr);
        if (d.dynSize != 0) {
          cpass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
        } else {
          cpass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
        }
        cpass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
        cpass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
        cn++;
      }
      cpass.End();
      const wgpu::BindGroupEntry me[2] = {
          {.binding = 0, .textureView = sC.depthV[c]},
          {.binding = 1, .buffer = ctx.uniformBuffer, .offset = p->casUc[c].offset, .size = sizeof(CasU)},
      };
      const wgpu::BindGroupDescriptor md{.layout = momLayout, .entryCount = 2, .entries = me};
      const auto momGroup = ctx.device.CreateBindGroup(&md);
      const wgpu::BindGroupEntry b0e{.binding = 0, .textureView = sC.blur0V};
      const wgpu::BindGroupDescriptor b0d{.layout = blurLayout, .entryCount = 1, .entries = &b0e};
      const auto b0Group = ctx.device.CreateBindGroup(&b0d);
      const wgpu::BindGroupEntry b1e{.binding = 0, .textureView = sC.blur1V};
      const wgpu::BindGroupDescriptor b1d{.layout = blurLayout, .entryCount = 1, .entries = &b1e};
      const auto b1Group = ctx.device.CreateBindGroup(&b1d);
      full(sC.blur0V, 0, momGroup, {});
      full(sC.blur1V, 1, momGroup, b0Group);
      if (p->casFinal[c] == p->casBlur) {
        full(sC.layerV[c], 2, momGroup, b1Group, uint32_t(p->casBlur));
      } else {
        full(sC.blur0V, 2, momGroup, b1Group);
        full(sC.layerV[c], 3, momGroup, b0Group, uint32_t(p->casFinal[c]));
      }
      static int toldCas = 0;
      if (toldCas < 4) {
        toldCas++;
        DLOG("cascade %d: %u casters drawn (depth %d, blur %d, map %d)", c, cn, p->casDepth[c], p->casBlur,
             p->casFinal[c]);
      }
    }
    sCasDrawn = true;
  }
  // ---- the lamp shadows (room_lamps.cpp): each slot's layers, its casters (the sun's casters its sphere meets:
  // Draw::cast bits 2, 3), each one's own cull turned when the lamp's view is mirrored against the camera's
  rlmp::shadows(ctx, cmd, p->lamps.get(), p->items,
                [&](const wgpu::RenderPassEncoder& lpass, int slot, bool flip, const std::function<bool(int)>& setCull) {
                  for (const uint32_t i : order) {
                    const Draw& d = p->draws[i];
                    if (d.decal != 0 || (d.cast & (4u << slot)) == 0) {
                      continue;
                    }
                    auto mi = sMeshes.find(d.mesh);
                    if (mi == sMeshes.end()) {
                      continue;
                    }
                    const std::array<uint64_t, 5> key = mapsKey(d);
                    auto gi = groups.find(key);
                    if (gi == groups.end()) {
                      continue;
                    }
                    int cull = std::clamp(d.cull, 0, 2);
                    if (flip && cull != 0) {
                      cull = 3 - cull;
                    }
                    if (!setCull(cull)) {
                      continue;
                    }
                    lpass.SetBindGroup(1, gi->second, 0, nullptr);
                    if (d.dynSize != 0) {
                      lpass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
                    } else {
                      lpass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
                    }
                    lpass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
                    lpass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
                  }
                });
  // ---- (the lamp shadows)
  sDrawn = drawn > 0;
  sLight = p->light;
  sDrawnPacket = p;
  static unsigned told = 0;
  if (told < 3 && drawn > 0) {
    told++;
    DLOG("G-buffer: %u of %zu surfaces drawn (%zu meshes, %zu maps held)", drawn, p->draws.size(), sMeshes.size(),
         sTexs.size());
  }
}

// ------------------------------------------------------------------------------- the shader-equals-spec gate ---
// (render worker) the tap's 16 pixels: every term the light pass wrote recomputed on the CPU from the same G-buffer
// texels and inputs (the texture fetches: the probes' four lobes, the cubes, the trace, the cascade's p) with
// remake_deferred_math.h's functions, compared to float precision. Logged per term: the pixels checked, the worst
// difference, PASS or FAIL
struct TapCheck {
  wgpu::Buffer buf, read;
  std::shared_ptr<LightU> lu;
  int stage = 0; // 0 idle, 1 copied (map next apply), 2 mapping, 3 mapped
  int done = 0;
  unsigned applies = 0;
  std::atomic<int> mapped{0};
  std::shared_ptr<rlmp::Frame> lamps; // (the lamps the tapped frame drew with: room_lamps.cpp)
};
TapCheck sTap, sFwdTap;
std::shared_ptr<rlmp::Frame> sTapLamps;    // (render worker) this apply's lamps
const rlmp::Frame* sCheckLamps = nullptr; // (the check being run: its frame's lamps)
// ---- the tracing-paper leaves: each group's layer lights as its picture was made (the game thread's), for the check
std::mutex sLeafCheckMutex;
std::map<int, rlf::Layer> sLeafCheck;
// ---- (the tracing-paper leaves)

void checkTap(const float* rec, const LightU& L) {
  using namespace rdm;
  struct Term {
    const char* name;
    double worst = 0;
    int n = 0, bad = 0;
  };
  Term terms[23] = {{"normal"}, {"chain(vr,x,w,Vsun)"}, {"Vibl,q,Vbs,qR"}, {"dA"}, {"sun"}, {"gi"}, {"ambient"},
                    {"diffuse ibl"}, {"emission"}, {"lit"}, {"aoT"}, {"spec L"}, {"spec ibl+ssr"}, {"sun lobe"},
                    {"final"}, {"D"}, {"cascade(d,p,dist,p)"}, {"ssao(R,A^2p)"}, {"AR bit"}, {"chara b"},
                    {"lamps"}, {"lamp shadows(y,z)"}, {"dark-flame albedo"}};
  auto cmp = [&](Term& t, const float* got, const float* want, int k) {
    for (int i = 0; i < k; i++) {
      const double d = std::fabs(double(got[i]) - double(want[i]));
      const double tol = 1e-5 + 2e-4 * std::fabs(double(want[i]));
      t.worst = std::max(t.worst, d);
      t.n++;
      if (d > tol && t.bad < 3) {
        DLOG("check: %s value %d: shader %.6g, spec %.6g", t.name, i, double(got[i]), double(want[i]));
      }
      t.bad += d > tol ? 1 : 0;
    }
  };
  auto v4 = [&](const float* r, int i) { return r + i * 4; };
  auto V = [&](const float* f) { return v3(f[0], f[1], f[2]); };
  int pixels = 0;
  for (int px = 0; px < 16; px++) {
    const float* r = rec + px * kTapVec4s * 4;
    if (v4(r, 31)[0] < 0.5f) {
      continue;
    }
    pixels++;
    const float* g0 = v4(r, 0);
    const float* g1 = v4(r, 1);
    const float* g2 = v4(r, 2);
    const float* g3 = v4(r, 3);
    V3 a = V(g0); // (the dark-flame program's recolour below)
    const int row = int(v4(r, 31)[1] + 0.5f);
    const float ex = v4(r, 31)[2];
    const float* r0 = L.rows[row][0];
    const float* r1 = L.rows[row][1];
    const float* r2 = L.rows[row][2];
    const float* r3 = L.rows[row][3];
    const V3 n = unpackNormal(T1{g1[0], g1[1], g1[2], g1[3]});
    const float nWant[4] = {n.x, n.y, n.z, dot(n, V(L.sun))};
    cmp(terms[0], v4(r, 5), nWant, 4);
    // ---- the lamps (room_lamps.cpp): their sum from the pixel's inputs, its two shadow results from the layers'
    // fetched moments (an input), the dark-flame program's albedo
    V3 lampsW = v3(0.0f);
    if (sCheckLamps != nullptr) {
      rlmp::CheckIn ci{};
      for (int k = 0; k < 3; k++) {
        ci.v[k] = v4(r, 4)[k];
        ci.a[k] = g0[k];
      }
      ci.n[0] = n.x, ci.n[1] = n.y, ci.n[2] = n.z;
      ci.f0 = g2[0], ci.rough = g2[1], ci.rt2z = g2[2], ci.row = row;
      ci.e0 = r0[0], ci.e4 = r0[1], ci.e24 = r0[3], ci.e28 = r3[3];
      float lw[3], sw[2], aw[3];
      if (rlmp::checkDeferred(*sCheckLamps, ci, v4(r, 39), lw, sw, aw)) {
        cmp(terms[20], v4(r, 39), lw, 3);
        cmp(terms[21], v4(r, 41), sw, 2);
      }
      cmp(terms[22], v4(r, 42), aw, 3);
      lampsW = v3(lw[0], lw[1], lw[2]);
      a = v3(aw[0], aw[1], aw[2]);
    }
    // ---- (the lamps)
    const float nl = nWant[3];
    const float pc = v4(r, 10)[3];
    // the cascade (Q26b 5, Q10): its depth, Chebyshev, the occluder's distance, the fades, from the receiver and the
    // fetched moments (the map's texels: an input)
    if (L.sun[3] > 0.5f && (L.casOn[0] > 0.5f || L.casOn[1] > 0.5f) && v4(r, 34)[0] < L.casSplit[1]) {
      const float* c0 = v4(r, 32);
      const float* c3 = v4(r, 35);
      const int ci = int(c0[3] + 0.5f);
      if (ci == 0 || ci == 1) {
        M4 cm, ci4;
        std::memcpy(cm.m, L.cas[ci], sizeof cm.m);
        std::memcpy(ci4.m, L.casInv[ci], sizeof ci4.m);
        const V3 pv = V(c3);
        float h[4];
        xform(cm, pv, h);
        const bool behind = h[3] <= 0.0f; // (off the map: the white border, p = 1)
        const float d = behind ? 0.0f : receiverDepth(h[2] / h[3], L.casMisc[ci]);
        float pch = behind ? 1.0f : chebyshev(d, c0[0], c0[1]);
        float dist = 0.0f;
        float pdd = pch;
        if (L.casOn[3] > 0.0f && pch < 1.0f) {
          const V3 o = xformDiv(ci4, v3(h[0] / h[3], h[1] / h[3], c0[0]));
          const V3 rp = v3(L.toRoomPos[0][0] * pv.x + L.toRoomPos[0][1] * pv.y + L.toRoomPos[0][2] * pv.z +
                               L.toRoomPos[0][3],
                           L.toRoomPos[1][0] * pv.x + L.toRoomPos[1][1] * pv.y + L.toRoomPos[1][2] * pv.z +
                               L.toRoomPos[1][3],
                           L.toRoomPos[2][0] * pv.x + L.toRoomPos[2][1] * pv.y + L.toRoomPos[2][2] * pv.z +
                               L.toRoomPos[2][3]);
          dist = len(o - rp);
          pdd = depthDiffFade(pch, dist, L.casOn[2], L.casOn[3]);
        }
        float bl = 0, fd = 0;
        const int pick = cascadePick(v4(r, 34)[0], L.casSplit[0], L.casSplit[1], L.casSplit[2], L.casMisc[2], bl, fd);
        const float pfin = pick == 1 ? pdd + fd * (1.0f - pdd) : pdd;
        const float want[4] = {d, pch, dist, pfin};
        const float got[4] = {c0[2], v4(r, 33)[0], v4(r, 33)[1], L.casMisc[2] > 0.0f ? pfin : pc};
        cmp(terms[16], got, want, 4);
      }
    }
    const float vr = vrt(pc, L.shadow[0]);
    const float x = std::min(vr, g3[3]);
    const float ssaoRead = v4(r, 36)[0];
    const unsigned st = unsigned(v4(r, 36)[1] + 0.5f);
    const float w = receiveWSt(st, ssaoRead, nl, pc, L.shadow[1]);
    if (v4(r, 38)[1] > 0.5f) {
      // the SSAO's radius and result from its depth, parity and sum (Q30-3)
      const float* sa = v4(r, 37);
      const float want[2] = {ssaoRadiusPx(sa[0], L.ssao[1], int(sa[1] + 0.5f), v4(r, 38)[2]), ssaoOf(sa[3], L.ssao[3])};
      const float got[2] = {sa[2], v4(r, 38)[0]};
      cmp(terms[17], got, want, 2);
    }
    // (a character's card: b from the shadowLight sample, Q30-2)
    float vbx = std::min(g3[1] + g3[0], 1.0f), vbsx = L.sl1[1] < 1.0f ? shadeVbake(g2[2], L.sl1[1]) : 1.0f;
    if (v4(r, 36)[2] >= 0.0f) {
      const float bb = shadeB(v4(r, 36)[2], L.sl0[0] > 0.5f ? std::fabs(L.sl0[1]) : 0.0f, L.sl0[1] < 0.0f, L.sl0[2],
                              L.sl0[3], L.sl1[0]);
      vbx = vbsx = shadeVbake(shadeZ(bb, L.sl1[1]), L.sl1[1]);
      cmp(terms[19], &v4(r, 36)[3], &vbx, 1);
    }
    const float vb = rowVbake(r0[1], vbx);
    const float vs = vSun(vb, x, L.shadow[2]);
    const float q = iblQ(L.ibl[0], L.ibl[1], nl);
    const float vi = vIbl(vb, x, q, L.shadow[2]);
    const float chain[4] = {vr, x, w, vs};
    cmp(terms[1], v4(r, 26), chain, 4);
    const float metal = r0[0];
    const V3 da = diffuseAlbedo(a, g2[0], metal);
    const float daW[4] = {da.x, da.y, da.z, metal};
    cmp(terms[3], v4(r, 29), daW, 4);
    const V3 sun = sunTerm(da, V(L.sunRgb), nl, r1[2], r0[3], 1.0f) * shadeF(L.shc, L.shl[0], L.shl[1], vs, true);
    cmp(terms[4], v4(r, 15), &sun.x, 3);
    V3 gi = v3(0.0f);
    if (L.giOrg[3] > 0.5f) {
      const Probe4 pr{V(v4(r, 6)), V(v4(r, 7)), V(v4(r, 8)), V(v4(r, 9))};
      gi = da * giSaturate(probeIrr(pr, V(v4(r, 10))), L.giMisc[0]) * (L.giN[3] * r1[3]);
    }
    cmp(terms[5], v4(r, 16), &gi.x, 3);
    const V3 amb = da * V(L.ambient);
    cmp(terms[6], v4(r, 17), &amb.x, 3);
    const V3 ibl = L.diffMul[3] > 0.5f ? da * V(v4(r, 11)) * V(L.diffMul) * shadeF(L.shc, L.shl[0], L.shl[1], vi, true)
                                       : v3(0.0f);
    cmp(terms[7], v4(r, 18), &ibl.x, 3);
    const V3 F0c = f0c(g2[0], a, metal);
    const V3 em = emissionTerm(unpackEmission(T1{g1[0], g1[1], g1[2], g1[3]}), da, F0c, metal);
    cmp(terms[8], v4(r, 19), &em.x, 3);
    Terms t{};
    t.sun = sun;
    t.gi = gi + amb;
    t.ibl = ibl;
    t.emission = em;
    t.add = V(r2);
    t.lamps = lampsW;
    const V3 lit = litSum(t, 1.0f, r0[3]);
    cmp(terms[9], v4(r, 20), &lit.x, 3);
    const V3 at = aoT(w, g3[2], a, L.shadow[3]);
    cmp(terms[10], v4(r, 21), &at.x, 3);
    // the specular
    const float rough = sat(g2[1]);
    const V3 vpos = V(v4(r, 4));
    const V3 ev = norm(vpos);
    const float nv = dot(n, ev * -1.0f);
    const V3 rr = nv <= 0.0f ? ev : ev - n * (2.0f * dot(n, ev));
    const float r2s = rough * rough;
    const V3 D = n + (rr - n) * ((1.0f - r2s) * (std::sqrt(1.0f - r2s) + r2s));
    cmp(terms[15], v4(r, 28), &D.x, 3);
    const V3 mul = metal > 0.5f ? V(L.metalMul) : V(L.specMul);
    V3 ls = V(v4(r, 12)) * mul * r3[0] * mix(v3(1.0f), a, r3[2]);
    const float vbs = rowVbake(r0[1], vbsx);
    const float qr = iblQ(L.ibl[0], L.ibl[1], dot(D, V(L.sun)));
    ls = ls * shadeF(L.shc, L.shl[0], L.shl[1], std::min(vbs, 1.0f + qr * (x - 1.0f)), false);
    ls = specDesat(ls, r3[1]) * ex;
    const float chain2[4] = {vi, q, vbs, qr};
    cmp(terms[2], v4(r, 27), chain2, 4);
    cmp(terms[11], v4(r, 22), &ls.x, 3);
    float A = 0, B = 0;
    dfgKaris(std::max(nv, 1e-4f), rough, A, B);
    const float f9 = f90(F0c, metal);
    const V3 E = specE(f9, F0c, A, B);
    const V3 M = specM(F0c, std::max(B, 1e-3f));
    V3 spec = E * M * ls;
    float wssr = 0.0f;
    const bool ar = t1aAr(g1[3]);
    const float arW[2] = {ar ? 1.0f : 0.0f, ar ? 1.0f : 0.0f};
    const float arG[2] = {v4(r, 31)[3], (st & kStAr) != 0 ? 1.0f : 0.0f};
    cmp(terms[18], arG, arW, 2);
    if (L.ssrA[0] > 0.5f && L.mode[2] > 0.0f && !ar) {
      const V3 tr = V(v4(r, 13));
      wssr = sat(v4(r, 13)[3]) * v4(r, 14)[0];
      const float dr = std::max(L.up[3], 0.0f);
      spec = E * M * ls * (1.0f - wssr) + (E * M * tr * (1.0f - dr) + tr * (dr * f9)) * wssr;
      if (L.up[3] <= 0.0f) {
        spec = E * M * (ls * (1.0f - wssr) + specDesat(tr, r3[1]) * wssr); // (directColorRatio <= 0)
      }
    }
    cmp(terms[12], v4(r, 23), &spec.x, 3);
    const Lobe lb = sunLobeParts(n, ev * -1.0f, V(L.sun), g2[0], rough, r3[3]);
    const V3 lobe = sunLobe(lb, nl, V(L.sunRgb), vbs, vr, mix(v3(1.0f), a, r3[2]) * r3[0], wssr) * (ar ? 0.0f : ex);
    cmp(terms[13], v4(r, 24), &lobe.x, 3);
    const V3 fin = outColour(a, at, r1[1], lit, r1[0]) * ex + (spec + lobe) * at;
    cmp(terms[14], v4(r, 25), &fin.x, 3);
  }
  int bad = 0;
  for (const Term& t : terms) {
    bad += t.bad;
    DLOG("check: %-20s %3d values, worst %.3g, %s", t.name, t.n, t.worst, t.bad == 0 ? "PASS" : "FAIL");
  }
  DLOG("check: %d pixels, %s", pixels, bad == 0 && pixels > 0 ? "PASS (the shader is the spec's math)" : "FAIL");
}

// (render worker, each apply) the tap's buffer for the pass; its copy, map and check a few frames in
// the forward draws' tap (Q29): each grid pixel's last fragment, its inputs (the texels, the normal, the cascade's
// p, the fetches) and its output; the colour recomputed with remake_deferred_math.h's forward functions
void checkFwdTap(const float* rec, const LightU& L) {
  using namespace rdm;
  double worst[4] = {0, 0, 0, 0};
  int n[4] = {0, 0, 0, 0}, bad[4] = {0, 0, 0, 0};
  auto cmp = [&](int t, const float* got, const float* want, int k) {
    for (int i = 0; i < k; i++) {
      const double d = std::fabs(double(got[i]) - double(want[i]));
      const double tol = 1e-5 + 2e-4 * std::fabs(double(want[i]));
      worst[t] = std::max(worst[t], d);
      n[t]++;
      bad[t] += d > tol ? 1 : 0;
    }
  };
  auto V = [&](const float* f) { return v3(f[0], f[1], f[2]); };
  int pixels = 0, lit = 0;
  double nmWorst = 0;
  int nmN = 0, nmBad = 0;
  // (the tracing-paper leaves: the shader's room position against toRoomPos x v, its picture's light against
  // remake_leaf_math.h out() there, within the picture's 64 x 64 bilinear and 8-bit sRGB steps)
  double lfWorst[2] = {0, 0};
  int lfN[2] = {0, 0}, lfBad[2] = {0, 0}, leaves = 0;
  for (int px = 0; px < 16; px++) {
    const float* r = rec + px * kFwdTapVec4s * 4;
    auto v4 = [&](int i) { return r + i * 4; };
    if (v4(0)[0] < 0.5f || v4(0)[0] != v4(11)[0]) {
      continue; // (none, or two fragments' writes mixed)
    }
    pixels++;
    const int row = int(v4(0)[1] + 0.5f);
    const unsigned opts = unsigned(v4(0)[2] + 0.5f);
    const bool mul = v4(0)[3] > 0.5f;
    const float* tex = v4(1);
    const float* d = v4(2);
    const float* m = v4(3);
    const V3 nrm = V(v4(4));
    const float p = v4(5)[3];
    const float ex = v4(6)[3];
    const float emx = v4(7)[3];
    const unsigned flags = unsigned(v4(11)[1] + 0.5f);
    if (v4(14)[3] > 0.5f) {
      // ---- the normal map (remake_nmap_math.h perturb): the shader's n from its N, T, w and texel
      const rnmm::V3 bent = rnmm::perturb(rnmm::v3(v4(13)[0], v4(13)[1], v4(13)[2]),
                                          rnmm::v3(v4(14)[0], v4(14)[1], v4(14)[2]), v4(13)[3], v4(15)[0], v4(15)[1]);
      const float want[3] = {bent.x, bent.y, bent.z};
      for (int i = 0; i < 3; i++) {
        const double dd = std::fabs(double(v4(4)[i]) - double(want[i]));
        nmWorst = std::max(nmWorst, dd);
        nmN++;
        nmBad += dd > 1e-5 + 2e-4 * std::fabs(double(want[i])) ? 1 : 0;
      }
    }
    const float* r0 = L.rows[row][0];
    const float* r1 = L.rows[row][1];
    const float* r3 = L.rows[row][3];
    const V3 a = V(tex);
    const float al = tex[3] * sat(v4(11)[2]);
    cmp(2, &v4(10)[3], &al, 1);
    V3 col;
    // the probe shadow (option 32): V_probe from the tap; with the bake map V = min(g, V_probe)
    const bool probe = (opts & 32u) != 0u;
    const float gbk = (flags & kFM0) != 0u && (flags & kFShadow) != 0u ? m[1] : 1.0f;
    const bool bakeP = probe && (flags & kFM0) != 0u && (flags & kFShadow) != 0u;
    const float rp = probe ? v4(15)[2] : 1.0f;
    const float vprobe = bakeP ? std::min(gbk, rp) : rp;
    if ((opts & 256u) != 0u) {
      // ---- a tracing-paper leaf (remake_leaf_math.h)
      leaves++;
      const float* vp = v4(5);
      float rq[3];
      for (int k = 0; k < 3; k++) {
        rq[k] = L.toRoomPos[k][0] * vp[0] + L.toRoomPos[k][1] * vp[1] + L.toRoomPos[k][2] * vp[2] + L.toRoomPos[k][3];
        const double dd = std::fabs(double(v4(3)[k]) - double(rq[k]));
        lfWorst[0] = std::max(lfWorst[0], dd);
        lfN[0]++;
        lfBad[0] += dd > 1e-3 + 1e-4 * std::fabs(double(rq[k])) ? 1 : 0;
      }
      rlf::Layer lay;
      bool have = false;
      {
        std::lock_guard lock{sLeafCheckMutex};
        const auto lt = sLeafCheck.find(int(std::lround(v4(2)[3])));
        if (lt != sLeafCheck.end()) {
          lay = lt->second;
          have = true;
        }
      }
      if (have) {
        const V3 want = rlf::out(lay, rq[1], rq[2], v4(3)[3]); // (w: the layer pass's thickness g there)
        const float w3[3] = {want.x, want.y, want.z};
        for (int k = 0; k < 3; k++) {
          const double dd = std::fabs(double(v4(2)[k]) - double(w3[k]));
          lfWorst[1] = std::max(lfWorst[1], dd);
          lfN[1]++;
          lfBad[1] += dd > 0.008 + 0.03 * std::fabs(double(w3[k])) ? 1 : 0;
        }
      }
      col = V(v4(2));
      // ---- (a tracing-paper leaf)
    } else if ((opts & 1u) == 0u) {
      col = probe ? mix(a * r1[1], a * shadeF(L.shc, L.shl[0], L.shl[1], vprobe, true) + a * emx, r1[0])
                  : fwdUnlit(a, r1[1], emx, r1[0]);
    } else {
      lit++;
      const float nl = dot(nrm, V(L.sun));
      cmp(0, &v4(4)[3], &nl, 1);
      const float metal = r0[0], f0 = d[0], rough = sat(1.0f - d[1]);
      const V3 da = diffuseAlbedo(a, f0, metal);
      const float gb = (flags & kFM0) != 0u && (flags & kFShadow) != 0u ? m[1] : 1.0f;
      const float vsun = probe ? vprobe : fwdVsun(gb, p, (opts & 2u) != 0u, L.shadow[2]);
      const float gi_ = bakeP ? vsun : gb; // (the V_ibl / V_spec bake reading)
      const bool noVi = probe && !bakeP;   // (the probe shadow without the bake map: the IBLs unshadowed)
      const V3 sun = fwdSun(V(L.sunRgb), nl, a, r0[3], 1.0f);
      const V3 vpos = V(v4(5));
      const V3 ev = norm(vpos);
      const V3 vv = ev * -1.0f;
      const float lobe = fwdLobeTerm(nrm, vv, V(L.sun), f0, rough, r3[3], tex[3]);
      cmp(0, &v4(9)[3], &lobe, 1);
      V3 gi = v3(0.0f);
      if (L.giOrg[3] > 0.5f) {
        gi = da * giSaturate(V(v4(6)), L.giMisc[0]) * (L.giN[3] * r1[3]);
      }
      const V3 amb = da * V(L.ambient);
      const float qi = iblQ(L.ibl[0], std::max(L.ibl[1], 1e-4f), nl);
      const V3 ibl = L.diffMul[3] > 0.5f ? da * V(v4(7)) * V(L.diffMul) * (noVi ? v3(1.0f) : shadeF(L.shc, L.shl[0], L.shl[1], fwdVibl(gi_, vsun, qi, L.shadow[2]), true))
                                         : v3(0.0f);
      const V3 F0c = f0c(f0, a, metal);
      const V3 emis = mix(da, F0c, metal) * emx;
      // (the lamps with apply_dynamic_light, option 16: room_lamps.cpp)
      V3 lampsF = v3(0.0f);
      if ((opts & 16u) != 0u && sCheckLamps != nullptr) {
        rlmp::CheckIn ci{};
        for (int k = 0; k < 3; k++) {
          ci.v[k] = v4(5)[k];
          ci.n[k] = v4(4)[k];
          ci.a[k] = tex[k];
        }
        ci.f0 = f0, ci.rough = rough, ci.e24 = r0[3], ci.e28 = r3[3];
        float lw[3];
        if (rlmp::checkForward(*sCheckLamps, ci, lw)) {
          cmp(3, v4(12), lw, 3);
          lampsF = v3(lw[0], lw[1], lw[2]);
        }
      }
      const V3 litc = (sun + V(L.sunRgb) * lobe) * shadeF(L.shc, L.shl[0], L.shl[1], vsun, true) + emis + (gi + amb + ibl) * r0[3] + lampsF;
      const float occ = (flags & kFM0) != 0u && (flags & kFOcc) != 0u ? m[0] : 1.0f;
      const V3 at = aoT(1.0f, occ, a, L.shadow[3]);
      col = mix(a * at * r1[1], at * litc, r1[0]);
      const float nv = dot(nrm, vv);
      V3 spec = v3(0.0f);
      if ((opts & 4u) != 0u) {
        V3 ls = V(v4(8)) * r3[0] * mix(v3(1.0f), a, r3[2]);
        const V3 rr = nv <= 0.0f ? ev : ev - nrm * (2.0f * dot(nrm, ev));
        const float r2s = rough * rough;
        const V3 D = nrm + (rr - nrm) * ((1.0f - r2s) * (std::sqrt(1.0f - r2s) + r2s));
        const float qr = iblQ(L.ibl[0], std::max(L.ibl[1], 1e-4f), dot(D, V(L.sun)));
        ls = ls * (noVi ? v3(1.0f) : shadeF(L.shc, L.shl[0], L.shl[1], fwdVspec(gi_, vsun, qr), false));
        ls = specDesat(ls, r3[1]) * ex;
        float A = 0, B = 0;
        dfgKaris(std::max(nv, 1e-4f), rough, A, B);
        const float f9 = f90(F0c, metal);
        const V3 E = specE(f9, F0c, A, B);
        const V3 M = specM(F0c, std::max(B, 1e-3f));
        spec = E * M * ls;
        if ((opts & 8u) != 0u && L.layer[0] > 0.5f && L.ssrA[0] > 0.5f && L.mode[2] > 0.0f) {
          const V3 tr = V(v4(9));
          const float wssr = v4(8)[3];
          const float dr = std::max(L.up[3], 0.0f);
          spec = E * M * ls * (1.0f - wssr) + (E * M * tr * (1.0f - dr) + tr * (dr * f9)) * wssr;
        }
      }
      col = col + spec * at * (1.0f / std::max(ex, 1e-6f));
    }
    const V3 out = mul ? col : col * ex;
    cmp(1, v4(10), &out.x, 3);
  }
  const char* names[4] = {"fwd N.L, lobe", "fwd colour", "fwd alpha", "fwd lamps"};
  int b = 0;
  for (int t = 0; t < 4; t++) {
    b += bad[t];
    DLOG("check: %-20s %3d values, worst %.3g, %s", names[t], n[t], worst[t], bad[t] == 0 ? "PASS" : "FAIL");
  }
  b += nmBad;
  DLOG("check: %-20s %3d values, worst %.3g, %s", "fwd normal map", nmN, nmWorst, nmBad == 0 ? "PASS" : "FAIL");
  const char* lfNames[2] = {"fwd leaf room pos", "fwd leaf light"};
  for (int t = 0; t < 2; t++) {
    b += lfBad[t];
    DLOG("check: %-20s %3d values, worst %.3g, %s (%d leaf pixels)", lfNames[t], lfN[t], lfWorst[t],
         lfBad[t] == 0 ? "PASS" : "FAIL", leaves);
  }
  DLOG("check: forward %d pixels (%d lit), %s", pixels, lit,
       b == 0 && pixels > 0 ? "PASS (the shader is the spec's math)" : pixels == 0 ? "none drawn" : "FAIL");
}

wgpu::Buffer tapBufferOf(const aurora::gfx::EncoderTaskContext& ctx, TapCheck& t, uint64_t bytes) {
  if (!t.buf) {
    const wgpu::BufferDescriptor bd{.label = "Remake deferred check",
                                    .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopySrc |
                                             wgpu::BufferUsage::CopyDst,
                                    .size = bytes};
    t.buf = ctx.device.CreateBuffer(&bd);
    const wgpu::BufferDescriptor rd{.label = "Remake deferred check read",
                                    .usage = wgpu::BufferUsage::MapRead | wgpu::BufferUsage::CopyDst,
                                    .size = bytes};
    t.read = ctx.device.CreateBuffer(&rd);
  }
  return t.buf;
}
wgpu::Buffer tapBuffer(const aurora::gfx::EncoderTaskContext& ctx) { return tapBufferOf(ctx, sTap, kTapBytes); }
void tapBeforeOf(const wgpu::CommandEncoder& cmd, TapCheck& t, uint64_t bytes) {
  if (checkOn() && t.stage == 0 && t.done < 3) {
    cmd.ClearBuffer(t.buf, 0, bytes);
  }
}
void tapBefore(const wgpu::CommandEncoder& cmd) { tapBeforeOf(cmd, sTap, kTapBytes); }
void tapAfterOf(const wgpu::CommandEncoder& cmd, const std::shared_ptr<LightU>& lu, TapCheck& t, uint64_t bytes,
                void (*check)(const float*, const LightU&)) {
  if (!checkOn()) {
    return;
  }
  t.applies++;
  if (t.stage == 3 && t.mapped.load() == 1) {
    const float* rec = static_cast<const float*>(t.read.GetConstMappedRange(0, bytes));
    if (rec != nullptr && t.lu) {
      sCheckLamps = t.lamps.get();
      check(rec, *t.lu);
      sCheckLamps = nullptr;
    }
    t.read.Unmap();
    t.stage = 0;
    t.done++;
    return;
  }
  if (t.stage == 1) {
    t.stage = 3;
    t.mapped = 0;
    TapCheck* tp = &t;
    t.read.MapAsync(wgpu::MapMode::Read, 0, bytes, wgpu::CallbackMode::AllowSpontaneous,
                    [tp](wgpu::MapAsyncStatus status, wgpu::StringView) {
                      tp->mapped = status == wgpu::MapAsyncStatus::Success ? 1 : 2;
                    });
    return;
  }
  if (t.stage == 3 && t.mapped.load() == 2) {
    t.stage = 0;
    return;
  }
  // (a few seconds in, then every two seconds: three checks)
  if (t.stage == 0 && t.done < 3 && t.applies >= 120 + 120 * unsigned(t.done) && lu) {
    cmd.CopyBufferToBuffer(t.buf, 0, t.read, 0, bytes);
    t.lu = lu;
    t.lamps = sTapLamps;
    t.stage = 1;
  }
}
void tapAfter(const wgpu::CommandEncoder& cmd, const std::shared_ptr<LightU>& lu) {
  tapAfterOf(cmd, lu, sTap, kTapBytes, checkTap);
}

// (render worker, in the apply) the light decals of the packet the G-buffer drew, added into the HDR frame (Q26a)
void lightDecals(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth, const std::shared_ptr<Packet>& p) {
  if (!p || p->view.size == 0 || p->items.size == 0) {
    return;
  }
  boxLightDecals(ctx, cmd, hdr, sceneDepth, p); // (room_decal.inc: the light decals by their boxes)
  bool any = false;
  for (const Draw& d : p->draws) {
    any = any || (d.decal == 8 && !d.box);
  }
  if (!any) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = decalLayout();
  wgpu::RenderPipeline pl[3];
  wgpu::BindGroupLayout viewLayout, texLayout, decalLay;
  wgpu::TextureView dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    decalLay = sDecalLayout;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!viewLayout || !texLayout || !decalLay) {
    return;
  }
  const wgpu::BindGroupEntry ve[2] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
  const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
  const wgpu::BindGroupEntry fe[7] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->light.offset, .size = sizeof(LightU)},
      {.binding = 1, .textureView = sT.v[0]},
      {.binding = 2, .textureView = sT.v[2]},
      {.binding = 3, .textureView = sT.v[3]},
      {.binding = 4, .textureView = sT.xwV},
      {.binding = 5, .textureView = sT.depthV},
      {.binding = 6, .textureView = sceneDepth},
  };
  const wgpu::BindGroupDescriptor fgd{.layout = decalLay, .entryCount = 7, .entries = fe};
  const auto frameGroup = ctx.device.CreateBindGroup(&fgd);
  const wgpu::RenderPassColorAttachment att{
      .view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor rp{.label = "Remake light decals", .colorAttachmentCount = 1, .colorAttachments = &att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                   std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, viewGroup, 0, nullptr);
  pass.SetBindGroup(2, frameGroup, 0, nullptr);
  int bound = -1;
  for (size_t i = 0; i < p->draws.size(); i++) {
    const Draw& d = p->draws[i];
    if (d.decal != 8 || d.box) {
      continue;
    }
    auto mi = sMeshes.find(d.mesh);
    auto ai = sTexs.find(d.a0);
    if (mi == sMeshes.end() || ai == sTexs.end() || !ai->second.view) {
      texMissDraw();
      continue;
    }
    const int v = std::clamp(d.cull, 0, 2);
    if (!pl[v]) {
      pl[v] = sDecalCache.get(dc, v);
      if (!pl[v]) {
        continue;
      }
    }
    if (v != bound) {
      pass.SetPipeline(pl[v]);
      bound = v;
    }
    wgpu::BindGroupEntry te[10];
    mapsEntries(ctx.device, d, dummy, white, te);
    const wgpu::BindGroupDescriptor tgd{.layout = texLayout, .entryCount = 10, .entries = te};
    pass.SetBindGroup(1, ctx.device.CreateBindGroup(&tgd), 0, nullptr);
    if (d.dynSize != 0) {
      pass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
    } else {
      pass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
    }
    pass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
    pass.DrawIndexed(mi->second.ni, 1, 0, 0, uint32_t(i));
  }
  pass.End();
}

// (render worker, in the apply, after the light decals) the forward translucents of the packet the G-buffer drew
// (Q29), in their order: the scene's depth copied, then each one's draw (addmul: its multiply, then its add).
// `frame`: the apply's group entries (its lights)
void forwardPass(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                 const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth, const std::shared_ptr<Packet>& p,
                 const wgpu::BindGroupEntry* frame, size_t frameCount) {
  if (!p || p->fwd.empty() || p->view.size == 0 || p->items.size == 0 || !sT.fdepthV) {
    return;
  }
  aurora::gfx::DrawContext ddc{};
  ddc.layout = fwdDepthLayoutRt();
  const auto depthPipe = sFwdDepthCache.get(ddc);
  aurora::gfx::DrawContext dc{};
  dc.layout = fwdLayout();
  wgpu::BindGroupLayout viewLayout, texLayout, fwdLay, depthLay;
  wgpu::TextureView dummy, white;
  {
    std::lock_guard lock{sGpuMutex};
    viewLayout = sViewLayout;
    texLayout = sTexLayout;
    fwdLay = sFwdLayout;
    depthLay = sFwdDepthLayout;
    dummy = sDummyD0;
    white = sWhite;
  }
  if (!depthPipe || !viewLayout || !texLayout || !fwdLay || !depthLay) {
    return;
  }
  {
    const wgpu::BindGroupEntry de{.binding = 7, .textureView = sceneDepth};
    const wgpu::BindGroupDescriptor dgd{.layout = depthLay, .entryCount = 1, .entries = &de};
    const auto dgroup = ctx.device.CreateBindGroup(&dgd);
    const wgpu::RenderPassDepthStencilAttachment da{.view = sT.fdepthV,
                                                    .depthLoadOp = wgpu::LoadOp::Clear,
                                                    .depthStoreOp = wgpu::StoreOp::Store,
                                                    .depthClearValue = 0.0f};
    const wgpu::RenderPassDescriptor rp{
        .label = "Remake forward depth", .colorAttachmentCount = 0, .depthStencilAttachment = &da};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(depthPipe);
    pass.SetBindGroup(0, dgroup, 0, nullptr);
    pass.Draw(3);
    pass.End();
  }
  wgpu::BindGroupEntry fe[18];
  size_t n = 0;
  for (size_t i = 0; i < frameCount && n < 16; i++) {
    if (frame[i].binding <= 1 || (frame[i].binding >= 8 && frame[i].binding <= 18) || frame[i].binding == 25 ||
        frame[i].binding == rlmp::kBindLamps) {
      fe[n++] = frame[i];
    }
  }
  fe[n++] = {.binding = 20, .buffer = tapBufferOf(ctx, sFwdTap, kFwdTapBytes), .offset = 0, .size = kFwdTapBytes};
  // ---- the leaves' layer pass (remake_leaf_math.h): when the packet has leaves, their cards front to back (the
  // reverse of their back-to-front draw order) into the layer buffer first; the forward draws read it (binding 28;
  // white, g 1, when there are none and in the layer pass itself)
  static const bool layerOff = [] {
    const char* e = std::getenv("TTYD_REMAKE_LEAFLAYER"); // ($TTYD_REMAKE_LEAFLAYER=0: no layer pass, g 1)
    return e != nullptr && e[0] == '0';
  }();
  bool anyLeaf = false;
  for (const uint32_t i : p->fwd) {
    anyLeaf = anyLeaf || p->draws[i].leaf;
  }
  const bool layered = anyLeaf && !layerOff && sT.leafV;
  fe[n] = {.binding = 28, .textureView = white};
  const wgpu::BindGroupDescriptor lgd{.layout = fwdLay, .entryCount = n + 1, .entries = fe};
  const auto layerGroup = ctx.device.CreateBindGroup(&lgd);
  fe[n++] = {.binding = 28, .textureView = layered ? sT.leafV : white};
  const wgpu::BindGroupDescriptor fgd{.layout = fwdLay, .entryCount = n, .entries = fe};
  const auto frameGroup = ctx.device.CreateBindGroup(&fgd);
  // ---- (the leaves' layer pass: its bindings)
  const wgpu::BindGroupEntry ve[2] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = p->view.offset, .size = sizeof(ViewU)},
      {.binding = 1, .buffer = ctx.storageBuffer, .offset = p->items.offset, .size = p->items.size},
  };
  const wgpu::BindGroupDescriptor vgd{.layout = viewLayout, .entryCount = 2, .entries = ve};
  const auto viewGroup = ctx.device.CreateBindGroup(&vgd);
  // ---- the leaves' layer pass
  if (layered) {
    aurora::gfx::DrawContext lc{};
    lc.layout = leafLayerLayout();
    const wgpu::RenderPassColorAttachment la{.view = sT.leafV,
                                             .loadOp = wgpu::LoadOp::Clear,
                                             .storeOp = wgpu::StoreOp::Store,
                                             .clearValue = {0, 1, 0, 1}};
    const wgpu::RenderPassDepthStencilAttachment lda{
        .view = sT.fdepthV, .depthLoadOp = wgpu::LoadOp::Load, .depthStoreOp = wgpu::StoreOp::Store};
    const wgpu::RenderPassDescriptor lrp{
        .label = "Remake leaf layers", .colorAttachmentCount = 1, .colorAttachments = &la, .depthStencilAttachment = &lda};
    const wgpu::RenderPassEncoder lpass = cmd.BeginRenderPass(&lrp);
    lpass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                      std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
    lpass.SetBindGroup(0, layerGroup, 0, nullptr);
    lpass.SetBindGroup(1, viewGroup, 0, nullptr);
    wgpu::RenderPipeline lpl[3];
    int lbound = -1;
    for (auto r = p->fwd.rbegin(); r != p->fwd.rend(); ++r) {
      const uint32_t i = *r;
      const Draw& d = p->draws[i];
      if (!d.leaf) {
        continue;
      }
      auto mi = sMeshes.find(d.mesh);
      auto ai = sTexs.find(d.a0);
      if (mi == sMeshes.end() || ai == sTexs.end() || !ai->second.view) {
        texMissDraw();
        continue;
      }
      const int v = std::clamp(d.cull, 0, 2);
      if (!lpl[v]) {
        lpl[v] = sLeafLayerCache.get(lc, v);
        if (!lpl[v]) {
          continue;
        }
      }
      if (v != lbound) {
        lpass.SetPipeline(lpl[v]);
        lbound = v;
      }
      wgpu::BindGroupEntry te[10];
      mapsEntries(ctx.device, d, dummy, white, te);
      const wgpu::BindGroupDescriptor tgd{.layout = texLayout, .entryCount = 10, .entries = te};
      lpass.SetBindGroup(2, ctx.device.CreateBindGroup(&tgd), 0, nullptr);
      if (d.dynSize != 0) {
        lpass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
      } else {
        lpass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
      }
      lpass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
      lpass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
    }
    lpass.End();
  }
  // ---- (the leaves' layer pass)
  tapBeforeOf(cmd, sFwdTap, kFwdTapBytes);
  const wgpu::RenderPassColorAttachment att[2] = {
      {.view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}},
      {.view = sT.xwV, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}}};
  const wgpu::RenderPassDepthStencilAttachment da{
      .view = sT.fdepthV, .depthLoadOp = wgpu::LoadOp::Load, .depthStoreOp = wgpu::StoreOp::Store};
  const wgpu::RenderPassDescriptor rp{
      .label = "Remake forward", .colorAttachmentCount = 2, .colorAttachments = att, .depthStencilAttachment = &da};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetViewport(p->viewport[0], p->viewport[1], std::max(p->viewport[2], 1.0f), std::max(p->viewport[3], 1.0f),
                   std::clamp(p->depthRange[0], 0.0f, 1.0f), std::clamp(p->depthRange[1], 0.0f, 1.0f));
  pass.SetBindGroup(0, frameGroup, 0, nullptr);
  pass.SetBindGroup(1, viewGroup, 0, nullptr);
  wgpu::RenderPipeline pl[18];
  int bound = -1;
  for (const uint32_t i : p->fwd) {
    const Draw& d = p->draws[i];
    auto mi = sMeshes.find(d.mesh);
    auto ai = sTexs.find(d.a0);
    if (mi == sMeshes.end() || ai == sTexs.end() || !ai->second.view) {
      texMissDraw();
      continue;
    }
    wgpu::BindGroupEntry te[10];
    mapsEntries(ctx.device, d, dummy, white, te);
    const wgpu::BindGroupDescriptor tgd{.layout = texLayout, .entryCount = 10, .entries = te};
    pass.SetBindGroup(2, ctx.device.CreateBindGroup(&tgd), 0, nullptr);
    if (d.dynSize != 0) {
      pass.SetVertexBuffer(0, sDyn, d.dynOff, d.dynSize);
    } else {
      pass.SetVertexBuffer(0, mi->second.vb, 0, mi->second.vb.GetSize());
    }
    pass.SetIndexBuffer(mi->second.ib, wgpu::IndexFormat::Uint32, 0, mi->second.ib.GetSize());
    // (the draws: over, added or multiplied; addmul its multiply (no write) then its add)
    int modes[2] = {d.fwdClass == rdm::kFwdOver ? 0 : d.fwdClass == rdm::kFwdMul ? 2 : d.fwdClass == rdm::kFwdAdd ? 1 : 2,
                    d.fwdClass == rdm::kFwdAddMul ? 1 : -1};
    for (int k = 0; k < 2 && modes[k] >= 0; k++) {
      const bool last = k == 1 || modes[1] < 0;
      const int v = std::clamp(d.cull, 0, 2) + 3 * modes[k] + (d.fwdDepth && last ? 9 : 0);
      if (!pl[v]) {
        pl[v] = sFwdCache.get(dc, v);
        if (!pl[v]) {
          continue;
        }
      }
      if (v != bound) {
        pass.SetPipeline(pl[v]);
        bound = v;
      }
      pass.DrawIndexed(mi->second.ni, 1, 0, 0, i);
    }
  }
  pass.End();
  tapAfterOf(cmd, p->lu, sFwdTap, kFwdTapBytes, checkFwdTap);
}

// ---- the coating (room_coating.cpp): its check's tap (the light pass's values it reads, from the packet's LightU)
TapCheck sCoatTap;
void checkCoatTap(const float* rec, const LightU& L) {
  rcoat::CheckLu c;
  for (int k = 0; k < 3; k++) {
    c.sun[k] = L.sun[k];
    c.sunRgb[k] = L.sunRgb[k];
    c.metalMul[k] = L.metalMul[k];
  }
  c.rotH = L.rot2[0];
  c.rotV = L.rot2[1];
  c.exposure = L.rot[2];
  std::memcpy(c.toRoom, L.toRoom, sizeof c.toRoom);
  for (int i = 0; i < 64; i++) {
    std::memcpy(c.row3[i], L.rows[i][3], sizeof c.row3[i]);
  }
  rcoat::checkTap(rec, c);
}
// (render worker, in the apply, after the light decals, before the forward translucents) the packet's coated surfaces,
// nearest first, with their meshes and maps as the G-buffer drew them
void coatPass(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const wgpu::TextureView& hdr,
              const wgpu::TextureView& sceneDepth, const wgpu::TextureView& metal, const std::shared_ptr<Packet>& p) {
  if (!p || p->coat.order.empty() || p->coat.buf.size == 0 || p->view.size == 0 || p->items.size == 0 ||
      p->light.size == 0 || !sT.depthV) {
    return;
  }
  wgpu::TextureView dummy, white;
  wgpu::Sampler lin;
  {
    std::lock_guard lock{sGpuMutex};
    dummy = sDummyD0;
    white = sWhite;
    lin = sLinClamp;
  }
  std::vector<rcoat::DrawIn> draws;
  draws.reserve(p->coat.order.size());
  for (const uint32_t r : p->coat.order) {
    const uint32_t i = p->coat.draws[r];
    if (i >= p->draws.size()) {
      continue;
    }
    const Draw& d = p->draws[i];
    auto mi = sMeshes.find(d.mesh);
    auto ai = sTexs.find(d.a0);
    if (mi == sMeshes.end() || ai == sTexs.end() || !ai->second.view) {
      texMissDraw();
      continue;
    }
    auto view = [&](uint32_t id, const wgpu::TextureView& none) {
      auto t = id != 0 ? sTexs.find(id) : sTexs.end();
      return t != sTexs.end() && t->second.view ? t->second.view : none;
    };
    rcoat::DrawIn di;
    if (d.dynSize != 0) {
      di.vb = sDyn;
      di.vbOff = d.dynOff;
      di.vbSize = d.dynSize;
    } else {
      di.vb = mi->second.vb;
      di.vbSize = mi->second.vb.GetSize();
    }
    di.ib = mi->second.ib;
    di.ibSize = mi->second.ib.GetSize();
    di.ni = mi->second.ni;
    di.inst = i;
    di.cull = d.cull;
    di.a0 = ai->second.view;
    di.d0 = view(d.d0, dummy);
    di.tm = view(d.tm, white);
    di.s0 = samplerFor(ctx.device, d.wrap[0][0], d.wrap[0][1]);
    di.s1 = samplerFor(ctx.device, d.wrap[1][0], d.wrap[1][1]);
    di.s2 = samplerFor(ctx.device, d.wrap[0][0], d.wrap[0][1]); // (the tangent map on the albedo's UVs)
    draws.push_back(di);
  }
  rcoat::FrameIn f;
  f.tap = tapBufferOf(ctx, sCoatTap, rcoat::kTapBytes);
  tapBeforeOf(cmd, sCoatTap, rcoat::kTapBytes);
  f.hdr = hdr;
  f.gdepth = sT.depthV;
  f.sdepth = sceneDepth;
  f.mcube = metal;
  f.lin = lin;
  f.light = p->light;
  f.view = p->view;
  f.items = p->items;
  std::copy(p->viewport, p->viewport + 4, f.viewport);
  f.depthRange[0] = p->depthRange[0];
  f.depthRange[1] = p->depthRange[1];
  rcoat::pass(ctx, cmd, f, p->coat, draws);
  tapAfterOf(cmd, p->lu, sCoatTap, rcoat::kTapBytes, checkCoatTap);
}
// ---- (the coating)
// ---- the character passes: the player's silhouette, the stencil shadows, the model fade ----
#include "room_chars.inc"
// ---- (end of the character passes) ----
// ---- the decals' projection: the remake's unit box per decal, the stencil tables, the AR re-run ----
#include "room_decal.inc"
// ---- (end of the decals' projection) ----

// ---- (render worker) the full-screen targets let go: about 43 bytes a scene pixel here (G-buffer, cascades, the
// character passes) and as much again in the trace's and the post chain's, held for the whole run once a remake room
// was seen. A release tick (every kReleaseTicks frames, portRemakeTargetsTick) that finds a set unused since the last
// tick frees it; the next remake room's first frame makes it again (behind its transition). A set in use is never
// touched: a remake room on screen asks for them every frame
aurora::gfx::EncoderTaskId sReleaseTask = aurora::gfx::InvalidEncoderTask;
void releaseTask(const aurora::gfx::EncoderTaskContext&, const wgpu::CommandEncoder&, const void*, size_t, void*) {
  if (sTargetsUsed) {
    sTargetsUsed = false;
  } else if (sT.w != 0 || sC.mapsV || sCT.w != 0) {
    DLOG("targets released: no remake room drawn for a while (%ux%u)", sT.w, sT.h);
    sT = {};
    sC = {};
    sCT = {};
    sDrawn = false;
    sMaskDrawn = false;
    sCasDrawn = false;
    sSilFilled = false;
    sDrawnPacket.reset();
  }
  roomSsrRelease();
  roomPostRelease();
}

} // namespace

// (game thread) every pipeline the deferred path draws with, in every variant its draws can take, asked for at once
// (none first used mid-room, on screen: a surface whose pipeline wasn't built drew unlit until it was); true once
// all are built or refused
bool pipelinesWarm() {
  bool all = true;
  const auto want = [&all](wpipe::Cache& c, const aurora::gfx::RenderTargetLayout& lay, int from, int to) {
    aurora::gfx::DrawContext dc{};
    dc.layout = lay;
    for (int v = from; v < to; v++) {
      all = c.settled(dc, v) && all;
    }
  };
  want(sGbufCache, gbufLayout(), 0, 3 * kDecalKinds); // (cull x decal kind)
  want(sCastCache, castLayout(), 0, 3);
  want(sCasFullCache, casFullLayout(), 0, 4);
  want(sDecalCache, decalLayout(), 0, 3);
  want(sLeafLayerCache, leafLayerLayout(), 0, 3);
  want(sFwdCache, fwdLayout(), 0, 18); // (cull x blend mode, + 9 with the depth written)
  want(sFwdDepthCache, fwdDepthLayoutRt(), 0, 1);
  want(sApplyCache, applyLayout(), 0, 2);
  want(sSsaoCache, ssaoLayout(), 0, 1);
  want(sChCache, charsLayout(), 0, kChVariants);
  want(sBoxCache, boxLayout(), 1, 7); // (the decal boxes' kinds 1 to 5 and the detail's replaces, 6)
  want(sBoxLightCache, decalLayout(), 0, 1);
  all = rcoat::pipelinesWarm() && all;
  all = rlmp::pipelinesWarm() && all;
  return roomSsrWarm() && all;
}

// (the lamps, room_lamps.cpp) the shared layouts and the apply's module, made once
void lampShared(const wgpu::Device& dev, wgpu::BindGroupLayout& view, wgpu::BindGroupLayout& tex,
                wgpu::ShaderModule& apply, wgpu::BindGroupLayout& applyLayout) {
  std::lock_guard lock{sGpuMutex};
  ensureShared(dev);
  view = sViewLayout;
  tex = sTexLayout;
  apply = sApplyModule;
  applyLayout = sApplyLayout;
}
// ---- the tracing-paper leaves: (game thread) a group's layer lights as its picture was made, for the check
void leafCheckLayer(int group, const rlf::Layer& layer) {
  std::lock_guard lock{sLeafCheckMutex};
  sLeafCheck[group] = layer;
}
// ---- (the tracing-paper leaves)
} // namespace rdef

// (main thread) the light pass's WGSL for the coatings (room_coating_pass.h)
const char* roomDeferredApplyWgsl() {
  static const std::string code = std::string(roomLightUniformWgsl()) + rdef::kApplyWgsl + rlmp::wgsl();
  return code.c_str();
}

// (render worker, room_light.cpp's tone step, after this frame's apply) the player's silhouette fill (its red: the
// fill's alpha over the tonemapped frame, room_chars.inc), or none
wgpu::TextureView roomDeferredSilhouette(uint32_t w, uint32_t h) {
  using namespace rdef;
  return charsSilView(w, h);
}

// (render worker, the reflection's trace, after this frame's G-buffer) the G-buffer's stencil bits (its AR pixels
// left out of the trace's source, Q30-4), or none
wgpu::TextureView roomDeferredStencil() {
  using namespace rdef;
  return sDrawn ? sT.v[4] : wgpu::TextureView();
}

// (render worker, room_light.cpp's HDR task, after roomDeferredApply) the bloom mask the bright pass keeps pixels out
// by (the second target's blue, Q29 7), or none
wgpu::TextureView roomDeferredBloomMask(uint32_t w, uint32_t h) {
  using namespace rdef;
  return sMaskDrawn && sT.w == w && sT.h == h ? sT.xwV : wgpu::TextureView();
}

// (render worker, room_light.cpp's HDR task, right after its light pass) the deferred path's pixels into the HDR
// frame: where the G-buffer's surface is the scene's own (the same depth) its light replaces the light pass's. rl: the
// room light's uniforms this frame (at rlOffset in the frame's uniform buffer); shadow its sun map (or its stand-in)
bool roomDeferredApply(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd,
                       const wgpu::TextureView& hdr, const wgpu::TextureView& sceneDepth,
                       const wgpu::TextureView& shadow, const wgpu::TextureView& sceneColor,
                       const wgpu::TextureView& sceneNormal, uint64_t rlOffset, uint32_t w, uint32_t h) {
  using namespace rdef;
  const bool drawn = sDrawn;
  sDrawn = false;
  sMaskDrawn = false;
  charsBegin(); // (room_chars.inc: last frame's silhouette fill no longer the frame's)
  if (!on() || !drawn || !hdr || !sceneDepth || !shadow || !sceneColor || !sceneNormal || sT.w != w || sT.h != h ||
      !sT.depthV ||
      sLight.size == 0) {
    sDrawnPacket.reset();
    return false;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = applyLayout();
  const auto pipeline = sApplyCache.get(dc);
  if (!pipeline) {
    sDrawnPacket.reset();
    return false;
  }
  wgpu::BindGroupLayout layout;
  wgpu::TextureView giV[4], yoffV, cubeV, slV;
  wgpu::Sampler samp;
  {
    std::lock_guard lock{sGpuMutex};
    layout = sApplyLayout;
    slV = sL.slV ? sL.slV : sBlack3V;
    for (int a = 0; a < 4; a++) {
      giV[a] = sL.giV[a] ? sL.giV[a] : sBlack3V;
    }
    yoffV = sL.yoffV ? sL.yoffV : sZero2V;
    cubeV = sL.cubeV ? sL.cubeV : sBlackCubeV;
    samp = sLinClamp;
  }
  if (!layout || !samp) {
    sDrawnPacket.reset();
    return false;
  }
  wgpu::TextureView traceV, specV, metalV;
  roomReflViews(traceV, specV, metalV);
  traceV = {}; // (the trace is this path's own, below: roomSsrRun over this frame's lit colour)
  wgpu::TextureView casMaps;
  {
    std::lock_guard lock{sGpuMutex};
    casMaps = sCasDrawn && sC.mapsV ? sC.mapsV : sWhiteMapsV;
  }
  {
    std::lock_guard lock{sGpuMutex};
    if (!specV) {
      specV = sBlackCubeV;
    }
    if (!metalV) {
      metalV = specV;
    }
    if (!traceV) {
      traceV = sZero4V;
    }
  }
  // (the lamps of the packet the G-buffer drew: room_lamps.cpp)
  const std::shared_ptr<rlmp::Frame> lampF = sDrawnPacket ? sDrawnPacket->lamps : nullptr;
  wgpu::BindGroupEntry le[2];
  rlmp::bind(ctx, lampF.get(), le);
  sTapLamps = lampF;
  // (the reflection coating's plane picture, of the packet the G-buffer drew; a stand-in without one)
  wgpu::TextureView coatV;
  {
    std::lock_guard lock{sGpuMutex};
    const uint32_t ct = sDrawnPacket ? sDrawnPacket->coatTex : 0;
    const auto ci = ct != 0 ? sTexs.find(ct) : sTexs.end();
    coatV = ci != sTexs.end() && ci->second.view ? ci->second.view : sZero2V;
  }
  wgpu::BindGroupEntry e[28] = {
      {.binding = 0, .buffer = ctx.uniformBuffer, .offset = rlOffset, .size = roomLightUniformSize()},
      {.binding = 1, .buffer = ctx.uniformBuffer, .offset = sLight.offset, .size = sizeof(LightU)},
      {.binding = 2, .textureView = sT.v[0]},
      {.binding = 3, .textureView = sT.v[1]},
      {.binding = 4, .textureView = sT.v[2]},
      {.binding = 5, .textureView = sT.v[3]},
      {.binding = 6, .textureView = sT.depthV},
      {.binding = 7, .textureView = sceneDepth},
      {.binding = 8, .textureView = casMaps},
      {.binding = 9, .textureView = cubeV},
      {.binding = 10, .textureView = giV[0]},
      {.binding = 11, .textureView = giV[1]},
      {.binding = 12, .textureView = giV[2]},
      {.binding = 13, .textureView = giV[3]},
      {.binding = 14, .textureView = yoffV},
      {.binding = 15, .sampler = samp},
      {.binding = 16, .textureView = specV},
      {.binding = 17, .textureView = metalV},
      {.binding = 18, .textureView = traceV},
      {.binding = 19, .buffer = tapBuffer(ctx), .offset = 0, .size = kTapBytes},
      {.binding = 21, .textureView = sceneColor},
      {.binding = 22, .textureView = sceneNormal},
      {.binding = 23, .textureView = sT.aoV},
      {.binding = 24, .textureView = sT.v[4]},
      {.binding = 25, .textureView = slV},
      le[0],
      le[1],
      {.binding = 20, .textureView = coatV},
  };
  const wgpu::BindGroupDescriptor gd{.layout = layout, .entryCount = 28, .entries = e};
  auto group = ctx.device.CreateBindGroup(&gd);
  tapBefore(cmd);
  {
    // the SSAO (Q30-3), cleared 1, into its target (the group's binding 23 a stand-in while it is the target)
    aurora::gfx::DrawContext sdc{};
    sdc.layout = ssaoLayout();
    const auto spipe = sSsaoCache.get(sdc);
    wgpu::TextureView zero;
    {
      std::lock_guard lock{sGpuMutex};
      zero = sZero2V;
    }
    const wgpu::RenderPassColorAttachment satt{
        .view = sT.aoV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {1, 1, 1, 1}};
    const wgpu::RenderPassDescriptor srp{.label = "Remake SSAO", .colorAttachmentCount = 1, .colorAttachments = &satt};
    const wgpu::RenderPassEncoder spass = cmd.BeginRenderPass(&srp);
    if (spipe && zero) {
      wgpu::BindGroupEntry se[28];
      std::copy(e, e + 28, se);
      se[22] = {.binding = 23, .textureView = zero};
      const wgpu::BindGroupDescriptor sgd{.layout = layout, .entryCount = 28, .entries = se};
      spass.SetPipeline(spipe);
      spass.SetBindGroup(0, ctx.device.CreateBindGroup(&sgd), 0, nullptr);
      spass.Draw(3);
    }
    spass.End();
  }
  // ---- the screen-space reflection (room_refl.cpp): the lit colour before any specular (fs_lit, then the light
  // decals over it, as the remake's lit buffer holds them at its reflection pass) traced, filled and blurred; the
  // light pass below resolves it into its specular ----
  if (const wgpu::TextureView litV = roomSsrLit(ctx.device, w, h)) {
    dc.layout = applyLayout();
    if (const auto litPipe = sApplyCache.get(dc, 1)) {
      const wgpu::RenderPassColorAttachment latt[2] = {
          {.view = litV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}},
          {.view = sT.xwV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {1, 1, 0, 0}},
      };
      const wgpu::RenderPassDescriptor lrp{
          .label = "Remake deferred lit colour", .colorAttachmentCount = 2, .colorAttachments = latt};
      const wgpu::RenderPassEncoder lpass = cmd.BeginRenderPass(&lrp);
      lpass.SetPipeline(litPipe);
      lpass.SetBindGroup(0, group, 0, nullptr);
      lpass.Draw(3);
      lpass.End();
      lightDecals(ctx, cmd, litV, sceneDepth, sDrawnPacket);
      if (const wgpu::TextureView ssrV = roomSsrRun(ctx, cmd, sT.depthV, sT.v[1], sT.v[2], sT.v[4], w, h)) {
        for (wgpu::BindGroupEntry& be : e) {
          if (be.binding == 18) {
            be.textureView = ssrV;
          }
        }
        group = ctx.device.CreateBindGroup(&gd);
      }
    }
  }
  // ----
  const std::shared_ptr<LightU> tapLu = sDrawnPacket ? sDrawnPacket->lu : nullptr;
  const wgpu::RenderPassColorAttachment att[2] = {
      {.view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}},
      {.view = sT.xwV, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {1, 1, 0, 0}},
  };
  const wgpu::RenderPassDescriptor rp{.label = "Remake deferred light", .colorAttachmentCount = 2, .colorAttachments = att};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetPipeline(pipeline);
  pass.SetBindGroup(0, group, 0, nullptr);
  pass.Draw(3);
  pass.End();
  sMaskDrawn = true;
  tapAfter(cmd, tapLu);
  std::shared_ptr<Packet> drawnP = std::move(sDrawnPacket);
  sDrawnPacket.reset();
  lightDecals(ctx, cmd, hdr, sceneDepth, drawnP);
  roomSsrStencilFilter(ctx, cmd, sT.t[4], sT.v[4], w, h); // (the reflection's end: the stencil's low bits zero)
  coatPass(ctx, cmd, hdr, sceneDepth, metalV, drawnP); // (the coatings: room_coating.cpp)
  charsAfterLight(ctx, cmd, hdr, drawnP); // (room_chars.inc: the stencil shadows 0x68, the silhouette's marks)
  // --- the remake post chain: the screen fog after the light and its decals, before the forward draws ---
  roomPostFog(ctx, cmd, hdr, sceneDepth, rlOffset, w, h);
  forwardPass(ctx, cmd, hdr, sceneDepth, drawnP, e, 27);
  charsAfterForward(ctx, cmd, hdr, sceneDepth, drawnP, e, 27); // (room_chars.inc: the model fade 0x88)
  // (the darkness filter after the forward draws, multiplied over the frame: room_lamps.cpp)
  rlmp::darkness(ctx, cmd, hdr, group, lampF.get());
  sLitCount.fetch_add(1, std::memory_order_release); // (the room transition's hold: litHold)
  return true;
}

// (main thread, once a frame, vi_aurora.c's frame end) the remake rooms' full-screen targets' release tick: one small
// encoder task every kReleaseTicks frames (rdef releaseTask)
extern "C" void portRemakeTargetsTick(void) {
  using namespace rdef;
  constexpr uint32_t kReleaseTicks = 120; // (2 s: two ticks with no remake room drawn between them free the targets)
  static uint32_t n = 0;
  if (++n < kReleaseTicks) {
    return;
  }
  n = 0;
  if (sReleaseTask == aurora::gfx::InvalidEncoderTask) {
    if (!deviceOk()) {
      return; // (the path never runs on this device: nothing to free)
    }
    sReleaseTask =
        aurora::gfx::register_encoder_task_type({.label = "Remake targets release", .callback = releaseTask});
    if (sReleaseTask == aurora::gfx::InvalidEncoderTask) {
      return;
    }
  }
  const uint32_t none = 0;
  (void)aurora::gfx::push_encoder_task(sReleaseTask, &none, sizeof none);
}
