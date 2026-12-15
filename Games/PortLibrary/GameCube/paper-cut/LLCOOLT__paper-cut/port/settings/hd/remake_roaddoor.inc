/* Remake maps: the room's exits against the remake's drawing (included in remake_3d.cpp before disposDraw). The
 * GameCube's collision and exits stay as they are; the remake's drawing gives way where the GameCube walks out.
 *
 * ROAD DOORS. An exit the GameCube walks out of (a road: no door, no press) that the remake made a door (its link
 * table's kind ドア names a placed door record for that entrance, sLinkDoors). The remake opens its door when the
 * player presses at it (maplink LinkDoor's Check_Door); the GameCube's road has no such press, and its door
 * entrances' animations are what the door follow pairs leaves with (portRemake3dBeroDoorParts answers -2 for a road),
 * so the record stood shut and Mario walked through the closed door (tik_15's w_bero_2 and tik_18's e_bero_2,
 * the remake's ways to its tik_22, iPhone playtest rm4). Here such a door opens by itself (its own C1_Open_C<n> clip)
 * while Mario is near the exit, stands open when he came in by it, and shuts again (C<n>_Close_C1) once he has walked
 * away. $TTYD_REMAKE_ROADDOORS=0: shut always (the old way).
 *
 * EXIT CLEARANCE. A placed record standing across a GameCube road's walk out (Mario's knee to head, see the walk
 * below) that nothing on the GameCube's side leads (not a door the follow pairs or a road door, not following a kept
 * GameCube part, not a house, not a room-sized backdrop or sea) is the remake's own state of a way the GameCube has
 * open: tik_15's paper wall over the door to tik_22 (Mobj_FloatPaperE, which the remake's partner blows away; the
 * GameCube's road there is open from the start). It is left out for the room, once, as soon as the GameCube's
 * collision is in (behind the room's fade in). $TTYD_REMAKE_EXITCLEAR=0: drawn (the old way).
 *
 * EXIT CUT. A GameCube road whose walk out the remake's ROOM MESH itself seems to close. Looked at once a room, as
 * soon as the GameCube's collision is in and the floor and wall fits are done (behind the room's fade in):
 *  - the remake's own opening there (a doorway-high soffit over the way and a side beside it, or most of Mario's rays
 *    through the room's faces): its back is the remake's design (dou_01's lit passage, dou_10's north
 *    arch), left as it is; the door check calls it a doorway;
 *  - a face of one of the room's story groups (a bone named Evt...: dou_09's cracked rock by w_bero, under its bomb
 *    group): the story opens it, the room's state rows decide it, never cut;
 *  - else a wall: logged, and with $TTYD_REMAKE_EXITCUT=1 cut out of the room's drawing: the faces inside a box along
 *    the walk (from the wall Mario meets to 40 past the exit's middle; as wide and high as the remake's opening or
 *    the GameCube's own way there, 18..60 to either side and 50..110 high) clipped away (the faces crossing its sides
 *    split, the parts outside kept, so the edge is straight), and the box drawn as a black recess (floor, sides, top
 *    and back) as the GameCube's dark arches read; nothing new painted. Off by default: each of the 11-30 door
 *    check's walls turned out to be one of the cases above or the floor below, so a cut is looked at before it ships.
 * A cut is put back before the next room's bends (bendSetup) and forgotten with the room model (bendForget); its
 * recess draws while any shape it cut is shown. $TTYD_REMAKE_EXITCUT=0: none of this (the walls as drawn, the door
 * check without exit cut's verdicts).
 * An exit's GameCube floor is the one under its middle, found from 40 over it; a floor more than 20 over the exit's
 * own middle is a roof or an arch's top over it (dou_03/10/12's west ways, gon_02's w_bero2, tik_00's arches), and
 * the floor under the middle (or 30 back along the walk) is taken instead: those exits' walks had been tested at the
 * arch's top, through the remake's wall above its own opening.
 *
 * DOOR CHECK (a test gate; $TTYD_REMAKE_DOORCHECK=1 or $TTYD_REMAKE_ROOMS_DEV=1). Once a room, a second after the
 * doors pair: each exit of the GameCube's entrance table (portRemake3dExit) against what the remake draws there (the
 * room's shown opaque shapes and the placed records at rest, less those the clearance left out):
 *  - a road or a door (an octant to walk): Mario's walk out of it, from 30 units inside its hit's middle to 30
 *    beyond, at his knee, waist and head (+10, +25, +40 over the GameCube floor) and 8 units to either side; a face
 *    crossing most of those rays is what Mario walks into. A record the road doors open, or a door record the door
 *    follow swings with the GameCube's door, is a door ("opens"); for a GameCube road anything else (the room's wall, a
 *    record that never opens) is BLOCKED, unless the room's face Mario meets lies 6 or more deeper than the room's wall
 *    beside the way (waist rays 32 and 48 to either side): a doorway set into the wall with its back drawn dark
 *    ("doorway"); so is the remake's own opening exit cut left as it is, and the exit cut's dark recess. A face of
 *    one of the room's story groups (a bone named Evt...: a wall the story opens) is "closed by a story piece": the
 *    room's state rows decide it, not the drawing, so not a fail (look at the states when the GameCube's exit is
 *    open there). A GameCube door is one Mario stops at and the game opens: something drawn
 *    there is its door ("drawn"; the swing is the door follow's, with its own log lines), never a fail.
 *  - a pipe going down: whose pipe is drawn there (the first face down its middle; a pipe model's own dark inside
 *    disc is a face too, so a "lid" can't be told from it by geometry: never a fail; hei_07's and moo_02's pop-up
 *    pipes tripped a lid test).
 * Log lines "doorcheck <room>: <exit> <kind> ... clear|opens|BLOCKED by <what> ..." and "doorcheck <room>: N exits,
 * K blocked"; tools/port/remake_gates.py's "exit" gate fails a row on a BLOCKED line. */
namespace exitgeo {

struct Tri {
  float p[3][3];
  int owner; // -1 the room, else an index into sDispos
  int bone;  // the shape's bone in its model (for the log)
};

struct Exit {
  std::string name, next;
  int kind = 0, dir = 0, live = 0;
  float at[3] = {0, 0, 0}, r = 0;
  float floor = -1e9f; // the GameCube floor under its middle (-1e9: none)
};

// segment o + t*d (t in 0..1) against a triangle: t, or -1
float segTri(const float o[3], const float d[3], const Tri& t) {
  const float e1[3] = {t.p[1][0] - t.p[0][0], t.p[1][1] - t.p[0][1], t.p[1][2] - t.p[0][2]};
  const float e2[3] = {t.p[2][0] - t.p[0][0], t.p[2][1] - t.p[0][1], t.p[2][2] - t.p[0][2]};
  const float h[3] = {d[1] * e2[2] - d[2] * e2[1], d[2] * e2[0] - d[0] * e2[2], d[0] * e2[1] - d[1] * e2[0]};
  const float a = e1[0] * h[0] + e1[1] * h[1] + e1[2] * h[2];
  if (std::fabs(a) < 1e-9f) {
    return -1.0f;
  }
  const float f = 1.0f / a;
  const float s[3] = {o[0] - t.p[0][0], o[1] - t.p[0][1], o[2] - t.p[0][2]};
  const float u = f * (s[0] * h[0] + s[1] * h[1] + s[2] * h[2]);
  if (u < 0.0f || u > 1.0f) {
    return -1.0f;
  }
  const float q[3] = {s[1] * e1[2] - s[2] * e1[1], s[2] * e1[0] - s[0] * e1[2], s[0] * e1[1] - s[1] * e1[0]};
  const float v = f * (d[0] * q[0] + d[1] * q[1] + d[2] * q[2]);
  if (v < 0.0f || u + v > 1.0f) {
    return -1.0f;
  }
  const float tt = f * (e2[0] * q[0] + e2[1] * q[1] + e2[2] * q[2]);
  return tt >= 0.0f && tt <= 1.0f ? tt : -1.0f;
}

bool drawnMat(const Material& mt) {
  return !mt.sky && mt.blend == kOpaque && mt.cls.kind == rmc::Kind::Surface;
}

// the shapes of model m posed by world (bone matrices in its own space) and placed by place, the faces within lo..hi
// into out (all: every material but the sky's, the see-through and cut-out ones too)
void addModel(const Model& m, const std::vector<std::array<float, 12>>& world, const std::vector<bool>& vis,
              const Mtx place, int owner, const float lo[3], const float hi[3], std::vector<Tri>& out,
              bool all = false) {
  for (const Shape& s : m.shapes) {
    if (s.skin >= 2 || !s.bi.empty() || s.pos.empty() || s.idx.empty() || s.bone < 0 ||
        size_t(s.bone) >= world.size() || size_t(s.mat) >= m.mats.size() ||
        (all ? m.mats[size_t(s.mat)].sky : !drawnMat(m.mats[size_t(s.mat)]))) {
      continue;
    }
    if (size_t(s.bone) < vis.size() && !vis[size_t(s.bone)]) {
      continue;
    }
    Mtx bw, w;
    std::memcpy(bw, world[size_t(s.bone)].data(), sizeof(Mtx));
    PSMTXConcat(const_cast<float(*)[4]>(place), bw, w);
    const size_t nv = s.pos.size() / 3;
    std::vector<float> g(nv * 3);
    for (size_t v = 0; v < nv; v++) {
      const float* p = &s.pos[v * 3];
      for (int r = 0; r < 3; r++) {
        g[v * 3 + size_t(r)] = w[r][0] * p[0] + w[r][1] * p[1] + w[r][2] * p[2] + w[r][3];
      }
    }
    for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
      if (s.idx[t] >= nv || s.idx[t + 1] >= nv || s.idx[t + 2] >= nv) {
        continue;
      }
      Tri tr;
      tr.owner = owner;
      tr.bone = s.bone;
      bool inBox = true;
      float tlo[3] = {1e30f, 1e30f, 1e30f}, thi[3] = {-1e30f, -1e30f, -1e30f};
      for (int c = 0; c < 3; c++) {
        const float* p = &g[size_t(s.idx[t + size_t(c)]) * 3];
        for (int k = 0; k < 3; k++) {
          tr.p[c][k] = p[k];
          tlo[k] = std::fmin(tlo[k], p[k]);
          thi[k] = std::fmax(thi[k], p[k]);
        }
      }
      for (int k = 0; k < 3; k++) {
        inBox = inBox && thi[k] >= lo[k] && tlo[k] <= hi[k];
      }
      if (inBox) {
        out.push_back(tr);
      }
    }
  }
}

