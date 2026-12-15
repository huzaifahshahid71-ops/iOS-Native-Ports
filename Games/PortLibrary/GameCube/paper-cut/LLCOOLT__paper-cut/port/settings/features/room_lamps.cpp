// The remake look's lamps on the deferred path (port/include/port/room_deferred_lamps.h). Game thread: the room's
// lamps (room_lamps' list: bone, table and effect lamps, their scene's colour and anim factor) into the remake room's
// units, their records in the remake's list order (every point lamp, then every spot lamp, at most 512), the shadow
// casters (at most two in total, nearest the player, points first), the dark-flame program's values and the
// darkness filter's set values, one block a frame. Render worker: the lamp shadow layers (448 x 448 RG32F, a point's
// two paraboloid halves or a spot's moments, cleared white, blurred), the block and the layers bound to the light
// pass (whose lamp loop is the WGSL below: every lamp for every pixel, which equals the remake's per-tile lists since
// a pixel outside a lamp's culling sphere gets exactly nothing from it), and the darkness filter multiplied over the
// HDR frame after the forward draws. Every formula is port/include/port/remake_lamps_math.h's.
#include "port/bg_write.h" // (portLogFlushSoon: the log macros)
#include "port/room_deferred_lamps.h"

#include <aurora/gfx.hpp>
#include <webgpu/webgpu_cpp.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "../hd/room_lamps.h"
#include "../hd/room_params.h"
#include "../hd/room_set.h"
#include "port/remake_deferred_math.h"
#include "port/remake_lamps_math.h"
#include "port/worker_pipelines.h"

extern "C" int portRemakePlayerPos(float out[3]); // (remake_3d_stage_pc.c: Mario's place, the GameCube's world)

#define LLOG(...) (std::printf("[rmlamps] " __VA_ARGS__), std::putchar('\n'), portLogFlushSoon())

namespace rlmp {

using rdm::M4;
using rdm::V3;
using rdm::v3;

// the block's layout (vec4s): the header, the rows' back-term fields, then 7 vec4s a lamp record
constexpr int kHdr = 112; // (48 + 64 rows)
constexpr int kRowsAt = 48;
constexpr int kRecVec4s = 7;
constexpr int kSlotAt = 2;     // slot s: kSlotAt + 5 s: three rows (room -> its frame), (near, far, 1 / sin, layer), Lp
constexpr int kDfAt = 12;      // the dark flame's values (6)
constexpr int kDarkAt = 18;    // the darkness filter's values (5), its lights from kDarkAt + 5 (16)

struct Pass {
  int layer = 0, slot = 0, kind = 0; // kind: 1 a point's front half, 2 its back half, 3 a spot
  bool flip = false;
  aurora::gfx::Range u{};
};

struct Frame {
  std::vector<float> block;      // (vec4s)
  std::vector<rlm::Rec> recs;    // (for the check)
  float rowBack[64][4]{};        // e16, e20, e32, e88
  bool darkProgram = false;
  float pointDarkness = 100.0f, bias = 0.25f, clipDist = 0.5f;
  int slots = 0;
  bool slotSpot[2]{}, slotRecv[2]{};
  M4 slotM[2];
  float slotNear[2]{}, slotFar[2]{}, slotInvSin[2]{};
  V3 slotPos[2];
  int slotLayer[2]{};
  M4 vr;          // view -> room
  float toRoom[3][3]{};
  rlm::DarkFlame df;
  bool darkFilter = false;
  std::vector<Pass> passes;
  aurora::gfx::Range buf{};
};

namespace {

// ---------------------------------------------------------------------------------------- the set's values ---
// the darkness filter's keys (CRC-32 of "/block/name"): every key but mode keeps its last value when a set leaves it
// out (the exchange's default is the member's current value); mode is 5 before each read
struct Darkness {
  bool visible = false, customFade = false, special = false;
  int mode = 5;
  float fadeWidth = 0.0f, fadeExp = 1.0f, specialId = -1.0f, specialI = 1.0f, lightIntensity = 1.0f;
  float def[3] = {0.12f, 0.06f, 0.12f}, pera[3] = {0.2f, 0.12f, 0.2f}, bg[3] = {0.12f, 0.06f, 0.12f};
};
constexpr uint32_t kDfVisible = 0x6a6da974u, kDfMode = 0x978d609eu, kDfCustomFade = 0xab3a3af0u,
                   kDfFadeWidth = 0x58f91cb8u, kDfFadeExp = 0x07872026u, kDfSpecialOn = 0x94ea8a41u,
                   kDfSpecialId = 0xe342bdc6u, kDfSpecialI = 0x5790b86au, kDfDefault = 0x9ca8b654u,
                   kDfPera = 0x43e35a4eu, kDfBg = 0xb7491e59u;
// the receive's and the casters' keys
constexpr uint32_t kRsPointDark = 0xdac05e68u, kRsBias = 0xe56c6ffbu, kOsClip = 0x826105b7u;

struct SetVals {
  std::string name;
  Darkness dark;
  float pointDarkness = 100.0f, bias = 0.25f, clipDist = 0.5f;
};
SetVals sSet;

void readSet(const std::string& root, const std::string& name) {
  if (name == sSet.name) {
    return;
  }
  sSet.name = name;
  sSet.dark.mode = 5;
  sSet.pointDarkness = 100.0f, sSet.bias = 0.25f, sSet.clipDist = 0.5f;
  const rset::Entries* e = name.empty() ? nullptr : rset::raw(root, rset::Src::Room, rset::crc(name.c_str()));
  if (e == nullptr) {
    return;
  }
  Darkness& d = sSet.dark;
  auto rgb = [](const std::string& v, float out[3]) {
    float c[3];
    if (rset::values(v, c, 3) == 3) {
      std::copy(c, c + 3, out);
    }
  };
  for (const auto& [k, v] : *e) {
    switch (k) {
    case kDfVisible: d.visible = rset::value(v) == 1.0f; break;
    case kDfMode: d.mode = int(rset::value(v)); break;
    case kDfCustomFade: d.customFade = rset::value(v) != 0.0f; break;
    case kDfFadeWidth: d.fadeWidth = rset::value(v); break;
    case kDfFadeExp: d.fadeExp = rset::value(v); break;
    case kDfSpecialOn: d.special = rset::value(v) != 0.0f; break;
    case kDfSpecialId: d.specialId = rset::value(v); break;
    case kDfSpecialI: d.specialI = rset::value(v); break;
    case kDfDefault: rgb(v, d.def); break;
    case kDfPera: rgb(v, d.pera); break;
    case kDfBg: rgb(v, d.bg); break;
    case kRsPointDark: sSet.pointDarkness = rset::value(v); break;
    case kRsBias: sSet.bias = rset::value(v); break;
    case kOsClip: sSet.clipDist = rset::value(v); break;
    default: break;
    }
  }
}

// the dark-flame program's values: the remake's other.data set "dark_flame" (H 1, S 0, V 1, R 0, G 0, B 1; bright
// 2.9 x 3, intensity 0.7; weights org / spc S 10 / 2, V 0 / 10, R 0 / 10, G 10 / 0, B 0 / 10). We read no
// other.data, so its stated values stand in
rlm::DarkFlame darkFlameSet() {
  rlm::DarkFlame df;
  df.S = 0.0f, df.V = 1.0f, df.R = 0.0f, df.G = 0.0f, df.B = 1.0f;
  rlm::dfWeights(10, 2, df.wS);
  rlm::dfWeights(0, 10, df.wV);
  rlm::dfWeights(0, 10, df.wR);
  rlm::dfWeights(10, 0, df.wG);
  rlm::dfWeights(0, 10, df.wB);
  df.bright = v3(2.9f);
  df.intensity = 0.7f;
  return df;
}

// ------------------------------------------------------------------------------------------ matrices ---
M4 rows34(const float m[3][4]) {
  M4 r = rdm::m4Id();
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      r.m[i][j] = m[i][j];
    }
  }
  return r;
}
float det3x3(const M4& a) {
  return a.m[0][0] * (a.m[1][1] * a.m[2][2] - a.m[1][2] * a.m[2][1]) -
         a.m[0][1] * (a.m[1][0] * a.m[2][2] - a.m[1][2] * a.m[2][0]) +
         a.m[0][2] * (a.m[1][0] * a.m[2][1] - a.m[1][1] * a.m[2][0]);
}
V3 point(const M4& m, V3 p) { return rdm::xformDiv(m, p); }
V3 dirOf(const M4& m, V3 d) {
  return v3(m.m[0][0] * d.x + m.m[0][1] * d.y + m.m[0][2] * d.z, m.m[1][0] * d.x + m.m[1][1] * d.y + m.m[1][2] * d.z,
            m.m[2][0] * d.x + m.m[2][1] * d.y + m.m[2][2] * d.z);
}
// a spot's view: a look-at from the lamp along its travel, up +Y (+Z when the beam runs along Y: the cone is round,
// so any turn about its axis gives the same shadow as long as the caster and the receiver share it)
M4 spotView(V3 pos, V3 travel) {
  V3 up = v3(0.0f, 1.0f, 0.0f);
  if (rdm::len(rdm::cross(up, travel)) < 1e-4f) {
    up = v3(0.0f, 0.0f, 1.0f);
  }
  return rdm::lookAt(pos, pos + travel, up);
}

