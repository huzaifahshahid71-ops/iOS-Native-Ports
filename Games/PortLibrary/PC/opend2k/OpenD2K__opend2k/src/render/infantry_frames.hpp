#pragma once

#include "game/tables.hpp"

namespace d2k::render {

// A cold sprite may be one step late. Keep the same direction and pose.
// The later rows interleave different animations, one per column.
inline int infantryStandIn(int first, int directions, int frame) {
    if (directions <= 0 || first < 0 || frame < first) return -1;
    const int row = (frame - first) / directions;
    const int column = (frame - first) % directions;
    for (int anim = 0; anim < 16; ++anim) {
        const auto& range = game::kInfAnim[anim];
        if (row > range[0] && row <= range[1] && (anim <= 8 || column == anim - 9)) return frame - directions;
    }
    return -1;
}

}  // namespace d2k::render
