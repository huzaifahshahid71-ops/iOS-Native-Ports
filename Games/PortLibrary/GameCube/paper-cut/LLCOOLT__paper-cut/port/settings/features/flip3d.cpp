// Flip to 3D (port/include/port/flip3d.h; Experimental, the TAG "flip_3d"): its switch, flip_3d (on by default;
// its row on Games and mods > Super Paper Mario, and in Your games' card under Pixls: your_games.cpp), and the Flip button's presses: the mouse's left
// click and a finger's tap on it (it stands over the field with no menu up, where a click is the field's and a tap
// the touch controls'), handed over at the window point as pou_pointer.cpp does.
#include "port/flip3d.h"
#include "port/settings.h"
#include <SDL3/SDL.h>
#include <imgui.h>

extern "C" int portSettingsOwnsPoint(float x, float y); // settings_ui.cpp
extern "C" int portPixlsThere(void);                     // pixls.cpp

namespace {

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  float x = 0.f, y = 0.f;
  if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
    // (a touch's mouse is the finger's below)
    if (e->button.button != SDL_BUTTON_LEFT || e->button.which == SDL_TOUCH_MOUSEID ||
        (ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse)) {
      return 0;
    }
    x = e->button.x;
    y = e->button.y;
  } else if (e->type == SDL_EVENT_FINGER_DOWN) {
    SDL_Window* w = SDL_GetWindowFromID(e->tfinger.windowID);
    int ww = 0, wh = 0;
    if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh)) {
      return 0;
    }
    x = e->tfinger.x * static_cast<float>(ww);
    y = e->tfinger.y * static_cast<float>(wh);
  } else {
    return 0;
  }
  if (portSettingsOwnsPoint(x, y)) {
    return 0; // (the settings page's)
  }
  return portFlip3dPointerDown(x, y);
}

const bool sAdded = [] {
  portSettingsDeclare("flip_3d", 1, 0, 1);
  // its row: Games and mods > Super Paper Mario, shown while the Pixls are there (pixls.cpp; Tippi is one)
  portSettingsAddToggle("Games and mods", "Flip to 3D",
                        "With Tippi out, hold the partner button to see the room from its side, as in Super Paper "
                        "Mario.",
                        0, "flip_3d", "super paper mario spm flip 3d tippi side view dimension");
  portSettingsSetShown("flip_3d", portPixlsThere);
  portSettingsAddOverlay(nullptr, event);
  return true;
}();

} // namespace