// the room's exits (portRemake3dExit) with the GameCube floor under each; false while the entrance table or the
// collision isn't in (any: at least one floor found)
bool exits(std::vector<Exit>& out, bool* any) {
  out.clear();
  *any = false;
  for (int i = 0; i < 16; i++) {
    Exit e;
    const char* nm = nullptr;
    const char* nx = nullptr;
    if (!portRemake3dExit(i, &nm, &e.kind, &e.dir, e.at, &e.r, &e.live, &nx)) {
      break;
    }
    e.name = nm != nullptr ? nm : "";
    e.next = nx != nullptr ? nx : "";
    float ox = 0, oy = 0, oz = 0, nx2 = 0, ny = 0, nz = 0, dist = 400.0f;
    if (marioHitCheck(&ox, &oy, &oz, &dist, &nx2, &ny, &nz, e.at[0], e.at[1] + 40.0f, e.at[2], 0.0f, -1.0f, 0.0f) !=
        nullptr) {
      e.floor = oy;
      *any = true;
      // (a floor well over the exit's own middle is a roof or an arch's top over it, not the ground Mario walks out
      // on: tik_00's arches stand at 120 with their tops at 148 and Mario at 0. The floor under the middle instead)
      // (its middle can stand past the walkway's edge, over nothing: then the floor 30 back along the walk, where
      // Mario starts out)
      const float ang = float(e.dir) * 45.0f * 3.14159265f / 180.0f;
      float ox2 = 0, oy2 = 0, oz2 = 0, nx3 = 0, ny2 = 0, nz2 = 0, dist2 = 400.0f;
      bool low = false;
      for (float back : {0.0f, 30.0f}) {
        dist2 = 400.0f;
        low = oy > e.at[1] + 20.0f &&
              marioHitCheck(&ox2, &oy2, &oz2, &dist2, &nx3, &ny2, &nz2, e.at[0] - back * std::sin(ang),
                            e.at[1] + 10.0f, e.at[2] + back * std::cos(ang), 0.0f, -1.0f, 0.0f) != nullptr;
        if (low || oy <= e.at[1] + 20.0f) {
          break;
        }
      }
      if (low) {
        e.floor = oy2;
        static std::set<std::string> said;
        if (said.insert(sRoomName + ":" + e.name).second) {
          RLOG("exits %s: %s: the floor under its middle %.0f (the face at %.0f over it is a roof or an arch's top)",
               sRoomName.c_str(), e.name.c_str(), oy2, oy);
        }
      } else if (oy > e.at[1] + 20.0f) {
        static std::set<std::string> said;
        if (said.insert(sRoomName + ":" + e.name).second) {
          RLOG("exits %s: %s: a face at %.0f over its middle (%.0f) and no floor under it: that face taken", sRoomName.c_str(),
               e.name.c_str(), oy, e.at[1]);
        }
      }
    }
    out.push_back(e);
  }
  return !out.empty();
}

// the box round every exit (120 units each way)
void exitBox(const std::vector<Exit>& ex, float lo[3], float hi[3]) {
  for (int k = 0; k < 3; k++) {
    lo[k] = 1e30f, hi[k] = -1e30f;
  }
  for (const Exit& e : ex) {
    for (int k = 0; k < 3; k++) {
      lo[k] = std::fmin(lo[k], e.at[k] - 120.0f);
      hi[k] = std::fmax(hi[k], e.at[k] + 120.0f);
    }
  }
}

// placed record di at rest in GameCube world (as the door pairing poses it), its faces within lo..hi into out;
// false when its model isn't in
bool addRecord(size_t di, Mtx room0, const char* tex, const float lo[3], const float hi[3], std::vector<Tri>& out,
               float boxLo[3] = nullptr, float boxHi[3] = nullptr) {
  const Dispos& d = sDispos[di];
  Model* m = modelFor(d.model, tex, true);
  if (m == nullptr) {
    return false;
  }
  Pose pose;
  std::vector<std::array<float, 12>> world;
  poseEval(*m, nullptr, 0, pose, world);
  const float one[3] = {1.0f, 1.0f, 1.0f};
  const float rad[3] = {d.rot[0] * 3.14159265f / 180.0f, d.rot[1] * 3.14159265f / 180.0f,
                        d.rot[2] * 3.14159265f / 180.0f};
  Mtx local, place;
  eulerMtx(one, rad, d.pos, local);
  PSMTXConcat(room0, local, place);
  if (boxLo != nullptr && boxHi != nullptr) {
    worldBox(place, m->bbMin, m->bbMax, boxLo, boxHi);
  }
  std::vector<bool> vis(m->bones.size(), true);
  for (size_t b = 0; b < m->bones.size(); b++) {
    vis[b] = m->bones[b].visible;
  }
  addModel(*m, world, vis, place, int(di), lo, hi, out);
  return true;
}

// Mario's walk out of road/door exit e (octant dir) against tris: 9 rays (knee, waist, head x left, middle, right),
// from 30 inside the hit's middle to 30 beyond; per ray the nearest owner (-2 none) and its distance (0..60)
struct Walk {
  int owner[9];
  int bone[9];
  float t[9];
  int hits = 0;
};
Walk walk(const Exit& e, const std::vector<Tri>& tris) {
  Walk w;
  const float ang = float(e.dir) * 45.0f * 3.14159265f / 180.0f;
  const float dx = std::sin(ang), dz = -std::cos(ang);
  const float sx = dz, sz = -dx; // (sideways)
  int r = 0;
  for (float h : {10.0f, 25.0f, 40.0f}) {
    for (float side : {-8.0f, 0.0f, 8.0f}) {
      const float o[3] = {e.at[0] - 30.0f * dx + side * sx, e.floor + h, e.at[2] - 30.0f * dz + side * sz};
      const float d[3] = {60.0f * dx, 0.0f, 60.0f * dz};
      float nearT = 2.0f;
      int who = -2, bone = -1;
      for (const Tri& t : tris) {
        const float tt = segTri(o, d, t);
        if (tt >= 0.0f && tt < nearT) {
          nearT = tt, who = t.owner, bone = t.bone;
        }
      }
      w.owner[r] = who;
      w.bone[r] = bone;
      w.t[r] = nearT * 60.0f;
      w.hits += who != -2 ? 1 : 0;
      r++;
    }
  }
  return w;
}

// the wall beside the way: the nearest face of the room (owner -1) on rays at Mario's waist 32 and 48 units to either
// side of the walk, from its start out to 90 (a doorway set into a wall: its back lies deeper than the wall's face
// beside it); 1e9 none
float besideDepth(const Exit& e, const std::vector<Tri>& tris) {
  const float ang = float(e.dir) * 45.0f * 3.14159265f / 180.0f;
  const float dx = std::sin(ang), dz = -std::cos(ang);
  const float sx = dz, sz = -dx;
  float best = 1e9f;
  for (float side : {-48.0f, -32.0f, 32.0f, 48.0f}) {
    const float o[3] = {e.at[0] - 30.0f * dx + side * sx, e.floor + 25.0f, e.at[2] - 30.0f * dz + side * sz};
    const float d[3] = {120.0f * dx, 0.0f, 120.0f * dz};
    for (const Tri& t : tris) {
      if (t.owner != -1) {
        continue;
      }
      const float tt = segTri(o, d, t);
      if (tt >= 0.0f) {
        best = std::fmin(best, tt * 120.0f);
      }
    }
  }
  return best;
}

