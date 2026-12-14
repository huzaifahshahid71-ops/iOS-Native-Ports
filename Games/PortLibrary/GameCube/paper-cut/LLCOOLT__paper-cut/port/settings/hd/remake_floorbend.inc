/* Remake maps: drawn floors bent onto the GameCube's walkable floor, vertex by vertex (remake_3d.cpp: armed by
 * moveSetup after bendSetup, done by hideApply on the first frame the GameCube's collision answers). For bones whose
 * floor is at several heights against one GameCube floor under each part: a rope bridge that sags where the
 * GameCube's bridge is flat (dou_08's two bridges: Mario sank to the chest at their middle), steps against a
 * GameCube ramp. Drawn only: the vertices of the bone's shapes move; the remake's .csb and the GameCube's collision
 * are never touched.
 * How: the bone's shapes in GameCube units, on a 4-unit x/z grid (coarser on a big bone: 10000 cells over its box at
 * most). In each cell, of the bone's upward faces (its walking surface, its rail tops...), the one nearest the GameCube floor under it (searchUnder2 from above them; a floor more
 * than kReach away counts as none) is its deck; the cell's lift is blend x (GameCube floor - deck), averaged over its
 * neighbours so the deck stays smooth. Every vertex of the bone takes its cell's lift (or the nearest cell's within
 * 3), so the planks, ropes and posts over a cell move together. blend < 1 keeps a little of the remake's sag.
 * Rows with perPlate go by plates instead (floorBendPlates: each tread, landing or carpet run moves whole, so steps
 * keep their shape; for bones whose lift jumps between neighbour cells).
 * Our own rule on the GameCube's floor (no remake data). $TTYD_REMAKE_FLOORBEND=0: none. */
struct FloorBend {
  const char* map;
  const char* bone;
  float blend;           // 0..1: how much of the way to the GameCube's floor
  bool perPlate = false; // by plates (floorBendPlates, below) instead of by cells
  // by plates: a plate may move UP this far (0: kPlateCap) and the GameCube floor is looked for this far over its
  // deck (0: kReach). For stairs whose treads rise less than the GameCube's steps (las_02/las_06: the remake's rise
  // 25 a tread, the GameCube's 30), so each tread's lift grows by ~5 a step up the run, past kPlateCap by the 4th
  // tread and kReach by the 6th (Mario stood a tread over the carpet on las_02's run)
  float capUp = 0.0f, reach = 0.0f;
  // by plates, STAIRS BY HEIGHT (stairStretch, below): boxes (x0, x1, z0, z1 in GameCube units, then the fade outside
  // the box along x and along z; nBoxes of them) round stair runs. In each, the plates there give knots (deck height,
  // its move) and every vertex of the room in the box (the treads, the stone under them, the rails) moves by the
  // knots' lift at its own height, so the run stretches as one piece: the treads land on the GameCube's steps and the
  // stone under them follows (moving the treads alone left black gaps under each: run r6)
  const float* boxes = nullptr;
  int nBoxes = 0;
  const char* const* stretchMats = nullptr; // (the materials that stretch, by name prefix; nullptr: all)
  // knots of the row's own ((height, lift) pairs, nKnots of them) instead of the plates': a floor dropped in a box
  // (las_20's door landing, below)
  const float* knots = nullptr;
  int nKnots = 0;
};
// las_20 (story 405): the landing inside the e_bero door is a pit 50 deep on the GameCube (floor -410, x 588..700,
// z -140..140), and flat with the room's checker floor (-360) in the remake: Mario and his partner stood
// under the drawn floor, only their feet showing below it (run cmp, spawn). The checker floor's tiles over the landing
// drop 50 (the tiles at -360 only; its walls and the door stay); a hard edge at x 585, where the GameCube's step is
const float kLas20Landing[] = {585.0f, 760.0f, -160.0f, 160.0f, 0.0f, 0.0f};
const float kLas20Drop[] = {-367.0f, 0.0f, -363.0f, -50.0f, -357.0f, -50.0f, -353.0f, 0.0f};
const char* const kLas20Mats[] = {"#h98a3236d94d1f36d", nullptr};
// las_02/las_06's two stair runs (the same model): the long run from the middle landing up to the top floor and the
// short one from the ground floor up to the middle landing (plates 2-8 and 9-15 in the bend log, run r5); what of
// the room stretches there: the carpet, the stone steps, the rails and their covers (not the arches, pillars or gates).
// The long run's treads span z -152..-48 against the back wall at z -150, built of the same bone: the box
// stops at -146 with no fade along z, so the wall stays whole (its bricks sheared at the stair: run r10) and only the
// treads' last strip at the wall stays as drawn. The fade along x (20) meets the landings
const float kLas02Stairs[] = {225.0f, 505.0f, -146.0f, -40.0f, 20.0f, 0.0f, -505.0f, -225.0f, -40.0f, 40.0f, 20.0f, 20.0f};
const char* const kLas02StairMats[] = {"#h38e453772f0205ce", "#hf616087834cba94a", "#he1b91d2c49ddb36a", "#h17c62c9d0f1f7f7c", nullptr};
const FloorBend kFloorBend[] = {
    // dou_08's rope bridges: drawn 0.2..18.2 (the long one) and 7.9..13.3 (the short one) under a flat GameCube bridge
    // (22.5 at the long one's middle; the short one 1..12 over its deck everywhere)
    // (cells off by more than 2, before -> after, by the rule offline: rmA/bendsim.py)
    {"dou_08", "#h7db80cbab5fdd973", 0.9f}, // 98% -> 3%
    {"dou_08", "#h7db80dbab5fddb26", 0.9f}, // 25% -> 2% (after kFloorFit's +4.9)
    {"dou_08", "#h7db80ebab5fddcd9", 0.9f}, // 88% -> 11%
    // bones at several heights with one gently changing GameCube floor under them (the lift changes by 4.3 or less
    // between neighbour cells; a bend with steeper changes would tear or stretch the remake's own steps: those go
    // by plates, below)
    {"las_19", "#hb9a97fa4bfcdde37", 0.9f},       // 68% -> 5%
    // (las_09's floor bend row dropped 11-19: kBoneMove now lowers the bone 3.2, and the bend on top of it put the
    // room's floor off by more than 2 on 8% of it instead of 4% (the census floor tool, bends simulated))
    {"las_09", "#hdced1871de5aff13", 0.9f},  // 34% -> 2% (after kBoneMove's -6.5)
    {"las_21", "#h0c54915a3f129a11", 0.9f},       // 70% -> 3%
    {"moo_00", "#he8e7c5dd0fbee537", 0.9f},      // 65% -> 10%
    {"aji_19", "#hf11564cc75a8d5a6", 0.9f},      // 100% -> 0%
    // BY PLATES (floorBendPlates): bones with several heights, one GameCube floor under each plate (a tread, a
    // landing, a carpet run): each plate moves whole, so the remake's steps keep their shape. The bone's plate cells
    // off by more than 2, before -> after (offline, the same rule: rmA/platesim.py)
    {"las_01", "Carpet", 1.0f, true},       // 92% -> 17% (88 of 95 plates)
    // (las_02/06 Carpet: up to 30 up, the floor looked for 35 over: the stair treads, capUp/reach above)
    // (the stair runs by height, stairStretch; the rest of the carpet as drawn: every plate followed the big floor)
    {"las_02", "Carpet", 1.0f, true, 30.0f, 35.0f, kLas02Stairs, 2, kLas02StairMats},
    {"las_02", "#h199aad019822d7de", 1.0f, true}, // 93% -> 40%
    {"las_06", "Carpet", 1.0f, true, 30.0f, 35.0f, kLas02Stairs, 2, kLas02StairMats}, // (las_02's model)
    {"las_06", "#h199aad019822d7de", 1.0f, true},
    {"las_08", "Carpet", 1.0f, true},       // 83% -> 29% (the upper floor +10; the stairs' lowest treads kept)
    {"las_20", "#h0c54905a3f12985e", 1.0f, true, 0.0f, 0.0f, kLas20Landing, 1, kLas20Mats, kLas20Drop, 4}, // (the door landing)
    {"las_20", "#h0c54945a3f129f2a", 1.0f, true},       // 100% -> 20%
    {"las_20", "#hc220a7d23d7dd05f", 1.0f, true}, // 91% -> 64%
    {"las_22", "#h0c54945a3f129f2a", 1.0f, true},       // 90% -> 73%
    {"las_22", "#h0c548e5a3f1294f8", 1.0f, true},       // 91% -> 26%
    {"las_22", "Cover", 1.0f, true},        // 91% -> 36%
    {"gra_06", "Floor", 1.0f, true},        // 60% -> 27%
    {"aji_19", "#he80b09063f4e24c7", 1.0f, true},       // 100% -> 0%
    {"dou_01", "Floor1", 1.0f, true},       // 47% -> 14%
    {"dou_01", "#h3c849bcb1bbcf976", 1.0f, true},       // 100% -> 54%
    // cameras+bridge #4, 11-19 (census floors tail; offline by the same rule, rmA/bendsim.py and platesim.py)
    {"muj_01", "#h34135024c10c9e43", 0.9f},          // 28% -> 1%
    {"moo_05", "#h8664dfb684fd502f", 0.9f}, // 76% -> 3%
    {"moo_05", "#h8664dcb684fd4b16", 0.9f}, // 55% -> 4%
    {"moo_00", "#he8e7c2dd0fbee01e", 0.9f},       // 78% -> 16% (steepest step 4.0/cell)
    {"gor_02", "#h7fb14aa1c07e2c7a", 0.9f},      // 54% -> 13%
    {"las_21", "#h0c548f5a3f1296ab", 1.0f, true},  // by plates: 69% -> 8%
    // left as drawn (each plate over two GameCube floors): tou_04's floor (one flat plate; the GameCube's floor has a
    // pit 10 lower), las_20's two floors, moo_01's ground, aji_19's floor half, hom_00's ballast and its neighbours
    {nullptr, nullptr, 0.0f},
};

