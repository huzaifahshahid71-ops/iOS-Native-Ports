// Remake maps: the part matcher's run-time rules (mapping writer C, 2026-11-18), the keep sweep's last step
// (#included by remake_3d.cpp before sweepPair, inside its anonymous namespace; sweepPair calls partMatch after its
// cover). tools/port/remake_part_match.py is the offline reference: the same rules over every room, a local report.
//
// Every keep-list part the sweep left drawn (no remake record, piece or mesh it could pair) gets one answer:
//   hand    a reviewed rule (port/src/common/remake_part_rules_al.inc, _mz.inc: RB_PART_RULE rows, GameCube keys and
//           our own matches): "@hidden" gone, "@room" folded, "@kept" keep, "rec:"/"bone:" the remake draws it
//   pair    a placed remake record drawn where it stands (not led by a GameCube part) shares 30% of the part's box
//           and is alike it (middles within half the size, sizes within 2x): the remake's record is that part
//   folded  the remake room's own triangles (shown at rest) stand over half of the part's footprint, in its height:
//           the remake baked it into the room
//   gone    nothing of the remake's there, and the game doesn't need it: the part is left out
//   keep    the game needs it: the scripts move it (remake_3d_partmoves.inc), a map animation moves it, it is hidden
//           at load (a script shows it later), or Mario stands on its GameCube collision: kept, and logged
// A part the game needs stays kept even when a record or the mesh stands there: nothing would show it move.
//   follow  first, before the rest: a part the game needs under a scripted joint (itself, or a joint up to its
//           keep-list joint) that a reviewed "rec:" rule names, or one the pair step finds a record for: the record
//           follows that joint as a group follow (remake_3d.cpp's kGroupFollows: moves, shows and hides with it) and
//           every drawing part under the joint is left out. Before, both drew: the part kept for its motion, the
//           record where it stands. gor_04's blimp (hikousen under the keep-list S_hai, rule rec: the remake's
//           airship) drew twice side by side, the GameCube's per-leaf parts too small to pair with the whole airship
//          . One record per joint; a record several unrelated joints name (las_19's staircase steps,
//           las_20's gears) stays as before. A joint under it the scripts move on their own (gor_04's gondora_1,
//           lowered for the ride) takes the record's Sync piece alike it along with it (nested); with none alike it
//           goes with the group, logged.
// Then the support check: a placed object (map object or field item) whose GameCube support part the sweep left out
// with nothing of the remake's under its base gets that part back (a chest floating in gor_01).
// $TTYD_REMAKE_PARTMATCH=0: all off; "-pair,-folded,-gone,-hand,-support,-follow": the named steps off.

#include "port/remake_partmatch.h"

bool partMatchOn(const char* step) {
  static const std::string e = [] {
    const char* v = std::getenv("TTYD_REMAKE_PARTMATCH");
    return v != nullptr ? std::string(v) : std::string();
  }();
  if (e == "0") {
    return false;
  }
  return step == nullptr || e.find("-" + std::string(step)) == std::string::npos;
}

// the reviewed rules ({GameCube room, part, value, why, conf}) and the parts the room scripts move
struct PartRule {
  const char* room;
  const char* part;
  const char* value;
  const char* why;
  int conf;
};
#define RB_PART_RULE(room, part, value, why, conf) {room, part, value, why, conf},
#define RB_ROOM_FIT(room, remake, fit) // (fits are room rows: remake_3d_rooms_<area>.inc)
const PartRule kPartRules[] = {
#if __has_include("../../src/common/remake_part_rules_al.inc")
#include "../../src/common/remake_part_rules_al.inc"
#endif
#if __has_include("../../src/common/remake_part_rules_mz.inc")
#include "../../src/common/remake_part_rules_mz.inc"
#endif
    {nullptr, nullptr, nullptr, nullptr, 0}};
#undef RB_PART_RULE
#undef RB_ROOM_FIT
struct PartMove {
  const char* room;
  const char* part;
};
#define RB_PART_MOVES(room, part) {room, part},
const PartMove kPartMoves[] = {
#include "../../src/common/remake_3d_partmoves.inc"
    {nullptr, nullptr}};
#undef RB_PART_MOVES

const PartRule* partRule(const char* room, const std::string& part) {
  for (const PartRule* r = kPartRules; r->room != nullptr; r++) {
    if (part == r->part && std::strcmp(room, r->room) == 0) {
      return r;
    }
  }
  return nullptr;
}

