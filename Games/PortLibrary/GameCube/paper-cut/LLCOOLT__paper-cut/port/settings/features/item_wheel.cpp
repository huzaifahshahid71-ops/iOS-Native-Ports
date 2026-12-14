// The item wheel (port/include/port/item_wheel.h): hold the game's Z in the field (a controller's right shoulder,
// the touch controls' Z button), the game's R until Mario can turn to paper (a controller's right trigger, the
// keyboard's 3, the touch controls' R button), or the Item wheel binding (I) and a ring of the
// bag's field items opens; point with a stick, the movement keys, the mouse or a finger and let go, or click
// or tap one. Drawn by the game in its own look (port/ui_kit.h: small windows with the items' icons round the
// picture's middle, the game's font; the kit keeps the game's random numbers). The game side, when it opens and
// what the choice does, is port/src/common/item_wheel_pc.c.
#include "port/item_wheel.h"
#include "port/text_scale.h"
#include "port/layout.h"
#include "port/pou.h"
#include "port/wheel_options.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdio>
#include <string>

namespace {

constexpr float kPi = 3.14159265f;

struct Ring {
  bool open = false;
  float mouseX = 0.f, mouseY = 0.f; // where the mouse was as it opened
  float cx = 0.f, cy = 0.f, radius = 0.f, slotR = 0.f;
  int n = 0;
  bool options = false; // the Options prompt is drawn: its box in window points (left, top, right, bottom)
  float optionsBox[4] = {0.f, 0.f, 0.f, 0.f};
} sRing;

// the slot under (x, y) in window pixels, or -1
int slotAt(float x, float y) {
  if (!sRing.open || sRing.n <= 0) {
    return -1;
  }
  for (int i = 0; i < sRing.n; i++) {
    const float a = -kPi * 0.5f + 2.f * kPi * i / sRing.n;
    const float sx = sRing.cx + std::cos(a) * sRing.radius, sy = sRing.cy + std::sin(a) * sRing.radius;
    if ((x - sx) * (x - sx) + (y - sy) * (y - sy) <= sRing.slotR * sRing.slotR * 1.4f) {
      return i;
    }
  }
  return -1;
}

// the wheel's label: one line in a small window just under the picture's middle (Mario's feet in the field), so
// he stays in view; narrowed to fit between the ring's slots
void label(const char* group, const char* text, float ring) {
  constexpr float kTop = -76.f; // (under the party's feet, not on them)
  const float kScale = 0.6f * portUiReadScaleMm(2.2f); // (a size to read on the screen's real size: a phone held upright)
  const float room = ring * 1.5f;
  const float w = std::min(room, std::max(portUiMeasure(text, kScale), 90.f)) + 24.f, h = 24.f * kScale + 14.f;
  portUiPostWindow(group, -w * 0.5f, kTop, w, h, PORT_UI_WHITE);
  portUiPostText(group, 0.f, kTop - 6.f, kScale, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE, room, text);
}

void draw(int pageOpen) {
  PortItemWheelEntry e[PORT_ITEM_WHEEL_MAX];
  int n = 0, choice = -1, target = 0;
  const bool open = !pageOpen && portItemWheelState(e, PORT_ITEM_WHEEL_MAX, &n, &choice, &target) && n > 0;
  if (open && !sRing.open) {
    SDL_GetMouseState(&sRing.mouseX, &sRing.mouseY);
  }
  sRing.open = open;
  sRing.options = false;
  if (!open) {
    return;
  }
  PortLayout l;
  if (!portLayoutGet(&l) || l.picW <= 0.f || ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  sRing.n = n;
  sRing.cx = l.picX + l.picW * 0.5f;
  sRing.cy = l.picY + l.picH * 0.5f;
  sRing.radius = std::min(l.picW, l.picH) * (n > 8 ? 0.36f : 0.3f);
  sRing.slotR = std::min(sRing.radius * (n > 8 ? 0.22f : 0.26f), sRing.radius * std::sin(kPi / n) * 0.95f);
  const ImVec2 c(sRing.cx, sRing.cy);

  // the mouse, once it moved: the slot nearest its direction from the middle
  float mx = 0.f, my = 0.f;
  SDL_GetMouseState(&mx, &my);
  if (std::fabs(mx - sRing.mouseX) + std::fabs(my - sRing.mouseY) > 20.f) {
    const float dx = mx - c.x, dy = my - c.y;
    if (dx * dx + dy * dy > sRing.radius * sRing.radius * 0.09f) {
      float a = std::atan2(dy, dx) + kPi * 0.5f;
      while (a < 0.f) {
        a += 2.f * kPi;
      }
      const int slot = static_cast<int>(std::floor(a / (2.f * kPi / n) + 0.5f)) % n;
      if (slot != choice) {
        portItemWheelPoint(slot, 0);
        choice = slot;
      }
    }
  }

  // drawn by the game (port/ui_kit.h: its window, icons and font; 2D units, y up, about the picture's middle):
  // each item a small window with the item's own icon and how many, the one pointed at bigger and gold, the
  // ring opening as the game's windows do
  const float toX = 2.f * portUiHalfWidth() / l.picW, toY = 480.f / l.picH;
  const float ring = sRing.radius * toY, slot = sRing.slotR * toY * 1.5f;
  // behind the slots a ring of the game's window, so they read as one wheel; its middle open, Mario in it
  {
    const float half = slot * 1.18f * 0.5f + 12.f;
    portUiPostRing("itemwheel", 0.f, 0.f, ring + half, std::max(ring - half, 0.f), toX / toY, PORT_UI_WHEEL_RING,
                   PORT_UI_WHEEL_DIM);
  }
  for (int i = 0; i < n; i++) {
    const float a = -kPi * 0.5f + 2.f * kPi * i / n;
    const float x = std::cos(a) * ring * (toX / toY), y = -std::sin(a) * ring;
    const bool chosen = i == choice;
    const float s = slot * (chosen ? 1.18f : 1.f);
    portUiPostWindow("itemwheel", x - s * 0.5f, y + s * 0.5f, s, s, chosen ? 0xFFE890FFu : PORT_UI_WHITE);
    const int icon = portItemIcon(e[i].id);
    if (icon >= 0) {
      portUiPostIcon("itemwheel", x, y + 2.f, icon, (chosen ? 1.0f : 0.85f) * s / 48.f, 0xFFu);
    }
    if (e[i].count > 1) {
      // how many: the HUD's white outlined numbers, a size to read (ink at 0.55 on the icon was 6 px; grown
      // on a small screen, within the slot)
      const float k = 0.7f * std::min(portUiReadScaleMm(2.2f), 1.3f);
      portUiPostText("itemwheel", x + s * 0.5f - 7.f, y - s * 0.5f + 6.f + 24.f * k, k, PORT_UI_WHITE,
                     PORT_UI_RIGHT | PORT_UI_EDGE, 0.f, portUiGameFormat("x%d", e[i].count));
    }
  }
  // the game's hand at the one pointed at, as on every list of the game's
  if (choice >= 0 && choice < n) {
    const float a = -kPi * 0.5f + 2.f * kPi * choice / n, s = slot * 1.18f;
    portUiPostCursor("itemwheel", std::cos(a) * ring * (toX / toY) - s * 0.5f - 2.f, -std::sin(a) * ring); // (its tip at the edge, off the icon)
  }
  // the middle: the item pointed at (its name in the game's text) and who it goes to, or how to choose
  std::string middle;
  if (choice >= 0 && choice < n) {
    middle = portItemNameText(e[choice].id);
    if (target == 1) {
      char partner[64];
      portItemWheelPartnerName(partner, sizeof(partner));
      middle += std::string(" ") + portUiGameFormat("on %s", partner);
    } else {
      middle += std::string(" ") + portUiGameText("on Mario");
    }
  } else {
    middle = portUiGameText("Point at an item, then let go");
  }
  // one line under Mario's feet, above the ring's lower slots (it hid Mario in the ring's middle)
  label("itemwheel", middle.c_str(), ring);
  // Options, where the wheel is met (port/include/port/wheel_options.h): the prompt in the lower left corner
  sRing.options = portWheelOptionsPrompt("itemwheel", sRing.optionsBox) != 0;
}

// a click or a tap on a slot: that item, at once (the event taken); elsewhere it goes on as it would
int event(const void* sdlEvent) {
  const SDL_Event* ev = static_cast<const SDL_Event*>(sdlEvent);
  if (!sRing.open) {
    return 0;
  }
  float x = 0.f, y = 0.f;
  if (ev->type == SDL_EVENT_MOUSE_BUTTON_DOWN && ev->button.button == SDL_BUTTON_LEFT &&
      ev->button.which != SDL_TOUCH_MOUSEID) {
    x = ev->button.x;
    y = ev->button.y;
  } else if (ev->type == SDL_EVENT_FINGER_DOWN) {
    SDL_Window* w = SDL_GetWindowFromID(ev->tfinger.windowID);
    int ww = 0, wh = 0;
    if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh)) {
      return 0;
    }
    x = ev->tfinger.x * static_cast<float>(ww);
    y = ev->tfinger.y * static_cast<float>(wh);
  } else {
    return 0;
  }
  if (sRing.options && x >= sRing.optionsBox[0] && x <= sRing.optionsBox[2] && y >= sRing.optionsBox[1] &&
      y <= sRing.optionsBox[3]) {
    portItemWheelOptions(); // (the prompt: the wheel's Options, nothing chosen)
    return 1;
  }
  const int slot = slotAt(x, y);
  if (slot < 0) {
    return 0;
  }
  portItemWheelPoint(slot, 1);
  return 1;
}

} // namespace

