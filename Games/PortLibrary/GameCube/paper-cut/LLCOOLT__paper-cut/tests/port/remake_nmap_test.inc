// The remake look's normal maps (port/include/port/remake_nmap_math.h) against the remake's worked texel: N (0, 1, 0),
// T (1, 0, 0), w +1 and a texel decoding to (0.2, -0.1), about (+26, -13) / 127. Included by
// remake_deferred_test.cpp after its check helpers (near, yes); test_nmap() is called from its main().
#include "port/remake_nmap_math.h"

static void test_nmap() {
  using rnmm::V3, rnmm::v3, rnmm::perturb, rnmm::cross, rnmm::nmZ, rnmm::snorm8, rnmm::handedness, rnmm::srtMatrix,
      rnmm::nmUv, rnmm::t1xy;
  // the texel: about (+26, -13) / 127 as sampled from the SNORM view (no x 2 - 1)
  near("nmap texel x +26/127", snorm8(26), 0.2, 0.005);
  near("nmap texel y -13/127", snorm8(-13), -0.1, 0.005);
  near("nmap snorm -128 is -1", snorm8(-128), -1.0, 1e-7);
  // the same texel from a BC5 SNORM block whose endpoints are (+26, -13) and every index 0 (the no-BC fallback)
  {
    const uint8_t blk[16] = {26, 0, 0, 0, 0, 0, 0, 0, uint8_t(int8_t(-13)), 0, 0, 0, 0, 0, 0, 0};
    int8_t px[16][2];
    rnmm::bc5sBlock(blk, px);
    yes("nmap bc5 block texel", px[0][0] == 26 && px[0][1] == -13 && px[15][0] == 26 && px[15][1] == -13);
  }
  // B = cross(N, T) w, N first: (0, 0, -1)
  const V3 b = cross(v3(0, 1, 0), v3(1, 0, 0));
  near("nmap B.x", b.x, 0.0, 1e-7);
  near("nmap B.y", b.y, 0.0, 1e-7);
  near("nmap B.z", b.z, -1.0, 1e-7);
  // nz = sqrt(0.95) = 0.97468; n = (0.2, 0.97468, 0.1), |n| = 1.000
  near("nmap nz", nmZ(0.2f, -0.1f), 0.97468, 5e-6);
  const V3 n = perturb(v3(0, 1, 0), v3(1, 0, 0), handedness(1.0f), 0.2f, -0.1f);
  near("nmap n.x", n.x, 0.2, 1e-6);
  near("nmap n.y", n.y, 0.97468, 5e-6);
  near("nmap n.z", n.z, 0.1, 1e-6);
  near("nmap |n|", std::sqrt(rnmm::dot(n, n)), 1.000, 5e-4);
  // w = -1: B = (0, 0, 1), n = (0.2, 0.97468, -0.1)
  const V3 nm = perturb(v3(0, 1, 0), v3(1, 0, 0), handedness(-1.0f), 0.2f, -0.1f);
  near("nmap w -1 n.x", nm.x, 0.2, 1e-6);
  near("nmap w -1 n.y", nm.y, 0.97468, 5e-6);
  near("nmap w -1 n.z", nm.z, -0.1, 1e-6);
  // N and T are each normalised (scaled inputs give the same n), T not orthogonalised against N
  const V3 ns = perturb(v3(0, 3, 0), v3(5, 0, 0), 1.0f, 0.2f, -0.1f);
  near("nmap scaled inputs", ns.x - n.x + ns.y - n.y + ns.z - n.z, 0.0, 1e-6);
  // with the sun overhead, the forward sun diffuse factor 0.75 (0.5 0.975 + 0.5)^2 = 0.731
  const rdm::V3 fs = rdm::fwdSun(rdm::v3(1, 1, 1), n.y, rdm::v3(1, 1, 1), 1.0f, 1.0f);
  near("nmap forward sun 0.731", fs.x, 0.731, 5e-4);
  // the deferred t1: n's encode round-trips (|n| = 1), z's sign with the AR bit in the alpha
  float xy[2];
  t1xy(v3(n.x, n.y, n.z), xy);
  const rdm::T1 t1{xy[0], xy[1], 0.0f, rdm::packT1a(n.z < 0.0f, false)};
  const rdm::V3 back = rdm::unpackNormal(t1);
  near("nmap t1 round trip x", back.x, 0.2, 2e-3);
  near("nmap t1 round trip y", back.y, 0.97468, 2e-3);
  near("nmap t1 round trip z", back.z, 0.1, 2e-3);
  t1xy(v3(nm.x, nm.y, nm.z), xy);
  yes("nmap t1 z sign, AR kept", rdm::t1aAr(rdm::packT1a(nm.z < 0.0f, true)) &&
                                     rdm::unpackNormal({xy[0], xy[1], 0.0f, rdm::packT1a(nm.z < 0.0f, true)}).z < 0.0f);
  // the identity texsrt (every texsrt0-2 of the worked item material) leaves the UVs as they are; the UV set picked
  float m[6];
  srtMatrix(1.0f, 1.0f, 0.0f, 0.0f, 0.0f, m);
  const float uv0[2] = {0.25f, 0.75f}, uv1[2] = {0.6f, 0.1f};
  float o[2];
  nmUv(true, m, uv0, uv1, o);
  yes("nmap use_normal_uv 1: UV0", std::fabs(o[0] - 0.25f) < 1e-6f && std::fabs(o[1] - 0.75f) < 1e-6f);
  nmUv(false, m, uv0, uv1, o);
  yes("nmap use_normal_uv 0: UV1", std::fabs(o[0] - 0.6f) < 1e-6f && std::fabs(o[1] - 0.1f) < 1e-6f);
}