bool walkable(const Exit& e) {
  return (e.kind == 0 || e.kind == 1) && e.dir >= 0 && e.dir < 8 && e.floor > -1e8f;
}

} // namespace exitgeo

namespace roaddoor {

struct Door {
  std::string bero, record, open, close;
  float at[3] = {0.0f, 0.0f, 0.0f};
  bool open_ = false;
};
unsigned sFor = ~0u; // the placement load (sExitGen) the list is for
bool sBuilt = false;
std::vector<Door> sDoors;
int sTries = 0;

bool off() {
  static const bool v = envOff("TTYD_REMAKE_ROADDOORS");
  return v;
}

// the GameCube exit `bero`'s kind, walk direction and middle; false: not in the room's entrance table
bool exitOf(const std::string& bero, int* kind, int* way, float at[3]) {
  for (int i = 0; i < 16; i++) {
    const char* nm = nullptr;
    const char* next = nullptr;
    int k = 0, dir = 0, live = 0;
    float r = 0.0f;
    if (!portRemake3dExit(i, &nm, &k, &dir, at, &r, &live, &next)) {
      return false;
    }
    if (nm != nullptr && bero == nm) {
      *kind = k;
      *way = dir;
      return true;
    }
  }
  return false;
}

bool isRoadDoor(const std::string& record) {
  for (const Door& d : sDoors) {
    if (d.record == record) {
      return true;
    }
  }
  return false;
}

void play(Door& d, bool open, bool atEnd) {
  d.open_ = open;
  const std::string& clip = open ? d.open : d.close;
  if (clip.empty()) {
    sRecPlay.erase(d.record);
    return;
  }
  // (held at its last frame: sRecPlay's clips not looped stop there; atEnd: as if it played long ago)
  sRecPlay[d.record] = RecPlay{clip, atEnd ? sStatFrame - 100000u : sStatFrame, false};
  RLOG("road door %s: %s %s (%s)", sRoomName.c_str(), RK(d.record), open ? "opens" : "shuts", clip.c_str());
}

// once the doors are paired (sDoorState 2; 0: a room the pairing skips): the road doors of this room, then each frame their state by Mario's place
void tick(Mtx room0, const char* tex) {
  if (sFor != sExitGen) {
    sFor = sExitGen;
    sBuilt = false;
    sDoors.clear();
    sTries = 0;
  }
  if (off() || sDoorState == 1) {
    return;
  }
  if (!sBuilt) {
    if (++sTries > 240) {
      sBuilt = true; // (the entrance table never came in for this map: no road doors)
      RLOG("road door %s: no entrance table, none", sRoomName.c_str());
      return;
    }
    std::vector<Door> found;
    for (const auto& [bero, record] : sLinkDoors) {
      const char* parts[32];
      const int n = portRemake3dBeroDoorParts(bero.c_str(), parts, 32);
      if (n == -1) {
        return; // (the entrance table isn't in yet)
      }
      int kind = -1, dir = -1;
      float at[3];
      if (n != -2 || !exitOf(bero, &kind, &dir, at) || kind != 0) {
        continue; // (a GameCube door the follow pairs, or no such exit: the remake's door stays its own)
      }
      const Dispos* rec = nullptr;
      for (const Dispos& d : sDispos) {
        rec = rec == nullptr && d.record == record ? &d : rec;
      }
      if (rec == nullptr) {
        continue;
      }
      Model* m = modelFor(rec->model, tex, true);
      if (m == nullptr) {
        return; // (still loading)
      }
      Door d;
      d.bero = bero;
      d.record = record;
      std::memcpy(d.at, at, sizeof(d.at));
      // the open clip that swings the leaf away from the room, out along the GameCube's walk (the door models have
      // one each way, #h77bd8d6953ade752 and C1_Open_C3: tik_18's door swung into the walkway on the first): each clip's last
      // frame, the drawn shapes' middles placed in the world, against the exit's middle along its walk
      const float one[3] = {1.0f, 1.0f, 1.0f};
      const float rad[3] = {rec->rot[0] * 3.14159265f / 180.0f, rec->rot[1] * 3.14159265f / 180.0f,
                            rec->rot[2] * 3.14159265f / 180.0f};
      Mtx local, place;
      eulerMtx(one, rad, rec->pos, local);
      PSMTXConcat(room0, local, place);
      const float ang = float(dir) * 45.0f * 3.14159265f / 180.0f;
      const float wx = dir >= 0 && dir < 8 ? std::sin(ang) : 0.0f, wz = dir >= 0 && dir < 8 ? -std::cos(ang) : 0.0f;
      float bestOut = -1e30f;
      for (const Anim& a : m->anims) {
        if (a.frames <= 0.0f || a.name.rfind("C1_Open_", 0) != 0) {
          continue;
        }
        Pose pose;
        std::vector<std::array<float, 12>> world;
        poseEval(*m, &a, a.frames - 1.0f, pose, world);
        float sum[3] = {0, 0, 0};
        int n = 0;
        for (const Shape& s : m->shapes) {
          if (s.bone < 0 || size_t(s.bone) >= world.size()) {
            continue;
          }
          Mtx bw, w;
          std::memcpy(bw, world[size_t(s.bone)].data(), sizeof(Mtx));
          PSMTXConcat(place, bw, w);
          const float c[3] = {0.5f * (s.lo[0] + s.hi[0]), 0.5f * (s.lo[1] + s.hi[1]), 0.5f * (s.lo[2] + s.hi[2])};
          for (int r = 0; r < 3; r++) {
            sum[r] += w[r][0] * c[0] + w[r][1] * c[1] + w[r][2] * c[2] + w[r][3];
          }
          n++;
        }
        const float out = n > 0 ? (sum[0] / float(n) - at[0]) * wx + (sum[2] / float(n) - at[2]) * wz : 0.0f;
        if (d.open.empty() || out > bestOut) {
          d.open = a.name;
          bestOut = out;
        }
      }
      if (d.open.empty()) {
        RLOG("road door %s: %s at exit %s has no open clip, left shut", sRoomName.c_str(), RK(record), bero.c_str());
        continue;
      }
      const std::string to = d.open.substr(std::strlen("C1_Open_"));
      for (const Anim& a : m->anims) {
        if (a.name == to + "_Close_C1") {
          d.close = a.name;
        }
      }
      RLOG("road door %s: %s at the GameCube road %s (%.0f %.0f %.0f): %s / %s", sRoomName.c_str(), RK(record),
           bero.c_str(), at[0], at[1], at[2], d.open.c_str(), d.close.empty() ? "-" : d.close.c_str());
      found.push_back(d);
    }
    sDoors.swap(found);
    sBuilt = true;
    const char* in = portRemake3dEntryBero();
    for (Door& d : sDoors) {
      if (in != nullptr && d.bero == in) {
        play(d, true, true); // (came in by it: it stands open, and shuts once he has walked away)
      }
    }
  }
  if (!sMarioOk) {
    return;
  }
  for (Door& d : sDoors) {
    const float dx = sMarioAt[0] - d.at[0], dz = sMarioAt[2] - d.at[2], dy = sMarioAt[1] - d.at[1];
    const float flat = std::sqrt(dx * dx + dz * dz);
    const bool near = flat < 90.0f && std::fabs(dy) < 70.0f;
    const bool far = flat > 130.0f || std::fabs(dy) > 90.0f;
    if (!d.open_ && near) {
      play(d, true, false);
    } else if (d.open_ && far) {
      play(d, false, false);
    }
  }
}

} // namespace roaddoor

