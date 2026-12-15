// Remake retarget (port/settings/hd/remake_retarget.h): a GameCube pose's parts driving a remake model's bones.
// Pure geometry over plain matrices and our maps; remake_3d.cpp reads the models and draws.
#include "remake_retarget.h"
#include "port/remake_names.h" // the maps' remake names are keys: resolved at each use

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>

namespace rtgt {

#include "../../src/common/remake_retarget_maps.inc"

namespace {

M34 identity() {
  M34 r{};
  r.m[0][0] = r.m[1][1] = r.m[2][2] = 1.0f;
  return r;
}

M34 fromRows(const float (*a)[4]) {
  M34 r;
  std::memcpy(r.m, a, sizeof r.m);
  return r;
}

// a turn about z by deg degrees (counter-clockwise seen from the front, +z toward the camera)
M34 rotZ(float deg) {
  const float a = deg * 3.14159265f / 180.0f, c = std::cos(a), s = std::sin(a);
  M34 r = identity();
  r.m[0][0] = c;
  r.m[0][1] = -s;
  r.m[1][0] = s;
  r.m[1][1] = c;
  return r;
}

M34 trans(float x, float y, float z) {
  M34 r = identity();
  r.m[0][3] = x;
  r.m[1][3] = y;
  r.m[2][3] = z;
  return r;
}

M34 scale(float s) {
  M34 r{};
  r.m[0][0] = r.m[1][1] = r.m[2][2] = s;
  return r;
}

// the linear part alone (translation dropped)
M34 linear(const M34& a) {
  M34 r = a;
  r.m[0][3] = r.m[1][3] = r.m[2][3] = 0.0f;
  return r;
}

void apply(const M34& a, const float p[3], float out[3]) {
  for (int i = 0; i < 3; i++) {
    out[i] = a.m[i][0] * p[0] + a.m[i][1] * p[1] + a.m[i][2] * p[2] + a.m[i][3];
  }
}

bool zero(const float (*a)[4]) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      if (a[i][j] != 0.0f) {
        return false;
      }
    }
  }
  return true;
}

// the GameCube part's change from rest (now x rest^-1, GameCube units, model space); false: no usable rest
bool delta(const GcPose& g, int i, M34& d) {
  M34 inv;
  if (!inverse(fromRows(g.rest[i]), inv)) {
    return false;
  }
  d = mul(fromRows(g.now[i]), inv);
  return true;
}

// the tests' fit for the attached model: "dx dy dz rz len" (missing: 0, and the row's length)
struct AttachFit {
  float d[3]{}, rz = 0, len = -1;
};
const AttachFit& attachFit() {
  static AttachFit f;
  static bool read = false;
  if (!read) {
    read = true;
    if (const char* e = std::getenv("TTYD_REMAKE_RETARGET_HAMMER")) {
      std::sscanf(e, "%f %f %f %f %f", &f.d[0], &f.d[1], &f.d[2], &f.rz, &f.len);
    }
  }
  return f;
}

} // namespace

M34 mul(const M34& a, const M34& b) {
  M34 r;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 4; j++) {
      r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] + a.m[i][2] * b.m[2][j] + (j == 3 ? a.m[i][3] : 0.0f);
    }
  }
  return r;
}

