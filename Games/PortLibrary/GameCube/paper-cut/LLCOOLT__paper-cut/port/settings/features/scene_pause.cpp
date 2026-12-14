// Pause during scenes (port/include/port/scene_skip.h; the hold itself: port/src/common/scene_skip_pc.c): its row,
// off by default and tagged Experimental (settings_layout.cpp places it, Helpers > Skip and rewind), and the
// "Paused" card the UI kit draws over the held frame in the game's look. While the scene is held, START (any
// controller, the keyboard's key for it, the on-screen START) goes on, read by the hold's pads; a click or a tap
// anywhere goes on too (this file's events).
#include "port/scene_skip.h"
#include "port/settings.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>

#include <algorithm>

namespace {

void heldPoster() {
  if (!portScenePaused()) {
    return;
  }
  const float hw = portUiSafeHalfWidth();
  const char* hint = portUiGameText("The scene and its music wait. {START}, a click or a tap: go on.");
  constexpr float kHintScale = 0.66f;
  const float w = std::min(420.f, 2.f * hw - 32.f), x = -w * 0.5f;
  const int lines = std::max(1, std::min(3, portUiTextLines(kHintScale, w - 40.f, hint)));
  const float h = 34.f + float(lines) * 24.f * kHintScale + 18.f, top = h * 0.5f + 20.f;
  // the picture behind dimmed a little: the scene still shows where it stopped
  portUiPostFlat("scenepause-dim", -portUiHalfWidth() - 8.f, 248.f, 2.f * portUiHalfWidth() + 16.f, 496.f, 0x00000070u,
                 0.f);
  portUiPostWindowKind("scenepause", PORT_UI_WIN_MENU, x, top, w, h, PORT_UI_WHITE);
  portUiPostTitle("scenepause", 0.f, top + 14.f, std::min(200.f, w - 40.f), portUiGameText("Paused"));
  portUiPostText("scenepause", 0.f, top - 30.f, kHintScale, PORT_UI_INK, PORT_UI_CENTRE, w - 40.f, hint);
}

// each presented frame: while held, the hold's pads (START goes on)
void frame(int pageOpen) {
  if (portScenePaused() && !pageOpen) {
    portScenePauseHeldFrame();
  }
}

// a click or a tap anywhere goes on (the settings page's own clicks are its: it is asked first when open)
int event(const void* e) {
  if (!portScenePaused()) {
    return 0;
  }
  const SDL_Event* ev = static_cast<const SDL_Event*>(e);
  switch (ev->type) {
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
  case SDL_EVENT_FINGER_DOWN:
    return 1; // (held: the game takes no clicks under it)
  case SDL_EVENT_MOUSE_BUTTON_UP:
    if (ev->button.button == SDL_BUTTON_LEFT) {
      portScenePauseEnd("a click");
    }
    return 1;
  case SDL_EVENT_FINGER_UP:
    portScenePauseEnd("a tap");
    return 1;
  default:
    return 0;
  }
}

const bool sAdded = [] {
  portSettingsDeclare("scene_pause", 0, 0, 1);
  portSettingsAddToggle("Helpers", "Pause during scenes",
                        "Press {START} in a scene to hold it, its music too, and again to go on. With Skip any "
                        "scene, holding {START} still skips. Not online.",
                        0, "scene_pause", "pause hold scene cutscene freeze wait music start doorbell phone");
  portSettingsAddOverlay(frame, event);
  portUiAddHeldPoster(heldPoster);
  return true;
}();

} // namespace
