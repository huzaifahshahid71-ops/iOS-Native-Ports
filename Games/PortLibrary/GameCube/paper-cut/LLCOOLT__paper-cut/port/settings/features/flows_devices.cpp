// Tests: the devices of the device flows (port/src/common/flows_pc.c, an input script's "dev" steps,
// docs/TESTING.md): virtual SDL gamepads plugged in and out and pressed as a player's controller is (the
// same SDL events, so Aurora's controller ports, the join rules and the touch controls' take-over see a
// real controller), keyboard keys pushed through SDL's event queue, and the touch controls' fingers
// (port/touch/touch_overlay.cpp). Nothing here runs without a script asking for it.
#include "port/layout.h"
#include "port/menu_buttons.h"
#include "port/settings.h"
#include "port/story_test.h"
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h"
#endif

#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <dolphin/pad.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" int portInputHomePort(void); // input_pc.c: the keyboard's and touch controls' port

namespace {

constexpr int kPads = 4;
SDL_Joystick* sJoy[kPads + 1]; // (1-4)
// a test pad's stick as a worn or a GameCube controller's reads (portFlowsPadSet's skew= and gate=)
struct StickModel {
  int skewX, skewY; // where the stick rests, percent off centre
  int gate;         // the eight-cornered gate's reach, percent (0 none)
};
StickModel sModel[kPads + 1];

bool named(const char* a, const char* b) { return std::strcmp(a, b) == 0; }

SDL_Gamepad* gamepadOf(int n) {
  if (n < 1 || n > kPads || sJoy[n] == nullptr) {
    return nullptr;
  }
  const SDL_JoystickID id = SDL_GetJoystickID(sJoy[n]);
  SDL_Gamepad* g = SDL_GetGamepadFromID(id);
  return g != nullptr ? g : SDL_OpenGamepad(id);
}

// Aurora's index of test pad n (-1 none yet)
s32 indexOf(int n) {
  SDL_Gamepad* g = gamepadOf(n);
  for (u32 i = 0; g != nullptr && i < PADCount(); i++) {
    if (PADGetSDLGamepadForIndex(i) == g) {
      return static_cast<s32>(i);
    }
  }
  return -1;
}

int portOf(int n) {
  const s32 index = indexOf(n);
  for (u32 p = 0; index >= 0 && p < PAD_CHANMAX; p++) {
    if (PADGetIndexForPort(p) == index) {
      return static_cast<int>(p);
    }
  }
  return -1;
}

// the SDL button a GameCube button name is on this pad (its port's mapping, else the usual layout's)
int nativeOf(int n, const char* key) {
  static const struct {
    const char* name;
    u16 pad;
    int fallback;
  } kKeys[] = {{"a", PAD_BUTTON_A, SDL_GAMEPAD_BUTTON_SOUTH},        {"b", PAD_BUTTON_B, SDL_GAMEPAD_BUTTON_WEST},
               {"x", PAD_BUTTON_X, SDL_GAMEPAD_BUTTON_EAST},         {"y", PAD_BUTTON_Y, SDL_GAMEPAD_BUTTON_NORTH},
               {"start", PAD_BUTTON_START, SDL_GAMEPAD_BUTTON_START}, {"z", PAD_TRIGGER_Z, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER},
               {"dup", PAD_BUTTON_UP, SDL_GAMEPAD_BUTTON_DPAD_UP},   {"ddown", PAD_BUTTON_DOWN, SDL_GAMEPAD_BUTTON_DPAD_DOWN},
               {"dleft", PAD_BUTTON_LEFT, SDL_GAMEPAD_BUTTON_DPAD_LEFT},
               {"dright", PAD_BUTTON_RIGHT, SDL_GAMEPAD_BUTTON_DPAD_RIGHT}};
  if (named(key, "back")) {
    return SDL_GAMEPAD_BUTTON_BACK; // (not a GameCube button: the controller's own)
  }
  if (named(key, "share")) {
    return SDL_GAMEPAD_BUTTON_MISC1; // (Share / Capture: the Ping binding's own by default)
  }
  if (named(key, "paddle1")) {
    return SDL_GAMEPAD_BUTTON_RIGHT_PADDLE1; // (no game button: one a test binds an action to, Stick spin's)
  }
  if (named(key, "rstick") || named(key, "lstick")) {
    // the sticks pressed in (not GameCube buttons: Sprint's, the right one, by default)
    return named(key, "rstick") ? SDL_GAMEPAD_BUTTON_RIGHT_STICK : SDL_GAMEPAD_BUTTON_LEFT_STICK;
  }
  // the button labelled B on this pad (an Xbox pad's right one, a Switch pad's bottom one): menus' back, the one
  // rule (port/include/port/menu_buttons.h); "confirm" the one labelled A
  if (named(key, "cancel") || named(key, "confirm")) {
    SDL_Gamepad* g = gamepadOf(n);
    return g != nullptr ? portMenuRoleButton(named(key, "cancel") ? PORT_MENU_BACK : PORT_MENU_CONFIRM,
                                             static_cast<unsigned>(SDL_GetGamepadID(g)))
                        : -1;
  }
  // the controller's own face buttons by place (Paper Cut's own pages: an Xbox pad's right one, its B, is back)
  if (named(key, "south") || named(key, "east") || named(key, "west") || named(key, "north")) {
    return named(key, "south") ? SDL_GAMEPAD_BUTTON_SOUTH
           : named(key, "east") ? SDL_GAMEPAD_BUTTON_EAST
           : named(key, "west") ? SDL_GAMEPAD_BUTTON_WEST
                                : SDL_GAMEPAD_BUTTON_NORTH;
  }
  for (const auto& k : kKeys) {
    if (!named(key, k.name)) {
      continue;
    }
    const int port = portOf(n);
    u32 count = 0;
    const PADButtonMapping* maps = port >= 0 ? PADGetButtonMappings(static_cast<u32>(port), &count) : nullptr;
    for (u32 i = 0; maps != nullptr && i < count; i++) {
      if (maps[i].padButton == k.pad && maps[i].nativeButton != PAD_NATIVE_BUTTON_INVALID) {
        return static_cast<int>(maps[i].nativeButton);
      }
    }
    return k.fallback;
  }
  return -1;
}

SDL_WindowID windowId() {
  SDL_Window* w = aurora_get_window();
  return w != nullptr ? SDL_GetWindowID(w) : 0;
}

void pushKey(SDL_Scancode sc, bool down) {
  SDL_Event e{};
  e.type = down ? SDL_EVENT_KEY_DOWN : SDL_EVENT_KEY_UP;
  e.key.windowID = windowId();
  e.key.scancode = sc;
  e.key.key = SDL_GetKeyFromScancode(sc, SDL_KMOD_NONE, false);
  e.key.down = down;
  SDL_PushEvent(&e);
}

} // namespace

