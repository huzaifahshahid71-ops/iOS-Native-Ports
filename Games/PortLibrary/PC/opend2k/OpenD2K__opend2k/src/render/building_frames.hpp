#pragma once

namespace d2k::render {

// Each building art group contains one base, N normal views and N damaged
// views. The base is a separate layer and has no substitute. Only adjacent
// views of the same damage state can cover a frame still being prepared.
inline bool sameBuildingLayer(int first, int directions, int requested, int ready) {
    if (directions <= 0 || first < 0 || requested <= first || ready <= first) return false;
    const int row = (requested - first - 1) / directions;
    return row < 2 && row == (ready - first - 1) / directions;
}

}  // namespace d2k::render