namespace exitclear {

unsigned sFor = ~0u; // the placement load (sExitGen) this is for
bool sDone = false;
int sTries = 0;
std::vector<bool> sHidden; // per sDispos: left out (across a GameCube road)

bool off() {
  static const bool v = envOff("TTYD_REMAKE_EXITCLEAR");
  return v;
}

bool hidden(size_t di) { return di < sHidden.size() && sHidden[di]; }

void tick(Mtx room0, const char* tex) {
  if (sFor != sExitGen) {
    sFor = sExitGen;
    sDone = false;
    sTries = 0;
    sHidden.clear();
  }
  if (off() || sDone || sDoorState == 1 || (!roaddoor::sBuilt && !roaddoor::off())) {
    return;
  }
  std::vector<exitgeo::Exit> ex;
  bool any = false;
  if (!exitgeo::exits(ex, &any) || !any) {
    if (++sTries > 240) {
      sDone = true; // (no entrance table, or no GameCube floor under any exit: nothing to clear)
    }
    return;
  }
  sDone = true;
  sHidden.assign(sDispos.size(), false);
  std::vector<bool> led(sDispos.size(), false); // (what the GameCube's side leads: never left out here)
  for (const DoorLeaf& l : sDoorLeaves) {
    if (l.rec < led.size()) {
      led[l.rec] = true;
    }
  }
  float lo[3], hi[3];
  exitgeo::exitBox(ex, lo, hi);
  std::vector<exitgeo::Tri> tris;
  for (size_t di = 0; di < sDispos.size(); di++) {
    const Dispos& d = sDispos[di];
    if (led[di] || d.scripted || d.swept || d.followed || d.gcLed || d.stateHidden || !d.group.empty() ||
        houseRecord(d.record) || roaddoor::isRoadDoor(d.record) || d.record.rfind("Mobj_Bg", 0) == 0 ||
        d.record.rfind("Mobj_Sea", 0) == 0 || d.record.find("Sky") != std::string::npos) {
      continue;
    }
    float blo[3], bhi[3];
    const size_t before = tris.size();
    if (!exitgeo::addRecord(di, room0, tex, lo, hi, tris, blo, bhi)) {
      continue;
    }
    // (a room-sized piece, water or a backdrop, is never a way's cover)
    if (bhi[0] - blo[0] > 300.0f && bhi[2] - blo[2] > 300.0f) {
      tris.resize(before);
    }
  }
  if (tris.empty()) {
    return;
  }
  for (const exitgeo::Exit& e : ex) {
    if (e.kind != 0 || !exitgeo::walkable(e) || !e.live) {
      continue;
    }
    const exitgeo::Walk w = exitgeo::walk(e, tris);
    std::map<int, int> count;
    for (int r = 0; r < 9; r++) {
      if (w.owner[r] >= 0) {
        count[w.owner[r]]++;
      }
    }
    for (const auto& [o, n] : count) {
      if (n >= 3 || w.owner[4] == o) {
        sHidden[size_t(o)] = true;
        RLOG("exit clear %s: %s left out: it stands across the GameCube road %s to %s (%d of 9 rays)",
             sRoomName.c_str(), RK(sDispos[size_t(o)].record), e.name.c_str(), e.next.c_str(), n);
      }
    }
  }
}

} // namespace exitclear