// the scripts move the part or a joint above it
bool partMoved(const char* room, const std::string& part) {
  for (int up = 0; up < 32; up++) {
    const char* n = up == 0 ? part.c_str() : portRemake3dMapPartUp(part.c_str(), up);
    if (n == nullptr) {
      return false;
    }
    for (const PartMove* m = kPartMoves; m->room != nullptr; m++) {
      if (std::strcmp(n, m->part) == 0 && std::strcmp(room, m->room) == 0) {
        return true;
      }
    }
  }
  return false;
}

// the GameCube parts (or groups) the room's scripts show or hide (remake_3d_parttoggles.inc, from the GameCube game's code)
#define RB_PART_TOGGLES(room, part) {room, part},
const PartMove kPartToggles[] = {
#if __has_include("../../src/common/remake_3d_parttoggles.inc")
#include "../../src/common/remake_3d_parttoggles.inc"
#endif
    {nullptr, nullptr}};
#undef RB_PART_TOGGLES

// the part or the joint above it that the scripts show or hide (the nearest), or nullptr
const char* partToggledJoint(const char* room, const std::string& part) {
  for (int up = 0; up < 32; up++) {
    const char* n = up == 0 ? part.c_str() : portRemake3dMapPartUp(part.c_str(), up);
    if (n == nullptr) {
      return nullptr;
    }
    for (const PartMove* m = kPartToggles; m->room != nullptr; m++) {
      if (std::strcmp(n, m->part) == 0 && std::strcmp(room, m->room) == 0) {
        return m->part;
      }
    }
  }
  return nullptr;
}

// the scripts show or hide the part or a joint above it
bool partToggled(const char* room, const std::string& part) { return partToggledJoint(room, part) != nullptr; }

// the remake room's triangles (shown at rest, world, GameCube units) as heights per 10-unit x/z cell, sampled every
// 5 units: what stands over a part's footprint (folded) or under an object's base (support)
struct PartGrid {
  std::unordered_map<int64_t, std::vector<int16_t>> cells;
  static int64_t key(float x, float z) {
    return (int64_t(std::floor(x / 10.0f)) << 32) ^ int64_t(uint32_t(int32_t(std::floor(z / 10.0f))));
  }
  void add(float x, float y, float z) {
    std::vector<int16_t>& c = cells[key(x, z)];
    const int16_t v = int16_t(std::clamp(std::lround(y), -32000L, 32000L));
    if (std::find(c.begin(), c.end(), v) == c.end()) {
      c.push_back(v);
    }
  }
  // a height in [ylo, yhi] at x/z
  bool any(float x, float z, float ylo, float yhi) const {
    const auto it = cells.find(key(x, z));
    if (it == cells.end()) {
      return false;
    }
    for (int16_t v : it->second) {
      if (float(v) >= ylo && float(v) <= yhi) {
        return true;
      }
    }
    return false;
  }
};

void partGridBuild(PartGrid& g, Mtx room0) {
  if (!sRoomModel) {
    return;
  }
  const Model& m = *sRoomModel;
  auto shown = [&](int b) {
    for (int up = b; up >= 0; up = m.bones[size_t(up)].parent) {
      if (size_t(up) >= sRoomVisBase.size() || !sRoomVisBase[size_t(up)]) {
        return false;
      }
    }
    for (int h : sHideAlways) {
      if (boneUnder(m, b, h)) {
        return false;
      }
    }
    return true;
  };
  for (const Shape& s : m.shapes) {
    if (s.skin >= 2 || !s.bi.empty() || size_t(s.bone) >= sRoomWorld.size() || s.idx.empty() || !shown(s.bone)) {
      continue;
    }
    // (a backdrop cover, a sky or a never-drawn shape stands over nothing: as the keep sweep's cover, roomTris)
    if (const Material& sm = m.mats[size_t(s.mat)]; (sm.noDraw || sm.sky || sm.cover) && !envOn("TTYD_REMAKE_SWEEPCOVERS")) {
      continue;
    }
    Mtx w, pw;
    std::memcpy(w, sRoomWorld[size_t(s.bone)].data(), sizeof(Mtx));
    PSMTXConcat(room0, w, pw);
    const size_t nv = s.pos.size() / 3;
    std::vector<float> q(nv * 3);
    for (size_t v = 0; v < nv; v++) {
      for (int a = 0; a < 3; a++) {
        q[v * 3 + size_t(a)] = pw[a][0] * s.pos[v * 3] + pw[a][1] * s.pos[v * 3 + 1] + pw[a][2] * s.pos[v * 3 + 2] +
                               pw[a][3];
      }
    }
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      if (size_t(s.idx[t]) >= nv || size_t(s.idx[t + 1]) >= nv || size_t(s.idx[t + 2]) >= nv) {
        continue;
      }
      const float* A = &q[size_t(s.idx[t]) * 3];
      const float* B = &q[size_t(s.idx[t + 1]) * 3];
      const float* C = &q[size_t(s.idx[t + 2]) * 3];
      auto len = [](const float* p, const float* r) {
        return std::sqrt((p[0] - r[0]) * (p[0] - r[0]) + (p[1] - r[1]) * (p[1] - r[1]) + (p[2] - r[2]) * (p[2] - r[2]));
      };
      const int n = std::min(200, int(std::fmax(len(A, B), std::fmax(len(B, C), len(C, A))) / 5.0f) + 1);
      for (int i = 0; i <= n; i++) {
        for (int k = 0; k <= n - i; k++) {
          const float u = float(i) / float(n), v = float(k) / float(n), wgt = 1.0f - u - v;
          g.add(wgt * A[0] + u * B[0] + v * C[0], wgt * A[1] + u * B[1] + v * C[1], wgt * A[2] + u * B[2] + v * C[2]);
        }
      }
    }
  }
}

