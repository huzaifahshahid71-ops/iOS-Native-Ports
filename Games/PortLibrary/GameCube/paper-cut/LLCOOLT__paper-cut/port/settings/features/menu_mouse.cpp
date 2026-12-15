// The mouse in the game's menus (selection lists such as item lists, key
// items at a door, shops and partners; the battle commands, the file select
// and the pause menu: port/src/common/menu_tap_pc.c), desktop only: the
// choice under the pointer is selected as it moves, and a click on the
// selected one chooses it, as A; a right click (or the back button) is B and
// the wheel moves up and down the list. Without a menu or a message up, a right
// click is Start (the Start menu opens, as the game's Start opens it: a mouse
// alone reaches every menu); nothing else happens then, so play is never
// touched (a left click is the co-op ping's, a middle click the camera's). The
// click that brings the window back to the front is ignored.
#include "port/bindings.h"
#include "port/layout.h"
#include "port/menu_tap.h"
#include "port/settings.h"
#include <SDL3/SDL.h>
#include <dolphin/pad.h>
#include <imgui.h>
#include <cstdio>
#include <cstdlib>
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif

extern "C" int portSettingsOwnsPoint(float x, float y); // settings_ui.cpp
extern "C" int portTeamAttackTakesPresses(int* one);     // bros_attacks_pc.c
extern "C" int portStoryTestKey(const char* name, int down); // story_test_aurora.c
extern "C" void portMenuMouseEvent(const void* sdlEvent);
extern "C" int portInputHomePort(void);                  // input_pc.c: the keyboard's port

// Esc in the game's menus (the Start menu and its pages, the title's menu, the Journal, the file select,
// lists), and a talk's message or choice: their back (B), as a right click is. Never with neither up (the
// field keeps Esc for nothing), and never when the player put Esc on one of the game's buttons (that button
// is pressed already).
extern "C" int portMenuEscape(void) {
  const bool scripted = std::getenv("TTYD_INPUT") != nullptr;
  if (!portMenuBackOpen() || (ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureKeyboard)) {
    if (scripted) { // (tests: why Esc did nothing; J1 r62_modesw title_modes_keys: Esc left the title's hub up)
      std::printf("[menu] Esc: not a back (%s)\n", !portMenuBackOpen() ? "no menu or message" : "a window has the keys");
      std::fflush(stdout);
    }
    return 0;
  }
  for (int i = 0; i < portBindingsGameRows(); i++) { // (either column: Esc a second key of one of them too)
    if (portBindingsGameRowKeyIs(i, SDL_SCANCODE_ESCAPE)) {
      if (scripted) {
        std::printf("[menu] Esc: not a back (a button of the game's is on it)\n");
        std::fflush(stdout);
      }
      return 0;
    }
  }
  portMenuBack();
  if (std::getenv("TTYD_INPUT") != nullptr) { // scripted runs (tests)
    std::printf("[menu] Esc: back\n");
    std::fflush(stdout);
  }
  return 1;
}