// test pad n (1-4) plugged in: KIND xbox (the default), ps, switch or deck. 0 when SDL has none to give
extern "C" int portFlowsPadAttach(int n, const char* kind) {
  struct Kind {
    const char* name;
    Uint16 vendor, product;
  };
  static const Kind kKinds[] = {
      {"xbox", 0x045E, 0x02EA}, {"ps", 0x054C, 0x0CE6}, {"switch", 0x057E, 0x2009}, {"deck", 0x28DE, 0x1205}};
  if (n < 1 || n > kPads || sJoy[n] != nullptr) {
    return 0;
  }
  Kind k = kKinds[0];
  for (const Kind& c : kKinds) {
    if (kind != nullptr && named(kind, c.name)) {
      k = c;
    }
  }
  // (an offscreen run's window never has the focus: SDL drops a controller's presses without it)
  SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
  static char names[kPads + 1][32];
  std::snprintf(names[n], sizeof(names[n]), "Paper Cut flow pad %d", n);
  SDL_VirtualJoystickDesc desc;
  SDL_INIT_INTERFACE(&desc);
  desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
  desc.vendor_id = k.vendor;
  desc.product_id = k.product;
  desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
  desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
  desc.button_mask = (1u << SDL_GAMEPAD_BUTTON_COUNT) - 1;
  desc.axis_mask = (1u << SDL_GAMEPAD_AXIS_COUNT) - 1;
  desc.name = names[n];
  const SDL_JoystickID id = SDL_AttachVirtualJoystick(&desc);
  sJoy[n] = id != 0 ? SDL_OpenJoystick(id) : nullptr;
  if (sJoy[n] == nullptr) {
    std::printf("[flows] pad %d: no virtual controller (%s)\n", n, SDL_GetError());
    return 0;
  }
  SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
  SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
  return 1;
}

