// The spectator camera's strip (port/include/port/spectate.h): while this game watches an online room, the
// names of the players it can follow and "Free camera" across the top of the picture, the one followed marked.
// A click or a tap on one picks it (the controller's L and R step through them: spectate_pc.c); with the free
// camera, a drag across the picture pans it and the mouse wheel zooms it (a finger's drag: touch_overlay.cpp).
#include "port/button_markup.h"
#include "port/text_scale.h"
#include "port/layout.h"
#include "port/settings.h"
#include "port/spectate.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <SDL3/SDL.h>
#include <imgui.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

extern "C" int portSettingsOwnsPoint(float x, float y); // settings_ui.cpp

namespace {
int sTapsAsked; // the test taps the script has asked for (portSpectateTestTap)

struct Chip {
  float x0, y0, x1, y1;
};
Chip sChips[PORT_SPECTATE_CHOICES];
int sChipCount; // as last drawn (0: the strip isn't up)

struct Drag {
  bool down = false;
  float x = 0.f, y = 0.f;
} sDrag;

// the input the watcher used last (the hint's words): a controller or the keyboard (their buttons' pictures),
// the mouse, or a finger
enum class Input { Buttons, Mouse, Touch };
Input sInput = Input::Buttons;

void noteInput(const SDL_Event* e) {
  switch (e->type) {
  case SDL_EVENT_KEY_DOWN:
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN: sInput = Input::Buttons; break;
  case SDL_EVENT_GAMEPAD_AXIS_MOTION:
    if (e->gaxis.value > 16000 || e->gaxis.value < -16000) {
      sInput = Input::Buttons;
    }
    break;
  case SDL_EVENT_FINGER_DOWN: sInput = Input::Touch; break;
  case SDL_EVENT_MOUSE_BUTTON_DOWN: sInput = e->button.which == SDL_TOUCH_MOUSEID ? Input::Touch : Input::Mouse; break;
  case SDL_EVENT_MOUSE_WHEEL: sInput = Input::Mouse; break;
  case SDL_EVENT_MOUSE_MOTION:
    if (e->motion.which != SDL_TOUCH_MOUSEID && (e->motion.xrel * e->motion.xrel + e->motion.yrel * e->motion.yrel) > 4.f) {
      sInput = Input::Mouse;
    }
    break;
  default: break;
  }
}

int chipAt(float x, float y) {
  for (int i = 0; i < sChipCount; i++) {
    if (x >= sChips[i].x0 && x < sChips[i].x1 && y >= sChips[i].y0 && y < sChips[i].y1) {
      return i;
    }
  }
  return -1;
}

// the strip in the game's look (port/ui_kit.h; 2D units, y up): a small game window per name across the top,
// under the HUD's rows, the one followed gold; the hint (the buttons' pictures) in a window under them. The
// chips' places in window pixels are kept for a click or a tap.
void draw(int pageOpen) {
  sChipCount = 0;
  if (pageOpen || !portSpectateOn()) {
    sDrag.down = false;
    return;
  }
  PortLayout l;
  if (!portLayoutGet(&l) || l.picW <= 0.f || l.picH <= 0.f) {
    return;
  }
  const int n = std::min(portSpectateCount(), PORT_SPECTATE_CHOICES);
  const int current = portSpectateCurrent();
  // (bigger on a small screen and with Large text: the kit's read scale, port/ui_kit.h; the row no wider than the
  // screen: past it, all its chips a little smaller, never under 1)
  float k = portUiReadScale();
  char names[PORT_SPECTATE_CHOICES][PORT_SPECTATE_NAME];
  const char* shown[PORT_SPECTATE_CHOICES];
  static std::string sShown[PORT_SPECTATE_CHOICES];
  float widths[PORT_SPECTATE_CHOICES], total = 0.f;
  for (int i = 0; i < n; i++) {
    portSpectateChoice(i, names[i], PORT_SPECTATE_NAME);
    sShown[i] = portUiGameFormat("%s", names[i]);
    shown[i] = sShown[i].c_str();
  }
  for (int pass = 0; pass < 2; pass++) {
    total = 0.f;
    for (int i = 0; i < n; i++) {
      widths[i] = std::min(portUiMeasure(shown[i], 0.7f * k), 160.f * k) + 24.f * k;
      total += widths[i] + (i > 0 ? 8.f * k : 0.f);
    }
    const float room = 2.f * portUiSafeHalfWidth() - 16.f;
    if (total <= room || k <= 1.f) {
      break;
    }
    k = std::max(1.f, k * room / total);
  }
  const float kScale = 0.7f * k, kPad = 12.f * k, kGap = 8.f * k, kH = 30.f * k;
  float x = -total * 0.5f;
  const float top = portUiTopClear(8.f);
  for (int i = 0; i < n; i++) {
    const bool on = i == current;
    portUiPostWindow("spectate", x, top, widths[i], kH, on ? 0xFFE890FFu : PORT_UI_WHITE);
    portUiPostText("spectate", x + widths[i] * 0.5f, top - (kH - 24.f * kScale) * 0.5f + 1.f, kScale,
                   on ? PORT_UI_INK : PORT_UI_HEAD, PORT_UI_CENTRE | PORT_UI_SQUEEZE, widths[i] - kPad * 2.f,
                   shown[i]);
    {
      float r[4];
      portUiHitRect(x, top, widths[i], kH, r); // (the kit's: never under a finger's 9 mm on the screen)
      sChips[i] = {r[0], r[1], r[2], r[3]};
    }
    x += widths[i] + kGap;
  }
  sChipCount = n;
  // tests: $TTYD_SPECTATE_CLICK="Test Guest>Free camera>Test Host" (or "touch:..."): every 300 frames the strip is
  // up, the next name's chip clicked at its middle as the mouse does (a left button down and up through SDL, so
  // event() below takes it), or tapped as touch_overlay.cpp does (portSpectateTouchAt); logged
  {
    static const char* sPath = std::getenv("TTYD_SPECTATE_CLICK");
    static int sFrames;
    static const bool sTouch = sPath != nullptr && std::strncmp(sPath, "touch:", 6) == 0;
    static bool sSkipped;
    if (sTouch && !sSkipped) {
      sSkipped = true;
      sPath += 6;
    }
    // ($TTYD_SPECTATE_CLICK_STEP=1: only when the script asks, "online spectate_tap", in step with its stills)
    static const bool sByStep = std::getenv("TTYD_SPECTATE_CLICK_STEP") != nullptr;
    if (sPath != nullptr && *sPath != '\0' && (sByStep ? sTapsAsked > 0 : ++sFrames >= 300)) {
      const char* end = std::strchr(sPath, '>');
      const size_t len = end != nullptr ? size_t(end - sPath) : std::strlen(sPath);
      for (int i = 0; i < n; i++) {
        if (std::strlen(names[i]) != len || std::strncmp(names[i], sPath, len) != 0) {
          continue;
        }
        const float cx = (sChips[i].x0 + sChips[i].x1) * 0.5f, cy = (sChips[i].y0 + sChips[i].y1) * 0.5f;
        std::printf("[spectate] test: a %s on '%.*s' at %.0f, %.0f\n", sTouch ? "tap" : "click", int(len), sPath, cx,
                    cy);
        std::fflush(stdout);
        if (sTouch) {
          portSpectateTouchAt(cx, cy);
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
        sFrames = 0;
        sTapsAsked = sTapsAsked > 0 ? sTapsAsked - 1 : 0;
        sPath = end != nullptr ? end + 1 : "";
        break;
      }
    }
  }
  // how: for the input in use now only (review: one pill mixing the stick, the C-stick, the keys, a drag and
  // the wheel read garbled in every language and covered the room's side): a controller's or the keyboard's
  // buttons as its prompts show them, the mouse's drag and wheel, or a finger's drag and taps
  const bool freeCam = portSpectateFollowed() == 0;
  // (a finger on the screen's controls may never reach event(): the controls up with no keyboard's prompts is
  // a finger's game)
  const bool keys = portButtonsKeyboardShown() != 0;
  const Input in = sInput == Input::Buttons && portUiTouchOn() && !keys ? Input::Touch : sInput;
  // (the keyboard's own words: it has no C-stick keys by default, so "W/A/S/D ... C-stick" mixed two devices
  // (review); its turn and zoom are the game's Z/B and X/Y, spectate_pc.c's freeFrame)
  const char* hint = portUiGameText(
      in == Input::Mouse  ? (freeCam ? "Drag to move the camera, the mouse wheel zooms. Click a name: whom you watch."
                                       : "Click a name: whom you watch.")
      : in == Input::Touch ? (freeCam ? "Drag a finger to move the camera. Tap a name: whom you watch."
                                       : "Tap a name: whom you watch.")
      : keys ? (freeCam ? "{STICK} moves the camera, {Z} {B} turn it, {X} {Y} zoom. {L} {R}: whom you watch."
                        : "{L} {R}: whom you watch.")
             : (freeCam ? "{STICK} moves the camera, {CSTICK} turns and zooms it. {L} {R}: whom you watch."
                        : "{L} {R}: whom you watch."));
  const float kSmall = 0.58f * k;
  // one short line where it fits, under the names in the picture's middle (clear of the room's sides; at Large
  // text it wraps to more lines, the room no wider than the screen)
  const float room = std::min(2.f * portUiHalfWidth() - 60.f, 520.f * k);
  // past one line: broken at the last sentence's start, so "{L} {R}: whom you watch." stays whole on its own
  // line (review: the free camera's keys left "[1][3]:" at one line's end and "whom you watch." on the next)
  static char sHint[512];
  std::snprintf(sHint, sizeof(sHint), "%s", hint);
  if (portUiTextLines(kSmall, room, sHint) > 1) {
    for (char* p = sHint + std::strlen(sHint) - 1; p > sHint + 1; p--) {
      if (*p == ' ' && (p[-1] == '.' || p[-1] == '!') && portUiTextLines(kSmall, room, p + 1) == 1) {
        *p = '\n';
        break;
      }
    }
  }
  hint = sHint;
  int lines = 0;
  const float widest = portUiTextWidest(kSmall, room, hint, &lines);
  const float hw = std::min(widest, room) + 28.f * k, hh = 24.f * kSmall * float(lines) + 14.f * k;
  const float htop = top - kH - 6.f * k;
  portUiPostWindow("spectate-hint", -hw * 0.5f, htop, hw, hh, PORT_UI_WHITE);
  portUiPostText("spectate-hint", 0.f, htop - 6.f * k, kSmall, PORT_UI_INK, PORT_UI_CENTRE, room, hint);
}

bool onPicture(float x, float y, PortLayout* l) {
  return portLayoutGet(l) && l->picW > 0.f && l->picH > 0.f && x >= l->picX && x < l->picX + l->picW &&
         y >= l->picY && y < l->picY + l->picH;
}

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  noteInput(e);
  if (sChipCount == 0) {
    sDrag.down = false;
    return 0;
  }
  switch (e->type) {
  case SDL_EVENT_MOUSE_BUTTON_DOWN: {
    if (e->button.which == SDL_TOUCH_MOUSEID || e->button.button != SDL_BUTTON_LEFT ||
        portSettingsOwnsPoint(e->button.x, e->button.y)) {
      return 0; // (a touch's mouse is touch_overlay.cpp's: portSpectateTouchAt)
    }
    const int i = chipAt(e->button.x, e->button.y);
    if (i >= 0) {
      portSpectatePick(i);
      return 1;
    }
    PortLayout l;
    if (portSpectateFollowed() == 0 && onPicture(e->button.x, e->button.y, &l)) {
      sDrag = {true, e->button.x, e->button.y};
    }
    return 0;
  }
  case SDL_EVENT_MOUSE_MOTION: {
    PortLayout l;
    if (sDrag.down && e->motion.which != SDL_TOUCH_MOUSEID && portLayoutGet(&l) && l.picW > 0.f && l.picH > 0.f) {
      portSpectateDrag((e->motion.x - sDrag.x) / l.picW, (e->motion.y - sDrag.y) / l.picH);
      sDrag.x = e->motion.x;
      sDrag.y = e->motion.y;
    }
    return 0;
  }
  case SDL_EVENT_MOUSE_BUTTON_UP:
    if (e->button.button == SDL_BUTTON_LEFT) {
      sDrag.down = false;
    }
    return 0;
  case SDL_EVENT_MOUSE_WHEEL: {
    PortLayout l;
    if (portSpectateFollowed() == 0 && onPicture(e->wheel.mouse_x, e->wheel.mouse_y, &l) &&
        (ImGui::GetCurrentContext() == nullptr || !ImGui::GetIO().WantCaptureMouse)) {
      portSpectateZoom(e->wheel.y);
      return 1;
    }
    return 0;
  }
  default:
    return 0;
  }
}

struct Register {
  Register() { portSettingsAddOverlay(draw, event); }
} sRegister;

} // namespace

// tests: the script's "online spectate_tap" (input_pc.c): the strip's next $TTYD_SPECTATE_CLICK name now
extern "C" void portSpectateTestTap(void) {
  sTapsAsked++;
}

extern "C" int portSpectateTouchAt(float x, float y) {
  const int i = chipAt(x, y);
  if (i < 0) {
    return 0;
  }
  portSpectatePick(i);
  return 1;
}
