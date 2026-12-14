/* Remake maps: the feet on PLACED objects (prototype, census branch; part of the automatic floor fit: on with
 * $TTYD_REMAKE_AUTOFIT=1 and its feet, $TTYD_REMAKE_AUTOFIT_OBJFEET=0 turns this part off). The floor census found
 * Mario on the remake's placed objects (Mobj_* records: platforms, lifts, crates, escalators, chairs, dou's WaterCave
 * pieces, aji_05's moving floors) drawn sunk into them or floating over them: the GameCube's collision he stands on
 * is not at their drawn top, and the room fit (remake_autofit.inc) only bends the room model. Here every placed
 * object drawn this frame keeps its pose (objfeetCapture, from drawModel), and a character's feet over one are drawn
 * on its visible top: the upward face under it nearest the GameCube floor, within kFeetClamp, found again every
 * frame (so a moving lift's top is followed as it moves).
 * Drawn only: no collision, script, position or timing changes. Included by remake_autofit.inc (after its namespace,
 * before portRemake3dFeetOffset); drawModel's objfeetCapture and portRemake3dCharDraw's objfeetDrawn are declared
 * by drawModel (remake_3d.cpp). */
namespace objfeet {

constexpr float kClamp = autofit::kFeetClamp; // (as the stairs: 16)
constexpr float kBoxY = 20.0f;     // an object's box counts while the feet are within this of it, up or down
constexpr float kJump = 30.0f;     // over the GameCube floor by this much the offset is gone (a jump fades it out)
constexpr float kEaseStep = 2.5f;  // the most a character's object offset moves in a frame (stepping off an edge)
constexpr size_t kMaxDrawn = 512;  // placed objects kept per frame
constexpr int kTriCap = 8000;      // triangles walked per point looked at, at most

struct Drawn {
  const Model* m = nullptr;
  std::vector<std::array<float, 12>> world; // its pose's bone matrices (model space), as drawn
  std::vector<bool> vis;
  std::array<float, 12> place{};            // model to GameCube world
  int only = -1;                            // DrawOpts::only (one shape of it alone), or -1
  float lo[3]{}, hi[3]{};                   // its box in GameCube world (padded for bones that move away from rest)
  // its shapes' vertices in GameCube world as posed, made the first time topOf walks a shape (per shape: wposOk), so
  // a frame's dozens of points looked at under each character transform each vertex once, not three times a
  // triangle per point (the same arithmetic: the same heights). Reset by capture with the pose
  mutable std::vector<std::vector<float>> wpos;
  mutable std::vector<char> wposOk;
};
// two frames' lists, reused (their vectors keep their room between frames): this frame's draws and the last frame's
std::vector<Drawn> sBuf[2];
size_t sN[2] = {0, 0};
int sCur = 0;
unsigned sFrame = ~0u;
const void* sKeyModel = nullptr; // the room they were drawn in (a room change frees the placed objects' models)
const void* sKeyRoom = nullptr;
unsigned sKeyGen = 0;            // (and sRoomGen: a reload of the same room frees and loads the models again)

struct Ease {
  unsigned frame = 0;
  float v = 0.0f;
  float px = 0.0f, pz = 0.0f; // where it was drawn last game frame
  float dx = 0.0f, dz = 0.0f; // the way it last moved (unit, across; 0 0: not yet), for the foot rule's step up
};
std::unordered_map<int, Ease> sEase; // per character pose (sCharInst): its eased object offset and its way

bool on() {
  static const bool v = autofit::on() && !envOff("TTYD_REMAKE_AUTOFIT_FEET") && !envOff("TTYD_REMAKE_AUTOFIT_OBJFEET");
  return v;
}

bool ready() {
  // (and the room fit done for this room: its feet table says where the room's own deck is on the GameCube floor)
  return on() && !sInBattleStage && sRoomModel && sRoom != nullptr && sToRemakeOk && autofit::sFeetRoom == sRoom;
}

// drop everything once the room is another (its objects' models may be freed); then this frame's list current
void roll() {
  if (sKeyModel != sRoomModel.get() || sKeyRoom != sRoom || sKeyGen != sRoomGen) {
    sN[0] = sN[1] = 0;
    sEase.clear();
    sKeyModel = sRoomModel.get();
    sKeyRoom = sRoom;
    sKeyGen = sRoomGen;
  }
  const unsigned now = drawFrame(); // (the frames drawn: one run undrawn between keeps the last frame's list)
  if (sFrame != now) {
    const bool next = sFrame + 1 == now;
    sCur ^= 1;
    sN[sCur] = 0;
    if (!next) {
      sN[sCur ^ 1] = 0; // (frames went by with nothing drawn: what was drawn then is gone)
    }
    sFrame = now;
  }
}

// a placed object whose top a character may stand on: a Mobj_ record (or, drawn with no record, as the swaps are:
// a model file named Mobj_*), not the backdrops, seas and skies; decorations and other models are left to the room fit
bool standable(const Model& m) {
  std::string rec = sDrawRecord;
  if (rec.empty()) {
    rec = m.file.substr(0, m.file.find('@'));
    const size_t sl = rec.find_last_of("/\\");
    if (sl != std::string::npos) {
      rec = rec.substr(sl + 1);
    }
  }
  return rec.rfind("Mobj_", 0) == 0 && rec.rfind("Mobj_Bg", 0) != 0 && rec.rfind("Mobj_Sea", 0) != 0 &&
         rec.find("Sky") == std::string::npos;
}

void mul(const float* w, const float* p, float* o) { // a 3x4 matrix (row major) times a point
  for (int r = 0; r < 3; r++) {
    o[r] = w[r * 4] * p[0] + w[r * 4 + 1] * p[1] + w[r * 4 + 2] * p[2] + w[r * 4 + 3];
  }
}

void capture(const Model& m, const Pose& p, const std::vector<std::array<float, 12>>& world, Mtx place,
             const DrawOpts& o) {
  if (!on() || sInBattleStage || !o.object || o.paper || o.character || o.capture || o.fadePass != 0 ||
      o.regionPass != 0 || &m == sRoomModel.get() || !standable(m)) {
    return; // (both blend passes: an object of blended treads alone draws in the second, jin_03's StairsTemple; a
            // draw kept once, below)
  }
  if (portInterpInBetween() != 0 && !drawFrameOff()) {
    return; // (an in-between frame's redraw, 120 fps and up: the objects as the game frame placed them, not again at
            // the blended places, which the count below took for more objects)
  }
  roll();
  std::vector<Drawn>& v = sBuf[sCur];
  size_t& n = sN[sCur];
  // drawn twice in a frame (a scene's two blend passes, a door's two calls): once
  for (size_t i = n > 8 ? n - 8 : 0; i < n; i++) {
    if (v[i].m == &m && v[i].only == o.only && std::memcmp(v[i].place.data(), place, sizeof(Mtx)) == 0) {
      return;
    }
  }
  if (n >= kMaxDrawn) {
    return;
  }
  if (v.size() <= n) {
    v.resize(n + 1);
  }
  Drawn& d = v[n];
  d.m = &m;
  d.world.assign(world.begin(), world.end());
  d.vis = p.vis;
  d.only = o.only;
  std::memcpy(d.place.data(), place, sizeof(Mtx));
  d.wposOk.assign(m.shapes.size(), 0);
  if (d.wpos.size() < m.shapes.size()) {
    d.wpos.resize(m.shapes.size());
  }
  // its box: the model's rest box where it is placed, grown round each bone as posed (a lift moved by its own bone
  // leaves its rest box), by half its size up to 60
  const float* pl = d.place.data();
  for (int c = 0; c < 8; c++) {
    const float q[3] = {(c & 1) ? m.bbMax[0] : m.bbMin[0], (c & 2) ? m.bbMax[1] : m.bbMin[1],
                        (c & 4) ? m.bbMax[2] : m.bbMin[2]};
    float g[3];
    mul(pl, q, g);
    for (int k = 0; k < 3; k++) {
      d.lo[k] = c == 0 ? g[k] : std::fmin(d.lo[k], g[k]);
      d.hi[k] = c == 0 ? g[k] : std::fmax(d.hi[k], g[k]);
    }
  }
  float r = 0.0f;
  for (int k = 0; k < 3; k++) {
    r = std::fmax(r, 0.5f * (d.hi[k] - d.lo[k]));
  }
  r = std::fmin(r, 60.0f);
  for (const auto& w : d.world) {
    const float q[3] = {w[3], w[7], w[11]};
    float g[3];
    mul(pl, q, g);
    for (int k = 0; k < 3; k++) {
      d.lo[k] = std::fmin(d.lo[k], g[k] - r);
      d.hi[k] = std::fmax(d.hi[k], g[k] + r);
    }
  }
  n++;
}

// the highest upward face (|ny| >= 0.7, opaque or blended, not sky, cover, decal, helper or water) of object d under (x, z)
// within [h - kClamp, h + kClamp]; false: none. The highest, so a slab's underside never wins over its top.
bool topOf(const Drawn& d, float x, float z, float h, float& top, int& budget) {
  const Model& m = *d.m;
  static const bool noSkin = envOn("TTYD_REMAKE_NOSKIN");
  const float lo = h - kClamp - 1.0f, hi = h + kClamp + 1.0f;
  const float* pl = d.place.data();
  std::vector<std::array<float, 12>> skinMtx; // (skinned shapes: place x world x inverse bind, made when first needed)
  bool found = false;
  for (size_t si = 0; si < m.shapes.size() && budget > 0; si++) {
    const Shape& s = m.shapes[si];
    if ((d.only >= 0 && int(si) != d.only) || s.idx.empty() || size_t(s.mat) >= m.mats.size()) {
      continue;
    }
    const Material& mt = m.mats[size_t(s.mat)];
    // (blended "trans" surfaces count: jin_03's #hf15479314d451859 treads are drawn so, and the feet floated 8-20
    // over them on the GameCube ramp, walk wk_on; additive and multiplied ones are light, never a floor)
    if (autofit::skipMat(mt) || mt.helper || mt.groundShadow || (mt.blend != kOpaque && mt.blend != kTrans) ||
        mt.name.find("Water") != std::string::npos) {
      continue;
    }
    if (s.bone >= 0 && size_t(s.bone) < d.vis.size() && !d.vis[size_t(s.bone)]) {
      continue;
    }
    const bool skinned = !s.bi.empty() && !noSkin && !m.invBind.empty();
    float pw[12] = {};
    if (!skinned) {
      if (s.bone < 0 || size_t(s.bone) >= d.world.size()) {
        continue;
      }
      Mtx a, b, c;
      std::memcpy(a, pl, sizeof(Mtx));
      std::memcpy(b, d.world[size_t(s.bone)].data(), sizeof(Mtx));
      PSMTXConcat(a, b, c);
      std::memcpy(pw, c, sizeof(Mtx));
      // its own box first (bone space bounds where it is drawn): most shapes are nowhere near the feet
      float bl[3] = {0, 0, 0}, bh[3] = {0, 0, 0};
      for (int k = 0; k < 8; k++) {
        const float q[3] = {(k & 1) ? s.hi[0] : s.lo[0], (k & 2) ? s.hi[1] : s.lo[1], (k & 4) ? s.hi[2] : s.lo[2]};
        float g[3];
        mul(pw, q, g);
        for (int e = 0; e < 3; e++) {
          bl[e] = k == 0 ? g[e] : std::fmin(bl[e], g[e]);
          bh[e] = k == 0 ? g[e] : std::fmax(bh[e], g[e]);
        }
      }
      if (x < bl[0] - 0.5f || x > bh[0] + 0.5f || z < bl[2] - 0.5f || z > bh[2] + 0.5f || bh[1] < lo || bl[1] > hi) {
        continue;
      }
    } else if (skinMtx.empty()) {
      skinMtx.resize(d.world.size());
      for (size_t i = 0; i < d.world.size() && i < m.invBind.size(); i++) {
        Mtx a, w, ib, k, out;
        std::memcpy(a, pl, sizeof(Mtx));
        std::memcpy(w, d.world[i].data(), sizeof(Mtx));
        std::memcpy(ib, m.invBind[i].data(), sizeof(Mtx));
        PSMTXConcat(w, ib, k);
        PSMTXConcat(a, k, out);
        std::memcpy(skinMtx[i].data(), out, sizeof(Mtx));
      }
    }
    const size_t nv = s.pos.size() / 3;
    auto at = [&](uint32_t vi, float* o) {
      const float* q = &s.pos[size_t(vi) * 3];
      if (!skinned) {
        mul(pw, q, o);
        return;
      }
      float k[12] = {};
      for (int j = 0; j < 4 && size_t(vi) * 4 + 3 < s.bi.size(); j++) {
        const float wt = s.bw[size_t(vi) * 4 + size_t(j)];
        const uint16_t mi = s.bi[size_t(vi) * 4 + size_t(j)];
        if (wt <= 0.0f || mi >= m.mtxBone.size() || m.mtxBone[mi] < 0 || size_t(m.mtxBone[mi]) >= skinMtx.size()) {
          continue;
        }
        const float* bm = skinMtx[size_t(m.mtxBone[mi])].data();
        for (int e = 0; e < 12; e++) {
          k[e] += bm[e] * wt;
        }
      }
      mul(k, q, o);
    };
    const float* wp = nullptr;
    if (si < d.wposOk.size() && si < d.wpos.size()) {
      std::vector<float>& w = d.wpos[si];
      if (!d.wposOk[si]) {
        w.resize(nv * 3);
        for (size_t vi = 0; vi < nv; vi++) {
          at(uint32_t(vi), &w[vi * 3]);
        }
        d.wposOk[si] = 1;
      }
      wp = w.data();
    }
    for (size_t t = 0; t + 2 < s.idx.size() && budget > 0; t += 3) {
      budget--;
      if (s.idx[t] >= nv || s.idx[t + 1] >= nv || s.idx[t + 2] >= nv) {
        continue;
      }
      float a[3], b[3], c[3];
      if (wp != nullptr) {
        std::memcpy(a, wp + size_t(s.idx[t]) * 3, sizeof(a));
        std::memcpy(b, wp + size_t(s.idx[t + 1]) * 3, sizeof(b));
        std::memcpy(c, wp + size_t(s.idx[t + 2]) * 3, sizeof(c));
      } else {
        at(s.idx[t], a);
        at(s.idx[t + 1], b);
        at(s.idx[t + 2], c);
      }
      if (std::fmax(a[0], std::fmax(b[0], c[0])) < x || std::fmin(a[0], std::fmin(b[0], c[0])) > x ||
          std::fmax(a[2], std::fmax(b[2], c[2])) < z || std::fmin(a[2], std::fmin(b[2], c[2])) > z) {
        continue;
      }
      const float e0[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]};
      const float e1[3] = {c[0] - a[0], c[1] - a[1], c[2] - a[2]};
      const float nx = e0[1] * e1[2] - e0[2] * e1[1], ny = e0[2] * e1[0] - e0[0] * e1[2],
                  nz = e0[0] * e1[1] - e0[1] * e1[0];
      const float len = std::sqrt(nx * nx + ny * ny + nz * nz);
      if (len < 1e-6f || std::fabs(ny / len) < 0.7f) {
        continue; // (a wall, a riser, a rail's side)
      }
      const float dd = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2]);
      if (std::fabs(dd) < 1e-6f) {
        continue;
      }
      const float l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / dd;
      const float l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / dd;
      const float l3 = 1.0f - l1 - l2;
      if (l1 < -0.001f || l2 < -0.001f || l3 < -0.001f) {
        continue;
      }
      const float y = l1 * a[1] + l2 * b[1] + l3 * c[1];
      if (y >= lo && y <= hi && std::fabs(y - h) <= kClamp && (!found || y > top)) {
        top = y;
        found = true;
      }
    }
  }
  return found;
}