// test pad n unplugged (a controller switched off)
extern "C" void portFlowsPadDetach(int n) {
  if (n < 1 || n > kPads || sJoy[n] == nullptr) {
    return;
  }
  const SDL_JoystickID id = SDL_GetJoystickID(sJoy[n]);
  SDL_CloseJoystick(sJoy[n]);
  sJoy[n] = nullptr;
  SDL_DetachVirtualJoystick(id);
}

// KEYS (GameCube names joined with '+': a b x y z l r start dup ddown dleft dright, back, share, left right up
// down for the stick and cleft cright cup cdown for the C-stick at full tilt) held (down 1) or let go (0) on test pad n. 0 when a key is unknown
//
// A stick that isn't a new controller's (stick calibration's tests, port/include/port/stick_cal.h): lx=P ly=P
// (the stick) and cx=P cy=P (the C-stick) put an axis at P percent of its travel (-100..100, y up) while held;
// skew=PX:PY makes test pad n's stick rest PX, PY percent off centre and gate=P gives both its sticks an
// eight-cornered gate that reaches P percent (a GameCube controller's, a worn stick's): both stay until set
// again (skew=0:0, gate=0), and every stick key after them, the named directions too, goes through them.
extern "C" int portFlowsPadSet(int n, const char* keys, int down) {
  if (n < 1 || n > kPads || sJoy[n] == nullptr) {
    return 0;
  }
  char list[64];
  std::snprintf(list, sizeof(list), "%s", keys);
  int ok = 1;
  StickModel& model = sModel[n];
  float want[2][2] = {{0.f, 0.f}, {0.f, 0.f}}; // the stick's and the C-stick's x, y asked for, percent, y up
  bool touched[2] = {false, false}, raw[2] = {false, false};
  for (char* k = std::strtok(list, "+"); k != nullptr; k = std::strtok(nullptr, "+")) {
    const Sint16 full = down ? SDL_JOYSTICK_AXIS_MAX : 0, fullNeg = down ? SDL_JOYSTICK_AXIS_MIN : 0;
    int px = 0, py = 0;
    if (std::sscanf(k, "skew=%d:%d", &px, &py) == 2) {
      model.skewX = px;
      model.skewY = py;
      touched[0] = true;
      continue;
    }
    if (std::sscanf(k, "gate=%d", &px) == 1) {
      model.gate = px > 0 && px < 100 ? px : 0;
      touched[0] = touched[1] = true;
      continue;
    }
    if ((k[0] == 'l' || k[0] == 'c') && (k[1] == 'x' || k[1] == 'y') && k[2] == '=') {
      const int st = k[0] == 'c' ? 1 : 0;
      want[st][k[1] == 'y' ? 1 : 0] = down ? static_cast<float>(std::atoi(k + 3)) : 0.f;
      touched[st] = raw[st] = true;
      continue;
    }
    if (named(k, "left") || named(k, "right") || named(k, "up") || named(k, "down")) {
      want[0][named(k, "up") || named(k, "down") ? 1 : 0] = !down ? 0.f : named(k, "left") || named(k, "down") ? -100.f : 100.f;
      touched[0] = true;
    } else if (named(k, "cleft") || named(k, "cright") || named(k, "cup") || named(k, "cdown")) {
      want[1][named(k, "cup") || named(k, "cdown") ? 1 : 0] = !down ? 0.f : named(k, "cleft") || named(k, "cdown") ? -100.f : 100.f;
      touched[1] = true;
    }
    if (named(k, "left") || named(k, "right")) {
      SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_LEFTX, named(k, "left") ? fullNeg : full);
    } else if (named(k, "up") || named(k, "down")) {
      SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_LEFTY, named(k, "up") ? fullNeg : full);
    } else if (named(k, "cleft") || named(k, "cright")) {
      SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_RIGHTX, named(k, "cleft") ? fullNeg : full);
    } else if (named(k, "cup") || named(k, "cdown")) {
      SDL_SetJoystickVirtualAxis(sJoy[n], SDL_GAMEPAD_AXIS_RIGHTY, named(k, "cup") ? fullNeg : full);
    } else if (named(k, "l") || named(k, "r")) {
      SDL_SetJoystickVirtualAxis(sJoy[n], named(k, "l") ? SDL_GAMEPAD_AXIS_LEFT_TRIGGER : SDL_GAMEPAD_AXIS_RIGHT_TRIGGER,
                                 down ? SDL_JOYSTICK_AXIS_MAX : SDL_JOYSTICK_AXIS_MIN);
    } else if (const int b = nativeOf(n, k); b >= 0) {
      SDL_SetJoystickVirtualButton(sJoy[n], b, down != 0);
    } else {
      ok = 0;
    }
  }
  // a stick given by percent, or one of a pad with a skew or a gate: written whole, through them (over what
  // the named directions wrote above)
  for (int st = 0; st < 2; st++) {
    const bool skewed = st == 0 && (model.skewX != 0 || model.skewY != 0);
    if (!touched[st] || !(raw[st] || skewed || model.gate != 0)) {
      continue;
    }
    float x = want[st][0], y = want[st][1];
    const float m = std::sqrt(x * x + y * y);
    if (model.gate != 0 && m > 0.f) {
      // the gate's edge this way: corners every 45 degrees at gate percent, straight between
      const float kHalf = 0.39269908f;
      float a = std::atan2(y, x);
      if (a < 0.f) {
        a += 6.2831853f;
      }
      const float edge = static_cast<float>(model.gate) * std::cos(kHalf) / std::cos(std::fmod(a, 2.f * kHalf) - kHalf);
      if (m > edge) {
        x *= edge / m;
        y *= edge / m;
      }
    }
    if (skewed) {
      x += static_cast<float>(model.skewX);
      y += static_cast<float>(model.skewY);
    }
    auto axis = [](float percent) {
      const float v = percent * 327.67f;
      return static_cast<Sint16>(v < -32767.f ? -32767.f : v > 32767.f ? 32767.f : v);
    };
    SDL_SetJoystickVirtualAxis(sJoy[n], st == 0 ? SDL_GAMEPAD_AXIS_LEFTX : SDL_GAMEPAD_AXIS_RIGHTX, axis(x));
    SDL_SetJoystickVirtualAxis(sJoy[n], st == 0 ? SDL_GAMEPAD_AXIS_LEFTY : SDL_GAMEPAD_AXIS_RIGHTY, axis(-y)); // (SDL's y is down)
  }
  return ok;
}

