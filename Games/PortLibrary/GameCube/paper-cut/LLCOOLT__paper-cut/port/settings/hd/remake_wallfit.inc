/* Remake maps: the AUTOMATIC wall fit (prototype, census branch; $TTYD_REMAKE_WALLFIT=1, off by default). Every room,
 * no rows. The GameCube's collision stays the only collision; the remake's drawn walls often stand inside its walkable
 * space (the floor census: 824 of 2077 failing points are GameCube floor running on under a remake wall, Mario inside
 * the drawn rock), so here the drawn walls move back to the GameCube's collision line instead.
 * 1. The drawn floor, as the floor fit rasterises it (a 4-unit grid, one deck per storey), from the room as it stands
 *    after the hand rows and autofit: a cell is "covered" where a drawn deck lies within -25..+16 of the GameCube floor.
 * 2. Each drawn wall face (|ny| < 0.7, opaque, not alpha-tested, a surface; not sky, cover, decal, water or plants; its
 *    bone shown and not scripted: no Mobj_/Sync_/Evt_/Door bones, nothing a room clip moves or shows, nothing a
 *    GameCube part, a story gate or the camera shows or hides) is tested at its middle (and its corners, when wide):
 *    the GameCube floor under it, and whether the face crosses Mario's body there (floor +5 .. +40).
 * 3. Which way: 3, 6 and 10 units to each side of the face (no further than a GameCube wall), the GameCube floor and
 *    the drawn one. A face with drawn floor on one side and GameCube floor with none drawn on the other (the inside of
 *    the drawn rock) intrudes, and moves toward that side. Drawn floor on both sides (a trunk, a rail, a pillar
 *    standing on the floor) or GameCube floor on neither: left as drawn. The face's normal is only an axis: its sign
 *    (winding, culling) is never trusted.
 * 4. How far: from each corner, at Mario's knee and chest (+10, +30), a GameCube wall ray (marioHitCheck, Mario's own
 *    filter) and a walk over the GameCube floor in 2-unit steps (it ends where the floor ends or jumps more than 6);
 *    the nearer is the collision line. Deeper than kNear somewhere on the face: it intrudes; each corner moves the
 *    whole way to the line, up to kCap. A corner not over the GameCube floor stays (an anchor). kNear is 3, not 10:
 *    the census's failing strips (GameCube floor under a remake wall, "edge") are mostly under 10 wide
 *    ($TTYD_REMAKE_WALLFIT_NEAR=units sets it). A deck up to 16 over the GameCube floor counts as drawn floor (a
 *    tread), and the floor fit's stair cells (autofit::sFeet) are skipped, so stair risers are never walls here.
 * 5. The move is a 2D field over x/z made of those corner moves (and points every 4 units along the face's edges, so
 *    a floor's edge under a long wall follows it), applied to every room vertex in the column (from 20 under the
 *    GameCube floor to kColumn over it): a vertex at a record's own x/z takes it exactly (a wall's top with its foot,
 *    the drawn floor's edge with the wall standing on it), one near takes a Gaussian share (sigma 3, within 10), so
 *    meshes neither tear nor shear.
 * 6. TRIM: a face whose corners over the GameCube floor all have no line within kCap (a drawn wall standing 30+ into
 *    the walkable space: a rock the GameCube never had) cannot be pushed; it is SUNK instead: its vertices that no
 *    other face of the shape keeps (every face holding them is such a face) go 2 under the GameCube floor, so the
 *    face folds flat there. Not hidden: no drawn floor covers that strip, so it shows as a flat patch at floor level
 *    (its own texture, squashed), and a face with one kept corner ends slanted (logged as left, not trimmed). The
 *    rest are logged as left. ($TTYD_REMAKE_WALLFIT_TRIM=0: never sunk.)
 * Runs once per room right after autofit (it waits for the floor bends and the floor fit, and for the GameCube's
 * collision), shapes kept in sBent so the next room puts them back. Drawn only: no collision, script, position or
 * timing changes. The production form computes the same records at Prepare time from the disc's hit tree (the floor
 * census tools read it) and stores them as a per-room table. */
extern "C" void* marioHitCheck(float* ox, float* oy, float* oz, float* dist, float* nx, float* ny, float* nz, float x,
                               float y, float z, float dx, float dy, float dz); // mario/mario_hit.h: Mario's ray
