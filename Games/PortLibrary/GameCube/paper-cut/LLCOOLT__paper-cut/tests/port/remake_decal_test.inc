// The remake look's deferred decals (port/include/port/remake_decal_math.h) against the remake's stated worked
// pixel: the box placed by its bone and #h0e31ec3668d93a34, the G-buffer point rebuilt from depth and carried into the box,
// the rect's UV, the stencil tables, the slot [0] over blend and the paste-type-1 facing. Included by
// remake_deferred_test.cpp after its check helpers (near, yes); test_decal() is called from its main().
#include "port/remake_decal_math.h"

static void test_decal() {
  using rdcl::A34, rdcl::V3, rdcl::v3;
  // the camera at the origin looking down -z (view = identity); fovy 90, aspect 1, near 1, far 100, depth 0..1:
  // z_clip = -1.010101 z_v - 1.010101, w = -z_v
  const float proj[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, -1.010101f, -1.010101f, 0, 0, -1, 0};
  // the decal: identity bone at (0, -1.5, -10), DP[1] = 4, DP[2] = 2, DP[3] = 1 -> B = diag(4, 1, 2)
  const float bone[3][4] = {{1, 0, 0, 0}, {0, 1, 0, -1.5f}, {0, 0, 1, -10}};
  const A34 b = rdcl::boxMatrix(bone, 4.0f, 2.0f, 1.0f);
  yes("decal B diag", b.m[0][0] == 4.0f && b.m[1][1] == 1.0f && b.m[2][2] == 2.0f && b.m[1][3] == -1.5f);
  A34 inv;
  yes("decal B invertible", rdcl::inverse(b, inv));
  // B^-1(P) = (P.x / 4, P.y + 1.5, (P.z + 10) / 2)
  const V3 t = rdcl::apply(inv, v3(4, 0.5f, -8));
  near("decal B^-1 x", t.x, 1.0, 1e-6);
  near("decal B^-1 y", t.y, 2.0, 1e-6);
  near("decal B^-1 z", t.z, 1.0, 1e-6);
  // the rect DP[4..7] = (0.5, 0, 1, 0.5): c10[55] = (0.5, 0.5, 0.5, 0)
  const float dp47[4] = {0.5f, 0.0f, 1.0f, 0.5f};
  float c[4];
  rdcl::rectOf(dp47, c);
  yes("decal rect", c[0] == 0.5f && c[1] == 0.5f && c[2] == 0.5f && c[3] == 0.0f);
  // the pixel: P = (1, -2, -9.5); 1. ndc (0.10526, -0.21053), uv (0.55263, 0.39474)
  const float h[4] = {1, -2, -9.5f, 1};
  float cl[4];
  rdcl::mul4(proj, h, cl);
  near("decal ndc x", cl[0] / cl[3], 0.10526, 5e-5);
  near("decal ndc y", cl[1] / cl[3], -0.21053, 5e-5);
  near("decal uv x", 0.5 * cl[0] / cl[3] + 0.5, 0.55263, 5e-5);
  near("decal uv y", 0.5 * cl[1] / cl[3] + 0.5, 0.39474, 5e-5);
  // 2. depth = 8.58586 / 9.5 = 0.903775
  near("decal depth", cl[2] / cl[3], 0.903775, 2e-6);
  // 3. the inverse projection gives P back after the divide
  float ip[16];
  yes("decal inverse projection", rdcl::inverse4(proj, ip));
  const V3 p = rdcl::viewAt(ip, 0.105263f, -0.210526f, 0.903775f);
  near("decal P x", p.x, 1.0, 2e-4);
  near("decal P y", p.y, -2.0, 2e-4);
  near("decal P z", p.z, -9.5, 2e-3);
  // 4. q = (0.25, -0.5, 0.25): kept
  const V3 q = rdcl::apply(inv, v3(1, -2, -9.5f));
  near("decal q x", q.x, 0.25, 1e-6);
  near("decal q y", q.y, -0.5, 1e-6);
  near("decal q z", q.z, 0.25, 1e-6);
  yes("decal q inside", rdcl::inside(q));
  yes("decal faces kept", rdcl::inside(v3(0.5f, -1.0f, -0.5f)) && rdcl::inside(v3(-0.5f, 0.0f, 0.5f)));
  yes("decal outside x", !rdcl::inside(v3(0.5001f, -0.5f, 0)));
  yes("decal outside y", !rdcl::inside(v3(0, 0.0001f, 0)) && !rdcl::inside(v3(0, -1.0001f, 0)));
  // 5. u0 = v0 = 0.75 -> (0.875, 0.375)
  float u = 0, v = 0;
  rdcl::uvOf(q, c, u, v);
  near("decal u1", u, 0.875, 1e-6);
  near("decal v1", v, 0.375, 1e-6);
  // 6. a = 0.50, not 0: kept (exactly 0 discards; 1/255 still writes)
  yes("decal alpha kept", rdcl::keeps(0.5f) && rdcl::keeps(1.0f / 255.0f) && !rdcl::keeps(0.0f));
  // 7. stencil 0x48 (an AR paper character): state [0] passes; as kind 0 rejected; as kind 4 passes
  yes("decal stencil none", rdcl::passArTable(rdcl::stateOf(3, false, false, false), 0x48u, true));
  yes("decal stencil kind 0", !rdcl::passArTable(rdcl::stateOf(0, false, false, false), 0x48u, true));
  yes("decal stencil kind 4", rdcl::passArTable(rdcl::stateOf(4, false, false, false), 0x48u, true));
  // (the exclude-obj quirk: the exact Less test passes a non-AR map pixel, the correct-looking one doesn't)
  yes("decal obj quirk exact", rdcl::passArTable(rdcl::kExObj, 0x80u, true));
  yes("decal obj quirk fixed", !rdcl::passArTable(rdcl::kExObj, 0x80u, false) &&
                                   rdcl::passArTable(rdcl::kExObj, 0x88u, false));
  // (the main pass: ref 0, no 0x08; an AR pixel is the re-run's alone)
  yes("decal main obj+chara", rdcl::passMainTable(rdcl::kExObjChara, 0x80u) &&
                                  !rdcl::passMainTable(rdcl::kExObjChara, 0x40u));
  yes("decal main exclude obj", !rdcl::passMainTable(rdcl::kExObj, 0x00u) &&
                                    rdcl::passMainTable(rdcl::kExObj, 0x40u));
  yes("decal AR pixel by the re-run", !rdcl::passPixel(rdcl::kNone, 0x48u, true) &&
                                          rdcl::passPixel(rdcl::kNone, 0x48u, false));
  yes("decal kind 5 all three", rdcl::stateOf(5, true, true, true) == rdcl::kReceiver);
  // 8. slot [0]: t0.rgb (0.40, 0.35, 0.30), O 0.90
  const V3 o = rdcl::overRgb(v3(0.20f, 0.15f, 0.10f), v3(0.60f, 0.55f, 0.50f), 0.5f);
  near("decal over r", o.x, 0.40, 1e-6);
  near("decal over g", o.y, 0.35, 1e-6);
  near("decal over b", o.z, 0.30, 1e-6);
  near("decal over O", rdcl::raiseO(0.80f, 0.5f), 0.90, 1e-6);
  // 9. paste type 1: A = (0, 1, 0) here; the card (N (0, 0, 1)) f = 0; a floor f = 1; a 45 degree slope f = 0.5
  const V3 a = rdcl::boxUp(inv);
  near("decal A y", a.y, 1.0, 1e-6);
  near("decal facing card", rdcl::facing(v3(0, 0, 1), a), 0.0, 1e-7);
  near("decal facing floor", rdcl::facing(v3(0, 1, 0), a), 1.0, 1e-7);
  near("decal facing 45", 0.5f * rdcl::facing(v3(0, 0.70710678f, 0.70710678f), a), 0.25, 1e-6);
  // the distance ramp's coordinate: 0 at the top face, 1 at the bottom
  near("decal atten top", rdcl::attenU(v3(0, 0, 0)), 0.0, 0);
  near("decal atten bottom", rdcl::attenU(v3(0, -1, 0)), 1.0, 0);
  // the camera (the origin) is 8.5 below the box's far edge: not inside; a box around the eye is
  yes("decal camera outside", !rdcl::cameraInside(b, inv, 1.0f));
  const float eyeBone[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0.2f}, {0, 0, 1, 0}};
  const A34 b2 = rdcl::boxMatrix(eyeBone, 4.0f, 4.0f, 1.0f);
  A34 inv2;
  yes("decal eye box", rdcl::inverse(b2, inv2) && rdcl::cameraInside(b2, inv2, 1.0f));
  // the screen rect: the worked box is in view (not culled), its rect around the pixel's ndc; a box behind the eye is
  // culled
  float r[4];
  bool full = false;
  yes("decal rect drawn", rdcl::screenRect(b, proj, 1.0f, r, full) && !full);
  yes("decal rect holds the pixel", r[0] <= 0.10526f && r[2] >= 0.10526f && r[1] <= -0.21053f && r[3] >= -0.21053f);
  const float behind[3][4] = {{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 10}};
  yes("decal behind culled", !rdcl::screenRect(rdcl::boxMatrix(behind, 1, 1, 1), proj, 1.0f, r, full));
}