// test pad n's controller port now (0-3), -1 none (not plugged in, or no player's)
extern "C" int portFlowsPadPort(int n) { return portOf(n); }

// a keyboard key held (down 1) or let go: a GameCube button's name (a b x y z l r start, left right up down:
// the stick), as the keyboard's port has it bound, or esc, enter, tab, f1. 0 when it has no key
extern "C" int portFlowsKey(const char* key, int down) {
  static const struct {
    const char* name;
    SDL_Scancode sc;
  } kRaw[] = {{"esc", SDL_SCANCODE_ESCAPE}, {"enter", SDL_SCANCODE_RETURN}, {"tab", SDL_SCANCODE_TAB},
              {"f1", SDL_SCANCODE_F1},      {"backspace", SDL_SCANCODE_BACKSPACE},
              // (the Settings tab's sub-tabs: Page Up and Page Down, or Shift with the arrow keys themselves, whatever
              // the stick is bound to: dev key shift+arrowright)
              {"pageup", SDL_SCANCODE_PAGEUP}, {"pagedown", SDL_SCANCODE_PAGEDOWN}, {"shift", SDL_SCANCODE_LSHIFT},
              {"arrowleft", SDL_SCANCODE_LEFT}, {"arrowright", SDL_SCANCODE_RIGHT},
              // (the arrow keys themselves on the full settings page: "down" is the stick's first key, S by default,
              // which Dear ImGui's lists never move by; grad_practice_lag_in_keys)
              {"arrowup", SDL_SCANCODE_UP}, {"arrowdown", SDL_SCANCODE_DOWN}};
  for (const auto& r : kRaw) {
    if (named(key, r.name)) {
      pushKey(r.sc, down != 0);
      return 1;
    }
  }
  // any key by SDL's name (sc:Space, sc:Keypad_8: '_' for a space), whatever the game's buttons are bound to (a
  // rebinding's old default key, keybind_battle_rebound), held for the bindings too as kb_ is
  if (std::strncmp(key, "sc:", 3) == 0 && key[3] != '\0') {
    return portStoryTestKey(key + 3, down) ? 1 : 0;
  }
  // a letter key itself, whatever the game's buttons are bound to (kb_b: B, Battle status's default key)
  // (through the scripts' own key, story_test_aurora.c: SDL_PushEvent leaves SDL_GetKeyboardState alone, so a polled
  // action's key held, Stick spin's N, was never seen held by the bindings; that one marks it held for them too)
  if (std::strncmp(key, "kb_", 3) == 0 && key[3] >= 'a' && key[3] <= 'z' && key[4] == '\0') {
    const SDL_Scancode sc = static_cast<SDL_Scancode>(SDL_SCANCODE_A + (key[3] - 'a'));
    if (!portStoryTestKey(SDL_GetScancodeName(sc), down)) {
      pushKey(sc, down != 0);
    }
    return 1;
  }
  static const struct {
    const char* name;
    u16 pad;
  } kButtons[] = {{"a", PAD_BUTTON_A},       {"b", PAD_BUTTON_B},   {"x", PAD_BUTTON_X},    {"y", PAD_BUTTON_Y},
                  {"start", PAD_BUTTON_START}, {"z", PAD_TRIGGER_Z}, {"l", PAD_TRIGGER_L},  {"r", PAD_TRIGGER_R},
                  {"dup", PAD_BUTTON_UP},    {"ddown", PAD_BUTTON_DOWN}};
  static const struct {
    const char* name;
    PADAxis axis;
  } kAxes[] = {{"left", PAD_AXIS_LEFT_X_NEG}, {"right", PAD_AXIS_LEFT_X_POS}, {"up", PAD_AXIS_LEFT_Y_POS},
               {"down", PAD_AXIS_LEFT_Y_NEG}};
  const u32 port = static_cast<u32>(portInputHomePort());
  for (const auto& b : kButtons) {
    if (!named(key, b.name)) {
      continue;
    }
    u32 count = 0;
    const PADKeyButtonBinding* keys = PADGetKeyButtonBindings(port, &count);
    for (u32 i = 0; keys != nullptr && i < count; i++) {
      if (keys[i].padButton == b.pad && keys[i].scancode > 0 && keys[i].scancode < SDL_SCANCODE_COUNT) {
        pushKey(static_cast<SDL_Scancode>(keys[i].scancode), down != 0);
        return 1;
      }
    }
    return 0;
  }
  for (const auto& a : kAxes) {
    if (!named(key, a.name)) {
      continue;
    }
    u32 count = 0;
    const PADKeyAxisBinding* axes = PADGetKeyAxisBindings(port, &count);
    for (u32 i = 0; axes != nullptr && i < count; i++) {
      if (axes[i].padAxis == a.axis && axes[i].scancode > 0 && axes[i].scancode < SDL_SCANCODE_COUNT) {
        pushKey(static_cast<SDL_Scancode>(axes[i].scancode), down != 0);
        return 1;
      }
    }
    return 0;
  }
  return 0;
}