namespace {

int* sOn;
Uint64 sFocusedAt;

// The keys and the controller over a resting mouse: a menu's cursor moved by a key, a button or a stick is the
// player's until the pointer really moves. A mouse left on the picture reports small motions of its own (a bumped
// desk, a sensor's jitter, a key pressed hard beside it), and each one put the cursor back on the row or the ring's
// entry under the pointer: a keyboard player's choice in a battle snapped back, over and over, to where the mouse
// sat (RecompLauncher report 2026-12-12, "Die Auswahl im Kampf haengt"). From a key's or button's press the
// pointer picks nothing until it has gone kSlop pixels from where it was; a click is the mouse's again at once.
constexpr float kSlop = 16.f;
bool sKeysHave;           // a key, button or stick moved the menus last: the pointer waits (sAnchor)
float sMouseX, sMouseY;   // the pointer, as its last motion put it
float sAnchorX, sAnchorY; // where it was when the keys took over
bool sMouseSeen;

void keysTakeOver() {
  if (!sKeysHave && std::getenv("TTYD_INPUT") != nullptr) { // scripted runs (tests)
    std::printf("[menu] the keys have the menus: the pointer waits until it moves\n");
    std::fflush(stdout);
  }
  sKeysHave = true;
  sAnchorX = sMouseX;
  sAnchorY = sMouseY;
}

// a motion: the pointer's own again once it has really moved since the keys took over (true: it picks)
bool pointerMoved(float x, float y) {
  const bool first = !sMouseSeen;
  sMouseSeen = true;
  sMouseX = x;
  sMouseY = y;
  if (!sKeysHave) {
    return true;
  }
  if (first) { // (the keys took over before any motion was seen: from here)
    sAnchorX = x;
    sAnchorY = y;
    return false;
  }
  const float dx = x - sAnchorX, dy = y - sAnchorY;
  if (dx * dx + dy * dy < kSlop * kSlop) {
    return false;
  }
  sKeysHave = false;
  if (std::getenv("TTYD_INPUT") != nullptr) { // scripted runs (tests)
    std::printf("[menu] the pointer moved: the mouse has the menus again\n");
    std::fflush(stdout);
  }
  return true;
}

// Team attacks (Bros. Attacks' beats, duo moves' commands): while one takes presses, a left click is A and a
// right click B (one player playing both halves; two players: the right click is A too), held as long as the
// button is, on player 1's port as a pad press (PADSetVirtualStatus: replays and the game see a press). The
// right click opens no Start menu then.
u32 sTeamButtons; // the pad buttons the mouse holds now (0 none)

void teamSet(u32 buttons) {
  const u32 port = static_cast<u32>(portInputHomePort());
  if (buttons == sTeamButtons) {
    return;
  }
  sTeamButtons = buttons;
  if (buttons == 0) {
    PADClearVirtualStatus(port);
    return;
  }
  PADStatus status{};
  status.button = static_cast<u16>(buttons);
  PADSetVirtualStatus(port, &status);
}

// a click for a team attack (true: taken)
bool teamClick(const SDL_Event* e, bool down) {
  int one = 1;
  if (e->button.which == SDL_TOUCH_MOUSEID) {
    return false;
  }
  if (!down) {
    if (sTeamButtons == 0) {
      return false;
    }
    const u32 b = e->button.button == SDL_BUTTON_LEFT ? PAD_BUTTON_A : PAD_BUTTON_B;
    teamSet(sTeamButtons & ~(b | (e->button.button == SDL_BUTTON_RIGHT ? PAD_BUTTON_A : 0u)));
    return true;
  }
  if (!portTeamAttackTakesPresses(&one) ||
      (e->button.button != SDL_BUTTON_LEFT && e->button.button != SDL_BUTTON_RIGHT) ||
      portSettingsOwnsPoint(e->button.x, e->button.y) ||
      (ImGui::GetCurrentContext() != nullptr && ImGui::GetIO().WantCaptureMouse)) {
    return false;
  }
  teamSet(sTeamButtons | (e->button.button == SDL_BUTTON_LEFT ? PAD_BUTTON_A : one ? PAD_BUTTON_B : PAD_BUTTON_A));
  if (std::getenv("TTYD_INPUT") != nullptr) { // scripted runs (tests)
    std::printf("[menu] team attack: %s click as %s\n", e->button.button == SDL_BUTTON_LEFT ? "left" : "right",
                e->button.button == SDL_BUTTON_LEFT || !one ? "A" : "B");
    std::fflush(stdout);
  }
  return true;
}

// window point -> 0-1 across the picture, if it is on the picture
bool onPicture(float x, float y, float* nx, float* ny) {
  PortLayout l;
  if (!portLayoutGet(&l) || l.picW <= 0.f || l.picH <= 0.f) {
    return false;
  }
  *nx = (x - l.picX) / l.picW;
  *ny = (y - l.picY) / l.picH;
  return *nx >= 0.f && *nx < 1.f && *ny >= 0.f && *ny < 1.f;
}

bool pointerFree(float x, float y) {
  return portMenuOpen() && !portSettingsOwnsPoint(x, y) &&
         (ImGui::GetCurrentContext() == nullptr || !ImGui::GetIO().WantCaptureMouse);
}

struct MenuMouseSettings {
  MenuMouseSettings() {
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
    sOn = portSettingsDeclare("menu_mouse", 1, 0, 1);
    portSettingsAddToggle("Controls", "Mouse in menus",
                          "Lists, battle commands, the file select and the pause menu: the pointer "
                          "picks, a click chooses, a right click goes back (in the field it opens the "
                          "Start menu), the wheel scrolls. A number: click - or +, or drag its bar.",
                          0, "menu_mouse", "mouse click pointer hover cursor menu wheel battle pause file");
#endif
  }
} sMenuMouse;

} // namespace


