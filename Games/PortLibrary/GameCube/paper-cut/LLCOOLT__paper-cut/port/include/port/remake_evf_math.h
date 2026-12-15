#ifndef PORT_REMAKE_EVF_MATH_H
#define PORT_REMAKE_EVF_MATH_H
// The remake look's event screen filters: every formula and state rule as plain C++ (header only). The WGSL of
// port/settings/features/room_eventfilter.cpp mirrors the per-pixel parts line for line;
// tests/port/remake_evf_test.inc checks them against the worked numbers of the remake's notes. The filters, in the
// remake's draw order: EventFilter (fills over masks, at 0x80 / 0x8e / 0x8f / 0xd1 by its pass mode), then after
// the tone map the distortion, the radial blur and the feedback blur (0xb0, in that order), the monitor filter
// (0xe9, or 0x8e in its HDR mode), and OverWriteColor (0x20, its after-reflection twin at 0x5f) in the G-buffer.
// Time: the remake's logic runs at 30 Hz, one calc = 2 units of 1/60 s (33.3 ms); a "frame" in its scripts is one
// such unit (M_MSEC_TO_FRAME 0.06).
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace revfm {

struct V2 {
  float x = 0, y = 0;
};
struct V3 {
  float x = 0, y = 0, z = 0;
};
inline V2 v2(float a, float b) { return {a, b}; }
inline V3 v3(float a) { return {a, a, a}; }
inline V3 v3(float a, float b, float c) { return {a, b, c}; }
inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
inline V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline float len(V2 a) { return std::sqrt(a.x * a.x + a.y * a.y); }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline float sat(float x) { return std::clamp(x, 0.0f, 1.0f); }
inline float mix(float a, float b, float t) { return a + (b - a) * t; }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline float frac(float x) { return x - std::floor(x); }

constexpr float kPi = 3.14159265358979f;
// one unit of 1/60 s; the remake's calc is two of them (30 Hz)
constexpr float kUnitMs = 16.666666f;
constexpr float kRemakeCalcUnits = 2.0f;
constexpr float kMsecToFrame = 0.06f; // (M_MSEC_TO_FRAME: script "frames" are 1/60 s units)

// ---- script interpolation (math::intplGetValue)
inline float intplLinear(float a, float b, float t, float T) { return a + (b - a) * (t / T); }
inline float intplSin(float a, float b, float t, float T) { return a + (b - a) * (1.0f - std::cos(kPi * t / T)) * 0.5f; }
// Decel(t, T) = 1 - (1 - t/T)^2
inline float decel(float t, float T) {
  const float u = 1.0f - t / T;
  return 1.0f - u * u;
}

// ---- sRGB (the remake's piecewise curves; the grayscale shader's encode uses 0.0031308, its decode 0.04045)
inline float srgbToLinear(float x) { return x <= 0.04045f ? x / 12.92f : std::pow((x + 0.055f) / 1.055f, 2.4f); }
inline float linearToSrgb(float x) {
  return x >= 0.0031308f ? 1.055f * std::pow(std::fabs(x), 1.0f / 2.4f) - 0.055f : 12.92f * x;
}

// =====================================================================================================================
// 1. EventFilter
// =====================================================================================================================
enum Fill { kFillBrightness = 0, kFillColor = 1, kFillBg = 2, kFillMono = 3 };

struct Layer {
  float b = 0;              // brightness (log2)
  float rgb[3] = {0, 0, 0}; // colour as stored (sRGB)
  float alpha = 0;
  float fillStrength = 0;
  int fillType = kFillBrightness;
  bool fillTypeChanged = false;
};
struct DarkFrame {
  float pos[3] = {0, 0, 0};
  float radius = -1; // (-1: unused)
};
constexpr int kDarkFrames = 256;

struct EventFilter {
  bool shown = false; // (hidden by script until a BeginFilter native)
  Layer layer[2];
  int maskMode = 0, passMode = 0, drawStage = 0;
  bool noDepthTestWhenMask = false;
  int layerCount = 1;
  bool usesDark = false;
  float darkColor[3] = {0, 0, 0};
  float darkAlpha = 1;
  int darkCount = -1;
  bool dofHidden = false; // (BeginFilter: HIDE_BY_LAYER on the room's DOF until EndFilter)
  bool masks = false;     // (any model marked #h3da657f26aac11ce; EndFilter clears every one)
};

// onEvent(1) and the BeginFilter natives (show: the natives; the reset hides)
inline void filterReset(EventFilter& f, bool show) {
  for (Layer& l : f.layer) {
    l = Layer{};
  }
  f.maskMode = 0;
  f.passMode = 0;
  f.drawStage = 0;
  f.layerCount = 1;
  f.usesDark = false;
  f.darkColor[0] = f.darkColor[1] = f.darkColor[2] = 0;
  f.darkAlpha = 1;
  f.darkCount = -1;
  f.noDepthTestWhenMask = false;
  f.shown = show;
}
// BeginFilter / BeginFilter_NoPushEffect / BeginFilterKeepEffectScene (the effect push isn't drawn: no difference)
inline void beginFilter(EventFilter& f) {
  filterReset(f, true);
  f.dofHidden = true;
}
// EndFilter: hides by script, ends every mask, the DOF back; passMode NOT reset (a mode-1 filter keeps its 0x80 draw)
inline void endFilter(EventFilter& f) {
  f.shown = false;
  f.masks = false;
  f.dofHidden = false;
}
inline void filterBrightness(EventFilter& f, float b) {
  f.layer[0].b = std::clamp(b, -8.0f, 8.0f);
  f.layer[0].fillType = kFillBrightness;
}
inline void filterFillColor(EventFilter& f, int n, float r, float g, float b) {
  Layer& l = f.layer[n & 1];
  l.rgb[0] = r;
  l.rgb[1] = g;
  l.rgb[2] = b;
  l.fillType = kFillColor;
}
inline void filterFillAlpha(EventFilter& f, int n, float a) {
  Layer& l = f.layer[n & 1];
  l.alpha = a; // (no clamp)
  l.fillType = kFillColor;
}

// the draw points: the drawStage the point runs drawCore with, or -1 (no draw). 0x8e is the object's own draw (its
// hidden flag applies); the three TransferObj points don't test it
enum Point { kPt80 = 0, kPt8e, kPt8f, kPtD1 };
inline int drawStageAt(const EventFilter& f, Point p) {
  const unsigned m = unsigned(f.passMode);
  switch (p) {
  case kPt8e:
    return f.shown && (m & ~1u) != 2u ? 2 : -1;
  case kPt80:
    return m < 4u && m != 1u ? -1 : 1;
  case kPt8f:
    return m == 3u ? 0 : -1;
  case kPtD1:
    return m == 2u ? 0 : -1;
  }
  return -1;
}
// the frame buffer a pass mode draws into: false the lit buffer (HDR, before bloom and the tone map), true the shared
// one (after the tone map, LDR)
inline bool passModeLdr(int passMode) { return passMode == 2; }

// step 1: which category-13 mask elements a draw picks, by their shape's blend class
inline bool maskPicks(int passMode, int drawStage, int blendType) {
  if (passMode == 1 && drawStage == 1) {
    return blendType == 0;
  }
  if (passMode == 1 && drawStage == 2) {
    return blendType >= 1 && blendType <= 3;
  }
  return true;
}
// step 3: the categories a layer mark draws (bit c of 0x631083e8015, c < 0x2b)
inline bool layerCategory(int c) { return c >= 0 && c < 0x2b && ((0x631083e8015ull >> c) & 1ull) != 0; }

// the stencil, by name (never by an API's number)
enum class StencilOp { Keep, Zero, Replace };
enum class StencilFunc { Always, Equal };
struct Stencil {
  StencilFunc func = StencilFunc::Always;
  uint8_t ref = 0, readMask = 7, writeMask = 7;
  StencilOp fail = StencilOp::Keep, depthFail = StencilOp::Keep, pass = StencilOp::Keep;
};
inline uint8_t stencilOp(StencilOp op, uint8_t cur, uint8_t ref, uint8_t writeMask) {
  uint8_t v = cur;
  switch (op) {
  case StencilOp::Keep:
    v = cur;
    break;
  case StencilOp::Zero:
    v = 0;
    break;
  case StencilOp::Replace:
    v = ref;
    break;
  }
  return uint8_t((cur & ~writeMask) | (v & writeMask));
}
inline bool stencilTest(const Stencil& s, uint8_t cur) {
  return s.func == StencilFunc::Always || (cur & s.readMask) == (s.ref & s.readMask);
}
// a fragment of a draw with stencil s (depth off: it always passes depth): the new stencil and whether it drew
inline uint8_t stencilDraw(const Stencil& s, uint8_t cur, bool& drew) {
  drew = stencilTest(s, cur);
  return stencilOp(drew ? s.pass : s.fail, cur, s.ref, s.writeMask);
}
// step 1's mask mark: Always, Replace, ref 1, masks 7 (where a masked model is front-most)
inline Stencil maskMark() {
  Stencil s;
  s.func = StencilFunc::Always;
  s.ref = 1;
  s.pass = StencilOp::Replace;
  return s;
}
// step 3's layer mark: Always, Replace, masks 6, ref = layerId x 2
inline Stencil layerMark(int layerId) {
  Stencil s;
  s.func = StencilFunc::Always;
  s.ref = uint8_t(layerId * 2);
  s.readMask = s.writeMask = 6;
  s.pass = StencilOp::Replace;
  return s;
}
// step 5's fill test for layer i of n: Equal, masks 7, ref = (maskMode == 1 ? 1 : 0) OR the accumulated i x 2; every
// op Keep for all but the last layer, which zeroes (one layer: Zero). acc carries the OR over the layers
inline Stencil fillTest(int maskMode, int layerCount, int i, uint8_t& acc) {
  Stencil s;
  s.func = StencilFunc::Equal;
  if (i == 0) {
    acc = uint8_t(maskMode == 1 ? 1 : 0);
  }
  acc = uint8_t(acc | uint8_t(i * 2));
  s.ref = layerCount == 1 ? uint8_t(maskMode == 1 ? 1 : 0) : acc;
  const StencilOp op = layerCount == 1 || i == layerCount - 1 ? StencilOp::Zero : StencilOp::Keep;
  s.fail = s.depthFail = s.pass = op;
  return s;
}

// calc: the constants of one layer (params.rgb, params.w; FILL_BG's alpha goes to layerAlphas, given as w here)
struct LayerParams {
  V3 rgb;
  float w = 0;
};
inline LayerParams layerParams(const Layer& l) {
  LayerParams p;
  switch (l.fillType) {
  case kFillBrightness:
    p.w = std::exp2(l.b);
    break;
  case kFillColor:
    p.rgb = v3(srgbToLinear(l.rgb[0]), srgbToLinear(l.rgb[1]), srgbToLinear(l.rgb[2]));
    p.w = l.alpha;
    break;
  case kFillBg:
    p.w = l.alpha;
    break;
  case kFillMono:
    p.w = l.fillStrength;
    break;
  }
  return p;
}

// filter/brightness with the multiply blend: frame x 2^b
inline V3 brightnessPixel(V3 frame, float k) { return frame * k; }
// filter/event_color with preset 1 on the lit targets, as the remake writes them (E the exposure 2^bias: the fill is
// divided by it, the tone map's x E brings back the authored colour). t1's blue is the bloom mask
struct ColorOut {
  V3 t0, t1;
  float t1a = 0;
};
inline ColorOut eventColorLit(V3 t0, V3 t1, V3 cLin, float a, float E) {
  ColorOut o;
  o.t0 = mix(t0, cLin * (1.0f / E), a);
  o.t1 = mix(t1, v3(0, 0, 1), a);
  o.t1a = a;
  return o;
}
// the same on our HDR frame, which is already exposed (x E): mix(frame, cLin, a) == E x the remake's t0
inline V3 eventColorExposed(V3 frame, V3 cLin, float a) { return mix(frame, cLin, a); }
// the bloom mask under a fill of alpha a (the bright pass scales its source by 1 - it)
inline float bloomMaskAfterFill(float m, float a) { return mix(m, 1.0f, a); }
// filter/grayscale: the luma of the encoded channels, decoded, mixed in by w
inline V3 grayscalePixel(V3 x, float w) {
  const float sr = linearToSrgb(x.x), sg = linearToSrgb(x.y), sb = linearToSrgb(x.z);
  const float y = 0.2126f * sr + 0.7152f * sg + 0.0722f * sb;
  const float L = y >= 0.04045f ? std::pow((y + 0.055f) / 1.055f, 2.4f) : y / 12.92f;
  return mix(x, v3(L), w);
}
// filter/darkness_frame: 0 inside any sphere (world point P), else 1
inline float darkVis(V3 P, const DarkFrame* fr, int n) {
  float vis = 1.0f;
  for (int k = 0; k < n; k++) {
    const V3 c = v3(fr[k].pos[0], fr[k].pos[1], fr[k].pos[2]);
    const float d = len(P - c);
    const bool out = fr[k].radius <= d || std::isnan(fr[k].radius) || std::isnan(d);
    vis = std::min(vis, out ? 1.0f : 0.0f);
  }
  return vis;
}
// the scripts' ramps
// gor_01 starstone_white_end: t += the step each calc, capped at 60; alpha LINEAR 1 -> 0 over 60 units
inline float starWhiteAlpha(float tUnits) { return intplLinear(1.0f, 0.0f, std::min(tUnits, 60.0f), 60.0f); }
// gon_10 bgScroll: k from the camera eye's y; FilterBrightness(GON_10_BG_BRIGHTNESS x k)
inline float gon10K(float eyeY) { return sat((eyeY - 27.56f) / 89.94f); }
constexpr float kGon10Brightness = -5.5f;

// =====================================================================================================================
// 2. EventRadialBlurFilter (0xb0, the shared buffer: tone-mapped, linear 0..1)
// =====================================================================================================================
struct Radial {
  bool shown = false;
  float cx = 0.5f, cy = 0.5f, alpha = 0.8f, radius = 0.3f;
  int sampling = 8;
};
inline void radialEnable(Radial& r) {
  r = Radial{};
  r.shown = true;
}
inline void radialDisable(Radial& r) { r.shown = false; }
// tap k (0 .. N-1) of pixel uv toward centre c: uv - k s d = c + d (1 - k s), s = |d| R / N
inline V2 radialTap(V2 uv, V2 c, float R, int N, int k) {
  const V2 d = uv - c;
  const float s = len(d) * R / float(N);
  return uv - d * (float(k) * s);
}
// the N-tap mean (fetch: a bilinear, clamped rgb fetch at a uv)
template <class F>
inline V3 radialBlur(V2 uv, V2 c, float R, int N, F fetch) {
  V3 sum;
  for (int k = 0; k < N; k++) {
    sum = sum + fetch(radialTap(uv, c, R, N, k));
  }
  return sum * (1.0f / float(N));
}
// preset 1: frame <- A blur + (1 - A) frame
inline V3 radialComposite(V3 blur, V3 frame, float A) { return blur * A + frame * (1.0f - A); }
// helper::global_evt::EventBattleRadialBlur's ramp: radius x Decel(t, 1300) set before each next_frame
constexpr float kBattleBlurMs = 1300.0f;
constexpr float kBattleBlurRadius = 0.7f;
constexpr float kBattleBlurWaitMs = 900.0f; // (the wrapper returns 900 ms into the ramp)
inline float battleBlurRadius(float tMs, float radius = kBattleBlurRadius) { return radius * decel(tMs, kBattleBlurMs); }
// usu_00 / muj_01 sekai_yami_evt_radial_blur_once(333.3, LINEAR, 0.5): radius 0.5 x (1 - f / 20) on unit f
constexpr float kPulseMs = 333.3f;
constexpr float kPulseRadius = 0.5f;
inline float pulseRadius(float tMs) { return tMs >= kPulseMs ? 0.0f : intplLinear(kPulseRadius, 0.0f, tMs, kPulseMs); }

// =====================================================================================================================
// 3. EventFeedbackBlurFilter (0xb0, after the radial blur)
// =====================================================================================================================
struct Feedback {
  int msec = 0;
  int mode = 0; // 0 continuous, 1 once
  float elapsed = 0;
  bool active = false, captured = false, starting = false;
};
// envBlurOn(msec) (mode 0) / envBlurOnceOn(msec) (mode 1): the first call
inline void feedbackOn(Feedback& f, int msec, int mode) {
  f.msec = msec;
  f.mode = mode;
  f.elapsed = 0;
  f.active = true;
  f.starting = true;
  f.captured = false;
}
inline void feedbackStop(Feedback& f) { f.active = false; }
// calc: elapsed grows by the field timer's rate x 16.666666 while active and captured (the field rate is the root
// step, 2 units at the remake's cadence, x the field time step scale; never frozen for events or the menu)
inline void feedbackCalc(Feedback& f, float stepUnits, float scale = 1.0f) {
  if (!f.active || !f.captured || f.msec == 0) {
    return;
  }
  f.elapsed += stepUnits * scale * kUnitMs;
}
// the blend's alpha (the rate)
inline float feedbackRate(const Feedback& f) {
  if (f.msec == 0) {
    return 160.0f / 255.0f;
  }
  const float t = sat(f.elapsed / float(f.msec));
  if (f.mode == 1) {
    return 1.0f - t;
  }
  const float t2 = t * t, t4 = t2 * t2;
  return 0.8f * (1.0f - t4 * t4);
}
// the native's later calls: it finishes (hides the filter) once elapsed reaches msec (never for msec 0)
inline bool feedbackDone(const Feedback& f) { return f.msec >= 1 && f.elapsed >= float(f.msec); }
// draw: blend first (if captured, with the previous capture), then capture (if starting)
struct FeedbackDraw {
  bool blend = false, capture = false;
  float rate = 0;
};
inline FeedbackDraw feedbackDraw(Feedback& f) {
  FeedbackDraw d;
  if (!f.active) {
    return d;
  }
  d.blend = f.captured;
  d.rate = feedbackRate(f);
  d.capture = f.starting;
  if (f.starting) {
    if (f.mode == 1) {
      f.starting = false;
    }
    f.captured = true;
  }
  return d;
}
inline V3 feedbackBlend(V3 capture, V3 frame, float rate) { return capture * rate + frame * (1.0f - rate); }

// =====================================================================================================================
// 4. EventDistortionFilter (0xb0, first)
// =====================================================================================================================
struct Distortion {
  bool shown = false;
  bool saveForEvent = false;
  bool ignoreRadiusEnable = false; // (inverted: false = no radius)
  float innerRadius = 0, outerRadius = 0.01f;
  float amplitude = 0, intensity = 1.0f, speed = 0;
  int angleDeg = 0;
  float cycleU = 0, cycleV = 0;
  bool clipYZ = false;
  float clipPosZ = 0, clipPosY = 0, basePosZ = 0, maxPosZ = 0, amplitudeMax = 0;
};
// it draws only with |amplitude x intensity| >= FLT_EPSILON (the base amplitude only)
inline bool distortionDraws(const Distortion& d) {
  return d.shown && std::fabs(d.amplitude * d.intensity) >= 1.1920929e-7f;
}
struct DistortionConsts {
  float c[4][4] = {};
};
// calc (radius off: centre (-1, -1), inner 0, inverse range 1; the screen centre is unused in shipped data)
inline DistortionConsts distortionConsts(const Distortion& d, float centreU = -1, float centreV = -1) {
  DistortionConsts k;
  if (d.ignoreRadiusEnable) {
    k.c[0][0] = centreU;
    k.c[0][1] = centreV;
    k.c[0][2] = d.innerRadius;
    k.c[0][3] = 1.0f / (d.outerRadius - d.innerRadius);
  } else {
    k.c[0][0] = -1;
    k.c[0][1] = -1;
    k.c[0][2] = 0;
    k.c[0][3] = 1;
  }
  const float amp = d.amplitude * d.intensity;
  k.c[1][0] = d.cycleU;
  k.c[1][1] = d.cycleV;
  k.c[1][2] = d.speed;
  k.c[1][3] = amp;
  const float ampMaxEff = d.basePosZ != d.maxPosZ ? d.amplitudeMax : d.amplitude;
  k.c[2][0] = float(d.angleDeg) * kPi / 180.0f;
  k.c[2][1] = d.basePosZ;
  k.c[2][2] = d.maxPosZ;
  k.c[2][3] = ampMaxEff * d.intensity;
  k.c[3][0] = d.clipPosY;
  k.c[3][1] = d.clipPosZ;
  k.c[3][2] = 1.0f;
  k.c[3][3] = 1.0f;
  return k;
}
// speed x T, the time term of the phase: reduced modulo 2 pi on the CPU in double (the remake's fp32 phase at
// T ~ 86400 s is quantised; the notes allow the reduction)
inline float speedTime(double speed, double T) {
  const double twoPi = 6.283185307179586;
  double v = std::fmod(speed * T, twoPi);
  if (v < 0) {
    v += twoPi;
  }
  return float(v);
}
// the falloff from the centre (1 everywhere with the radius off)
inline float distortionFalloff(V2 uv, float cx, float cy, float inner, float invRange) {
  return sat((len(uv - v2(cx, cy)) - inner) * invRange);
}
// v0 (clipYZ off): the sample position
inline V2 distortV0(V2 uv, float cycleU, float cycleV, float speedT, float amp, float angleRad, float f) {
  const float phase = 2.0f * kPi * uv.x * cycleU - 2.0f * kPi * uv.y * cycleV + speedT;
  const float A = std::sin(phase) * amp * f;
  return uv + v2(std::cos(angleRad), std::sin(angleRad)) * A;
}
// v1 (clipYZ on): the offset D from the world point P (masks and the depth-gather re-test are the shader's)
inline V2 distortV1(V3 P, float cycleU, float cycleV, float sx, float sy, float speedT, float amp, float ampMaxEff,
                    float basePosZ, float maxPosZ, float angleRad, float f, float clipPosY, float clipPosZ) {
  const float maskY = P.y <= clipPosY ? 1.0f : 0.0f;
  const float maskZ = P.z <= clipPosZ ? 1.0f : 0.0f;
  const float phase = 2.0f * kPi * frac(P.x * sx) * cycleU - 2.0f * kPi * frac(P.y * sy) * cycleV + speedT;
  const float t = sat((P.z - basePosZ) / (maxPosZ - basePosZ));
  const float s = t * t * (3.0f - 2.0f * t);
  const float ampEff = amp + s * (ampMaxEff - amp);
  const float A = std::sin(phase) * ampEff * f * maskY * maskZ;
  return v2(std::cos(angleRad), std::sin(angleRad)) * A;
}

// =====================================================================================================================
// 5. EventMonitorFilter (0xe9; 0x8e in its HDR mode)
// =====================================================================================================================
struct Monitor {
  bool shown = false, hdr = false;
  bool caOn = false;
  float ca[4] = {0.0012f, 0.0012f, 0, 0};
  bool satOn = true;
  float saturation = 1.25f;
  bool valOn = true;
  float value = 0.9f;
  bool blurOn = false;
  float blurAlpha = 0.8f;
  bool history = false;
  bool scanOn = true;
  float scanAlpha = 0.025f, scanCount = 1000.0f, scanSpeed = 0.4f;
  bool noiseOn = true;
  float noiseAlpha = -0.05f;
  bool barOn = false;
  float barAlpha = 1.0f;
  bool scrollOn = false;
  float scrollSpeed = 2.5f, scrollThreshold = 0.8f, scrollTime = 5.0f;
  bool curveOn = true;
  float curveRate = 0.025f;
  float scrollElapsed = 0;
};
// the constants calc writes (the neutral value of each effect that is off)
struct MonitorConsts {
  float ca[4];
  float blurAlpha, saturation, value, scanAlpha;
  float scanCount, scanSpeed, noiseAlpha, barAlpha;
  float scrollSpeed, scrollTime, scrollThreshold, curveRate;
  float scrollElapsed;
};
inline MonitorConsts monitorConsts(const Monitor& m) {
  MonitorConsts k{};
  for (int i = 0; i < 4; i++) {
    k.ca[i] = m.caOn ? m.ca[i] : 0.0f;
  }
  k.blurAlpha = m.blurOn && m.history ? m.blurAlpha : 0.0f;
  k.saturation = m.satOn ? m.saturation : 1.0f;
  k.value = m.valOn ? m.value : 1.0f;
  k.scanAlpha = m.scanOn ? m.scanAlpha : 0.0f;
  k.scanCount = m.scanOn ? m.scanCount : 0.0f;
  k.scanSpeed = m.scanOn ? m.scanSpeed : 0.0f;
  k.noiseAlpha = m.noiseOn ? m.noiseAlpha : 0.0f;
  k.barAlpha = m.barOn ? m.barAlpha : 0.0f;
  k.scrollSpeed = m.scrollOn ? m.scrollSpeed : 0.0f;
  k.scrollTime = m.scrollOn ? m.scrollTime : 1.0f;
  k.scrollThreshold = m.scrollOn ? m.scrollThreshold : 0.0f;
  k.curveRate = m.curveOn ? m.curveRate : 0.0f;
  k.scrollElapsed = m.scrollElapsed;
  return k;
}
// scrollElapsed += the field rate x 0.0167 per calc, wrapping at 86400
inline void monitorCalc(Monitor& m, float stepUnits, float scale = 1.0f) {
  m.scrollElapsed += stepUnits * scale * 0.0167f;
  if (m.scrollElapsed >= 86400.0f) {
    m.scrollElapsed -= 86400.0f;
  }
}
inline float monitorRollPulse(float E, float scrollTime, float threshold) {
  return std::sin(2.0f * kPi * E / scrollTime) >= threshold ? 1.0f : 0.0f;
}
// HSV with V = max, S = (max - min) / max (0 at max 0), the standard hue; back by the sector formulas, no clamp
inline V3 rgbToHsv(V3 c) {
  const float mx = std::max(c.x, std::max(c.y, c.z));
  const float mn = std::min(c.x, std::min(c.y, c.z));
  const float d = mx - mn;
  float h = 0;
  if (d > 0) {
    if (mx == c.x) {
      h = (c.y - c.z) / d;
      if (h < 0) {
        h += 6.0f;
      }
    } else if (mx == c.y) {
      h = (c.z - c.x) / d + 2.0f;
    } else {
      h = (c.x - c.y) / d + 4.0f;
    }
  }
  return v3(h / 6.0f, mx > 0 ? d / mx : 0.0f, mx);
}
inline V3 hsvToRgb(V3 hsv) {
  const float h6 = hsv.x * 6.0f;
  const float i = std::floor(h6);
  const float f = h6 - i;
  const float s = hsv.y, v = hsv.z;
  const float p = v * (1.0f - s), q = v * (1.0f - s * f), t = v * (1.0f - s * (1.0f - f));
  switch (int(i) % 6) {
  case 0:
    return v3(v, t, p);
  case 1:
    return v3(q, v, p);
  case 2:
    return v3(p, v, t);
  case 3:
    return v3(p, q, v);
  case 4:
    return v3(t, p, v);
  default:
    return v3(v, p, q);
  }
}
// the noise hash on the unwarped uv (any hash of the same distribution is fine)
inline float monitorNoise(V2 uv, float T) { return frac(std::sin(T * (12.9898f * uv.x + 78.233f * uv.y)) * 43758.5469f); }
// one pixel: fetch(u, v) the source's rgb (repeat-wrapped), hist the previous output at the unwarped uv, n the noise
template <class F>
inline V3 monitorPixel(V2 uv, float T, const MonitorConsts& k, F fetch, V3 hist, float n) {
  const float E = k.scrollElapsed;
  const float P = monitorRollPulse(E, k.scrollTime, k.scrollThreshold);
  const float a = k.curveRate * (1.0f - std::sin(kPi * uv.x));
  const float b = k.curveRate * (1.0f - std::sin(kPi * uv.y));
  const float v1 = uv.y + a * (2.0f * uv.y - 1.0f);
  const float u1 = uv.x + b * (2.0f * uv.x - 1.0f);
  const float v2 = v1 - P * E * k.scrollSpeed;
  const V3 gb = fetch(revfm::v2(u1, v2));
  const V3 r = fetch(revfm::v2(u1 + k.ca[0], v2 + k.ca[1]));
  V3 col = v3(r.x, gb.y, gb.z);
  V3 hsv = rgbToHsv(col);
  hsv.y *= k.saturation;
  hsv.z *= k.value;
  col = hsvToRgb(hsv);
  // (frac of the time term first: the same value, fp32 kept at the pixel's scale)
  const float phi = frac(v2 + frac(T * k.scanSpeed)) * k.scanCount;
  col = col + v3(std::cos(phi), std::sin(phi), std::cos(phi)) * k.scanAlpha;
  col = col + v3(k.noiseAlpha * n);
  return col + (hist - col) * k.blurAlpha;
}

// =====================================================================================================================
// 6. OverWriteColor (0x20) and AR_OverWriteColor (0x5f)
// =====================================================================================================================
// the colour fill (blend type 0) over the G-buffer with CoreBlend: t0 rgb and alpha, t1's blue (emission)
struct OwcFillOut {
  V3 t0;
  float t0a = 0, t1b = 0;
};
inline OwcFillOut owcFill(V3 t0, float t0a, float t1b, V3 albedo, float alpha, float emission, float emissionAlpha) {
  OwcFillOut o;
  o.t0 = mix(t0, albedo, alpha);
  o.t0a = alpha + t0a * (1.0f - alpha);
  o.t1b = mix(t1b, 0.1f * emission, emissionAlpha);
  return o;
}
// chr::SetAlbedoAndEmission: emission < 0 keeps the stored one and sets emissionAlpha 0
struct OwcComponent {
  bool enable = false, toTargetNode = false;
  int blendType = 0;
  V3 albedo = v3(1);
  float alpha = 0, emission = 0, emissionAlpha = 1;
};
inline void owcSetAlbedoAndEmission(OwcComponent& c, V3 albedo, float alpha, float emission, float emissionAlpha = 1) {
  c.enable = true;
  c.albedo = albedo;
  c.alpha = alpha;
  if (emission >= 0) {
    c.emission = emission;
    c.emissionAlpha = emissionAlpha;
  } else {
    c.emissionAlpha = 0;
  }
}
// the wave plane's direction from azimuth and altitude (degrees)
inline V3 owcDirection(float azDeg, float altDeg) {
  const float az = azDeg * kPi / 180.0f, alt = altDeg * kPi / 180.0f;
  const V3 d = v3(-std::sin(az) * std::cos(alt), -std::sin(alt), std::cos(az) * std::cos(alt));
  const float l = len(d);
  return l > 0 ? d * (1.0f / l) : d;
}
inline float owcHash(float k) { return frac(std::sin(12.9898f * k + 39.1165009f) * 43758.5469f); }
inline float owcG(float x) { return x * (1.0f - 3.0f * x * x + 2.0f * std::fabs(x) * x * x); }
inline float owcNoise(float u) {
  const float i = std::floor(u);
  const float f = u - i;
  return mix(owcG(f) * (2.0f * owcHash(i) - 1.0f), owcG(f - 1.0f) * (2.0f * owcHash(i + 1.0f) - 1.0f), f);
}
struct OwcWave {
  V3 position;           // (+ the seed offset)
  float width = 0, power = 1;
  V3 D = v3(0, 0, 1);
  float frequency = 1, amplitude = 0, speed = 0, offset = 0;
  bool axisZ = false, fill = false;
};
// the wave's alpha at world point P (T the time of day); decalMask < 0: none (blend type 2, or no decal)
inline float owcWaveAlpha(const OwcWave& w, V3 P, float T, float decalMask = -1) {
  if (w.fill) {
    return 1.0f;
  }
  const V3 O = w.position + w.D * w.offset;
  const float ax = w.axisZ ? 1.0f : 0.0f;
  const float dxz = std::sqrt(w.D.x * w.D.x + w.D.z * w.D.z);
  const float side = dxz > 0 ? (w.D.x * (P.z - O.z) - w.D.z * (P.x - O.x)) / dxz : 0.0f;
  float u = ax * (P.y - O.y) + (1.0f - ax) * side;
  u = u * w.frequency + w.speed * T;
  const float N = owcNoise(u) * w.amplitude;
  const V3 Pp = P + w.D * N;
  const float t = dot(Pp - O, w.D);
  float a = 0;
  if (t < 0) {
    const float c = sat(std::fabs(t) / (w.width + 0.00001f));
    a = 1.0f - std::pow(1.0f - c, w.power);
  }
  if (decalMask >= 0.001f) {
    a = sat((decalMask - 0.48f) / 0.52f);
  }
  return a;
}
// ExBlend on t0: rgb only (the baked occlusion in t0.a kept)
inline V3 owcWaveBlend(V3 t0, V3 tex, float a) { return mix(t0, tex, a); }
// an owc_mask decal's LDR alpha: 1 - a (1 - L), L the decal texel's luma
inline float owcDecalMask(float a, V3 texel) {
  const float L = 0.298912f * texel.x + 0.586611f * texel.y + 0.114478f * texel.z;
  return 1.0f - a * (1.0f - L);
}

} // namespace revfm

#endif