std::shared_ptr<Frame> sPending; // (game thread)

void put(std::vector<float>& b, int at, float x, float y, float z, float w) {
  float* o = &b[size_t(at) * 4];
  o[0] = x, o[1] = y, o[2] = z, o[3] = w;
}

} // namespace

// ------------------------------------------------------------------------------------------ the game thread ---
void gameFrame(const float camView[3][4], const rdef::Light& L, const std::string& root) {
  sPending.reset();
  if (!rdef::on()) {
    return;
  }
  auto f = std::make_shared<Frame>();
  const rprm::Room& room = rprm::room();
  readSet(root, room.ok ? room.name : std::string());
  f->vr = rows34(L.viewToRoomPos);
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      f->toRoom[i][j] = L.viewToRoom[i][j];
    }
  }
  const M4 w2r = f->vr * rows34(camView); // (the GameCube's world -> the remake room)
  f->pointDarkness = sSet.pointDarkness;
  f->bias = sSet.bias;
  f->clipDist = sSet.clipDist;
  // the lamps: room_lamps' list in its creation order, every point lamp first, then every spot lamp; lit ones only
  std::vector<rlamp::DumpLamp> all;
  rlamp::dumpLamps(all);
  std::vector<rlm::Lamp> list;
  for (int pass = 0; pass < 2; pass++) {
    for (const rlamp::DumpLamp& d : all) {
      if (d.spot != (pass == 1)) {
        continue;
      }
      rlm::Lamp l;
      l.spot = d.spot;
      l.pos = point(w2r, v3(d.pos[0], d.pos[1], d.pos[2]));
      l.travel = rdm::norm(dirOf(w2r, v3(d.dir[0], d.dir[1], d.dir[2])));
      l.rgb = v3(d.rgb[0], d.rgb[1], d.rgb[2]);
      l.intensity = d.intensity;
      l.anim = d.anim;
      // (an effect's lamp: never scaled with the probes, no back surface; its cast flag isn't handed over: none)
      l.probeFactor = d.fx ? 1.0f : d.scale;
      l.inner = d.inner, l.outer = d.outer;
      l.coneIn = d.coneIn, l.coneOut = d.coneOut;
      l.castShadow = d.shadow && !d.fx;
      l.back = d.back && !d.fx;
      l.noDiffuse = d.noDiffuse;
      l.darkFlame = d.darkFlame && !d.spot;
      l.cookie = d.cookie && !d.spot;
      l.cookieNear = d.cookieNear;
      l.channel = d.channel ? 1 : 0;
      l.wrap = d.wrap, l.spec = d.spec;
      if (rlm::lampLit(l) && int(list.size()) < rlm::kMaxLamps) {
        list.push_back(l);
      }
    }
  }
  // the casters (/env/dynShadowOn): nearest the player, at most two, points first
  float pw[3] = {0, 0, 0};
  V3 player = point(f->vr, v3(0.0f)); // (no player: the eye)
  if (portRemakePlayerPos(pw) != 0) {
    player = point(w2r, v3(pw[0], pw[1], pw[2]));
  }
  int pick[rlm::kMaxCasters];
  f->slots = rlm::pickCasters(list, player, room.ok ? room.dynShadow : true, pick);
  std::vector<int> slotOf(list.size(), -1);
  for (int s = 0; s < f->slots; s++) {
    const rlm::Lamp& l = list[size_t(pick[s])];
    slotOf[size_t(pick[s])] = s;
    f->slotSpot[s] = l.spot;
    f->slotFar[s] = l.outer;
    f->slotNear[s] = rlm::shadowNear(l.outer);
    f->slotPos[s] = l.pos;
    f->slotInvSin[s] = l.spot ? 1.0f / std::max(std::sin(rlm::rad(l.coneOut) * 0.5f), 1e-4f) : 0.0f;
    f->slotLayer[s] = rlm::shadowLayer(l.spot, s);
    if (l.spot) {
      f->slotM[s] = spotView(l.pos, l.travel);
    } else {
      f->slotM[s] = rdm::m4Id();
      f->slotM[s].m[0][3] = -l.pos.x, f->slotM[s].m[1][3] = -l.pos.y, f->slotM[s].m[2][3] = -l.pos.z;
    }
  }
  // the dark-flame program: the switch on and a dark-flame lamp in the list
  bool anyDark = false;
  for (const rlm::Lamp& l : list) {
    anyDark = anyDark || l.darkFlame;
  }
  f->darkProgram = room.ok && room.darkFlame && anyDark;
  f->df = darkFlameSet();
  // the records (cookie slots 1..4 in list order, then round again)
  int cookies = 0;
  f->recs.reserve(list.size());
  for (size_t i = 0; i < list.size(); i++) {
    const rlm::Lamp& l = list[i];
    const int cs = l.cookie ? (cookies++ % 4) + 1 : 0;
    f->recs.push_back(rlm::record(l, rlm::lampK(l), slotOf[i], cs));
  }
  // the rows' back-term fields: the paper characters' rows 14 / 15 e20 1, e16 0, e88 0.2; every other row (and id 0)
  // 0; e32 1 everywhere
  for (int r = 0; r < 64; r++) {
    const bool pera = r == 14 || r == 15;
    f->rowBack[r][0] = 0.0f;
    f->rowBack[r][1] = pera ? 1.0f : 0.0f;
    f->rowBack[r][2] = 1.0f;
    f->rowBack[r][3] = pera ? 0.2f : 0.0f;
  }
  // the darkness filter: shown, mode 7 (the lamp-driven one; the other modes draw darkness models we don't have, and
  // their composite over the white scratch is 1)
  const Darkness& dk = sSet.dark;
  f->darkFilter = dk.visible && dk.mode == 7;
  std::vector<V3> dlp;
  std::vector<float> dlr;
  for (const rlm::Lamp& l : list) {
    if (!l.spot && l.darkFlame && int(dlp.size()) < rlm::kDarkLights) {
      dlp.push_back(l.pos);
      dlr.push_back(std::clamp(l.outer, 0.02f, 200.0f));
    }
  }
  // the block
  const size_t n = f->recs.size();
  f->block.assign((size_t(kHdr) + n * kRecVec4s) * 4, 0.0f);
  std::vector<float>& b = f->block;
  put(b, 0, float(n), f->darkProgram ? 1.0f : 0.0f, f->pointDarkness, f->bias);
  put(b, 1, f->slots > 0 ? (f->slotSpot[0] ? 2.0f : 1.0f) : 0.0f, f->slots > 1 ? (f->slotSpot[1] ? 2.0f : 1.0f) : 0.0f,
      0.0f, 0.0f);
  for (int s = 0; s < f->slots; s++) {
    const int at = kSlotAt + 5 * s;
    for (int i = 0; i < 3; i++) {
      put(b, at + i, f->slotM[s].m[i][0], f->slotM[s].m[i][1], f->slotM[s].m[i][2], f->slotM[s].m[i][3]);
    }
    put(b, at + 3, f->slotNear[s], f->slotFar[s], f->slotInvSin[s], float(f->slotLayer[s]));
    put(b, at + 4, f->slotPos[s].x, f->slotPos[s].y, f->slotPos[s].z, 0.0f);
  }
  const rlm::DarkFlame& df = f->df;
  put(b, kDfAt, df.S, df.V, df.R, df.G);
  put(b, kDfAt + 1, df.B, df.intensity, 0.0f, 0.0f);
  put(b, kDfAt + 2, df.wS[0], df.wS[1], df.wV[0], df.wV[1]);
  put(b, kDfAt + 3, df.wR[0], df.wR[1], df.wG[0], df.wG[1]);
  put(b, kDfAt + 4, df.wB[0], df.wB[1], 0.0f, 0.0f);
  put(b, kDfAt + 5, df.bright.x, df.bright.y, df.bright.z, 0.0f);
  put(b, kDarkAt, f->darkFilter ? 1.0f : 0.0f, dk.customFade ? 1.0f : 0.0f, dk.fadeWidth, dk.fadeExp);
  put(b, kDarkAt + 1, dk.lightIntensity, dk.special ? 1.0f : 0.0f, dk.specialId, dk.specialI);
  put(b, kDarkAt + 2, dk.def[0], dk.def[1], dk.def[2], float(dlp.size()));
  put(b, kDarkAt + 3, dk.pera[0], dk.pera[1], dk.pera[2], 0.0f);
  put(b, kDarkAt + 4, dk.bg[0], dk.bg[1], dk.bg[2], 0.0f);
  for (size_t i = 0; i < dlp.size(); i++) {
    put(b, kDarkAt + 5 + int(i), dlp[i].x, dlp[i].y, dlp[i].z, dlr[i]);
  }
  for (int r = 0; r < 64; r++) {
    put(b, kRowsAt + r, f->rowBack[r][0], f->rowBack[r][1], f->rowBack[r][2], f->rowBack[r][3]);
  }
  for (size_t i = 0; i < n; i++) {
    const rlm::Rec& r = f->recs[i];
    const int at = kHdr + int(i) * kRecVec4s;
    put(b, at, r.pos.x, r.pos.y, r.pos.z, r.invInner);
    put(b, at + 1, r.axis.x, r.axis.y, r.axis.z, r.isSpot);
    put(b, at + 2, r.inner, r.S, r.cosIn, r.outerCos);
    put(b, at + 3, r.col.x, r.col.y, r.col.z, r.cull);
    put(b, at + 4, r.back.x, r.back.y, r.back.z, r.backAdd);
    put(b, at + 5, float(r.shadowType), float(r.cookieSlot), float(r.cookieNear), float(r.channel));
    put(b, at + 6, r.wrap, r.spec, r.dark, 0.0f);
  }
  static size_t toldN = ~size_t(0);
  static int toldSlots = -1;
  if (toldN != n || toldSlots != f->slots) {
    toldN = n;
    toldSlots = f->slots;
    LLOG("lamps: %zu in the list, %d shadow caster(s)%s%s", n, f->slots, f->darkProgram ? ", dark flame" : "",
         f->darkFilter ? ", darkness filter" : "");
  }
  sPending = std::move(f);
}

