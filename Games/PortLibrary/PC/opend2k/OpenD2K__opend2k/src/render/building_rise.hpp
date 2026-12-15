#pragma once
// Rise from rock (Graphics: 3D with models, Settings "Building placement: Rise from rock"; docs/3d-mode.md
// "Rise from rock"): a placed building model comes up out of the ground the way the 1998 build-up frames show it -
// the sand at the footprint cracks and heaves, then the whole model pushes up through a clip at ground level (the
// part still below the ground is not drawn), shaking a little, with dust rolling out round its base and small
// rocks falling off the walls coming up; the walls carry rock dust that falls away as it seats; the lamps come
// on at the end. Driven by the SAME build-up counter as the original's build-up frames (buildupProgress: the
// duration is exact, the pose a pure function of the counter; selling plays it backwards: the lamps go out and it
// sinks back into the rock). Render-only: the World is read, never changed.
//
// Timeline over the build-up progress p (0..1):
//   0 .. kRiseUp0          the ground cracks and heaves: a dark broken patch, dust and grit kicked up (Effects)
//   kRiseUp0 .. kRiseUp1   the model rises from fully buried to standing (eased: slow to break through, slow to seat)
//   kRiseLights0 .. 1      the lamps (fx_light anchors, emissive surfaces) fade in
// Walls rise too; concrete slabs (flat) keep the cut plane.

#include "formats/templates.hpp"
#include "game/world.hpp"

#include <algorithm>
#include <cmath>

namespace d2k::render {

inline constexpr float kRiseUp0 = 0.10f;      // the roof breaks through ...
inline constexpr float kRiseUp1 = 0.92f;      // ... the model has seated
inline constexpr float kRiseLights0 = 0.86f;  // the lamps start to come on

struct RisePose {
    float sink = 0;     // world px the model still lies below its foundation (0 = standing)
    float jx = 0, jz = 0;  // the rumble: a small horizontal shake while it pushes up (world px)
    float rock = 0;     // rock dust on the walls just above the ground 0..1 (falls away as it seats)
    float light = 1;    // lamps / emission 0..1
    float stands = 1;   // the share of its height above the ground 0..1 (the shadows' squash)
};

// How far through the rise at p (0 = buried, 1 = seated), before easing.
inline float riseT(float p) { return std::clamp((p - kRiseUp0) / (kRiseUp1 - kRiseUp0), 0.0f, 1.0f); }

// The pose at build-up progress p (buildupProgress, 0..1) of a model `height` px tall.
inline RisePose risePose(float p, float height) {
    RisePose r;
    const float t = riseT(p);
    // Eased at both ends (breaking through the crust, seating), a steady push in between.
    const float e = t < 0.15f ? t * t / 0.3f : t > 0.85f ? 0.85f - (1.0f - t) * (1.0f - t) / 0.3f : t - 0.075f;
    const float ee = std::clamp(e / 0.85f, 0.0f, 1.0f);
    const float h = std::max(height, 2.0f) + 1.5f;
    r.sink = (1.0f - ee) * h;
    r.stands = std::clamp(1.0f - r.sink / h, 0.0f, 1.0f);
    // A rumble while it moves (a pure function of p: about a dozen shakes a second at the usual build-up speeds).
    const float shake = (t > 0.0f && t < 1.0f) ? 0.45f * std::min({t * 8.0f, (1.0f - t) * 6.0f, 1.0f}) : 0.0f;
    r.jx = shake * std::sin(p * 431.0f) * std::cos(p * 97.0f);
    r.jz = shake * std::sin(p * 353.0f + 1.3f);
    r.rock = p < kRiseUp1 ? 1.0f : std::clamp(1.0f - (p - kRiseUp1) / (1.0f - kRiseUp1), 0.0f, 1.0f);
    r.light = std::clamp((p - kRiseLights0) / (1.0f - kRiseLights0), 0.0f, 1.0f);
    return r;
}

// Whether a building type rises (concrete slabs keep the cut plane: flat, nothing to rise).
inline bool riseType(const formats::BuildingTemplate& t) {
    return t.specialBehavior != game::building_behaviour::kConcrete;
}

// Who knows which buildings are drawn rising from the rock this frame (render3d::ModelRenderer: 3D models, the
// setting on). The Modern effects (cracks, dust, falling rocks) ask it.
class RiseSource {
public:
    virtual ~RiseSource() = default;
    // The building's build-up / sale progress (0..1, smoothed between ticks) when it is drawn rising this frame,
    // else < 0. height = its model's height (world px).
    virtual float buildingRise(const game::World& w, int side, int building, float* height = nullptr) const = 0;
};

}  // namespace d2k::render
