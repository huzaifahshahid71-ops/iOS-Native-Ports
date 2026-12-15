// Remake rooms, the room's render parameters as the remake holds them (our own reader, from the behaviour notes we
// keep on how the remake treats its own settings files): a room's switches and render blocks, its up to twelve
// categories (the sub-params slots C1..C12), each laid over a snapshot of the light that is live when the room loads,
// the blend between categories (by name, by place, direct), the characters' and items' light sets, and the probe
// files' header. Everything is read from the player's own files on the device at run time; nothing of the remake is
// kept in the tree. room_set.cpp turns the live block into the light our renderer draws with. Aurora only.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

namespace rprm {

// the tone curve's six numbers (the published GT curve's: P, a, m, l, c, b) and an exponent on its result
struct Tone {
  float maxBright = 1.0f, contrast = 1.0f, linStart = 0.22f, linLength = 0.4f, blackTight = 1.33f, pedestal = 0.0f;
  float exponent = 1.0f;
};

// one parameter block: a category, or the live light. Defaults are a fresh block's; the snapshot replaces them
struct Block {
  // the sun, ambient and image-based light (degrees; colours linear)
  float sunAz = 135.0f, sunAlt = 90.0f;
  float sunRgb[3] = {1, 1, 1};
  float ambient[3] = {0, 0, 0};
  float specAmb[3] = {1, 1, 1}, diffIbl[3] = {1, 1, 1}, metalIbl[3] = {1, 1, 1};
  float bakeSunMul[3] = {1, 1, 1};
  // the probes
  float indirect = 1.0f, indirectSat = 0.0f, bakedShade = 1.0f;
  bool probeShadowBright = false;
  float probeEnhLo = 0.0f, probeEnhHi = 0.0f;
  std::string probeSub, place;
  // the sun shadow and its mix with the bake
  float dynMulBake = 0.0f, shCorrScale = 1.0f, shCorrBegin = 0.0f;
  bool sunShadow = true;
  float sunShadowDark = 1.0f; // (percent; the snapshot takes the receiver's 40)
  // emission past 8 bits
  float glowGain = 0.0f, hlLevel = 128.0f;
  // exposure (EV) and post
  float exposure = 0.0f;
  float bloom[4] = {1, 1, 1, 0}; // threshold, power, blend factor, w > 0: drawn
  float cBloomCut = 1.0f, cBloomPow = 1.0f;
  bool customBloom = false;
  Tone tone;
  float distortion = 0.0f, ao = 0.5f;
  // fog values (the room's two switches stay the room's: Room)
  float fogDistStart = 0.0f, fogDistEnd = 100.0f, fogDistExp = 2.0f;
  float fogHStart = 0.0f, fogHEnd = 100.0f, fogHExp = 2.0f;
  float fogIntensity = 1.0f, fogRgb[3] = {1, 1, 1};
  bool fogVisible = true;
  // the image-based light's cubes: exposure values, turns (degrees) and names
  float specExp = 1.0f, diffExp = 1.0f, metalExp = 1.0f;
  // the specular rows' tint by type (env specularGroupIntensity0..3) and grey share (specularGroupToGray0, 1: types
  // 0 and 1; Q16)
  float specGroup[4] = {1, 1, 1, 1}, specGray[2] = {0, 0};
  float rotH = 0.0f, rotV = 0.0f, rotHMetal = 0.0f, rotVMetal = 0.0f;
  std::string iblSpec, iblDiff, iblMetal;
  // the paper characters' values a category carries (used while the character set says so)
  float peraIndirect = 1.0f, peraProbeShadow = 1.0f, peraEmission = 0.0f, peraHalfLambert = 1.0f;
  float peraRatio = 100.0f, peraDirect = 1.0f;
  unsigned peraGiven = 0; // (bits 0-5, in that order: the ones the category's own keys gave)
  // the paper characters' shadow
  float psDark = 100.0f, psAz = 125.0f, psAlt = 70.0f, psLimit = 60.0f, psBlurTaps = 8.0f, psBlurBias = 20.0f;
  bool psOwnDir = false, psOwnDark = false, psTowardEye = false;
  // its fades with the distance from the feet: darkness (min, max rate) and blur (min, max rate), each behind its
  // switch, and the blur's strength (the object's constructor values; a category's peraShadow_* keys over them)
  bool psDarkFadeOn = true, psBlurFadeOn = true;
  float psDarkFade[2] = {0.0f, 8.0f}, psBlurFade[2] = {0.2f, 2.0f}, psBlurIntensity = 10.0f;
  // the screen-space reflection (the set's reflection block; a category's own reflection values over it): traced
  // where on and not image-light only, on surfaces whose up component reaches the threshold (blended toward its
  // absolute value by ssrNyAbs), with rays whose depth way reaches ssrRayZ; the direct mirror gain (<= 0: none), the
  // traced colour's range and its strength along the ray (begin, end, over distance in remake units: never clamped
  // to 1); the model reflection's own strength along its ray, its length, fade and base alpha
  bool ssrOn = false, ssrOnlyIbl = false, ssrModel = false;
  float ssrNy = 0.9f, ssrNyAbs = 0.0f, ssrRayZ = 0.0f, ssrDirect = -1.0f, ssrRange = 1.0f;
  float ssrCi[3] = {1.0f, 0.5f, 10.0f}; // (the remake's resetParams: normalYThreshold 0.9, begin 1, end 0.5, 10)
  float mrCi[3] = {0.5f, 0.25f, 10.0f};
  float mrLength = 8.0f, mrFade = 0.2f, mrAlpha = 1.0f;
  // the trace's blur (the reflection stage): its radius's base min and max (by roughness), its growth per unit of hit
  // distance, the kernel's size max (a percent of the trace target's width), the sample count (the tap step); the
  // trace target's divisor; the miss's edge fill
  float ssrBlur[5] = {0.0f, 0.5f, 0.05f, 2.0f, 32.0f};
  float ssrBufDiv = 3.0f;
  // the trace's rays (remake units): the short and long lengths (floors), the side length (walls), the short and
  // long thicknesses
  float ssrRay[5] = {2.0f, 30.0f, 2.0f, 0.2f, 5.0f};
  bool ssrFillEdge = true;
  bool ssrFwd = false; // /ssr/isActiveOnForward: the forward translucents' trace (Q29 1)
  // (the deferred path's trace: the remake's other /ssr/new keys and the object's switches, resetParams defaults;
  // read by name through kSsrNew*)
  enum SsrNew {
    kSnDivY, kSnFadeShort, kSnFadeLong, kSnLinear, kSnSideFace, kSnStrideNear, kSnStrideShort, kSnStrideLong,
    kSnStartStep, kSnStepLimit, kSnHideShort, kSnScreenFade, kSnScreenEnd, kSnClearAlpha, kSnBlurEx, kSnVisible,
    kSnDeferred, kSnCount
  };
  float ssrNew[kSnCount] = {0.0f, 0.2f, 1.0f, 0.0f, 0.3f, 2.0f, 8.0f, 12.0f, 0.0f, 40.0f, 0.0f, 0.1f, 1.0f, 1.0f,
                            0.0f, 1.0f, 1.0f};
  // the reflection coating's resolve (the remake's /ssr/rmap_* and /ssr/new/skipSunSpecular): its intensity and colour
  // scale, the bake and dynamic shadows' strengths on it, the detail map's reflectance over the surface's (useDetailTex);
  // skipSun: no sun specular lobe in the resolve. (Defaults ours where a set has none: REMAKE_GAP, the reset values
  // not read)
  float rmapI = 1.0f, rmapIv[3] = {1.0f, 1.0f, 1.0f}, rmapBake = 1.0f, rmapDyn = 1.0f, rmapDetail = 0.0f;
  bool skipSun = false;
};

// the room's own switches and render blocks (render_params), defaults as on a reset
struct Room {
  bool ok = false;
  std::string name;
  // switches
  bool afterRef = true, manualSun = true, dynShadow = true, darkFlame = false, noSilhouette = false;
  bool fxBeforeModels = false;
  float diffIblWrap = 0.0f; // env/dynShadowDiffIbl: the sun shadow's wrap on the diffuse IBL (5.3)
  float diffIblExp = 1.0f;  // env/dynShadowDiffExp: its exponent
  float bakeSunMul[3] = {1, 1, 1};
  int probeFollow = 0, probeFollowCh = 0;
  bool evShadow = false;
  float evShadowAz = 225.0f, evShadowAlt = 45.0f, evShadowRgb[3] = {0.5f, 0.5f, 0.5f};
  // the environment block's room-only values
  float clear[3] = {0, 0, 0};    // the sky's clear colour, linear and divided by the exposure (2.1)
  float clearSrgb[3] = {0, 0, 0}; // as the file gives it
  float fxAz = 180.0f, fxAlt = 0.0f, fxRgb[3] = {1, 1, 1}, fxAmb[3] = {0, 0, 0};
  float sceneParams[4] = {0, 0, 0, 0};
  // fog: shown (a set without the block: off, as bloom and the paper shadow), its two switches, its other values
  bool fogVisible = true, fogDistOn = false, fogHeightOn = false;
  int fogHeightType = 0; // 0: heights from the eye's, 1: world heights
  float fogMode = 0.0f, fogHeightFarZ = -500.0f, fogHeightAz = 0.0f, fogHeightAlt = -90.0f;
  // the screen-space occlusion (/ssao/): shown, its radius (x 26.08 screen pixels at 900 lines, at least 12), its
  // cosine threshold, its power (doubled on the visibility), on the paper characters only (every room but one)
  bool ssaoVisible = true, ssaoOnlyChara = false;
  float ssaoRadius = 2.0f, ssaoBias = 0.5f, ssaoPower = 5.0f;
  // bloom
  bool bloomVisible = true, bloomMeshMask = false;
  float bloomThreshold = 1.0f, bloomPower = 1.0f, bloomBlend = 1.0f, bloomCustomCut = 1.0f, bloomCustomPow = 1.0f;
  // the bloom chain's options: highQualityOpt (its sizes from 1/2, else from 1/4), enableFastMode (the first of them
  // skipped), smoothFilterOn (each size down a 3x3 box, else one bilinear fetch), isMaskBinarization (the no-bloom
  // mask taken as 0/1: ours is 0/1 already)
  bool bloomHighQuality = false, bloomFast = false, bloomSoft = false, bloomBinarize = false;
  bool bloomOn = true; // bloomWanted: 0 drops the normal bright pass (the chain and its composite still run)
  // the tracing-paper leaves' layer lights (layerLighting): two lights at the leaf group's box faces along z, front
  // at zmax - absorption, back at zmin + absorptionPower, each colour x intensity / (f1 + f2 |d| + f3 d^2) with d the
  // signed distance along z from its plane; the back one x the layer's thickness, at least 1 - maxLayerAlpha.
  // layerSet: the set has the block (else the leaves keep the room's own light); visible 0 hides the leaves
  bool layerSet = false, layerVisible = true;
  float layerFront[3] = {0, 0, 0}, layerFrontI = 0.0f, layerFrontAtt[3] = {1, 0, 0}, layerAbsorb = 0.0f;
  float layerBack[3] = {0, 0, 0}, layerBackI = 0.0f, layerBackAtt[3] = {1, 0, 0}, layerAbsorbPow = 0.0f;
  float layerAlbedoMul[3] = {1, 1, 1}; // (linear: the file's sRGB decoded)
  // the two added lights: 0 on the box's top face shining down (plane ymax - offset), 1 on its bottom shining up
  // (ymin + offset); colour x intensity / (f1 + f2 |d| + f3 d^2), d along y; no thickness
  bool layerAddOn[2] = {false, false};
  float layerAdd[2][3] = {}, layerAddI[2] = {0, 0}, layerAddOff[2] = {0, 0};
  float layerAddAtt[2][3] = {{1, 0, 0}, {1, 0, 0}};
  float layerAlphaScale = 0.7f, layerMaxAlpha = 0.7f;
  float layerAlphaTest = 0.5f; // (alphaTestThreshold: the cards' cut on _a0's alpha)
  // vignette
  bool vigVisible = false, vigEllipse = true;
  int vigKind = 1;
  float vigRadius = 1.4f, vigFalloff = 0.35f, vigSoft = 0.8f;
  float vigDither = 0.0f; // ditherIntensity: (h - 0.5) x it on the distance, type 0 (Q24)
  // the sun cascades
  float dsFar[4] = {100, 250, 500, 10}, dsFlags[4] = {0, 0, 0, 0}, dsParams[4] = {5, 200, 0.5f, 0};
  float dsBias[4] = {-0.002f, -0.002f, -0.002f, 0}, dsBand = 0.0f, dsVsm[3] = {4, 1.5f, 0.6f};
  int dsCount = 2;
  bool dsOwnDir = false;
  float dsAz = 170.0f, dsAlt = 40.0f;
  // the cascades' scene box (Q27 a): the map's box, else the fixed box (preset 0 the centre and size, 1 the battle
  // box), else the casters'; the moments' offset (extNewMethod, extShadowBias: Q26b 3)
  bool dsMapBox = false, dsFixedBox = false;
  int dsFixedPreset = 0;
  float dsFixedCenter[3] = {0, 0, 0}, dsFixedSize[3] = {50, 50, 50};
  float dsExtNew = 0.0f, dsExtBias = 0.001f;
  int dsMapSet = 11; // the maps' size set (Q28-1)
  // the sun shadow's fade with its occluder's distance (depthShadow/depthDarkThreshMin/Max; world units):
  // on where the end is above 0
  bool ddOn = false;
  float ddStart = 0.0f, ddEnd = 0.0f;
  // receiving
  float rsSunDark = 40.0f, rsPointDark = 100.0f, rsToOcclusion = 0.0f;
  // the sun's cascades received on the room's base mesh (off in a few sets: no sun shadow on most of the room); the
  // normal offset on; the paper characters' offset turned back into them (x -0.5)
  bool rsOnBase = true, rsNormalOffset = true, rsReversePaper = false;
  // the paper characters' shadow channel (its code defaults: the light turned toward the eye on, its own direction
  // off); its own darkness (percent) only while its switch is on, else the sun shadow's
  bool psVisible = true, psOwnDir = false, psTowardEye = true;
  float psAz = 125.0f, psAlt = 70.0f, psLimit = 60.0f;
  bool psOwnDark = false;
  float psDark = 100.0f;
  bool psDarkFadeOn = true, psBlurFadeOn = true;
  float psDarkFade[2] = {0.0f, 8.0f}, psBlurFade[2] = {0.2f, 2.0f};
  float psBlurTaps = 8.0f, psBlurIntensity = 10.0f, psBlurBias = 20.0f;
  // the second channel (read for the parity check only: one channel is drawn)
  bool ps2OwnDark = false, ps2DarkFadeOn = true, ps2BlurFadeOn = true;
  float ps2Dark = 100.0f, ps2DarkFade[2] = {0.0f, 8.0f}, ps2BlurFade[2] = {0.2f, 2.0f};
  // the reflection block's keys the set held (its values are the live block's: Block::ssr*)
  int ssrKeys = 0;
  // depth of field: shown (the room's own switch: on in a few rooms' data only), its values; and the sharpen's limit
  bool dofVisible = false, dofSet = false, dofOnlyFar = false;
  float dofNear[2] = {0, 0}, dofFar[2] = {0, 0}, dofBlur = 0.0f;
  float sharpenLimit = 1.0f;
  // caustics (sea rooms; kpa_03 alone turns them on): they replace the sun's colour in the room light's direct sun
  // term (room_light.cpp), none above the sea. REMAKE_GAP(3.7): the two taps of the event textures' caustics picture
  // need it (mipmapped) and a sampler bound in the light pass; our own pattern stands in for it
  bool caustics = false;
  float causticsSeaY = 200.0f, causticsIntensity = 1.0f;
  float causticsTenthDist = 1000.0f, causticsLodMaxDist = 1000.0f, causticsTimeScale = 5.0f;
  float causticsAz = 0.0f, causticsAlt = 90.0f, causticsLightDist = 200.0f;
};

// the characters' light set (chara.data: "P_<room>", else the default set)
struct Chara {
  bool ok = false, useSub = false;
  float indirect = 0.85f, bakedShade = 1.0f, emission = 0.15f, shading = 0.5f, ratio = 100.0f, direct = 1.0f;
  bool addOn = false;
  float add[4] = {0, 0, 0, 0};
};
// the items' light set (item.data: the room's, else the global one)
struct Item {
  bool ok = false, useSub = false, reduceEv = false;
  float ratio = 100.0f, unlitEv = 0.0f, metalGray = 0.0f, coatGray = 0.0f;
  float metalIbl = 1.0f, coatIbl = 1.0f, starIbl = 1.0f;
};

// the probe files' header (<map id>.probe.header)
struct Probes {
  bool ok = false;
  int version = 0, basis = 0, count = 0, n[3] = {0, 0, 0};
  float origin[3] = {0, 0, 0}, cell[3] = {1, 1, 1};
  float sunRgb[3] = {0, 0, 0};
  float scale = 1.0f, reference = 160.0f; // lamps x scale / reference
  float sunFlag = 0.0f;                   // the sun's intensity: 0, no sun colour
  struct Entry {
    std::string name;
    float az = 0.0f, alt = 0.0f;
    bool hasSun = false;  // (+0x4c) the entry carries the baked sun's direction
    bool enabled = false; // (+0x4e) the entry is on: any on, the header has a sun
  };
  std::vector<Entry> entries;
};
bool parseProbes(const uint8_t* d, size_t n, Probes& out);
// the baked sun: false none (no entry on); dir the way its light travels (2.1's formula), from the first entry that
// carries a direction, else azimuth 0 / altitude 0; rgb the header's colour, black when its intensity is 0
bool bakedSun(const Probes& p, float dir[3], float rgb[3]);

// the probe set the renderer loaded last (its header), for the baked sun and the lamps' scale; cleared: none
void setProbes(const Probes& p);
const Probes& probes();
// the lamps' multiplier from the probes (scale / reference; 1 / 160 with none)
float lampScale();

// the way a sun's light travels from its azimuth and altitude (degrees), in the remake room's axes (y up)
void sunDir(float azDeg, float altDeg, float out[3]);

// ---- the room's state ----
// a room's set `name` loaded: its switches and blocks, then its categories each over a snapshot of the live light;
// false: no such set (all kept as it was)
bool load(const std::string& root, const std::string& name);
// the characters' and items' sets for room `room` (each room entry)
void loadChara(const std::string& root, const std::string& room);

const Room& room();
const Chara& chara();
const Item& item();
// the live light (the blend's result this frame)
const Block& live();
// the sun the room lights with this frame (manual: the live block's; else the probes' baked sun times the multiplier,
// black when there is none): the way toward it in the remake room's axes, its colour. false: no sun at all
bool sunNow(float toward[3], float rgb[3]);
// the GT tone curve of the live block for one channel of exposed light (exponent on the input, result 0..1)
float tone(const Tone& t, float x);
// the probe shadow (4.3) of the live block: s the shadowLight at the point, has the probes carry one (else 1); its
// intensity (negated when the "as bright" switch is on), then the low and high contrast curve. 0..1
float shadeCurve(float s, bool has);
// the probes' light saturation (4.2) of the live block (its indirect saturation; 0 leaves it), on a probe light
void giSaturate(float c[3]);
// the characters' baked visibility (4.3 / 6.2): 1 + the character set's probe shadow intensity x (r - 1), at most 1
float charaVis(float r);
// the characters' values in force: the character set's, or the live category's when the set says so
Chara charaNow();
const std::string& charaName(); // (the chara set's name: "P_<set>", "P_<room>", "P_Default" or "")

// a category by name ("C1".."C12"); "default" or "": the room's resting light (the snapshot); -1 none
int categoryIndex(const std::string& name);
const Block* category(int index);
int categoryCount();
// the category the blend is on or heading to ("default" for the snapshot)
const std::string& target();

// probes: whether a place has a probe set of its own (remake_3d.cpp answers); used by the blend's dip
void setHasProbes(const std::function<bool(const std::string&)>& f);
// what the blend asks of the renderer this frame (read and cleared by the caller)
struct Events {
  bool probes = false; // load the probe set named probeSet now (a place switch, at the blend's middle or at once;
                       // probeSet "": back to the set's own)
  std::string probeSet;
  bool probeSub = false; // select sub set subProbeName inside the loaded set
  std::string subProbeName;
  bool ibl = false; // the image-based cubes change (names in live())
};
Events takeEvents();

// the blend's rate at u (0..1 of its frames) by ease curve `id` (0..16: 0 linear, 1-3 powers in, 4-6 powers out,
// 7-10 wobbles and bounces, 11 and 16 the cosine in-out, 12-13 it nested, 14 a sine out, 15 a cosine in); exactly 1
// from u 1 on; an id past 16 gives 0 until then
float ease(int id, float u);
// change to category `name` over `seconds` with ease `ease` (the remake's curve id, ease(); 0 linear); keepProbes:
// the call's "keep probes" mode (no place probe load on an instant change)
void toCategory(const std::string& name, float seconds, int ease, bool keepProbes = false);
// to the category of place `place`: the Nth whose place it is, N its stored state (setPlaceState)
void toPlace(const std::string& place, float seconds);
void setPlaceState(const std::string& place, int state);
// a one-shot blend toward `name` at `rate` (0..1); at 1 (and finish) it becomes the resting category
void direct(const std::string& name, float rate, bool finish = true);
// one frame: `step` game frames (60 a second)
void tick(float step);
// a blend is running
bool blending();

} // namespace rprm