std::shared_ptr<Frame> take(const float proj[16]) {
  std::shared_ptr<Frame> f = std::move(sPending);
  sPending.reset();
  if (!f) {
    return nullptr;
  }
  // the receive's point slots: only when the slot's sphere (its place, its range) meets the camera's frustum
  M4 inv;
  const bool haveInv = rdm::inverse(f->vr, inv);
  const float units = rdm::len(v3(f->vr.m[0][0], f->vr.m[1][0], f->vr.m[2][0])); // (room units a view unit)
  auto row = [&](int i) { return &proj[i * 4]; };
  for (int s = 0; s < f->slots; s++) {
    f->slotRecv[s] = true;
    if (f->slotSpot[s] || !haveInv || !(units > 0.0f)) {
      continue;
    }
    const V3 c = point(inv, f->slotPos[s]);
    const float r = f->slotFar[s] / units;
    for (int k = 0; k < 4; k++) {
      const float* a = row(k / 2);
      const float sg = k % 2 == 0 ? 1.0f : -1.0f;
      const float* w = row(3);
      const float nx = w[0] + sg * a[0], ny = w[1] + sg * a[1], nz = w[2] + sg * a[2], nd = w[3] + sg * a[3];
      const float nl = std::sqrt(nx * nx + ny * ny + nz * nz);
      if (nl > 0.0f && (nx * c.x + ny * c.y + nz * c.z + nd) / nl < -r) {
        f->slotRecv[s] = false;
      }
    }
    if (c.z - r > 0.0f) {
      f->slotRecv[s] = false; // (all of it behind the eye)
    }
  }
  for (int s = 0; s < f->slots; s++) {
    if (!f->slotRecv[s]) {
      f->block[4 + size_t(s)] = 0.0f; // (its channel stays 1)
    }
  }
  f->buf = aurora::gfx::push_storage(reinterpret_cast<const uint8_t*>(f->block.data()), f->block.size() * 4);
  if (f->buf.size == 0) {
    return nullptr;
  }
  // the shadow passes: per slot its layers (a point's front then back half, a spot's one), each one's view (view
  // space -> the lamp's frame, room units) as the casters' uniform; their winding against the camera's
  const bool camMirror = proj[0] * proj[5] < 0.0f;
  const bool roomMirror = det3x3(f->vr) < 0.0f;
  for (int s = 0; s < f->slots; s++) {
    if (!f->slotRecv[s]) {
      continue;
    }
    const M4 mv = f->slotM[s] * f->vr;
    const int kinds = f->slotSpot[s] ? 1 : 2;
    for (int h = 0; h < kinds; h++) {
      Pass ps;
      ps.slot = s;
      ps.kind = f->slotSpot[s] ? 3 : 1 + h;
      ps.layer = f->slotLayer[s] + (f->slotSpot[s] ? 0 : h);
      // (a spot looks down its -z as the camera does; a paraboloid half looks down +z: mirrored)
      const bool lampMirror = f->slotSpot[s] ? roomMirror : !roomMirror;
      ps.flip = lampMirror != camMirror;
      float u[20] = {};
      for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
          u[i * 4 + j] = mv.m[i][j];
        }
      }
      u[12] = f->clipDist; // (row 3: only the result's w, never read; it carries the clip distance)
      u[15] = 1.0f;
      u[16] = float(ps.kind);
      u[17] = f->slotNear[s];
      u[18] = f->slotFar[s];
      u[19] = f->slotInvSin[s];
      ps.u = aurora::gfx::push_uniform(reinterpret_cast<const uint8_t*>(u), sizeof u);
      if (ps.u.size != 0) {
        f->passes.push_back(ps);
      }
    }
  }
  return f;
}

unsigned casterSlots(const Frame& f, const float centreView[3], float radius) {
  unsigned bits = 0;
  const float units = rdm::len(v3(f.vr.m[0][0], f.vr.m[1][0], f.vr.m[2][0]));
  const V3 c = point(f.vr, v3(centreView[0], centreView[1], centreView[2]));
  for (int s = 0; s < f.slots; s++) {
    if (rdm::len(c - f.slotPos[s]) <= f.slotFar[s] + radius * units) {
      bits |= 1u << s;
    }
  }
  return bits;
}

