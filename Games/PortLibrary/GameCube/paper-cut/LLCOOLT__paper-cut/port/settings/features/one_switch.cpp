// One-switch play (port/include/port/one_switch.h), Aurora's side: the settings rows, the switch read from every
// device (a key, the mouse, a finger, a controller's face buttons), Paper Cut's own pages scanned through Dear
// ImGui's navigation, and the cue over the picture. The game's menus: port/src/common/one_switch_pc.c.
//
// The switch: Space, Enter, any mouse button, a finger on the screen, a controller's face buttons. With it on,
// a mouse click or a tap is the switch alone (not a click on a row or an on-screen button), so a player whose
// switch is a mouse or the screen picks what the scan is on. F1, a controller's Back and three fingers still
// open the settings page; the Start menu's Settings tab has the same rows.
//
// Dear ImGui's pages (the launcher, the settings page; whatever calls portMenuUiFrame): the focus steps down a
// row each scan period (Down; at the page's end, Home: back to its first row), a press let go is Space (the
// focused row's own action), a long hold Escape (back, or the page closed). The switch's own events are taken
// out of Dear ImGui's queue, so a press is never also a click where the mouse happens to be.
#include "port/one_switch.h"
#include "port/settings.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include <dolphin/vi.h>
#include <imgui.h>
#include <imgui_internal.h> // ImGuiContext::InputEventsQueue, NavId
#include <cmath>
#include <cstdio>