extern "C" void* searchUnder2(float* y, float x, float y0, float z); // mario/mario_hit.h: the GameCube floor below

std::vector<std::pair<const FloorBend*, int>> sFloorBendRows; // armed for this room: (the row, its bone)
int sFloorBendTries = 0;

void floorBendArm() {
  sFloorBendRows.clear();
  sFloorBendTries = 0;
  if (envOff("TTYD_REMAKE_FLOORBEND") || envOn("TTYD_REMAKE_NOMOVE") || !sRoomModel || sRoom == nullptr) {
    return;
  }
  for (const FloorBend* fb = kFloorBend; fb->map != nullptr; fb++) {
    if (std::strcmp(fb->map, sRoom->map) == 0) {
      const int b = boneIndex(*sRoomModel, fb->bone);
      if (b < 0) {
        RLOG("%s: no bone %s to bend onto the GameCube floor", sRoom->map, fb->bone);
      } else {
        sFloorBendRows.emplace_back(fb, b);
      }
    }
  }
}

/* BY PLATES (rows with perPlate). The bone's shapes (its subtree) in GameCube units, corners welded at 0.25. PLATES:
 * upward faces joined by shared corners (a tread, a landing, a carpet run; risers and walls are in no plate). Per
 * plate, per 4-unit cell of its faces: deck = the face height nearest the GameCube floor under it (as the cell rule),
 * d = floor - deck. Judged on the plate's inner cells (the outline's cells see the GameCube's own outline):
 *   RIGID: 85% of its cells within 1.5 of the median d -> the whole plate moves by it;
 *   PLANE: else a least-squares plane d = a + bx + cz, 85% within 1.5 and sloping 0.05 at most -> moves by it;
 *   left as drawn: else (two GameCube floors under it: remake steps on a GameCube ramp), a median past kPlateCap
 *   (another level's floor), fewer than 3 cells over a GameCube floor, or a move down past another bone's floor
 *   on a quarter of its corners (it would only hide under it).
 * Corners in no plate (risers, walls, undersides) take the move of the plate nearest along the edges (edges also join
 * corners of separate pieces within 1 unit), so a riser stretches between its two treads. Where two plates' moves
 * would turn a face over, open a seam between corners at one height, or leave a step under half or over twice its
 * height, the plate with fewer cells follows the other's move (repeated until none). */
constexpr float kPlateCell = 4.0f, kPlateTol = 1.5f, kPlateShare = 0.85f, kPlateCap = 12.0f, kPlateSlope = 0.05f;

struct PlateMove {
  int kind = 0; // 0 left as drawn, 1 rigid, 2 plane
  float a = 0.0f, bx = 0.0f, cz = 0.0f;
  float at(float x, float z) const { return kind == 0 ? 0.0f : a + bx * x + cz * z; }
};