// --------------------------------------------------------------------------------------------- the WGSL ---
// (appended to the light pass's module: lu, view_at, room_pos, room_dir, the G-buffer bindings are its own)
const char* wgsl() {
  return R"(
// the lamp block (binding 26): the header (80 vec4s), then 7 vec4s a record; the lamp shadow layers (binding 27)
@group(0) @binding(26) var<storage, read> lmp: array<vec4f>;
@group(0) @binding(27) var omni: texture_2d_array<f32>;
const LMP_HDR = 112u;
const LMP_ROWS = 48u;
var<private> t_lmp = vec3f(0.0);
var<private> t_lmom = vec4f(1.0);
var<private> t_lsh = vec4f(1.0, 1.0, 0.0, 0.0);
var<private> t_lalb = vec3f(0.0);

fn lmp_att(d: f32, r: f32, s: f32) -> f32 {
  let x = d * r;
  return max(0.0, 1.0 / (1.0 + x * x) - s) / max(1.0 - s, 1e-6);
}
fn lmp_cone(c_raw: f32, ci: f32, co: f32) -> f32 {
  let c = clamp(c_raw, 0.0, 1.0);
  if (c >= ci) {
    return 1.0;
  }
  if (c < co) {
    return 0.0;
  }
  let t = (c - co) / max(ci - co, 1e-6);
  return t * t;
}
fn lmp_diff(nl: f32, r: f32, d: f32, w: f32) -> f32 {
  let nlc = max(nl, 0.0);
  let q = 1.0 + r * d;
  return max(0.0, mix(nl, nlc + (1.0 - nlc) / (q * q), w));
}
fn lmp_dv(rough: f32, nh: f32, lh: f32) -> f32 {
  let a = max(rough, 0.04);
  let a4 = a * a * a * a;
  let den = nh * nh * (a4 - 1.0) + 1.0;
  return a4 / max(4.0 * 3.14159265 * (a + 0.5) * lh * lh * den * den, 1e-4);
}
// (a record's culling sphere: nothing reaches a pixel outside it)
fn lmp_out(b: u32, p: vec3f) -> bool {
  let r0 = lmp[b];
  let r1 = lmp[b + 1u];
  let r3 = lmp[b + 3u];
  return length(p - (r0.xyz - r1.xyz * r3.w)) > r3.w;
}

// the lamp shadow layers: a bilinear fetch of the moments, the border white
fn omni_t(layer: i32, i: vec2i) -> vec2f {
  let s = vec2i(textureDimensions(omni).xy);
  if (any(i < vec2i(0)) || any(i >= s)) {
    return vec2f(1.0);
  }
  return textureLoad(omni, i, layer, 0).rg;
}
fn omni_m(layer: i32, xy: vec2f) -> vec2f {
  // (xy -1..1 as the casters' clip: y up, the texture's rows down)
  let uv = vec2f(xy.x * 0.5 + 0.5, 0.5 - xy.y * 0.5);
  let t = uv * vec2f(textureDimensions(omni).xy) - vec2f(0.5);
  let i = vec2i(floor(t));
  let f = t - floor(t);
  let a = omni_t(layer, i);
  let b = omni_t(layer, i + vec2i(1, 0));
  let c = omni_t(layer, i + vec2i(0, 1));
  let d = omni_t(layer, i + vec2i(1, 1));
  return mix(mix(a, b, f.x), mix(c, d, f.x), f.y);
}
// one slot's receive at room point p (normal n): a point's VSM through its paraboloid halves (P + 0.5 N), a spot's
// moments; kept to 8 bits as the receive's RGBA8 target holds it
fn omni_recv(s: u32, p: vec3f, n: vec3f) -> f32 {
  let kind = i32(lmp[1][s] + 0.5);
  if (kind == 0) {
    return 1.0;
  }
  let at = 2u + 5u * s;
  let m0 = lmp[at];
  let m1 = lmp[at + 1u];
  let m2 = lmp[at + 2u];
  let pr = lmp[at + 3u];
  let lp = lmp[at + 4u].xyz;
  let near = pr.x;
  let far = pr.y;
  let dk = lmp[0].z;
  var res = 1.0;
  if (kind == 1) {
    let q = vec4f(p + 0.5 * n, 1.0);
    let pl = vec3f(dot(m0, q), dot(m1, q), dot(m2, q));
    let l = max(length(pl), 1e-6);
    let d = pl / l;
    let back = !(d.z > 0.0);
    let k = 1.0 / (1.0 + abs(d.z));
    let xy = vec2f(select(d.x, -d.x, back) * k, d.y * k);
    let dn = (l - near) / (far - near);
    let mom = omni_m(i32(pr.w + 0.5) + select(0, 1, back), xy);
    t_lmom[s * 2u] = mom.x;
    t_lmom[s * 2u + 1u] = mom.y;
    var vis = 1.0;
    if (dn > mom.x) {
      let v = abs(mom.y - mom.x * mom.x);
      let e = dn - mom.x;
      vis = clamp((v / max(v + e * e, 1e-30) - 0.85) / 0.15, 0.0, 1.0);
    }
    let dv = p - lp;
    let dl = length(dv);
    let kk = dl / (far - near);
    let fa = select(0.0, clamp(dot(n, dv / dl), 0.0, 1.0), dl > 0.0);
    res = mix(1.0 - dk / 100.0, 1.0, clamp(vis + kk * kk * kk * kk + fa, 0.0, 1.0));
  } else {
    let q = vec4f(p, 1.0);
    let pl = vec3f(dot(m0, q), dot(m1, q), dot(m2, q));
    if (pl.z < 0.0) {
      let l = length(pl);
      let rr = l + 0.01;
      let xy = pl.xy / rr * pr.z;
      let dn = (l - lmp[0].w - near) / (far - near);
      let mom = omni_m(i32(pr.w + 0.5), xy);
      t_lmom[s * 2u] = mom.x;
      t_lmom[s * 2u + 1u] = mom.y;
      var pp = 1.0;
      if (dn > mom.x) {
        let v = abs(mom.y - mom.x * mom.x);
        let e = dn - mom.x;
        pp = v / max(v + e * e, 1e-30);
      }
      res = mix(1.0 - dk / 100.0, 1.0, clamp((pp - 0.5) * 2.0, 0.0, 1.0));
    }
  }
  return round(clamp(res, 0.0, 1.0) * 255.0) / 255.0;
}

// the dark-flame program's albedo recolour (no change in the other programs): w from the tile's dark-flame lamps,
// A' = mix(A, R x bright, amt). v, n view space; row the material row
fn lamps_albedo(a: vec3f, n_v: vec3f, v: vec3f, row_raw: u32) -> vec3f {
  t_lalb = a;
  if (lmp[0].y < 0.5) {
    return a;
  }
  let id = min(row_raw, 63u);
  if (id == 14u || id == 15u) {
    return a;
  }
  let p = room_pos(v);
  let n = normalize(room_dir(n_v));
  let cnt = u32(lmp[0].x + 0.5);
  var w = 0.0;
  for (var i = 0u; i < cnt; i++) {
    let b = LMP_HDR + i * 7u;
    let r6 = lmp[b + 6u];
    if (r6.z < 0.5 || lmp_out(b, p)) {
      continue;
    }
    let r0 = lmp[b];
    let r1 = lmp[b + 1u];
    let r2 = lmp[b + 2u];
    let r3 = lmp[b + 3u];
    let lv = r0.xyz - p;
    let d = length(lv);
    let l = select(vec3f(0.0), lv / d, d > 0.0);
    let at = lmp_att(d, r0.w, r2.y);
    let sp = select(1.0, lmp_cone(dot(l, r1.xyz), r2.z, r2.w), r1.w > 0.0);
    w += (r3.x + r3.y + r3.z) / 3.0 / 3.14159265 * at * sp * lmp_diff(dot(n, l), r0.w, d, r6.x);
  }
  let f0 = lmp[12];
  let f1 = lmp[13];
  let ws = lmp[14];
  let wr = lmp[15];
  let wb = lmp[16];
  let amt = min(min(w, 1.0) * f1.y, 1.0);
  let vmax = max(a.r, max(a.g, a.b));
  let vmin = min(a.r, min(a.g, a.b));
  let sa = select(0.0, (vmax - vmin) / vmax, vmax > 0.0);
  let s2 = sa * ws.x + f0.x * ws.y;
  let v2 = vmax * ws.z + f0.y * ws.w;
  let c = vec3f(a.r * wr.x + f0.z * wr.y, a.g * wr.z + f0.w * wr.w, a.b * wb.x + f1.x * wb.y);
  let mm = max(c.r, max(c.g, c.b));
  let mn = min(c.r, min(c.g, c.b));
  let k = select(0.0, mm * s2 / (mm - mn), mm != mn);
  let dd = vec3f(mm) + (c - vec3f(mm)) * k;
  let md = max(dd.r, max(dd.g, dd.b));
  let rr = select(dd * (v2 / md), dd, md < 1e-4);
  let o = mix(a, rr * lmp[17].rgb, amt);
  t_lalb = o;
  return o;
}

// the deferred light's lamps (every lamp of the list; the tile lists hold the same lamps): per lamp the front term
// C att spot mask cookie shadow (dA e24 diffTerm / pi + F0c e28 s nlc D_V) and the back term B att spot mask
// (g e20 + e16) T dA min(rec+0x4c + e32, 1); the dark-flame program's dark-flame lamps add none. v, n view space; a
// the albedo, da its diffuse part, f0c the lamp specular colour; row the material row; r0, r3 its rows' first and
// last vec4 (e0, e4, _, e24; _, _, _, e28); g2 the material target
fn lamps_px(v: vec3f, n_v: vec3f, da: vec3f, f0c: vec3f, g2: vec4f, row: u32, r0: vec4f, r3: vec4f) -> vec3f {
  let cnt = u32(lmp[0].x + 0.5);
  t_lmp = vec3f(0.0);
  t_lmom = vec4f(1.0);
  t_lsh = vec4f(1.0, 1.0, 0.0, f32(cnt));
  if (cnt == 0u) {
    return vec3f(0.0);
  }
  let p = room_pos(v);
  let n = normalize(room_dir(n_v));
  let vv = normalize(room_pos(vec3f(0.0)) - p);
  let sh_y = omni_recv(0u, p, n);
  let sh_z = omni_recv(1u, p, n);
  t_lsh = vec4f(sh_y, sh_z, 0.0, f32(cnt));
  let rough = clamp(g2.g, 0.0, 1.0);
  let id = row;
  let eb = lmp[LMP_ROWS + min(row, 63u)]; // (e16, e20, e32, e88)
  let e4 = r0.y;
  let e24 = r0.w;
  let e28 = r3.w;
  let dark = lmp[0].y > 0.5;
  var sum = vec3f(0.0);
  for (var i = 0u; i < cnt; i++) {
    let b = LMP_HDR + i * 7u;
    let r6 = lmp[b + 6u];
    if ((dark && r6.z > 0.5) || lmp_out(b, p)) {
      continue;
    }
    let q0 = lmp[b];
    let q1 = lmp[b + 1u];
    let q2 = lmp[b + 2u];
    let q3 = lmp[b + 3u];
    let q4 = lmp[b + 4u];
    let q5 = lmp[b + 5u];
    let lv = q0.xyz - p;
    let d = length(lv);
    let l = select(vec3f(0.0), lv / d, d > 0.0);
    let at = lmp_att(d, q0.w, q2.y);
    let sp = select(1.0, lmp_cone(dot(l, q1.xyz), q2.z, q2.w), q1.w > 0.0);
    let mask = select(1.0, 0.0, q5.w >= 1.0 && (id == 14u || id == 15u));
    let nl = dot(n, l);
    let nlc = max(nl, 0.0);
    let diff = da * (e24 * lmp_diff(nl, q0.w, d, r6.x) / 3.14159265);
    let h = normalize(vv + l);
    let spec = f0c * (e28 * r6.y * nlc * lmp_dv(rough, clamp(dot(n, h), 0.0, 1.0), clamp(dot(l, h), 0.0, 1.0)));
    // (the cookie: one cube for every cookie lamp, white until it is read, black inside its near cut)
    let ck = select(1.0, select(0.0, 1.0, d >= q5.z * 0.1), q5.y > 0.5);
    let ty = i32(q5.x + 0.5);
    let sh = select(select(1.0, sh_z, ty == 2), sh_y, ty == 1);
    let front = q3.rgb * (at * sp * mask * ck * sh) * (diff + spec);
    let tb = clamp(dot(-l, vv), 0.0, 1.0);
    let g = exp2(2.0 * tb - 2.0);
    let tt = select(g2.b * (1.0 - e4), eb.w, eb.w >= 0.0);
    let back = q4.rgb * (at * sp * mask * (g * eb.y + eb.x) * tt * min(q4.w + eb.z, 1.0)) * da;
    sum += front + back;
  }
  t_lmp = sum;
  return sum;
}

// the forward draws' lamps (forward/base with apply_dynamic_light): the list's lamps with the same fall-off, cone,
// wrap and D_V; diffuse a e24 diffTerm 0.75 / pi, specular the scalar F0 e28 s nlc D_V; no shadow, mask, back term,
// cookie or dark-flame handling. v, n view space
fn lamps_fwd(v: vec3f, n_v: vec3f, a: vec3f, f0: f32, rough: f32, e24: f32, e28: f32) -> vec3f {
  let cnt = u32(lmp[0].x + 0.5);
  if (cnt == 0u) {
    return vec3f(0.0);
  }
  let p = room_pos(v);
  let n = normalize(room_dir(n_v));
  let vv = normalize(room_pos(vec3f(0.0)) - p);
  var sum = vec3f(0.0);
  for (var i = 0u; i < cnt; i++) {
    let b = LMP_HDR + i * 7u;
    if (lmp_out(b, p)) {
      continue;
    }
    let q0 = lmp[b];
    let q1 = lmp[b + 1u];
    let q2 = lmp[b + 2u];
    let q3 = lmp[b + 3u];
    let r6 = lmp[b + 6u];
    let lv = q0.xyz - p;
    let d = length(lv);
    let l = select(vec3f(0.0), lv / d, d > 0.0);
    let at = lmp_att(d, q0.w, q2.y);
    let sp = select(1.0, lmp_cone(dot(l, q1.xyz), q2.z, q2.w), q1.w > 0.0);
    let nl = dot(n, l);
    let h = normalize(vv + l);
    let diff = a * (e24 * lmp_diff(nl, q0.w, d, r6.x) * 0.75 / 3.14159265);
    let spec = f0 * e28 * r6.y * max(nl, 0.0) * lmp_dv(rough, clamp(dot(n, h), 0.0, 1.0), clamp(dot(l, h), 0.0, 1.0));
    sum += q3.rgb * (at * sp) * (diff + vec3f(spec));
  }
  return sum;
}

// the darkness filter (mode 7), multiplied over the HDR frame: out = mix(base, lit, acc), acc = max(l, acc) x
// lightIntensity over its lit circles; base the PeraChara colour on row 14, else the Default; where nothing was
// drawn (the far shapes) the flat PeraChara (row 14) or Background colour
@fragment
fn fs_darkness(in: VsOut) -> @location(0) vec4f {
  let px = vec2i(in.pos.xy);
  let ds = textureLoad(sdepth, px, 0).r;
  let dg = textureLoad(gdepth, px, 0);
  let same = dg > 0.0 && abs(dg - ds) <= max(1e-7, lu.mode.y * ds);
  var id = 0u;
  if (same) {
    let rr = u32(textureLoad(t2, px, 0).a * 255.0 + 1e-3);
    id = select(min(rr, 63u), 0u, rr == 255u);
  }
  let k0 = lmp[18];
  let k1 = lmp[19];
  let cd = lmp[20];
  let cp = lmp[21].rgb;
  let cb = lmp[22].rgb;
  let far = select(ds >= 1.0, ds <= 0.0, reversed());
  if (far) {
    return vec4f(select(cb, cp, id == 14u), 1.0);
  }
  let p = room_pos(view_at(in.pos.xy, ds));
  let nl = u32(cd.w + 0.5);
  var acc = 0.0;
  for (var i = 0u; i < nl; i++) {
    let q = lmp[23u + i];
    let d = length(p - q.xyz);
    var l = 0.0;
    if (k0.y < 0.5) {
      l = clamp((1.0 / (1.0 + d * d / max(q.w * q.w, 1e-12)) - 0.5) / 0.5, 0.0, 1.0);
    } else {
      let uu = clamp((d - k0.z) / (q.w - k0.z), 0.0, 1.0);
      l = 1.0 - pow(uu * uu * (3.0 - 2.0 * uu), k0.w);
    }
    acc = max(l, acc) * k1.x;
  }
  let base = select(cd.rgb, cp, id == 14u);
  let lit = select(1.0, k1.w, k1.y > 0.5 && f32(id) == k1.z);
  return vec4f(mix(base, vec3f(lit), acc), 1.0);
}
)";
}

