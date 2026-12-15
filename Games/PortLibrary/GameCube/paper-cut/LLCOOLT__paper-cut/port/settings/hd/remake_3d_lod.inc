// The remake look's model level of detail by distance (included by remake_3d.cpp after the battle stages).
// Per the remake: each draw of a model takes the level of the first start (100, 160, 200 world units, in every set)
// its eye-to-model-translation distance is under, else the count of starts, clamped to the model's levels minus one
// (port/include/port/remake_lod_math.h). The levels are the shape's bfres meshes after the first (loadModel keeps
// them in Shape::lods); the draw swaps its level into the shape's idx and display lists for every pass of the draw
// and the finest back after (drawModel), so a model with one level draws as before.
// Ours (not in the remake's data as read): the change is a plain switch, not the remake's dither fade between
// levels; no script override of the level is mapped; the room's own model and the battle theatre's hall keep their
// finest level (they are maps, not placed models); a capture (a paper form's offscreen) takes the finest.
// $TTYD_REMAKE_LOD=0: the finest level alone (the coarser ones not loaded).
#include "port/remake_lod_math.h"

namespace { // (remake_3d.cpp's own: the declarations above drawModel)

bool lodWanted() {
  static const bool off = envOff("TTYD_REMAKE_LOD");
  return !off;
}

void lodLoaded(const Model& m) {
  if (m.lodLevels <= 1) {
    return;
  }
  int n = 0;
  for (const Shape& s : m.shapes) {
    n += s.lods.empty() ? 0 : 1;
  }
  static bool told = false;
  if (!told) {
    told = true;
    RLOG("lod: by distance, starts %.0f %.0f %.0f remake units; a plain switch (the remake's dither fade not "
         "decoded); no script override mapped",
         double(rlod::kStart[0]), double(rlod::kStart[1]), double(rlod::kStart[2]));
  }
  RLOG("lod %s: %d levels, %d of %zu shapes with more than one", m.file.c_str(), m.lodLevels, n, m.shapes.size());
}

void lodSwap(Shape& s, Shape::Lod& l) {
  s.idx.swap(l.idx);
  std::swap(s.dlDesc, l.dlDesc);
  s.dlBuf.swap(l.dlBuf);
  std::swap(s.dlOff, l.dlOff);
  std::swap(s.dlSize, l.dlSize);
  s.castBuf.swap(l.castBuf);
  std::swap(s.castOff, l.castOff);
  std::swap(s.castSize, l.castSize);
  s.bakeBuf.swap(l.bakeBuf);
  std::swap(s.bakeOff, l.bakeOff);
  std::swap(s.bakeSize, l.bakeSize);
  std::swap(s.reflDesc, l.reflDesc);
  s.reflBuf.swap(l.reflBuf);
  std::swap(s.reflOff, l.reflOff);
  std::swap(s.reflSize, l.reflSize);
}
float sLodEye[3] = {0.0f, 0.0f, 0.0f}; // the frame's eye (GameCube units), from its last plain draw
bool sLodEyeOk = false;

void lodUse(Shape& s, int level) {
  if (s.lods.empty()) {
    return;
  }
  level = std::clamp(level, 0, int(s.lods.size()) - 1);
  if (level == s.lodCur) {
    return;
  }
  lodSwap(s, s.lods[size_t(s.lodCur)]); // (the level in use back to its slot)
  lodSwap(s, s.lods[size_t(level)]);
  s.lodCur = level;
}

// The level a placed model holds: its distance has to pass a start by a margin (8%) before its level changes. A
// plain switch at the start flipped a model whose distance sat at it (an NPC idling there, the camera easing, the
// in-between frames of 120 fps with their eye between two game frames') between two meshes from one picture to the
// next: a flicker (the rule: nothing on screen pops or swaps). Each model's draws are matched to the
// last pictures' by place (the nearest within 40 GameCube units of a draw in the last 30 pictures), so a model's
// shadow and reflection passes take the level its plain draw holds. $TTYD_REMAKE_LODHOLD=0: the plain switch
bool lodHoldOff() {
  static const bool off = envOff("TTYD_REMAKE_LODHOLD");
  return off;
}
struct LodHeld {
  float t[3];
  int level;
  unsigned frame;
};
std::unordered_map<const Model*, std::vector<LodHeld>> sLodHeld;
int lodHold(const Model& m, const float t[3], float d2) {
  constexpr float kOut = 1.08f, kIn = 0.92f;
  const unsigned now = drawFrame();
  static unsigned gen = ~0u;
  if (gen != sRoomGen) {
    gen = sRoomGen; // (a new room: the last one's models may be gone, their addresses taken again)
    sLodHeld.clear();
    sLodEyeOk = false;
  }
  auto& held = sLodHeld[&m];
  held.erase(std::remove_if(held.begin(), held.end(), [now](const LodHeld& h) { return h.frame + 30 < now; }),
             held.end());
  LodHeld* near = nullptr;
  float best = 40.0f * 40.0f;
  for (LodHeld& h : held) {
    const float dx = h.t[0] - t[0], dy = h.t[1] - t[1], dz = h.t[2] - t[2];
    const float e = dx * dx + dy * dy + dz * dz;
    if (e < best) {
      best = e;
      near = &h;
    }
  }
  int level = rlod::pick(d2, m.lodLevels);
  if (near != nullptr) {
    // the starts moved out by the margin give the finest level the model may keep, moved in the coarsest
    float outS[rlod::kStarts], inS[rlod::kStarts];
    for (int i = 0; i < rlod::kStarts; i++) {
      outS[i] = rlod::kStart[i] * kOut;
      inS[i] = rlod::kStart[i] * kIn;
    }
    const int lo = rlod::pick(d2, outS, rlod::kStarts, m.lodLevels);
    const int hi = rlod::pick(d2, inS, rlod::kStarts, m.lodLevels);
    level = std::clamp(near->level, lo, hi);
    std::memcpy(near->t, t, sizeof near->t);
    near->level = level;
    near->frame = now;
  } else if (held.size() < 64) {
    LodHeld h{};
    std::memcpy(h.t, t, sizeof h.t);
    h.level = level;
    h.frame = now;
    held.push_back(h);
  }
  return level;
}

int lodPick(const Model& m, const float (*place)[4], const DrawOpts& o, const float (*view)[4]) {
  if (!lodWanted() || m.lodLevels <= 1 || &m == sRoomModel.get() || &m == sTheatre.get() || o.capture || sCapture) {
    return 0;
  }
  if (!o.caster && o.meshFog == 0) {
    // the eye: the remake's own where the road moved the view's back (a frame narrower than 16:9), else the view's
    float e[3];
    if (sRoom != nullptr && !sInBattleStage && portRemakeRoadFogEye(e) != 0) {
      std::memcpy(sLodEye, e, sizeof sLodEye);
      sLodEyeOk = true;
    } else {
      Mtx v, inv;
      std::memcpy(v, view, sizeof(Mtx));
      if (PSMTXInverse(v, inv) != 0) {
        sLodEye[0] = inv[0][3], sLodEye[1] = inv[1][3], sLodEye[2] = inv[2][3];
        sLodEyeOk = true;
      }
    }
  }
  if (!sLodEyeOk) {
    return 0; // (a shadow or card pass before any plain draw: the finest)
  }
  // the remake's world units: the room's scale in a room; in a battle the model's own placed scale
  float units = 0.0f;
  if (sRoom != nullptr && !sInBattleStage) {
    units = roomScale();
  } else {
    units = std::sqrt(place[0][0] * place[0][0] + place[1][0] * place[1][0] + place[2][0] * place[2][0]);
  }
  const float t[3] = {place[0][3], place[1][3], place[2][3]};
  const float d2 = rlod::dist2(sLodEye, t, units);
  return lodHoldOff() ? rlod::pick(d2, m.lodLevels) : lodHold(m, t, d2);
}

} // namespace