/* THE FEET, on what is drawn: the height a character with its feet at (x, y, z) (y on the GameCube's floor when
 * standing) is drawn up or down by (off), and whether the surface under it is a placed object's top (onObj: that
 * part is eased per character). The surface at a point is the room's drawn floor there (where the room's fit has a
 * deck near the GameCube floor: autofit::roomNear) or a placed object's top, whichever is nearer the GameCube floor
 * (within kClamp); the feet go on it by the remake's foot rule, with the edge ring where the GameCube's step edge and
 * the remake's differ (autofit::footSurface; fx, fz: the way the character moves, 0 0 when not known). 0 outside the
 * remake look, in battle, with no GameCube floor under the feet, or nothing drawn near it. Before, a placed object's
 * top under the feet and the room's treads were two separate answers: the gallows' steps (placed objects) never took
 * the foot rule, and a crate's edge 2-5 from the GameCube's left the feet 24 over the crate below */
bool feet(float x, float y, float z, float fx, float fz, float& off, bool& onObj) {
  off = 0.0f;
  onObj = false;
  if (!autofit::on() || envOff("TTYD_REMAKE_AUTOFIT_FEET") || sInBattleStage || !sRoomModel || sRoom == nullptr ||
      autofit::sFeetRoom != sRoom) {
    return false;
  }
  // the GameCube floor under the feet (the collision a lift or crate holds too), as the feet probe reads it
  float h = 0.0f;
  if (searchUnder2(&h, x, y + 10.0f, z) == nullptr || y - h > kJump || h - y > kJump) {
    return false; // (no GameCube floor under the feet, or a jump's 30 over it: no offset)
  }
  const bool room = autofit::roomNear(x, z, h);
  // the placed objects whose box is near the feet (the edge ring looks up to twice the rise reach around them).
  // Characters and objects draw in the game's order, so this frame's list may be partway: per model, this frame's
  // draws once it has as many as the last frame's, else the last frame's
  const Drawn* cand[16];
  int nc = 0;
  if (ready()) {
    roll();
    const std::vector<Drawn>& now = sBuf[sCur];
    const std::vector<Drawn>& last = sBuf[sCur ^ 1];
    const size_t nNow = sN[sCur], nLast = sN[sCur ^ 1];
    auto count = [](const std::vector<Drawn>& v, size_t n, const Model* m) {
      size_t c = 0;
      for (size_t i = 0; i < n; i++) {
        c += v[i].m == m ? 1 : 0;
      }
      return c;
    };
    const float pad = 2.0f * 0.54f * autofit::roomScale() + 1.0f;
    for (int li = 0; li < 2 && nc < 16; li++) {
      const std::vector<Drawn>& v = li == 0 ? now : last;
      const size_t n = li == 0 ? nNow : nLast;
      for (size_t i = 0; i < n && nc < 16; i++) {
        const Drawn& d = v[i];
        if (x < d.lo[0] - pad || x > d.hi[0] + pad || z < d.lo[2] - pad || z > d.hi[2] + pad ||
            y < d.lo[1] - kBoxY || y > d.hi[1] + kBoxY) {
          continue;
        }
        const bool useNow = count(now, nNow, d.m) >= count(last, nLast, d.m);
        if ((li == 0) != useNow) {
          continue;
        }
        cand[nc++] = &d;
      }
    }
  }
  if (!room && nc == 0) {
    return false;
  }
  bool lastObj = false; // (whether the last surface found was an object's)
  auto at = [&](float px, float pz, float& v) {
    int budget = kTriCap; // (triangles walked per point, at most)
    float r = 0.0f, best = 0.0f;
    const bool hasRoom = room && autofit::faceAt(px, pz, h, r);
    bool hasObj = false;
    for (int i = 0; i < nc; i++) {
      float t = 0.0f;
      if (topOf(*cand[i], px, pz, h, t, budget) && (!hasObj || std::fabs(t - h) < std::fabs(best - h))) {
        best = t, hasObj = true;
      }
    }
    // (the room's surface wins a tie and wherever it is nearer the GameCube floor: jin_04, an object's top under the
    // stairs' side drew the feet 5 under the drawn cover they stand on)
    if (hasRoom && (!hasObj || std::fabs(r - h) <= std::fabs(best - h))) {
      v = r, lastObj = false;
      return true;
    }
    if (hasObj) {
      v = best, lastObj = true;
      return true;
    }
    return false;
  };
  float vis = 0.0f;
  if (!autofit::footSurface(x, z, h, fx, fz, at, vis)) {
    return false;
  }
  // (an object under the feet: its part eased; the centre's surface decides)
  float c = 0.0f;
  onObj = at(x, z, c) && lastObj && std::fabs(c - vis) < 0.5f;
  if (std::fabs(vis - h) < 0.05f) {
    return true; // (drawn on the GameCube floor already)
  }
  // full on the floor; fading out over a jump's first 30 units, so a jump does not pop
  const float fade = std::fmin(1.0f, std::fmax(0.0f, (kJump - std::fabs(h - y)) / (kJump - 3.0f)));
  off = fade * std::fmax(-kClamp, std::fmin(kClamp, vis - h));
  return true;
}

} // namespace objfeet