namespace {

int* sOn;
int* sScanMs;

// the switch held, by device (the game's side reads the controllers itself)
unsigned sKeys;   // bit 0 Space, 1 Enter, 2 the keypad's Enter
unsigned sMouse;  // mouse buttons
int sFingers;
int sPads;        // controller face buttons (Dear ImGui's pages only)

// Dear ImGui's pages
Uint64 sUiTicks;       // the last frame a page had the controls
bool sUiHeld;
Uint64 sUiDownAt;
bool sUiBackDone;
Uint64 sUiStepAt;      // the last step (or pick)
ImGuiID sUiLastNav;    // the focus at the last step
bool sUiStepped;

void declare() {
  if (sOn == nullptr) {
    sOn = portSettingsDeclare("one_switch", 0, 0, 1);
    sScanMs = portSettingsDeclare("one_switch_scan_ms", 1200, 400, 4000);
  }
}

// on, and its Lab on too (one_switch_pc.c's portOneSwitchOn): a Lab switched off leaves the switch's clicks,
// taps and keys alone, no scan, no cue
bool on() {
  declare();
  return portOneSwitchOn() != 0;
}

bool uiActive() { return sUiTicks != 0 && SDL_GetTicks() - sUiTicks < 250; }

// this event's part in the switch: 1 down, -1 up, 0 none; *dev the device bit it moves
int switchEvent(const SDL_Event* e, unsigned** set, unsigned* bit, int** count, bool* touchMouse) {
  *set = nullptr;
  *count = nullptr;
  *touchMouse = false;
  switch (e->type) {
  case SDL_EVENT_KEY_DOWN:
  case SDL_EVENT_KEY_UP: {
    const SDL_Keycode k = e->key.key;
    const unsigned b = k == SDLK_SPACE ? 1u : k == SDLK_RETURN ? 2u : k == SDLK_KP_ENTER ? 4u : 0u;
    if (b == 0 || (e->type == SDL_EVENT_KEY_DOWN && e->key.repeat)) {
      return 0;
    }
    *set = &sKeys;
    *bit = b;
    return e->type == SDL_EVENT_KEY_DOWN ? 1 : -1;
  }
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
  case SDL_EVENT_MOUSE_BUTTON_UP:
    if (e->button.which == SDL_TOUCH_MOUSEID) {
      *touchMouse = true; // (a finger's copy: the finger itself counts)
      return 0;
    }
    *set = &sMouse;
    *bit = 1u << (e->button.button & 31);
    return e->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? 1 : -1;
  case SDL_EVENT_FINGER_DOWN:
    *count = &sFingers;
    return 1;
  case SDL_EVENT_FINGER_UP:
  case SDL_EVENT_FINGER_CANCELED:
    *count = &sFingers;
    return -1;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
  case SDL_EVENT_GAMEPAD_BUTTON_UP:
    if (e->gbutton.button != SDL_GAMEPAD_BUTTON_SOUTH && e->gbutton.button != SDL_GAMEPAD_BUTTON_EAST &&
        e->gbutton.button != SDL_GAMEPAD_BUTTON_WEST && e->gbutton.button != SDL_GAMEPAD_BUTTON_NORTH) {
      return 0;
    }
    *count = &sPads;
    return e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN ? 1 : -1;
  default:
    return 0;
  }
}

// the switch's own input taken out of Dear ImGui's queue (its backend queued it as the event was polled; the
// next frame hasn't read it yet): the switch never clicks under the mouse, nor activates twice
void dropFromImGui() {
  ImGuiContext* ctx = ImGui::GetCurrentContext();
  if (ctx == nullptr) {
    return;
  }
  ImVector<ImGuiInputEvent>& q = ctx->InputEventsQueue;
  for (int i = 0; i < q.Size;) {
    const ImGuiInputEvent& ev = q[i];
    const bool drop =
        ev.Type == ImGuiInputEventType_MouseButton ||
        (ev.Type == ImGuiInputEventType_Key &&
         (ev.Key.Key == ImGuiKey_Space || ev.Key.Key == ImGuiKey_Enter || ev.Key.Key == ImGuiKey_KeypadEnter ||
          ev.Key.Key == ImGuiKey_GamepadFaceDown || ev.Key.Key == ImGuiKey_GamepadFaceRight ||
          ev.Key.Key == ImGuiKey_GamepadFaceLeft || ev.Key.Key == ImGuiKey_GamepadFaceUp));
    if (drop) {
      q.erase(q.Data + i);
    } else {
      i++;
    }
  }
}

void press(ImGuiKey key) {
  ImGuiIO& io = ImGui::GetIO();
  io.AddKeyEvent(key, true);
  io.AddKeyEvent(key, false); // (the queue trickles: down this frame, up the next)
}

// the cue: a ring round the next step (its arc filling to the step), an arrow its way, and while the switch is
// held a second ring filling towards back; low on the left, clear of the HUD's middle
void drawCue(int way, float step, float hold) {
  const ImVec2 display = ImGui::GetIO().DisplaySize;
  // in the page's margin, low on the left, its hold ring clear of the page's frame (at /22 and 1.8 in it lay on the
  // frame's corner: u13_a; the page leaves ~100 px of 1280 at its side)
  const float u = std::fmin(display.x, display.y) / 32.f;
  const ImVec2 c(std::fmin(u * 2.2f, display.x * 0.039f), display.y - u * 1.7f);
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  const float pi = 3.14159265f;
  dl->AddCircleFilled(c, u * 1.15f, IM_COL32(0, 0, 0, 150), 40);
  dl->AddCircle(c, u, IM_COL32(255, 255, 255, 90), 40, u * 0.14f);
  if (step > 0.f) {
    dl->PathArcTo(c, u, -pi * 0.5f, -pi * 0.5f + 2.f * pi * std::fmin(step, 1.f), 40);
    dl->PathStroke(IM_COL32(120, 210, 255, 240), 0, u * 0.18f);
  }
  // the way: an arrow (down, or right)
  const float a = u * 0.45f;
  if (way == 2) {
    dl->AddTriangleFilled(ImVec2(c.x + a, c.y), ImVec2(c.x - a * 0.6f, c.y - a * 0.8f), ImVec2(c.x - a * 0.6f, c.y + a * 0.8f),
                          IM_COL32(255, 255, 255, 235));
  } else {
    dl->AddTriangleFilled(ImVec2(c.x, c.y + a), ImVec2(c.x - a * 0.8f, c.y - a * 0.6f), ImVec2(c.x + a * 0.8f, c.y - a * 0.6f),
                          IM_COL32(255, 255, 255, 235));
  }
  if (hold > 0.f) {
    dl->PathArcTo(c, u * 1.35f, -pi * 0.5f, -pi * 0.5f + 2.f * pi * std::fmin(hold, 1.f), 40);
    dl->PathStroke(hold >= 1.f ? IM_COL32(255, 200, 80, 250) : IM_COL32(255, 200, 80, 170), 0, u * 0.16f);
  }
}

void overlay(int pageOpen) {
  if (!on()) {
    return;
  }
  float step = 0.f, hold = 0.f;
  if (pageOpen || uiActive()) {
    if (!uiActive()) {
      return;
    }
    const Uint64 now = SDL_GetTicks();
    step = static_cast<float>(now - sUiStepAt) / static_cast<float>(*sScanMs);
    hold = sUiHeld ? static_cast<float>(now - sUiDownAt) / static_cast<float>(ONE_SWITCH_HOLD_MS) : 0.f;
    drawCue(1, sUiHeld ? 0.f : step, hold);
    return;
  }
  const int way = portOneSwitchCue(&step, &hold);
  if (way != 0) {
    // over the game, in its look (port/ui_kit.h; 2D units): a small window low on the left with the stick's
    // picture tilted the way the scan goes, a ring of dots filling to the next step, and an outer gold ring
    // filling while the switch is held towards back
    constexpr float kS = 64.f, kR = 22.f;
    const float x = -portUiSafeHalfWidth() + 16.f, top = portUiSafeBottom() + 16.f + kS;
    const float cx = x + kS * 0.5f, cy = top - kS * 0.5f;
    portUiPostWindow("oneswitch", x, top, kS, kS, PORT_UI_WHITE);
    portUiPostIcon("oneswitch", cx, cy, portUiPadIcon(way == 2 ? 0x80000 : 0x20000, 1), 0.9f, 0xFFu);
    constexpr int kDots = 16;
    const int lit = static_cast<int>(std::fmin(step, 1.f) * kDots + 0.5f);
    const int held = static_cast<int>(std::fmin(hold, 1.f) * kDots + 0.5f);
    for (int i = 0; i < kDots; i++) {
      const float a = 1.5707963f - 6.2831853f * static_cast<float>(i) / kDots; // (from the top, clockwise)
      portUiPostFlat("oneswitch", cx + std::cos(a) * kR - 2.5f, cy + std::sin(a) * kR + 2.5f, 5.f, 5.f,
                     i < lit ? PORT_UI_TAB : 0xD8D8D8FFu, 2.5f);
      if (i < held) {
        portUiPostFlat("oneswitch", cx + std::cos(a) * (kR + 9.f) - 3.f, cy + std::sin(a) * (kR + 9.f) + 3.f, 6.f,
                       6.f, hold >= 1.f ? 0xF8C030FFu : 0xE8B860FFu, 3.f);
      }
    }
  }
}

const bool sAdded = [] {
  declare();
  portSettingsAddToggle(
      "Accessibility", "One-switch play",
      "Play menus and battle commands with one button: the highlight moves by itself, a press "
      "picks and a hold goes back. The button: any face button, Space, Enter, a click or a tap. Action "
      "commands are done for you; walking around still uses A.",
      0, "one_switch",
      "one switch single switch scanning scan accessibility access switch button one button motor cerebral palsy");
  portSettingsAddSlider("Accessibility", "Scan speed",
                        "How long the focus stays on each choice in One-switch play before moving on.", 0,
                        "one_switch_scan_ms", 400, 4000, "%d ms",
                        "one switch scan speed scanning interval delay accessibility");
  portSettingsAddOverlay(overlay, nullptr);
  return true;
}();

} // namespace