// the share of a box's x/z footprint (up to 8 x 8 points) where the room's triangles stand within its height
float partGridCover(const PartGrid& g, const float* lo, const float* hi) {
  const float l = std::fmax(hi[0] - lo[0], std::fmax(hi[1] - lo[1], hi[2] - lo[2]));
  const float pad = std::fmax(4.0f, 0.1f * l);
  const int nx = std::clamp(int((hi[0] - lo[0]) / 5.0f) + 1, 1, 8);
  const int nz = std::clamp(int((hi[2] - lo[2]) / 5.0f) + 1, 1, 8);
  int hit = 0;
  for (int i = 0; i < nx; i++) {
    for (int k = 0; k < nz; k++) {
      const float x = lo[0] + (float(i) + 0.5f) * (hi[0] - lo[0]) / float(nx);
      const float z = lo[2] + (float(k) + 0.5f) * (hi[2] - lo[2]) / float(nz);
      hit += g.any(x, z, lo[1] - pad, hi[1] + pad) ? 1 : 0;
    }
  }
  return float(hit) / float(nx * nz);
}

// a placed remake record drawn where it stands (no GameCube part leads it, not left out), with its box
struct PartRec {
  size_t i;
  ClaimBox cb;
};
std::vector<PartRec> partRecsDrawn(Mtx room0, const char* tex) {
  std::vector<PartRec> out;
  for (size_t i = 0; i < sDispos.size(); i++) {
    const Dispos& d = sDispos[i];
    if (d.gcLed || d.stateHidden || (d.scripted && !d.followed)) {
      continue;
    }
    Model* m = modelFor(d.model, tex, true);
    if (m == nullptr) {
      continue;
    }
    PartRec r{i, {}};
    recordBox(d, *m, room0, r.cb);
    out.push_back(std::move(r));
  }
  return out;
}

