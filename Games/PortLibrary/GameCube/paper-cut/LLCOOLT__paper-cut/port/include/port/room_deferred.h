#pragma once
// The remake look's deferred path (port/settings/features/room_deferred.cpp): the remake room's opaque surfaces drawn
// again into a G-buffer of our own (t0 linear albedo + baked occlusion, t1 the view normal's spheremap + emission,
// t2 F0 / roughness / 1 - the bake's sun / the row id, t3 the bake's numbers at float precision: the lighting notes'
// Q18), from the same draw records the scene's GX draw used, then lit per pixel into the room light's HDR frame.
// on by default; $TTYD_REMAKE_DEFERRED=0 turns it off (a debugging switch);
// $TTYD_REMAKE_DEFERRED_DEBUG=1..5 shows t0, t1's normal, t2, t3, the depth agreement (green kept, red not).
// The formulas are port/include/port/remake_deferred_math.h's.
#include <cstddef>
#include <cstdint>
#include <memory>

#include "port/room_coating.h"

namespace rlf {
struct Layer; // (port/include/port/remake_leaf_math.h: the tracing-paper leaves)
}

namespace rdef {

bool on();
int debugView();
// the device can run the path: WebGPU's core features (no compatibility-mode device: GLES) and enough sampled
// textures per shader stage for the light pass. False also before the device exists (asked again then). Without it
// the remake rooms stay off (the GameCube room, lit as on the GameCube), never an unlit remake room
bool deviceOk();

// a texture's bytes as remake_3d holds them (Tex::gx): `fmt` its GX format (GX_TF_RGBA8_PC rows, or a packed
// BC/ASTC PC format), `levels` its mips down from w x h, `srgb` its texels sRGB-encoded (decoded once on read), the
// wrap modes its GX object samples with (GXTexWrapMode). The key is the remake texture's own object; its bytes are
// copied the first time it is seen, unless `keep` holds them (an owner keeping them alive and unchanged: the upload
// reads them in place). New maps go to the GPU a few MB a frame (phones 32, computers 512): a room's first frame
// once queued all of them at once, copies and staging on top of the textures themselves (an iPhone's memory, 11-30)
struct TexDesc {
  const void* key = nullptr;
  const uint8_t* bytes = nullptr;
  size_t size = 0;
  int w = 0, h = 0, levels = 1;
  uint32_t fmt = 0;
  bool srgb = false;
  int wrapS = 1, wrapT = 1;
  std::shared_ptr<const void> keep;
};
// its id for an Item (0: not usable here)
uint32_t tex(const TexDesc& t);
// ---- the normal maps (port/include/port/remake_nmap_math.h): TexDesc::fmt for a BC5 SNORM map's own blocks (its
// levels' 4x4 blocks in linear rows), sampled as -1..1; the G-buffer's vertex (pos 3, nrm 3, uv0..uv3 2 each, the
// tangent xyzw 4: w 0 none) in bytes, as every pass that binds the G-buffer's meshes lays it out
constexpr uint32_t kTexBc5Snorm = 0x7FBC5002u;
constexpr uint32_t kVertBytes = 18 * 4;
constexpr uint32_t kVertTanOffset = 14 * 4;
// ---- (the normal maps)

// a shape's vertices: positions, normals, the four UV sets (nullptr: none, read as 0), its triangle list
struct MeshDesc {
  const void* key = nullptr;
  const float* pos = nullptr;
  const float* nrm = nullptr;
  const float* uv[4] = {nullptr, nullptr, nullptr, nullptr};
  const float* tan = nullptr; // (the tangent, xyzw: _t0, posed as the normal; nullptr: none)
  size_t nv = 0;
  const uint32_t* idx = nullptr;
  size_t ni = 0;
};

struct Item {
  float mv[3][4]{};          // the model-view the draw loaded (integration rule 4.3)
  float srt[2][4]{{1, 0, 0, 0}, {0, 1, 0, 0}}; // _a0's UV transform (texsrt0)
  bool srtOn = false;
  uint32_t a0 = 0, d0 = 0, m0 = 0, p0 = 0; // texture ids: d0 0 the Dummy reflectance, m0 0 none, p0 0 none
  int d0Uv = 1;              // the reflectance map's UV set: 0, 1 or 3
  bool alphaTest = false;
  float alphaRef = 0.5f;
  int cull = 0;              // 0 none, 1 front, 2 back (GX's, before the mirror)
  bool pattern = false;      // the pattern lerp (Q20d): param_1v, k
  bool aurora = false;       // an aurora sheet (relay 489): its palette albedo, _d0's two tones, _p0 the UV3 mask
  float param1v[3]{};
  float k = 1.0f;
  bool edge = false;         // the paper edge (Q20c): its colour, linear
  float edgeColour[3]{0.3f, 0.3f, 0.3f};
  float emission = 0.0f;     // the material's emission.x (t1.b = 0.1 x it)
  // the emissive pattern program (remake_matclass.h exEmitSlot): p0 its pattern, on the albedo's UVs; the emission
  // is p0's alpha x emission.x (0..10), the albedo mixed toward p0's colour by its alpha x exEmitY (emission.y)
  bool exEmit = false;
  float exEmitY = 0.0f;
  bool bakeOcc = false, bakeShadow = false, bakeLum = false;
  int row = 0;               // the material row (Q16, Q20a)
  // a decal (Q22(1)), drawn after every surface in the order offered: 0 none (a surface), 1 base (its albedo over
  // t0, its alpha raising t0.a), 2 detail (its albedo over t0, its F0 / roughness over t2's), 3 occlusion (the
  // smaller t0.a), 4 shadow (the smaller shadow result, t3.w: Q25a), 5 multimap (its map's occlusion and sun,
  // the smaller of each).
  // Its picture is a0 (for a multimap its _m0), its strength the material's opacity
  // 7: a forward draw (blended, or a light decal) over the surfaces: its pixels marked, the scene's light kept there
  int decal = 0;
  float decalStrength = 1.0f;
  bool additive = false; // (a forward draw: added, its colour shows it; else its alpha)
  // 8: a light decal (Q26a), added into the HDR frame after the light: its bone's intensity (float 9, raw) and
  // shadow reception (float 10). 10: a forward translucent (Q29): drawn after the light and the light decals,
  // sorted, blended into the HDR frame by its class (GX doesn't draw it)
  float decalI = 1.0f, decalShadow = 0.0f;
  // a sun caster (Q27 a): drawn into the cascades and counted in the casters' box (a surface only)
  bool casts = false;
  // a shadow model's shape (its bone's ShadowType 9): a sun caster only, never drawn into the G-buffer (a0 may be 0)
  bool castOnly = false;
  // a paper character's card (6.2): its normal turned to face the camera, whichever way the triangle faces
  bool face = false;
  // an after-reflection shape (Q30-4): no trace, no sun lobe on its pixels (t1's 2-bit alpha carries it, and the
  // stencil target's 0x08)
  bool ar = false;
  // a no-sun-shadow surface (its bone's mask word; the stencil target's 0x01): w 1 on its pixels (Q30-3)
  bool noSunShadow = false;
  // a forward translucent's (Q29): its class (remake_deferred_math.h FwdBlend), its blend string "blend",
  // translucency_render_order, its options (remake_matclass.h Class::fwdOpts)
  int fwdClass = 0;
  bool fwdBlendString = false;
  int renderOrder = -1;
  uint8_t fwdOpts = 0;
  const void* model = nullptr; // (a forward one: its model, for the in-model flag order, Q31 3)
  int flagRank = 0;             // (100 for 0x400 + 10 for 0x200: script-set, none in the shipped data)
  float bloomMask = 0.0f; // (a forward one: its row's e8, the bloom mask it lays over, Q29 7)
  // ---- the coating (port/include/port/room_coating.h): a surface whose material names the aniso coating, drawn
  // again over its lit pixels after the light pass; tm its tangent map (0 none)
  rcoat::Params coat;
  uint32_t tm = 0;
  // ---- (the coating)
  // ---- the normal map (use_normal_map; a surface or a forward translucent with tangents): n0 its texture
  // (kTexBc5Snorm), its UV set (true _u0, false _u1) and the 2x3 its texsrt gives (remake_nmap_math.h srtMatrix)
  uint32_t n0 = 0;
  bool nmUv0 = true;
  float nmSrt[6] = {1, 0, 0, 1, 0, 0};
  // ---- (the normal map)
  // ---- the character passes (room_chars.inc) ----
  // the silhouette's source: 1 the field player's shapes (they count the visible share), 2 a partner's; 0 neither
  int silRole = 0;
  // a stencil-shadow caster's own shapes: they never receive a stencil shadow (the G-buffer's stencil bit 0x10)
  bool noStencilRecv = false;
  // decal 12: a fading model's shape, drawn through the model fade (not the G-buffer, not GX): its constants f and the
  // type-4 flag, its element program (0 the paper one, 1 the base one, 2 forward base), its opacity, its blend
  // class (0 opaque: near to far, depth written; else blended far to near), its light options (rmc fwdOpts bits)
  float fadeF = 1.0f, fadeT4 = 0.0f;
  int fadeProgram = 0;
  float fadeOpacity = 1.0f;
  int fadeClass = 0;
  uint8_t fadeOpts = 0;
  // ---- the decals' projection (room_decal.inc): a decal (1..5, 8) drawn as the remake's unit box placed by its bone,
  // never its shape's mesh: boxMv the box's view-space matrix (the bone's model-view x diag(DP1, DP3, DP2)), rect
  // DP[4..7] (start corner, end corner), paste the paste type (DP[8]), excl the exclusion state (remake_decal_math.h
  // rdcl::State, from DP[11] and the Decal_Exclude_* keys), afterGrass (Decal_DrawPass 1: never on AR pixels),
  // distAtten (use_distance_atten: x p0's red at |box y|)
  bool box = false;
  float boxMv[3][4]{};
  float rect[4]{0, 0, 1, 1};
  int paste = 0;
  int excl = 0;
  bool afterGrass = false, distAtten = false;
  // a surface's stencil bits for the decals' tests: the map model (0x80), a decal receiver (0x20, its bone's mask
  // word); noPaperBit: a card without the paper characters' 0x40 (an after-reflection field item: 0x08 alone)
  bool mapModel = false, decalReceiver = false, noPaperBit = false;
  // ---- (the decals' projection)
  // ---- the tracing-paper leaves (remake_leaf_math.h): a forward one (decal 10) drawn as the remake's tracing paper
  // after every other forward translucent: its colour from two pictures (RGBA8 sRGB, x rlf::kScale), d0 the albedo x
  // the front part and p0 the albedo x the back light, read at the fragment's room (z, y) through leafMap (zlo,
  // 1 / (zhi - zlo), ylo, 1 / (yhi - ylo)): clamp(front + back x max(g, leafFloor)) + leafRest, g the layer pass's
  // thickness at the pixel (each card's _a0 G byte / 255 x leafAlphaScale, its coverage _a0's A x opacity); its alpha
  // _a0's x opacity; leafGroup its layer group (the check's)
  bool leaf = false;
  float leafMap[4]{0, 1, 0, 1};
  int leafGroup = -1;
  float leafRest[3]{0, 0, 0};
  float leafFloor = 0.3f, leafAlphaScale = 0.7f;
  // ---- (the tracing-paper leaves)
};
// (game thread) a leaf group's layer lights as its picture was made (the shader-equals-spec check's)
void leafCheckLayer(int group, const rlf::Layer& layer);
// (game thread, the scene's draw) a stencil-shadow caster record this frame: its bone's matrix as the draw loaded it
// (view space: columns X, Y, Z and the translation), its ShadowType (2 ellipse, 4 circle, 5 rounded box; 3 the
// box, unused by the data) and its StencilShadowParams (length: negative for an item's end-faded record)
struct StencilCaster {
  float mv[3][4]{};
  int kind = 5;
  float len = 6.0f, dark = 0.5f, blur = 0.5f, radius = 0.0f;
};
void stencilCaster(const StencilCaster& c);
// (game thread) the game's logic clock: one tick per 33.3 ms (30 calcs a second), counted from the start
uint64_t logicTick();
// (game thread, the scene's draw) one surface for this frame's G-buffer; `dynamic`: its positions and normals are
// this frame's (posed on the CPU), else its arrays are cached on the GPU by the mesh's key and arrays
bool offer(const MeshDesc& mesh, bool dynamic, const Item& item); // (false: not taken)
// this frame's light (the lighting notes 2.2, Q1-Q4, Q7, Q22(2)): the remake room's values, as the room
// set gives them; no stand-in for a value the set doesn't have (Q21-1)
struct Light {
  float viewToRoom[3][4]{};    // rows: a view direction into the remake room's axes (unit)
  float viewToRoomPos[3][4]{}; // rows: a view point into the remake room's units
  float sunView[3]{0, 1, 0};   // toward the sun (view space, unit)
  float sunRgb[3]{};           // the sun's colour (linear; the CPU's x pi over the shader's 1/pi)
  bool sunShadow = false;      // the cascade on (sunShadowOn and a map this frame)
  float ambient[3]{};          // globalAmbient
  float diffMul[3]{};          // the diffuse IBL's multiplier x its exposure (Env11); 0: off (Q3)
  float rotH = 0, rotV = 0;    // the IBL cube's turns (radians)
  float indirect = 0, indirectSat = 0; // the probes' gain and saturation
  float darkness = 0;          // sunDarkness (percent)
  float toOcclusion = 0;       // sunToOcc (percent)
  float mulRatio = 0;          // dynMulBakeRatio
  float iblK = 0, iblKexp = 1; // dynShadowDiffIbl and its exponent
  float aoMix = 0;             // aoAlbedoMix
  float rows[64][16]{};        // each row: metal, bake, bloomMask, overall; ratio, unlit, h, giScale; add rgb, 0;
                               // tint, desat, tintByAlbedo, lampSpecular
  // the specular IBL (Q16): the cubes' multipliers x their exposure (Env3, Env12), the metal cube's turns (radians)
  float specMul[3]{}, metalMul[3]{};
  float rotHMetal = 0, rotVMetal = 0;
  float exposure = 1;          // the HDR frame's (2^bias): the light decals' add is before it
  // the screen-space reflection's blend (Q16-4): the trace on, its up threshold, toward its absolute value, the
  // rayZThreshold, the direct colour ratio (<= 0: none), the world's up (view space)
  bool ssr = false;
  float ssrNy = 1, ssrNyAbs = 0, ssrRayZ = 0, ssrDirect = 0;
  float upView[3]{0, 1, 0};
  // kept GameCube parts lit on row 0 (integration Q-4): their draws mark the scene (portRemakeDeferredGc*)
  bool gcParts = false;
  // the forward translucents' trace (/ssr/isActiveOnForward, Q29 1)
  bool ssrForward = false;
  // the characters' baked shade b (Q30-2): giShadowGain (raw), AsBright, the enhance curve's low and high,
  // peraCharaProbeShadowIntensity, W (BufferLevel / 255 with hiLumGain, else 0)
  float shadeP = 1.0f, shadeEl = 0.0f, shadeEh = 0.0f, shadeIpera = 1.0f, shadeW = 0.0f;
  bool shadeBright = false;
  // the shadow factor F = 1 + SC (V - 1) + step(V >= t) (max(BS, 1) - 1) ((V - t) / (1 - t))^3 (the specular IBL's
  // without the lift): SC the event shadow light's colour while it is on, else white; BS, t the set's shadowCorrect
  float shadowColor[3] = {1, 1, 1};
  float shadeBs = 1.0f, shadeBegin = 0.0f;
  // the SSAO (Q30-3): /ssao/visible, radius, bias (a cosine threshold), power_exponent
  bool ssao = false;
  float ssaoRadius = 2.0f, ssaoBias = 0.5f, ssaoPower = 5.0f;
  // the sun's cascades (Q26b, Q27): the set's /depthShadow/ values; the light's travel (the room's axes: the
  // cascades' own direction or the env sun's); the scene box (box 0 the casters', 1 fixed: boxMin / boxMax); the
  // distance fade (t1 <= 0: off; t0 clamped); the moments' offset; the warp (extNewMethod 0); the maps' side
  struct Shadow {
    float travel[3]{0, -1, 0};
    float flags[4]{}, far[4]{100, 250, 500, 10}, params[4]{5, 200, 0.5f, 0}, bias[3]{};
    float blendBand = 0;
    int box = 0;
    float boxMin[3]{}, boxMax[3]{};
    float ddT0 = 0, ddT1 = 0;
    float extNew = 0, extBias = 0.001f;
    int mapSet = 11; // /depthShadow/shadowMapSizeSet (Q28-1: the sizes' table row)
  } shadow;
  // ---- the character passes (room_chars.inc) ----
  // the player's silhouette off (/etc/disablePlayerSil, a battle); hidden for the Stop state (an event has the
  // player)
  bool silOff = false, silStop = false;
  // the reflection coating (the remake's coating planes, its /ssr/rmap_* values): a plane this frame, the view
  // to its local volume (rows: the inverse of its bone's model-view), its picture (an id from tex()), the resolve's
  // intensity (rmap_intensity x rmap_intensity_v), the bake and dynamic shadows' strengths, the detail map's share
  // (useDetailTex). A coated surface's row carries its detail map's red and green (Item::row's r2.w)
  struct Coat {
    bool on = false;
    float toPlane[3][4]{};
    uint32_t tex = 0;
    float intensity[3]{1, 1, 1};
    float bakeK = 1, dynK = 1, useDetail = 0;
  } coat;
  bool skipSun = false; // (/ssr/new/skipSunSpecular: no sun specular lobe in the resolve)
};
// (game thread) the probe volumes (4.2): every probe's four lobes (axis0..3, rgb each, ((y nz + z) nx + x)), the
// grid in the remake room's units, the floor heights (nx x nz, nullptr: none; Q22 yoffset); `gen` a new set each
// time it changes (copied then); nx 0: none
// shadowLight (Q30-2): its raw values on the same grid (nullptr: the set has none)
void gi(unsigned gen, int nx, int ny, int nz, const float org[3], const float step[3], const float* lobes,
        const float* yoff, const float* shadowLight);
// (game thread) the diffuse IBL cube by name: size x size faces, mips levels, R11G11B10 texels (+X -X +Y -Y +Z -Z,
// each face's levels from the largest); texels nullptr: none
void diffuseCube(const char* name, int size, int mips, const uint32_t* texels);
// (game thread, after the scene's 3D draws, the 3D camera's projection and viewport current: the room light's side
// targets) pushes this frame's G-buffer task with its light; nothing when no surface was offered
void frame(const Light& light);
// (game thread) a remake room changed (portRemake3dRoomSet, before the next room loads): every mesh and map the
// G-buffer holds is let go at once, not 600 frames on (the last room's GPU copies stood under the next one's: an
// iPhone gained ~200 MB a room change, 11-30), and no key of a freed model's arrays can stand for the next one's
void roomChanged();
// (game thread, fadedrv.c through portRemakeRoomLitHold) the fade into the room changed to stays closed: the room's
// light not drawn yet (its pipelines still building), for at most a few seconds; never a remake room seen unlit
bool litHold();
// (game thread, each frame) the room's cover is held for its loads (remake_3d.cpp coverFrame: past litHold's own
// wait), so the new maps keep going in batches behind it; and whether maps still wait to be sent
void coverHeld(bool held);
bool mapsWaiting();
// (game thread) every pipeline the path can draw with asked for (built at the frame's end); true once all are built
bool pipelinesWarm();
// what the G-buffer holds on the GPU now: its meshes' and maps' bytes and counts (memTally)
void memStats(size_t& meshBytes, size_t& texBytes, size_t& meshes, size_t& texs);

} // namespace rdef