// The wheels' Options prompt (port/include/port/wheel_options.h): the Options window's own prompt (pou.h: the
// button and the word) in a small window of the wheel's group, in the picture's lower left corner inside the
// safe area: clear of the ring at any width, as the partner wheel's X hint is in the right corner, and moved off
// the touch controls where they stand (they never move). Its box for a click or a tap is a finger's size at least.
extern "C" int portWheelOptionsPrompt(const char* group, float hit[4]) {
  constexpr float kScale = 0.5f;
  const char* text = portPouPrompt();
  const float h = 24.f * kScale + 12.f, w = std::min(portUiMeasure(text, kScale), 220.f) + 24.f;
  float x = -portUiSafeHalfWidth() + 20.f, y = portUiSafeBottom() + 20.f + h;
  portUiTouchPlace(&x, &y, w, h);
  portUiPostWindow(group, x, y, w, h, PORT_UI_WHITE);
  portUiPostText(group, x + w * 0.5f, y - 5.f, kScale, PORT_UI_INK, PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 24.f, text);
  return portUiHitRect(x, y, w, h, hit);
}

// tests (flows_pc.c's "slot:K"): slot K's middle as a window fraction while the ring is drawn
extern "C" int portItemWheelSlotAt(int slot, float* fx, float* fy) {
  SDL_Window* w = aurora_get_window();
  int ww = 0, wh = 0;
  if (slot == 99) {
    // (tests' "slot:99": the Options prompt's middle, this wheel's or the partner wheel's, whichever is drawn)
    if (!sRing.open || !sRing.options) {
      return portPartnerWheelOptionsAt(fx, fy);
    }
    if (w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 || wh <= 0) {
      return 0;
    }
    *fx = (sRing.optionsBox[0] + sRing.optionsBox[2]) * 0.5f / static_cast<float>(ww);
    *fy = (sRing.optionsBox[1] + sRing.optionsBox[3]) * 0.5f / static_cast<float>(wh);
    return 1;
  }
  if (!sRing.open || slot < 0 || slot >= sRing.n || w == nullptr || !SDL_GetWindowSize(w, &ww, &wh) || ww <= 0 ||
      wh <= 0) {
    return 0;
  }
  const float a = -kPi * 0.5f + 2.f * kPi * slot / sRing.n;
  *fx = (sRing.cx + std::cos(a) * sRing.radius) / static_cast<float>(ww);
  *fy = (sRing.cy + std::sin(a) * sRing.radius) / static_cast<float>(wh);
  return 1;
}

namespace {

const bool sAdded = [] {
  portSettingsDeclare("item_wheel", 1, 0, 1);
  portSettingsAddToggle("Controls", "Item wheel",
                        "Hold Z in the field (or R until Mario can turn to paper, or the Item wheel key in "
                        "Bindings) for a ring of your items: point at one and let go, or click or tap it.",
                        0, "item_wheel", "item wheel ring radial quick use mushroom heal bag");
  portSettingsAddOverlay(draw, event);
  return true;
}();

} // namespace