PlateMove plateFit(const std::map<std::pair<int, int>, float>& all, float capUp = kPlateCap) {
  PlateMove f;
  if (all.size() < 3) {
    return f;
  }
  std::vector<std::pair<std::pair<int, int>, float>> use;
  for (const auto& [at, d] : all) {
    bool in = true;
    for (int i = -1; i <= 1 && in; i++) {
      for (int j = -1; j <= 1 && in; j++) {
        in = all.count({at.first + i, at.second + j}) > 0;
      }
    }
    if (in) {
      use.emplace_back(at, d);
    }
  }
  if (use.size() < 3) {
    use.assign(all.begin(), all.end());
  }
  const size_t n = use.size();
  std::vector<float> v(n);
  for (size_t i = 0; i < n; i++) {
    v[i] = use[i].second;
  }
  std::vector<float> s = v;
  std::sort(s.begin(), s.end());
  const float med = n % 2 ? s[n / 2] : 0.5f * (s[n / 2 - 1] + s[n / 2]);
  if (med < -kPlateCap || med > capUp) {
    return f;
  }
  size_t near = 0;
  for (float d : v) {
    near += std::fabs(d - med) < kPlateTol;
  }
  if (float(near) >= kPlateShare * float(n)) {
    f.kind = 1, f.a = med;
    return f;
  }
  // the plane, fitted three times, each time on the cells nearest it (the 70% nearest, or those within kPlateTol)
  double x0 = 0.0, z0 = 0.0;
  std::vector<double> xs(n), zs(n);
  for (size_t i = 0; i < n; i++) {
    xs[i] = (use[i].first.first + 0.5) * kPlateCell, zs[i] = (use[i].first.second + 0.5) * kPlateCell;
    x0 += xs[i] / double(n), z0 += zs[i] / double(n);
  }
  auto det3 = [](const double M[3][3]) {
    return M[0][0] * (M[1][1] * M[2][2] - M[1][2] * M[2][1]) - M[0][1] * (M[1][0] * M[2][2] - M[1][2] * M[2][0]) +
           M[0][2] * (M[1][0] * M[2][1] - M[1][1] * M[2][0]);
  };
  std::vector<char> keep(n, 1);
  double sol[3] = {med, 0.0, 0.0};
  std::vector<double> r(n);
  for (int it = 0; it < 3; it++) {
    double A[3][3] = {}, B[3] = {};
    int used = 0;
    for (size_t i = 0; i < n; i++) {
      if (!keep[i]) {
        continue;
      }
      const double row[3] = {1.0, xs[i] - x0, zs[i] - z0};
      for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
          A[a][b] += row[a] * row[b];
        }
        B[a] += row[a] * v[i];
      }
      used++;
    }
    const double det = det3(A);
    if (used < 3 || std::fabs(det) < 1e-9) {
      break;
    }
    for (int col = 0; col < 3; col++) { // (Cramer)
      double M[3][3];
      std::memcpy(M, A, sizeof M);
      for (int a = 0; a < 3; a++) {
        M[a][col] = B[a];
      }
      sol[col] = det3(M) / det;
    }
    for (size_t i = 0; i < n; i++) {
      r[i] = std::fabs(sol[0] + sol[1] * (xs[i] - x0) + sol[2] * (zs[i] - z0) - v[i]);
    }
    std::vector<double> rs = r;
    std::sort(rs.begin(), rs.end());
    const double cut = std::max(double(kPlateTol), rs[std::min(n - 1, size_t(0.7 * double(n - 1) + 0.5))]);
    for (size_t i = 0; i < n; i++) {
      keep[i] = r[i] < cut;
    }
  }
  near = 0;
  for (size_t i = 0; i < n; i++) {
    near += std::fabs(sol[0] + sol[1] * (xs[i] - x0) + sol[2] * (zs[i] - z0) - v[i]) < kPlateTol;
  }
  if (float(near) >= kPlateShare * float(n) && std::fabs(sol[1]) <= kPlateSlope && std::fabs(sol[2]) <= kPlateSlope) {
    f.kind = 2, f.bx = float(sol[1]), f.cz = float(sol[2]), f.a = float(sol[0] - sol[1] * x0 - sol[2] * z0);
  }
  return f;
}

// STAIRS BY HEIGHT (rows with boxes; FloorBend.boxes above). own: each plate's move as judged; plateBox: its cells' x/z
// box and mean deck height. Per box: knots (deck height, move) from the plates whose cells reach into it (an as-drawn
// plate is a knot with no move, so the run meets the floor it leaves as drawn), kept rising (a knot's new height never
// under the one below it: the top tread may close up with the landing); then every vertex of the room's unskinned
// shapes of the row's materials in the box moves up by the knots' lift at its own height (below the first knot the
// first's, over the last the last's), fading out outside the box over the box's own x and z fades. Our own rule on
// the GameCube's floor (no remake data).