// the sweep's last step: kept (sweepPair's Kept: name, lo, hi, see, listed, by, shown) and taken as it left them
template <class K>
void partMatch(std::vector<K>& kept, std::vector<bool>& taken, Mtx room0, const char* tex, int& nCover) {
  if (!partMatchOn(nullptr) || sRoom == nullptr) {
    return;
  }
  const char* room = sRoom->map;
  PartGrid grid;
  bool gridOk = false;
  std::vector<PartRec> recs;
  bool recsOk = false;
  auto longest = [](const float* lo, const float* hi) {
    return std::fmax(hi[0] - lo[0], std::fmax(hi[1] - lo[1], hi[2] - lo[2]));
  };
  int nPair = 0, nFold = 0, nGone = 0, nKeep = 0, nHand = 0;
  auto drop = [&](size_t k) {
    taken[k] = true;
    sSweepHide.insert(kept[k].name);
    nCover++;
  };
  // follow (above): a record that already follows something, or stands hidden, is no candidate
  const bool followOn = partMatchOn("follow");
  std::set<size_t> followRecs;
  auto ledAlready = [&](size_t i) {
    if (sDispos[i].gcLed || sDispos[i].stateHidden || followRecs.count(i) != 0 ||
        groupFollowOf(sRoomName, sDispos[i].record) != nullptr) {
      return true;
    }
    for (const DoorLeaf& l : sDoorLeaves) {
      if (l.rec == i) {
        return true;
      }
    }
    return false;
  };
  auto under = [](const std::string& part, const std::string& joint) {
    if (part == joint) {
      return true;
    }
    for (int up = 1; up < 32; up++) {
      const char* n = portRemake3dMapPartUp(part.c_str(), up);
      if (n == nullptr) {
        return false;
      }
      if (joint == n) {
        return true;
      }
    }
    return false;
  };
  auto needed = [&](const K& kp) {
    return partMoved(room, kp.name) || portRemakePartAnimated(kp.name.c_str()) || kp.shown == 0;
  };
  int nFollow = 0;
  // the record follows the joint as a group follow (remake_3d.cpp's: its root bones on the joint's motion from rest,
  // hidden while all under it is); every drawing part under the joint is left out, the kept ones taken
  auto follow = [&](size_t rec, const std::string& joint, const char* how) {
    Model* m = modelFor(sDispos[rec].model, tex, true);
    Mtx w, rest;
    const char* part = nullptr;
    if (m == nullptr || portRemake3dMapGroupRest(joint.c_str(), -1, &part, w, rest) < 0) {
      return false;
    }
    int parts = 0, boxed = 0;
    float glo[3] = {}, ghi[3] = {}; // the joint's drawing parts' box at rest
    for (int i = 0;; i++) {
      portRemake3dMapGroupRest(joint.c_str(), i, &part, w, rest);
      if (part == nullptr) {
        break;
      }
      sDoorHide.insert(part);
      parts++;
      Mtx pw, pr;
      float plo[3], phi[3];
      int see = 0;
      if (quietPartRest(part, pw, pr, plo, phi, &see) >= 0) {
        for (int c = 0; c < 3; c++) {
          glo[c] = boxed == 0 ? plo[c] : std::fmin(glo[c], plo[c]);
          ghi[c] = boxed == 0 ? phi[c] : std::fmax(ghi[c], phi[c]);
        }
        boxed++;
      }
    }
    // the record at rest (posed, placed) and how far the remake placed it from the joint: its box middle less the
    // joint's parts' (gor_04's airship stands 55 right of hikousen and 50 farther back). A turn of the joint turns the
    // record about the joint's pivot moved as far (DoorLeaf::shift), not about the GameCube's: the return scene turns
    // hikousen 180 about y, which swung the airship round the GameCube's middle
    std::vector<std::array<float, 12>> rw;
    Mtx place;
    {
      Pose pose;
      poseEval(*m, nullptr, 0, pose, rw);
      const Dispos& d = sDispos[rec];
      const float one[3] = {1.0f, 1.0f, 1.0f};
      const float rad[3] = {d.rot[0] * 3.14159265f / 180.0f, d.rot[1] * 3.14159265f / 180.0f,
                            d.rot[2] * 3.14159265f / 180.0f};
      Mtx local;
      eulerMtx(one, rad, d.pos, local);
      PSMTXConcat(room0, local, place);
    }
    float rlo[3], rhi[3], dlt[3] = {0.0f, 0.0f, 0.0f};
    worldBox(place, m->bbMin, m->bbMax, rlo, rhi);
    for (int c = 0; c < 3 && boxed > 0; c++) {
      dlt[c] = 0.5f * (rlo[c] + rhi[c] - glo[c] - ghi[c]);
    }
    for (size_t b = 0; b < m->bones.size(); b++) {
      if (m->bones[b].parent < 0) {
        DoorLeaf l{rec, int(b), joint, 0, true};
        std::memcpy(l.shift, dlt, sizeof(dlt));
        sDoorLeaves.push_back(l);
      }
    }
    // a joint under it the scripts move on their own (gor_04's gondora_1, lowered on its ropes from hikousen for the
    // ride): the record's Sync piece alike it, the joint's box taken by the same offset (longest sides within 2x,
    // middles within half the longer, 60% of the boxes' union shared), follows that joint, nested (doorApply: a leaf
    // under another takes its own part's motion, which holds the outer one's), about its pivot moved as far. With none
    // alike it goes with the group, logged. $TTYD_REMAKE_FOLLOWSUB=0: none follow on their own
    static const bool subOff = envOff("TTYD_REMAKE_FOLLOWSUB");
    for (const PartMove* pm = kPartMoves; !subOff && pm->room != nullptr; pm++) {
      if (std::strcmp(pm->room, room) != 0 || joint == pm->part || !under(pm->part, joint)) {
        continue;
      }
      float jlo[3] = {}, jhi[3] = {};
      int n = 0;
      for (int i = 0;; i++) {
        portRemake3dMapGroupRest(pm->part, i, &part, w, rest);
        if (part == nullptr) {
          break;
        }
        Mtx pw, pr;
        float plo[3], phi[3];
        int see = 0;
        if (quietPartRest(part, pw, pr, plo, phi, &see) >= 0) {
          for (int c = 0; c < 3; c++) {
            jlo[c] = n == 0 ? plo[c] : std::fmin(jlo[c], plo[c]);
            jhi[c] = n == 0 ? phi[c] : std::fmax(jhi[c], phi[c]);
          }
          n++;
        }
      }
      if (n == 0) {
        continue;
      }
      for (int k = 0; k < 3; k++) {
        jlo[k] += dlt[k];
        jhi[k] += dlt[k];
      }
      const float jl = longest(jlo, jhi);
      int bestBone = -1;
      float bestShare = 0.0f;
      std::map<size_t, float> alike; // the pieces alike it, by bone
      for (size_t sb = 0; sb < m->bones.size(); sb++) {
        if (m->bones[sb].name.rfind("Sync_", 0) != 0) {
          continue;
        }
        float lo[3] = {}, hi[3] = {};
        bool any = false;
        for (const Shape& s : m->shapes) {
          if (s.skin >= 2 || size_t(s.bone) >= rw.size() || !boneUnder(*m, s.bone, int(sb))) {
            continue;
          }
          Mtx bw, pw;
          std::memcpy(bw, rw[size_t(s.bone)].data(), sizeof(Mtx));
          PSMTXConcat(place, bw, pw);
          float slo[3], shi[3];
          worldBox(pw, s.lo, s.hi, slo, shi);
          for (int c = 0; c < 3; c++) {
            lo[c] = any ? std::fmin(lo[c], slo[c]) : slo[c];
            hi[c] = any ? std::fmax(hi[c], shi[c]) : shi[c];
          }
          any = true;
        }
        const float bl = any ? longest(lo, hi) : 0.0f;
        if (any) { // (each piece against the joint, for the run's log: the pair's numbers)
          RLOG("partmatch %s: %s (%.0f %.0f %.0f .. %.0f %.0f %.0f) vs %s piece %s (%.0f %.0f %.0f .. %.0f %.0f %.0f)",
               room, pm->part, jlo[0], jlo[1], jlo[2], jhi[0], jhi[1], jhi[2], RK(sDispos[rec].record),
               RK(m->bones[sb].name), lo[0], lo[1], lo[2], hi[0], hi[1], hi[2]);
        }
        if (bl <= 0.0f || jl <= 0.0f || bl > 2.0f * jl || jl > 2.0f * bl) {
          continue;
        }
        float d2 = 0.0f;
        for (int c = 0; c < 3; c++) {
          const float dc = 0.5f * (lo[c] + hi[c] - jlo[c] - jhi[c]);
          d2 += dc * dc;
        }
        // (overlap over the union: the share of the smaller box took the whole airship for its gondola, the gondola
        // inside it. An axis where either box is flat, under 4 thick, only has to touch within 4: the GameCube's
        // gondola is a flat card)
        float in = 1.0f, va = 1.0f, vb = 1.0f;
        for (int c = 0; c < 3; c++) {
          const float ea = hi[c] - lo[c], eb = jhi[c] - jlo[c];
          const float ov = std::fmin(hi[c], jhi[c]) - std::fmax(lo[c], jlo[c]);
          if (std::fmin(ea, eb) < 4.0f) {
            in = ov < -4.0f ? 0.0f : in;
            continue;
          }
          in *= std::fmax(ov, 0.0f);
          va *= ea;
          vb *= eb;
        }
        const float sh = in / (va + vb - in);
        if (std::sqrt(d2) < 0.5f * std::fmax(bl, jl) && sh >= 0.6f) {
          alike[sb] = sh;
          if (sh > bestShare) {
            bestShare = sh;
            bestBone = int(sb);
          }
        }
      }
      // (a piece alike it inside another alike one: the outer, which carries it: gor_04's rope matched the gondola a
      // little better than the gondola with its rope, and alone the car would have stayed up)
      for (int up = bestBone >= 0 ? m->bones[size_t(bestBone)].parent : -1; up >= 0; up = m->bones[size_t(up)].parent) {
        if (const auto a = alike.find(size_t(up)); a != alike.end()) {
          bestBone = up;
          bestShare = a->second;
        }
      }
      if (bestBone >= 0) {
        DoorLeaf l{rec, bestBone, pm->part, 0, true};
        std::memcpy(l.shift, dlt, sizeof(dlt));
        sDoorLeaves.push_back(l);
        RLOG("partmatch %s: the remake's %s piece %s follows %s on its own (boxes %.0f%% of their union shared)", room,
             RK(sDispos[rec].record), RK(m->bones[size_t(bestBone)].name), pm->part, 100.0f * bestShare);
      } else {
        RLOG("partmatch %s: %s moves on its own under %s; no piece of the remake's %s like it: left out with it",
             room, pm->part, joint.c_str(), RK(sDispos[rec].record));
      }
    }
    int nk = 0;
    for (size_t k = 0; k < kept.size(); k++) {
      if (!taken[k] && under(kept[k].name, joint)) {
        taken[k] = true;
        nk++;
      }
    }
    followRecs.insert(rec);
    nFollow++;
    RLOG("partmatch %s: the remake's %s follows %s (%s): its %d drawing parts left out (%d kept)", room,
         RK(sDispos[rec].record), joint.c_str(), how, parts, nk);
    bridgePart(joint, "rec:" + sDispos[rec].record, PORT_RB_POSITION);
    return true;
  };
  // by the reviewed rules: for each part the game needs, the highest joint from it up to its keep-list joint (not the
  // map's top two levels: whole-map root groups) that a "rec:" rule names a free record for
  if (followOn && partMatchOn("hand")) {
    std::map<std::string, size_t> want; // joint -> record
    for (size_t k = 0; k < kept.size(); k++) {
      const K& kp = kept[k];
      if (taken[k] || !kp.listed || !needed(kp)) {
        continue;
      }
      std::string best;
      size_t bestRec = 0;
      for (int up = 0; up < 32; up++) {
        const char* j = up == 0 ? kp.name.c_str() : portRemake3dMapPartUp(kp.name.c_str(), up);
        if (j == nullptr || portRemake3dMapPartUp(j, 2) == nullptr) {
          break;
        }
        const PartRule* r = partRule(room, j);
        if (r != nullptr && std::strncmp(r->value, "rec:", 4) == 0) {
          const char* name = rtNameOf(r->value + 4);
          for (size_t i = 0; i < sDispos.size(); i++) {
            if (rtNameEq(name, sDispos[i].record.c_str()) && !ledAlready(i)) {
              best = j;
              bestRec = i;
              break;
            }
          }
        }
        if (kp.by == j) {
          break;
        }
      }
      if (!best.empty()) {
        want.emplace(best, bestRec);
      }
    }
    // a record several joints want: the one above all the others, else none (one record, several unrelated parts)
    std::map<size_t, std::vector<std::string>> byRec;
    for (const auto& [j, r] : want) {
      byRec[r].push_back(j);
    }
    for (const auto& [r, js] : byRec) {
      std::string top;
      for (const std::string& j : js) {
        bool above = true;
        for (const std::string& o : js) {
          above = above && under(o, j);
        }
        if (above) {
          top = j;
        }
      }
      if (top.empty()) {
        RLOG("partmatch %s: the remake's %s stands for %zu joints, none above the others (%s, ...): no follow", room,
             RK(sDispos[r].record), js.size(), js[0].c_str());
        continue;
      }
      follow(r, top, "hand");
    }
  }
  for (size_t k = 0; k < kept.size(); k++) {
    K& kp = kept[k];
    if (taken[k] || !kp.listed) {
      continue; // (a part kept inside a claimed record or a house: their own rules)
    }
    // the reviewed rules first (the part itself, else the keep-list group that keeps it)
    const PartRule* hr = partMatchOn("hand") ? partRule(room, kp.name) : nullptr;
    // (a group's rule reaches the parts under it only for a group below the map's top two levels: writer D folds
    // whole-map root groups, gor_01's S, to @room, which must not take every kept part of the room with them; those
    // parts go through the box rules below like any other)
    if (hr == nullptr && partMatchOn("hand") && kp.by != kp.name &&
        portRemake3dMapPartUp(kp.by.c_str(), 2) != nullptr) {
      hr = partRule(room, kp.by);
    }
    if (hr != nullptr) {
      const std::string v = hr->value;
      if (v == "@kept") {
        nKeep++;
        RLOG("partmatch %s: %s kept (hand: %s)", room, kp.name.c_str(), hr->why);
        continue;
      }
      if (v == "@hidden" || v == "@room" || !partMoved(room, kp.name)) {
        drop(k);
        nHand++;
        RLOG("partmatch %s: %s left out (hand %s: %s)", room, kp.name.c_str(), hr->value, hr->why);
        bridgePart(kp.name, rtNameOf(hr->value), hr->conf); // (the rule's record or bone is a key: its name)
        continue;
      }
      RLOG("partmatch %s: %s kept (hand %s, but the scripts move it)", room, kp.name.c_str(), hr->value);
    }
    // what the game needs it for
    std::string need;
    if (partMoved(room, kp.name)) {
      need = "the scripts move it";
    } else if (portRemakePartAnimated(kp.name.c_str())) {
      need = "a map animation moves it";
    } else if (kp.shown == 0) {
      need = "hidden at load (a script shows it later)";
    }
    // pair: a drawn record that is this part
    if (partMatchOn("pair")) {
      if (!recsOk) {
        recs = partRecsDrawn(room0, tex);
        recsOk = true;
      }
      const PartRec* best = nullptr;
      float bestShare = 0.0f;
      for (const PartRec& r : recs) {
        const float la = longest(r.cb.lo, r.cb.hi), lb = longest(kp.lo, kp.hi);
        if (la <= 0.0f || lb <= 0.0f || la > 2.0f * lb || lb > 2.0f * la) {
          continue;
        }
        float d2 = 0.0f;
        for (int c = 0; c < 3; c++) {
          const float dc = 0.5f * (r.cb.lo[c] + r.cb.hi[c]) - 0.5f * (kp.lo[c] + kp.hi[c]);
          d2 += dc * dc;
        }
        if (std::sqrt(d2) >= 0.5f * std::fmax(la, lb)) {
          continue;
        }
        const float sh = boxShare(r.cb.lo, r.cb.hi, kp.lo, kp.hi);
        if (sh >= 0.3f && sh > bestShare) {
          bestShare = sh;
          best = &r;
        }
      }
      if (best != nullptr && need.empty()) {
        drop(k);
        nPair++;
        const std::string& rec = sDispos[best->i].record;
        RLOG("partmatch %s: %s left out (pair: the remake's %s stands there, boxes %.0f%% shared)", room,
             kp.name.c_str(), rec.c_str(), 100.0f * bestShare);
        bridgePart(kp.name, "rec:" + rec, PORT_RB_POSITION);
        continue;
      }
      // (not a house: a whole house following one small part of it hid with that part. gor_01's HouseBRDN followed
      // polySurface926_q00577, a prop inside the GameCube's house hidden at load, so the house never drew and the black
      // cover under it showed behind the Toad (Thor playtest 3). A house shows and hides by its own door and inside
      // rules. $TTYD_REMAKE_HOUSEFOLLOW=1: it follows, as before)
      static const bool houseFollow = envOn("TTYD_REMAKE_HOUSEFOLLOW");
      const bool houseRec = best != nullptr && !houseFollow && houseRecord(sDispos[best->i].record);
      if (houseRec) {
        RLOG("partmatch %s: %s kept (%s; the remake's house %s stands there and keeps its own rules)", room,
             kp.name.c_str(), need.c_str(), sDispos[best->i].record.c_str());
        nKeep++;
        continue;
      }
      if (best != nullptr && followOn && !ledAlready(best->i) && follow(best->i, kp.name, need.c_str())) {
        continue; // (follow: the record moves, shows and hides as the part; the part left out)
      }
      if (best != nullptr) {
        RLOG("partmatch %s: %s kept (%s; the remake's %s stands there)", room, kp.name.c_str(), need.c_str(),
             sDispos[best->i].record.c_str());
        nKeep++;
        continue;
      }
    }
    // folded: the room's triangles over its footprint
    if (partMatchOn("folded")) {
      if (!gridOk) {
        partGridBuild(grid, room0);
        gridOk = true;
      }
      const float cv = partGridCover(grid, kp.lo, kp.hi);
      if (cv >= 0.5f && need.empty()) {
        drop(k);
        if (kp.see != 0) {
          sSweepSee[kp.name] = kp.see;
        }
        nFold++;
        RLOG("partmatch %s: %s left out (folded: the remake room's triangles stand over %.0f%% of it)", room,
             kp.name.c_str(), 100.0f * cv);
        bridgePart(kp.name, "@room", PORT_RB_POSITION);
        continue;
      }
      if (cv >= 0.5f) {
        RLOG("partmatch %s: %s kept (%s; the remake room covers %.0f%% of it)", room, kp.name.c_str(), need.c_str(),
             100.0f * cv);
        nKeep++;
        continue;
      }
    }
    // gone, unless the game needs it
    if (need.empty()) {
      const int walk = portRemakePartWalkable(kp.name.c_str(), kp.lo, kp.hi);
      if (walk != 0) {
        need = walk == 2 ? "GameCube collision of its own" : "Mario stands on its GameCube collision";
      }
    }
    if (need.empty() && partMatchOn("gone")) {
      drop(k);
      nGone++;
      RLOG("partmatch %s: %s left out (gone: nothing of the remake's there)", room, kp.name.c_str());
      bridgePart(kp.name, "@hidden", PORT_RB_POSITION);
      continue;
    }
    nKeep++;
    RLOG("partmatch %s: %s kept (%s; nothing of the remake's there)", room, kp.name.c_str(),
         need.empty() ? "gone step off" : need.c_str());
  }
  RLOG("partmatch %s: %d hand, %d pair, %d folded, %d gone, %d kept, %d follow", room, nHand, nPair, nFold, nGone,
       nKeep, nFollow);

  // support: an object on a part the sweep left out, with nothing of the remake's under its base
  if (!partMatchOn("support")) {
    return;
  }
  if (!gridOk) {
    partGridBuild(grid, room0);
    gridOk = true;
  }
  if (!recsOk) {
    recs = partRecsDrawn(room0, tex);
    recsOk = true;
  }
  struct Box {
    std::string name;
    float lo[3], hi[3];
    int shown;
  };
  std::vector<Box> parts; // every drawing GameCube part (asked as the sweep's "all")
  sSweepAskAll = true;
  for (int i = 0;; i++) {
    const char* name = portRemake3dMapPartName(i);
    if (name == nullptr) {
      break;
    }
    Box b{name, {}, {}, 0};
    Mtx w, rest;
    int see = 0;
    b.shown = quietPartRest(name, w, rest, b.lo, b.hi, &see);
    if (b.shown >= 0) {
      parts.push_back(b);
    }
  }
  sSweepAskAll = false;
  int nObj = 0, nBack = 0, nFloat = 0;
  const char* oname = nullptr;
  float base[3];
  for (int i = 0; portRemakeSupportObject(i, &oname, base); i++) {
    nObj++;
    auto under = [&](const float* lo, const float* hi) {
      return base[0] >= lo[0] - 2.0f && base[0] <= hi[0] + 2.0f && base[2] >= lo[2] - 2.0f && base[2] <= hi[2] + 2.0f &&
             hi[1] >= base[1] - 6.0f && hi[1] <= base[1] + 2.0f;
    };
    // drawn under it: a GameCube part still drawn, the room's triangles, a drawn record's shapes
    bool held = grid.any(base[0], base[2], base[1] - 6.0f, base[1] + 2.0f);
    std::vector<const Box*> out; // the GameCube parts under it the sweep left out
    for (const Box& b : parts) {
      if (!under(b.lo, b.hi) || b.shown == 0) {
        continue;
      }
      if (sSweepHide.count(b.name) != 0 || sDoorHide.count(b.name) != 0) {
        out.push_back(&b);
      } else if (portRemake3dRoomSkip(b.name.c_str()) == 0) {
        held = true;
      }
    }
    for (size_t r = 0; !held && r < recs.size(); r++) {
      const ClaimBox& cb = recs[r].cb;
      if (cb.shapes.empty()) {
        held = under(cb.lo, cb.hi);
      }
      for (const auto& s : cb.shapes) {
        held = held || under(s.data(), s.data() + 3);
      }
    }
    if (held) {
      continue;
    }
    if (out.empty()) {
      nFloat++;
      RLOG("partmatch %s: support %s at %.0f %.0f %.0f: nothing under it (GameCube or remake)", room, oname, base[0],
           base[1], base[2]);
      continue;
    }
    for (const Box* b : out) {
      if (sSweepHide.erase(b->name) != 0) {
        nBack++;
        RLOG("partmatch %s: support %s stands on %s: drawn again (nothing of the remake's under it)", room, oname,
             b->name.c_str());
        bridgePart(b->name, "@kept", PORT_RB_NOEQUIV);
      } else {
        // (a remake leaf follows it, door follow: the leaf hides and shows with the part; left for mapping)
        RLOG("partmatch %s: support %s stands on %s, which a remake leaf follows (not drawn under it)", room, oname,
             b->name.c_str());
      }
    }
  }
  RLOG("partmatch %s: support: %d objects, %d parts drawn again, %d with nothing under them", room, nObj, nBack,
       nFloat);
}