// ------------------------------------------------------------------------------------------ the render worker ---
namespace {

constexpr wgpu::TextureFormat kMap = wgpu::TextureFormat::RG32Float;
constexpr wgpu::TextureFormat kMapDepth = wgpu::TextureFormat::Depth32Float;
constexpr wgpu::TextureFormat kHdrFmt = wgpu::TextureFormat::RGBA16Float; // (room_light.cpp's kHdrFormat)

constexpr const char* kCastWgsl = R"(
// a lamp's casters into one shadow layer: lv.m the view space into the lamp's frame (room units; its row 3's x the
// clip distance), lv.misc (kind: 1 a point's front half, 2 its back half (-x, y, -z), 3 a spot; near; far;
// 1 / sin(outer / 2))
struct LView {
  m: mat4x4f,
  misc: vec4f,
};
struct Item {
  mv0: vec4f, mv1: vec4f, mv2: vec4f,
  nm0: vec4f, nm1: vec4f, nm2: vec4f,
  srt0: vec4f, srt1: vec4f,
  p1v: vec4f,
  edge: vec4f,
  misc: vec4f,
  flags: vec4u,
  nmap0: vec4f, nmap1: vec4f, // (the normal map's UV: room_deferred.cpp GpuItem)
};
@group(0) @binding(0) var<uniform> lv: LView;
@group(0) @binding(1) var<storage, read> items: array<Item>;
@group(1) @binding(0) var a0_t: texture_2d<f32>;
@group(1) @binding(1) var a0_s: sampler;
struct VIn {
  @location(0) pos: vec3f,
  @location(1) nrm: vec3f,
  @location(2) uv0: vec2f,
  @location(3) uv1: vec2f,
  @location(4) uv2: vec2f,
  @location(5) uv3: vec2f,
  @builtin(instance_index) inst: u32,
};
struct SOut {
  @builtin(position) clip: vec4f,
  @location(0) q: vec3f,
  @location(1) uv0: vec2f,
  @location(2) @interpolate(flat) inst: u32,
};
@vertex
fn vs_omni(in: VIn) -> SOut {
  let it = items[in.inst];
  let p = vec4f(in.pos, 1.0);
  let v = vec3f(dot(it.mv0, p), dot(it.mv1, p), dot(it.mv2, p));
  var q = (vec4f(v, 1.0) * lv.m).xyz;
  let kind = i32(lv.misc.x + 0.5);
  if (kind == 2) {
    q = vec3f(-q.x, q.y, -q.z);
  }
  let near = lv.misc.y;
  let far = lv.misc.z;
  var o: SOut;
  if (kind == 3) {
    let ld = length(q) + 0.01;
    o.clip = vec4f(q.xy / ld * lv.misc.w, clamp((ld - near) / max(far - near, 0.1), 0.0, 1.0), 1.0);
  } else {
    let ld = max(length(q), 1e-6);
    let k = 1.0 / max(1.0 + q.z / ld, 1e-6);
    o.clip = vec4f(q.xy / ld * k, clamp((ld - near) / (far - near), 0.0, 1.0), 1.0);
  }
  o.q = q;
  o.uv0 = in.uv0;
  o.inst = in.inst;
  return o;
}
struct SFrag {
  @location(0) m: vec4f,
  @builtin(frag_depth) depth: f32,
};
@fragment
fn fs_omni(in: SOut) -> SFrag {
  let it = items[in.inst];
  let f = it.flags.x;
  var uv = in.uv0;
  if ((f & 128u) != 0u) {
    uv = vec2f(dot(it.srt0, vec4f(in.uv0, 0.0, 1.0)), dot(it.srt1, vec4f(in.uv0, 0.0, 1.0)));
  }
  let a = textureSample(a0_t, a0_s, uv);
  let ab = textureSampleBias(a0_t, a0_s, uv, -0.5);
  let card = (f & 16384u) != 0u;
  if ((card && ab.a <= it.edge.w) || (!card && (f & 1u) != 0u && a.a < it.edge.w)) {
    discard;
  }
  let q = in.q;
  let kind = i32(lv.misc.x + 0.5);
  let near = lv.misc.y;
  let far = lv.misc.z;
  var o: SFrag;
  if (kind == 3) {
    if (q.z >= 0.0) {
      discard; // (behind the lamp)
    }
    let ld = length(q) + 0.01;
    let dn = (ld - near) / max(far - near, 0.1);
    o.m = vec4f(dn, dn * dn, 0.0, 1.0);
    o.depth = clamp(dn, 0.0, 1.0);
  } else {
    let ld = length(q);
    if (!(ld > 0.0) || q.z / ld < -0.02 || ld < lv.m[3].x) {
      discard; // (the other half's, or nearer the lamp than the clip distance)
    }
    let dn = (ld - near) / (far - near);
    let m1 = dn + 0.001;
    o.m = vec4f(m1, m1 * m1, 0.0, 1.0);
    o.depth = clamp(dn, 0.0, 1.0);
  }
  return o;
}
)";

