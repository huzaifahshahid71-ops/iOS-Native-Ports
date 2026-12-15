/* Remake maps: the AUTOMATIC floor fit. Every room, no rows. ON with the remake look ($TTYD_REMAKE_AUTOFIT=0: off) as
 * FEET ONLY: the drawn room never changes; every character is drawn on the drawn deck under its feet when that deck is
 * within kFeetClamp of the GameCube floor it stands on (stairs, carpets, steps, ramps), and on placed objects' tops
 * (remake_objfeet.inc). The floor census (tools/port/floor_census.py): worst 15
 * rooms 5 better (aji_19 69% -> 3% of the area off, las_06 96% -> 51%), 35 clean rooms unchanged.
 * $TTYD_REMAKE_AUTOFIT_BEND=1 (prototype, NOT for players: it tore walls and fences, census stills r2) bends instead:
 * the drawn room's walkable faces are sampled on a 4-unit grid (one deck per storey a cell holds), each deck
 * against the GameCube's floor under it (searchUnder2 from 25 over the deck), and the room's vertices move by a smooth
 * displacement field made of those differences, so a floor lands on the GameCube's and the walls, rails, risers and
 * undersides standing on it or hanging under it move with it (a vertex between two decks takes the share of each by its
 * height). Run after the hand rows (kBoneMove, kFloorFit, kFloorBend), so it fits what they leave.
 * STAIRS: where the GameCube's floor slopes and the drawn deck is flat (remake treads on a GameCube ramp) or the other
 * way round, the deck is left as drawn (a ramp's bend would flatten the treads) and is noted in the FEET table:
 * characters there are drawn at the visible tread within kFeetClamp (portRemake3dFeetOffset, portRemake3dCharDraw).
 * The feet go onto the drawn treads by the remake's own foot rule (footRule, below): the remake's collision under its
 * stairs is treads in every room (rooms spec 10.2), so the remake stands its characters on them, never over a ramp.
 * Drawn only: no collision, script, position or timing changes. The production form computes the same field at
 * Prepare time from the disc's hit tree (tools/port/floor_census.py reads it) and stores it as a per-room table.
 * The STAIRS FIT (fitTreads, below) then moves the drawn treads themselves onto the GameCube ramp. */
#include "remake_3d_api/feet_probe.h" // (the stairs report measures the drawn treads with the feet probe)
// (remake_3d_api/feet_probe.inc: the room's triangles as the feet probe reads them)
extern "C" size_t portRemake3dFeetRoomFaces(void (*cb)(const float* a, const float* b, const float* c, void* u),
                                            void* u);
