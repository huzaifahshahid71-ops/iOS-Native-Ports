#pragma once
// "3D upscale" (Settings::upscale3d; GitHub #7): how the 3D pass, rendered at a share of the view's pixels (3D
// resolution), is scaled up into the view. Smooth = linear filtering (soft at any scale). Sharp = nearest pixels when
// the view is a whole multiple of the rendered picture on both axes (3D resolution 50 % gives clean 2 x 2 blocks), still
// linear at an uneven factor (75 %, most Auto steps), where nearest would make rows and columns of different widths.
// At 100 % the picture is copied 1:1 (nearest) either way. Pure (no SDL): game_test checks it.

#include <cmath>

namespace d2k::render3d {

// Whether view / rendered is (nearly) a whole number >= 1 on both axes (a rounded size is allowed one pixel off).
inline bool wholeUpscale(int viewW, int viewH, int rw, int rh) {
    if (viewW <= 0 || viewH <= 0 || rw <= 0 || rh <= 0) return false;
    auto whole = [](int view, int r) {
        const int k = int(std::lround(double(view) / double(r)));
        return k >= 1 && std::abs(k * r - view) <= k;  // (k pixels: rw = round(view * s) can be off by half a pixel)
    };
    return whole(viewW, rw) && whole(viewH, rh);
}

// Nearest (true) or linear (false) sampling for the scene picture.
inline bool nearestUpscale(int viewW, int viewH, int rw, int rh, bool sharp) {
    if (rw == viewW && rh == viewH) return true;
    return sharp && wholeUpscale(viewW, viewH, rw, rh);
}

}  // namespace d2k::render3d