// vi_aurora.c handleEvents, each SDL event first: 2 when it is the switch's on a Dear ImGui page (nothing else
// has it), 1 when it is the switch's by the mouse or a finger in the game (the settings page sees it, the
// game's mouse and touch controls don't), else 0
extern "C" int portOneSwitchEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  unsigned* set;
  unsigned bit = 0;
  int* count;
  bool touchMouse;
  if (!on()) {
    sKeys = sMouse = 0;
    sFingers = sPads = 0;
    gPortOneSwitchHeld = 0;
    return 0;
  }
  const int dir = switchEvent(e, &set, &bit, &count, &touchMouse);
  if (dir == 0 && !touchMouse) {
    return 0;
  }
  if (set != nullptr) {
    *set = dir > 0 ? (*set | bit) : (*set & ~bit);
  } else if (count != nullptr) {
    *count = dir > 0 ? *count + 1 : (*count > 0 ? *count - 1 : 0);
  }
  gPortOneSwitchHeld = sKeys != 0 || sMouse != 0 || sFingers > 0;
  if (uiActive()) {
    dropFromImGui();
    return 2; // (nothing else: not the page's confirm, the page's touch, the game's list under the mouse)
  }
  // the game's: the mouse and fingers are the switch alone (not a row clicked, not an on-screen button); keys
  // and controller buttons go on (the pad's are taken over in one_switch_pc.c), and the settings page still
  // sees every event (its three-finger tap)
  const bool pointer = touchMouse || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_BUTTON_UP ||
                       e->type == SDL_EVENT_FINGER_DOWN || e->type == SDL_EVENT_FINGER_UP ||
                       e->type == SDL_EVENT_FINGER_CANCELED;
  return pointer ? 1 : 0;
}

