// Options on the things themselves (port/include/port/pou.h, port/src/aurora/pou_aurora.c): the mouse's left
// click and a finger's tap on a thing that offers its Options (the battle's end card, an achievement's pop-up, the
// performance overlay, the input display, the speedrun timer) or on a box of its own (the Game Over screen's
// "don't offer this again"). Those things stand over the field with no menu up, where a click is the field's
// (menu_mouse.cpp, pings.cpp) and a tap the touch controls': this hands the press over at the window point
// itself, as the item wheel's slots are pressed (item_wheel.cpp), and marks no menu as up.
#include "port/pou.h"
#include "port/settings.h"
#include <SDL3/SDL.h>
#include <imgui.h>

extern "C" int portSettingsOwnsPoint(float x, float y); // settings_ui.cpp

namespace {

Uint64 sFocusedAt;

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  float x = 0.f, y = 0.f;
  int finger = 0;
  if (e->type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
    sFocusedAt = SDL_GetTicks();
    return 0;
  }
  if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
    // (a touch's mouse is the finger's below; the click that brings the window back isn't one)
    if (e->button.button != SDL_BUTTON_LEFT || e->button.which == SDL_TOUCH_MOUSEID ||
        SDL_GetTicks() - sFocusedAt <= 300 ||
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
    finger = 1;
  } else {
    return 0;
  }
  if (portSettingsOwnsPoint(x, y)) {
    return 0; // (the settings page's)
  }
  return portPouPointerDown(x, y, finger);
}

const bool sAdded = [] {
  portSettingsAddOverlay(nullptr, event);
  return true;
}();

} // namespace