// letters typed on the keyboard (SDL's text input, as a real keyboard's typing gives it: what the Start menu's
// on-screen keyboards read, port/settings/features/menu_typing.cpp): 0 when there is no window
extern "C" int portFlowsText(const char* text) {
  static char sText[8][64]; // (SDL keeps the pointer until the event is read: a few kept in turn)
  static int sNext;
  SDL_Window* w = aurora_get_window();
  if (w == nullptr || text == nullptr) {
    return 0;
  }
  char* keep = sText[sNext];
  sNext = (sNext + 1) % 8;
  std::snprintf(keep, sizeof(sText[0]), "%s", text);
  SDL_Event e{};
  e.type = SDL_EVENT_TEXT_INPUT;
  e.text.windowID = SDL_GetWindowID(w);
  e.text.text = keep;
  return SDL_PushEvent(&e) ? 1 : 0;
}

// the game's 2D units (608 x 480 about the middle at 4:3, y up; wider with widescreen) -> window fraction, as the
// pointer is read back (port/src/common/menu_tap_pc.c pointerAt; the picture's place: port/layout.h)
extern "C" float portWidescreenEdgeScale(void);
extern "C" int portFlowsGameToWindow(float gx, float gy, float* fx, float* fy) {
  PortLayout l;
  SDL_Window* w = aurora_get_window();
  int ww = 0, wh = 0;
  if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 || wh <= 0 || !portLayoutGet(&l) ||
      l.picW <= 0.f || l.picH <= 0.f) {
    return 0;
  }
  const float nx = gx / (608.0f * portWidescreenEdgeScale()) + 0.5f;
  const float ny = 0.5f - gy / 480.0f;
  *fx = (l.picX + nx * l.picW) / static_cast<float>(ww);
  *fy = (l.picY + ny * l.picH) / static_cast<float>(wh);
  return 1;
}