bool stairStretch(const FloorBend& row, const std::vector<PlateMove>& own,
                  const std::vector<std::array<float, 5>>& plateBox, int& bentShapes, int& bentVerts) {
  Model& m = *sRoomModel;
  static const bool stretchLog = envOn("TTYD_REMAKE_BENDLOG");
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
  for (int b = 0; b < row.nBoxes; b++) {
    const float* bx = row.boxes + size_t(b) * 6;
    std::vector<std::pair<float, float>> knots; // (height, lift)
    for (int q = 0; q < row.nKnots; q++) {
      knots.emplace_back(row.knots[q * 2], row.knots[q * 2 + 1]); // (the row's own: no plates)
    }
    for (size_t p = 0; p < own.size() && p < plateBox.size() && row.knots == nullptr; p++) {
      const auto& pb = plateBox[p];
      if (pb[1] < bx[0] || pb[0] > bx[1] || pb[3] < bx[2] || pb[2] > bx[3]) {
        continue;
      }
      knots.emplace_back(pb[4], own[p].at(0.5f * (pb[0] + pb[1]), 0.5f * (pb[2] + pb[3])));
      if (stretchLog) {
        RLOG("%s: stair stretch %s box %d: plate %zu x %.0f..%.0f z %.0f..%.0f deck %.1f", sRoom->map, row.bone, b, p,
             pb[0], pb[1], pb[2], pb[3], pb[4]);
      }
    }
    std::sort(knots.begin(), knots.end());
    std::vector<std::pair<float, float>> kn; // (knots within a unit of each other: one, their mean)
    for (const auto& q : knots) {
      if (!kn.empty() && q.first - kn.back().first < 1.0f) {
        kn.back().second = 0.5f * (kn.back().second + q.second);
      } else {
        kn.push_back(q);
      }
    }
    for (size_t i = 1; i < kn.size() && row.knots == nullptr; i++) {
      const float below = kn[i - 1].first + kn[i - 1].second;
      if (kn[i].first + kn[i].second < below) {
        kn[i].second = below - kn[i].first;
      }
    }
    if (kn.size() < 2) {
      RLOG("%s: stair stretch %s box %d: %zu knots, left as drawn", sRoom->map, row.bone, b, kn.size());
      continue;
    }
    auto liftAt = [&](float y) {
      if (y <= kn.front().first) {
        return kn.front().second;
      }
      for (size_t i = 1; i < kn.size(); i++) {
        if (y <= kn[i].first) {
          const float t = (y - kn[i - 1].first) / (kn[i].first - kn[i - 1].first);
          return kn[i - 1].second + t * (kn[i].second - kn[i - 1].second);
        }
      }
      return kn.back().second;
    };
    int moved = 0, shapesHere = 0;
    float most = 0.0f;
    for (Shape& s : m.shapes) {
      if (s.skin >= 2 || !s.bi.empty() || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size()) {
        continue;
      }
      const auto& w = sRoomWorld[size_t(s.bone)];
      const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                  a22 = w[10];
      const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
      if (std::fabs(det) < 1e-12f) {
        continue;
      }
      const float upv[3] = {(a02 * a21 - a01 * a22) / det, (a00 * a22 - a02 * a20) / det,
                            (a01 * a20 - a00 * a21) / det};
      std::vector<float> lifts(s.pos.size() / 3, 0.0f);
      bool any = false;
      size_t inside = 0;
      std::map<int, int> zs; // (the log: corners in the box by 10 units of z)
      for (size_t v = 0; v < lifts.size(); v++) {
        float g[3];
        world(w, &s.pos[v * 3], g);
        // (outside the box: faded over its feather along x and along z, each its own; 0 = a hard edge)
        const float ox = std::fmax(bx[0] - g[0], g[0] - bx[1]), oz = std::fmax(bx[2] - g[2], g[2] - bx[3]);
        if ((ox > 0.0f && ox >= bx[4]) || (oz > 0.0f && oz >= bx[5])) {
          continue;
        }
        const float wx = ox <= 0.0f ? 1.0f : 1.0f - ox / bx[4], wz = oz <= 0.0f ? 1.0f : 1.0f - oz / bx[5];
        inside += ox <= 0.0f && oz <= 0.0f;
        if (stretchLog && ox <= 0.0f && oz <= 0.0f) {
          zs[int(std::floor(g[2] / 10.0f))]++;
        }
        const float wgt = wx * wz;
        lifts[v] = wgt * liftAt(g[1]);
        any = any || lifts[v] != 0.0f;
      }
      // only the run's own pieces: the row's materials (the treads' carpet, the stone under them, the rails). The
      // walls behind stay whole (their bricks sheared where the part in the box stretched: run r7); the room's shapes
      // are one per material over the whole room, so the material, not the shape's share in the box, decides
      const char* matName = size_t(s.mat) < m.mats.size() ? m.mats[size_t(s.mat)].name.c_str() : "";
      bool mine = row.stretchMats == nullptr;
      for (const char* const* q = row.stretchMats; q != nullptr && *q != nullptr && !mine; q++) {
        const char* pre = rtNameOf(*q); // (a key: the material's name)
        mine = std::strncmp(matName, pre, std::strlen(pre)) == 0;
      }
      if (stretchLog && any) {
        std::string zl;
        for (const auto& [zb, n] : zs) {
          char t[24];
          std::snprintf(t, sizeof t, " %d:%d", zb * 10, n);
          zl += t;
        }
        RLOG("%s: stair stretch %s box %d: shape %s (%s) %zu of %zu corners in the box%s; by z%s", sRoom->map, row.bone,
             b, s.name.c_str(), matName, inside, lifts.size(), mine ? "" : ": left (not the run's material)",
             zl.c_str());
      }
      if (!any || !mine) {
        continue;
      }
      if (std::none_of(sBent.begin(), sBent.end(), [&](const BentShape& bs) { return bs.s == &s; })) {
        sBent.push_back(BentShape{&s, s.pos, {s.lo[0], s.lo[1], s.lo[2]}, {s.hi[0], s.hi[1], s.hi[2]}, {}});
        bentShapes++;
      }
      for (size_t v = 0; v < lifts.size(); v++) {
        if (lifts[v] == 0.0f) {
          continue;
        }
        for (int i = 0; i < 3; i++) {
          s.pos[v * 3 + size_t(i)] += upv[i] * lifts[v] / k;
        }
        most = std::max(most, std::fabs(lifts[v]));
        moved++;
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
      shapesHere++;
    }
    bentVerts += moved;
    std::string ks;
    for (const auto& q : kn) {
      char t[32];
      std::snprintf(t, sizeof t, " %.0f%+.1f", q.first, q.second);
      ks += t;
    }
    RLOG("%s: stair stretch %s box %d: knots%s; %d corners of %d shapes moved, up to %.1f", sRoom->map, row.bone, b,
         ks.c_str(), moved, shapesHere, most);
  }
  return true;
}

// the bone rb's shapes by plates (false: no GameCube floor answered yet; again next frame)
bool floorBendPlates(const FloorBend& row, int rb, const std::vector<Shape*>& shapes, int& bentShapes, int& bentVerts) {
  Model& m = *sRoomModel;
  const float k = sRoom->scale != 0.0f ? sRoom->scale : 1.0f;
  const float ry = sRoom->rotY * 3.14159265f / 180.0f, c = std::cos(ry), sn = std::sin(ry);
  const float kReach = row.reach > 0.0f ? row.reach : 25.0f;
  const float capUp = row.capUp > 0.0f ? row.capUp : kPlateCap;
  auto world = [&](const std::array<float, 12>& w, const float* p, float out[3]) {
    const float mx = w[0] * p[0] + w[1] * p[1] + w[2] * p[2] + w[3];
    const float my = w[4] * p[0] + w[5] * p[1] + w[6] * p[2] + w[7];
    const float mz = w[8] * p[0] + w[9] * p[1] + w[10] * p[2] + w[11];
    out[0] = sRoom->tx + k * (c * mx + sn * mz);
    out[1] = sRoom->ty + k * my;
    out[2] = sRoom->tz + k * (-sn * mx + c * mz);
  };
  auto cellOf = [](float x, float z) {
    return std::make_pair(int(std::floor(x / kPlateCell)), int(std::floor(z / kPlateCell)));
  };
  auto key3 = [](long long x, long long y, long long z) {
    return (uint64_t(x + (1 << 20)) & 0x1FFFFF) << 42 | (uint64_t(y + (1 << 20)) & 0x1FFFFF) << 21 |
           (uint64_t(z + (1 << 20)) & 0x1FFFFF);
  };
  auto normal = [](const float* a, const float* b, const float* q, float n[3]) {
    const float e0[3] = {b[0] - a[0], b[1] - a[1], b[2] - a[2]}, e1[3] = {q[0] - a[0], q[1] - a[1], q[2] - a[2]};
    n[0] = e0[1] * e1[2] - e0[2] * e1[1], n[1] = e0[2] * e1[0] - e0[0] * e1[2], n[2] = e0[0] * e1[1] - e0[1] * e1[0];
    return std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
  };
  // welded corners
  std::vector<std::vector<int>> vid(shapes.size());
  std::vector<std::array<float, 3>> W;
  std::unordered_map<uint64_t, int> weld;
  for (size_t si = 0; si < shapes.size(); si++) {
    const Shape& s = *shapes[si];
    const auto& w = sRoomWorld[size_t(s.bone)];
    vid[si].resize(s.pos.size() / 3);
    for (size_t v = 0; v < vid[si].size(); v++) {
      float g[3];
      world(w, &s.pos[v * 3], g);
      const uint64_t key = key3(std::llround(g[0] * 4.0f), std::llround(g[1] * 4.0f), std::llround(g[2] * 4.0f));
      const auto [it, fresh] = weld.emplace(key, int(W.size()));
      if (fresh) {
        W.push_back({g[0], g[1], g[2]});
      }
      vid[si][v] = it->second;
    }
  }
  const int nv = int(W.size());
  auto Wp = [&](int i) { return W[size_t(i)].data(); };
  // faces (welded) and which are upward
  std::vector<std::array<int, 3>> F;
  std::vector<char> upward;
  for (size_t si = 0; si < shapes.size(); si++) {
    const Shape& s = *shapes[si];
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      const uint32_t a = s.idx[t], b = s.idx[t + 1], q = s.idx[t + 2];
      if (a >= vid[si].size() || b >= vid[si].size() || q >= vid[si].size()) {
        continue;
      }
      const std::array<int, 3> f{vid[si][a], vid[si][b], vid[si][q]};
      float n[3];
      const float len = normal(Wp(f[0]), Wp(f[1]), Wp(f[2]), n);
      if (f[0] == f[1] || f[1] == f[2] || f[0] == f[2] || len < 1e-6f) {
        continue;
      }
      F.push_back(f);
      upward.push_back(std::fabs(n[1] / len) > 0.7f);
    }
  }
  // plates: upward faces joined by shared corners
  std::vector<int> uf(static_cast<size_t>(nv));
  for (int i = 0; i < nv; i++) {
    uf[size_t(i)] = i;
  }
  auto ufFind = [&](int a) {
    while (uf[size_t(a)] != a) {
      uf[size_t(a)] = uf[size_t(uf[size_t(a)])], a = uf[size_t(a)];
    }
    return a;
  };
  for (size_t t = 0; t < F.size(); t++) {
    if (upward[t]) {
      uf[size_t(ufFind(F[t][1]))] = ufFind(F[t][0]);
      uf[size_t(ufFind(F[t][2]))] = ufFind(F[t][0]);
    }
  }
  std::vector<int> plateOf(size_t(nv), -1); // (plate corners)
  std::unordered_map<int, int> plateIdx;
  std::vector<std::vector<size_t>> plateFaces;
  for (size_t t = 0; t < F.size(); t++) {
    if (!upward[t]) {
      continue;
    }
    const auto [it, fresh] = plateIdx.emplace(ufFind(F[t][0]), int(plateFaces.size()));
    if (fresh) {
      plateFaces.emplace_back();
    }
    plateFaces[size_t(it->second)].push_back(t);
    for (int i = 0; i < 3; i++) {
      plateOf[size_t(F[t][size_t(i)])] = it->second;
    }
  }
  const size_t np = plateFaces.size();
  if (np == 0) {
    RLOG("%s: floor bend %s: no plates", sRoom->map, row.bone);
    return true;
  }
  // edges: the faces', and corners of separate pieces within 1 unit
  std::vector<std::pair<int, int>> E;
  for (const auto& f : F) {
    for (int i = 0; i < 3; i++) {
      const int a = f[size_t(i)], b = f[size_t((i + 1) % 3)];
      E.emplace_back(std::min(a, b), std::max(a, b));
    }
  }
  {
    std::unordered_map<uint64_t, std::vector<int>> grid;
    auto gk = [&](int i, int dx, int dy, int dz) {
      return key3((long long)std::floor(Wp(i)[0]) + dx, (long long)std::floor(Wp(i)[1]) + dy,
                  (long long)std::floor(Wp(i)[2]) + dz);
    };
    for (int i = 0; i < nv; i++) {
      grid[gk(i, 0, 0, 0)].push_back(i);
    }
    for (int i = 0; i < nv; i++) {
      for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
          for (int dz = -1; dz <= 1; dz++) {
            const auto it = grid.find(gk(i, dx, dy, dz));
            if (it == grid.end()) {
              continue;
            }
            for (int j : it->second) {
              const float ex = Wp(j)[0] - Wp(i)[0], ey = Wp(j)[1] - Wp(i)[1], ez = Wp(j)[2] - Wp(i)[2];
              if (i < j && ex * ex + ey * ey + ez * ez <= 1.0f) {
                E.emplace_back(i, j);
              }
            }
          }
        }
      }
    }
  }
  std::sort(E.begin(), E.end());
  E.erase(std::unique(E.begin(), E.end()), E.end());
  // each corner's plate: its own, else the nearest along the edges
  std::vector<std::vector<std::pair<int, float>>> adj(static_cast<size_t>(nv));
  for (const auto& [a, b] : E) {
    const float ex = Wp(a)[0] - Wp(b)[0], ey = Wp(a)[1] - Wp(b)[1], ez = Wp(a)[2] - Wp(b)[2];
    const float l = std::sqrt(ex * ex + ey * ey + ez * ez);
    adj[size_t(a)].emplace_back(b, l);
    adj[size_t(b)].emplace_back(a, l);
  }
  std::vector<int> src = plateOf;
  {
    std::vector<float> dist(size_t(nv), 1e30f);
    using Q = std::pair<float, int>;
    std::vector<Q> heap;
    for (int i = 0; i < nv; i++) {
      if (plateOf[size_t(i)] >= 0) {
        dist[size_t(i)] = 0.0f;
        heap.emplace_back(0.0f, i);
      }
    }
    std::make_heap(heap.begin(), heap.end(), std::greater<Q>());
    while (!heap.empty()) {
      std::pop_heap(heap.begin(), heap.end(), std::greater<Q>());
      const Q top = heap.back();
      heap.pop_back();
      if (top.first > dist[size_t(top.second)]) {
        continue;
      }
      for (const auto& [w, l] : adj[size_t(top.second)]) {
        if (plateOf[size_t(w)] < 0 && top.first + l < dist[size_t(w)]) {
          dist[size_t(w)] = top.first + l, src[size_t(w)] = src[size_t(top.second)];
          heap.emplace_back(top.first + l, w);
          std::push_heap(heap.begin(), heap.end(), std::greater<Q>());
        }
      }
    }
  }
  // each plate's cells: its deck against the GameCube floor
  static const bool bendLog = envOn("TTYD_REMAKE_BENDLOG");
  std::vector<std::array<float, 9>> plateLog;
  std::vector<PlateMove> own(np);
  std::vector<size_t> cells(np);
  std::vector<std::array<float, 5>> plateBox(np); // (x0, x1, z0, z1, mean deck height: the stretch's knots, below)
  bool answered = false;
  for (size_t p = 0; p < np; p++) {
    std::map<std::pair<int, int>, std::vector<float>> tops;
    for (size_t t : plateFaces[p]) {
      const float *A = Wp(F[t][0]), *B = Wp(F[t][1]), *C = Wp(F[t][2]);
      const float edge = std::max({std::hypot(A[0] - B[0], A[2] - B[2]), std::hypot(B[0] - C[0], B[2] - C[2]),
                                   std::hypot(C[0] - A[0], C[2] - A[2])});
      const int steps = std::max(1, std::min(400, int(std::ceil(edge / (kPlateCell * 0.5f)))));
      for (int i = 0; i <= steps; i++) {
        for (int j = 0; i + j <= steps; j++) {
          const float u = float(i) / float(steps), w = float(j) / float(steps), o = 1.0f - u - w;
          tops[cellOf(o * A[0] + u * B[0] + w * C[0], o * A[2] + u * B[2] + w * C[2])].push_back(
              o * A[1] + u * B[1] + w * C[1]);
        }
      }
    }
    std::map<std::pair<int, int>, float> d;
    {
      auto& pb = plateBox[p];
      pb = {1e30f, -1e30f, 1e30f, -1e30f, 0.0f};
      for (const auto& [at, ys] : tops) {
        pb[0] = std::fmin(pb[0], float(at.first) * kPlateCell), pb[1] = std::fmax(pb[1], float(at.first + 1) * kPlateCell);
        pb[2] = std::fmin(pb[2], float(at.second) * kPlateCell);
        pb[3] = std::fmax(pb[3], float(at.second + 1) * kPlateCell);
        pb[4] += *std::max_element(ys.begin(), ys.end()) / float(tops.size());
      }
    }
    for (const auto& [at, ys] : tops) {
      const float x = (float(at.first) + 0.5f) * kPlateCell, z = (float(at.second) + 0.5f) * kPlateCell;
      const float hiY = *std::max_element(ys.begin(), ys.end());
      float h = 0.0f;
      if (searchUnder2(&h, x, hiY + kReach, z) == nullptr) {
        continue;
      }
      answered = true;
      float deck = ys.front();
      for (float y : ys) {
        deck = std::fabs(y - h) < std::fabs(deck - h) ? y : deck;
      }
      if (std::fabs(h - deck) <= kReach) {
        d[at] = h - deck;
      }
    }
    cells[p] = d.size();
    own[p] = plateFit(d, capUp);
    own[p].a *= row.blend, own[p].bx *= row.blend, own[p].cz *= row.blend;
    if (bendLog) {
      // ($TTYD_REMAKE_BENDLOG: each plate's centre, deck, cells over a GameCube floor and its d spread)
      float cx = 0.0f, cy = 0.0f, cz = 0.0f, dmin = 0.0f, dmax = 0.0f;
      size_t ny = 0;
      for (const auto& [at, ys] : tops) {
        cx += (float(at.first) + 0.5f) * kPlateCell, cz += (float(at.second) + 0.5f) * kPlateCell;
        cy += *std::max_element(ys.begin(), ys.end());
        ny++;
      }
      std::vector<float> ds;
      for (const auto& [at, v] : d) {
        ds.push_back(v);
      }
      std::sort(ds.begin(), ds.end());
      if (!ds.empty()) {
        dmin = ds.front(), dmax = ds.back();
      }
      plateLog.push_back({ny ? cx / float(ny) : 0.0f, ny ? cy / float(ny) : 0.0f, ny ? cz / float(ny) : 0.0f,
                          float(ny), float(ds.size()), ds.empty() ? 0.0f : ds[ds.size() / 2], dmin, dmax,
                          float(own[p].kind)});
    }
  }
  if (!answered) {
    return false; // (the GameCube's collision not in yet)
  }
  if (row.boxes != nullptr && row.nBoxes > 0) {
    // (by height: the run moves as one piece, the stone under a tread with it, so no plate hides under another)
    return stairStretch(row, own, plateBox, bentShapes, bentVerts);
  }
  // a plate moved down past another bone's floor stays as drawn (it would only hide under it)
  int sunk = 0;
  std::map<std::pair<int, int>, std::vector<float>> other; // (other bones' opaque upward faces: corner/middle heights)
  bool otherBuilt = false;
  for (size_t p = 0; p < np; p++) {
    if (own[p].kind == 0 || own[p].a > -0.5f) {
      continue;
    }
    if (!otherBuilt) {
      otherBuilt = true;
      for (const Shape& s : m.shapes) {
        if (s.skin >= 2 || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() ||
            (s.mat >= 0 && size_t(s.mat) < m.mats.size() &&
             (m.mats[size_t(s.mat)].blend != kOpaque || m.mats[size_t(s.mat)].sky))) {
          continue;
        }
        bool under = false;
        for (int u = s.bone; u >= 0 && !under; u = m.bones[size_t(u)].parent) {
          under = u == rb;
        }
        if (under) {
          continue;
        }
        const auto& w = sRoomWorld[size_t(s.bone)];
        const size_t n3 = s.pos.size() / 3;
        for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
          float g[3][3], n[3];
          bool ok = true;
          for (int i = 0; i < 3 && ok; i++) {
            ok = s.idx[t + size_t(i)] < n3;
            if (ok) {
              world(w, &s.pos[size_t(s.idx[t + size_t(i)]) * 3], g[i]);
            }
          }
          const float len = ok ? normal(g[0], g[1], g[2], n) : 0.0f;
          if (len < 1e-6f || std::fabs(n[1] / len) <= 0.7f) {
            continue;
          }
          for (int i = 0; i < 3; i++) {
            other[cellOf(g[i][0], g[i][2])].push_back(g[i][1]);
          }
          other[cellOf((g[0][0] + g[1][0] + g[2][0]) / 3, (g[0][2] + g[1][2] + g[2][2]) / 3)].push_back(
              (g[0][1] + g[1][1] + g[2][1]) / 3);
        }
      }
    }
    int hid = 0, tot = 0;
    for (size_t t : plateFaces[p]) {
      float q[4][3];
      for (int i = 0; i < 3; i++) {
        std::memcpy(q[i], Wp(F[t][size_t(i)]), sizeof q[i]);
      }
      for (int a = 0; a < 3; a++) {
        q[3][a] = (q[0][a] + q[1][a] + q[2][a]) / 3;
      }
      for (const auto& pt : q) {
        tot++;
        const auto it = other.find(cellOf(pt[0], pt[2]));
        const float to = pt[1] + own[p].a;
        hid += it != other.end() && std::any_of(it->second.begin(), it->second.end(), [&](float y) {
                 return y < pt[1] - 0.05f && y > to + 0.05f;
               });
      }
    }
    if (hid * 4 > tot) {
      own[p] = PlateMove{};
      sunk++;
    }
  }
  // follows: where two plates' moves turn a face over, open a seam at one height or leave a step under half or over
  // twice its height, the plate with fewer cells takes the other's move
  std::vector<int> lead(np);
  for (size_t p = 0; p < np; p++) {
    lead[p] = int(p);
  }
  auto leader = [&](int p) {
    while (lead[size_t(p)] != p) {
      lead[size_t(p)] = lead[size_t(lead[size_t(p)])], p = lead[size_t(p)];
    }
    return p;
  };
  std::vector<std::array<float, 3>> n1(F.size());
  for (size_t t = 0; t < F.size(); t++) {
    normal(Wp(F[t][0]), Wp(F[t][1]), Wp(F[t][2]), n1[t].data());
  }
  std::vector<std::pair<int, int>> level, step; // (edges between two plates' corners: at one height; across a step)
  for (const auto& [a, b] : E) {
    if (src[size_t(a)] >= 0 && src[size_t(b)] >= 0 && src[size_t(a)] != src[size_t(b)]) {
      (std::fabs(Wp(a)[1] - Wp(b)[1]) < 1.0f ? level : step).emplace_back(a, b);
    }
  }
  std::vector<float> lift(size_t(nv), 0.0f);
  int follows = 0;
  for (int pass = 0; pass < 200; pass++) {
    for (int i = 0; i < nv; i++) {
      lift[size_t(i)] = src[size_t(i)] < 0 ? 0.0f : own[size_t(leader(src[size_t(i)]))].at(Wp(i)[0], Wp(i)[2]);
    }
    std::vector<std::vector<int>> clash;
    for (size_t t = 0; t < F.size(); t++) {
      const auto& f = F[t];
      if (lift[size_t(f[0])] == 0.0f && lift[size_t(f[1])] == 0.0f && lift[size_t(f[2])] == 0.0f) {
        continue;
      }
      float q[3][3], n[3];
      for (int i = 0; i < 3; i++) {
        std::memcpy(q[i], Wp(f[size_t(i)]), sizeof q[i]);
        q[i][1] += lift[size_t(f[size_t(i)])];
      }
      normal(q[0], q[1], q[2], n);
      if (n[0] * n1[t][0] + n[1] * n1[t][1] + n[2] * n1[t][2] < 0.0f) {
        clash.push_back({src[size_t(f[0])], src[size_t(f[1])], src[size_t(f[2])]});
      }
    }
    for (const auto& [a, b] : level) {
      if (std::fabs(lift[size_t(a)] - lift[size_t(b)]) > 1.0f) {
        clash.push_back({src[size_t(a)], src[size_t(b)]});
      }
    }
    for (const auto& [a, b] : step) {
      const float h0 = Wp(a)[1] - Wp(b)[1], r = (h0 + lift[size_t(a)] - lift[size_t(b)]) / h0;
      if (r < 0.5f || r > 2.0f) {
        clash.push_back({src[size_t(a)], src[size_t(b)]});
      }
    }
    if (bendLog && pass < 3) {
      // ($TTYD_REMAKE_BENDLOG: which plates clash, the first passes; distinct groups only)
      std::set<std::vector<int>> seen;
      for (const auto& cl : clash) {
        std::vector<int> g;
        for (int p : cl) {
          if (p >= 0 && std::find(g.begin(), g.end(), leader(p)) == g.end()) {
            g.push_back(leader(p));
          }
        }
        std::sort(g.begin(), g.end());
        if (g.size() > 1 && seen.insert(g).second && seen.size() <= 30) {
          RLOG("%s: bend %s pass %d clash: plates %d %d%s", sRoom->map, row.bone, pass, g[0], g[1],
               g.size() > 2 ? " (+)" : "");
        }
      }
    }
    int merged = 0;
    for (const auto& cl : clash) {
      int win = -1;
      for (int p : cl) {
        if (p >= 0) {
          const int l = leader(p);
          const bool more = win < 0 || cells[size_t(l)] > cells[size_t(win)] ||
                            (cells[size_t(l)] == cells[size_t(win)] && l < win);
          win = more ? l : win;
        }
      }
      for (int p : cl) {
        if (p >= 0 && leader(p) != win) {
          lead[size_t(leader(p))] = win;
          merged++;
        }
      }
    }
    follows += merged;
    if (merged == 0) {
      break;
    }
  }
  // move the corners (GameCube up, through each shape's bone's inverse)
  int kinds[3] = {}, moved = 0;
  float most = 0.0f;
  for (size_t p = 0; p < np; p++) {
    kinds[own[size_t(leader(int(p)))].kind]++;
  }
  for (size_t si = 0; si < shapes.size(); si++) {
    Shape* s = shapes[si];
    const auto& w = sRoomWorld[size_t(s->bone)];
    const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                a22 = w[10];
    const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
    if (std::fabs(det) < 1e-12f) {
      continue;
    }
    const float upv[3] = {(a02 * a21 - a01 * a22) / det, (a00 * a22 - a02 * a20) / det, (a01 * a20 - a00 * a21) / det};
    BentShape saved{s, s->pos, {s->lo[0], s->lo[1], s->lo[2]}, {s->hi[0], s->hi[1], s->hi[2]}, {}};
    int nvs = 0;
    for (size_t v = 0; v < vid[si].size(); v++) {
      const float d = lift[size_t(vid[si][v])];
      if (d == 0.0f) {
        continue;
      }
      for (int i = 0; i < 3; i++) {
        s->pos[v * 3 + size_t(i)] += upv[i] * d / k;
      }
      most = std::max(most, std::fabs(d));
      nvs++;
    }
    if (nvs == 0) {
      continue;
    }
    for (int i = 0; i < 3; i++) {
      s->lo[i] = s->hi[i] = s->pos[size_t(i)];
    }
    for (size_t v = 0; v + 2 < s->pos.size(); v += 3) {
      for (int i = 0; i < 3; i++) {
        s->lo[i] = std::fmin(s->lo[i], s->pos[v + size_t(i)]);
        s->hi[i] = std::fmax(s->hi[i], s->pos[v + size_t(i)]);
      }
    }
    sBent.push_back(std::move(saved));
    bentShapes++;
    bentVerts += nvs;
    moved += nvs;
  }
  for (size_t p = 0; p < plateLog.size() && p < np; p++) {
    const auto& L = plateLog[p];
    const int l = leader(int(p));
    RLOG("%s: bend %s plate %zu at %.0f %.1f %.0f: %d cells, %d over a GC floor, d median %.1f (%.1f..%.1f), own %s, "
         "leader %d %s, moves %.1f",
         sRoom->map, row.bone, p, L[0], L[1], L[2], int(L[3]), int(L[4]), L[5], L[6], L[7],
         L[8] == 1.0f ? "rigid" : L[8] == 2.0f ? "plane" : "as drawn", l,
         own[size_t(l)].kind == 1 ? "rigid" : own[size_t(l)].kind == 2 ? "plane" : "as drawn",
         own[size_t(l)].at(L[0], L[2]));
  }
  RLOG("%s: floor bend %s by plates: %zu plates (%d whole, %d by a plane, %d as drawn; %d followed a neighbour, %d "
       "kept from sinking), %d corners moved, up to %.1f",
       sRoom->map, row.bone, np, kinds[1], kinds[2], kinds[0], follows, sunk, moved, most);
  return true;
}