constexpr const char* kBlurWgsl = R"(
// the lamp shadow layers' blur (separable, horizontal then vertical): 3 bilinear taps at -4/3, 0, +4/3 texels,
// weights 6/17, 5/17, 6/17, the border white; a tap at 4/3 is 2/3 of the next texel and 1/3 of the one after
@group(0) @binding(0) var src: texture_2d<f32>;
@vertex
fn vs_full(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  let x = f32((i << 1u) & 2u);
  let y = f32(i & 2u);
  return vec4f(x * 2.0 - 1.0, 1.0 - y * 2.0, 0.0, 1.0);
}
fn bt(p: vec2i) -> vec2f {
  let s = vec2i(textureDimensions(src));
  if (any(p < vec2i(0)) || any(p >= s)) {
    return vec2f(1.0);
  }
  return textureLoad(src, p, 0).rg;
}
fn blur(p: vec2i, d: vec2i) -> vec4f {
  let a = (2.0 / 3.0) * bt(p - d) + (1.0 / 3.0) * bt(p - 2 * d);
  let b = (2.0 / 3.0) * bt(p + d) + (1.0 / 3.0) * bt(p + 2 * d);
  return vec4f((6.0 / 17.0) * a + (5.0 / 17.0) * bt(p) + (6.0 / 17.0) * b, 0.0, 1.0);
}
@fragment
fn fs_bh(@builtin(position) q: vec4f) -> @location(0) vec4f {
  return blur(vec2i(q.xy), vec2i(1, 0));
}
@fragment
fn fs_bv(@builtin(position) q: vec4f) -> @location(0) vec4f {
  return blur(vec2i(q.xy), vec2i(0, 1));
}
)";

std::mutex sMutex; // (the shared objects below)
wgpu::ShaderModule sCastModule, sBlurModule;
wgpu::BindGroupLayout sBlurLayout;
wgpu::Texture sMaps, sTemp, sDepth, sWhite;
wgpu::TextureView sMapsV, sLayerV[rlm::kShadowLayers], sTempV, sDepthV, sWhiteV;
wgpu::Buffer sNone; // (the block's stand-in: no lamps)
bool sMapsDrawn = false; // (render worker) this frame's layers drawn

// (main thread, the pipelines' builds) the shader modules
void ensureModules(const wgpu::Device& dev) {
  std::lock_guard lock{sMutex};
  if (sCastModule) {
    return;
  }
  auto mod = [&](const char* code, const char* label) {
    wgpu::ShaderSourceWGSL src{};
    src.code = code;
    const wgpu::ShaderModuleDescriptor md{.nextInChain = &src, .label = label};
    return dev.CreateShaderModule(&md);
  };
  sCastModule = mod(kCastWgsl, "Remake lamp shadow casters");
  sBlurModule = mod(kBlurWgsl, "Remake lamp shadow blur");
}

// (any thread) the layers, their stand-ins, the blur's group layout, the block's stand-in
void ensure(const wgpu::Device& dev) {
  std::lock_guard lock{sMutex};
  if (sBlurLayout) {
    return;
  }
  const wgpu::BindGroupLayoutEntry be{
      .binding = 0,
      .visibility = wgpu::ShaderStage::Fragment,
      .texture = {.sampleType = wgpu::TextureSampleType::UnfilterableFloat,
                  .viewDimension = wgpu::TextureViewDimension::e2D}};
  const wgpu::BindGroupLayoutDescriptor bld{.label = "Remake lamp shadow blur", .entryCount = 1, .entries = &be};
  sBlurLayout = dev.CreateBindGroupLayout(&bld);
  const uint32_t side = uint32_t(rlm::kShadowSide);
  const auto mk = [&](wgpu::TextureFormat f, uint32_t layers, const char* label) {
    const wgpu::TextureDescriptor td{.label = label,
                                     .usage = wgpu::TextureUsage::RenderAttachment |
                                              wgpu::TextureUsage::TextureBinding,
                                     .size = {side, side, layers},
                                     .format = f};
    return dev.CreateTexture(&td);
  };
  sMaps = mk(kMap, uint32_t(rlm::kShadowLayers), "Remake lamp shadows");
  sTemp = mk(kMap, 1, "Remake lamp shadow blur");
  sDepth = mk(kMapDepth, 1, "Remake lamp shadow depth");
  if (sMaps && sTemp && sDepth) {
    const wgpu::TextureViewDescriptor av{.dimension = wgpu::TextureViewDimension::e2DArray};
    sMapsV = sMaps.CreateView(&av);
    for (uint32_t l = 0; l < uint32_t(rlm::kShadowLayers); l++) {
      const wgpu::TextureViewDescriptor lv{
          .dimension = wgpu::TextureViewDimension::e2D, .baseArrayLayer = l, .arrayLayerCount = 1};
      sLayerV[l] = sMaps.CreateView(&lv);
    }
    sTempV = sTemp.CreateView();
    sDepthV = sDepth.CreateView();
  }
  // (the layers' stand-in: four white texels; the block's: a header of zeros, no lamps)
  {
    const wgpu::TextureDescriptor td{.label = "Remake lamp shadows (none)",
                                     .usage = wgpu::TextureUsage::TextureBinding | wgpu::TextureUsage::CopyDst,
                                     .size = {1, 1, uint32_t(rlm::kShadowLayers)},
                                     .format = kMap};
    sWhite = dev.CreateTexture(&td);
    const float one[2 * rlm::kShadowLayers] = {1, 1, 1, 1, 1, 1, 1, 1};
    const wgpu::TexelCopyTextureInfo dst{.texture = sWhite};
    const wgpu::TexelCopyBufferLayout lay{.bytesPerRow = 8, .rowsPerImage = 1};
    const wgpu::Extent3D ext{1, 1, uint32_t(rlm::kShadowLayers)};
    dev.GetQueue().WriteTexture(&dst, one, sizeof one, &lay, &ext);
    const wgpu::TextureViewDescriptor av{.dimension = wgpu::TextureViewDimension::e2DArray};
    sWhiteV = sWhite.CreateView(&av);
  }
  {
    const uint64_t bytes = uint64_t(kHdr + kRecVec4s) * 16;
    const wgpu::BufferDescriptor bd{
        .label = "Remake lamps (none)", .usage = wgpu::BufferUsage::Storage | wgpu::BufferUsage::CopyDst, .size = bytes};
    sNone = dev.CreateBuffer(&bd);
    const std::vector<uint8_t> zero(size_t(bytes), 0);
    dev.GetQueue().WriteBuffer(sNone, 0, zero.data(), bytes);
  }
}

