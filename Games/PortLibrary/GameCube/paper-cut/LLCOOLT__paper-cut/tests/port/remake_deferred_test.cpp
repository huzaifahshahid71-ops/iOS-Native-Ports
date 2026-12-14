// The remake look's deferred path: its formulas (port/include/port/remake_deferred_math.h) against the worked
// numbers of the lighting notes, nothing else (no remake data: every input below is a number the notes state).
// Each block names the rule it checks. Exit status 0 = all pass.
#include "port/remake_deferred_math.h"
#include "port/remake_evf_math.h" // (the event screen filters: remake_evf_test.inc)

#include <cmath>
#include <cstdio>

namespace {

int sFails = 0, sChecks = 0;

void near(const char* what, double got, double want, double tol) {
  sChecks++;
  if (!(std::fabs(got - want) <= tol)) {
    sFails++;
    std::printf("FAIL %s: got %.6f, want %.6f (+- %.6f)\n", what, got, want, tol);
  }
}
void yes(const char* what, bool ok) {
  sChecks++;
  if (!ok) {
    sFails++;
    std::printf("FAIL %s\n", what);
  }
}

using namespace rdm;

void encodings() {
  // Q16: the Dummy _d0 texels 25 decode to F0 0.0097, roughness 0.990; Q5: 206 decodes to 0.617
  near("Q16 Dummy F0", byteDecode(25), 0.0097, 5e-5);
  near("Q5 leaf R 206", byteDecode(206), 0.617, 5e-4);
  const T2 d = dummyT2(1.0f, 0);
  near("Q16 Dummy rough", d.rough, 0.990, 5e-4);
  // Q18: t2 bytes R 2.5, G 252.5
  near("Q18 Dummy t2 R x255", d.f0 * 255.0, 2.5, 0.03);
  near("Q18 Dummy t2 G x255", d.rough * 255.0, 252.5, 0.03);
  // Q20c: edge pixels R 0, G 1, B and A as the material's
  const T2 e = packT2(0.4f, 0.6f, 0.25f, 7, true);
  yes("Q20c edge t2", e.f0 == 0.0f && e.rough == 1.0f && std::fabs(e.b - 0.75f) < 1e-6f && unpackRow(e.row) == 7);
  // Q18: B = 1 - linear _m0.g (no bake map: W = 1 -> 0)
  near("Q18 t2 B no bake", packT2(0.1f, 0.1f, 1.0f, 0, false).b, 0.0, 1e-7);
  // round trips through the 8-bit row id
  for (int r = 0; r < 64; r++) {
    yes("Q16 row id trunc(255 a)", unpackRow(float(r) / 255.0f) == r);
  }
  // Q18: t1 spheremap of |z| with the sign in alpha, both hemispheres; blue = 0.1 x emission.x
  const V3 ns[] = {norm(v3(0.3f, 0.5f, 0.8f)), norm(v3(-0.7f, 0.1f, -0.2f)), v3(0, 0, 1), v3(0, 0, -1),
                   norm(v3(1, 0, 0.001f)), norm(v3(0.2f, -0.9f, -0.4f))};
  for (const V3& n : ns) {
    const T1 t = packNormal(n, 3.0f);
    const V3 b = unpackNormal(t);
    near("Q18 t1 round trip", len(b - n), 0.0, 1e-5);
    yes("Q18 t1 sign bit", (t.a == 0.0f) == (n.z < 0.0f));
    yes("Q18 t1 in range", t.r >= 0.0f && t.r <= 1.0f && t.g >= 0.0f && t.g <= 1.0f);
  }
  near("Q18 t1 blue", packNormal(v3(0, 0, 1), 3.0f).b, 0.3, 1e-6);
  // DECOMP_Q18: a +z normal encodes to the middle
  near("t1 +z", packNormal(v3(0, 0, 1), 0).r, 0.5, 1e-7);
}

void rows() {
  RowIn in;
  yes("Q20a plain row 0", rowId(in) == 0);
  in.metalMask = true;
  yes("Q20a metal_mask v 1", rowId(in) == 1);
  in.applyBloomOff = true;
  yes("Q20a metal_mask wins over apply_bloom 0", rowId(in) == 1);
  in.metalMask = false;
  yes("Q20a apply_bloom 0 v 2", rowId(in) == 2);
  in.useExtra = 1;
  in.colcorNo = 3;
  yes("Q20a type x 3 + v", rowId(in) == 11);
  in.useExtra = 0;
  yes("Q20a type 0 without use_extra", rowId(in) == 2);
  RowIn s;
  s.starstone = true;
  yes("Q20a starstone 16", rowId(s) == 16);
  RowIn o;
  o.useExtra = 2;
  o.ownRow = 31;
  yes("Q16 own row 30+", rowId(o) == 31);
  RowIn c;
  c.chara = true;
  yes("Q21-9 chara 14", rowId(c) == 14);
  c.charaSelfLit = true;
  yes("Q21-9 chara self-lit 15", rowId(c) == 15);
  int masked = 0;
  for (int r = 0; r < 30; r++) {
    masked += rowBloomMasked(r) ? 1 : 0;
  }
  yes("Q21-9 bloom-masked rows", masked == 13 && rowBloomMasked(14) && !rowBloomMasked(15));
  yes("Q22-2 rows ignoring the bake", !rowBakeShadow(12) && !rowBakeShadow(13) && !rowBakeShadow(21) &&
                                          !rowBakeShadow(26) && rowBakeShadow(0) && rowBakeShadow(27) &&
                                          rowBakeShadow(20));
  const int white[] = {0, 2, 12, 14, 24, 26, 27, 29};
  int n = 0;
  for (int r = 0; r < 40; r++) {
    n += rowWhiteTint(r) ? 1 : 0;
  }
  yes("Q16 white-forced rows count", n == 8);
  for (int r : white) {
    yes("Q16 white-forced row", rowWhiteTint(r));
  }
}

void albedo() {
  // Q20d worked: win_00 #hfc475548b3db096e k 0.5, ramp 0.20 -> S 0.316
  near("Q20d S", patternS(0.20f, 0.5f), 0.316, 5e-4);
  // white dummy pattern = no change (S 1: the albedo is _a0)
  near("Q20d white pattern", patternS(1.0f, 0.5f), 1.0, 1e-7);
  const V3 a = patternAlbedo(v3(0.3f, 0.2f, 0.1f), v3(0, 0, 0), 1.0f, 0.5f);
  yes("Q20d white pattern albedo", a.x == 0.3f && a.y == 0.2f && a.z == 0.1f);
  // symmetry about 0.5 and continuity there
  near("Q20d S(0.5)", patternS(0.5f, 0.5f), 0.5, 1e-6);
  near("Q20d S symmetric", patternS(0.3f, 2.0f) + patternS(0.7f, 2.0f), 1.0, 1e-6);
  // Q20c: edge if _u2.x >= 0.5 and the option is on
  yes("Q20c edge", edgePixel(true, 0.5f) && !edgePixel(true, 0.49f) && !edgePixel(false, 1.0f));
}

void shadowChain() {
  // Q7: darkness 80 -> Vrt = 0.2 + 0.8 p
  near("Q7 Vrt p0", vrt(0.0f, 80.0f), 0.2, 1e-6);
  near("Q7 Vrt p.5", vrt(0.5f, 80.0f), 0.6, 1e-6);
  // Q1: gor_01 k 2 exponent 10 -> q 1 for every normal; shadowed IBL x 0.2 (Vb 1)
  for (float nl = -1.0f; nl <= 1.0f; nl += 0.25f) {
    near("Q1 gor_01 q", iblQ(2.0f, 10.0f, nl), 1.0, 1e-6);
  }
  near("Q1 gor_01 V_ibl shadowed", vIbl(1.0f, vrt(0.0f, 80.0f), 1.0f, 0.0f), 0.2, 1e-6);
  // Q1: sunToOcc 50 pulls w to about 0.53 (nl = sin 70)
  const float nl70 = std::sin(70.0f * 3.14159265f / 180.0f);
  near("Q1 gor_01 w", receiveW(1.0f, nl70, 0.0f, 50.0f), 0.53, 0.005);
  // Q3: ratio 0 -> V_sun = min(bake, realtime), not the product
  near("Q3 V_sun min", vSun(0.127f, 0.6f, 0.0f), 0.127, 1e-6);
  near("2.3 V_sun product", vSun(0.5f, 0.6f, 1.0f), 0.3, 1e-6);
  // Q7: back faces: w = 1 exactly, whatever p
  near("Q7 back face w", receiveW(1.0f, -0.342f, 0.0f, 100.0f), 1.0, 0);
  // Q4: nok_00 no cascade: p = 1, Vrt = 1, w's sun part 0
  near("Q4 no cascade Vrt", vrt(1.0f, 80.0f), 1.0, 0);
  near("Q4 no cascade w", receiveW(1.0f, 1.0f, 1.0f, 100.0f), 1.0, 0);
  // Q1: Vb = min(g + l, 1)
  near("Q1 Vb", bakeVis(0.7f, 0.5f), 1.0, 0);
  // Q7: Chebyshev, min variance 1e-4; lit in front of the mean
  near("Q7 VSM lit", chebyshev(0.3f, 0.4f, 0.16f), 1.0, 0);
  near("Q7 VSM min variance", chebyshev(0.41f, 0.4f, 0.16f), 1e-4 / (1e-4 + 1e-4), 1e-4);
  near("Q7 VSM blur weights sum", kVsmBlur[0] + 2 * (kVsmBlur[1] + kVsmBlur[2] + kVsmBlur[3]), 1.0, 0.002);
  // Q10: the CPU clamp and the fade (gor_01 t0..t1 1..20)
  near("Q10 t0 clamp", ddClampT0(25.0f, 20.0f), 19.999, 1e-4);
  near("Q10 t0 clamp neg", ddClampT0(-3.0f, 10.0f), 0.0, 0);
  near("Q10 fade near", depthDiffFade(0.0f, 1.0f, 1.0f, 20.0f), 0.0, 1e-6);
  near("Q10 fade far", depthDiffFade(0.0f, 25.0f, 1.0f, 20.0f), 1.0, 1e-6);
  near("Q10 fade mid", depthDiffFade(0.2f, 10.5f, 1.0f, 20.0f), 0.2 + 0.5 * 0.8, 1e-5);
  near("Q10 fade off t1 0", depthDiffFade(0.2f, 50.0f, 0.0f, 0.0f), 0.2, 1e-6);
  // Q21-7: auto splits, range 5-200 at rate 0.25 -> cascade 0 ends at 84.78
  near("Q21-7 auto split", autoSplit(5.0f, 200.0f, 0.25f, 1, 2), 84.78, 0.01);
}

void ao() {
  // Q1 / tik_03 worked: in the realtime shadow w 0.36 -> aoT 0.47 (#he931aeee10f7d4eb albedo, aoAlbedoMix 0.5)
  const V3 alb = v3(0.361f, 0.352f, 0.332f);
  near("Q1 tik_03 aoT", lumY(aoT(0.36f, 1.0f, alb, 0.5f)), 0.47, 0.005);
  // gor_01 shadowed: w 0.53 -> aoT 0.56 (GroundSoil albedo)
  const V3 soil = v3(0.171f, 0.141f, 0.084f);
  const float nl70 = std::sin(70.0f * 3.14159265f / 180.0f);
  near("Q1 gor_01 aoT", lumY(aoT(receiveW(1.0f, nl70, 0.0f, 50.0f), 1.0f, soil, 0.5f)), 0.56, 0.006);
  // ao = min(w, O)
  near("Q1 ao = min(w, O)", aoT(0.9f, 0.4f, v3(0), 0.5f).x, 0.4, 1e-6);
}

void litSums() {
  const float d2r = 3.14159265f / 180.0f;
  // Q4 nok_00 road: sun = albedo x sunColour x N.L (altitude 70, no cascade)
  const V3 road = v3(0.93f, 0.60f, 0.045f);
  const V3 sNok = sunTerm(road, v3(0.3f, 0.3f, 0.1f), std::sin(70 * d2r), 0.0f, 1.0f, 1.0f);
  near("Q4 nok road sun Y", lumY(sNok), 0.178, 0.0015);
  near("Q4 nok road lit", 0.178 + 0.020 + 0.427, 0.625, 1e-9); // (its display: tone(), Q23)
  // gor_01 GroundSoil lit: sun 0.125
  const V3 soil = v3(0.171f, 0.141f, 0.084f);
  near("Q4 gor_01 sun Y", lumY(sunTerm(soil, v3(0.8f, 1.0f, 0.5f), std::sin(70 * d2r), 0, 1, 1)), 0.125, 0.001);
  // ... shadowed: x Vrt 0.2 (V_sun = min(Vb 1, 0.2)) -> 0.025; IBL 0.169 x 0.2 = 0.034
  near("Q4 gor_01 sun shadowed", lumY(sunTerm(soil, v3(0.8f, 1.0f, 0.5f), std::sin(70 * d2r), 0, 1,
                                              vSun(1.0f, vrt(0, 80), 0))),
       0.025, 0.0005);
  near("Q4 gor_01 IBL shadowed", 0.169 * vIbl(1.0f, vrt(0, 80), iblQ(2, 10, 1), 0), 0.034, 0.0005);
  // tik_03 #he931aeee10f7d4eb: sun x Vb 0.127 (altitude 40) -> 0.013
  const V3 tile = v3(0.361f, 0.352f, 0.332f);
  near("Q4 tik_03 sun Y",
       lumY(sunTerm(tile, v3(0.3f, 0.46f, 0.8f), std::sin(40 * d2r), 0, 1, vSun(0.127f, 1.0f, 0))), 0.013, 0.0005);
  // display: x 2^bias, then GT (identity below 0.932)
  const Gt g;
  near("Q4 gor_01 display", gt(exposed(0.314f, 0.5f), g), 0.444, 0.001);
  near("Q4 gor_01 shadowed display", gt(exposed(0.079f * 0.56f, 0.5f), g), 0.063, 0.0006);
  near("Q4 tik_03 display", gt(exposed(0.031f, 0.0f), g), 0.031, 1e-6);
  near("Q4 win_00 display", gt(exposed(0.194f, 0.0f), g), 0.194, 1e-6);
  // the lit sum: B x sun + emission + overall (GI + IBL) + lamps + add (2.2 step 8)
  Terms t{v3(0.1f), v3(0.2f), v3(0.3f), v3(0.05f), v3(0.01f), v3(0.0f)};
  near("2.2 lit sum", litSum(t, 1.0f, 1.0f).x, 0.66, 1e-6);
  near("2.2 B on sun only", litSum(t, 2.0f, 1.0f).x, 0.76, 1e-6);
  // 2.2 step 10 at ratio 1: aoT x lit
  near("2.2 out ratio 1", outColour(v3(0.5f), v3(0.5f), 1.0f, v3(0.8f), 1.0f).x, 0.4, 1e-6);
  // 2.2 step 7: emission = 10 e albedo (dielectric); e = 0.1 x emission.x -> 3.0 on white at emission 3
  near("2.2 emission", emissionTerm(unpackEmission(packNormal(v3(0, 0, 1), 3.0f)), v3(1.0f), v3(0.04f), 0.0f).x,
       3.0, 1e-5);
  // Q21-4: h 0.5: wrap x (1 - h/4) = 0.875 at N.L 1, 0.465 at 0.5, 0.109 at <= 0
  near("Q21-4 h.5 nl1", sunTerm(v3(1), v3(1), 1.0f, 0.5f, 1, 1).x, 0.875, 1e-6);
  near("Q21-4 h.5 nl.5", sunTerm(v3(1), v3(1), 0.5f, 0.5f, 1, 1).x, 0.465, 0.0005);
  near("Q21-4 h.5 nl0", sunTerm(v3(1), v3(1), -0.3f, 0.5f, 1, 1).x, 0.109, 0.0005);
  // Q4: wrap h 0 = plain N.L clamped
  near("Q4 wrap h0", nlWrap(-0.3f, 0.0f), 0.0, 0);
}

void tone() {
  const Gt g;
  {
    // Q23 worked: the nok_00 road pixel. GT per channel (never on luminance): lit (0.899, 0.602, 0.040), Y 0.625;
    // bias 0.6 -> (1.362, 0.913, 0.060); R's shoulder gives 1.286, clamped to 1; G, B unchanged; Y 0.870; vignette 1
    // at uv (0.5, 0.6); sRGB (1.000, 0.961, 0.272)
    const V3 lit = v3(0.899f, 0.602f, 0.040f);
    near("Q23 nok lit Y", lumY(lit), 0.625, 0.001);
    const V3 x = v3(exposed(lit.x, 0.6f), exposed(lit.y, 0.6f), exposed(lit.z, 0.6f));
    near("Q23 nok exposed r", x.x, 1.362, 0.001);
    near("Q23 nok exposed g", x.y, 0.913, 0.001);
    near("Q23 nok exposed b", x.z, 0.060, 0.001);
    // (the shoulder before the clamp: the curve's own value at R)
    const float l0 = (g.P - g.m) * g.l / g.a, S0 = g.m + l0, C2 = g.P - (g.m + g.a * l0);
    near("Q23 nok R shoulder", g.P - C2 * std::exp(-(g.a * g.P / C2) / g.P * (x.x - S0)), 1.286, 0.001);
    const V3 t = v3(gt(x.x, g), gt(x.y, g), gt(x.z, g));
    near("Q23 nok GT r clamped", t.x, 1.0, 0);
    near("Q23 nok GT g", t.y, 0.913, 0.001);
    near("Q23 nok display Y", lumY(t), 0.870, 0.001);
    near("Q23 nok vignette", vignette0(0.5f, 0.6f, 9.0f / 16.0f, 1.0f, 0.4f), 1.0, 1e-6);
    near("Q23 nok sRGB r", srgbEncode(t.x), 1.000, 0.0005);
    near("Q23 nok sRGB g", srgbEncode(t.y), 0.961, 0.001);
    near("Q23 nok sRGB b", srgbEncode(t.z), 0.272, 0.002); // (the lit B is given to 3 places)
  }
  for (float x = 0.0f; x < 0.93f; x += 0.031f) {
    near("Q4 GT identity below 0.932", gt(x, g), x, 1e-5);
  }
  near("Q4 GT clamp past 2", gt(2.5f, g), 1.0, 0);
  yes("Q4 GT shoulder rises", gt(1.2f, g) > gt(1.0f, g) && gt(1.0f, g) > 0.932f);
  near("Q21 vignette centre", vignette0(0.5f, 0.5f, 1.0f, 0.9f, 0.4f), 1.0, 0);
  // Q24: the dither is a fixed pattern in 0..1, moving d by (h - 0.5) x intensity; 0 intensity = no change
  {
    bool inRange = true;
    for (int y = 0; y < 900; y += 37) {
      for (int x = 0; x < 1600; x += 41) {
        const float h = vignetteDither((x + 0.5f) / 1600.0f, (y + 0.5f) / 900.0f);
        inRange = inRange && h >= 0.0f && h < 1.0f;
      }
    }
    yes("Q24 dither in 0..1", inRange);
    const float u = 0.8f, v = 0.3f, hh = vignetteDither(u, v);
    near("Q24 dither moves d", vignette0(u, v, 1.0f, 0.9f, 0.4f, 0.14f),
         vignette0(u, v, 1.0f, 0.9f + (0.5f - hh) * 0.14f, 0.4f), 1e-5);
    near("Q24 no dither", vignette0(u, v, 1.0f, 0.9f, 0.4f, 0.0f), vignette0(u, v, 1.0f, 0.9f, 0.4f), 0);
  }
}

void specular() {
  // Q19c worked: gor_01 #habddf3dbd9354bf2 stone
  const V3 n = v3(0, 1, 0), v = v3(0, 0.7071f, 0.7071f), l = v3(0, 0.9397f, -0.3420f);
  const Lobe lb = sunLobeParts(n, v, l, 0.3294f, 0.6941f, 1.0f);
  near("Q19c nh", lb.nh, 0.9763, 5e-4);
  near("Q19c vh", lb.vh, 0.8434, 5e-4);
  near("Q19c alpha", lb.alpha, 0.4818, 5e-4);
  near("Q19c D pi", lb.dPi, 3.2295, 0.005);
  near("Q19c Vis", lb.vis, 0.3374, 5e-4);
  near("Q19c F", lb.F, 0.32947, 5e-5);
  near("Q19c f", lb.f, 0.11426, 2e-4);
  const V3 lobe = sunLobe(lb, 0.9397f, v3(0.8f, 1.0f, 0.5f), 0.665f, 1.0f, v3(1.0f), 0.0f);
  near("Q19c lobe r", lobe.x, 0.1794, 5e-4);
  near("Q19c lobe g", lobe.y, 0.2243, 5e-4);
  near("Q19c lobe b", lobe.z, 0.1122, 5e-4);
  near("Q19c lobe x (1 - w)", sunLobe(lb, 0.9397f, v3(1), 0.665f, 1.0f, v3(1), 1.0f).y, 0.0, 0);
  // Q16: f90 = sat(16.5 sum F0c); the Dummy's: 16.5 x 3 x 0.0097
  const V3 dum = f0c(byteDecode(25), v3(0.5f), 0.0f);
  near("Q16 Dummy f90", f90(dum, 0.0f), 16.5 * 3 * byteDecode(25), 1e-5);
  near("Q16 metal f90", f90(dum, 1.0f), 1.0, 0);
  near("Q16 F0c metal tints", f0c(0.5f, v3(0.2f, 0.4f, 0.6f), 1.0f).y, 0.2, 1e-6);
  near("Q16 E", specE(1.0f, v3(0.5f), 0.2f, 0.6f).x, 0.4, 1e-6);
  near("Q16 M", specM(v3(0.5f), 0.5f).x, 1.5, 1e-6);
  near("Q16 desat 0.33", specDesat(v3(1, 0, 0), 1.0f).x, 0.33, 1e-6);
  // Q16-4 worked: gor_01 0.2/0.6/0.1/2/16, z 20 d 2: rho 0.7 -> r 0.62, 7 taps; rho 0.1 -> r 0.26, 3 taps (the traced
  // buffer a third of the remake's 1600)
  const int bufW = (1600 + 2) / 3;
  const float r7 = ssrRadius(0.2f, 0.6f, 0.1f, 0.7f, 2.0f, 20.0f);
  const float r1 = ssrRadius(0.2f, 0.6f, 0.1f, 0.1f, 2.0f, 20.0f);
  near("Q16-4 r rho .7", r7, 0.62, 1e-5);
  near("Q16-4 r rho .1", r1, 0.26, 1e-5);
  yes("Q16-4 7 taps", ssrTaps(r7, 2.0f, bufW, 16) == 7);
  yes("Q16-4 3 taps", ssrTaps(r1, 2.0f, bufW, 16) == 3);
  near("Q21 ray-Z fade floor", ssrRayZFade(2.0f), 0.01, 1e-6);
  near("Q21 blur weight middle", ssrTapWeight(0.0f, 4.0f), 1.0, 0);
}

void probes() {
  // 4.2: an up-facing normal gives each tilted axis 1/3 and none from below
  Probe4 p{v3(1, 0, 0), v3(0, 1, 0), v3(0, 0, 1), v3(9, 9, 9)};
  const V3 up = probeIrr(p, v3(0, 1, 0));
  near("4.2 up w0", up.x, 1.0 / 3.0, 1e-5);
  near("4.2 up w1", up.y, 1.0 / 3.0, 1e-5);
  near("4.2 up w2", up.z, 1.0 / 3.0, 1e-5);
  Probe4 q{v3(0), v3(0), v3(0), v3(1)};
  near("4.2 down", probeIrr(q, v3(0, -1, 0)).x, 1.0, 1e-6);
  near("4.2 sideways down share", probeIrr(q, v3(1, 0, 0)).x, 0.5, 1e-6);
  // saturation: s < 0 toward the max; s > 0 toward full saturation, max kept
  const V3 c = v3(0.2f, 0.4f, 0.8f);
  near("4.2 desat", giSaturate(c, -0.5f).x, 0.5, 1e-6);
  near("4.2 sat max kept", giSaturate(c, 1.0f).z, 0.8, 1e-5);
  near("4.2 sat min to 0", giSaturate(c, 1.0f).x, 0.0, 1e-5);
}

void leaves() {
  // Q12 worked: mri_01 group-1 front card (z -9.5, y 20); albedo (Q9) the linearised albedoMulColor x 0.617
  near("Q12 back falloff", leafFalloff(1.95f, 1, 0, 24), 0.011, 0.0005);
  near("Q12 add0 falloff", leafFalloff(10.15f, 1, 0, 0.02f), 0.33, 0.005);
  near("Q12 add1 falloff", leafFalloff(9.43f, 1, 0, 0.08f), 0.12, 0.005);
  const V3 front = v3(15, 25, 25) * leafFalloff(0.0f, 1, 1, 0);
  const V3 back = v3(0, 0, 20) * leafFalloff(1.95f, 1, 0, 24) * leafBackWeight(1.0f, 0.5f);
  const V3 add0 = v3(0.2f, 1, 0.4f) * 20.0f * leafFalloff(10.15f, 1, 0, 0.02f);
  const V3 add1 = v3(0.5f, 1, 1) * 50.0f * leafFalloff(9.43f, 1, 0, 0.08f);
  const V3 sum = front + back + add0 + add1;
  near("Q12 sum r", sum.x, 19.4, 0.05);
  near("Q12 sum g", sum.y, 37.7, 0.05);
  near("Q12 sum b", sum.z, 34.0, 0.05);
  const V3 alb = v3(0.017f, 0.019f, 0.029f);
  const V3 out = leafOutNoSun(alb, sum, 0.0f);
  near("Q12 out r", out.x, 0.34, 0.01);
  near("Q12 out g", out.y, 0.73, 0.01);
  near("Q12 out b", out.z, 1.0, 0.02);
  const Gt g;
  near("Q12 display r", srgbEncode(gt(out.x, g)), 0.62, 0.01);
  near("Q12 display g", srgbEncode(gt(out.y, g)), 0.87, 0.01);
  near("Q12 display b", srgbEncode(gt(out.z, g)), 1.0, 1e-6);
  // Q9: albedo = linearised albedoMulColor (0.027, 0.031, 0.047) x R 206 (0.617)
  near("Q9 albedo r", 0.027 * byteDecode(206), 0.017, 0.0005);
  // Q8: the layer pass: the first card at a pixel never lowers the thickness; later ones by t x (1 - alpha)
  float gr = 1.0f, al = 1.0f;
  leafLayer(gr, al, 0.56f, 255.0f, 0.7f);
  near("Q8 first card keeps g", gr, 1.0, 0);
  leafLayer(gr, al, 0.56f, 255.0f, 0.7f);
  near("Q8 second card", gr, 1.0 - 0.7 * 0.56, 1e-5);
  near("Q8 back weight floor", leafBackWeight(0.1f, 0.7f), 0.3, 1e-6);
}

void aurora() {
  // Q18/Q20b: the two-tone _d0's constant sample points fall in the middle of each 4-texel half of the 8-wide map (a
  // bilinear fetch there reads that half's colour alone), and t2 is the linear mix by the binary leaf alpha
  const float gx = kAuroraGroundUv[0] * 8.0f - 0.5f, lx = kAuroraLeafUv[0] * 8.0f - 0.5f;
  yes("Q20b ground point inside the left half", gx >= 0.0f && gx + 1.0f <= 3.0f + 1e-6f);
  yes("Q20b leaf point inside the right half", lx >= 4.0f && lx + 1.0f <= 7.0f + 1e-6f);
  float r = 0, g = 0;
  auroraT2(0, 0, 204, 0, 1.0f, r, g); // mri leaf 204/0
  yes("Q18 mri leaf", r == 204.0f && g == 0.0f);
  auroraT2(0, 0, 204, 0, 0.0f, r, g); // mri ground 0/0
  yes("Q18 mri ground", r == 0.0f && g == 0.0f);
  auroraT2(120, 77, 220, 25, 1.0f, r, g); // win leaf 220/25
  yes("Q18 win leaf", r == 220.0f && g == 25.0f);
  auroraT2(120, 77, 220, 25, 0.0f, r, g); // win ground 120/77
  yes("Q18 win ground", r == 120.0f && g == 77.0f);
}

void rowTable() {
  // Q22(2): id 0 built in; metal on i mod 3 = 1; bake 0 on 12, 13, 21-26; the bloom mask's rows
  const Row r0 = rowBase(0);
  yes("Q22 id 0 built in", r0.metal == 0 && r0.bake == 1 && r0.bloomMask == 0 && r0.overall == 1 && r0.ratio == 1 &&
                               r0.unlit == 1 && r0.h == 0 && r0.giScale == 1);
  yes("Q22 row 1 metal", rowBase(1).metal == 1 && rowBase(1).bake == 1 && rowBase(1).bloomMask == 0);
  yes("Q22 row 2 no-bloom", rowBase(2).metal == 0 && rowBase(2).bloomMask == 1);
  yes("Q22 row 12 type 4 no bake", rowBase(12).bake == 0 && rowBase(12).metal == 0);
  yes("Q22 row 13 type 4 metal no bake", rowBase(13).bake == 0 && rowBase(13).metal == 1);
  yes("Q22 row 14 mask, 15 none", rowBase(14).bloomMask == 1 && rowBase(15).bloomMask == 0);
  yes("Q22 row 16 starstone metal masked", rowBase(16).metal == 1 && rowBase(16).bloomMask == 1);
  yes("Q22 row 17 item starstone", rowBase(17).metal == 0 && rowBase(17).bloomMask == 1);
  yes("Q22 row 23 no bake masked", rowBase(23).bake == 0 && rowBase(23).bloomMask == 1);
  yes("Q22 row 27 custom", rowBase(27).bake == 1 && rowBase(27).metal == 0 && rowBase(27).bloomMask == 0);
  yes("Q22 row 28 custom metal", rowBase(28).metal == 1);
  int bakeOff = 0;
  for (int i = 0; i < 30; i++) {
    bakeOff += rowBase(i).bake == 0 ? 1 : 0;
  }
  yes("Q22 eight no-bake rows", bakeOff == 8);
  // Vbake = 1 + bake (min(s, 1) - 1): the gor_01 shadow chain's .665 kept, bake 0 gives 1
  near("Q22 Vbake bake 1", rowVbake(1.0f, 0.665f), 0.665, 1e-6);
  near("Q22 Vbake bake 0", rowVbake(0.0f, 0.665f), 1.0, 1e-6);
  near("Q22 Vbake s past 1", rowVbake(1.0f, 1.4f), 1.0, 1e-6);
  // dA = a (1 - F0) on metal rows (the Q19c stone's F0 .3294)
  near("Q22 metal dA", diffuseAlbedo(v3(0.5f), 0.3294f, 1.0f).x, 0.5 * (1.0 - 0.3294), 1e-6);
  near("Q22 non-metal dA", diffuseAlbedo(v3(0.5f), 0.3294f, 0.0f).x, 0.5, 1e-6);
  // the specular fields by row (Q16, the Q22(2) table): SGI by type, TG0/TG1, white-forced rows, neon 0
  const float sg[4] = {0.11f, 0.22f, 0.33f, 0.44f}, tg[2] = {0.5f, 0.6f};
  float tint = 0, desat = 0;
  rowSpec(0, sg, tg, tint, desat);
  yes("Q22 row 0 white, TG0", tint == 1.0f && desat == 0.5f);
  rowSpec(1, sg, tg, tint, desat);
  yes("Q22 row 1 SGI0, TG0", tint == 0.11f && desat == 0.5f);
  rowSpec(3, sg, tg, tint, desat);
  yes("Q22 row 3 SGI1, TG1", tint == 0.22f && desat == 0.6f);
  rowSpec(6, sg, tg, tint, desat);
  yes("Q22 row 6 SGI2, 0", tint == 0.33f && desat == 0.0f);
  rowSpec(9, sg, tg, tint, desat);
  yes("Q22 row 9 neon 0", tint == 0.0f);
  rowSpec(11, sg, tg, tint, desat);
  yes("Q22 row 11 SGI3, 0", tint == 0.44f && desat == 0.0f);
  rowSpec(12, sg, tg, tint, desat);
  yes("Q22 row 12 white, TG0", tint == 1.0f && desat == 0.5f);
  rowSpec(13, sg, tg, tint, desat);
  yes("Q22 row 13 SGI0, TG0", tint == 0.11f && desat == 0.5f);
  rowSpec(15, sg, tg, tint, desat);
  yes("Q22 row 15 white, TG0", tint == 1.0f && desat == 0.5f);
  rowSpec(22, sg, tg, tint, desat);
  yes("Q22 row 22 SGI3, 0", tint == 0.44f && desat == 0.0f);
  rowSpec(25, sg, tg, tint, desat);
  yes("Q22 row 25 SGI0, TG0", tint == 0.11f && desat == 0.5f);
  rowSpec(28, sg, tg, tint, desat);
  yes("Q22 row 28 SGI0, TG0", tint == 0.11f && desat == 0.5f);
  rowSpec(29, sg, tg, tint, desat);
  yes("Q22 row 29 white, TG0", tint == 1.0f && desat == 0.5f);
  // Q26a worked: albedo (.40 .35 .30), F0 .04, e0 0, row 0; t2.b .30, W 0, x .36, w .90, O .80; tex (1 .8 .4),
  // a .5, opacity 1, I 2, r0 1, s .5 -> Sh .68, AO .80, add (.2176 .1523 .0653); s 0 -> (.320 .224 .096)
  {
    const float sh = lightDecalSh(0.5f, 0.30f, 0.0f, 1.0f, 0.36f);
    near("Q26a Sh", sh, 0.68, 1e-6);
    const V3 add = lightDecalAdd(v3(1.0f, 0.8f, 0.4f), 0.5f, 2.0f, 1.0f, 1.0f, v3(0.40f, 0.35f, 0.30f), 0.04f, 0.0f,
                                 1.0f, sh, 0.90f, 0.80f);
    near("Q26a add R", add.x, 0.2176, 1e-4);
    near("Q26a add G", add.y, 0.1523, 1e-4);
    near("Q26a add B", add.z, 0.0653, 1e-4);
    const float sh0 = lightDecalSh(0.0f, 0.30f, 0.0f, 1.0f, 0.36f);
    const V3 add0 = lightDecalAdd(v3(1.0f, 0.8f, 0.4f), 0.5f, 2.0f, 1.0f, 1.0f, v3(0.40f, 0.35f, 0.30f), 0.04f, 0.0f,
                                  1.0f, sh0, 0.90f, 0.80f);
    near("Q26a s 0 R", add0.x, 0.320, 1e-4);
    near("Q26a s 0 G", add0.y, 0.224, 1e-4);
    near("Q26a s 0 B", add0.z, 0.096, 1e-4);
  }
  // Q25a worked: Vbake .9, Vrt 1, R 0, k 0, kexp 1, nl .707, tex.r .2, a .8 -> g .36, V_sun .36, V_ibl .547
  const float g = shadowDecalG(0.8f, 0.2f);
  near("Q25a g", g, 0.36, 1e-6);
  const float x = std::min(1.0f, g);
  near("Q25a V_sun", vSun(0.9f, x, 0.0f), 0.36, 1e-6);
  near("Q25a V_ibl", vIbl(0.9f, x, iblQ(0.0f, 1.0f, 0.707f), 0.0f), 0.547, 1e-3); // (given to 3 places)
}

// Q29: forward translucents
void forward() {
  // the worked pixel: mri_01 Mt_BlueFilter1, trans, unlit, row 0 (e36 1, e40 1, emission 0); a (0, 0.0078, 0.651),
  // alpha 0.53 over (0.30, 0.25, 0.20): (0.141, 0.122, 0.439)
  const Row r0 = rowBase(0);
  const V3 o = fwdUnlit(v3(0.0f, 0.0078f, 0.651f), r0.unlit, 0.0f, r0.ratio);
  const V3 px = fwdBlend(kFwdOver, o, 0.53f, v3(0.30f, 0.25f, 0.20f));
  near("Q29 worked r", px.x, 0.141, 5e-4);
  near("Q29 worked g", px.y, 0.122, 5e-4);
  near("Q29 worked b", px.z, 0.439, 5e-4);
  // the sun at h 1 x 0.75: a back face keeps 0.1875
  near("Q29 back face sun", fwdSun(v3(1.0f), -0.5f, v3(1.0f), 1.0f, 1.0f).x, 0.1875, 1e-6);
  near("Q29 lit face sun", fwdSun(v3(1.0f), 1.0f, v3(1.0f), 1.0f, 1.0f).x, 0.75, 1e-6);
  near("Q29 raw p", fwdSun(v3(1.0f), 1.0f, v3(1.0f), 1.0f, 0.0f).x, 0.0, 0);
  // the blends
  near("Q29 transadd", fwdBlend(kFwdAdd, v3(0.5f), 0.5f, v3(0.2f)).x, 0.45, 1e-6);
  near("Q29 mul", fwdBlend(kFwdMul, v3(0.5f), 0.5f, v3(0.2f)).x, 0.1, 1e-6);
  near("Q29 addmul", fwdBlend(kFwdAddMul, v3(0.5f), 0.5f, v3(0.2f)).x, 0.35, 1e-6);
  // the order's first key and the depth writes
  yes("Q29 ranks", fwdRank(kFwdAddMul, false) == 0 && fwdRank(kFwdOver, true) == 1 && fwdRank(kFwdOver, false) == 2 &&
                       fwdRank(kFwdMul, false) == 2);
  yes("Q29 depth writes", fwdDepthWrite(kFwdOver, true) && fwdDepthWrite(kFwdAddMul, false) &&
                              !fwdDepthWrite(kFwdOver, false) && !fwdDepthWrite(kFwdAdd, false));
  // the lobe: F90 sat(25 F0) at grazing, F0 x e28 head on
  const V3 n = v3(0, 0, 1);
  const float l0 = fwdLobe(n, n, n, 0.04f, 0.5f, 1.0f), l1 = fwdLobe(n, n, n, 0.04f, 0.5f, 0.5f);
  near("Q29 lobe F0 x e28", l1 / l0, 0.5, 1e-4);
  // Q31 1 worked: F0 0.039, r 0.70, the sun overhead, the view along the normal, A_tex 0.5, the sun's colour 1: the
  // shader writes 0.0812, the frame gains 0.0406 (x A_tex, opacity 1); g 0.5: 0.0203; aoT 0.85: 0.0345
  const float lt = fwdLobeTerm(n, n, n, 0.039f, 0.70f, 1.0f, 0.5f);
  near("Q31 lobe writes", lt, 0.0812, 1e-4);
  near("Q31 frame gains", fwdBlend(kFwdAdd, v3(lt), 0.5f, v3(0.0f)).x, 0.0406, 1e-4);
  near("Q31 g 0.5", lt * fwdShade(1.0f, fwdVsun(0.5f, 1.0f, false, 0.0f)) * 0.5f, 0.0203, 1e-4);
  near("Q31 aoT 0.85", lt * 0.85f * 0.5f, 0.0345, 1e-4);
  // Q31 2: with no shadow V_sun = g, so g enters the diffuse IBL twice (ratio 0: min(g, 1 + q (g - 1)))
  near("Q31 V_ibl", fwdVibl(0.5f, fwdVsun(0.5f, 1.0f, false, 0.0f), 1.0f, 0.0f), 0.5, 1e-6);
  near("Q31 V_ibl mul", fwdVibl(0.5f, 0.5f, 1.0f, 1.0f), 0.25, 1e-6);
  near("Q31 V_spec", fwdVspec(0.8f, 0.5f, 0.5f), 0.75, 1e-6);
  near("Q31 V_sun shadow", fwdVsun(0.8f, 0.5f, true, 0.0f), 0.5, 1e-6);
}

// Q30-3: the SSAO's gor_01 worked values (camera about 60 units away, fov 25, 900 lines): a paper pixel with an
// occluder 0.5 units in front of it (left of a vertical edge), the pixel 0.5, 2 and 9 px in from the edge: 0.27,
// 0.34, 0.87; a pixel 0.5 in front of a wall: 1. R 12 px (the floor) at 60 units
float ssaoEdge(float e) {
  const float px = 2.0f * 60.0f * std::tan(12.5f * 3.14159265f / 180.0f) / 900.0f;
  const V3 n = v3(0, 0, 1), p = v3(0, 0, -60);
  const float r = ssaoRadiusPx(60.0f, 2.0f, 0, 1.0f);
  float sum = 0.0f;
  for (const auto& cc : kSsaoCentre) {
    for (const auto& t : kSsaoTap) {
      const float tx = cc[0] * r + t[0], ty = cc[1] * r + t[1];
      // (left of the edge: the occluder's plane at 59.5, else the character's own plane)
      const float z = e + tx < 0.0f ? 59.5f : 60.0f;
      const V3 q = v3(tx * px * z / 60.0f, ty * px * z / 60.0f, -z);
      sum += ssaoTap(n, p, q, 0.5f);
    }
  }
  return ssaoOf(sum, 5.0f);
}
// Q30-1: the eyes' coverage (a 0.3 at LOD 1: 0.375; at LOD -2 discarded); the cards' hard cut at 0.5 / 0
void paperCut() {
  near("Q30-1 eye coverage", eyeCoverage(0.3f, 1.0f), 0.375, 1e-6);
  yes("Q30-1 eye discarded", eyeCoverage(0.3f, -2.0f) <= 0.0f);
  yes("Q30-1 cut", !paperKeep(0.5f, 0.5f) && paperKeep(0.502f, 0.5f) && !paperKeep(0.0f, 0.0f) && paperKeep(0.004f, 0.0f));
}
// Q30-2: gor_01 (P 0.9, no enhance, Ipera 1): s 0.445 gives b 0.500, stored byte 127, Vbake 0.502; EL 1.6 at s 0.5:
// L 0.0775, b 0.233; bright (P -1.3) at s 0.5: 0.65
void shade() {
  const float b = shadeB(0.445f, 0.9f, false, 0.0f, 0.0f, 1.0f);
  near("Q30-2 gor_01 b", b, 0.500, 1e-3);
  near("Q30-2 b = 0.1 + 0.9 s", shadeB(0.2f, 0.9f, false, 0.0f, 0.0f, 1.0f), 0.28, 1e-6);
  near("Q30-2 byte", shadeZ(b, 0.0f) * 255.0f, 127.0, 0);
  near("Q30-2 Vbake", shadeVbake(shadeZ(b, 0.0f), 0.0f), 0.502, 1e-3);
  near("Q30-2 enhance", shadeB(0.5f, 1.0f, false, 1.6f, 0.0f, 1.0f), 0.233, 1e-3);
  near("Q30-2 bright", shadeB(0.5f, 1.3f, true, 0.0f, 0.0f, 1.0f), 0.65, 1e-6);
  near("Q30-2 no shadowLight", shadeB(0.0f, 0.0f, false, 0.0f, 0.0f, 1.0f), 1.0, 0);
  near("Q30-2 Ipera lerp", shadeB(0.445f, 0.9f, false, 0.0f, 0.0f, 0.5f), 0.75, 1e-3);
  near("Q30-2 W", shadeVbake(shadeZ(0.5f, 0.5f), 0.5f), 0.5, 2.0 / 255.0);
}
// the forward probe shadow and the shadow factor's colour and lift (their worked numbers)
void probeShadowAndLift() {
  // gor_01 Mt_Puddle facing up: s 0.30, intensity 0.9 -> x = r = V_sun = 0.370; the sun diffuse x 0.370
  const float r = shadeB(0.30f, 0.9f, false, 0, 0, 1);
  near("probe shadow r (gor_01 puddle)", r, 0.370, 5e-4);
  const V3 sun = fwdSun(V3{0.8f, 1.0f, 0.5f}, std::sin(70.0f * 3.14159265f / 180.0f), v3(0.3f), 1.0f, 1.0f);
  near("puddle sun diffuse r", sun.x, 0.1693, 2e-4);
  near("puddle sun diffuse g", sun.y, 0.2116, 2e-4);
  near("puddle sun diffuse b", sun.z, 0.1058, 2e-4);
  const float white[3] = {1, 1, 1};
  const V3 f = shadeF(white, 1.0f, 0.0f, r, true);
  near("puddle sun x F_sun r", sun.x * f.x, 0.0626, 2e-4);
  near("puddle sun x F_sun g", sun.y * f.y, 0.0783, 2e-4);
  near("puddle sun x F_sun b", sun.z * f.z, 0.0391, 2e-4);
  near("probe shadow outside the grid (s 0): x 0.10", shadeB(0.0f, 0.9f, false, 0, 0, 1), 0.10, 1e-5);
  near("probe enhance x 0.5, EL 1.5: r 0.2537", shadeB(0.5f, 1.0f, false, 1.5f, 0, 1), 0.2537, 5e-4);
  // the lift: BS 2, begin 0, SC white -> F = V + V^3: 2 at V 1, 0.625 at 0.5; the specular's none
  near("lift BS 2 at V 1", shadeF(white, 2.0f, 0.0f, 1.0f, true).x, 2.0, 1e-6);
  near("lift BS 2 at V 0.5", shadeF(white, 2.0f, 0.0f, 0.5f, true).x, 0.625, 1e-6);
  near("spec no lift at V 0.5", shadeF(white, 2.0f, 0.0f, 0.5f, false).x, 0.5, 1e-6);
  near("BS 1: F = V (pilots)", shadeF(white, 1.0f, 0.0f, 0.37f, true).y, 0.37, 1e-6);
  const float grey[3] = {0.5f, 0.5f, 0.5f};
  near("event shadow light grey: F 1 + 0.5 (V - 1)", shadeF(grey, 1.0f, 0.0f, 0.4f, true).z, 0.7, 1e-6);
}

void ssao() {
  near("Q30-3 R floor at 60", ssaoRadiusPx(60.0f, 2.0f, 0, 1.0f), 12.0, 0);
  near("Q30-3 R c 2 at 60", ssaoRadiusPx(60.0f, 2.0f, 2, 1.0f), 26.08 * 2.0 * (1.0 / 19.0 + 0.2), 1e-3);
  near("Q30-3 silhouette edge", ssaoEdge(0.5f), 0.27, 0.01);
  near("Q30-3 2 px in", ssaoEdge(2.0f), 0.34, 0.01);
  near("Q30-3 9 px in", ssaoEdge(9.0f), 0.87, 0.01);
  near("Q30-3 wall behind", ssaoEdge(1e6f), 1.0, 0);
  near("Q30-3 w", receiveW(0.27f, 1.0f, 1.0f, 50.0f), 0.27, 1e-6);
  near("Q30-3 no-sun-shadow w", receiveWSt(kStNoSunShadow, 0.27f, 1.0f, 0.0f, 50.0f), 1.0, 0);
  yes("Q30-4 t1.a", !t1aAr(packT1a(false, false)) && !t1aAr(packT1a(true, false)) && t1aAr(packT1a(true, true)) &&
                        t1aAr(packT1a(false, true)) && packT1a(true, true) < 0.5f && packT1a(false, true) >= 0.5f);
}

// Q26b, Q27: the cascades
void cascades() {
  // Q26b 1: gor_01's 350 / 65 travels (0.073, -0.906, 0.416)
  const V3 L = shadowTravel(350.0f, 65.0f);
  near("Q26b L.x", L.x, 0.073, 1e-3);
  near("Q26b L.y", L.y, -0.906, 1e-3);
  near("Q26b L.z", L.z, 0.416, 1e-3);
  // Q26b 1: within 5 degrees of the light, up is the axis of L's smallest component (x here)
  const V3 u = lightUp(L, L);
  yes("Q26b up fallback", u.x == 1.0f && u.y == 0.0f && u.z == 0.0f);
  const V3 cd = norm(v3(0, -0.3f, -1));
  const V3 u2 = lightUp(cd, L);
  yes("Q26b up = camera forward", u2.x == cd.x && u2.y == cd.y && u2.z == cd.z);
  // Q26b 2: adjust 1, or (|c| - 0.9) / 0.1 x 20 + 1
  near("Q26b adjust far", warpAdjust(cd, L), 1.0, 0);
  near("Q26b adjust 0.95", warpAdjust(v3(0, 0, 1), norm(v3(0, std::sqrt(1.0f - 0.95f * 0.95f), 0.95f))), 11.0, 1e-3);
  // Q27 b: preset 3 (flags (1,0,1,3)) splits 5, 84.78, 200; flags.x 0 forces preset 3
  const float pf[4] = {1, 0, 1, 3}, df[4] = {100, 250, 500, 10}, dp[4] = {5, 200, 0.5f, 0};
  const Splits s3 = shadowSplits(pf, df, dp);
  yes("Q27 preset 3", s3.preset == 3 && s3.clamp);
  near("Q27 preset 3 range0", s3.range[0], 5.0, 0);
  near("Q27 preset 3 range1", s3.range[1], 84.78, 0.01);
  near("Q27 preset 3 range2", s3.range[2], 200.0, 0);
  near("Q27 preset 3 extrude", s3.extrude, 2.5, 0);
  const float zf[4] = {0, 0, 0, 7};
  yes("Q27 flags.x 0 forces 3", shadowSplits(zf, df, dp).preset == 3);
  float a = 0, b = 0;
  sliceOf(s3, 1, a, b);
  near("Q26b preset slice 1 near", a, 84.28, 0.01);
  // gor_01 (Q27): (1,0,0,0), far (160,250,500,10), extrude 2.5: manual, clamped; slices 0..160.5, 159.5..250.5
  const float gf[4] = {1, 0, 0, 0}, gd[4] = {160, 250, 500, 10}, gp[4] = {5, 200, 0.5f, 2.5f};
  const Splits sg = shadowSplits(gf, gd, gp);
  yes("Q27 gor_01 manual", sg.preset == 0 && sg.clamp);
  near("Q27 gor_01 split0", sg.range[1], 160.0, 0);
  near("Q27 gor_01 split1", sg.range[2], 250.0, 0);
  near("Q27 gor_01 extrude", sg.extrude, 2.5, 0);
  sliceOf(sg, 0, a, b);
  near("Q26b gor_01 slice 0 near", a, 0.0, 0);
  near("Q26b gor_01 slice 0 far", b, 160.5, 0);
  sliceOf(sg, 1, a, b);
  near("Q26b gor_01 slice 1 near", a, 159.5, 0);
  near("Q26b gor_01 slice 1 far", b, 250.5, 0);
  // Q27 a: the fixed box, centre +- size / 2 (gor_01 "0,2,-50", "90,4,110": x -45..45, y 0..4, z -105..5)
  const V3 bmin = v3(0 - 45, 2 - 2, -50 - 55), bmax = v3(0 + 45, 2 + 2, -50 + 55);
  near("Q27 gor_01 box z min", bmin.z, -105.0, 0);
  near("Q27 gor_01 box z max", bmax.z, 5.0, 0);
  // (each cascade's light fit: remake_casc_test.inc)
  // Q28-1: the size table (depth, blur, final) by set and cascade
  const int want[6][2][3] = {{{1024, 512, 512}, {1024, 512, 512}}, {{1024, 512, 512}, {768, 512, 768}},
                             {{1024, 512, 512}, {512, 512, 512}},  {{512, 256, 512}, {512, 256, 512}},
                             {{512, 256, 512}, {256, 256, 256}},   {{256, 256, 256}, {256, 256, 256}}};
  bool sizesOk = true;
  for (int set = 0; set <= 11; set++) {
    for (int ci = 0; ci < 2; ci++) {
      int dd = 0, bb = 0, ff = 0;
      shadowMapSizes(set, ci, dd, bb, ff);
      const int* w = want[std::max(set, 6) - 6][ci];
      sizesOk = sizesOk && dd == w[0] && bb == w[1] && ff == w[2];
    }
  }
  yes("Q28-1 map sizes", sizesOk);
  // Q28-7: gor_01's unwarped near side height (53.09 + 0.073x + 0.416z) / 0.906: 6.8 over (-45, -105)
  near("Q28-7 near side over (-45,-105)", (53.09 + 0.073 * -45 + 0.416 * -105) / 0.906, 6.8, 0.05);
  // Q26b 3: the moments; a caster nearer the light than the near side stores 0.001
  near("Q26b moment clamped caster", momentOf(0.0f, 0.0f, 0.0f), 0.001, 1e-7);
  near("Q26b moment", momentOf(0.5f, 0.0f, 0.0f), 0.501, 1e-6);
  near("Q26b moment cleared", momentOf(1.0f, 0.0f, 0.0f), 1.0, 0);
  near("Q26b moment extNewMethod", momentOf(0.5f, 1.0f, 0.004f), 0.504, 1e-6);
  // Q26b 5: the receiver's depth; nearer the light than the near side: 0 and lit
  near("Q26b receiver depth", receiverDepth(0.4f, -0.001f), 0.399, 1e-6);
  near("Q26b receiver before near side", receiverDepth(-0.2f, -0.001f), 0.0, 0);
  near("Q26b receiver lit", chebyshev(0.0f, 0.001f, 0.000001f), 1.0, 0);
  // Q26b 5: gor_01's pick: 100 cascade 0, hard; 245 cascade 1 half faded (240 -> 250); 255 lit
  float bl = 0, fd = 0;
  yes("Q26b pick 100", cascadePick(100.0f, 160.0f, 250.0f, 10.0f, 0.0f, bl, fd) == 0 && bl == 0.0f && fd == 0.0f);
  yes("Q26b pick 245", cascadePick(245.0f, 160.0f, 250.0f, 10.0f, 0.0f, bl, fd) == 1);
  near("Q26b fade 245", fd, 0.5, 1e-6);
  yes("Q26b pick 255", cascadePick(255.0f, 160.0f, 250.0f, 10.0f, 0.0f, bl, fd) == -1);
  yes("Q26b pick 159.9 hard", cascadePick(159.9f, 160.0f, 250.0f, 10.0f, 0.0f, bl, fd) == 0 && bl == 0.0f);
}

#include "remake_evf_test.inc" // (the event screen filters)
#include "remake_ssr_test.inc"  // (the screen-space reflection)
#include "remake_coat_test.inc" // (the coating)

} // namespace

#include "remake_casc_test.inc"
#include "remake_post_test.inc"
#include "remake_lamps_test.inc"
#include "remake_chars_test.inc"
#include "remake_offs_test.inc"
#include "remake_decal_test.inc"
#include "remake_nmap_test.inc" // (the normal maps)
#include "remake_lod_test.inc"  // (the model level of detail)
#include "remake_leaf_test.inc" // (the tracing-paper leaves)

int main() {
  forward();
  probeShadowAndLift();
  ssao();
  paperCut();
  shade();
  cascades();
  test_casc();
  encodings();
  rows();
  rowTable();
  albedo();
  shadowChain();
  ao();
  litSums();
  tone();
  specular();
  probes();
  leaves();
  aurora();
  test_evf();
  test_ssr();
  test_coat();
  test_post();
  test_lamps();
  test_chars();
  test_offs();
  test_decal();
  test_nmap();
  test_lod();
  test_leaf();
  std::printf("remake_deferred_test: %d checks, %d failed\n", sChecks, sFails);
  return sFails == 0 ? 0 : 1;
}