void floorBendTick() {
  if (sFloorBendRows.empty() || !sRoomModel || sRoom == nullptr) {
    return;
  }
  if (++sFloorBendTries > 600) { // (10 s and the GameCube's collision never answered: left as drawn)
    RLOG("%s: floor bend gave up (no GameCube floor)", sRoom->map);
    sFloorBendRows.clear();
    return;
  }
  Model& m = *sRoomModel;
  const float k = sRoom->scale != 0.0f ? sRoom->scale : 1.0f;
  const float ry = sRoom->rotY * 3.14159265f / 180.0f, c = std::cos(ry), sn = std::sin(ry);
  constexpr float kReach = 25.0f;
  float cell = 4.0f; // (per row: 4 units, coarser on a big bone so its box holds 10000 cells at most)
  auto world = [&](const std::array<float, 12>& w, const float* p, float out[3]) {
    const float mx = w[0] * p[0] + w[1] * p[1] + w[2] * p[2] + w[3];
    const float my = w[4] * p[0] + w[5] * p[1] + w[6] * p[2] + w[7];
    const float mz = w[8] * p[0] + w[9] * p[1] + w[10] * p[2] + w[11];
    out[0] = sRoom->tx + k * (c * mx + sn * mz);
    out[1] = sRoom->ty + k * my;
    out[2] = sRoom->tz + k * (-sn * mx + c * mz);
  };
  auto cellOf = [&](float x, float z) {
    return std::make_pair(int(std::floor(x / cell)), int(std::floor(z / cell)));
  };
  int bentShapes = 0, bentVerts = 0;
  std::vector<const FloorBend*> platesDone;
  for (const auto& [row, rb] : sFloorBendRows) {
    // the bone's shapes (its subtree), not bent already this room (kVertBend's)
    std::vector<Shape*> shapes;
    for (Shape& s : m.shapes) {
      if (s.skin >= 2 || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size()) {
        continue;
      }
      bool under = false;
      for (int up = s.bone; up >= 0 && !under; up = m.bones[size_t(up)].parent) {
        under = up == rb;
      }
      const bool bent = std::any_of(sBent.begin(), sBent.end(), [&](const BentShape& b) { return b.s == &s; });
      if (under && !bent) {
        shapes.push_back(&s);
      }
    }
    if (row->perPlate) {
      if (floorBendPlates(*row, rb, shapes, bentShapes, bentVerts)) {
        platesDone.push_back(row); // (judged once, moved or not)
      }
      continue;
    }
    {
      float lo[2] = {1e30f, 1e30f}, hi[2] = {-1e30f, -1e30f};
      for (Shape* s : shapes) {
        const auto& w = sRoomWorld[size_t(s->bone)];
        for (size_t v = 0; v + 2 < s->pos.size(); v += 3) {
          float g[3];
          world(w, &s->pos[v], g);
          lo[0] = std::fmin(lo[0], g[0]), hi[0] = std::fmax(hi[0], g[0]);
          lo[1] = std::fmin(lo[1], g[2]), hi[1] = std::fmax(hi[1], g[2]);
        }
      }
      const float area = hi[0] > lo[0] ? (hi[0] - lo[0]) * (hi[1] - lo[1]) : 0.0f;
      cell = std::max(4.0f, std::sqrt(area / 10000.0f));
    }
    // the upward faces' corner heights per cell
    std::map<std::pair<int, int>, std::vector<float>> tops;
    for (Shape* s : shapes) {
      const auto& w = sRoomWorld[size_t(s->bone)];
      const size_t nv = s->pos.size() / 3;
      for (size_t t = 0; t + 2 < s->idx.size(); t += 3) {
        float p[3][3];
        bool ok = true;
        for (int i = 0; i < 3; i++) {
          const uint32_t v = s->idx[t + size_t(i)];
          ok = ok && v < nv;
          if (ok) {
            world(w, &s->pos[size_t(v) * 3], p[i]);
          }
        }
        if (!ok) {
          continue;
        }
        const float e0[3] = {p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2]};
        const float e1[3] = {p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2]};
        const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
        const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
        if (len < 1e-6f || std::fabs(n[1] / len) < 0.7f) { // (either winding: the faces' facing is the material's)
          continue;
        }
        for (int i = 0; i < 3; i++) {
          tops[cellOf(p[i][0], p[i][2])].push_back(p[i][1]);
        }
        const float mid[3] = {(p[0][0] + p[1][0] + p[2][0]) / 3, (p[0][1] + p[1][1] + p[2][1]) / 3,
                              (p[0][2] + p[1][2] + p[2][2]) / 3};
        tops[cellOf(mid[0], mid[2])].push_back(mid[1]);
      }
    }
    // each cell's lift: its deck to the GameCube floor under it
    std::map<std::pair<int, int>, float> lift;
    for (const auto& [at, ys] : tops) {
      const float x = (float(at.first) + 0.5f) * cell, z = (float(at.second) + 0.5f) * cell;
      const float hiY = *std::max_element(ys.begin(), ys.end());
      float h = 0.0f;
      if (searchUnder2(&h, x, hiY + kReach, z) == nullptr) {
        continue;
      }
      float deck = ys.front();
      for (float y : ys) {
        deck = std::fabs(y - h) < std::fabs(deck - h) ? y : deck;
      }
      if (std::fabs(h - deck) <= kReach) {
        lift[at] = row->blend * (h - deck);
      }
    }
    std::map<std::pair<int, int>, float> smooth;
    for (const auto& [at, d] : lift) {
      float sum = 0.0f;
      int n = 0;
      for (int di = -1; di <= 1; di++) {
        for (int dj = -1; dj <= 1; dj++) {
          if (const auto it = lift.find({at.first + di, at.second + dj}); it != lift.end()) {
            sum += it->second, n++;
          }
        }
      }
      smooth[at] = sum / float(n);
    }
    if (smooth.empty()) {
      continue; // (no GameCube floor near its deck: the collision not in yet, or none there)
    }
    float most = 0.0f;
    for (Shape* s : shapes) {
      const auto& w = sRoomWorld[size_t(s->bone)];
      const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                  a22 = w[10];
      const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
      if (std::fabs(det) < 1e-12f) {
        continue;
      }
      const float up[3] = {(a02 * a21 - a01 * a22) / det, (a00 * a22 - a02 * a20) / det, (a01 * a20 - a00 * a21) / det};
      BentShape saved{s, s->pos, {s->lo[0], s->lo[1], s->lo[2]}, {s->hi[0], s->hi[1], s->hi[2]}, {}};
      int nv = 0;
      for (size_t v = 0; v + 2 < s->pos.size(); v += 3) {
        float g[3];
        world(w, &saved.pos[v], g);
        const auto at = cellOf(g[0], g[2]);
        float d = 0.0f;
        bool found = false;
        for (int r = 0; r <= 3 && !found; r++) { // (its cell, else the nearest ring with a lift)
          float sum = 0.0f;
          int n = 0;
          for (int di = -r; di <= r; di++) {
            for (int dj = -r; dj <= r; dj++) {
              if (std::max(std::abs(di), std::abs(dj)) != r) {
                continue;
              }
              if (const auto it = smooth.find({at.first + di, at.second + dj}); it != smooth.end()) {
                sum += it->second, n++;
              }
            }
          }
          if (n > 0) {
            d = sum / float(n), found = true;
          }
        }
        if (!found || d == 0.0f) {
          continue;
        }
        for (int i = 0; i < 3; i++) {
          s->pos[v + size_t(i)] += up[i] * d / k;
        }
        most = std::max(most, std::fabs(d));
        nv++;
      }
      if (nv == 0) {
        continue;
      }
      for (int i = 0; i < 3; i++) {
        s->lo[i] = s->hi[i] = s->pos[size_t(i)];
      }
      for (size_t v = 0; v + 2 < s->pos.size(); v += 3) {
        for (int i = 0; i < 3; i++) {
          s->lo[i] = std::fmin(s->lo[i], s->pos[v + size_t(i)]);
          s->hi[i] = std::fmax(s->hi[i], s->pos[v + size_t(i)]);
        }
      }
      sBent.push_back(std::move(saved));
      bentShapes++;
      bentVerts += nv;
    }
    RLOG("%s: floor bend %s: %zu cells onto the GameCube floor, up to %.1f", sRoom->map, row->bone, smooth.size(),
         most);
  }
  sFloorBendRows.erase(std::remove_if(sFloorBendRows.begin(), sFloorBendRows.end(),
                                      [&](const auto& r) {
                                        return std::find(platesDone.begin(), platesDone.end(), r.first) !=
                                               platesDone.end();
                                      }),
                       sFloorBendRows.end());
  if (bentShapes == 0) {
    return; // (the GameCube's collision not in yet: again next frame, until the 600th)
  }
  RLOG("%s: %d shapes bent (%d vertices) onto the GameCube's floor", sRoom->map, bentShapes, bentVerts);
  sFloorBendRows.clear();
}
