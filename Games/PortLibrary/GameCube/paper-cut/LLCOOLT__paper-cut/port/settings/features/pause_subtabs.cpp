// The Start menu Settings tab's sub-tabs (layout B: port/src/aurora/
// pause_settings_aurora.c draws the strip and reads the pad, the mouse and a finger): the keyboard's own way to turn
// them, Page Up and Page Down or Shift with Left and Right (input parity: every action by controller, keyboard,
// mouse and touch). Each key press is kept here until the page takes it (portPauseSubtabKeyTake), only while the
// strip is up (portPauseSubtabsUp); Shift held is known so the page can leave the arrow's left or right alone (the
// row's value never changes with the page). Every tab's strip is its groups in port/settings/settings_layout.cpp's
// order (0.6.0: one map for the launcher, the full page and the Start menu), the Start menu's Modes tab's too.
#include "port/settings.h"

#include <SDL3/SDL.h>

extern "C" int portPauseSubtabsUp(void); // pause_settings_aurora.c: the strip drawn and taking input just now

namespace {

int sPending; // the key presses waiting: -1 the page before, 1 the next
bool sShift;  // a Shift key down (a test's pushed key too: SDL's own state never sees those)

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (e->type != SDL_EVENT_KEY_DOWN && e->type != SDL_EVENT_KEY_UP) {
    return 0;
  }
  const bool down = e->type == SDL_EVENT_KEY_DOWN;
  if (e->key.scancode == SDL_SCANCODE_LSHIFT || e->key.scancode == SDL_SCANCODE_RSHIFT) {
    sShift = down;
    return 0;
  }
  if (!down || !portPauseSubtabsUp()) {
    return 0;
  }
  const bool shift = sShift || (e->key.mod & SDL_KMOD_SHIFT) != 0;
  int dir = 0;
  if (e->key.scancode == SDL_SCANCODE_PAGEUP || (shift && e->key.scancode == SDL_SCANCODE_LEFT)) {
    dir = -1;
  } else if (e->key.scancode == SDL_SCANCODE_PAGEDOWN || (shift && e->key.scancode == SDL_SCANCODE_RIGHT)) {
    dir = 1;
  }
  if (dir == 0) {
    return 0;
  }
  sPending = dir; // (one step a press; a key held repeats as SDL repeats it)
  return 1;
}

const bool sAdded = [] {
  // layout B's kill-switch (every tab has it): on by default, no row; 0 gives the pages
  // back as one list each under their groups' headings, and the Modes page its hub of buttons (a group each)
  portSettingsDeclare("settings_subtabs", 1, 0, 1);
  portSettingsAddOverlay(nullptr, event);
  return true;
}();

} // namespace

extern "C" int portPauseSubtabKeyTake(void) {
  const int dir = sPending;
  sPending = 0;
  return dir;
}

extern "C" int portPauseSubtabShiftHeld(void) {
  return sShift || (SDL_GetModState() & SDL_KMOD_SHIFT) != 0;
}