namespace exitcut {

struct Recess {
  std::string bero, next;
  std::vector<exitgeo::Tri> tris; // GameCube world
  std::vector<uint8_t> shade;     // per vertex of tris (3 a triangle): its grey
  std::vector<int> bones;         // the room's bones whose shapes it cut (drawn while any is shown)
};
struct Saved {
  Shape* s;
  std::vector<float> pos, nrm, uv, uv1, uv2, uv3, tan;
  std::vector<uint8_t> clr;
  std::vector<uint32_t> idx;
  const float* mine; // the positions put in (a shape not ours any more is left alone)
};
unsigned sFor = ~0u; // the placement load (sExitGen) this is for
bool sDone = false;
int sTries = 0;
std::vector<Recess> sRecess;
std::vector<Saved> sSaved;
struct Open {
  std::string bero;
  float back, left, right, high; // the remake's own opening at that exit (the door check's "doorway")
};
std::vector<Open> sOpen;

bool off() {
  static const bool v = envOff("TTYD_REMAKE_EXITCUT");
  return v;
}
// (the cut itself only with $TTYD_REMAKE_EXITCUT=1: every exit the 11-30 door check named turned out to be the gate's
// own wrong floor, the remake's own opening or a story piece; a wall left to cut is logged, for a look first)
bool cutOn() {
  static const bool v = envOn("TTYD_REMAKE_EXITCUT");
  return v;
}

// (bendSetup, before the next room's bends: they put back positions of the vertex count they saved) the cut shapes
// as they were
void putBack() {
  if (!sSaved.empty()) {
    AuroraGXSync(); // (the cut arrays go: no draw of them still in flight)
  }
  for (Saved& sv : sSaved) {
    Shape& s = *sv.s;
    if (s.pos.data() != sv.mine) {
      continue;
    }
    s.pos.swap(sv.pos), s.nrm.swap(sv.nrm), s.uv.swap(sv.uv), s.uv1.swap(sv.uv1), s.uv2.swap(sv.uv2);
    s.uv3.swap(sv.uv3), s.tan.swap(sv.tan), s.clr.swap(sv.clr), s.idx.swap(sv.idx);
    s.dlDesc = -1, s.dlSize = 0, s.castSize = 0, s.bakeSize = 0, s.reflDesc = -1;
    s.giClr.clear(), s.giKey = 0;
  }
  sSaved.clear();
  sRecess.clear();
  sOpen.clear();
  // (cut again once the bends and fits are done: a room set up again with no new placement load, a practice warp or
  // a sweep's next GameCube room on the same mesh, comes through here too)
  sDone = false;
  sTries = 0;
}

// (bendForget: the room model goes) nothing to put back
void forget() {
  sSaved.clear();
  sRecess.clear();
  sOpen.clear();
  sDone = false;
  sTries = 0;
}

struct Plane {
  float n[3], d; // inside: n.p + d >= 0
};

// shape s's faces inside the box (planes, GameCube world; w its bone's matrix to the world) clipped away; the parts
// outside kept, new vertices where a face crosses a side. Returns the faces cut (0: none, the shape untouched;
// -1 too many vertices for 16-bit indices, untouched)
int clipShape(Shape& s, const Mtx w, const Plane* pw, int np) {
  const size_t nv0 = s.pos.size() / 3;
  if (nv0 == 0 || s.idx.empty() || (!s.nrm.empty() && s.nrm.size() != nv0 * 3) ||
      (!s.uv.empty() && s.uv.size() != nv0 * 2) || (!s.uv1.empty() && s.uv1.size() != nv0 * 2) ||
      (!s.uv2.empty() && s.uv2.size() != nv0 * 2) || (!s.uv3.empty() && s.uv3.size() != nv0 * 2) ||
      (!s.tan.empty() && s.tan.size() != nv0 * 4) || (!s.clr.empty() && s.clr.size() != nv0 * 4)) {
    return 0;
  }
  // the planes in the shape's own space: n.(R p + t) + d = (R^T n).p + (n.t + d)
  Plane pl[6];
  for (int i = 0; i < np; i++) {
    for (int j = 0; j < 3; j++) {
      pl[i].n[j] = pw[i].n[0] * w[0][j] + pw[i].n[1] * w[1][j] + pw[i].n[2] * w[2][j];
    }
    pl[i].d = pw[i].d + pw[i].n[0] * w[0][3] + pw[i].n[1] * w[1][3] + pw[i].n[2] * w[2][3];
  }
  auto dist = [&](const std::vector<float>& pos, uint32_t v, int i) {
    const float* p = &pos[size_t(v) * 3];
    return pl[i].n[0] * p[0] + pl[i].n[1] * p[1] + pl[i].n[2] * p[2] + pl[i].d;
  };
  // a quick pass: does any face reach inside?
  bool any = false;
  for (size_t t = 0; t + 2 < s.idx.size() && !any; t += 3) {
    bool out = false;
    for (int i = 0; i < np && !out; i++) {
      out = dist(s.pos, s.idx[t], i) < 0.0f && dist(s.pos, s.idx[t + 1], i) < 0.0f &&
            dist(s.pos, s.idx[t + 2], i) < 0.0f;
    }
    any = !out;
  }
  if (!any) {
    return 0;
  }
  Saved sv;
  sv.s = &s;
  sv.pos = s.pos, sv.nrm = s.nrm, sv.uv = s.uv, sv.uv1 = s.uv1, sv.uv2 = s.uv2, sv.uv3 = s.uv3, sv.tan = s.tan;
  sv.clr = s.clr, sv.idx = s.idx;
  // (the new arrays built apart: the ones in use stay alive in sv until putBack, so a draw in flight reads them whole)
  std::vector<float> pos = s.pos, nrm = s.nrm, uv = s.uv, uv1 = s.uv1, uv2 = s.uv2, uv3 = s.uv3, tan = s.tan;
  std::vector<uint8_t> clr = s.clr;
  std::vector<uint32_t> idx;
  idx.reserve(s.idx.size() + 64);
  auto lerpv = [](std::vector<float>& v, uint32_t a, uint32_t b, float t, size_t k) {
    if (v.empty()) {
      return;
    }
    for (size_t c = 0; c < k; c++) {
      const float x = v[size_t(a) * k + c], y = v[size_t(b) * k + c];
      v.push_back(x + (y - x) * t);
    }
  };
  auto mid = [&](uint32_t a, uint32_t b, float t) -> uint32_t {
    const uint32_t at = uint32_t(pos.size() / 3);
    lerpv(pos, a, b, t, 3);
    lerpv(nrm, a, b, t, 3);
    if (!nrm.empty()) {
      float* n = &nrm[nrm.size() - 3];
      const float l = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
      if (l > 1e-6f) {
        n[0] /= l, n[1] /= l, n[2] /= l;
      }
    }
    lerpv(uv, a, b, t, 2);
    lerpv(uv1, a, b, t, 2);
    lerpv(uv2, a, b, t, 2);
    lerpv(uv3, a, b, t, 2);
    if (!tan.empty()) {
      lerpv(tan, a, b, t, 4);
      tan.back() = tan[size_t(a) * 4 + 3];
    }
    if (!clr.empty()) {
      for (size_t c = 0; c < 4; c++) {
        const float x = clr[size_t(a) * 4 + c], y = clr[size_t(b) * 4 + c];
        clr.push_back(uint8_t(std::clamp(x + (y - x) * t, 0.0f, 255.0f) + 0.5f));
      }
    }
    return at;
  };
  auto emit = [&](const std::vector<uint32_t>& poly) {
    for (size_t k = 1; k + 1 < poly.size(); k++) {
      idx.push_back(poly[0]);
      idx.push_back(poly[k]);
      idx.push_back(poly[k + 1]);
    }
  };
  int cut = 0;
  std::vector<uint32_t> cur, in, out;
  std::vector<float> d;
  for (size_t t = 0; t + 2 < s.idx.size(); t += 3) {
    cur = {s.idx[t], s.idx[t + 1], s.idx[t + 2]};
    bool whollyOut = false;
    for (int i = 0; i < np && !whollyOut; i++) {
      whollyOut = dist(pos, cur[0], i) < 0.0f && dist(pos, cur[1], i) < 0.0f && dist(pos, cur[2], i) < 0.0f;
    }
    if (whollyOut) {
      idx.insert(idx.end(), cur.begin(), cur.end());
      continue;
    }
    // (Sutherland-Hodgman, both sides at once: each side's outside part kept, its inside part on to the next side)
    for (int i = 0; i < np && !cur.empty(); i++) {
      d.resize(cur.size());
      bool allIn = true, allOut = true;
      for (size_t k = 0; k < cur.size(); k++) {
        d[k] = dist(pos, cur[k], i);
        allIn = allIn && d[k] >= 0.0f;
        allOut = allOut && d[k] < 0.0f;
      }
      if (allIn) {
        continue;
      }
      if (allOut) {
        emit(cur);
        cur.clear();
        break;
      }
      in.clear(), out.clear();
      for (size_t k = 0; k < cur.size(); k++) {
        const size_t k2 = (k + 1) % cur.size();
        const bool aIn = d[k] >= 0.0f, bIn = d[k2] >= 0.0f;
        (aIn ? in : out).push_back(cur[k]);
        if (aIn != bIn) {
          const uint32_t m = mid(cur[k], cur[k2], d[k] / (d[k] - d[k2]));
          in.push_back(m);
          out.push_back(m);
        }
      }
      if (out.size() >= 3) {
        emit(out);
      }
      cur.swap(in);
      if (cur.size() < 3) {
        cur.clear();
      }
    }
    cut += cur.empty() ? 0 : 1; // (what is left lies inside every side: cut away)
  }
  if (cut == 0) {
    return 0;
  }
  if (pos.size() / 3 > 0xFFFF) {
    return -1; // (buildDl's indices are 16-bit)
  }
  s.pos.swap(pos), s.nrm.swap(nrm), s.uv.swap(uv), s.uv1.swap(uv1), s.uv2.swap(uv2), s.uv3.swap(uv3);
  s.tan.swap(tan), s.clr.swap(clr), s.idx.swap(idx);
  // (the swapped-out copies above are sv's twins: dropped here; sv keeps the arrays a draw in flight may read)
  sv.pos.swap(pos), sv.nrm.swap(nrm), sv.uv.swap(uv), sv.uv1.swap(uv1), sv.uv2.swap(uv2), sv.uv3.swap(uv3);
  sv.tan.swap(tan), sv.clr.swap(clr), sv.idx.swap(idx);
  sv.mine = s.pos.data();
  s.dlDesc = -1, s.dlSize = 0, s.castSize = 0, s.bakeSize = 0, s.reflDesc = -1;
  s.giClr.clear(), s.giKey = 0;
  sSaved.push_back(std::move(sv));
  return cut;
}

// the remake's own opening at exit e: just in front of the face Mario meets (near along the walk from its start), the
// faces of `all` to either side within 70 (an arch's sides) and over him within 130 (its soffit); 1e9 none. found:
// a doorway-high soffit (110 at most) and a side
struct Opening {
  float l = 1e9f, r = 1e9f, u = 1e9f;
  bool found = false;
};
Opening opening(const exitgeo::Exit& e, const std::vector<exitgeo::Tri>& all, float near) {
  auto firstHit = [&](const float o[3], const float d[3]) {
    float best = 2.0f;
    for (const exitgeo::Tri& t : all) {
      const float tt = exitgeo::segTri(o, d, t);
      best = tt >= 0.0f && tt < best ? tt : best;
    }
    const float len = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    return best <= 1.0f ? best * len : 1e9f;
  };
  const float ang = float(e.dir) * 45.0f * 3.14159265f / 180.0f;
  const float f[3] = {std::sin(ang), 0.0f, -std::cos(ang)};
  const float sd[3] = {f[2], 0.0f, -f[0]};
  const float pa = std::fmax(near - 2.0f, 0.0f) - 30.0f; // (from the exit's middle)
  const float base[3] = {e.at[0] + pa * f[0], e.floor + 25.0f, e.at[2] + pa * f[2]};
  const float toL[3] = {-70.0f * sd[0], 0.0f, -70.0f * sd[2]}, toR[3] = {70.0f * sd[0], 0.0f, 70.0f * sd[2]};
  const float low[3] = {base[0], e.floor + 10.0f, base[2]}, toUp[3] = {0.0f, 130.0f, 0.0f};
  Opening o;
  o.l = firstHit(base, toL);
  o.r = firstHit(base, toR);
  o.u = firstHit(low, toUp);
  o.found = o.u < 1e8f && o.u + 10.0f <= 110.0f && (o.l < 1e8f || o.r < 1e8f);
  return o;
}

// the story group (a bone named Evt..., the room script's state rows show or hide it) bone b hangs from, or ""
std::string storyGroup(const Model& m, int b) {
  for (int i = b, guard = 0; i >= 0 && size_t(i) < m.bones.size() && guard < 256; i = m.bones[size_t(i)].parent, guard++) {
    if (m.bones[size_t(i)].name.rfind("Evt", 0) == 0) {
      return m.bones[size_t(i)].name;
    }
  }
  return std::string();
}
bool storyPiece(const Model& m, int b) { return !storyGroup(m, b).empty(); }

// the GameCube's own way out at exit e: how far its walls stand to either side and its ceiling over the floor (Mario's
// rays at the exit's middle and 10 either way along the walk); 0 none found
void gcWay(const exitgeo::Exit& e, const float f[3], const float sd[3], float* left, float* right, float* up) {
  *left = *right = *up = 0.0f;
  for (float along : {-10.0f, 0.0f, 10.0f}) {
    const float x = e.at[0] + along * f[0], z = e.at[2] + along * f[2];
    for (int side = 0; side < 2; side++) {
      const float sg = side == 0 ? -1.0f : 1.0f;
      float ox = 0, oy = 0, oz = 0, nx = 0, ny = 0, nz = 0, dist = 90.0f;
      if (marioHitCheck(&ox, &oy, &oz, &dist, &nx, &ny, &nz, x, e.floor + 25.0f, z, sg * sd[0], 0.0f, sg * sd[2]) !=
          nullptr) {
        const float h = std::sqrt((ox - x) * (ox - x) + (oz - z) * (oz - z));
        float& o = side == 0 ? *left : *right;
        o = o == 0.0f ? h : std::fmin(o, h);
      }
    }
    float ox = 0, oy = 0, oz = 0, nx = 0, ny = 0, nz = 0, dist = 160.0f;
    if (marioHitCheck(&ox, &oy, &oz, &dist, &nx, &ny, &nz, x, e.floor + 10.0f, z, 0.0f, 1.0f, 0.0f) != nullptr) {
      const float h = oy - e.floor;
      *up = *up == 0.0f ? h : std::fmin(*up, h);
    }
  }
}

void tick(Mtx room0) {
  if (sFor != sExitGen) {
    sFor = sExitGen;
    sDone = false;
    sTries = 0;
  }
  if (off() || sDone || sDoorState == 1 || !sRoomModel || sRoom == nullptr ||
      (!roaddoor::sBuilt && !roaddoor::off()) || (!exitclear::sDone && !exitclear::off())) {
    return;
  }
  // (the floor bends and fits first: they save and put back positions of the vertex count they found)
  if (!sFloorBendRows.empty() || (autofit::on() && autofit::sArmed) || wallfit::sArmed) {
    return;
  }
  std::vector<exitgeo::Exit> ex;
  bool any = false;
  if (!exitgeo::exits(ex, &any) || !any) {
    if (++sTries > 240) {
      sDone = true;
    }
    return;
  }
  sDone = true;
  Model& m = *sRoomModel;
  float lo[3], hi[3];
  exitgeo::exitBox(ex, lo, hi);
  std::vector<exitgeo::Tri> tris;
  exitgeo::addModel(m, sRoomWorld, sRoomPose.vis, room0, -1, lo, hi, tris);
  if (tris.empty()) {
    return;
  }
  std::vector<exitgeo::Tri> all; // (every drawn face, the see-through and cut-out ones too: the opening's probes)
  exitgeo::addModel(m, sRoomWorld, sRoomPose.vis, room0, -1, lo, hi, all, true);
  for (const exitgeo::Exit& e : ex) {
    if (e.kind != 0 || !exitgeo::walkable(e)) {
      continue;
    }
    if (!e.live) {
      RLOG("exit cut %s: %s to %s: its hit is off now, left as it is", sRoomName.c_str(), e.name.c_str(), e.next.c_str());
      continue;
    }
    const exitgeo::Walk w = exitgeo::walk(e, tris);
    // (few of the room's rays crossed but its middle meets the room's face: the door check, with the records' faces
    // too, may still find it closed; only the remake's own opening is looked for then, nothing cut)
    const bool few = w.hits * 3 < 9 * 2;
    if ((few && (w.owner[4] != -1 || w.hits == 0)) || w.owner[4] != -1) {
      if (!few) {
        RLOG("exit cut %s: %s to %s: its middle meets %s, left to it", sRoomName.c_str(), e.name.c_str(),
             e.next.c_str(), w.owner[4] == -2 ? "nothing" : "a record");
      }
      continue; // (clear, or a record's: the clearance's and the road doors')
    }
    const float beside = exitgeo::besideDepth(e, tris);
    if (beside < 1e8f && w.t[4] > beside + 6.0f) {
      continue; // (a doorway set into the wall, its back dark)
    }
    if (storyPiece(m, w.bone[4])) {
      // (the face Mario meets hangs from one of the room's story groups (Evt1_BOMB_..., #h39007fe4e8b22926): a wall the
      // story opens, shown or hidden by the room script's state rows, dou_09's cracked rock before Bobbery's blast.
      // Never cut: whether it stands is the story's, not the geometry's)
      const std::string grp = storyGroup(m, w.bone[4]);
      RLOG("exit cut %s: %s to %s: its wall is a story piece (bone %s under %s), left to the room's states",
           sRoomName.c_str(), e.name.c_str(), e.next.c_str(), RK(m.bones[size_t(w.bone[4])].name), RK(grp));
      continue;
    }
    // the box: from the nearest wall face Mario meets to 40 past the exit's middle (the walk starts 30 inside it)
    // (and the nearest face of any material: a see-through or cut-out plate standing in the opening, tik_00's arches)
    float near = 1e9f;
    const exitgeo::Walk wa = exitgeo::walk(e, all);
    for (int r = 0; r < 9; r++) {
      near = w.owner[r] == -1 ? std::fmin(near, w.t[r]) : near;
      near = wa.owner[r] == -1 ? std::fmin(near, wa.t[r]) : near;
    }
    const float ang = float(e.dir) * 45.0f * 3.14159265f / 180.0f;
    const float f[3] = {std::sin(ang), 0.0f, -std::cos(ang)};
    const float sd[3] = {f[2], 0.0f, -f[0]}; // (as exitgeo::walk's sideways)
    const float P0[3] = {e.at[0] - 30.0f * f[0], e.floor, e.at[2] - 30.0f * f[2]};
    // the opening as the remake draws it (opening()); where the remake has none (a flat wall), the GameCube's own way
    // (its walls and ceiling)
    float left = 0, right = 0, up = 0;
    gcWay(e, f, sd, &left, &right, &up);
    const Opening op = opening(e, all, near);
    const float rl = op.l, rr = op.r, ru = op.u;
    if (op.found) {
      // (the remake draws an opening of its own here, a doorway-high soffit over the way and a side to it: what Mario
      // meets is its back, drawn dark or lit as the remake made it (dou_01's lit passage, dou_10's north arch).
      // Cutting it would open a hole through the remake's own design: left as it is, a doorway)
      sOpen.push_back({e.name, near, rl < 1e8f ? rl : 0.0f, rr < 1e8f ? rr : 0.0f, ru + 10.0f});
      RLOG("exit cut %s: %s to %s: the remake's own opening (sides %.0f | %.0f, %.0f high), its back %.0f from the "
           "walk's start: left as it is",
           sRoomName.c_str(), e.name.c_str(), e.next.c_str(), rl < 1e8f ? rl : 0.0f, rr < 1e8f ? rr : 0.0f, ru + 10.0f,
           near);
      continue;
    }
    if (few) {
      // (mostly open in the room's own drawing, its middle at a face behind: the remake's opening too (dou_10's
      // n_bero, a dark arch); the door check's other hits are the records')
      sOpen.push_back({e.name, near, rl < 1e8f ? rl : 0.0f, rr < 1e8f ? rr : 0.0f, ru < 1e8f ? ru + 10.0f : 0.0f});
      RLOG("exit cut %s: %s to %s: the remake's own opening (%d of 9 rays meet the room's faces; its middle %.0f from "
           "the walk's start): left as it is",
           sRoomName.c_str(), e.name.c_str(), e.next.c_str(), w.hits, w.t[4]);
      continue;
    }
    if (!cutOn()) {
      RLOG("exit cut %s: %s to %s: the room's wall %.0f from the walk's start closes the way; not cut "
           "($TTYD_REMAKE_EXITCUT=1 cuts it)",
           sRoomName.c_str(), e.name.c_str(), e.next.c_str(), near);
      continue;
    }
    const float hl = std::clamp(rl < 1e8f ? rl : left > 0.0f ? left : 40.0f, 18.0f, 60.0f);
    const float hr = std::clamp(rr < 1e8f ? rr : right > 0.0f ? right : 40.0f, 18.0f, 60.0f);
    const float top = std::clamp(ru < 1e8f ? ru + 10.0f : up > 0.0f ? up : 70.0f, 50.0f, 110.0f);
    const float f0 = near - 2.0f, f1 = std::fmax(near + 24.0f, 70.0f); // (along the walk, from its start)
    const float pf = f[0] * P0[0] + f[2] * P0[2], ps = sd[0] * P0[0] + sd[2] * P0[2];
    // (across: q = sd.p - ps from -hl, the -sd side gcWay calls left, to +hr)
    const Plane pw[6] = {
        {{f[0], 0.0f, f[2]}, -(pf + f0)},          {{-f[0], 0.0f, -f[2]}, pf + f1},
        {{sd[0], 0.0f, sd[2]}, -(ps - hl)},        {{-sd[0], 0.0f, -sd[2]}, ps + hr},
        {{0.0f, 1.0f, 0.0f}, -(e.floor - 3.0f)},   {{0.0f, -1.0f, 0.0f}, e.floor + top},
    };
    Recess rc;
    rc.bero = e.name;
    rc.next = e.next;
    int faces = 0, shapes = 0, refused = 0;
    for (Shape& s : m.shapes) {
      if (s.skin >= 2 || !s.bi.empty() || !s.lods.empty() || s.pos.empty() || s.idx.empty() || s.bone < 0 ||
          size_t(s.bone) >= sRoomWorld.size() || size_t(s.mat) >= m.mats.size() || m.mats[size_t(s.mat)].sky ||
          storyPiece(m, s.bone)) {
        continue; // (a story group's piece: the room's states decide it, never cut)
      }
      Mtx bw, wm;
      std::memcpy(bw, sRoomWorld[size_t(s.bone)].data(), sizeof(Mtx));
      PSMTXConcat(room0, bw, wm);
      const int n = clipShape(s, wm, pw, 6);
      if (n < 0) {
        refused++;
      } else if (n > 0) {
        faces += n;
        shapes++;
        RLOG("exit cut %s: %s: %d faces of %s (bone %s) cut", sRoomName.c_str(), e.name.c_str(), n, RK(s.name),
             RK(m.bones[size_t(s.bone)].name));
        if (std::find(rc.bones.begin(), rc.bones.end(), s.bone) == rc.bones.end()) {
          rc.bones.push_back(s.bone);
        }
      }
    }
    if (faces == 0) {
      RLOG("exit cut %s: %s to %s: nothing of the room inside its way (%s)", sRoomName.c_str(), e.name.c_str(),
           e.next.c_str(), refused > 0 ? "shapes too big to cut" : "the wall lies outside the box");
      continue;
    }
    // the recess: the box's floor, sides, top and back, darkest at the back (corners in the walk's frame: a along
    // it from its start, b across (+ the -sd side), y over the floor)
    auto pt = [&](float a, float b, float y, float out[3]) {
      out[0] = P0[0] + a * f[0] - b * sd[0];
      out[1] = e.floor + y;
      out[2] = P0[2] + a * f[2] - b * sd[2];
    };
    const float y0 = 0.0f; // (the GameCube floor: the recess's floor, under Mario's feet)
    // (black, as the GameCube's arches are: any grey is lifted by the light's headroom and the fog into a pale slab)
    auto shadeAt = [&](float) { return uint8_t(0); };
    auto quad = [&](const float c[4][3]) { // (corners a0 b0, a1 b0, a1 b1, a0 b1 in the frame: as given)
      static const int kTri[6] = {0, 1, 2, 0, 2, 3};
      for (int q = 0; q < 2; q++) {
        exitgeo::Tri t;
        t.owner = -3;
        t.bone = -1;
        for (int k = 0; k < 3; k++) {
          float p[3];
          pt(c[kTri[q * 3 + k]][0], c[kTri[q * 3 + k]][1], c[kTri[q * 3 + k]][2], p);
          std::memcpy(t.p[k], p, sizeof p);
          rc.shade.push_back(shadeAt(c[kTri[q * 3 + k]][0]));
        }
        rc.tris.push_back(t);
      }
    };
    const float a0 = f0 - 0.5f, a1 = f1, bl = hl, br = -hr;
    const float floorQ[4][3] = {{a0, bl, y0}, {a1, bl, y0}, {a1, br, y0}, {a0, br, y0}};
    const float leftQ[4][3] = {{a0, bl, y0}, {a1, bl, y0}, {a1, bl, top}, {a0, bl, top}};
    const float rightQ[4][3] = {{a0, br, y0}, {a1, br, y0}, {a1, br, top}, {a0, br, top}};
    const float topQ[4][3] = {{a0, bl, top}, {a1, bl, top}, {a1, br, top}, {a0, br, top}};
    const float backQ[4][3] = {{a1, bl, y0}, {a1, br, y0}, {a1, br, top}, {a1, bl, top}};
    quad(floorQ), quad(leftQ), quad(rightQ), quad(topQ), quad(backQ);
    RLOG("exit cut %s: %s to %s: the room's wall %.0f from the walk's start cut away in %d faces of %d shapes; a dark "
         "recess %.0f deep, %.0f wide (%.0f | %.0f), %.0f high (the remake's opening: %.0f | %.0f, %.0f high; the "
         "GameCube's way: walls %.0f | %.0f, ceiling %.0f)%s",
         sRoomName.c_str(), e.name.c_str(), e.next.c_str(), near, faces, shapes, f1 - f0, hl + hr, hl, hr, top,
         rl < 1e8f ? rl : 0.0f, rr < 1e8f ? rr : 0.0f, ru < 1e8f ? ru + 10.0f : 0.0f, left, right, up,
         refused > 0 ? " (some shapes too big to cut)" : "");
    sRecess.push_back(std::move(rc));
  }
}

// the remake's own opening at that exit (tick left it uncut), or null
const Open* openAt(const std::string& bero) {
  for (const Open& o : sOpen) {
    if (o.bero == bero) {
      return &o;
    }
  }
  return nullptr;
}

bool cutAt(const std::string& bero) {
  for (const Recess& r : sRecess) {
    if (r.bero == bero) {
      return true;
    }
  }
  return false;
}

// the recesses' faces for the door check (owner -3)
void addTris(std::vector<exitgeo::Tri>& out) {
  for (const Recess& r : sRecess) {
    out.insert(out.end(), r.tris.begin(), r.tris.end());
  }
}

// the recesses drawn (GameCube world, through room x room0^-1: the room's own draw place), unlit, their greys alone
void draw(Mtx room, Mtx room0, Mtx view) {
  if (sRecess.empty() || !sRoomModel) {
    return;
  }
  size_t n = 0;
  for (const Recess& r : sRecess) {
    bool shown = r.bones.empty();
    for (int b : r.bones) {
      shown = shown || size_t(b) >= sRoomPose.vis.size() || sRoomPose.vis[size_t(b)];
    }
    n += shown ? r.tris.size() : 0;
  }
  if (n == 0) {
    return;
  }
  Mtx inv0, rel, mv;
  if (!PSMTXInverse(room0, inv0)) {
    return;
  }
  PSMTXConcat(room, inv0, rel);
  PSMTXConcat(view, rel, mv);
  GXLoadPosMtxImm(mv, GX_PNMTX0);
  GXSetCurrentMtx(GX_PNMTX0);
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_CLR0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT7, GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
  GXSetNumChans(1);
  GXSetChanCtrl(GX_COLOR0A0, GX_FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
  GXSetNumTexGens(0);
  GXSetNumIndStages(0);
  GXSetNumTevStages(1);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR0A0);
  GXSetTevOp(GX_TEVSTAGE0, GX_PASSCLR);
  GXSetTevDirect(GX_TEVSTAGE0);
  GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetColorUpdate(GX_TRUE);
  GXSetAlphaUpdate(GX_TRUE);
  GXSetDstAlpha(GX_DISABLE, 0);
  GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  static const bool onTop = envOn("TTYD_REMAKE_EXITCUT_TOP"); // (tests: drawn over everything)
  GXSetZMode(GX_TRUE, onTop ? GX_ALWAYS : GX_LEQUAL, GX_TRUE);
  GXSetZCompLoc(GX_TRUE);
  GXSetCullMode(GX_CULL_NONE);
  for (const Recess& r : sRecess) {
    bool shown = r.bones.empty();
    for (int b : r.bones) {
      shown = shown || size_t(b) >= sRoomPose.vis.size() || sRoomPose.vis[size_t(b)];
    }
    if (!shown || r.tris.empty()) {
      continue;
    }
    static const bool show = envOn("TTYD_REMAKE_EXITCUT_SHOW"); // (tests: the recess magenta, to see where it lies)
    GXBegin(GX_TRIANGLES, GX_VTXFMT7, u16(r.tris.size() * 3));
    for (size_t t = 0; t < r.tris.size(); t++) {
      for (int k = 0; k < 3; k++) {
        const uint8_t g = r.shade[t * 3 + size_t(k)];
        GXPosition3f32(r.tris[t].p[k][0], r.tris[t].p[k][1], r.tris[t].p[k][2]);
        GXColor4u8(show ? 0xFF : g, show ? uint8_t(g * 4) : g, show ? 0xFF : g, 0xFF);
      }
    }
    GXEnd();
  }
}

} // namespace exitcut

