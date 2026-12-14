#pragma once
/**
 * @file        touch_controls.h
 * @brief       On-screen gamepad for touch screens.
 *
 * @license     BSD 3-Clause License
 *
 * @remarks     MC360's overlay (ReXGlue's port of XeniOS's touch controls,
 *              github.com/xenios-jp/XeniOS, BSD license), moved to the MW2 app, then to Halo 3.
 */

#include <functional>

struct SDL_Window;

namespace h3::touch {

struct TouchControlsHooks {
  // True while a system dialog is up. The full-screen look area then steps
  // aside so taps reach the dialog; the buttons stay and drive its controller
  // navigation.
  std::function<bool()> is_system_ui_active;
};

// Puts the on-screen gamepad over `window`. H3_TOUCH_CONTROLS decides when it
// shows (auto: while no controller is connected). Main thread only.
void InstallTouchControls(SDL_Window* window, TouchControlsHooks hooks = {});
void RemoveTouchControls();

}  // namespace h3::touch
