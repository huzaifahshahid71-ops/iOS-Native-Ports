// The remake look's screen-space reflection (port/include/port/remake_ssr_math.h) against the remake's worked gor_01
// floor pixel and nothing else: a stone texel (rho 177/255, F0 84/255, N up) 45 degrees below the eye (N.V 0.707),
// view depth 20, camera pitch 30; a wall hit at distance 3 of lit colour 0.25; gor_01's keys. Included by
// tests/port/remake_deferred_test.cpp (its near() / yes() helpers); main() calls test_ssr().
#include "port/remake_ssr_math.h"

static void test_ssr() {
  using namespace rssr;
  // the traced size at 1600 x 900, bufferDiv 3: 534 x 300
  yes("SSR traced width", tracedW(1600, 3.0f) == 534);
  yes("SSR traced height", tracedH(900, 3.0f, 0.0f) == 300);
  // lengths: short 4, long 30, side 3 on a floor at N.V 0.707: 5.66 and 42.4
  const float ls = rayLength(4.0f, 3.0f, 1.0f, 0.707f), ll = rayLength(30.0f, 3.0f, 1.0f, 0.707f);
  near("SSR L_s", ls, 5.66, 0.005);
  near("SSR L_l", ll, 42.4, 0.05);
  // the mark: R = (0, 0.707, -0.707), the view's +z axis (0, 0.5, 0.866): Rz = -0.259 < 0, marked
  const float rz = 0.707f * 0.5f - 0.707f * 0.866f;
  near("SSR Rz", rz, -0.259, 0.001);
  yes("SSR floor marked", marked(1.0f, 0.0f, 0.9f, rz, 0.0f));
  // the short hit at 3: dist / L_s 0.530, (0.530 - 0.2) / 0.8 = 0.4125, smoothstep 0.370, a = 0.630
  near("SSR dist / L_s", 3.0f / ls, 0.530, 0.001);
  const float a = lengthFade(3.0f, ls, 0.2f);
  near("SSR a", a, 0.630, 0.001);
  // far from the top edge: no screen fade
  near("SSR screen fade off the edge", screenFade(0.5f, 0.3f, 0.1f), 1.0, 0);
  // intensity: x 0.1, u 0.9, c 0.81, I 0.905; stored 0.25 x 0.905 = 0.226
  const float I = intensity(3.0f, 1.0f, 0.5f, 30.0f, 0.0f);
  near("SSR I", I, 0.905, 1e-4);
  const float S = 0.25f * I * sideFace(0.0f, false) * storeScale(1.0f);
  near("SSR stored rgb", S, 0.226, 0.0005);
  // the radius: 0.2 + 0.694 x 0.4 + 0.694 x 0.1 x 3 = 0.686 (depth divisor 1 at z 20), byte 175
  const float rho = 177.0f / 255.0f;
  const float r = radius(0.2f, 0.6f, 0.1f, rho, 3.0f, 20.0f);
  near("SSR radius", r, 0.686, 0.001);
  yes("SSR radius byte 175", int(std::lround(r * 255.0f)) == 175);
  // the blur: s 1.373 %, n 7.33 traced texels, delta 1, 3 pairs weighing 0.923, 0.731, 0.482
  const float r8 = 175.0f / 255.0f;
  const float n = blurN(r8, 2.0f, 534.0f, false);
  near("SSR blur n", n, 7.33, 0.005);
  const float dl = blurDelta(n, 16.0f);
  near("SSR blur delta", dl, 1.0, 0);
  yes("SSR blur 3 pairs", blurPairs(n, dl) == 3);
  near("SSR blur w1", blurFalloff(1.0f, n), 0.923, 0.001);
  near("SSR blur w2", blurFalloff(2.0f, n), 0.731, 0.0015);
  near("SSR blur w3", blurFalloff(3.0f, n), 0.482, 0.001);
  // a uniform hit region: rgb and a unchanged by the blur
  {
    float cs = S * blurColourWeight(1.0f, a), cw = blurColourWeight(1.0f, a), as = a, aw = 1.0f;
    for (int k = 1; k <= 3; k++) {
      const float w = blurFalloff(float(k), n) * (r8 / r8);
      cs += 2.0f * S * blurColourWeight(w, a);
      cw += 2.0f * blurColourWeight(w, a);
      as += 2.0f * a * w;
      aw += 2.0f * w;
    }
    near("SSR blur uniform rgb", cs / cw, S, 1e-6);
    near("SSR blur uniform a", as / aw, a, 1e-6);
  }
  // the resolve: N_fade 1, Z_fade 0.259 / 0.3 = 0.863, w = 0.630 x 0.863 = 0.544
  near("SSR N_fade", nFade(1.0f, 0.9f), 1.0, 0);
  const float zf = zFade(0.0f, rz);
  near("SSR Z_fade", zf, 0.863, 0.001);
  const float w = 0.630f * zf;
  near("SSR w", w, 0.544, 0.001);
  // PreDFG (0.0028, 0.697) at F0 0.329: E 0.231, M 1.143, E M 0.265
  const float F0 = 84.0f / 255.0f, A = 0.0028f, B = 0.697f;
  const float E = A + F0 * (B - A), M = 1.0f + F0 * (1.0f / B - 1.0f);
  near("SSR E", E, 0.231, 0.001);
  near("SSR M", M, 1.143, 0.001);
  // D 0.1, E M 0.265, IBL spec Y 0.056, sun lobe 0.207, f90' 1: about Y 0.162; a miss (w 0): 0.263
  near("SSR resolve hit", resolve(0.1f, 0.544f, 0.056f, 0.265f, 0.226f, 0.226f, 1.0f, 0.207f, 1.0f), 0.162, 0.001);
  near("SSR resolve miss", resolve(0.1f, 0.0f, 0.056f, 0.265f, 0.226f, 0.226f, 1.0f, 0.207f, 1.0f), 0.263, 1e-6);
  // the end-of-pass stencil filter: bits 0..3 zero (the after-reflection pixels keep 0x08 and their 0x01)
  yes("SSR stencil low bits cleared", stencilAfter(0x41u) == 0x40u && stencilAfter(0x0Fu) == 0x09u &&
                                          stencilAfter(0x86u) == 0x80u);
}