// the mouse moved to window fraction x, y with no button, as SDL gives a real mouse's: 0 without a window
extern "C" int portFlowsMouseMove(float x, float y) {
  SDL_Window* w = aurora_get_window();
  int ww = 0, wh = 0;
  if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 || wh <= 0) {
    return 0;
  }
  SDL_Event m{};
  m.type = SDL_EVENT_MOUSE_MOTION;
  m.motion.timestamp = SDL_GetTicksNS();
  m.motion.windowID = SDL_GetWindowID(w);
  m.motion.which = 0; // (a mouse's, not a touch's)
  m.motion.x = x * static_cast<float>(ww);
  m.motion.y = y * static_cast<float>(wh);
  return SDL_PushEvent(&m) ? 1 : 0;
}

// the mouse's LEFT (button 1), MIDDLE (2) or RIGHT (3) button down (1) or up (0) at window fraction x, y, as SDL gives a
// real mouse's (the pointer moved there first): 0 without a window
extern "C" int portFlowsMouse(float x, float y, int button, int down) {
  SDL_Window* w = aurora_get_window();
  int ww = 0, wh = 0;
  if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 || wh <= 0) {
    return 0;
  }
  SDL_Event m{};
  m.type = SDL_EVENT_MOUSE_MOTION;
  m.motion.windowID = SDL_GetWindowID(w);
  m.motion.x = x * static_cast<float>(ww);
  m.motion.y = y * static_cast<float>(wh);
  SDL_PushEvent(&m);
  SDL_Event e{};
  e.type = down ? SDL_EVENT_MOUSE_BUTTON_DOWN : SDL_EVENT_MOUSE_BUTTON_UP;
  e.button.timestamp = SDL_GetTicksNS();
  e.button.windowID = SDL_GetWindowID(w);
  e.button.which = 0; // (a mouse's, not a touch's SDL_TOUCH_MOUSEID)
  e.button.button =
      static_cast<Uint8>(button == 2 ? SDL_BUTTON_MIDDLE : button == 3 ? SDL_BUTTON_RIGHT
                         : button == 4 ? SDL_BUTTON_X1 : SDL_BUTTON_LEFT); // (4: the side button, the back one)
  e.button.down = down != 0;
  e.button.clicks = 1;
  e.button.x = m.motion.x;
  e.button.y = m.motion.y;
  return SDL_PushEvent(&e) ? 1 : 0;
}

// the touch controls: -1 none in this build, else drawn now (1) or hidden (0)
extern "C" int portFlowsTouchShown(void) {
#ifdef PORT_TOUCH_OVERLAY
  return portTouchTestShown();
#else
  return -1;
#endif
}

// the touch controls watched over the next frames (portTouchTestStill): 0 in a build without them
extern "C" int portFlowsTouchStill(int frames) {
#ifdef PORT_TOUCH_OVERLAY
  portTouchTestStill(frames);
  return 1;
#else
  (void)frames;
  return 0;
#endif
}


extern "C" int portSettingsPageIsOpen(void); // settings_ui.cpp

// the settings page (F1) is open
extern "C" int portFlowsPageOpen(void) { return portSettingsPageIsOpen(); }

// the touch layout editor: open (1), closed (0), -1 none in this build; open asks it open (as its button)
extern "C" int portFlowsEditor(int open) {
#ifdef PORT_TOUCH_OVERLAY
  if (open) {
    portTouchEditRequest();
  }
  return portTouchTestEditing();
#else
  (void)open;
  return -1;
#endif
}

// a touch control drawn now covers window fraction x, y (0 in a build without them)
extern "C" int portFlowsTouchCovered(float x, float y) {
#ifdef PORT_TOUCH_OVERLAY
  return portTouchTestCovered(x, y);
#else
  (void)x;
  (void)y;
  return 0;
#endif
}

// a finger on touch control NAME (portTouchTestControl), or (NAME null) at window fraction x, y (down 2: the
// finger down moved there): 0 none
extern "C" int portFlowsTouch(const char* name, float x, float y, int down) {
#ifdef PORT_TOUCH_OVERLAY
  if (name == nullptr) {
    portTouchTestFinger(x, y, down);
    return 1;
  }
  return portTouchTestControl(name, down);
#else
  (void)name;
  (void)x;
  (void)y;
  (void)down;
  return 0;
#endif
}