void exitcutPutBack() { exitcut::putBack(); }
void exitcutForget() { exitcut::forget(); }

namespace doorcheck {

unsigned sFor = ~0u; // the placement load (sExitGen) this is for
bool sDone = false;
int sWait = 0;

bool on() {
  static const bool v = envOn("TTYD_REMAKE_DOORCHECK") || envOn("TTYD_REMAKE_ROOMS_DEV");
  return v;
}

// once a room, a second after the doors pair: every exit against the drawing (see the top of this file)
void tick(Mtx room0, const char* tex) {
  if (sFor != sExitGen) {
    sFor = sExitGen;
    sDone = false;
    sWait = 0;
  }
  if (!on() || sDone || sDoorState == 1 || !sRoomModel || sRoom == nullptr ||
      (!roaddoor::sBuilt && !roaddoor::off()) || (!exitclear::sDone && !exitclear::off()) ||
      (!exitcut::sDone && !exitcut::off())) {
    return;
  }
  if (++sWait < 30) {
    return; // (a second for the room's own scripts to set its parts: the bombed walls, the blown papers)
  }
  std::vector<exitgeo::Exit> ex;
  bool any = false;
  const bool table = exitgeo::exits(ex, &any);
  if (!table || (!any && sWait < 120)) {
    if (sWait > 240) {
      sDone = true;
      RLOG("doorcheck %s: no entrance table", sRoomName.c_str());
    }
    return;
  }
  sDone = true;
  float lo[3], hi[3];
  exitgeo::exitBox(ex, lo, hi);
  std::vector<exitgeo::Tri> tris;
  exitgeo::addModel(*sRoomModel, sRoomWorld, sRoomPose.vis, room0, -1, lo, hi, tris);
  std::vector<exitgeo::Tri> roomAll; // (the room's every shown face: the remake's own openings, exitcut::opening)
  exitgeo::addModel(*sRoomModel, sRoomWorld, sRoomPose.vis, room0, -1, lo, hi, roomAll, true);
  std::vector<bool> followed(sDispos.size(), false);
  for (const DoorLeaf& l : sDoorLeaves) {
    if (l.rec < followed.size()) {
      followed[l.rec] = true;
    }
  }
  for (size_t di = 0; di < sDispos.size(); di++) {
    const Dispos& d = sDispos[di];
    if (((d.scripted || d.swept) && !d.followed) || (d.stateHidden && !d.gcLed) || exitclear::hidden(di)) {
      continue; // (not drawn now: disposDraw's own skips)
    }
    exitgeo::addRecord(di, room0, tex, lo, hi, tris);
  }
  exitcut::addTris(tris); // (the dark recesses where the room's wall was cut: owner -3)
  auto ownerName = [&](int o) {
    return o == -3 ? std::string("the exit's dark recess")
                   : o < 0 ? std::string("the room") : "record " + logKey(sDispos[size_t(o)].record);
  };
  // the room's bone a face hangs from (the blocker's name in the log)
  auto roomBone = [&](int o, int b) {
    return o == -1 && b >= 0 && size_t(b) < sRoomModel->bones.size() ? " (bone " + logKey(sRoomModel->bones[size_t(b)].name) + ")"
                                                                     : std::string();
  };
  auto ownerDoor = [&](int o) {
    return o >= 0 && (roaddoor::isRoadDoor(sDispos[size_t(o)].record) || followed[size_t(o)]);
  };
  static const char* const kKind[] = {"road", "door", "pipe", "gate"};
  int blocked = 0, tested = 0;
  for (const exitgeo::Exit& e : ex) {
    const char* kind = e.kind >= 0 && e.kind <= 3 ? kKind[e.kind] : "none";
    if (e.floor < -1e8f) {
      RLOG("doorcheck %s: %s %s to %s: no GameCube floor under it, not tested", sRoomName.c_str(), e.name.c_str(), kind,
           e.next.c_str());
      continue;
    }
    const float fy = e.floor;
    if (exitgeo::walkable(e)) {
      tested++;
      const exitgeo::Walk w = exitgeo::walk(e, tris);
      const int best = w.owner[4];
      const float bestT = w.t[4];
      const char* cutNote = exitcut::cutAt(e.name) ? " (the room's wall cut, a dark recess drawn: exit cut)" : "";
      if (w.hits * 3 < 9 * 2 || best == -2) {
        RLOG("doorcheck %s: %s %s to %s clear (%d of 9 rays crossed)%s%s", sRoomName.c_str(), e.name.c_str(), kind,
             e.next.c_str(), w.hits, e.kind == 1 ? " (no remake door drawn: the GameCube's, if kept)" : "", cutNote);
      } else if (best == -3) {
        RLOG("doorcheck %s: %s %s to %s doorway (%s, %.0f from the walk's start)%s", sRoomName.c_str(), e.name.c_str(),
             kind, e.next.c_str(), ownerName(best).c_str(), bestT, cutNote);
      } else if (ownerDoor(best)) {
        RLOG("doorcheck %s: %s %s to %s opens (%s, %.0f from the walk's start)", sRoomName.c_str(), e.name.c_str(),
             kind, e.next.c_str(), ownerName(best).c_str(), bestT);
      } else if (const float beside = best == -1 ? exitgeo::besideDepth(e, tris) : 1e9f;
                 best == -1 && beside < 1e8f && bestT > beside + 6.0f) {
        // (the room's face Mario meets lies deeper than its wall beside the way: a doorway set into the wall, its back
        // drawn dark, as the GameCube's own exits often are)
        RLOG("doorcheck %s: %s %s to %s doorway (its back %.0f from the walk's start, the wall beside it %.0f)",
             sRoomName.c_str(), e.name.c_str(), kind, e.next.c_str(), bestT, beside);
      } else if (const exitcut::Open* op = best == -1 ? exitcut::openAt(e.name) : nullptr; op != nullptr) {
        // (the remake's own opening, a soffit over the way and a side to it: Mario meets its back, as the remake drew
        // it; exit cut leaves it as it is)
        RLOG("doorcheck %s: %s %s to %s doorway (the remake's own opening: sides %.0f | %.0f, %.0f high; its back %.0f "
             "from the walk's start)",
             sRoomName.c_str(), e.name.c_str(), kind, e.next.c_str(), op->left, op->right, op->high, bestT);
      } else if (const std::string grp = best == -1 ? exitcut::storyGroup(*sRoomModel, w.bone[4]) : std::string();
                 !grp.empty()) {
        // (a wall the story opens, one of the room's story groups: whether it stands now is the room's state rows
        // against the GameCube's flags, not the drawing's; told apart from BLOCKED so the states can be looked at)
        RLOG("doorcheck %s: %s %s to %s closed by a story piece (bone %s under %s, %.0f from the walk's start): the "
             "room's states decide it",
             sRoomName.c_str(), e.name.c_str(), kind, e.next.c_str(), RK(sRoomModel->bones[size_t(w.bone[4])].name),
             RK(grp), bestT);
      } else if (const exitcut::Opening ro = best == -1 && e.kind == 0 ? exitcut::opening(e, roomAll, bestT)
                                                                       : exitcut::Opening{};
                 ro.found) {
        // (the remake's own opening, as exit cut looks for it, here with what is shown now: a piece the room's script
        // showed after exit cut's look, dou_10's n_bero arch)
        RLOG("doorcheck %s: %s %s to %s doorway (the remake's own opening: sides %.0f | %.0f, %.0f high; its back %.0f "
             "from the walk's start)",
             sRoomName.c_str(), e.name.c_str(), kind, e.next.c_str(), ro.l < 1e8f ? ro.l : 0.0f,
             ro.r < 1e8f ? ro.r : 0.0f, ro.u + 10.0f, bestT);
      } else if (e.kind == 1) {
        // (a GameCube door: Mario stops at it and the game opens it; the drawn door there is right, and its swing is
        // the door follow's: its own log lines)
        RLOG("doorcheck %s: %s door to %s drawn (%s, %.0f from the walk's start)", sRoomName.c_str(), e.name.c_str(),
             e.next.c_str(), ownerName(best).c_str(), bestT);
      } else {
        blocked++;
        char probe[96] = "";
        if (best == -1 && e.kind == 0) {
          const exitcut::Opening ro = exitcut::opening(e, roomAll, bestT);
          std::snprintf(probe, sizeof probe, " (in front of it: sides %.0f | %.0f, over it %.0f; 0 none)",
                        ro.l < 1e8f ? ro.l : 0.0f, ro.r < 1e8f ? ro.r : 0.0f, ro.u < 1e8f ? ro.u : 0.0f);
        }
        RLOG("doorcheck %s: %s %s to %s BLOCKED by %s%s (%.0f from the walk's start, %d of 9 rays; at %.0f %.0f "
             "%.0f)%s%s%s",
             sRoomName.c_str(), e.name.c_str(), kind, e.next.c_str(), ownerName(best).c_str(),
             roomBone(best, w.bone[4]).c_str(), bestT, w.hits, e.at[0], fy, e.at[2],
             e.live ? "" : " (its hit is off now)", cutNote, probe);
      }
    } else if (e.kind == 2 && e.dir == 9) {
      // (a pipe Mario goes down: is a pipe drawn there? The first face down its middle from 60 over the floor; a pipe
      // model's own dark inside disc is that face too, so this only says whose pipe it is, never a fail)
      tested++;
      const float o[3] = {e.at[0], fy + 60.0f, e.at[2]};
      const float d[3] = {0.0f, -65.0f, 0.0f};
      float nearT = 2.0f;
      int who = -2;
      for (const exitgeo::Tri& t : tris) {
        const float tt = exitgeo::segTri(o, d, t);
        if (tt >= 0.0f && tt < nearT) {
          nearT = tt, who = t.owner;
        }
      }
      if (who == -2) {
        RLOG("doorcheck %s: %s pipe to %s: no remake pipe drawn (the GameCube's, if kept)", sRoomName.c_str(),
             e.name.c_str(), e.next.c_str());
      } else {
        RLOG("doorcheck %s: %s pipe to %s drawn (%s, %.0f over the floor)", sRoomName.c_str(), e.name.c_str(),
             e.next.c_str(), ownerName(who).c_str(), 60.0f - nearT * 65.0f);
      }
    } else {
      RLOG("doorcheck %s: %s %s to %s (direction %d): not tested", sRoomName.c_str(), e.name.c_str(), kind,
           e.next.c_str(), e.dir);
    }
  }
  RLOG("doorcheck %s: %zu exits, %d tested, %d blocked (%zu faces)", sRoomName.c_str(), ex.size(), tested, blocked,
       tris.size());
}

} // namespace doorcheck