const aurora::gfx::RenderTargetLayout& castLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4C4D505331ull; // (ours)
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kMap;
    l.depthStencilFormat = kMapDepth;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& blurLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4C4D504231ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].format = kMap;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}
const aurora::gfx::RenderTargetLayout& darkLayout() {
  static const aurora::gfx::RenderTargetLayout lay = [] {
    aurora::gfx::RenderTargetLayout l{};
    l.key = 0x524D2D4C4D504431ull;
    l.colorAttachmentCount = 1;
    l.colorAttachments[0].semantic = aurora::gfx::ColorAttachmentSemantic::SceneColor;
    l.colorAttachments[0].format = kHdrFmt;
    l.depthStencilFormat = wgpu::TextureFormat::Undefined;
    l.sampleCount = 1;
    return l;
  }();
  return lay;
}

// variants: the cull (0 none, 1 front, 2 back)
wgpu::RenderPipeline castBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  ensure(dev);
  ensureModules(dev);
  wgpu::BindGroupLayout view, tex, applyLay;
  wgpu::ShaderModule apply;
  rdef::lampShared(dev, view, tex, apply, applyLay);
  if (!view || !tex) {
    return {};
  }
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
      .stepMode = wgpu::VertexStepMode::Vertex, .arrayStride = rdef::kVertBytes, .attributeCount = 7, .attributes = attrs};
  const wgpu::ColorTargetState target{.format = kMap};
  const wgpu::FragmentState fragment{.module = sCastModule, .entryPoint = "fs_omni", .targetCount = 1, .targets = &target};
  const wgpu::BindGroupLayout groups[2] = {view, tex};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 2, .bindGroupLayouts = groups};
  const auto pl = dev.CreatePipelineLayout(&pld);
  // (no depth or slope bias; the casters' own cull)
  const wgpu::DepthStencilState depth{
      .format = kMapDepth,
      .depthWriteEnabled = wgpu::OptionalBool::True,
      .depthCompare = wgpu::CompareFunction::Less,
  };
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake lamp shadow casters",
      .layout = pl,
      .vertex = {.module = sCastModule, .entryPoint = "vs_omni", .bufferCount = 1, .buffers = &vbl},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList,
                    .frontFace = wgpu::FrontFace::CW,
                    .cullMode = variant == 1   ? wgpu::CullMode::Front
                                : variant == 2 ? wgpu::CullMode::Back
                                               : wgpu::CullMode::None},
      .depthStencil = &depth,
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sCastCache{"remake_lamp_casters", castBuild};