namespace autofit {

constexpr float kCell = 4.0f, kReach = 25.0f, kMin = 0.75f, kFeetClamp = 16.0f;

struct Deck {
  float y = 0.0f;    // drawn height (GameCube units)
  float ny = 1.0f;   // its face's normal y
  float d = 0.0f;    // GameCube floor - drawn (0: none, or left as drawn)
  float h = 0.0f;    // the GameCube floor (stairs: for the feet table)
  bool gc = false;   // a GameCube floor within kReach
  bool stair = false;
  int csb = 0;       // stairs: the remake's collision under its staircase, 1 a ramp, 2 treads (0 not known)
  int grp = -1;      // stairs: its staircase (stairGroups)
  int tread = -1;    // stairs: its tread in the stairs fit (fitStairs), -1 none
  float s = 0.0f;    // stairs: how far the stairs fit moved its tread up (+) or down (drawn only)
  bool kept = false; // stairs: its tread can't be fitted (runs into a landing, or no tread): feet to the tread
};
std::unordered_map<int64_t, std::vector<Deck>> sDecks;
// the feet table, cell -> entries: the GameCube floor there (first) and the visible tread at the cell's middle (second)
struct FeetEntry {
  float first, second;
};
std::unordered_map<int64_t, std::vector<FeetEntry>> sFeet;
// the room's walkable drawn faces as drawn after the fit (GameCube world, 9 floats a face), by kFaceCell cell: the feet
// read the surface exactly under them (objfeet::feet), not a cell's middle (a cell's middle on the lower tread put feet
// over the upper one 6-10 into it: jin_04 Step, las_10 Steps, walk wk_on)
constexpr float kFaceCell = 16.0f;
std::vector<float> sFaceTri;
std::unordered_map<int64_t, std::vector<uint32_t>> sFaceCells;
void addFace(const float* a, const float* b, const float* c, void*); // (below)
bool faceAt(float x, float z, float h, float& out);                  // (below)

/* THE FOOT RULE (rooms spec 10.1, 10.2): the remake stands a body on the highest floor its four foot probes find,
 * 0.11 of its units either way across the feet, with no smoothing, and its step pass lifts the body onto a step up
 * to 1.2 high once the rise capsule (radius 0.54 for Mario) ahead of the move reaches the step. So the feet go on
 * the drawn surface under them (centre), raised to a higher one within a step under a probe and, while moving
 * (fx, fz: the way the character moves, 0 0 when not known), under the rise capsule's reach ahead: on the treads as
 * the remake stands them, stepping up at each riser as its characters do. at(x, z, out): the drawn surface there
 * (false: none). In GameCube units by the room's scale (remake units to GameCube map units). */
inline float roomScale() {
  return sRoom != nullptr && sRoom->scale != 0.0f ? sRoom->scale : 1.0f;
}
inline float footProbe() {
  return 0.11f * roomScale();
}
inline float footStep() {
  return std::fmin(kFeetClamp, 1.5f * 1.2f * roomScale()); // (the step and a half: treads the stairs fit moved apart)
}
template <class F>
float footRule(float x, float z, float centre, float fx, float fz, F&& at) {
  const float p = footProbe(), reach = 0.54f * roomScale(), step = footStep();
  const float pts[5][2] = {{p, 0.0f}, {-p, 0.0f}, {0.0f, p}, {0.0f, -p}, {fx * reach, fz * reach}};
  const int n = fx != 0.0f || fz != 0.0f ? 5 : 4;
  float best = centre;
  for (int i = 0; i < n; i++) {
    float v = 0.0f;
    if (at(x + pts[i][0], z + pts[i][1], v) && v > best && v - centre <= step) {
      best = v;
    }
  }
  return best;
}

/* THE EDGE RING: the GameCube's step edges and the remake's don't lie in the same place (gor_01's bar crates 2-5
 * apart, the plaza gallows' steps set back 8-10 from the GameCube's), so over the gap the surface under the feet is
 * a whole step off the GameCube floor they stand on (a crate's top 24 under, the ground 12 under). Where nothing
 * drawn under the feet is within half a step (0.6 remake units) of the GameCube floor, the surface nearest that floor
 * within twice the rise capsule's reach around them (eight ways, at 1x and 2x) stands for it: the step the GameCube
 * says they are on, drawn a little beside them. Then the foot rule (footRule) from it; from the ring, as it is (a
 * probe back over the far surface would undo it). out: the height the feet are drawn at; false: nothing drawn. */
inline float footHalf() {
  return 0.6f * roomScale();
}
template <class F>
bool footSurface(float x, float z, float h, float fx, float fz, F&& at, float& out) {
  const float half = footHalf(), reach = 0.54f * roomScale();
  float c = 0.0f;
  bool have = at(x, z, c);
  if (have && std::fabs(c - h) <= half) {
    out = footRule(x, z, c, fx, fz, at);
    return true;
  }
  bool ring = false;
  for (int r = 1; r <= 2; r++) {
    for (int k = 0; k < 8; k++) {
      const float ang = float(k) * 0.78539816f, px = x + std::cos(ang) * reach * float(r),
                  pz = z + std::sin(ang) * reach * float(r);
      float v = 0.0f;
      if (at(px, pz, v) && std::fabs(v - h) <= half && (!have || std::fabs(v - h) < std::fabs(c - h) - 0.5f)) {
        c = v, have = true, ring = true;
      }
    }
    if (ring) {
      break; // (the nearer ring wins)
    }
  }
  if (!have) {
    return false;
  }
  out = ring ? c : footRule(x, z, c, fx, fz, at);
  return true;
}
bool sArmed = false;
int sTries = 0;
const void* sFeetRoom = nullptr;

inline int64_t key(int cx, int cz) {
  return (int64_t(cx) << 32) ^ int64_t(uint32_t(cz));
}

// the remake's own collision floors of the room (its .csb, placed as the room is drawn), by kCell cell; read once a
// room, for the stair check (csbStairs)
struct CsbFloors {
  bool read = false;
  std::vector<float> tri; // 9 floats a face
  std::unordered_map<int64_t, std::vector<uint32_t>> cells;
};
CsbFloors sCsb;

void csbRead() {
  sCsb = CsbFloors{};
  sCsb.read = true;
  const char* map = nullptr;
  float fit[5] = {};
  unsigned char* d = nullptr;
  size_t size = 0;
  if ((portRemake3dRoomCollision(&map, fit, &d, &size) & 1) == 0 || d == nullptr) {
    std::free(d);
    return;
  }
  float* f = nullptr;
  const int n = portRemakeColFloors(d, size, fit, &f);
  std::free(d);
  if (n > 0 && f != nullptr) {
    sCsb.tri.assign(f, f + size_t(n) * 9);
  }
  std::free(f);
  for (uint32_t i = 0; size_t(i) * 9 < sCsb.tri.size(); i++) {
    const float* t = &sCsb.tri[size_t(i) * 9];
    const int x0 = int(std::floor(std::fmin(t[0], std::fmin(t[3], t[6])) / kCell));
    const int x1 = int(std::floor(std::fmax(t[0], std::fmax(t[3], t[6])) / kCell));
    const int z0 = int(std::floor(std::fmin(t[2], std::fmin(t[5], t[8])) / kCell));
    const int z1 = int(std::floor(std::fmax(t[2], std::fmax(t[5], t[8])) / kCell));
    if ((x1 - x0 + 1) * (z1 - z0 + 1) > 4096) {
      continue; // (a ground face over a whole room: the stairs never lie on one)
    }
    for (int cx = x0; cx <= x1; cx++) {
      for (int cz = z0; cz <= z1; cz++) {
        sCsb.cells[key(cx, cz)].push_back(i);
      }
    }
  }
}

// the remake's collision floor at (x, z): the highest face not over y (GameCube units), within kReach under it
bool csbFloor(float x, float y, float z, float& h) {
  const auto it = sCsb.cells.find(key(int(std::floor(x / kCell)), int(std::floor(z / kCell))));
  if (it == sCsb.cells.end()) {
    return false;
  }
  bool hit = false;
  for (const uint32_t i : it->second) {
    const float* t = &sCsb.tri[size_t(i) * 9];
    const float dd = (t[5] - t[8]) * (t[0] - t[6]) + (t[6] - t[3]) * (t[2] - t[8]);
    if (std::fabs(dd) < 1e-6f) {
      continue;
    }
    const float l1 = ((t[5] - t[8]) * (x - t[6]) + (t[6] - t[3]) * (z - t[8])) / dd;
    const float l2 = ((t[8] - t[2]) * (x - t[6]) + (t[0] - t[6]) * (z - t[8])) / dd;
    const float l3 = 1.0f - l1 - l2;
    if (l1 < -0.01f || l2 < -0.01f || l3 < -0.01f) {
      continue;
    }
    const float fy = l1 * t[1] + l2 * t[4] + l3 * t[7];
    if (fy <= y && y - fy <= kReach && (!hit || fy > h)) {
      h = fy, hit = true;
    }
  }
  return hit;
}

using StairGroup = std::vector<std::pair<int64_t, Deck*>>; // a staircase's decks (cell, deck)

inline void cellXZ(int64_t kk, float& x, float& z) {
  x = (float(int(kk >> 32)) + 0.5f) * kCell;
  z = (float(int(int32_t(uint32_t(kk & 0xFFFFFFFF)))) + 0.5f) * kCell;
}

// a stair deck a character on the GameCube ramp under it can be drawn on: within kFeetClamp of the ramp (searchUnder2
// looks from 37 over its start, so a GameCube floor up to kReach + 37 over the drawn deck is found too: a storey or a
// roof over it, not its ramp)
inline bool stairNear(const Deck& e) {
  return e.stair && std::fabs(e.h - e.y) <= kFeetClamp;
}

// the staircases: stair decks near their ramp joined cell to cell, at most 12 apart in height (each deck's grp set)
std::vector<StairGroup> stairGroups(std::unordered_map<int64_t, std::vector<Deck>>& decks) {
  std::vector<StairGroup> out;
  for (auto& [kk, v] : decks) {
    for (Deck& start : v) {
      if (!stairNear(start) || start.grp >= 0) {
        continue;
      }
      const int id = int(out.size());
      out.emplace_back();
      StairGroup& group = out.back();
      group.emplace_back(kk, &start);
      start.grp = id;
      for (size_t g = 0; g < group.size(); g++) {
        const int64_t gk = group[g].first;
        const Deck& e = *group[g].second;
        const int cx = int(gk >> 32), cz = int(int32_t(uint32_t(gk & 0xFFFFFFFF)));
        for (int a = -1; a <= 1; a++) {
          for (int b = -1; b <= 1; b++) {
            const auto it = decks.find(key(cx + a, cz + b));
            if (it == decks.end()) {
              continue;
            }
            for (Deck& o : it->second) {
              if (stairNear(o) && std::fabs(o.y - e.y) <= 12.0f && o.grp < 0) {
                o.grp = id;
                group.emplace_back(it->first, &o);
              }
            }
          }
        }
      }
    }
  }
  return out;
}

// the stairs against the remake's own collision: each staircase votes, deck by deck where the drawn tread and the
// GameCube ramp differ, whether the remake's floor there follows the ramp (1) or the tread (2); the most votes win (a
// tie or none: 0, not known; the remake's stairs are treads in every room, so 0 is fitted as
// treads by fitStairs)
void csbStairs(std::vector<StairGroup>& groups) {
  if (!sCsb.read) {
    csbRead();
  }
  if (sCsb.tri.empty() || envOff("TTYD_REMAKE_AUTOFIT_CSB")) {
    return;
  }
  int ramps = 0, treads = 0;
  for (StairGroup& group : groups) {
    int vRamp = 0, vTread = 0;
    for (auto& [gk, ep] : group) {
      const Deck& e = *ep;
      float x, z, hc = 0.0f;
      cellXZ(gk, x, z);
      if (std::fabs(e.h - e.y) >= 1.5f && csbFloor(x, std::fmax(e.h, e.y) + 3.0f, z, hc)) {
        (std::fabs(hc - e.h) < std::fabs(hc - e.y) ? vRamp : vTread)++;
      }
    }
    const int kind = vRamp > vTread ? 1 : vTread > vRamp ? 2 : 0;
    for (auto& [gk, e] : group) {
      e->csb = kind;
    }
    ramps += kind == 1, treads += kind == 2;
  }
  RLOG("%s: autofit: the remake's collision under the stairs: %d staircases a ramp, %d treads", sRoom->map, ramps,
       treads);
}

// ---- The GameCube floor under a point, many at once (12-05): the fit casts searchUnder2 at every deck (gor_04: 134 738
// cells) and four more where it is off, and each cast looked at every triangle of the active list, a second and more
// of the game thread a room behind its cover. The active list's triangles are put in an XZ grid once a slice (they may
// move between frames), and each cast asks only the ones whose box holds its point (portSearchUnderPairs, the same
// filter and test: the same answer). Not with a mod's hook on searchUnder2 or hitCheckVecFilter (theirs is asked).
// $TTYD_REMAKE_AUTOFIT_GRID=0: every cast the whole list's; =check: both, and any answer that differs said
}
extern "C" int portHitActiveTriangles(void (*cb)(void* entry, void* vector, const float* v0, const float* v1,
                                                 const float* v2, void* u),
                                      void* u); // driver/hitdrv.c
extern "C" void* portSearchUnderPairs(float* out, float x, float y, float z, void* const* entries,
                                      void* const* vectors, int n); // mario/mario_hit.c
