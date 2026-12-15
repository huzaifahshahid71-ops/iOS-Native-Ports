#pragma once
// The share of the window's real pixels per axis the whole drawing is made at (App::applyRenderScale; an SDL logical
// presentation scaled up to the window; platform/pointer.hpp renderScaleFactor). Pure (no SDL): game_test checks it.
//
//  - Resolution (fullscreen) (Settings::fullscreenScale, GitHub #7): in fullscreen, that percentage of the output.
//  - Render: Half (Settings::renderResolution) where the window is ALWAYS in real pixels: SDL ignores
//    SDL_WINDOW_HIGH_PIXEL_DENSITY on Windows (and X11): the pixel density stays 1 and the desktop's scaling shows up as
//    the display scale only (SDL docs/README-highdpi.md), so Half used to change nothing there (GitHub #7, JacksonAllan:
//    2880 x 1800 at 200 %). There Half draws at 1 / display scale (the "point" resolution, as on a Retina Mac: 1440 x 900
//    at 200 %, 2 x 2 real pixels each). On macOS / iOS / Wayland Half already gives a window without the extra pixels
//    (pixel density 1, display scale 1), so nothing more is done.
// Both together multiply (Half at 200 % + fullscreen 50 % = a quarter per axis); never below 25 %.

#include <algorithm>

namespace d2k::platform {

// fullscreenPct: Settings::fullscreenScale (100 / 75 / 67 / 50); fullscreen: the window is fullscreen now; half: the
// window was created for Render: Half; pixelDensity / displayScale: SDL_GetWindowPixelDensity / SDL_GetWindowDisplayScale.
inline float drawScale(int fullscreenPct, bool fullscreen, bool half, float pixelDensity, float displayScale) {
    float k = 1.0f;
    if (fullscreen && fullscreenPct > 0 && fullscreenPct < 100) k = float(fullscreenPct) / 100.0f;
    if (half && pixelDensity <= 1.01f && displayScale >= 1.2f) k /= displayScale;  // (125 % and up; 1.15 rounding noise)
    return std::clamp(k, 0.25f, 1.0f);
}

}  // namespace d2k::platform