// menu_buttons.cpp portMenuUiFrame: a Dear ImGui page has the controls this frame (the launcher, the settings
// page, their questions): its scan, the switch's Space and Escape
extern "C" void portOneSwitchUiFrame(void) {
  if (!on() || ImGui::GetCurrentContext() == nullptr) {
    sUiTicks = 0;
    return;
  }
  const Uint64 now = SDL_GetTicks();
  if (!uiActive()) {
    sUiStepAt = now; // (a page just shown: a full period on its first row)
    sUiStepped = false;
  }
  sUiTicks = now;
  gPortOneSwitchUiAt = VIGetRetraceCount();
  const bool held = sKeys != 0 || sMouse != 0 || sFingers > 0 || sPads > 0;
  ImGuiContext& g = *ImGui::GetCurrentContext();
  if (held && !sUiHeld) {
    sUiDownAt = now;
    sUiBackDone = false;
  }
  if (held && !sUiBackDone && now - sUiDownAt >= ONE_SWITCH_HOLD_MS) {
    sUiBackDone = true;
    press(ImGuiKey_Escape);
    std::printf("[one switch] held: Escape (page)\n");
    std::fflush(stdout);
  }
  if (!held && sUiHeld) {
    if (!sUiBackDone) {
      ImGui::SetNavCursorVisible(true);
      press(ImGuiKey_Space);
      std::printf("[one switch] pick: Space (page)\n");
      std::fflush(stdout);
    }
    sUiStepAt = now;
    sUiStepped = false;
  }
  sUiHeld = held;
  if (held) {
    sUiStepAt = now;
    return;
  }
  if (now - sUiStepAt >= static_cast<Uint64>(*sScanMs)) {
    sUiStepAt = now;
    ImGui::SetNavCursorVisible(true);
    // the last step didn't move the focus: the page's end, back to its top
    const bool atEnd = sUiStepped && g.NavId == sUiLastNav && g.NavId != 0;
    press(atEnd ? ImGuiKey_Home : ImGuiKey_DownArrow);
    sUiLastNav = g.NavId;
    sUiStepped = !atEnd;
    std::printf("[one switch] step %s (page)\n", atEnd ? "to the top" : "down");
    std::fflush(stdout);
  }
}