#define PORT_HOOK(index, name) constexpr int kAutofitSlot_##name = index;
PORT_HOOK_LIST
#undef PORT_HOOK
namespace autofit {
constexpr float kDownCell = 16.0f;
struct DownCell {
  std::vector<void*> entries, vectors;
  std::vector<uint32_t> order; // (each pair's place in the active list: a cell's and the big ones' merged in it)
};
std::unordered_map<int64_t, DownCell> sDown;
DownCell sDownBig; // (triangles past 1024 units either way, or not finite: a ground plane, asked by every cast)
uint32_t sDownN = 0;
bool sDownOn = false;
int sDownChecked = 0, sDownDiffer = 0;
int downMode() { // 0 off, 1 on, 2 check
  static const int v = [] {
    const char* e = envGet("TTYD_REMAKE_AUTOFIT_GRID");
    return e == nullptr ? 1 : std::strcmp(e, "check") == 0 ? 2 : e[0] == '0' ? 0 : 1;
  }();
  return v;
}
void downBuild() {
  sDown.clear();
  sDownOn = false;
  if (downMode() == 0 || portHookSlots[kAutofitSlot_searchUnder2].active ||
      portHookSlots[kAutofitSlot_hitCheckVecFilter].active) {
    return;
  }
  sDownBig = DownCell{};
  sDownN = 0;
  portHitActiveTriangles(
      [](void* e, void* v, const float* a, const float* b, const float* c, void*) {
        const uint32_t n = sDownN++;
        const float x0 = std::fmin(a[0], std::fmin(b[0], c[0])), x1 = std::fmax(a[0], std::fmax(b[0], c[0]));
        const float z0 = std::fmin(a[2], std::fmin(b[2], c[2])), z1 = std::fmax(a[2], std::fmax(b[2], c[2]));
        if (!(x1 - x0 < 1024.0f) || !(z1 - z0 < 1024.0f) || !std::isfinite(x0 + x1 + z0 + z1)) {
          sDownBig.entries.push_back(e);
          sDownBig.vectors.push_back(v);
          sDownBig.order.push_back(n);
          return;
        }
        for (int cx = int(std::floor(x0 / kDownCell)); cx <= int(std::floor(x1 / kDownCell)); cx++) {
          for (int cz = int(std::floor(z0 / kDownCell)); cz <= int(std::floor(z1 / kDownCell)); cz++) {
            DownCell& d = sDown[key(cx, cz)];
            d.entries.push_back(e);
            d.vectors.push_back(v);
            d.order.push_back(n);
          }
        }
      },
      nullptr);
  sDownOn = true;
}
void downFree() {
  std::unordered_map<int64_t, DownCell>().swap(sDown);
  sDownBig = DownCell{};
  sDownOn = false;
}
// searchUnder2(h, x, y, z) != nullptr, from the grid when it is made
bool floorUnder(float* h, float x, float y, float z) {
  if (!sDownOn) {
    return searchUnder2(h, x, y, z) != nullptr;
  }
  bool hit = false;
  const auto it = sDown.find(key(int(std::floor(x / kDownCell)), int(std::floor(z / kDownCell))));
  const DownCell* cell = it != sDown.end() ? &it->second : nullptr;
  if (sDownBig.entries.empty() && cell != nullptr) {
    hit = portSearchUnderPairs(h, x, y, z, cell->entries.data(), cell->vectors.data(), int(cell->entries.size())) !=
          nullptr;
  } else if (cell == nullptr) {
    hit = portSearchUnderPairs(h, x, y, z, sDownBig.entries.data(), sDownBig.vectors.data(),
                               int(sDownBig.entries.size())) != nullptr;
  } else {
    // the cell's and the big ones in the active list's order (the first of equally near ones wins, as there)
    static std::vector<void*> es, vs;
    es.clear();
    vs.clear();
    size_t i = 0, j = 0;
    while (i < cell->order.size() || j < sDownBig.order.size()) {
      const bool takeCell = j >= sDownBig.order.size() || (i < cell->order.size() && cell->order[i] < sDownBig.order[j]);
      const DownCell& from = takeCell ? *cell : sDownBig;
      const size_t k = takeCell ? i++ : j++;
      es.push_back(from.entries[k]);
      vs.push_back(from.vectors[k]);
    }
    hit = portSearchUnderPairs(h, x, y, z, es.data(), vs.data(), int(es.size())) != nullptr;
  }
  if (!hit) {
    *h = -1.0f;
  }
  if (downMode() == 2) {
    float h2 = 0.0f;
    const bool hit2 = searchUnder2(&h2, x, y, z) != nullptr;
    sDownChecked++;
    if (hit2 != hit || (hit && h2 != *h)) {
      if (sDownDiffer++ < 20) {
        RLOG("autofit: grid cast at %.2f %.2f %.2f: %s %.6f, the whole list's %s %.6f", x, y, z, hit ? "hit" : "none",
             *h, hit2 ? "hit" : "none", h2);
      }
    }
  }
  return hit;
}

// the GameCube floor's slope at (x, z) (rise per unit, over 8 units both ways; rays from top), its height there h:
// a GameCube ramp, not the lip of a step or a crate's edge
float gcSlope(float x, float z, float top, float h) {
  float hx0 = h, hx1 = h, hz0 = h, hz1 = h;
  const bool okx = floorUnder(&hx0, x - 4.0f, top, z) && floorUnder(&hx1, x + 4.0f, top, z) &&
                   std::fabs(hx1 - hx0) < 6.0f && std::fabs(hx0 - h) < 4.0f && std::fabs(hx1 - h) < 4.0f;
  const bool okz = floorUnder(&hz0, x, top, z - 4.0f) && floorUnder(&hz1, x, top, z + 4.0f) &&
                   std::fabs(hz1 - hz0) < 6.0f && std::fabs(hz0 - h) < 4.0f && std::fabs(hz1 - h) < 4.0f;
  return std::fmax(okx ? std::fabs(hx1 - hx0) : 0.0f, okz ? std::fabs(hz1 - hz0) : 0.0f) / 8.0f;
}

/* THE STAIRS FIT. The remake's own collision under its
 * stairs is treads (no ramp in any room) and the GameCube's is a ramp, which stays the only collision. So the
 * drawn stairs are fitted to the GameCube ramp, drawn only: each tread (a stair deck's flat cells at one height, with
 * the flat cells where the ramp crosses it) moves up or down so the ramp runs through its middle (by the middle of the
 * ramp's span over it), its risers stretching with it, so a tread is never more than half the ramp's rise over one
 * tread from the GameCube floor and the feet offset stays small. The feet go onto the treads by the remake's foot
 * rule (footRule): on the tread under them, up onto the next one as the remake's step pass would take them, never
 * held on the ramp between two treads (that floated them up to half a riser over every tread's upper half). A tread
 * running into a landing or floor at its own height (no ramp under that) stays as drawn. Every staircase is fitted,
 * whatever csbStairs's vote (10.2 [H data]: the remake's stairs are treads in every room, so a "ramp" vote is a stray
 * face; the vote stays in the log). $TTYD_REMAKE_AUTOFIT_STAIRS=0: off (the treads as drawn, the feet on them). */
constexpr float kStairSink = 1.0f;  // the most a foot may be drawn into a tread (GameCube units)
constexpr float kStairFloat = 6.0f; // the float accepted over a tread: half the remake's 1.2 step (10.1) at ~x10
constexpr float kStairSpan = 2.0f * kFeetClamp; // a "tread" whose ramp spans more is no tread: left as drawn

struct TreadFit {
  int grp = -1;
  float y = 0.0f, s = 0.0f, rmin = 1e9f, rmax = -1e9f;
  int cells = 0;
  bool anchored = false; // runs into a landing or floor at its height: stays as drawn
};

bool stairsOn() {
  static const bool v = !envOff("TTYD_REMAKE_AUTOFIT_STAIRS");
  return v;
}

// the treads of every staircase and each one's move (decks' tread and s set)
std::vector<TreadFit> fitTreads(std::unordered_map<int64_t, std::vector<Deck>>& decks, std::vector<StairGroup>& groups) {
  std::vector<TreadFit> treads;
  for (size_t gi = 0; gi < groups.size(); gi++) {
    // (by index: the BFS below adds the crossing decks to the group)
    for (size_t m = 0; m < groups[gi].size(); m++) {
      Deck* e = groups[gi][m].second;
      if (e->tread >= 0 || e->ny <= 0.985f) {
        continue; // (a drawn ramp: the feet go to it)
      }
      const int id = int(treads.size());
      TreadFit t;
      t.grp = int(gi), t.y = e->y;
      std::vector<std::pair<int64_t, Deck*>> q{{groups[gi][m].first, e}};
      e->tread = id;
      for (size_t i = 0; i < q.size(); i++) {
        const Deck& d = *q[i].second;
        t.rmin = std::fmin(t.rmin, d.h - d.y), t.rmax = std::fmax(t.rmax, d.h - d.y);
        t.cells++;
        const int cx = int(q[i].first >> 32), cz = int(int32_t(uint32_t(q[i].first & 0xFFFFFFFF)));
        static const int kN[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
        for (const auto& nb : kN) {
          const int64_t nk = key(cx + nb[0], cz + nb[1]);
          const auto it = decks.find(nk);
          if (it == decks.end()) {
            continue;
          }
          for (Deck& o : it->second) {
            if (o.tread >= 0 || std::fabs(o.y - t.y) >= kMin) {
              continue;
            }
            if (o.stair) {
              if (o.grp == int(gi) && o.ny > 0.985f) {
                o.tread = id;
                q.emplace_back(nk, &o);
              }
              continue;
            }
            if (!o.gc || o.ny <= 0.985f || std::fabs(o.h - o.y) > kFeetClamp) {
              continue; // (no GameCube floor near it: the tread past the ramp's side, nothing walked there)
            }
            // a flat deck at the tread's height that is no stair: the ramp crossing the tread (the GameCube floor
            // slopes there), else a landing or floor the tread runs into
            float ox, oz;
            cellXZ(nk, ox, oz);
            if (gcSlope(ox, oz, o.y + kReach, o.h) > 0.12f) {
              o.tread = id, o.grp = int(gi);
              q.emplace_back(nk, &o);
              groups[gi].emplace_back(nk, &o);
            } else {
              t.anchored = true;
            }
          }
        }
      }
      if (!t.anchored && t.rmax - t.rmin <= kStairSpan) {
        t.s = std::fmax(-kFeetClamp, std::fmin(kFeetClamp, 0.5f * (t.rmin + t.rmax)));
        t.s = std::fabs(t.s) < 0.25f ? 0.0f : t.s;
      }
      const bool kept = t.anchored || t.rmax - t.rmin > kStairSpan;
      for (auto& [qk, d] : q) {
        d->s = t.s, d->kept = kept;
      }
      treads.push_back(t);
    }
  }
  return treads;
}

/* the stairs report (the stairs_fit rows): per staircase, over its cells, the GameCube ramp against the drawn tread
 * before the fit, and after it the feet as drawn (the ramp plus portRemake3dFeetOffset, what characters take) against
 * the tread as drawn (with $TTYD_REMAKE_FEETLOG the feet probe's surface, measured on the drawn mesh; else the fit's
 * own number): float (feet over the tread) and sink (into it), "ok" when no cell floats over the limit (kStairFloat,
 * or half the steepest tread's ramp span + 0.5 where that is more: no move of a flat tread does better) or sinks over
 * kStairSink. Staircases of under 6 cells (a crate's lip, a curb) or whose ramp climbs under 10 are left out. */
void stairsReport(const std::vector<StairGroup>& groups, const std::vector<TreadFit>& treads, int fitShapes,
                  int fitVerts) {
  if (groups.empty()) {
    return;
  }
  static const bool probe = [] {
    const char* e = std::getenv("TTYD_REMAKE_FEETLOG");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  // (measured only when asked: $TTYD_REMAKE_STAIRS_REPORT=1, the stairs_fit rows, or the feet log. Each cell's feet
  // through the foot rule was 2.3 s of gor_04's game thread in one frame behind its cover on a PC, 12-05, for these
  // lines alone)
  static const bool report = probe || envOn("TTYD_REMAKE_STAIRS_REPORT");
  if (!report) {
    RLOG("%s: autofit: stairs fit: %zu staircases, %d shapes / %d vertices moved%s (not measured: "
         "$TTYD_REMAKE_STAIRS_REPORT=1)",
         sRoom->map, groups.size(), fitShapes, fitVerts, stairsOn() ? "" : " (off: $TTYD_REMAKE_AUTOFIT_STAIRS=0)");
    return;
  }
  int ok = 0, over = 0, small = 0;
  for (size_t gi = 0; gi < groups.size(); gi++) {
    const StairGroup& g = groups[gi];
    if (g.size() < 6) {
      small++;
      continue;
    }
    int nT = 0, nMoved = 0, nKept = 0;
    float sLo = 0.0f, sHi = 0.0f, span = 0.0f;
    for (const TreadFit& t : treads) {
      if (t.grp != int(gi)) {
        continue;
      }
      nT++;
      if (t.s != 0.0f) {
        sLo = nMoved == 0 ? t.s : std::fmin(sLo, t.s), sHi = nMoved == 0 ? t.s : std::fmax(sHi, t.s);
        nMoved++;
      }
      nKept += t.anchored;
      span = std::fmax(span, t.rmax - t.rmin);
    }
    // (a staircase climbs: its cells' ramp spans 10 or more; else a sloped GameCube patch under a flat deck)
    float hLo = 1e9f, hHi = -1e9f;
    for (const auto& [kk, e] : g) {
      hLo = std::fmin(hLo, e->h), hHi = std::fmax(hHi, e->h);
    }
    if (hHi - hLo < 10.0f) {
      small++;
      continue;
    }
    const float limF = std::fmax(kStairFloat, 0.5f * span + 0.5f);
    float lo[3] = {1e9f, 1e9f, 1e9f}, hi[3] = {-1e9f, -1e9f, -1e9f};
    float bF = 0.0f, bS = 0.0f, aF = 0.0f, aS = 0.0f;
    int nOver = 0, csb = 0, nUnseen = 0;
    for (const auto& [kk, e] : g) {
      float p[3];
      cellXZ(kk, p[0], p[2]);
      p[1] = e->h;
      for (int i = 0; i < 3; i++) {
        lo[i] = std::fmin(lo[i], p[i]), hi[i] = std::fmax(hi[i], p[i]);
      }
      csb = e->stair ? e->csb : csb;
      bF = std::fmax(bF, e->h - e->y), bS = std::fmax(bS, e->y - e->h);
      const float feet = e->h + portRemake3dFeetOffset(p[0], e->h, p[2]);
      const float eh = e->h; // (for the lambdas: no structured binding captured)
      float drawn = e->y + e->s;
      PortFeetFloor ff{};
      if (probe) {
        if (portRemake3dFeetFloor(p[0], e->h, p[2], 60.0f, 20.0f, &ff) == 0 || ff.above != 0) {
          nUnseen++; // (nothing drawn under it this frame, a part hidden by the camera: no tread to judge)
          continue;
        }
        // (the tread the remake stands the feet on there: its foot rule over the drawn mesh as the probe reads it)
        drawn = ff.y;
        footSurface(p[0], p[2], eh, 0.0f, 0.0f, [&](float px, float pz, float& v) {
          PortFeetFloor f2{};
          if (portRemake3dFeetFloor(px, eh, pz, 60.0f, 20.0f, &f2) == 0 || f2.above != 0) {
            return false;
          }
          v = f2.y;
          return true;
        }, drawn);
      } else {
        footSurface(p[0], p[2], eh, 0.0f, 0.0f, [&](float px, float pz, float& v) { return faceAt(px, pz, eh, v); },
                    drawn);
      }
      const float gap = feet - drawn;
      aF = std::fmax(aF, gap), aS = std::fmax(aS, -gap);
      if (gap > limF + 0.05f || -gap > kStairSink + 0.05f) {
        if (nOver < 4) { // (the cells over: where, and on what)
          RLOG("%s: autofit: stairs %zu cell over at %.0f %.1f %.0f: feet %.1f, drawn %.1f (%s)", sRoom->map, gi, p[0],
               e->h, p[2], feet, drawn, probe && ff.found ? ff.what : "-");
        }
        nOver++;
      }
    }
    nOver == 0 ? ok++ : over++;
    RLOG("%s: autofit: stairs %zu at %.0f %.0f %.0f .. %.0f %.0f %.0f: %zu cells, remake collision %s; %d treads (%d "
         "moved %.1f..%.1f, %d kept at a landing); the ramp vs the drawn tread before: float %.1f sink %.1f; feet as "
         "drawn after: float %.1f sink %.1f (limits %.1f / %.1f, %s), %d with nothing drawn under, %d cells over: %s",
         sRoom->map, gi, lo[0], lo[1], lo[2], hi[0], hi[1], hi[2], g.size(),
         csb == 1 ? "a ramp by the vote (fitted as treads: 10.2)" : csb == 2 ? "treads" : "not read (treads: spec 10.2)", nT, nMoved,
         sLo, sHi, nKept, bF, bS, aF, aS, limF, kStairSink, probe ? "probed" : "computed", nUnseen, nOver,
         nOver == 0 ? "ok" : "over");
  }
  RLOG("%s: autofit: stairs fit: %d staircases ok, %d over (%d small or flat left out), %d shapes / %d vertices moved%s",
       sRoom->map, ok, over, small, fitShapes, fitVerts, stairsOn() ? "" : " (off: $TTYD_REMAKE_AUTOFIT_STAIRS=0)");
}

bool on() {
  static const bool v = !envOff("TTYD_REMAKE_AUTOFIT"); // (on with the remake look; =0 off)
  return v;
}

// A FIT IN SLICES (12-05): a room's first fit was 1.4 to 3.2 s of one frame behind its cover on a PC (gor_01, gor_03,
// gor_04), most of it its decks' GameCube floor checks (step 2), a hundred thousand of them. Step 1 (the decks) is
// done in the first tick, step 2 in slices of kSliceMs a frame (no frame of seconds; slices much shorter made the
// cover longer, each frame behind it 60 to 100 ms on a PC), the rest (3 to 6) in the tick that finishes step 2;
// the room's cover holds while a fit is in slices (portRemake3dAutofitBusy). $TTYD_REMAKE_AUTOFIT_SLICE=0: in one

constexpr double kSliceMs = 150.0;
struct FitJob {
  bool on = false;
  std::unordered_map<int64_t, std::vector<Deck>> decks;
  std::vector<int64_t> keys; // (step 2's order)
  size_t at = 0, nCells = 0, stride = 1, nth = 0;
  int nGc = 0, nStair = 0, nOff = 0, ticks = 0;
  std::vector<std::array<float, 4>> probes;
  uint64_t sig = 0;
  double ms = 0.0; // (the fit's own time, its slices summed)
};
FitJob sJob;

// a fit in slices, not done yet (the room's cover holds for it)
bool busy() { return sJob.on; }

bool sliceOn() {
  static const bool v = !envOff("TTYD_REMAKE_AUTOFIT_SLICE");
  return v;
}

void arm() {
  sDecks.clear();
  sFeet.clear();
  sFaceTri.clear();
  sFaceCells.clear();
  sFeetRoom = nullptr;
  sCsb = CsbFloors{};
  sJob = FitJob{};
  sArmed = on() && !envOn("TTYD_REMAKE_NOMOVE") && sRoomModel && sRoom != nullptr;
  sTries = 0;
}

// KEPT FITS: a room's fit (the feet table, the feet's faces, the stairs fit's moved treads) kept for its next visits
// this session, the last kKeptRooms rooms: a room's fit took 1.9-2.3 s of one frame of its fade in (gor_01, gor_03)
// on every visit. Used again only for the same room, placed and posed the same (sig: the bones' rest pose, the
// shown bones, the placement) and over the same GameCube floors (probes: about 128 of its decks' floor checks run
// again, the same heights found; a floor that moved or isn't in yet fits again). $TTYD_REMAKE_AUTOFIT_KEEP=0: none
struct KeptFit {
  std::string map;
  uint64_t sig = 0;
  std::unordered_map<int64_t, std::vector<FeetEntry>> feet;
  std::vector<float> faceTri;
  std::unordered_map<int64_t, std::vector<uint32_t>> faceCells;
  struct Moved {
    size_t shape;
    std::vector<float> pos;
    float lo[3], hi[3];
  };
  std::vector<Moved> moved;
  std::vector<std::array<float, 4>> probes; // x, from y, z, the GameCube floor found (NaN: none)
};
constexpr size_t kKeptRooms = 4;
std::deque<KeptFit> sKept;

bool keptOn() {
  static const bool v = !envOff("TTYD_REMAKE_AUTOFIT_KEEP");
  return v;
}

uint64_t fitSig(const Model& m, const std::vector<bool>& vis) {
  uint64_t h = 1469598103934665603ull;
  auto mix = [&](const void* p, size_t n) {
    const auto* b = static_cast<const unsigned char*>(p);
    for (size_t i = 0; i < n; i++) {
      h = (h ^ b[i]) * 1099511628211ull;
    }
  };
  mix(sRoomWorld.data(), sRoomWorld.size() * sizeof(sRoomWorld[0]));
  for (const std::vector<bool>* v : {&vis, static_cast<const std::vector<bool>*>(&sRoomPose.vis)}) {
    for (const bool b : *v) {
      const unsigned char c = b ? 1 : 0;
      mix(&c, 1);
    }
    const size_t n = v->size();
    mix(&n, sizeof n);
  }
  const size_t ns = m.shapes.size();
  mix(&ns, sizeof ns);
  mix(sToRemake, sizeof(Mtx));
  const float place[5] = {sRoom->tx, sRoom->ty, sRoom->tz, sRoom->rotY, sRoom->scale};
  mix(place, sizeof place);
  return h;
}

float probeFloor(float x, float y, float z) {
  float h = 0.0f;
  return searchUnder2(&h, x, y, z) != nullptr ? h : std::numeric_limits<float>::quiet_NaN();
}

// the kept fit put in place: true when this room's is kept and still fits (else it is fitted again)
bool keptUse(Model& m, uint64_t sig) {
  for (auto it = sKept.begin(); it != sKept.end(); ++it) {
    if (it->map != sRoom->map || it->sig != sig) {
      continue;
    }
    for (const auto& pr : it->probes) {
      const float h = probeFloor(pr[0], pr[1], pr[2]);
      if (std::isnan(h) != std::isnan(pr[3]) || (!std::isnan(h) && std::fabs(h - pr[3]) > 0.01f)) {
        return false; // (a floor moved, or the GameCube's collision not in yet: fitted again)
      }
    }
    int shapes = 0;
    for (const KeptFit::Moved& mv : it->moved) {
      if (mv.shape >= m.shapes.size() || m.shapes[mv.shape].pos.size() != mv.pos.size()) {
        return false;
      }
    }
    for (const KeptFit::Moved& mv : it->moved) {
      Shape& s = m.shapes[mv.shape];
      const bool already = std::any_of(sBent.begin(), sBent.end(), [&](const BentShape& b) { return b.s == &s; });
      if (!already) {
        sBent.push_back(BentShape{&s, s.pos, {s.lo[0], s.lo[1], s.lo[2]}, {s.hi[0], s.hi[1], s.hi[2]}, {}});
      }
      s.pos = mv.pos;
      std::memcpy(s.lo, mv.lo, sizeof mv.lo);
      std::memcpy(s.hi, mv.hi, sizeof mv.hi);
      shapes++;
    }
    sFeet = it->feet;
    sFaceTri = it->faceTri;
    sFaceCells = it->faceCells;
    if (it != sKept.begin()) {
      KeptFit k = std::move(*it);
      sKept.erase(it);
      sKept.push_front(std::move(k));
    }
    RLOG("%s: autofit: the fit kept from the last visit (%zu feet cells, %zu faces, %d shapes moved)", sRoom->map,
         sFeet.size(), sFaceTri.size() / 9, shapes);
    return true;
  }
  return false;
}

bool skipMat(const Material& mt) {
  return mt.noDraw || mt.sky || mt.cover || rtNamePrefixIs(mt.name.c_str(), "#p1ce7ead5cc60216a", 8); // (the decal materials)
}

void tick() {
  if (!sArmed || !sRoomModel || sRoom == nullptr || !sFloorBendRows.empty()) {
    return; // (the hand rows first)
  }
  if (++sTries > 600) {
    RLOG("%s: autofit gave up (no GameCube floor)", sRoom->map);
    sArmed = false;
    return;
  }
  if (portRemake3dFeetRoomReady() == 0 && sTries < 300) {
    return; // (the room not placed yet: the feet's faces are read as drawn, skinned shapes posed, once it is)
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
  static const bool bend = envOn("TTYD_REMAKE_AUTOFIT_BEND"); // (off: =1 bends, the census prototype)
  const bool keep = keptOn() && !bend;
  const bool resumed = sJob.on;
  const uint64_t sig = resumed ? sJob.sig : keep ? fitSig(m, vis) : 0;
  if (!resumed && keep && keptUse(m, sig)) {
    sFeetRoom = sRoom;
    sArmed = false;
    const double kms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    RLOG("%s: autofit: kept fit in place in %.1f ms", sRoom->map, kms);
    return;
  }
  auto spent = [&] { return std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count(); };
  std::unordered_map<int64_t, std::vector<Deck>>& decks = sJob.decks;
  size_t& nCells = sJob.nCells;
  sJob.ticks++;
  // 1. the decks: walkable drawn faces, one height per storey in each cell
  for (const Shape& s : m.shapes) {
    if (resumed) {
      break; // (made in the fit's first tick)
    }
    if (s.skin >= 2 || s.idx.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() || !shown(s) ||
        size_t(s.mat) >= m.mats.size()) {
      continue;
    }
    const Material& mt = m.mats[size_t(s.mat)];
    if (skipMat(mt) || mt.blend != kOpaque || mt.name.find("Water") != std::string::npos) {
      continue;
    }
    const auto& w = sRoomWorld[size_t(s.bone)];
    const size_t nv = s.pos.size() / 3;
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      float p[3][3];
      bool ok = true;
      for (int i = 0; i < 3 && ok; i++) {
        const uint32_t v = s.idx[t + size_t(i)];
        ok = v < nv;
        if (ok) {
          world(w, &s.pos[size_t(v) * 3], p[i]);
        }
      }
      if (!ok) {
        continue;
      }
      const float e0[3] = {p[1][0] - p[0][0], p[1][1] - p[0][1], p[1][2] - p[0][2]};
      const float e1[3] = {p[2][0] - p[0][0], p[2][1] - p[0][1], p[2][2] - p[0][2]};
      const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
      const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      if (len < 1e-6f || std::fabs(n[1] / len) < 0.7f) {
        continue;
      }
      const float ny = std::fabs(n[1] / len);
      const float x0 = std::fmin(p[0][0], std::fmin(p[1][0], p[2][0])), x1 = std::fmax(p[0][0], std::fmax(p[1][0], p[2][0]));
      const float z0 = std::fmin(p[0][2], std::fmin(p[1][2], p[2][2])), z1 = std::fmax(p[0][2], std::fmax(p[1][2], p[2][2]));
      const float dd = (p[1][2] - p[2][2]) * (p[0][0] - p[2][0]) + (p[2][0] - p[1][0]) * (p[0][2] - p[2][2]);
      if (std::fabs(dd) < 1e-6f) {
        continue;
      }
      for (int cx = int(std::floor(x0 / kCell)); cx <= int(std::floor(x1 / kCell)); cx++) {
        for (int cz = int(std::floor(z0 / kCell)); cz <= int(std::floor(z1 / kCell)); cz++) {
          const float x = (float(cx) + 0.5f) * kCell, z = (float(cz) + 0.5f) * kCell;
          const float l1 = ((p[1][2] - p[2][2]) * (x - p[2][0]) + (p[2][0] - p[1][0]) * (z - p[2][2])) / dd;
          const float l2 = ((p[2][2] - p[0][2]) * (x - p[2][0]) + (p[0][0] - p[2][0]) * (z - p[2][2])) / dd;
          const float l3 = 1.0f - l1 - l2;
          if (l1 < -0.01f || l2 < -0.01f || l3 < -0.01f) {
            continue;
          }
          const float y = l1 * p[0][1] + l2 * p[1][1] + l3 * p[2][1];
          auto& v = decks[key(cx, cz)];
          bool merged = false;
          for (Deck& e : v) {
            if (std::fabs(e.y - y) < 3.0f) {
              if (y > e.y) {
                e.y = y, e.ny = ny; // (the top one of a thin pair: what is seen)
              }
              merged = true;
              break;
            }
          }
          if (!merged && v.size() < 8) {
            Deck e;
            e.y = y, e.ny = ny;
            v.push_back(e);
            nCells++;
          }
        }
      }
    }
  }
  // 2. each deck against the GameCube's floor under it (in slices: sJob)
  if (!resumed) {
    sJob.on = true;
    sJob.sig = sig;
    sJob.stride = std::max<size_t>(1, nCells / 128);
    sJob.keys.reserve(decks.size());
    for (const auto& kv : decks) {
      sJob.keys.push_back(kv.first);
    }
  }
  int& nGc = sJob.nGc;
  int& nStair = sJob.nStair;
  int& nOff = sJob.nOff;
  std::vector<std::array<float, 4>>& probes = sJob.probes; // (for the kept fit: every stride-th deck's floor check)
  const size_t stride = sJob.stride;
  size_t& nth = sJob.nth;
  downBuild(); // (the active list's triangles as they are this frame)
  for (; sJob.at < sJob.keys.size(); sJob.at++) {
    if (sliceOn() && (sJob.at & 63) == 0 && spent() >= kSliceMs) {
      sJob.ms += spent();
      downFree();
      return; // (the rest next frame, the cover held: portRemake3dAutofitBusy)
    }
    const int64_t kk = sJob.keys[sJob.at];
    auto& v = decks[kk];
    const int cx = int(kk >> 32), cz = int(int32_t(uint32_t(kk & 0xFFFFFFFF)));
    const float x = (float(cx) + 0.5f) * kCell, z = (float(cz) + 0.5f) * kCell;
    for (Deck& e : v) {
      float h = 0.0f;
      const bool hit = floorUnder(&h, x, e.y + kReach, z);
      if (keep && nth++ % stride == 0) {
        probes.push_back({x, e.y + kReach, z, hit ? h : std::numeric_limits<float>::quiet_NaN()});
      }
      if (!hit || e.y - h > kReach) {
        continue;
      }
      e.gc = true, e.h = h;
      nGc++;
      const float d = h - e.y;
      if (std::fabs(d) < kMin) {
        continue;
      }
      // the GameCube floor's slope here (four more rays) against the drawn face's
      const float gs = gcSlope(x, z, e.y + kReach, h);
      const bool drawnFlat = e.ny > 0.985f;
      if ((gs > 0.12f && drawnFlat) || (gs < 0.02f && !drawnFlat)) {
        e.stair = true; // (remake treads on a GameCube ramp, or a remake ramp on GameCube steps: left as drawn)
        nStair++;
        continue;
      }
      e.d = d;
      nOff++;
    }
  }
  downFree();
  if (downMode() == 2) {
    RLOG("%s: autofit: grid casts checked against the whole list's: %d, %d differ", sRoom->map, sDownChecked,
         sDownDiffer);
  }
  if (nGc == 0) {
    sJob = FitJob{};
    return; // (the GameCube's collision not in yet: again next frame)
  }
  std::vector<StairGroup> groups = stairGroups(decks);
  std::vector<TreadFit> treads;
  if (nStair > 0) {
    csbStairs(groups); // (which stairs keep the feet on the tread: the remake's collision under them)
    if (!bend && stairsOn()) {
      treads = fitTreads(decks, groups); // (the drawn treads to the GameCube ramp: moved in step 4b)
    }
  }
  // 3. smoothed over the 3x3 cells at the same storey (stairs and decks with no GameCube floor count as 0). Only the
  // bend reads it (the field, 4): without it, skipped (nine cell lookups a deck, 12-05: a tenth of the fit's time)
  std::unordered_map<int64_t, std::vector<float>> smooth;
  for (auto& [kk, v] : decks) {
    if (!bend) {
      break;
    }
    const int cx = int(kk >> 32), cz = int(int32_t(uint32_t(kk & 0xFFFFFFFF)));
    auto& out = smooth[kk];
    out.resize(v.size());
    for (size_t i = 0; i < v.size(); i++) {
      float sum = 0.0f;
      int n = 0;
      for (int a = -1; a <= 1; a++) {
        for (int b = -1; b <= 1; b++) {
          const auto it = decks.find(key(cx + a, cz + b));
          if (it == decks.end()) {
            continue;
          }
          for (const Deck& o : it->second) {
            if (std::fabs(o.y - v[i].y) < 6.0f) {
              sum += o.d, n++;
              break;
            }
          }
        }
      }
      out[i] = n > 0 ? sum / float(n) : 0.0f;
      if (std::fabs(out[i]) < kMin * 0.5f) {
        out[i] = 0.0f;
      }
    }
  }
  // 4. every vertex of the room by the field: per nearby cell, the deck it stands on (or between two decks, by its
  // height), weighted by distance; vertices far from every deck stay
  auto field = [&](const float g[3], float& d) {
    const int cx = int(std::floor(g[0] / kCell)), cz = int(std::floor(g[2] / kCell));
    float sw = 0.0f, sd = 0.0f;
    // first the decks at the vertex's own height (within 3): a vertex of a floor follows its own floor only, never a
    // raised platform's or a pit's beside it (gor_01's ground rose 4-10 beside the crates, run t_after)
    for (int a = -2; a <= 2; a++) {
      for (int b = -2; b <= 2; b++) {
        const auto it = decks.find(key(cx + a, cz + b));
        if (it == decks.end()) {
          continue;
        }
        const auto& v = it->second;
        const auto& sv = smooth[it->first];
        for (size_t i = 0; i < v.size(); i++) {
          if (std::fabs(v[i].y - g[1]) <= 3.0f) {
            const float px = (float(cx + a) + 0.5f) * kCell - g[0], pz = (float(cz + b) + 0.5f) * kCell - g[2];
            const float wgt = std::exp(-(px * px + pz * pz) / 36.0f);
            sw += wgt, sd += wgt * sv[i];
            break;
          }
        }
      }
    }
    if (sw > 0.05f) {
      d = sd / std::fmax(sw, 0.5f);
      return std::fabs(d) >= 0.25f;
    }
    sw = 0.0f, sd = 0.0f;
    // else a wall, rail, riser or underside: between the decks of its own cell and the next ones, by its height
    for (int a = -2; a <= 2; a++) {
      for (int b = -2; b <= 2; b++) {
        const auto it = decks.find(key(cx + a, cz + b));
        if (it == decks.end()) {
          continue;
        }
        const auto& v = it->second;
        const auto& sv = smooth[it->first];
        int lo = -1, hi = -1;
        for (size_t i = 0; i < v.size(); i++) {
          if (v[i].y <= g[1] + 3.0f) {
            lo = lo < 0 || v[i].y > v[size_t(lo)].y ? int(i) : lo;
          } else {
            hi = hi < 0 || v[i].y < v[size_t(hi)].y ? int(i) : hi;
          }
        }
        float val;
        if (lo >= 0 && g[1] - v[size_t(lo)].y <= 3.0f) {
          val = sv[size_t(lo)];
        } else if (lo >= 0 && hi >= 0 && v[size_t(hi)].y - v[size_t(lo)].y < 80.0f) {
          const float t = (g[1] - v[size_t(lo)].y) / (v[size_t(hi)].y - v[size_t(lo)].y);
          val = sv[size_t(lo)] * (1.0f - t) + sv[size_t(hi)] * t;
        } else if (lo >= 0 && g[1] - v[size_t(lo)].y < 150.0f) {
          val = sv[size_t(lo)];
        } else if (hi >= 0 && v[size_t(hi)].y - g[1] < 40.0f) {
          val = sv[size_t(hi)];
        } else {
          continue;
        }
        const float px = (float(cx + a) + 0.5f) * kCell - g[0], pz = (float(cz + b) + 0.5f) * kCell - g[2];
        const float wgt = std::exp(-(px * px + pz * pz) / 36.0f);
        sw += wgt, sd += wgt * val;
      }
    }
    if (sw <= 1e-4f) {
      return false;
    }
    d = sd / std::fmax(sw, 0.5f); // (fades to 0 where only a cell's edge reaches)
    return std::fabs(d) >= 0.25f;
  };
  int bentShapes = 0, bentVerts = 0;
  float most = 0.0f;
  // $TTYD_REMAKE_AUTOFIT_BEND=0: no vertex moves by the field (the bend tore walls and opened seams: census stills
  // r2); instead every character is drawn on the drawn deck under it, within the clamp (the FEET table, below), and
  // only the stairs' treads move (4b)
  for (Shape& s : m.shapes) {
    if (!bend) {
      break;
    }
    if (s.skin >= 2 || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() || !shown(s) ||
        size_t(s.mat) >= m.mats.size() || m.mats[size_t(s.mat)].sky) {
      continue;
    }
    const auto& w = sRoomWorld[size_t(s.bone)];
    const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                a22 = w[10];
    const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
    if (std::fabs(det) < 1e-12f) {
      continue;
    }
    const float up[3] = {(a02 * a21 - a01 * a22) / det, (a00 * a22 - a02 * a20) / det, (a01 * a20 - a00 * a21) / det};
    const bool already = std::any_of(sBent.begin(), sBent.end(), [&](const BentShape& b) { return b.s == &s; });
    BentShape saved{&s, s.pos, {s.lo[0], s.lo[1], s.lo[2]}, {s.hi[0], s.hi[1], s.hi[2]}, {}};
    int nv = 0;
    for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
      float g[3], d = 0.0f;
      world(w, &saved.pos[v], g);
      if (!field(g, d)) {
        continue;
      }
      for (int i = 0; i < 3; i++) {
        s.pos[v + size_t(i)] += up[i] * d / k;
      }
      most = std::fmax(most, std::fabs(d));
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
  // 4b. the stairs fit (fitTreads): every vertex of the room on a moved tread's height, nearest to that tread's cells,
  // moves with it (the tread, its nose, the tops of the risers under it and the bottoms of those over it), so the
  // risers stretch and nothing else moves
  int fitShapes = 0, fitVerts = 0;
  std::vector<KeptFit::Moved> moved; // (for the kept fit)
  for (Shape& s : m.shapes) {
    if (treads.empty()) {
      break;
    }
    if (s.skin >= 2 || s.pos.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() || !shown(s) ||
        size_t(s.mat) >= m.mats.size() || m.mats[size_t(s.mat)].sky) {
      continue;
    }
    const auto& w = sRoomWorld[size_t(s.bone)];
    const float a00 = w[0], a01 = w[1], a02 = w[2], a10 = w[4], a11 = w[5], a12 = w[6], a20 = w[8], a21 = w[9],
                a22 = w[10];
    const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) + a02 * (a10 * a21 - a11 * a20);
    if (std::fabs(det) < 1e-12f) {
      continue;
    }
    const float up[3] = {(a02 * a21 - a01 * a22) / det, (a00 * a22 - a02 * a20) / det, (a01 * a20 - a00 * a21) / det};
    const bool already = std::any_of(sBent.begin(), sBent.end(), [&](const BentShape& b) { return b.s == &s; });
    BentShape saved{&s, s.pos, {s.lo[0], s.lo[1], s.lo[2]}, {s.hi[0], s.hi[1], s.hi[2]}, {}};
    int nv = 0;
    for (size_t v = 0; v + 2 < s.pos.size(); v += 3) {
      float g[3];
      world(w, &saved.pos[v], g);
      const int cx = int(std::floor(g[0] / kCell)), cz = int(std::floor(g[2] / kCell));
      // the nearest deck at the vertex's height (within 0.6), of any kind: a vertex of a floor or a ledge beside a
      // tread follows its own surface (it stays)
      float best = 1e9f, d = 0.0f;
      for (int a = -1; a <= 1; a++) {
        for (int b = -1; b <= 1; b++) {
          const auto it = decks.find(key(cx + a, cz + b));
          if (it == decks.end()) {
            continue;
          }
          const float px = (float(cx + a) + 0.5f) * kCell - g[0], pz = (float(cz + b) + 0.5f) * kCell - g[2];
          const float dist = px * px + pz * pz;
          for (const Deck& o : it->second) {
            if (std::fabs(o.y - g[1]) <= 0.6f && dist < best) {
              best = dist, d = o.tread >= 0 ? o.s : 0.0f;
            }
          }
        }
      }
      if (d == 0.0f) {
        continue;
      }
      for (int i = 0; i < 3; i++) {
        s.pos[v + size_t(i)] += up[i] * d / k;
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
    if (keep) {
      KeptFit::Moved mv{size_t(&s - m.shapes.data()), s.pos, {}, {}};
      std::memcpy(mv.lo, s.lo, sizeof mv.lo);
      std::memcpy(mv.hi, s.hi, sizeof mv.hi);
      moved.push_back(std::move(mv));
    }
    fitShapes++;
    fitVerts += nv;
  }
  // 5. the feet table: the stair decks' GameCube floor and visible tread
  // (only treads within the clamp of the ramp, and only where no other drawn deck of the cell already lies on the
  // GameCube floor: there the feet are on a drawn floor as they are; win_00's ground took a curb's -14, run c_after)
  for (const auto& [kk, v] : decks) {
    for (const Deck& e : v) {
      const float drawn = e.y + (bend ? smooth[kk][size_t(&e - v.data())] : 0.0f) + e.s;
      if (e.gc && !e.stair && std::fabs(drawn - e.h) < 1.5f) {
        sFeet[kk].push_back({e.h, e.h}); // (a drawn floor on the GameCube's here: feet as they are)
        continue;
      }
      const bool fitted = e.tread >= 0; // (a tread of the stairs fit, moved, or kept as drawn)
      if (!(e.stair || fitted || (!bend && e.gc)) || std::fabs(drawn - e.h) > kFeetClamp) {
        continue;
      }
      bool onFloor = false;
      for (const Deck& o : v) {
        onFloor = onFloor || (&o != &e && std::fabs(o.y + o.s - e.h) < 1.5f);
      }
      if (!onFloor) {
        // (the feet on the tread as drawn, by the foot rule: objfeet::feet)
        sFeet[kk].push_back({e.h, drawn});
      }
    }
  }
  // 6. the walkable faces as drawn now (after 4b), for the feet's exact surface: the room as the feet probe reads it
  // (skinned shapes posed, blended surfaces too), else the shapes here
  if (portRemake3dFeetRoomFaces(addFace, nullptr) == 0) {
    for (const Shape& s : m.shapes) {
      if (s.skin >= 2 || s.idx.empty() || s.bone < 0 || size_t(s.bone) >= sRoomWorld.size() || !shown(s) ||
          size_t(s.mat) >= m.mats.size() || skipMat(m.mats[size_t(s.mat)])) {
        continue;
      }
      const auto& w = sRoomWorld[size_t(s.bone)];
      const size_t nv = s.pos.size() / 3;
      for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
        float p[9];
        bool ok = true;
        for (int i = 0; i < 3 && ok; i++) {
          const uint32_t v = s.idx[t + size_t(i)];
          ok = v < nv;
          if (ok) {
            world(w, &s.pos[size_t(v) * 3], &p[i * 3]);
          }
        }
        if (ok) {
          addFace(&p[0], &p[3], &p[6], nullptr);
        }
      }
    }
  }
  sFeetRoom = sRoom;
  if (keep) {
    for (auto it = sKept.begin(); it != sKept.end();) {
      it = it->map == sRoom->map ? sKept.erase(it) : it + 1;
    }
    KeptFit k;
    k.map = sRoom->map;
    k.sig = sig;
    k.feet = sFeet;
    k.faceTri = sFaceTri;
    k.faceCells = sFaceCells;
    k.moved = std::move(moved);
    k.probes = std::move(probes);
    sKept.push_front(std::move(k));
    while (sKept.size() > kKeptRooms) {
      sKept.pop_back();
    }
  }
  const double ms = sJob.ms + spent();
  RLOG("%s: autofit: %zu deck cells, %d over a GameCube floor, %d off (bent), %d stairs (feet), %d shapes / %d "
       "vertices moved, up to %.1f, %.0f ms in %d frames (the last %.0f ms)",
       sRoom->map, nCells, nGc, nOff, nStair, bentShapes, bentVerts, most, ms, sJob.ticks, spent());
  sArmed = false;
  stairsReport(groups, treads, fitShapes, fitVerts);
  sJob = FitJob{};
}

// a walkable face into the feet's face table: |ny| >= 0.559, the remake's own floor rule,
// as the feet probe reads floors
void addFace(const float* a, const float* b, const float* c, void*) {
  const float p[9] = {a[0], a[1], a[2], b[0], b[1], b[2], c[0], c[1], c[2]};
  const float e0[3] = {p[3] - p[0], p[4] - p[1], p[5] - p[2]}, e1[3] = {p[6] - p[0], p[7] - p[1], p[8] - p[2]};
  const float n[3] = {e0[1] * e1[2] - e0[2] * e1[1], e0[2] * e1[0] - e0[0] * e1[2], e0[0] * e1[1] - e0[1] * e1[0]};
  const float len = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
  if (len < 1e-6f || std::fabs(n[1] / len) < 0.559f) {
    return;
  }
  const int x0 = int(std::floor(std::fmin(p[0], std::fmin(p[3], p[6])) / kFaceCell));
  const int x1 = int(std::floor(std::fmax(p[0], std::fmax(p[3], p[6])) / kFaceCell));
  const int z0 = int(std::floor(std::fmin(p[2], std::fmin(p[5], p[8])) / kFaceCell));
  const int z1 = int(std::floor(std::fmax(p[2], std::fmax(p[5], p[8])) / kFaceCell));
  if ((x1 - x0 + 1) * (z1 - z0 + 1) > 4096) {
    return;
  }
  const uint32_t id = uint32_t(sFaceTri.size() / 9);
  sFaceTri.insert(sFaceTri.end(), p, p + 9);
  for (int fx = x0; fx <= x1; fx++) {
    for (int fz = z0; fz <= z1; fz++) {
      sFaceCells[key(fx, fz)].push_back(id);
    }
  }
}

// the drawn surface exactly under (x, z) nearest h within kFeetClamp (of a thin pair within 3, the top one: what is
// seen); false: none
bool faceAt(float x, float z, float h, float& out) {
  const auto it = sFaceCells.find(key(int(std::floor(x / kFaceCell)), int(std::floor(z / kFaceCell))));
  if (it == sFaceCells.end()) {
    return false;
  }
  float best = 1e9f, at = 0.0f;
  float ys[64];
  int n = 0;
  for (const uint32_t i : it->second) {
    const float* t = &sFaceTri[size_t(i) * 9];
    const float dd = (t[5] - t[8]) * (t[0] - t[6]) + (t[6] - t[3]) * (t[2] - t[8]);
    if (std::fabs(dd) < 1e-6f) {
      continue;
    }
    const float l1 = ((t[5] - t[8]) * (x - t[6]) + (t[6] - t[3]) * (z - t[8])) / dd;
    const float l2 = ((t[8] - t[2]) * (x - t[6]) + (t[0] - t[6]) * (z - t[8])) / dd;
    const float l3 = 1.0f - l1 - l2;
    if (l1 < -1e-4f || l2 < -1e-4f || l3 < -1e-4f) {
      continue;
    }
    const float fy = l1 * t[1] + l2 * t[4] + l3 * t[7];
    if (std::fabs(fy - h) > kFeetClamp) {
      continue;
    }
    if (n < 64) {
      ys[n++] = fy;
    }
    if (std::fabs(fy - h) < best) {
      best = std::fabs(fy - h), at = fy;
    }
  }
  if (best >= 1e9f) {
    return false;
  }
  for (int i = 0; i < n; i++) {
    at = ys[i] > at && ys[i] - at <= 3.0f ? ys[i] : at;
  }
  out = at;
  return true;
}

// the room's fit has a deck near the GameCube floor h around (x, z) (the feet table): its faces may decide the feet there
bool roomNear(float x, float z, float h) {
  if (!on() || envOff("TTYD_REMAKE_AUTOFIT_FEET") || sInBattleStage || sFeetRoom != sRoom || sFeet.empty()) {
    return false;
  }
  const int cx = int(std::floor(x / kCell)), cz = int(std::floor(z / kCell));
  for (int a = -2; a <= 2; a++) {
    for (int b = -2; b <= 2; b++) {
      const auto it = sFeet.find(key(cx + a, cz + b));
      if (it == sFeet.end()) {
        continue;
      }
      for (const FeetEntry& e : it->second) {
        if (std::fabs(e.first - h) <= kFeetClamp + 2.0f) {
          return true;
        }
      }
    }
  }
  return false;
}

} // namespace autofit

#include "remake_objfeet.inc" // the feet on what is drawn (objfeet::feet; $TTYD_REMAKE_AUTOFIT_OBJFEET=0: room only)

/* the height a character standing at (x, y, z) (GameCube units: its feet, on the GameCube's floor) is drawn up or
 * down to stand on what is seen: the room's drawn floors and placed objects' tops by the remake's foot rule
 * (objfeet::feet); 0 elsewhere, outside the remake look, in battle, or with the fit off. Not eased (the feet probe's
 * "feetoff"); portRemake3dCharDraw draws with objfeetDrawn, the same with a placed object's part eased */
extern "C" float portRemake3dFeetOffset(float x, float y, float z) {
  float off = 0.0f;
  bool onObj = false;
  objfeet::feet(x, y, z, 0.0f, 0.0f, off, onObj);
  return off;
}

/* the remake's foot rule's sizes in GameCube units for this room (the feet probe's check, remake_3d_pc.c feetLog):
 * its probes' distance across the feet, the highest step they raise the feet by, the edge ring's half step and its
 * reach (footSurface); 0 with no remake room */
extern "C" int portRemake3dFootRule(float* probe, float* step, float* half, float* reach) {
  if (sRoom == nullptr || !sRoomModel) {
    *probe = *step = *half = *reach = 0.0f;
    return 0;
  }
  *probe = autofit::footProbe();
  *step = autofit::footStep();
  *half = autofit::footHalf();
  *reach = 0.54f * autofit::roomScale();
  return 1;
}

/* 1 while the character draws that follow are in the world's camera (remake_3d_pc.c), 0 after: only those take the
 * feet offset */
extern "C" void portRemake3dFeetWorld(int on) {
  sFeetWorld = on;
}
