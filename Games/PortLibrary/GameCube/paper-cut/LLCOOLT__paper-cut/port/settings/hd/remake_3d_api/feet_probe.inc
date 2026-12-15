// The feet probe's view of the remake look (feet_probe.h; $TTYD_REMAKE_FEETLOG, remake_3d_pc.c feetLog).
// roomTris (the old probe) walked the room model's unskinned shapes alone, so a floor drawn by a placed object
// (las_19's stairs, a placed record), a swap, a decoration or a skinned room shape read as "remake floor none",
// and the nearest surface on either side won, so a floor one storey down or a ceiling over him paired with the
// GameCube's floor (gor_01, las_02/06, hom_11/12: dy 128..191). drawModel hands this file every placed object it
// draws (feetCapture) while the probe is on; the probe walks those and the room.

#include "feet_probe.h"

} // extern "C" (C++ helpers below; reopened before the entry points)

namespace feetprobe {

struct Drawn {
  const Model* m = nullptr;
  std::vector<std::array<float, 12>> world;
  std::vector<bool> vis;
  std::array<float, 12> place{};
  std::string what;
};
std::vector<Drawn> sNow, sLast; // this frame's draws and the last frame's
unsigned sFrame = ~0u;
// the room they were drawn in (its model and row): a room change frees the placed objects' models (modelFor's cache),
// so the lists are dropped once the room is another (las_21: a probe walked a freed palace door, run r2)
const void* sKeyModel = nullptr;
const void* sKeyRoom = nullptr;

// drop the lists if the room is no longer the one they were drawn in; 1 while they still are
bool keep() {
  if (sKeyModel != sRoomModel.get() || sKeyRoom != sRoom) {
    sNow.clear();
    sLast.clear();
    sKeyModel = sRoomModel.get();
    sKeyRoom = sRoom;
    return false;
  }
  return true;
}

// a face one stands on: |normal.y| >= 0.559, the remake's foot rule (with its minimum slope)
constexpr float kFloorNy = 0.559f;
inline bool floorFace(const float* a, const float* b, const float* c) {
  const float e0[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e1[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
  const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
  const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
  return len > 1e-9f && std::fabs(n[1]) >= kFloorNy * len;
}

bool on() {
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_FEETLOG");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  return v;
}

// each triangle of model m posed by `world` (and `vis`) at `place`, in GameCube world space, as drawModel draws it:
// skinned shapes (smooth skins and the rigid ones over several bones) through the bind pose. The sky, noDraw and
// cover materials and decal volumes are left out (not surfaces one stands on).
template <class F>
void modelTris(const Model& m, const std::vector<std::array<float, 12>>& world, const std::vector<bool>& vis,
               const float (*place)[4], F&& f) {
  static const bool noSkin = envOn("TTYD_REMAKE_NOSKIN");
  std::vector<std::array<float, 12>> skinMtx;
  std::vector<float> posed;
  Mtx pl;
  std::memcpy(pl, place, sizeof(Mtx));
  for (const Shape& s : m.shapes) {
    if (s.idx.empty() || size_t(s.mat) >= m.mats.size()) {
      continue;
    }
    const Material& mt = m.mats[size_t(s.mat)];
    if (mt.noDraw || mt.sky || mt.cover || rtNamePrefixIs(mt.name.c_str(), "#p1ce7ead5cc60216a", 8)) {
      continue;
    }
    if (s.bone >= 0 && size_t(s.bone) < vis.size() && !vis[size_t(s.bone)]) {
      continue;
    }
    const bool skinned = !s.bi.empty() && !noSkin && !m.invBind.empty();
    Mtx pw;
    const float* src = s.pos.data();
    if (skinned) {
      if (skinMtx.empty()) {
        skinMtx.resize(world.size());
        for (size_t i = 0; i < world.size() && i < m.invBind.size(); i++) {
          Mtx w, ib, k;
          std::memcpy(w, world[i].data(), sizeof(Mtx));
          std::memcpy(ib, m.invBind[i].data(), sizeof(Mtx));
          PSMTXConcat(w, ib, k);
          std::memcpy(skinMtx[i].data(), k, sizeof(Mtx));
        }
      }
      const size_t n = s.pos.size() / 3;
      posed.assign(n * 3, 0.0f);
      for (size_t v = 0; v < n && v * 4 + 3 < s.bi.size(); v++) {
        float k[12] = {};
        for (int j = 0; j < 4; j++) {
          const float wt = s.bw[v * 4 + size_t(j)];
          const uint16_t mi = s.bi[v * 4 + size_t(j)];
          if (wt <= 0.0f || mi >= m.mtxBone.size() || m.mtxBone[mi] < 0 ||
              size_t(m.mtxBone[mi]) >= skinMtx.size()) {
            continue;
          }
          const float* bm = skinMtx[size_t(m.mtxBone[mi])].data();
          for (int e = 0; e < 12; e++) {
            k[e] += bm[e] * wt;
          }
        }
        const float* q = &s.pos[v * 3];
        for (int r = 0; r < 3; r++) {
          posed[v * 3 + size_t(r)] = k[r * 4] * q[0] + k[r * 4 + 1] * q[1] + k[r * 4 + 2] * q[2] + k[r * 4 + 3];
        }
      }
      src = posed.data();
      PSMTXCopy(pl, pw);
    } else {
      if (s.bone < 0 || size_t(s.bone) >= world.size()) {
        continue;
      }
      Mtx w;
      std::memcpy(w, world[size_t(s.bone)].data(), sizeof(Mtx));
      PSMTXConcat(pl, w, pw);
    }
    const size_t nv = s.pos.size() / 3;
    auto at = [&](uint32_t i, float* o) {
      const float* q = &src[size_t(i) * 3];
      for (int r = 0; r < 3; r++) {
        o[r] = pw[r][0] * q[0] + pw[r][1] * q[1] + pw[r][2] * q[2] + pw[r][3];
      }
    };
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      if (s.idx[t] >= nv || s.idx[t + 1] >= nv || s.idx[t + 2] >= nv) {
        continue;
      }
      float a[3], b[3], c[3];
      at(s.idx[t], a);
      at(s.idx[t + 1], b);
      at(s.idx[t + 2], c);
      f(a, b, c, mt.name.c_str(), skinned, mt.blend == kOpaque, s.name.c_str());
    }
  }
}

} // namespace feetprobe

namespace { // (as drawModel's declaration of it)
// (drawModel: every draw of a placed object, swap or decoration while the probe is on)
void feetCapture(const Model& m, const Pose& p, const std::vector<std::array<float, 12>>& world, Mtx place,
                 const DrawOpts& o) {
  using namespace feetprobe;
  if (!on() || sInBattleStage || !o.object || o.paper || o.character || o.capture || o.fadePass != 0 ||
      o.regionPass != 0 || &m == sRoomModel.get()) {
    return;
  }
  keep();
  if (sFrame != sStatFrame) {
    sLast.swap(sNow);
    sNow.clear();
    if (sFrame + 1 != sStatFrame) {
      sLast.clear(); // (frames went by with nothing drawn: what was drawn then is gone)
    }
    sFrame = sStatFrame;
  }
  for (const Drawn& d : sNow) {
    if (d.m == &m && std::memcmp(d.place.data(), place, sizeof(Mtx)) == 0) {
      return;
    }
  }
  Drawn d;
  d.m = &m;
  d.world = world;
  d.vis = p.vis;
  std::memcpy(d.place.data(), place, sizeof(Mtx));
  d.what = sDrawRecord.empty() ? m.file : sDrawRecord;
  sNow.push_back(std::move(d));
}
// (modelFor's cache freed models: the lists point at them; the room key alone missed a free with the room kept)
void feetForget() {
  feetprobe::sNow.clear();
  feetprobe::sLast.clear();
}
} // namespace

// every triangle of the room model as drawn now (posed, skinned shapes through the bind pose, the bones shown this
// frame), in GameCube world space, as the probe reads the room: the stairs fit's feet faces (remake_autofit.inc
// faceAt reads the same surfaces the probe measures). The number of triangles; 0 when the room isn't placed yet.
extern "C" size_t portRemake3dFeetRoomFaces(void (*cb)(const float* a, const float* b, const float* c, void* u), void* u) {
  if (!portRemake3dFeetRoomReady()) {
    return 0;
  }
  Mtx place;
  if (!PSMTXInverse(sToRemake, place)) {
    return 0;
  }
  size_t n = 0;
  feetprobe::modelTris(*sRoomModel, sRoomWorld, sRoomPose.vis, place,
                       [&](const float* a, const float* b, const float* c, const char*, bool, bool, const char*) {
                         cb(a, b, c, u);
                         n++;
                       });
  return n;
}

extern "C" {

int portRemake3dFeetRoomReady(void) {
  return !sInBattleStage && sRoomModel && sRoom != nullptr && sToRemakeOk ? 1 : 0;
}

int portRemake3dFeetFloor(float x, float y, float z, float range, float band, PortFeetFloor* out) {
  using namespace feetprobe;
  out->found = 0;
  out->above = 0;
  out->y = 0.0f;
  out->mat = "-";
  out->what = "-";
  if (sInBattleStage) {
    return 0;
  }
  // the best within the band (nearest y), else the nearest below, else the nearest above
  float bandD = band, belowD = range, aboveD = range;
  struct Hit {
    float h = 0.0f;
    const char* mat = nullptr;
    const char* what = nullptr;
    bool opaque = true;
  } inBand, below, above;
  auto test = [&](const float* a, const float* b, const float* c, const char* mat, const char* what, bool opaque) {
    const float d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2]);
    if (std::fabs(d) < 1e-6f) {
      return; // edge-on (a wall)
    }
    // floors only: a face at or over the minimum slope angle is left out of the floor set
    // (the foot rule's floors have normal.y >= 0.559): jin_04's steep stair side covers read as the floor
    if (!feetprobe::floorFace(a, b, c)) {
      return;
    }
    const float l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d;
    const float l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d;
    const float l3 = 1.0f - l1 - l2;
    if (l1 < 0 || l2 < 0 || l3 < 0) {
      return;
    }
    const float h = l1 * a[1] + l2 * b[1] + l3 * c[1];
    const float dy = h - y;
    if (std::fabs(dy) <= bandD) {
      bandD = std::fabs(dy);
      inBand = {h, mat, what, opaque};
    } else if (dy < 0.0f && -dy < belowD) {
      belowD = -dy;
      below = {h, mat, what, opaque};
    } else if (dy > 0.0f && dy < aboveD) {
      aboveD = dy;
      above = {h, mat, what, opaque};
    }
  };
  if (portRemake3dFeetRoomReady()) {
    Mtx place;
    if (PSMTXInverse(sToRemake, place)) {
      modelTris(*sRoomModel, sRoomWorld, sRoomPose.vis, place,
                [&](const float* a, const float* b, const float* c, const char* mat, bool skinned, bool opaque,
                    const char* shape) {
                  // (the room's shape by name, "<bone>__<material>": which part to fit)
                  test(a, b, c, mat, skinned ? "room skinned" : shape, opaque);
                });
    }
  }
  if (keep() && sFrame + 1 >= sStatFrame) {
    for (const std::vector<Drawn>* list : {&sNow, &sLast}) {
      if (list == &sLast && sFrame != sStatFrame) {
        continue; // (sLast is the frame before sFrame: only current while sFrame is this frame)
      }
      for (const Drawn& dr : *list) {
        Mtx pl;
        std::memcpy(pl, dr.place.data(), sizeof(Mtx));
        modelTris(*dr.m, dr.world, dr.vis, pl,
                  [&](const float* a, const float* b, const float* c, const char* mat, bool, bool opaque, const char*) {
                    test(a, b, c, mat, dr.what.c_str(), opaque);
                  });
      }
    }
  }
  const Hit& h = inBand.mat != nullptr ? inBand : below.mat != nullptr ? below : above;
  if (h.mat == nullptr) {
    return 0;
  }
  out->found = 1;
  out->above = &h == &above ? 1 : 0;
  out->seeThrough = h.opaque ? 0 : 1;
  out->y = h.h;
  out->mat = h.mat;
  out->what = h.what;
  return 1;
}
