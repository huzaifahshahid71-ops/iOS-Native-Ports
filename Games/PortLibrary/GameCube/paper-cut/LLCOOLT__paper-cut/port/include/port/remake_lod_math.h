// The remake look's model level of detail by distance (header-only; remake_3d.cpp picks it per model per draw).
// Per the remake: lod = the index of the first start i with (the squared eye-to-model-translation distance) <
// starts[i]^2, else the count of starts; then clamped to the model's level count minus 1. The starts are 100, 160 and
// 200 world units in every set. Distances are in the remake's world units (GameCube units over the room's scale).
#pragma once

namespace rlod {

constexpr int kStarts = 3;
constexpr float kStart[kStarts] = {100.0f, 160.0f, 200.0f};

// the squared distance from the eye to the model's translation, both in GameCube units, in remake units squared
// (unitsPerRemake: GameCube units per remake world unit; 0 or less: taken as 1)
inline float dist2(const float eye[3], const float t[3], float unitsPerRemake) {
  const float k = unitsPerRemake > 0.0f ? 1.0f / unitsPerRemake : 1.0f;
  const float dx = (eye[0] - t[0]) * k, dy = (eye[1] - t[1]) * k, dz = (eye[2] - t[2]) * k;
  return dx * dx + dy * dy + dz * dz;
}

// the level for a squared distance d2 (remake units squared), the starts, and the model's level count (1 or less: 0)
inline int pick(float d2, const float* starts, int nStarts, int levels) {
  int lod = nStarts;
  for (int i = 0; i < nStarts; i++) {
    if (d2 < starts[i] * starts[i]) {
      lod = i;
      break;
    }
  }
  if (levels <= 1) {
    return 0;
  }
  return lod > levels - 1 ? levels - 1 : lod;
}
inline int pick(float d2, int levels) { return pick(d2, kStart, kStarts, levels); }

} // namespace rlod
