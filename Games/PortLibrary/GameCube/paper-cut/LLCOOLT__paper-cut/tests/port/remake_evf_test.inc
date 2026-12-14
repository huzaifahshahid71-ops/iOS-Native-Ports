// The remake look's event screen filters (port/include/port/remake_evf_math.h) against the worked numbers of the
// remake's notes, nothing else. #included by remake_deferred_test.cpp inside its anonymous namespace (after near()
// and yes()); main() calls test_evf().
#include "port/remake_evf_math.h"

static void test_evf() {
  using namespace revfm;
  // (the deferred path's test brings rdm's names in at file scope: these win inside this function)
  using revfm::dot;
  using revfm::len;
  using revfm::mix;
  using revfm::sat;
  using revfm::V3;
  using revfm::v3;
  // ---- EventFilter: gor_01 starstone_white_end, frame 30 of 60 (pass mode 0, mask mode 1, one layer)
  EventFilter f;
  beginFilter(f);
  f.maskMode = 1;
  filterFillColor(f, 0, 1, 1, 1);
  filterFillAlpha(f, 0, starWhiteAlpha(30.0f));
  near("evf 1.10 alpha at 30 of 60", f.layer[0].alpha, 0.5, 1e-6);
  const LayerParams lp = layerParams(f.layer[0]);
  near("evf 1.10 params r", lp.rgb.x, 1.0, 1e-6);
  near("evf 1.10 params w", lp.w, 0.5, 1e-6);
  // the white fade takes 1000 ms at the remake's cadence: get_frame_count is 2 per calc, 30 calcs of 33.3 ms
  near("evf time white_end 30 calcs", starWhiteAlpha(30 * kRemakeCalcUnits), 0.0, 1e-6);
  yes("evf 1.2 0x80 idle in mode 0", drawStageAt(f, kPt80) == -1);
  yes("evf 1.2 0x8e stage 2 in mode 0", drawStageAt(f, kPt8e) == 2);
  yes("evf 1.2 0x8f idle in mode 0", drawStageAt(f, kPt8f) == -1 && drawStageAt(f, kPtD1) == -1);
  {
    // mode 1 draws twice (opaque masks at 0x80, translucent at 0x8e); modes >= 4 at both; 2 at 0xd1; 3 at 0x8f
    EventFilter g;
    beginFilter(g);
    g.passMode = 1;
    yes("evf 1.11 mode 1 at 0x80 and 0x8e", drawStageAt(g, kPt80) == 1 && drawStageAt(g, kPt8e) == 2);
    yes("evf 1.4 mode-1 masks", maskPicks(1, 1, 0) && !maskPicks(1, 1, 2) && maskPicks(1, 2, 3) && !maskPicks(1, 2, 0));
    g.passMode = 4;
    yes("evf 1.11 mode 4 at both", drawStageAt(g, kPt80) == 1 && drawStageAt(g, kPt8e) == 2);
    g.passMode = 2;
    yes("evf 1.2 mode 2 at 0xd1 only", drawStageAt(g, kPtD1) == 0 && drawStageAt(g, kPt8e) == -1 &&
                                          drawStageAt(g, kPt80) == -1 && passModeLdr(2));
    g.passMode = 3;
    yes("evf 1.2 mode 3 at 0x8f only", drawStageAt(g, kPt8f) == 0 && drawStageAt(g, kPt8e) == -1);
    // EndFilter hides 0x8e but not the TransferObj points (passMode kept)
    g.passMode = 1;
    endFilter(g);
    yes("evf 1.2 hidden 0x8e, 0x80 still", drawStageAt(g, kPt8e) == -1 && drawStageAt(g, kPt80) == 1);
  }
  // 1.10's stone pixel: HDR t0 (0.20, 0.15, 0.05), t1 (0, 0, 0, 1), E = 1.41421
  const float E = 1.41421f;
  const ColorOut co = eventColorLit(v3(0.20f, 0.15f, 0.05f), v3(0, 0, 0), lp.rgb, lp.w, E);
  near("evf 1.10 t0 r", co.t0.x, 0.45355, 5e-5);
  near("evf 1.10 t0 g", co.t0.y, 0.42855, 5e-5);
  near("evf 1.10 t0 b", co.t0.z, 0.37855, 5e-5);
  near("evf 1.10 t1 b", co.t1.z, 0.5, 1e-6);
  near("evf 1.10 t1 a", co.t1a, 0.5, 1e-6);
  near("evf 1.10 after x E r", co.t0.x * E, 0.6414, 5e-4);
  near("evf 1.10 after x E g", co.t0.y * E, 0.6061, 5e-4);
  near("evf 1.10 after x E b", co.t0.z * E, 0.5354, 5e-4);
  // our HDR frame is already exposed: the same pixel there
  const V3 ex = eventColorExposed(v3(0.20f, 0.15f, 0.05f) * E, lp.rgb, lp.w);
  near("evf 1.10 exposed frame r", ex.x, 0.6414, 5e-4);
  near("evf 1.10 exposed frame b", ex.z, 0.5354, 5e-4);
  near("evf 1.10 bloom source x 0.5", 1.0f - bloomMaskAfterFill(0.0f, 0.5f), 0.5, 1e-6);
  // the stencil (by name): step 1 marks the stone 1; step 5 (one layer, ref 1, every op Zero) fills it and clears
  // every pixel's low bits, the non-stone ones unfilled (the ops decoded). Low bits are 0 before step 1
  {
    bool drew = false;
    const uint8_t stone = stencilDraw(maskMark(), 0x80, drew); // (high bits kept: 0x80 static)
    yes("evf 1.6 mask mark", drew && stone == 0x81);
    uint8_t acc = 0;
    const Stencil t = fillTest(1, 1, 0, acc);
    yes("evf stencil one layer ops Zero", t.fail == StencilOp::Zero && t.depthFail == StencilOp::Zero &&
                                        t.pass == StencilOp::Zero && t.ref == 1 && t.readMask == 7);
    const uint8_t s1 = stencilDraw(t, stone, drew);
    yes("evf stencil stone filled, bits cleared", drew && s1 == 0x80);
    const uint8_t s2 = stencilDraw(t, 0x80, drew);
    yes("evf stencil non-stone unfilled, bits cleared", !drew && s2 == 0x80);
    const uint8_t s3 = stencilDraw(t, 0x83, drew);
    yes("evf stencil leaked bits zeroed too", !drew && s3 == 0x80);
    // several layers: Keep for all but the last (Zero); ref (maskMode 1) OR i x 2 accumulated
    const Stencil a0 = fillTest(1, 2, 0, acc);
    const Stencil a1 = fillTest(1, 2, 1, acc);
    yes("evf stencil two layers", a0.pass == StencilOp::Keep && a0.ref == 1 && a1.pass == StencilOp::Zero && a1.ref == 3);
    yes("evf 1.6 layer mark ref", layerMark(1).ref == 2 && layerMark(1).writeMask == 6);
    yes("evf 1.6 layer categories", layerCategory(0) && layerCategory(15) && layerCategory(42) && !layerCategory(1) &&
                                       !layerCategory(13) && !layerCategory(43));
  }
  // brightness: gon_10 with k = 0.5: b -2.75, factor 0.14865; a cloud pixel (0.40, 0.50, 0.60)
  {
    EventFilter g;
    beginFilter(g);
    filterBrightness(g, kGon10Brightness * 0.5f);
    const LayerParams bp = layerParams(g.layer[0]);
    near("evf 1.10 gon_10 factor", bp.w, 0.14865, 5e-6);
    const V3 px = brightnessPixel(v3(0.40f, 0.50f, 0.60f), bp.w);
    near("evf 1.10 gon_10 r", px.x, 0.05946, 5e-6);
    near("evf 1.10 gon_10 g", px.y, 0.07433, 5e-6);
    near("evf 1.10 gon_10 b", px.z, 0.08919, 5e-6);
    filterBrightness(g, -20.0f);
    near("evf 1.4 brightness clamp", g.layer[0].b, -8.0, 1e-6);
  }
  // grayscale: w 0 leaves the frozen frame
  {
    const V3 x = grayscalePixel(v3(0.3f, 0.6f, 0.1f), 0.0f);
    yes("evf 1.7 grayscale w 0", x.x == 0.3f && x.y == 0.6f && x.z == 0.1f);
  }

  // ---- radial blur (N 8, A 0.8): the helper at t = 650 ms
  near("evf 2.6 R at 650", battleBlurRadius(650.0f), 0.525, 1e-6);
  {
    const V2 t7 = radialTap(v2(1.0f, 0.5f), v2(0.5f, 0.5f), 0.525f, 8, 7);
    near("evf 2.6 tap 7 x", t7.x, 0.8852, 5e-5);
    near("evf 2.6 streak", 1.0f - t7.x, 0.115, 5e-4);
    yes("evf 2.4 tap 0 is the pixel", radialTap(v2(1.0f, 0.5f), v2(0.5f, 0.5f), 0.525f, 8, 0).x == 1.0f);
    // the helper ramp at the remake's 30 Hz: radius set on t = 0, 33.3, ... while t < 1300 (about 39 frames)
    int frames = 0;
    float last = 0;
    for (float t = 0; t < kBattleBlurMs; t += kRemakeCalcUnits * kUnitMs) {
      last = battleBlurRadius(t);
      frames++;
    }
    yes("evf ramp the ramp's 39 frames", frames == 39);
    near("evf ramp last radius", last, 0.7 * (1.0 - std::pow(1.0 - 38 * 33.333332 / 1300.0, 2.0)), 1e-5);
    // the usu_00 pulse at f = 0 (R 0.5), pixel (0.8, 0.4), c (0.5, 0.5): tap 7 at (0.7585, 0.4138)
    near("evf 2.6 pulse R", pulseRadius(0.0f), 0.5, 1e-6);
    near("evf 2.5 pulse end", pulseRadius(kPulseMs), 0.0, 1e-6);
    const V2 p7 = radialTap(v2(0.8f, 0.4f), v2(0.5f, 0.5f), 0.5f, 8, 7);
    near("evf 2.6 pulse tap 7 u", p7.x, 0.7585, 5e-5);
    near("evf 2.6 pulse tap 7 v", p7.y, 0.4138, 5e-5);
    // output = 0.8 x the tap mean + 0.2 x the frame
    const V3 c = radialComposite(v3(1.0f), v3(0.0f), 0.8f);
    near("evf 2.6 composite", c.x, 0.8, 1e-6);
  }

  // ---- feedback blur: mri_01 envBlurOn(300); the step is 2 units (33.3 ms) per calc, so t = j / 9, ending at j 9
  {
    Feedback fb;
    feedbackOn(fb, 300, 0);
    FeedbackDraw d = feedbackDraw(fb); // (the call frame: no blend, the capture taken)
    yes("evf 3.4 call frame", !d.blend && d.capture && fb.captured);
    int j = 0;
    while (!feedbackDone(fb) && j < 100) {
      feedbackCalc(fb, kRemakeCalcUnits);
      j++;
      near("evf time t = j / 9", fb.elapsed / 300.0f, double(j) / 9.0, 1e-5);
      d = feedbackDraw(fb);
      yes("evf 3.4 continuous blends and recaptures", d.blend && d.capture);
    }
    yes("evf time ends at j 9", j == 9);
    // the rate curve itself (the worked example's t values, at 60 units a second)
    Feedback r;
    r.msec = 18;
    r.mode = 0;
    r.elapsed = 1;
    near("evf 3.7 rate t 1/18", feedbackRate(r), 0.800, 5e-4);
    r.elapsed = 9;
    near("evf 3.7 rate t 9/18", feedbackRate(r), 0.797, 5e-4);
    r.elapsed = 12;
    near("evf 3.7 rate t 12/18", feedbackRate(r), 0.769, 5e-4);
    r.elapsed = 15;
    near("evf 3.7 rate t 15/18", feedbackRate(r), 0.614, 5e-4);
    r.elapsed = 17;
    near("evf 3.7 rate t 17/18", feedbackRate(r), 0.294, 5e-4);
    r.msec = 0;
    near("evf 3.3 msec 0 rate", feedbackRate(r), 0.627451, 5e-6);
    // the trail of a bright pixel moving off black: 0.8, 0.64, 0.51
    V3 out = v3(1.0f);
    out = feedbackBlend(out, v3(0.0f), 0.8f);
    near("evf 3.7 trail 1", out.x, 0.8, 1e-6);
    out = feedbackBlend(out, v3(0.0f), 0.8f);
    near("evf 3.7 trail 2", out.x, 0.64, 1e-6);
    out = feedbackBlend(out, v3(0.0f), 0.8f);
    near("evf 3.7 trail 3", out.x, 0.512, 1e-6);
    // once mode, ElderTalkSub 600 ms (18 calcs at 30 Hz): frozen at 0, half at 300 ms, live at 600
    Feedback o;
    feedbackOn(o, 600, 1);
    d = feedbackDraw(o);
    yes("evf 3.4 once: captured, no more captures", d.capture && !o.starting && o.captured);
    near("evf 3.7 once r at 0", feedbackRate(o), 1.0, 1e-6);
    for (int k = 0; k < 9; k++) {
      feedbackCalc(o, kRemakeCalcUnits);
    }
    near("evf 3.7 once r at 300 ms", feedbackRate(o), 0.5, 1e-5);
    d = feedbackDraw(o);
    yes("evf 3.4 once: blend only", d.blend && !d.capture);
    for (int k = 0; k < 9; k++) {
      feedbackCalc(o, kRemakeCalcUnits);
    }
    near("evf 3.7 once r at 600 ms", feedbackRate(o), 0.0, 1e-5);
    yes("evf 3.2 once ends", feedbackDone(o));
    // msec 0 never ends by itself
    Feedback z;
    feedbackOn(z, 0, 0);
    feedbackDraw(z);
    feedbackCalc(z, 2.0f);
    yes("evf 3.2 msec 0 needs envBlurStop", !feedbackDone(z) && z.elapsed == 0.0f);
  }

  // ---- distortion
  {
    // A: jon/tik Idouya (v0) at the ramp peak: amp 0.08, cycle (0, 8), speed 10, angle 0, T 3600, pixel (0.30, 0.25)
    const float sT = speedTime(10.0, 3600.0);
    const V2 q = distortV0(v2(0.30f, 0.25f), 0.0f, 8.0f, sT, 0.08f, 0.0f, 1.0f);
    near("evf 4.8 A u'", q.x, 0.262365, 2e-5);
    near("evf 4.8 A v'", q.y, 0.25, 1e-6);
    // B: kpa_03 (v1): world (10.25, 20.5, -40), T 1000, sx = sy = 1
    Distortion d;
    d.amplitude = 0.0012f;
    d.amplitudeMax = 0.0018f;
    d.speed = 3.5f;
    d.cycleU = 14.0f;
    d.cycleV = 6.0f;
    d.angleDeg = -30;
    d.clipPosY = 37.0f;
    d.clipPosZ = -28.0f;
    d.basePosZ = -28.0f;
    d.maxPosZ = -46.0f;
    d.clipYZ = true;
    const DistortionConsts k = distortionConsts(d);
    yes("evf 4.5 radius off", k.c[0][0] == -1.0f && k.c[0][2] == 0.0f && k.c[0][3] == 1.0f);
    near("evf 4.5 ampMax_eff", k.c[2][3], 0.0018, 1e-7);
    const V2 D = distortV1(v3(10.25f, 20.5f, -40.0f), k.c[1][0], k.c[1][1], 1.0f, 1.0f, speedTime(3.5, 1000.0),
                           k.c[1][3], k.c[2][3], k.c[2][1], k.c[2][2], k.c[2][0], 1.0f, k.c[3][0], k.c[3][1]);
    near("evf 4.8 B D u", D.x, -0.000374, 2e-6);
    near("evf 4.8 B D v", D.y, 0.000216, 2e-6);
    near("evf 4.8 B px x at 1600", D.x * 1600.0f, -0.60, 0.01);
    yes("evf 4.1 amplitude 0 skipped", !distortionDraws(Distortion{}));
  }

  // ---- monitor: the tec_screen_on state, pixel (0.25, 0.75), T 500; G and B read 0.40 and 0.30, R 0.60
  {
    Monitor m;
    m.caOn = true;
    const MonitorConsts k = monitorConsts(m);
    auto fetch = [](V2 uv) {
      // (G, B at (u1, v1); R at (u1 + 0.0012, v1 + 0.0012))
      return uv.x > 0.247f ? v3(0.60f, 0.0f, 0.0f) : v3(0.0f, 0.40f, 0.30f);
    };
    const V3 o = monitorPixel(v2(0.25f, 0.75f), 500.0f, k, fetch, v3(0.0f), 0.0202f);
    near("evf 5.7 r", o.x, 0.56271, 5e-5);
    near("evf 5.7 g", o.y, 0.30610, 5e-5);
    near("evf 5.7 b", o.z, 0.22521, 5e-5);
    // the roll pulse with the defaults: on for E' mod 5 in [0.738, 1.762]
    yes("evf 5.5 roll on at 1.0", monitorRollPulse(1.0f, 5.0f, 0.8f) == 1.0f);
    yes("evf 5.5 roll off at 0.73", monitorRollPulse(0.73f, 5.0f, 0.8f) == 0.0f);
    yes("evf 5.5 roll off at 1.77", monitorRollPulse(1.77f, 5.0f, 0.8f) == 0.0f);
    yes("evf 5.3 blur 0 without history", monitorConsts(Monitor{}).blurAlpha == 0.0f);
  }

  // ---- OverWriteColor
  {
    // the fill pixel: albedo (1.0, 0.5, 0.0), alpha 0.25, emission 2.0, emissionAlpha 1.0; t0 (0.2, 0.4, 0.6, 0.8);
    // t1.b 0.1
    const OwcFillOut fo = owcFill(v3(0.2f, 0.4f, 0.6f), 0.8f, 0.1f, v3(1.0f, 0.5f, 0.0f), 0.25f, 2.0f, 1.0f);
    near("evf 6.10 fill r", fo.t0.x, 0.4, 1e-6);
    near("evf 6.10 fill g", fo.t0.y, 0.425, 1e-6);
    near("evf 6.10 fill b", fo.t0.z, 0.45, 1e-6);
    near("evf 6.10 fill a", fo.t0a, 0.85, 1e-6);
    near("evf 6.10 fill t1.b", fo.t1b, 0.2, 1e-6);
    yes("evf 6.10 t1.b code 205", int(std::lround(fo.t1b * 1023.0f)) == 205);
    OwcComponent c;
    owcSetAlbedoAndEmission(c, v3(0.0f), 1.0f, -1.0f);
    yes("evf 6.4 emission < 0", c.enable && c.emissionAlpha == 0.0f && c.emission == 0.0f);
    // the wave pixel: position (10, 0, 0), offset 6.7, az 270 (D (1, 0, 0)), width 3, power 1, freq 0.06, amp 10,
    // speed 0, axisZ on, no decal; P (15.5, 4.0, -3.0), texel (0.20, 0.10, 0.05), albedo (0.50, 0.40, 0.30)
    const V3 D = owcDirection(270.0f, 0.0f);
    near("evf 6.6 D x", D.x, 1.0, 1e-5);
    near("evf 6.10 Hs(0)", owcHash(0.0f), 0.65234375, 4e-3);
    near("evf 6.10 Hs(1)", owcHash(1.0f), 0.9609375, 4e-3);
    near("evf 6.10 g(0.24)", owcG(0.24f), 0.205164, 1e-6);
    near("evf 6.10 g(-0.76)", owcG(-0.76f), -0.110316, 1e-6);
    // (the noise from the notes' fp32 hashes, so the platform's sin doesn't move the check)
    const float n = mix(owcG(0.24f) * (2.0f * 0.65234375f - 1.0f), owcG(-0.76f) * (2.0f * 0.9609375f - 1.0f), 0.24f);
    near("evf 6.10 n", n, 0.023101, 1e-6);
    OwcWave w;
    w.position = v3(10, 0, 0);
    w.offset = 6.7f;
    w.D = v3(1, 0, 0);
    w.width = 3;
    w.power = 1;
    w.frequency = 0.06f;
    w.amplitude = 10;
    w.speed = 0;
    w.axisZ = true;
    const float a = owcWaveAlpha(w, v3(15.5f, 4.0f, -3.0f), 0.0f);
    near("evf 6.10 wave a", a, 0.3230, 6e-3);
    const V3 t0 = owcWaveBlend(v3(0.50f, 0.40f, 0.30f), v3(0.20f, 0.10f, 0.05f), 0.3230f);
    near("evf 6.10 t0 r", t0.x, 0.4031, 5e-5);
    near("evf 6.10 t0 g", t0.y, 0.3031, 5e-5);
    near("evf 6.10 t0 b", t0.z, 0.2193, 5e-5);
    yes("evf 6.10 bytes", std::lround(t0.x * 255) == 103 && std::lround(t0.y * 255) == 77 && std::lround(t0.z * 255) == 56);
    // under an owc_mask decal with a 0.8 and L 0.25: m 0.40, not painted
    const float m = 1.0f - 0.8f * (1.0f - 0.25f);
    near("evf 6.10 decal m", m, 0.40, 1e-6);
    near("evf 6.10 masked", owcWaveAlpha(w, v3(15.5f, 4.0f, -3.0f), 0.0f, m), 0.0, 1e-6);
    w.fill = true;
    near("evf 6.6 fill mode", owcWaveAlpha(w, v3(15.5f, 4.0f, -3.0f), 0.0f), 1.0, 1e-6);
  }
}