// (drawModel: every draw of a placed object)
void objfeetCapture(const Model& m, const Pose& p, const std::vector<std::array<float, 12>>& world, Mtx place,
                    const DrawOpts& o) {
  objfeet::capture(m, p, world, place, o);
}

// the feet offset portRemake3dCharDraw draws a character with: the stairs' (as portRemake3dFeetOffset) plus the
// placed objects' part eased per character pose (sCharInst) by kEaseStep a frame, so stepping off an object's edge
// or onto one slides over a few frames instead of popping. With no pose id (-1) or a pose not drawn last frame: as is.
// Only for draws in the world's camera (portRemake3dFeetWorld, set by remake_3d_pc.c around its character draws):
// the Start menu's, the journal's and the item draws' matrices are no world places, never shifted.
int sFeetWorld = 0;
float objfeetDrawn(float x, float y, float z) {
  if (!sFeetWorld) {
    return 0.0f;
  }
  float target = 0.0f;
  bool onObj = false;
  if (sCharInst < 0) {
    objfeet::feet(x, y, z, 0.0f, 0.0f, target, onObj);
    return target;
  }
  objfeet::Ease& e = objfeet::sEase[sCharInst];
  // (the way it moved up to the last game frame: the foot rule's step up ahead of the move)
  float full = 0.0f;
  objfeet::feet(x, y, z, e.dx, e.dz, full, onObj);
  // (a placed object's part eased, a lift's top followed as it moves; the room's part is not: the remake's feet have
  // no smoothing)
  target = onObj ? full : 0.0f;
  // (game frames run undrawn between two drawn, a GPU behind at 120 fps: their steps taken at once, not a snap)
  if (e.frame > sStatFrame || sStatFrame - e.frame > (drawFrameOff() ? 1u : 4u)) {
    e.v = target; // (new here, or not drawn for a while)
    e.dx = e.dz = 0.0f;
    e.px = x, e.pz = z;
  } else if (e.frame != sStatFrame) {
    const float step = objfeet::kEaseStep * float(sStatFrame - e.frame);
    e.v += std::fmax(-step, std::fmin(step, target - e.v));
    // the way it moves (a step of 0.2 or more a frame; standing still keeps the last, so a stop on a riser's edge
    // does not drop it back off the step it took)
    const float mx = x - e.px, mz = z - e.pz, ml = std::sqrt(mx * mx + mz * mz);
    if (ml >= 0.2f * float(sStatFrame - e.frame) && ml < 60.0f) {
      e.dx = mx / ml, e.dz = mz / ml;
    } else if (ml >= 60.0f) {
      e.dx = e.dz = 0.0f; // (moved by a script or a door: no way)
    }
    e.px = x, e.pz = z;
  }
  e.frame = sStatFrame;
  const float v = e.v;
  if (objfeet::sEase.size() > 256) {
    objfeet::sEase.clear(); // (pose ids come and go: never grows without end)
  }
  return onObj ? v : full + v;
}