bool inverse(const M34& a, M34& out) {
  const float(*m)[4] = a.m;
  const float c00 = m[1][1] * m[2][2] - m[1][2] * m[2][1];
  const float c01 = m[1][2] * m[2][0] - m[1][0] * m[2][2];
  const float c02 = m[1][0] * m[2][1] - m[1][1] * m[2][0];
  const float det = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;
  if (!(std::fabs(det) > 1e-12f)) {
    return false;
  }
  const float id = 1.0f / det;
  float r[3][3];
  r[0][0] = c00 * id;
  r[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * id;
  r[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * id;
  r[1][0] = c01 * id;
  r[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * id;
  r[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * id;
  r[2][0] = c02 * id;
  r[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * id;
  r[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * id;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      out.m[i][j] = r[i][j];
    }
    out.m[i][3] = -(r[i][0] * m[0][3] + r[i][1] * m[1][3] + r[i][2] * m[2][3]);
  }
  return true;
}

bool on() {
  static const int v = [] {
    // on by default (with the remake look on, no Play-as pick keeps the GameCube body); "0" turns it off
    const char* e = std::getenv("TTYD_REMAKE_RETARGET");
    return e != nullptr && e[0] == '0' ? 0 : 1;
  }();
  return v != 0;
}

const CharMap* charFor(const char* gcFile) {
  if (gcFile == nullptr) {
    return nullptr;
  }
  for (const CharMap& c : kRetargetChars) {
    if (std::strcmp(c.gcFile, gcFile) == 0) {
      return &c;
    }
  }
  return nullptr;
}

const MoveRow* moveFor(const CharMap& c, const char* anim, bool battle) {
  if (anim == nullptr) {
    return nullptr;
  }
  const unsigned want = battle ? kBattle : kField;
  // (the stand-in plays a battle-only pack entry by its "@b" name: r62_retarget1's "M_C_3@b")
  size_t n = std::strlen(anim);
  if (n > 2 && std::strcmp(anim + n - 2, "@b") == 0) {
    n -= 2;
  }
  for (size_t i = 0; i < c.nMoves; i++) {
    if ((c.moves[i].flags & want) && std::strlen(c.moves[i].gc) == n && std::strncmp(c.moves[i].gc, anim, n) == 0) {
      return &c.moves[i];
    }
  }
  return nullptr;
}

int gcGroup(const GcPose& g, const char* name) {
  for (int i = 0; i < g.n && g.names != nullptr; i++) {
    if (g.names[i] != nullptr && std::strcmp(g.names[i], name) == 0) {
      return i;
    }
  }
  return -1;
}

bool gcShown(const GcPose& g, int i) { return i >= 0 && i < g.n && g.now != nullptr && !zero(g.now[i]); }

bool solve(const CharMap& c, const GcPose& g, float k, const std::vector<std::string>& names,
           const std::vector<int>& parent, const std::vector<M34>& local, const std::vector<M34>& rest,
           std::vector<M34>& world) {
  const size_t nb = names.size();
  world.assign(nb, identity());
  if (g.n <= 0 || g.now == nullptr || g.rest == nullptr || parent.size() < nb || local.size() < nb ||
      rest.size() < nb) {
    return false;
  }
  const float kk = k > 0.0f ? k : 1.0f;
  auto boneIndex = [&](const char* n) -> int {
    n = rtNameOf(n);
    for (size_t i = 0; n != nullptr && i < nb; i++) {
      if (names[i] == n) {
        return int(i);
      }
    }
    return -1;
  };
  std::vector<int> rowOf(nb, -1);
  for (size_t r = 0; r < c.nParts; r++) {
    const int b = boneIndex(c.parts[r].bone);
    if (b >= 0 && rowOf[size_t(b)] < 0) {
      rowOf[size_t(b)] = int(r);
    }
  }
  // each bone after the one it hangs from: its parent (when no row poses it) or its row's anchor, which may come
  // later in the list (PCH's hands come before its shoulders). state: 0 not yet, 1 under way (a loop: no anchor), 2
  // done
  std::vector<int> state(nb, 0);
  std::vector<bool> posed(nb, false);
  bool any = false;
  std::function<void(size_t)> pose = [&](size_t i) {
    if (state[i] != 0) {
      return;
    }
    state[i] = 1;
    const int par = parent[i];
    if (par >= 0 && size_t(par) < nb && size_t(par) != i) {
      pose(size_t(par));
    }
    const int r = rowOf[i];
    const PartRow* row = r >= 0 ? &c.parts[size_t(r)] : nullptr;
    const int gi = row != nullptr ? gcGroup(g, row->gc) : -1;
    M34 d;
    if (row != nullptr && gcShown(g, gi) && delta(g, gi, d)) {
      // its turn and scale: the part's from rest, onto the remake bone's rest (both model space, one set of axes)
      M34 w = mul(mul(linear(d), rotZ(row->rz)), linear(rest[i]));
      // its pivot: carried by the anchor (the remake's proportions), else glued to the GameCube part
      const float p0[3] = {rest[i].m[0][3], rest[i].m[1][3], rest[i].m[2][3]};
      float p[3];
      const int a = boneIndex(row->anchor);
      if (a >= 0 && size_t(a) != i) {
        pose(size_t(a));
      }
      M34 ai;
      if (a >= 0 && size_t(a) != i && state[size_t(a)] == 2 && posed[size_t(a)] && inverse(rest[size_t(a)], ai)) {
        apply(mul(world[size_t(a)], ai), p0, p);
      } else {
        const float pg[3] = {p0[0] * kk, p0[1] * kk, p0[2] * kk};
        apply(d, pg, p);
        for (float& v : p) {
          v /= kk;
        }
      }
      w.m[0][3] = p[0] + row->dx / kk;
      w.m[1][3] = p[1] + row->dy / kk;
      w.m[2][3] = p[2] + row->dz / kk;
      world[i] = w;
      posed[i] = true;
      any = true;
    } else {
      world[i] = par >= 0 && size_t(par) < nb && state[size_t(par)] == 2 ? mul(world[size_t(par)], local[i])
                                                                         : local[i];
    }
    state[i] = 2;
  };
  for (size_t i = 0; i < nb; i++) {
    pose(i);
  }
  return any;
}

std::vector<std::pair<std::string, std::string>> drawings(const CharMap& c, const GcPose& g) {
  std::vector<std::pair<std::string, std::string>> out;
  for (size_t r = 0; r < c.nDraws; r++) {
    const DrawRow& d = c.draws[r];
    const int gi = gcGroup(g, d.gc);
    if (gi < 0 || gcShown(g, gi) != (d.shown != 0)) {
      continue;
    }
    if (d.gcTex >= 0 && (g.tex == nullptr || g.tex[gi] != d.gcTex)) {
      continue;
    }
    out.emplace_back(rtNameOf(d.mat), rtNameOf(d.tex));
  }
  return out;
}

bool attachWorld(const CharMap& c, const GcPose& g, float k, const M34& handNow, const M34& handRest,
                 float charHeight, const float* bbMin, const float* bbMax, M34& out) {
  if (c.attach == nullptr || bbMin == nullptr || bbMax == nullptr) {
    return false;
  }
  const AttachRow& a = *c.attach;
  const int gi = gcGroup(g, a.gc);
  M34 d;
  if (!gcShown(g, gi) || !delta(g, gi, d)) {
    return false;
  }
  const float kk = k > 0.0f ? k : 1.0f;
  const AttachFit& fit = attachFit();
  // its bind: the long side up (y) and its grip at the low end
  const float ex = bbMax[0] - bbMin[0], ey = bbMax[1] - bbMin[1];
  const bool alongX = ex > ey;
  const float len0 = std::fmax(alongX ? ex : ey, 1e-4f);
  const float grip[3] = {alongX ? bbMin[0] : (bbMin[0] + bbMax[0]) * 0.5f,
                         alongX ? (bbMin[1] + bbMax[1]) * 0.5f : bbMin[1], (bbMin[2] + bbMax[2]) * 0.5f};
  const float len = (fit.len > 0.0f ? fit.len : a.length) * std::fmax(charHeight, 1e-3f);
  M34 bind = mul(scale(len / len0), trans(-grip[0], -grip[1], -grip[2]));
  if (alongX) {
    bind = mul(rotZ(90.0f), bind); // (+x up)
  }
  // where the grip goes: the GameCube part's place on the GameCube hand at rest, carried by the remake hand
  float at[3] = {handNow.m[0][3], handNow.m[1][3], handNow.m[2][3]};
  const PartRow* handRow = nullptr;
  for (size_t r = 0; r < c.nParts; r++) {
    if (std::strcmp(c.parts[r].bone, a.hand) == 0) {
      handRow = &c.parts[r];
      break;
    }
  }
  const int hi = handRow != nullptr ? gcGroup(g, handRow->gc) : -1;
  M34 hri;
  if (hi >= 0 && inverse(handRest, hri)) {
    // the offset at rest, GameCube units -> remake units, turned as the remake hand is from its rest
    const float off[3] = {(g.rest[gi][0][3] - g.rest[hi][0][3]) / kk, (g.rest[gi][1][3] - g.rest[hi][1][3]) / kk,
                          (g.rest[gi][2][3] - g.rest[hi][2][3]) / kk};
    const M34 turn = linear(mul(handNow, linear(hri)));
    float o[3];
    apply(turn, off, o);
    for (int i = 0; i < 3; i++) {
      at[i] += o[i];
    }
  }
  out = mul(trans(at[0] + fit.d[0], at[1] + fit.d[1], at[2] + fit.d[2]),
            mul(mul(linear(d), rotZ(fit.rz)), bind));
  return true;
}

std::string attachDrawing(const AttachRow& a, const GcPose& g, const char* anim) {
  if (a.texFmt == nullptr || anim == nullptr) {
    return std::string();
  }
  // the hammer's rank by the animation (M_H_<n>: 1..3 wooden, 4..6 Super, 7..9 Ultra)
  int set = 0;
  if (std::strncmp(anim, "M_H_", 4) == 0) {
    const int n = std::atoi(anim + 4);
    set = n >= 7 ? 2 : n >= 4 ? 1 : 0;
  }
  const int gi = gcGroup(g, a.gc);
  const int step = gi >= 0 && g.tex != nullptr && g.tex[gi] >= 0 ? g.tex[gi] : 0;
  char buf[64];
  std::snprintf(buf, sizeof buf, rtNameOf(a.texFmt), set * 3 + a.phaseOf[step % 4]);
  return buf;
}

} // namespace rtgt