namespace wallfit {

constexpr float kProbe = 2.0f;                    // the GameCube floor probes' grid
constexpr float kBandLo = 5.0f, kBandHi = 40.0f;  // Mario's body over his floor
constexpr float kCap = 30.0f;                     // the farthest a wall moves
constexpr float kColumn = 160.0f;                 // how far over its floor a record moves the room
constexpr float kSigma = 3.0f, kFieldReach = 10.0f, kExact = 0.75f;
constexpr float kNone = -1e9f;
constexpr int kBudget = 400000; // GameCube probes a room may spend (each a ray through the hit tree)

struct Rec {
  float x, z; // where (GameCube units)
  float h;    // the GameCube floor there
  float px, pz;
};
struct Trim {
  size_t shape;
  size_t tri; // its first index in s.idx
  float h;
};

bool sArmed = false;
int sTries = 0;

bool on() {
  static const bool v = envOn("TTYD_REMAKE_WALLFIT");
  return v;
}

void arm() {
  sArmed = on() && !envOn("TTYD_REMAKE_NOMOVE") && sRoomModel && sRoom != nullptr;
  sTries = 0;
}

bool nameHas(const std::string& s, const char* const* words) {
  for (; *words != nullptr; words++) {
    if (s.find(rtNameOf(*words)) != std::string::npos) { // (a word may be a key: port/remake_names.h)
      return true;
    }
  }
  return false;
}

void tick() {
  if (!sArmed || !sRoomModel || sRoom == nullptr || !sFloorBendRows.empty() || (autofit::on() && autofit::sArmed)) {
    return; // (the hand rows and the floor fit first: this fits what they leave)
  }
  if (++sTries > 600) {
    RLOG("%s: wallfit gave up (no GameCube floor)", sRoom->map);
    sArmed = false;
    return;
  }
  const auto t0 = std::chrono::steady_clock::now();
  Model& m = *sRoomModel;
  const float k = sRoom->scale != 0.0f ? sRoom->scale : 1.0f;
  const float ry = sRoom->rotY * 3.14159265f / 180.0f, c = std::cos(ry), sn = std::sin(ry);
  auto world = [&](const std::array<float, 12>& w, const float* p, float out[3]) {
    const float mx = w[0] * p[0] + w[1] * p[1] + w[2] * p[2] + w[3];
    const float my = w[4] * p[0] + w[5] * p[1] + w[6] * p[2] + w[7];
    const float mz = w[8] * p[0] + w[9] * p[1] + w[10] * p[2] + w[11];
    out[0] = sRoom->tx + k * (c * mx + sn * mz);
    out[1] = sRoom->ty + k * my;
    out[2] = sRoom->tz + k * (-sn * mx + c * mz);
  };
  const std::vector<bool>& vis = sRoomVisBase.size() == sRoomWorld.size() ? sRoomVisBase : sRoomPose.vis;
  auto shown = [&](const Shape& s) {
    return !(s.bone >= 0 && size_t(s.bone) < vis.size() && !vis[size_t(s.bone)]);
  };
  // the scripted bones (and all under them): left as drawn, and never moved by the field
  const size_t nb = m.bones.size();
  std::vector<char> mark(nb, 0);
  static const char* const kScriptWords[] = {"Door", "door", "#hb019a1e3a3448779", "Invisible", "Emergency", nullptr};
  for (size_t i = 0; i < nb; i++) {
    const std::string& nm = m.bones[i].name;
    if (nm.rfind("Mobj_", 0) == 0 || nm.rfind("Sync_", 0) == 0 || nm.rfind("Evt_", 0) == 0 ||
        nameHas(nm, kScriptWords)) {
      mark[i] = 1;
    }
  }
  for (const Anim& an : m.anims) {
    for (const BoneAnim& ba : an.bones) {
      if (ba.bone < 0 || size_t(ba.bone) >= nb || mark[size_t(ba.bone)]) {
        continue;
      }
      for (const Curve& cv : ba.curves) {
        float lo = 1e30f, hi = -1e30f;
        for (int q = 0; q <= 8; q++) {
          const float val = cv.eval(cv.start + (cv.end - cv.start) * float(q) / 8.0f);
          lo = std::fmin(lo, val), hi = std::fmax(hi, val);
        }
        for (size_t q = 0; q < cv.frames.size() && q < 64; q++) { // (and at its keys)
          const float val = cv.eval(cv.frames[q]);
          lo = std::fmin(lo, val), hi = std::fmax(hi, val);
        }
        if (hi - lo > 1e-3f) { // (a constant curve is a rest pose, not a move)
          mark[size_t(ba.bone)] = 1;
          break;
        }
      }
    }
    for (const auto& vc : an.visCurves) {
      if (vc.first >= 0 && size_t(vc.first) < nb) {
        mark[size_t(vc.first)] = 1;
      }
    }
  }
  auto markBone = [&](int b) {
    if (b >= 0 && size_t(b) < nb) {
      mark[size_t(b)] = 1;
    }
  };
  for (const auto& l : sHideLinks) {
    markBone(l.second);
  }
  for (const auto& l : sHideLinksAfter) {
    markBone(l.second);
  }
  for (const StoryGate& sg : sStoryGates) {
    markBone(sg.bone);
  }
  for (const CamSideBone& cs : sCamSide) {
    markBone(cs.bone);
  }
  std::vector<char> scripted(nb, 0);
  for (size_t i = 0; i < nb; i++) {
    for (int up = int(i); up >= 0 && !scripted[i]; up = m.bones[size_t(up)].parent) {
      scripted[i] = mark[size_t(up)];
    }
  }
  // the shapes: the field moves (fieldOk) and the walls tested (wallOk), and their vertices in GameCube units
  static const char* const kPlantWords[] = {"Grass", "grass", "Leaf", "leaf", "Plant", "Flower", "Bush", "Water",
                                            nullptr};
  const size_t ns = m.shapes.size();
  std::vector<char> fieldOk(ns, 0), wallOk(ns, 0), deckOk(ns, 0);
  std::vector<std::vector<float>> G(ns);
  for (size_t si = 0; si < ns; si++) {
    const Shape& s = m.shapes[si];
    if (s.skin >= 2 || !s.bi.empty() || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() ||
        size_t(s.bone) >= nb || !shown(s) || size_t(s.mat) >= m.mats.size() || m.mats[size_t(s.mat)].sky) {
      continue;
    }
    const Material& mt = m.mats[size_t(s.mat)];
    // (the drawn floor counts scripted bones too: a door's sill is still drawn floor)
    deckOk[si] = !s.idx.empty() && !autofit::skipMat(mt) && mt.blend == kOpaque &&
                 mt.name.find("Water") == std::string::npos;
    if (scripted[size_t(s.bone)]) {
      continue;
    }
    fieldOk[si] = 1;
    wallOk[si] = deckOk[si] && !mt.cls.alphaTest && mt.cls.kind == rmc::Kind::Surface &&
                 !nameHas(mt.name, kPlantWords) && !nameHas(s.name, kPlantWords);
  }
  for (size_t si = 0; si < ns; si++) {
    if (!fieldOk[si] && !deckOk[si]) {
      continue;
    }
    const Shape& s = m.shapes[si];
    const auto& w = sRoomWorld[size_t(s.bone)];
    G[si].resize(s.pos.size());
    for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
      world(w, &s.pos[v], &G[si][v]);
    }
  }
  // 1. the drawn floor: walkable faces, one height per storey in each 4-unit cell (autofit's grid)
  std::unordered_map<int64_t, std::vector<float>> decks;
  std::vector<std::array<float, 3>> deckProbe; // (a few deck cells: is the GameCube's collision in yet)
  for (size_t si = 0; si < ns; si++) {
    if (!deckOk[si]) {
      continue;
    }
    const Shape& s = m.shapes[si];
    const auto& g = G[si];
    const size_t nv = g.size() / 3;
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      if (s.idx[t] >= nv || s.idx[t + 1] >= nv || s.idx[t + 2] >= nv) {
        continue;
      }
      const float* p[3] = {&g[size_t(s.idx[t]) * 3], &g[size_t(s.idx[t + 1]) * 3], &g[size_t(s.idx[t + 2]) * 3]};
      const float e0[3] = {p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2]};
      const float e1[3] = {p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2]};
      const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
      const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      if (len < 1e-6f || std::fabs(n[1] / len) < 0.7f) {
        continue;
      }
      const float x0 = std::fmin(p[0][0], std::fmin(p[1][0], p[2][0])), x1 = std::fmax(p[0][0], std::fmax(p[1][0], p[2][0]));
      const float z0 = std::fmin(p[0][2], std::fmin(p[1][2], p[2][2])), z1 = std::fmax(p[0][2], std::fmax(p[1][2], p[2][2]));
      const float dd = (p[1][2] - p[2][2]) * (p[0][0] - p[2][0]) + (p[2][0] - p[1][0]) * (p[0][2] - p[2][2]);
      if (std::fabs(dd) < 1e-6f) {
        continue;
      }
      for (int cx = int(std::floor(x0 / autofit::kCell)); cx <= int(std::floor(x1 / autofit::kCell)); cx++) {
        for (int cz = int(std::floor(z0 / autofit::kCell)); cz <= int(std::floor(z1 / autofit::kCell)); cz++) {
          const float x = (float(cx) + 0.5f) * autofit::kCell, z = (float(cz) + 0.5f) * autofit::kCell;
          const float l1 = ((p[1][2] - p[2][2]) * (x - p[2][0]) + (p[2][0] - p[1][0]) * (z - p[2][2])) / dd;
          const float l2 = ((p[2][2] - p[0][2]) * (x - p[2][0]) + (p[0][0] - p[2][0]) * (z - p[2][2])) / dd;
          const float l3 = 1.0f - l1 - l2;
          if (l1 < -0.01f || l2 < -0.01f || l3 < -0.01f) {
            continue;
          }
          const float y = l1 * p[0][1] + l2 * p[1][1] + l3 * p[2][1];
          auto& v = decks[autofit::key(cx, cz)];
          if (std::none_of(v.begin(), v.end(), [&](float e) { return std::fabs(e - y) < 3.0f; }) && v.size() < 8) {
            v.push_back(y);
            if (deckProbe.size() < 64 && (decks.size() % 97) == 1) {
              deckProbe.push_back({x, y, z});
            }
          }
        }
      }
    }
  }
  // the GameCube probes, memoised (2-unit cells, 8-unit storeys: a probe starts at its storey's top)
  int probes = 0;
  std::unordered_map<uint64_t, float> floorMemo;
  auto fkey = [](int cx, int cz, int slab) {
    return (uint64_t(uint32_t(cx) & 0x1FFFFFu) << 43) | (uint64_t(uint32_t(cz) & 0x1FFFFFu) << 22) |
           uint64_t(uint32_t(slab) & 0x3FFFFFu);
  };
  // the GameCube floor (a face up: not a wall's foot) within 120 under (x, yFrom, z), or kNone
  auto floorBelow = [&](float x, float yFrom, float z) {
    const int cx = int(std::floor(x / kProbe)), cz = int(std::floor(z / kProbe)), slab = int(std::floor(yFrom / 8.0f));
    const uint64_t kk = fkey(cx, cz, slab);
    const auto it = floorMemo.find(kk);
    if (it != floorMemo.end()) {
      return it->second;
    }
    probes++;
    float ox = 0.0f, oy = 0.0f, oz = 0.0f, nx = 0.0f, ny = 0.0f, nz = 0.0f, d = 120.0f;
    float h = kNone;
    if (marioHitCheck(&ox, &oy, &oz, &d, &nx, &ny, &nz, (float(cx) + 0.5f) * kProbe, float(slab + 1) * 8.0f,
                      (float(cz) + 0.5f) * kProbe, 0.0f, -1.0f, 0.0f) != nullptr &&
        std::fabs(ny) >= 0.5f) {
      h = oy;
    }
    floorMemo.emplace(kk, h);
    return h;
  };
  // the GameCube wall along (dx, dz) from (x, y, z) within maxd: its distance, or 1e9
  auto wallDist = [&](float x, float y, float z, float dx, float dz, float maxd) {
    probes++;
    float ox = 0.0f, oy = 0.0f, oz = 0.0f, nx = 0.0f, ny = 0.0f, nz = 0.0f, d = maxd;
    if (marioHitCheck(&ox, &oy, &oz, &d, &nx, &ny, &nz, x, y, z, dx, 0.0f, dz) == nullptr) {
      return 1e9f;
    }
    return d;
  };
  // the GameCube floor at (x, z) on the storey at h (within 12), or kNone
  auto walkable = [&](float x, float z, float h) {
    const float h2 = floorBelow(x, h + 14.0f, z);
    return h2 > kNone * 0.5f && std::fabs(h2 - h) <= 12.0f ? h2 : kNone;
  };
  auto covered = [&](float x, float z, float h) {
    const auto it = decks.find(autofit::key(int(std::floor(x / autofit::kCell)), int(std::floor(z / autofit::kCell))));
    return it != decks.end() &&
           std::any_of(it->second.begin(), it->second.end(), [&](float y) { return y - h >= -25.0f && y - h <= 16.0f; });
  };
  // a stair cell of the floor fit (remake treads on a GameCube ramp, left as drawn): its risers are not walls
  const bool feet = autofit::sFeetRoom == sRoom && !autofit::sFeet.empty();
  auto stair = [&](float x, float z) {
    return feet && autofit::sFeet.count(autofit::key(int(std::floor(x / autofit::kCell)),
                                                     int(std::floor(z / autofit::kCell)))) != 0;
  };
  // the GameCube's collision line from (x, z) on the floor at h along (dx, dz): the nearer of a wall (knee or chest
  // high) and the floor's end; 1e9 when neither is within kCap
  auto boundary = [&](float x, float z, float h, float dx, float dz) {
    float tw = std::fmin(wallDist(x, h + 10.0f, z, dx, dz, kCap + 2.0f), wallDist(x, h + 30.0f, z, dx, dz, kCap + 2.0f));
    float hp = h, tf = 1e9f;
    for (float t = 2.0f; t <= std::fmin(tw, kCap + 2.0f); t += 2.0f) {
      const float h2 = floorBelow(x + dx * t, hp + 14.0f, z + dz * t);
      if (h2 <= kNone * 0.5f || std::fabs(h2 - hp) > 6.0f) {
        tf = t - 1.0f;
        break;
      }
      hp = h2;
    }
    const float b = std::fmin(tw, tf);
    return b <= kCap ? b : 1e9f;
  };
  // one side of a face at (x, z) on the floor at h: 0 no GameCube floor, 1 drawn floor, 2 GameCube floor, none drawn
  auto side = [&](float x, float z, float h, float dx, float dz) {
    const float block = wallDist(x, h + 20.0f, z, dx, dz, 10.0f);
    int drawn = 0, bare = 0; // (by majority: a drawn floor stopping just short of the wall is still the open side)
    for (float off : {3.0f, 6.0f, 10.0f}) {
      if (off >= block) {
        break;
      }
      const float h2 = walkable(x + dx * off, z + dz * off, h);
      if (h2 <= kNone * 0.5f) {
        continue;
      }
      (covered(x + dx * off, z + dz * off, h2) ? drawn : bare)++;
    }
    return bare > drawn ? 2 : drawn > 0 ? 1 : 0;
  };
  // the GameCube floor under a face's foot at (x, z) whose body band the face (yLo..yHi) crosses, or kNone
  auto footFloor = [&](float x, float z, float yLo, float yHi) {
    const float c1 = std::fmin(yHi - kBandLo, yLo + 80.0f);
    float h = floorBelow(x, c1, z);
    if (h > kNone * 0.5f && h >= yLo - kBandHi && h <= yHi - kBandLo) {
      return h;
    }
    if (yHi - kBandLo > c1 + 8.0f) {
      h = floorBelow(x, yHi - kBandLo, z);
      if (h > kNone * 0.5f && h >= yLo - kBandHi && h <= yHi - kBandLo) {
        return h;
      }
    }
    return kNone;
  };
  if (deckProbe.empty()) {
    RLOG("%s: wallfit: no drawn floor, nothing to fit", sRoom->map);
    sArmed = false;
    return;
  }
  // (the GameCube's collision in yet? else again next frame)
  bool ready = false;
  for (const auto& p : deckProbe) {
    float ox = 0.0f, oy = 0.0f, oz = 0.0f, nx = 0.0f, ny = 0.0f, nz = 0.0f, d = 200.0f;
    if (marioHitCheck(&ox, &oy, &oz, &d, &nx, &ny, &nz, p[0], p[1] + 60.0f, p[2], 0.0f, -1.0f, 0.0f) != nullptr) {
      ready = true;
      break;
    }
  }
  if (!ready) {
    return;
  }
  static const float kNear = std::getenv("TTYD_REMAKE_WALLFIT_NEAR") != nullptr
                                 ? float(std::atof(std::getenv("TTYD_REMAKE_WALLFIT_NEAR")))
                                 : 3.0f; // (the census's strips are often under 10 wide: deeper than this moves)
  static const bool trimOn = !envOff("TTYD_REMAKE_WALLFIT_TRIM");
  // 2-4. the wall faces
  std::vector<Rec> recs;
  std::vector<Trim> trims;
  int examined = 0, inBand = 0, intruding = 0, pushed = 0, nFree = 0, left = 0, nStair = 0;
  float most = 0.0f;
  bool budget = false;
  for (size_t si = 0; si < ns && !budget; si++) {
    if (!wallOk[si]) {
      continue;
    }
    const Shape& s = m.shapes[si];
    const auto& g = G[si];
    const size_t nv = g.size() / 3;
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      if (probes > kBudget) {
        budget = true;
        break;
      }
      if (s.idx[t] >= nv || s.idx[t + 1] >= nv || s.idx[t + 2] >= nv) {
        continue;
      }
      const float* p[3] = {&g[size_t(s.idx[t]) * 3], &g[size_t(s.idx[t + 1]) * 3], &g[size_t(s.idx[t + 2]) * 3]};
      const float e0[3] = {p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2]};
      const float e1[3] = {p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2]};
      const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
      const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      const float hl = std::sqrt(n[0] * n[0] + n[2] * n[2]);
      if (len < 1e-6f || std::fabs(n[1] / len) >= 0.7f || hl < 1e-6f) {
        continue;
      }
      examined++;
      const float yLo = std::fmin(p[0][1], std::fmin(p[1][1], p[2][1])), yHi = std::fmax(p[0][1], std::fmax(p[1][1], p[2][1]));
      if (yHi - yLo < 2.0f) {
        continue;
      }
      const float ax = n[0] / hl, az = n[2] / hl; // (the face's axis across, either way)
      // the samples: its middle, and its corners pulled a quarter in when it is wider than 8
      const float mx = (p[0][0] + p[1][0] + p[2][0]) / 3.0f, mz = (p[0][2] + p[1][2] + p[2][2]) / 3.0f;
      const float x0 = std::fmin(p[0][0], std::fmin(p[1][0], p[2][0])), x1 = std::fmax(p[0][0], std::fmax(p[1][0], p[2][0]));
      const float z0 = std::fmin(p[0][2], std::fmin(p[1][2], p[2][2])), z1 = std::fmax(p[0][2], std::fmax(p[1][2], p[2][2]));
      float sx[4] = {mx, 0.0f, 0.0f, 0.0f}, sz[4] = {mz, 0.0f, 0.0f, 0.0f}, sh[4];
      int nsmp = 1;
      if (std::fmax(x1 - x0, z1 - z0) > 8.0f) {
        for (int i = 0; i < 3; i++, nsmp++) {
          sx[nsmp] = p[i][0] + (mx - p[i][0]) * 0.25f, sz[nsmp] = p[i][2] + (mz - p[i][2]) * 0.25f;
        }
      }
      bool any = false, onStair = false;
      for (int j = 0; j < nsmp; j++) {
        sh[j] = footFloor(sx[j], sz[j], yLo, yHi);
        any = any || sh[j] > kNone * 0.5f;
        onStair = onStair || stair(sx[j], sz[j]);
      }
      if (!any) {
        continue;
      }
      inBand++;
      if (onStair) {
        nStair++;
        continue;
      }
      // which way: toward the GameCube floor with none drawn, away from the drawn floor
      int votes = 0, both = 0;
      for (int j = 0; j < nsmp; j++) {
        if (sh[j] <= kNone * 0.5f) {
          continue;
        }
        const int sp = side(sx[j], sz[j], sh[j], ax, az), sm = side(sx[j], sz[j], sh[j], -ax, -az);
        votes += sp == 2 && sm == 1 ? 1 : sm == 2 && sp == 1 ? -1 : 0;
        both += sp == 1 && sm == 1 ? 1 : 0;
      }
      if (votes == 0) {
        nFree += both > 0 ? 1 : 0;
        continue;
      }
      const float dx = votes > 0 ? ax : -ax, dz = votes > 0 ? az : -az;
      float depth = 0.0f, hFace = 1e30f;
      for (int j = 0; j < nsmp; j++) {
        if (sh[j] > kNone * 0.5f) {
          depth = std::fmax(depth, boundary(sx[j], sz[j], sh[j], dx, dz));
          hFace = std::fmin(hFace, sh[j]);
        }
      }
      if (depth <= kNear) {
        continue; // (on the line already)
      }
      intruding++;
      // each corner to the line (an anchor where it is not over the GameCube floor, or the line is past kCap)
      float px[3] = {0.0f, 0.0f, 0.0f}, pz[3] = {0.0f, 0.0f, 0.0f};
      int walk = 0, unp = 0, moved = 0;
      for (int i = 0; i < 3; i++) {
        const float hv = walkable(p[i][0], p[i][2], hFace);
        if (hv > kNone * 0.5f) {
          walk++;
          const float b = boundary(p[i][0], p[i][2], hv, dx, dz);
          if (b > kCap) {
            unp++;
          } else if (b > 0.5f) {
            px[i] = dx * b, pz[i] = dz * b;
            most = std::fmax(most, b);
            moved++;
          }
        }
        recs.push_back({p[i][0], p[i][2], hFace, px[i], pz[i]});
      }
      // and every 4 units along its edges, so what meets the face between its corners follows it
      if (moved > 0) {
        for (int i = 0; i < 3; i++) {
          const int j = (i + 1) % 3;
          const float el = std::hypot(p[j][0] - p[i][0], p[j][2] - p[i][2]);
          const int steps = int(el / 4.0f);
          for (int q = 1; q < steps; q++) {
            const float f = float(q) / float(steps);
            recs.push_back({p[i][0] + (p[j][0] - p[i][0]) * f, p[i][2] + (p[j][2] - p[i][2]) * f, hFace,
                            px[i] + (px[j] - px[i]) * f, pz[i] + (pz[j] - pz[i]) * f});
          }
        }
        pushed++;
      } else if (walk > 0 && unp == walk && trimOn) {
        trims.push_back({si, t, hFace});
      } else {
        left++;
      }
    }
  }
  // 6. the trimmed faces' vertices that no kept face holds: sunk under the GameCube floor
  std::vector<std::vector<float>> sinkTo(ns); // per vertex: the height it goes to (kNone: stays)
  int trimmed = 0;
  if (!trims.empty()) {
    std::vector<std::vector<uint16_t>> nTrim(ns);
    for (const Trim& tr : trims) {
      const Shape& s = m.shapes[tr.shape];
      auto& cnt = nTrim[tr.shape];
      auto& to = sinkTo[tr.shape];
      if (cnt.empty()) {
        cnt.assign(G[tr.shape].size() / 3, 0);
        to.assign(G[tr.shape].size() / 3, -kNone);
      }
      for (int i = 0; i < 3; i++) {
        const uint32_t v = s.idx[tr.tri + size_t(i)];
        cnt[v] = uint16_t(std::min(int(cnt[v]) + 1, 65535));
        to[v] = std::fmin(to[v], tr.h - 2.0f);
      }
    }
    for (size_t si = 0; si < ns; si++) {
      if (nTrim[si].empty()) {
        continue;
      }
      const Shape& s = m.shapes[si];
      std::vector<uint16_t> nAll(nTrim[si].size(), 0);
      for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
        for (int i = 0; i < 3; i++) {
          const uint32_t v = s.idx[t + size_t(i)];
          if (v < nAll.size()) {
            nAll[v] = uint16_t(std::min(int(nAll[v]) + 1, 65535));
          }
        }
      }
      for (size_t v = 0; v < nAll.size(); v++) {
        if (nTrim[si][v] == 0 || nTrim[si][v] != nAll[v] || G[si][v * 3 + 1] <= sinkTo[si][v]) {
          sinkTo[si][v] = kNone; // (a kept face holds it, or it is under the floor already)
        }
      }
    }
    for (const Trim& tr : trims) {
      const Shape& s = m.shapes[tr.shape];
      bool all = true;
      for (int i = 0; i < 3; i++) {
        all = all && sinkTo[tr.shape][s.idx[tr.tri + size_t(i)]] > kNone * 0.5f;
      }
      trimmed += all ? 1 : 0;
      left += all ? 0 : 1;
    }
  }
  // 5. the field: every room vertex in a record's column, by the records near it in x/z
  std::unordered_map<int64_t, std::vector<uint32_t>> grid; // 8-unit cells -> records
  for (size_t i = 0; i < recs.size(); i++) {
    grid[autofit::key(int(std::floor(recs[i].x / 8.0f)), int(std::floor(recs[i].z / 8.0f)))].push_back(uint32_t(i));
  }
  int bentShapes = 0, bentVerts = 0;
  for (size_t si = 0; si < ns && (!recs.empty() || trimmed > 0); si++) {
    if (!fieldOk[si]) {
      continue;
    }
    Shape& s = m.shapes[si];
    const auto& g = G[si];
    const auto& w = sRoomWorld[size_t(s.bone)];
    const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                a22 = w[10];
    const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
    if (std::fabs(det) < 1e-12f) {
      continue;
    }
    // (the bone's 3x3 inverted, as bendSetup: a model-space step in its own space)
    const float inv[9] = {(a11 * a22 - a12 * a21) / det, (a02 * a21 - a01 * a22) / det, (a01 * a12 - a02 * a11) / det,
                          (a12 * a20 - a10 * a22) / det, (a00 * a22 - a02 * a20) / det, (a02 * a10 - a00 * a12) / det,
                          (a10 * a21 - a11 * a20) / det, (a01 * a20 - a00 * a21) / det, (a00 * a11 - a01 * a10) / det};
    const bool already = std::any_of(sBent.begin(), sBent.end(), [&](const BentShape& b) { return b.s == &s; });
    BentShape saved{&s, s.pos, {s.lo[0], s.lo[1], s.lo[2]}, {s.hi[0], s.hi[1], s.hi[2]}, {}};
    const std::vector<float>* sink = sinkTo[si].empty() ? nullptr : &sinkTo[si];
    int nv = 0;
    for (size_t v = 0; v + 2 < g.size(); v += 3) {
      const float gx = g[v], gy = g[v + 1], gz = g[v + 2];
      const int cx = int(std::floor(gx / 8.0f)), cz = int(std::floor(gz / 8.0f));
      float ex = 0.0f, ez = 0.0f, sw = 0.0f, sx = 0.0f, sz = 0.0f;
      int ne = 0;
      for (int a = -2; a <= 2; a++) {
        for (int b = -2; b <= 2; b++) {
          const auto it = grid.find(autofit::key(cx + a, cz + b));
          if (it == grid.end()) {
            continue;
          }
          for (const uint32_t ri : it->second) {
            const Rec& r = recs[ri];
            if (gy < r.h - 20.0f || gy > r.h + kColumn) {
              continue;
            }
            const float qx = r.x - gx, qz = r.z - gz, d2 = qx * qx + qz * qz;
            if (d2 > kFieldReach * kFieldReach) {
              continue;
            }
            if (d2 < kExact * kExact) {
              ex += r.px, ez += r.pz, ne++;
            }
            const float wgt = std::exp(-d2 / (2.0f * kSigma * kSigma));
            sw += wgt, sx += wgt * r.px, sz += wgt * r.pz;
          }
        }
      }
      float dx = 0.0f, dz = 0.0f, dy = 0.0f;
      if (ne > 0) {
        dx = ex / float(ne), dz = ez / float(ne);
      } else if (sw > 1e-4f) {
        dx = sx / std::fmax(sw, 1.0f), dz = sz / std::fmax(sw, 1.0f); // (fades out away from the face)
      }
      if (sink != nullptr && (*sink)[v / 3] > kNone * 0.5f) {
        dy = (*sink)[v / 3] - gy;
      }
      if (std::fabs(dx) < 0.05f && std::fabs(dz) < 0.05f && dy == 0.0f) {
        continue;
      }
      // GameCube x/z to the model's (the room turns about y), then into the bone's own space
      const float mdx = (c * dx - sn * dz) / k, mdy = dy / k, mdz = (sn * dx + c * dz) / k;
      for (int i = 0; i < 3; i++) {
        s.pos[v + size_t(i)] += inv[i * 3] * mdx + inv[i * 3 + 1] * mdy + inv[i * 3 + 2] * mdz;
      }
      nv++;
    }
    if (nv == 0) {
      continue;
    }
    for (int i = 0; i < 3; i++) {
      s.lo[i] = s.hi[i] = s.pos[size_t(i)];
    }
    for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
      for (int i = 0; i < 3; i++) {
        s.lo[i] = std::fmin(s.lo[i], s.pos[v + size_t(i)]);
        s.hi[i] = std::fmax(s.hi[i], s.pos[v + size_t(i)]);
      }
    }
    if (!already) {
      sBent.push_back(std::move(saved));
    }
    bentShapes++;
    bentVerts += nv;
  }
  const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
  int nScripted = 0;
  for (size_t i = 0; i < nb; i++) {
    nScripted += scripted[i] ? 1 : 0;
  }
  RLOG("%s: wallfit: %d wall faces examined, %d across Mario's body, %d intruding: %d pushed, %d trimmed (sunk), %d "
       "left (no line within %.0f); %d free-standing, %d on stairs; %d of %zu bones scripted (left as drawn); %d "
       "shapes / %d vertices moved, up to %.1f; %d probes%s, %.0f ms",
       sRoom->map, examined, inBand, intruding, pushed, trimmed, left, kCap, nFree, nStair, nScripted, nb, bentShapes,
       bentVerts, most, probes, budget ? " (budget hit: the rest left)" : "", ms);
  sArmed = false;
}

} // namespace wallfit