// variants: 0 across, 1 down
wgpu::RenderPipeline blurBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int variant) {
  ensure(dev);
  ensureModules(dev);
  const wgpu::ColorTargetState target{.format = kMap};
  const wgpu::FragmentState fragment{
      .module = sBlurModule, .entryPoint = variant == 0 ? "fs_bh" : "fs_bv", .targetCount = 1, .targets = &target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &sBlurLayout};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake lamp shadow blur",
      .layout = pl,
      .vertex = {.module = sBlurModule, .entryPoint = "vs_full"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sBlurCache{"remake_lamp_blur", blurBuild};

// the darkness filter: the apply's module and group, multiplied into the HDR frame (preset 3: frame x shader), the
// frame's alpha (its codes) kept
wgpu::RenderPipeline darkBuild(const wgpu::Device& dev, const aurora::gfx::RenderTargetLayout&, int) {
  wgpu::BindGroupLayout view, tex, applyLay;
  wgpu::ShaderModule apply;
  rdef::lampShared(dev, view, tex, apply, applyLay);
  if (!apply || !applyLay) {
    return {};
  }
  using BC = decltype(wgpu::BlendState::color);
  const BC mul{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Dst,
                 .dstFactor = wgpu::BlendFactor::Zero};
  const BC keep{.operation = wgpu::BlendOperation::Add, .srcFactor = wgpu::BlendFactor::Zero,
                  .dstFactor = wgpu::BlendFactor::One};
  const wgpu::BlendState blend{.color = mul, .alpha = keep};
  const wgpu::ColorTargetState target{.format = kHdrFmt,
                                      .blend = &blend,
                                      .writeMask = wgpu::ColorWriteMask::Red | wgpu::ColorWriteMask::Green |
                                                   wgpu::ColorWriteMask::Blue};
  const wgpu::FragmentState fragment{.module = apply, .entryPoint = "fs_darkness", .targetCount = 1, .targets = &target};
  const wgpu::PipelineLayoutDescriptor pld{.bindGroupLayoutCount = 1, .bindGroupLayouts = &applyLay};
  const auto pl = dev.CreatePipelineLayout(&pld);
  const wgpu::RenderPipelineDescriptor desc{
      .label = "Remake darkness filter",
      .layout = pl,
      .vertex = {.module = apply, .entryPoint = "vs_main"},
      .primitive = {.topology = wgpu::PrimitiveTopology::TriangleList},
      .multisample = {.count = 1, .mask = UINT32_MAX},
      .fragment = &fragment,
  };
  return dev.CreateRenderPipeline(&desc);
}
wpipe::Cache sDarkCache{"remake_darkness_filter", darkBuild};

} // namespace

void shadows(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const Frame* f,
             const aurora::gfx::Range& items, const DrawCasters& draw) {
  sMapsDrawn = false;
  if (f == nullptr || f->passes.empty() || items.size == 0) {
    return;
  }
  ensure(ctx.device);
  wgpu::BindGroupLayout view, tex, applyLay;
  wgpu::ShaderModule apply;
  rdef::lampShared(ctx.device, view, tex, apply, applyLay);
  wgpu::TextureView layerV[rlm::kShadowLayers], tempV, depthV;
  wgpu::BindGroupLayout blurLay;
  {
    std::lock_guard lock{sMutex};
    for (int l = 0; l < rlm::kShadowLayers; l++) {
      layerV[l] = sLayerV[l];
    }
    tempV = sTempV;
    depthV = sDepthV;
    blurLay = sBlurLayout;
  }
  if (!view || !tempV || !depthV || !blurLay) {
    return;
  }
  aurora::gfx::DrawContext cdc{};
  cdc.layout = castLayout();
  aurora::gfx::DrawContext bdc{};
  bdc.layout = blurLayout();
  wgpu::RenderPipeline cp[3] = {sCastCache.get(cdc, 0), sCastCache.get(cdc, 1), sCastCache.get(cdc, 2)};
  const wgpu::RenderPipeline bh = sBlurCache.get(bdc, 0), bv = sBlurCache.get(bdc, 1);
  if (!cp[0] || !cp[1] || !cp[2] || !bh || !bv) {
    return; // (built on the main thread at the frame's end)
  }
  const auto blurGroup = [&](const wgpu::TextureView& v) {
    const wgpu::BindGroupEntry e{.binding = 0, .textureView = v};
    const wgpu::BindGroupDescriptor d{.layout = blurLay, .entryCount = 1, .entries = &e};
    return ctx.device.CreateBindGroup(&d);
  };
  const auto full = [&](const wgpu::TextureView& dst, const wgpu::RenderPipeline& pipe, const wgpu::BindGroup& g) {
    const wgpu::RenderPassColorAttachment ca{
        .view = dst, .loadOp = wgpu::LoadOp::Clear, .storeOp = wgpu::StoreOp::Store, .clearValue = {1, 1, 1, 1}};
    const wgpu::RenderPassDescriptor rp{.label = "Remake lamp shadow blur", .colorAttachmentCount = 1, .colorAttachments = &ca};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetPipeline(pipe);
    pass.SetBindGroup(0, g, 0, nullptr);
    pass.Draw(3);
    pass.End();
  };
  for (const Pass& ps : f->passes) {
    if (ps.layer < 0 || ps.layer >= rlm::kShadowLayers || !layerV[ps.layer]) {
      continue;
    }
    const wgpu::BindGroupEntry ve[2] = {
        {.binding = 0, .buffer = ctx.uniformBuffer, .offset = ps.u.offset, .size = 80},
        {.binding = 1, .buffer = ctx.storageBuffer, .offset = items.offset, .size = items.size},
    };
    const wgpu::BindGroupDescriptor vgd{.layout = view, .entryCount = 2, .entries = ve};
    const auto vg = ctx.device.CreateBindGroup(&vgd);
    // the casters' depth and moments, cleared to 1
    const wgpu::RenderPassColorAttachment ca{.view = layerV[ps.layer],
                                             .loadOp = wgpu::LoadOp::Clear,
                                             .storeOp = wgpu::StoreOp::Store,
                                             .clearValue = {1, 1, 1, 1}};
    const wgpu::RenderPassDepthStencilAttachment da{.view = depthV,
                                                    .depthLoadOp = wgpu::LoadOp::Clear,
                                                    .depthStoreOp = wgpu::StoreOp::Store,
                                                    .depthClearValue = 1.0f};
    const wgpu::RenderPassDescriptor rp{.label = "Remake lamp shadow casters",
                                        .colorAttachmentCount = 1,
                                        .colorAttachments = &ca,
                                        .depthStencilAttachment = &da};
    const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
    pass.SetBindGroup(0, vg, 0, nullptr);
    int bound = -1;
    draw(pass, ps.slot, ps.flip, [&](int cull) {
      const int c = std::clamp(cull, 0, 2);
      if (c != bound) {
        pass.SetPipeline(cp[c]);
        bound = c;
      }
      return true;
    });
    pass.End();
    // the blur: across into the scratch layer, down back into its layer
    full(tempV, bh, blurGroup(layerV[ps.layer]));
    full(layerV[ps.layer], bv, blurGroup(tempV));
  }
  sMapsDrawn = true;
  static int told = 0;
  if (told < 3) {
    told++;
    LLOG("lamp shadows: %zu layer(s) drawn", f->passes.size());
  }
}

void bind(const aurora::gfx::EncoderTaskContext& ctx, const Frame* f, wgpu::BindGroupEntry out[2]) {
  ensure(ctx.device);
  std::lock_guard lock{sMutex};
  if (f != nullptr && f->buf.size != 0) {
    out[0] = {.binding = kBindLamps, .buffer = ctx.storageBuffer, .offset = f->buf.offset, .size = f->buf.size};
  } else {
    out[0] = {.binding = kBindLamps, .buffer = sNone, .offset = 0, .size = sNone.GetSize()};
  }
  const bool maps = f != nullptr && !f->passes.empty() && sMapsDrawn && sMapsV;
  out[1] = {.binding = kBindOmni, .textureView = maps ? sMapsV : sWhiteV};
}

void darkness(const aurora::gfx::EncoderTaskContext& ctx, const wgpu::CommandEncoder& cmd, const wgpu::TextureView& hdr,
              const wgpu::BindGroup& group, const Frame* f) {
  if (f == nullptr || !f->darkFilter || !hdr || !group) {
    return;
  }
  aurora::gfx::DrawContext dc{};
  dc.layout = darkLayout();
  const auto pipe = sDarkCache.get(dc);
  if (!pipe) {
    return;
  }
  (void)ctx;
  const wgpu::RenderPassColorAttachment ca{
      .view = hdr, .loadOp = wgpu::LoadOp::Load, .storeOp = wgpu::StoreOp::Store, .clearValue = {0, 0, 0, 0}};
  const wgpu::RenderPassDescriptor rp{.label = "Remake darkness filter", .colorAttachmentCount = 1, .colorAttachments = &ca};
  const wgpu::RenderPassEncoder pass = cmd.BeginRenderPass(&rp);
  pass.SetPipeline(pipe);
  pass.SetBindGroup(0, group, 0, nullptr);
  pass.Draw(3);
  pass.End();
}

// ------------------------------------------------------------------------------------------ the check ---
namespace {
void roomOf(const Frame& f, const CheckIn& in, V3& P, V3& N, V3& V) {
  P = point(f.vr, v3(in.v[0], in.v[1], in.v[2]));
  V3 n = v3(in.n[0], in.n[1], in.n[2]);
  N = rdm::norm(v3(f.toRoom[0][0] * n.x + f.toRoom[0][1] * n.y + f.toRoom[0][2] * n.z,
                   f.toRoom[1][0] * n.x + f.toRoom[1][1] * n.y + f.toRoom[1][2] * n.z,
                   f.toRoom[2][0] * n.x + f.toRoom[2][1] * n.y + f.toRoom[2][2] * n.z));
  V = rdm::norm(point(f.vr, v3(0.0f)) - P);
}
// one slot's receive from the fetched moments (an input: the layers' texels)
float recvCheck(const Frame& f, int s, V3 P, V3 N, float mu, float m2) {
  if (s >= f.slots || !f.slotRecv[s]) {
    return 1.0f;
  }
  const M4& m = f.slotM[s];
  float out = 1.0f;
  if (!f.slotSpot[s]) {
    const V3 pl = point(m, P + N * 0.5f);
    bool back = false;
    float x = 0, y = 0, dn = 0;
    rlm::pointLookup(pl, f.slotNear[s], f.slotFar[s], back, x, y, dn);
    out = rlm::pointShadow(rlm::pointVis(mu, m2, dn), P, f.slotPos[s], N, f.slotNear[s], f.slotFar[s], f.pointDarkness);
  } else {
    float x = 0, y = 0, dn = 0;
    if (rlm::spotLookup(point(m, P), f.slotNear[s], f.slotFar[s], f.slotInvSin[s], f.bias, x, y, dn)) {
      out = rlm::spotShadow(rlm::spotVis(mu, m2, dn), f.pointDarkness);
    }
  }
  return rlm::unorm8(out);
}
} // namespace

bool checkDeferred(const Frame& f, const CheckIn& in, const float* tap, float lamps[3], float sh[2], float albedo[3]) {
  V3 P, N, V;
  roomOf(f, in, P, N, V);
  const int row = std::clamp(in.row, 0, 63);
  V3 a = v3(in.a[0], in.a[1], in.a[2]);
  if (f.darkProgram && row != 14 && row != 15) {
    float w = 0.0f;
    for (const rlm::Rec& r : f.recs) {
      w += rlm::dfLampWeight(r, P, N, row);
    }
    a = rlm::dfRecolour(a, w, f.df);
  }
  albedo[0] = a.x, albedo[1] = a.y, albedo[2] = a.z;
  sh[0] = recvCheck(f, 0, P, N, tap[4 + 0], tap[4 + 1]);
  sh[1] = recvCheck(f, 1, P, N, tap[4 + 2], tap[4 + 3]);
  rlm::Px p;
  p.P = P, p.N = N, p.V = V;
  p.a = a;
  p.dA = in.e0 > 0.5f ? a * (1.0f - in.f0) : a;
  p.F0c = v3(in.f0) * rdm::mix(v3(1.0f), a, in.e0);
  p.F0 = in.f0, p.rough = rdm::sat(in.rough);
  p.id = row;
  p.e4 = in.e4, p.e24 = in.e24, p.e28 = in.e28;
  p.e16 = f.rowBack[row][0], p.e20 = f.rowBack[row][1], p.e32 = f.rowBack[row][2], p.e88 = f.rowBack[row][3];
  p.rt2z = in.rt2z;
  const V3 s = rlm::lampsDeferred(f.recs, p, sh[0], sh[1], f.darkProgram);
  lamps[0] = s.x, lamps[1] = s.y, lamps[2] = s.z;
  return !f.recs.empty();
}

bool checkForward(const Frame& f, const CheckIn& in, float lamps[3]) {
  V3 P, N, V;
  roomOf(f, in, P, N, V);
  const V3 s = rlm::lampsForward(f.recs, P, N, V, v3(in.a[0], in.a[1], in.a[2]), in.f0, in.rough, in.e24, in.e28);
  lamps[0] = s.x, lamps[1] = s.y, lamps[2] = s.z;
  return !f.recs.empty();
}

} // namespace rlmp

// (remake_3d's deferred frame: its room side has no webgpu headers) gameFrame by C linkage
namespace rlmp {
bool pipelinesWarm() {
  aurora::gfx::DrawContext cdc{}, bdc{}, ddc{};
  cdc.layout = castLayout();
  bdc.layout = blurLayout();
  ddc.layout = darkLayout();
  bool all = true;
  for (int v = 0; v < 3; v++) {
    all = sCastCache.settled(cdc, v) && all;
  }
  all = sBlurCache.settled(bdc, 0) && all;
  all = sBlurCache.settled(bdc, 1) && all;
  return sDarkCache.settled(ddc, 0) && all;
}
} // namespace rlmp

extern "C" void portRemakeDeferredLamps(const float camView[3][4], const rdef::Light* light, const char* root) {
  if (light != nullptr) {
    rlmp::gameFrame(camView, *light, root != nullptr ? std::string(root) : std::string());
  }
}
