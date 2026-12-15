// Remake maps and models: one material system (remake_matclass.cpp). Every material the remake's rooms, objects and
// items use is sorted into a class by what its own file says (its shader program, shader options, render infos and
// sampler textures), and the class decides how the drawer shows it: blending, culling, alpha test, whether its
// vertex colours are a colour, whether it is a decal (and which kind), and its baked shadow map. This replaces the
// one-material-at-a-time fixes (names and numbers only: nothing of the player's files is kept here).
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

#include <dolphin/gx.h>

namespace rmc {

// what a material is, for the drawer
enum class Kind : uint8_t {
  Surface,     // drawn as a surface (the "base" and forward programs)
  DecalAdd,    // a light pool or glow laid on a surface: its colour added (decal/light, fake reflection)
  DecalMul,    // a shadow or occlusion laid on a surface: the surface times its picture (decal/shadow, occlusion)
  DecalMM,     // a baked shadow laid on a surface: the surface times its map's occlusion x shadow (decal/multimap)
  DecalAlbedo, // a picture laid on a surface (graffiti, stains): blended over, lit (decal/base, decal/detail)
  Fog,         // a fog volume's card (the extended base archive/meshfog): not drawn (the remake fades it by depth)
  Cover,       // the backdrop's clear colour (forward/clearcolor: the cover material): not drawn
  Hidden,      // never drawn: the grass boxes (basic/basic), stand-in decals with no picture
};
enum class Blend : uint8_t { Opaque, Trans, Add, Mul, AddMul }; // (AddMul: src x a + dst x src, depth written)

struct Class {
  Kind kind = Kind::Surface;
  Blend blend = Blend::Opaque;
  bool cullBack = false;
  bool alphaTest = false;   // shader option alpha test (at alphaRef)
  uint8_t alphaRef = 128;   // the material's alpha reference (0..1) in 0..255
  bool vtxColour = false;   // vertex colours are a colour to multiply (never in rooms: see the .cpp)
  int colourSlot = -1;      // the texture whose picture is drawn (_a0; _m0 for DecalMM; -1 none named)
  bool decay = false;       // a multimap decal whose _p0 is the decay ramp (its map is one flat colour): the
                            // ramp is its footprint, 1 at its middle to 0 at its rim (drawn as a weight on TEXMAP5)
  int patternSlot = -1;     // the star plane program: the picture (_p0) seen through the albedo's alpha (the stars), or -1
  int exEmitSlot = -1;      // the extended base archive's emissive program: its _p0 (on the albedo's UVs) marks where
                            // the material glows (its alpha) and the colour painted there; the self-light is that
                            // alpha x emission.x, not the whole surface's (rooms spec 2.2, 12.2), or -1
  int mulPatternSlot = -1;  // the pattern option surfaces: the paper pattern (_p0) on the fourth UVs (_u3): its black
                            // takes patternColour (by default only the blocks' "?" and the locks' keyholes;
                            // $TTYD_REMAKE_PATTERN=1 all, =0 none), or -1
  float patternK = 1.0f;    // its contrast_param.x: the pattern's contrast curve (Q20d)
  uint8_t patternColour[3] = {0, 0, 0}; // the material's pattern colour: the pattern's colour (the "?" block's cream)
  bool greenGrey = false;   // the tracing paper archive: _a0 is packed (R the albedo, G the layer's thickness), blended by alpha
  bool leafSun = false;     // ...its sun shading option: the probes, the diffuse IBL and the sun light it too
  bool aurora = false;      // the aurora sheet program (mri's ground): _a0 is a rainbow ramp (RGB) and a pattern mask (alpha);
                            // drawn as the base (the albedo's flat right half, x the vertex colour) lit, plus the
                            // mask times the ramp
  bool auroraGlint = false; // ...its _p0 is a real glint mask (Cmn_*_GroundA_Mask), on TEXMAP4
  int bakeSlot = -1;        // the baked occlusion (red) x sun shadow (green) map on the second UVs (_m0), or -1
  bool bakeOcc = false;     // its red is read (the occlusion option)
  bool bakeShadow = false;  // its green is read (the bake shadow option; occlusion-only maps hold green 0)
  bool bakeWant = false;    // its options read an _m0 (real or the stand-in): a placed object's own baked map, in the
                            // room's graphics/textures/dispos/<room>.bntx, takes its place
  int bakeBlendSlot = -1;   // the bake blend option: the second baked map (_l0), mixed into _m0 by bakeBlend, or -1
  float bakeBlend = 0.0f;   // its param_0f, the mix: every channel _m0 + bakeBlend x (_l0 - _m0) (0 _m0, 1 _l0)
  bool bakeLum = false;     // its blue is the baked extra light (the luminance map option; read by bakeBlendNext's unlit)
  char bakeUv[4] = {};      // the vertex UVs its shader reads as the bake's (its attribute assign's for _u1, when
                            // another set: "_u2"); "" the bake's own _u1
  bool edge = false;        // the paper edge (the edge option, _e0 bound): faces whose third UVs (_u2) read white in
                            // the common edge texture (u >= 1/2) are the paper's cut edge, drawn in edgeColour
                            // ($TTYD_REMAKE_EDGE=1, or =mul: the albedo times it; a guess at the combine)
  uint8_t edgeColour[3] = {77, 77, 77}; // the material's edge_color (0.3 grey in most; end_00's curtain 0.2)
  // the reflectance map (_d0: red its F0, green its gloss) and the UV set it reads (0, 1 by default, or 3: the
  // detail options), and the metal option (the reflection stage, remake_3d_refl.inc)
  int detailSlot = -1;
  uint8_t detailUv = 1;
  bool metalMask = false;
  bool detailDummy = false; // its _d0 is the stand-in (Cmn_Dummy_DM): F0 0.0097, roughness 0.990 (Q16, Q18)
  // its specular row (Q16, Q20a) as the reflectance target's alpha: 128 + 64 if tinted (not a white-forced row) + 16 x
  // (type mod 4) + its tint-by-albedo e72 x 15
  uint8_t specCode = 128;
  bool unlit = false;       // drawn as painted (decals that add or multiply; emission skies)
  float opacity = 1.0f;     // the material's opacity x (decals: how strong)
  // (the deferred G-buffer, port/include/port/room_deferred.h; linear as stored, Q21-2)
  float param1v[3] = {0, 0, 0};   // #h5c250355f2b03fec: the pattern's colour, linear (Q20d)
  float edgeLinear[3] = {0.3f, 0.3f, 0.3f}; // edge_color, linear (Q20c)
  int useExtra = 0;               // render info use_extra (Q20a)
  int colcorNo = 0;               // render info ext_colcorNo (Q20a)
  bool applyBloomOff = false;     // render info apply_bloom 0 (Q20a)
  bool usePattern = false;        // option #hc97df45622d650a0 "1" (Q20d), whatever $TTYD_REMAKE_PATTERN says
  // (the decals' projection, room_decal.inc) option use_distance_atten "1": the decal's alpha x _p0's red at
  // (|box y|, 0.5); its _p0 slot (-1 none)
  bool distAtten = false;
  int distAttenSlot = -1;
  // the forward translucents (Q29): the shader archive is the forward one; the blend class (remake_deferred_math.h
  // FwdBlend) and whether the string is "blend" (its sort rank, its depth write); translucency_render_order; the
  // options (1 sun shading, 2 shadow, 4 specular IBL, 8 the trace, 16 lamps, 32 probe shadow, 64 normal map)
  bool forward = false;
  uint8_t fwdClass = 0;
  bool fwdBlendString = false;
  int renderOrder = -1;
  uint8_t fwdOpts = 0;
  // ---- the normal map (use_normal_map; port/include/port/remake_nmap_math.h): its texture (the _n0 sampler's, or
  // the first *_NM texture; an index into the textures, -1 none), its UV set (use_normal_uv 1: _u0 through texsrt2,
  // 0: _u1 through #h6a3ba0e1d88d6fa0) and that texsrt as the 2x3 the shader applies (m0..m5)
  bool normalMap = false;
  int normalSlot = -1;
  bool normalUv0 = true;
  float normalSrt[6] = {1, 0, 0, 1, 0, 0};
  // ---- (the normal map)
  std::string program;      // "archive/program" (log)
  const char* why = "";     // the rule that decided (log)
};

// the material at FMAT `fmat` of a BFRES held in `data`; `character` for the characters' files (their vertex
// colours are kept)
Class read(const uint8_t* data, size_t size, uint64_t fmat, bool character);

// a decal's TEV setup over the drawer's stage 0 (texture x channel), for DecalAdd/DecalMul/DecalMM: sets the stage
// count itself (no post stage: the post colour is folded in for the added ones). Call after the drawer's and the
// material animations' setup for the shape; restore() puts back the drawer's (baseStages: 1, or 2 with its post).
// sunEighths: the sun's share of the light where it lies (0..8): a baked-shadow decal's shadow (green) darkens that
// share, its occlusion (red) the rest, as bakeStage splits a lit shape's bake ($TTYD_REMAKE_DECALSPLIT=0: R x G); a
// shadow decal darkens the sun's share, an occlusion decal the rest
void decalStages(const Class& c, GXColor post, int sunEighths = 8);
void restore(int baseStages);
// the decals' post stage drawn even when white ($TTYD_REMAKE_POSTHELD=0: only when not)
bool postHeld();

// the baked map (Class::bakeSlot) as TEV stages at `stage` on TEXCOORD3 / TEXMAP3 (the shape's second UVs, GX_VA_TEX1):
// the result times the light the map leaves: the sun's share (sunEighths of 8, the shape's sun over its ambient + sun)
// times the sun shadow (green), the rest times the occlusion (red), each only when its option reads it (`occ`,
// `shadow`). $TTYD_REMAKE_BAKESPLIT=0: the old occlusion x lerp(floor, 1, shadow) over all of it. Returns the stages
// used (0 when off: $TTYD_REMAKE_NOBAKE=1).
int bakeStage(int stage, bool occ, bool shadow, int sunEighths);
// the same split per colour channel: ks = the sun's share of each channel's light at full face (the shape's sun over
// its ambient + sun, shown), so a shadowed pixel keeps the ambient's hue, not a part of the sun's. Uses TEV REG0's
// constant (set here; the lamp pools later write REG0 over it). false: the old one-number split is wanted
// ($TTYD_REMAKE_BAKERGB=0), or the bake is off; then call bakeStage
bool bakeRgbOn();
// visScale: the sun visibility's decode, the shadow read x it up to 1 (a room's baked light headroom: 1 / (1 - W));
// 1 reads it as stored
// light decals (DecalAdd) multiply the lit frame (on unless $TTYD_REMAKE_DECALMUL=0)
bool decalMulOn();
// the next decalStages call's decal intensity (its bone's #h0e31ec3668d93a34; 1 none)
void decalIntensityNext(float i);
// lum: the map's blue is the luminance map (Vbake = min(G + B, 1)); boostK: the sun share's display lift per unit of
// b = max(0, G + B - 1) (0 none)
int bakeStageRgb(int stage, bool occ, bool shadow, GXColor ks, float visScale = 1.0f, bool lum = false,
                 float boostK = 0.0f);
bool bakeOn();
// the bake blend (Class::bakeBlendSlot) for the next bakeStageRgb or bakeStage call, which takes it: each channel of
// the map read as _m0 + w x (_l0 - _m0), _m0 the map the drawer bound on TEXMAP3 and l0 the second (loaded here on
// TEXMAP2; nullptr: _m0 alone). Uses REG2's alpha, REG0's alpha (w) and swap table 3; one stage more than without.
// `unlit`: a shape drawn unlit (the level-up plates): the result times the map's sun visibility and extra light,
// min(G + B, 1), the sign's own lit-ness, in place of the light split (each only when its option reads it: the
// shadow option's green, else 1; `lum`, the luminance option's blue, else 0)
void bakeBlendNext(GXTexObj* l0, float w, bool unlit, bool lum = false);

bool edgeOn(); // $TTYD_REMAKE_EDGE set (1 or mul)

// the pattern seen through the albedo's alpha (Class::patternSlot) as a TEV stage at `stage` on TEXCOORD0 / TEXMAP4:
// lerp(pattern, the result, its alpha), alpha 1 after. Returns the stages used (1).
int patternStage(int stage);
// the paper pattern (Class::mulPatternSlot) as a TEV stage at `stage` on TEXCOORD5 / TEXMAP6 (the shape's _u3 in
// GX_VA_TEX2): lerp(KCOLOR2 x the lit channel, the result, the pattern), alpha kept; the drawer loads KCOLOR2 (the
// pattern's colour x its post colour). Uses REG2 (written before read). Sets TEXCOORD1..5 (1..3 left as the bake
// stage set them when `bake`); the drawer must then generate 6 texture coordinates. Returns the stages used (2).
int mulPatternStage(int stage, bool bake);
// the aurora sheet program: stage 0 the lit channel (the vertex colour's where bound) times the base, the albedo's flat right
// half (TEXCOORD5 held at u 0.75, v 0.5 by GX_TEXMTX4), then the mask (_a0's alpha, x the glint on TEXMAP4 when
// `glint`) times _a0's rainbow ramp (TEXCOORD4, GX_TEXMTX3) added; the drawer must then generate 6 texture
// coordinates. Returns the stages used after stage 0 (2, 3 with the glint).
int auroraStages(int stage, bool vertexColour, bool glint);
// the paper edge (Class::edge) as TEV stages at `stage`: the edge mask (the common edge texture's step, the drawer's on TEXMAP5)
// on TEXCOORD1 (the shape's _u2 in GX_VA_TEX3); PREV = lerp(PREV, edge, mask), edge = KCOLOR1 x the lit channel
// (the edge colour in place of the albedo) or, `mul`, PREV x KCOLOR1 (the albedo times it). The drawer loads KCOLOR1
// (x its post colour unless `mul`) and the mask, and generates at least 2 texture coordinates. Uses REG2 (written
// before read: the bake and emission stages after it write theirs again). Returns the stages used (2).
int edgeStages(int stage, bool mul);
bool edgeMul(); // ($TTYD_REMAKE_EDGE=mul)

} // namespace rmc
