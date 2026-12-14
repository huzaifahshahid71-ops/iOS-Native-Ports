// The watchers' seat's keys (port/include/port/play_together.h): while this game watches an online battle with the
// watchers' Toad in the crowd, a row of keys across the top of the picture, under the HUD: cheer, boo, clap, jump,
// a Mushroom and a rock, each with its button. A click or a tap on one asks for it as the button does
// (crowd_seats_pc.c takes it at the next battle frame); a throw's key is dim while there is none to throw now.
#include "port/layout.h"
#include "port/play_together.h"
#include "port/settings.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern "C" int portSettingsOwnsPoint(float x, float y); // settings_ui.cpp

namespace {

struct Key {
  float x0, y0, x1, y1;
};
Key sKeys[PORT_WATCH_ACTIONS];
int sKeyCount; // as last drawn (0: the row isn't up)

// each key's words, its button first (English, port/assets/lang/*/play_together.txt)
const char* const kWords[PORT_WATCH_ACTIONS] = {"{A} Cheer", "{B} Boo", "{X} Clap", "{Y} Jump", "{L} Mushroom",
                                                "{R} Rock"};
const char* const kLog[PORT_WATCH_ACTIONS] = {"cheer", "boo", "clap", "jump", "mushroom", "rock"};

int keyAt(float x, float y) {
  for (int i = 0; i < sKeyCount; i++) {
    if (x >= sKeys[i].x0 && x < sKeys[i].x1 && y >= sKeys[i].y0 && y < sKeys[i].y1) {
      return i;
    }
  }
  return -1;
}

void press(int i, const char* how) {
  std::printf("[watch] %s on %s (%s)\n", how, kLog[i], portWatchCrowdCan(i) ? "asked" : "not now");
  std::fflush(stdout);
  if (portWatchCrowdCan(i)) {
    portWatchCrowdAct(i);
  }
}

void draw(int pageOpen) {
  sKeyCount = 0;
  if (pageOpen || !portWatchCrowdMine()) {
    return;
  }
  PortLayout l;
  if (!portLayoutGet(&l) || l.picW <= 0.f || l.picH <= 0.f) {
    return;
  }
  float k = portUiReadScale();
  float widths[PORT_WATCH_ACTIONS], total = 0.f;
  static std::string sShown[PORT_WATCH_ACTIONS];
  for (int pass = 0; pass < 2; pass++) {
    total = 0.f;
    for (int i = 0; i < PORT_WATCH_ACTIONS; i++) {
      sShown[i] = portUiGameText(kWords[i]);
      widths[i] = std::min(portUiMeasure(sShown[i].c_str(), 0.62f * k), 140.f * k) + 20.f * k;
      total += widths[i] + (i > 0 ? 6.f * k : 0.f);
    }
    const float room = 2.f * portUiSafeHalfWidth() - 16.f;
    if (total <= room || k <= 1.f) {
      break;
    }
    k = std::max(1.f, k * room / total); // (no wider than the screen: every key a little smaller, never under 1)
  }
  const float kScale = 0.62f * k, kPad = 10.f * k, kGap = 6.f * k, kH = 28.f * k;
  float x = -total * 0.5f;
  const float top = portUiTopClear(8.f);
  for (int i = 0; i < PORT_WATCH_ACTIONS; i++) {
    const bool can = portWatchCrowdCan(i) != 0;
    portUiPostWindow("watch_crowd", x, top, widths[i], kH, can ? PORT_UI_WHITE : 0xFFFFFF90u);
    portUiPostText("watch_crowd", x + widths[i] * 0.5f, top - (kH - 24.f * kScale) * 0.5f + 1.f, kScale,
                   can ? PORT_UI_INK : 0x00000070u, PORT_UI_CENTRE | PORT_UI_SQUEEZE, widths[i] - kPad * 2.f,
                   sShown[i].c_str());
    float r[4];
    portUiHitRect(x, top, widths[i], kH, r); // (never under a finger's 9 mm on the screen)
    sKeys[i] = {r[0], r[1], r[2], r[3]};
    x += widths[i] + kGap;
  }
  sKeyCount = PORT_WATCH_ACTIONS;
  // tests: $TTYD_WATCH_CLICK="cheer>rock" (or "touch:cheer>rock"): every 240 frames the row is up, the next key
  // clicked at its middle as the mouse does (a left button down and up through SDL), or tapped as touch does
  static const char* sPath = std::getenv("TTYD_WATCH_CLICK");
  static const bool sTouch = sPath != nullptr && std::strncmp(sPath, "touch:", 6) == 0;
  static bool sSkipped;
  static int sFrames;
  if (sTouch && !sSkipped) {
    sSkipped = true;
    sPath += 6;
  }
  if (sPath != nullptr && *sPath != '\0' && ++sFrames >= 240) {
    const char* end = std::strchr(sPath, '>');
    const size_t len = end != nullptr ? size_t(end - sPath) : std::strlen(sPath);
    for (int i = 0; i < PORT_WATCH_ACTIONS; i++) {
      if (std::strlen(kLog[i]) != len || std::strncmp(kLog[i], sPath, len) != 0) {
        continue;
      }
      const float cx = (sKeys[i].x0 + sKeys[i].x1) * 0.5f, cy = (sKeys[i].y0 + sKeys[i].y1) * 0.5f;
      if (sTouch) {
        portWatchCrowdTouchAt(cx, cy);
      } else {
        SDL_Event ev{};
        ev.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
        ev.button.button = SDL_BUTTON_LEFT;
        ev.button.down = true;
        ev.button.clicks = 1;
        ev.button.x = cx;
        ev.button.y = cy;
        SDL_PushEvent(&ev);
        ev.type = SDL_EVENT_MOUSE_BUTTON_UP;
        ev.button.down = false;
        SDL_PushEvent(&ev);
      }
      break;
    }
    sFrames = 0;
    sPath = end != nullptr ? end + 1 : "";
  }
}

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (sKeyCount == 0 || e->type != SDL_EVENT_MOUSE_BUTTON_DOWN || e->button.which == SDL_TOUCH_MOUSEID ||
      e->button.button != SDL_BUTTON_LEFT || portSettingsOwnsPoint(e->button.x, e->button.y)) {
    return 0; // (a touch's mouse is touch_overlay.cpp's: portWatchCrowdTouchAt)
  }
  const int i = keyAt(e->button.x, e->button.y);
  if (i < 0) {
    return 0;
  }
  press(i, "a click");
  return 1;
}

struct Register {
  Register() {
    portSettingsAddOverlay(draw, event);
  }
} sRegister;

} // namespace

extern "C" int portWatchCrowdTouchAt(float x, float y) {
  const int i = keyAt(x, y);
  if (i < 0) {
    return 0;
  }
  press(i, "a tap");
  return 1;
}