extern "C" void portMenuMouseEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  float nx, ny;
  // team attacks' clicks first, whether or not the mouse works the menus (input parity: every press by mouse)
  if (e->type == SDL_EVENT_WINDOW_FOCUS_LOST && sTeamButtons != 0) {
    teamSet(0);
  } else if (e->type == SDL_EVENT_MOUSE_BUTTON_UP && teamClick(e, false)) {
    return;
  } else if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && SDL_GetTicks() - sFocusedAt > 300 && teamClick(e, true)) {
    return;
  }
  if (sOn == nullptr || *sOn == 0) {
    return;
  }
  switch (e->type) {
  case SDL_EVENT_WINDOW_FOCUS_GAINED:
    sFocusedAt = SDL_GetTicks();
    break;
  case SDL_EVENT_KEY_DOWN:
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    if (portMenuOpen()) {
      keysTakeOver();
    }
    break;
  case SDL_EVENT_GAMEPAD_AXIS_MOTION:
    if (portMenuOpen() && (e->gaxis.value > 16000 || e->gaxis.value < -16000)) {
      keysTakeOver();
    }
    break;
  case SDL_EVENT_MOUSE_MOTION:
    if (e->motion.which == SDL_TOUCH_MOUSEID) {
      break;
    }
    if (!pointerMoved(e->motion.x, e->motion.y) && !(e->motion.state & SDL_BUTTON_LMASK)) {
      break; // (a resting mouse's small motion after the keys moved the cursor: theirs, not the pointer's)
    }
    if (pointerFree(e->motion.x, e->motion.y) && onPicture(e->motion.x, e->motion.y, &nx, &ny)) {
      if (e->motion.state & SDL_BUTTON_LMASK) {
        portMenuDrag(nx, ny); // held: a drag (a number's bar in the Start menu's Settings tab follows it)
      } else {
        portMenuHover(nx, ny);
      }
    }
    break;
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
    if (e->button.which == SDL_TOUCH_MOUSEID || SDL_GetTicks() - sFocusedAt <= 300 ||
        !onPicture(e->button.x, e->button.y, &nx, &ny)) {
      break;
    }
    sKeysHave = false; // (a click: the mouse's again at once)
    if (!pointerFree(e->button.x, e->button.y)) {
      // no menu: a right click is still B on a talk's message or choice (portMenuBackOpen), as Esc; with
      // neither up, a right click is Start: the Start menu (portMenuStart; the back button stays only B)
      // (input parity, 2026-11-16: in the field the side button is the partner's ability, X, and so is a left click
      // on the partner out; a left click elsewhere stays the co-op ping's, pings.cpp)
      if ((e->button.button == SDL_BUTTON_RIGHT || e->button.button == SDL_BUTTON_X1 ||
           e->button.button == SDL_BUTTON_LEFT) &&
          !portSettingsOwnsPoint(e->button.x, e->button.y) &&
          (ImGui::GetCurrentContext() == nullptr || !ImGui::GetIO().WantCaptureMouse)) {
        if (e->button.button == SDL_BUTTON_LEFT) {
          if (!portMenuBackOpen()) {
            portMenuFieldClick(nx, ny);
          }
        } else if (e->button.button == SDL_BUTTON_X1) {
          if (portMenuBackOpen()) {
            portMenuBack();
          } else {
            portMenuPartnerAbility();
          }
        } else {
          portMenuRightClick();
        }
      }
      break;
    }
    if (e->button.button == SDL_BUTTON_LEFT) {
      portMenuClick(nx, ny); // (a tap, known as the mouse's: win_root.c carries it into a tab as a press)
    } else if (e->button.button == SDL_BUTTON_RIGHT || e->button.button == SDL_BUTTON_X1) {
      portMenuBack();
    }
    break;
  case SDL_EVENT_MOUSE_WHEEL:
    if (e->wheel.which != SDL_TOUCH_MOUSEID && pointerFree(e->wheel.mouse_x, e->wheel.mouse_y)) {
      static float sNotches; // a touchpad scrolls in fractions of a notch
      sNotches += e->wheel.direction == SDL_MOUSEWHEEL_FLIPPED ? -e->wheel.y : e->wheel.y;
      const int whole = static_cast<int>(sNotches);
      sNotches -= static_cast<float>(whole);
      if (whole != 0) {
        portMenuWheel(whole);
      }
    }
    break;
  default:
    break;
  }
}

// The pad buttons a team attack's mouse buttons hold now (input_pc.c: a test script's steps write controller 1
// whole each frame, so it lays these back over them as it does the keyboard's)
extern "C" unsigned portMenuMouseTeamHeld(void) { return sTeamButtons; }

// Tests (input_pc.c's KEYS@cue with kbd or mouse): a team attack's press made by the keyboard's key bound to the
// button on player 1's port (as the window's own key event) or by a mouse click in the picture's middle (this
// file's own handling, as the window's own click). 1 when it was sent.
extern "C" int portBindingsAxisKey(int axis); // bindings.cpp: the key on a stick direction
extern "C" int portTeamTestDevice(int device, unsigned buttons, int down) {
  const unsigned want = (buttons & PAD_BUTTON_B) ? PAD_BUTTON_B : PAD_BUTTON_A;
  if (device == 1 && (buttons & 0x10000u)) { // (input_pc.c's DEVICE_STICK_LEFT: the key on the stick's left)
    const int sc = portBindingsAxisKey(PAD_AXIS_LEFT_X_NEG);
    const char* name = sc > 0 ? SDL_GetScancodeName(static_cast<SDL_Scancode>(sc)) : nullptr;
    return name != nullptr && name[0] != '\0' && portStoryTestKey(name, down);
  }
  if (device == 1) {
    u32 count = 0;
    const PADKeyButtonBinding* keys = PADGetKeyButtonBindings(static_cast<u32>(portInputHomePort()), &count);
    for (u32 i = 0; keys != nullptr && i < count; i++) {
      if (static_cast<unsigned>(keys[i].padButton) == want && keys[i].scancode > 0) {
        const char* name = SDL_GetScancodeName(static_cast<SDL_Scancode>(keys[i].scancode));
        return name != nullptr && name[0] != '\0' && portStoryTestKey(name, down);
      }
    }
    return 0;
  }
  if (device == 3) {
    PortLayout l;
    SDL_Event e{};
    if (!portLayoutGet(&l)) {
      return 0;
    }
    e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
    e.button.button = want == PAD_BUTTON_B ? SDL_BUTTON_RIGHT : SDL_BUTTON_LEFT;
    e.button.down = down != 0;
    e.button.x = l.picX + l.picW * 0.5f;
    e.button.y = l.picY + l.picH * 0.5f;
    e.button.which = 0;
    portMenuMouseEvent(&e);
    return down ? sTeamButtons != 0 : 1;
  }
  return 0;
}
