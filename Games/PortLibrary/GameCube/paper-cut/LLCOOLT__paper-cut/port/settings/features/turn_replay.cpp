// A stylish turn's instant replay (Lab "stylish_replay"; port/include/port/turn_replay.h, the game's side
// port/src/aurora/turn_replay_aurora.c): the offer's prompt ("Replay", the game's Z or a click or a tap on
// it, about 2 seconds), the replay's banner (Skip: B; Save: Y; or a click or a tap), and the Practice tab's
// "Turn replays", the turns saved this run, each watched again or let go.
#include "port/dojo.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/layout.h"
#include "port/turn_replay.h"

#include "../button_glyphs.h"
#include "../launcher_style.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <string>

extern "C" int portSettingsPageIsOpen(void); // settings_ui.cpp
extern "C" void portSettingsToggle(void);    // settings_ui.cpp: the page opened or closed

namespace {

bool sPageOpen;
// the buttons drawn this frame (the window's pixels), for the mouse and taps; empty: none
ImVec4 sTakeRect, sSkipRect, sSaveRect;

bool inside(const ImVec4& r, float x, float y) { return r.z > r.x && x >= r.x && x <= r.z && y >= r.y && y <= r.w; }

// a 2D box (the game's 2D units: x right from the middle, y up, top-left at x, y) in the window's pixels
ImVec4 toWindow(float x, float y, float w, float h) {
  float r[4];
  portUiHitRect(x, y, w, h, r); // (the kit's: never under a finger's 9 mm on the screen)
  return ImVec4(r[0], r[1], r[2], r[3]);
}

constexpr float kScale = 0.72f, kH = 30.f;

// a small game window (port/ui_kit.h) with a label and its button's picture ("Skip {B}"), at its top-left;
// its width
float pill(const char* id, float x, float top, const char* english, const char* button, float h) {
  const std::string text = std::string(portUiGameText(english)) + " " + button;
  const float w = portUiMeasure(text.c_str(), kScale) + 26.f;
  portUiPostWindow(id, x, top, w, h, PORT_UI_WHITE);
  portUiPostText(id, x + 13.f, top - (h - 24.f * kScale) * 0.5f + 1.f, kScale, PORT_UI_INK, PORT_UI_LEFT, 0.f,
                 text.c_str());
  return w;
}

// a meter along a window's foot (top-left at x, y): its track in the game's dark edge, the part filled gold
void meter(const char* id, float x, float y, float w, float fill) {
  portUiPostFlat(id, x, y, w, 6.f, 0x00000040u, 3.f);
  portUiPostFlat(id, x + 1.f, y - 1.f, std::max(4.f, (w - 2.f) * std::min(1.f, std::max(0.f, fill))), 4.f,
                 0xF0A818FFu, 2.f);
}

// tests ($TTYD_TURN_REPLAY_AUTO=click or tap, portTurnReplayAutoClick): the middle of a button just drawn clicked
// or tapped through the window's own events, as a player's mouse or finger would (event() below hit-tests it)
void testClick(int which, const ImVec4& take, const ImVec4& save) {
  int finger = 0;
  const ImVec4& r = which == 1 ? take : save;
  if (r.z <= r.x || portTurnReplayAutoClick(&finger) != which) {
    return;
  }
  const float x = (r.x + r.z) * 0.5f, y = (r.y + r.w) * 0.5f;
  SDL_Event e{};
  if (finger) {
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    e.type = SDL_EVENT_FINGER_DOWN;
    e.tfinger.timestamp = SDL_GetTicksNS();
    e.tfinger.x = display.x > 0.f ? x / display.x : 0.5f;
    e.tfinger.y = display.y > 0.f ? y / display.y : 0.5f;
  } else {
    e.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    e.button.timestamp = SDL_GetTicksNS();
    e.button.button = SDL_BUTTON_LEFT;
    e.button.down = true;
    e.button.clicks = 1;
    e.button.x = x;
    e.button.y = y;
  }
  std::printf("[turnreplay] test %s on %s at %.0f, %.0f\n", finger ? "tap" : "click", which == 1 ? "Replay" : "Save", x,
              y);
  std::fflush(stdout);
  SDL_PushEvent(&e);
}

// drawn by the game in its own look (port/ui_kit.h; the buttons as pictures following the player's bindings)
void tick(int pageOpen) {
  sPageOpen = pageOpen != 0;
  sTakeRect = sSkipRect = sSaveRect = ImVec4(0, 0, 0, 0);
  if (sPageOpen) {
    return;
  }
  float left = 0.f, done = 0.f;
  int score = 0, saved = 0, watching = 0;
  if (portTurnReplayOffer(&left, &score)) {
    // the offer: lower right, over the stage's edge, its time running out in a meter under it. Inside the
    // game's own 4:3 picture (x within +-304), which every aspect shows: at the frame's edge it stood out in
    // the black side bar of a 21:9 window's battle (held to 16:9, widescreen_aurora.c's scene limits)
    const std::string text = std::string(portUiGameText("Replay")) + " {Z}";
    const float w = portUiMeasure(text.c_str(), kScale) + 26.f, h = kH + 10.f;
    // (under the foes' feet: at -58 it lay over the front ones; at -140 its foot sat on the star-power dots in the
    // lower right, y ~-185..-200 (review's stills): at -110 its foot is ~35 over them)
    float x = std::min(portUiSafeHalfWidth(), 304.f) - 24.f - w, top = -110.f;
    // the battle's recap card (recap_aurora.c) up as the last turn's offer comes: the offer stands just over it,
    // never on it (the kit's windows don't overlap)
    float rx, rtop, rw, rh;
    if (portRecapRect(&rx, &rtop, &rw, &rh) && x < rx + rw && x + w > rx && top > rtop - rh && top - h < rtop) {
      top = rtop + 8.f + h;
    }
    // the touch-safe area (port/ui_kit.h): in off the controls (C and B on a phone; they never move), else up
    x += portUiTouchShiftX(x, top, w, h);
    top += portUiTouchLift(x, top, w, h);
    // the dojo's live timing bar (dojo_pc.c): the offer stands over it, never on it
    if (portDojoBarRect(&rx, &rtop, &rw, &rh) && x < rx + rw && x + w > rx && top > rtop - rh && top - h < rtop) {
      top = rtop + 8.f + h;
    }
    portUiPostWindow("turnreplay-offer", x, top, w, h, PORT_UI_WHITE);
    portUiPostText("turnreplay-offer", x + 13.f, top - 6.f, kScale, PORT_UI_INK, PORT_UI_LEFT, 0.f, text.c_str());
    meter("turnreplay-offer", x + 12.f, top - h + 11.f, w - 24.f, left);
    sTakeRect = toWindow(x, top, w, h);
    testClick(1, sTakeRect, sSaveRect);
    return;
  }
  if (!portTurnReplayProgress(&done, &saved, &watching)) {
    return;
  }
  // the replay: a window at the top left with a red light blinking (a camera's), its progress in a meter
  // along its foot; Skip and Save beside it
  const char* title = portUiGameText(watching ? "Turn replay" : "Replay");
  const float tw = portUiMeasure(title, kScale) + 50.f, h = kH + 8.f;
  // (top 172 butted against the HUD's second HP row, the partner's, whose foot is at y ~174 while the HUD is
  // still up as the replay starts: 14 under it leaves the strip a gap of its own)
  const float x = -portUiSafeHalfWidth() + 16.f, top = 158.f;
  portUiPostWindow("turnreplay", x, top, tw, h, PORT_UI_WHITE);
  if ((SDL_GetTicks() / 500) % 2 == 0) {
    portUiPostFlat("turnreplay", x + 12.f, top - 9.f, 12.f, 12.f, PORT_UI_RED, 6.f);
  }
  portUiPostText("turnreplay", x + 32.f, top - 5.f, kScale, PORT_UI_INK, PORT_UI_LEFT, 0.f, title);
  meter("turnreplay", x + 10.f, top - h + 11.f, tw - 20.f, done);
  // Skip and Save as tall as the banner, their tops level with its top
  float nx = x + tw + 8.f;
  const float sw = pill("turnreplay-skip", nx, top, "Skip", "{B}", h);
  sSkipRect = toWindow(nx, top, sw, h);
  nx += sw + 8.f;
  if (!watching) {
    // (Save or Saved past the picture's right part goes under the banner instead: a long language's row ran off a 4:3
    // picture, de "Gespeicher" cut, the stage's hazard icon at the top right on its end, r62_e6
    // grad_e_turn_replay_watch_de; the right 96 keep clear of the game's own top-right icons)
    const std::string saveText = std::string(portUiGameText("Save")) + " {Y}";
    const float lastW = portUiMeasure(saved ? portUiGameText("Saved") : saveText.c_str(), kScale) + 26.f;
    float ny = top;
    if (nx + lastW > portUiSafeHalfWidth() - 96.f) {
      nx = x;
      ny = top - h - 8.f;
    }
    if (saved) {
      // (in a window of its own as Skip's: gold letters on the stage's curtain were hard to read)
      const char* said = portUiGameText("Saved");
      portUiPostWindow("turnreplay-saved", nx, ny, portUiMeasure(said, kScale) + 26.f, h, PORT_UI_WHITE);
      portUiPostText("turnreplay-saved", nx + 13.f, ny - (h - 24.f * kScale) * 0.5f + 1.f, kScale, PORT_UI_GOOD,
                     PORT_UI_LEFT, 0.f, said);
    } else {
      const float vw = pill("turnreplay-save", nx, ny, "Save", "{Y}", h);
      sSaveRect = toWindow(nx, ny, vw, h);
      testClick(2, sTakeRect, sSaveRect);
    }
  }
}

// a click or a tap on the prompt's or the banner's buttons (the pads' come through the game's pad read)
int event(const void* ev) {
  const SDL_Event* e = static_cast<const SDL_Event*>(ev);
  float x, y;
  if (sPageOpen) {
    return 0;
  }
  if (e->type == SDL_EVENT_MOUSE_BUTTON_DOWN && e->button.button == SDL_BUTTON_LEFT) {
    x = e->button.x;
    y = e->button.y;
  } else if (e->type == SDL_EVENT_FINGER_DOWN) {
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    x = e->tfinger.x * display.x;
    y = e->tfinger.y * display.y;
  } else {
    return 0;
  }
  if (inside(sTakeRect, x, y)) {
    portTurnReplayTake();
    return 1;
  }
  if (inside(sSkipRect, x, y)) {
    portTurnReplaySkip();
    return 1;
  }
  if (inside(sSaveRect, x, y)) {
    portTurnReplaySave();
    return 1;
  }
  return 0;
}

// Practice > Turn replays: the turns saved this run
void section(int inGame) {
  const int n = portTurnReplaySavedCount();
  portui::hint("After a turn of Stylish moves, Superguards or a big finish, Replay shows it again from another "
               "angle; Save keeps it here until the game closes.");
  if (n == 0) {
    ImGui::TextDisabled("%s", portTr("No turn replays saved yet."));
    return;
  }
  for (int i = 0; i < n; i++) {
    const char* info = portTurnReplaySavedInfo(i);
    if (info == nullptr) {
      continue;
    }
    ImGui::PushID(i);
    ImGui::TextUnformatted(info);
    ImGui::BeginDisabled(!inGame);
    if (portui::button(portTrLabel("Watch##turnreplay"))) {
      const char* why = "";
      if (portTurnReplayWatch(i, &why)) {
        if (portSettingsPageIsOpen()) {
          portSettingsToggle(); // (closed: the game shows the turn)
        }
      } else {
        portSaveStateNotice(portTr(why));
      }
    }
    ImGui::EndDisabled();
    portui::sameLineOrButton(portTrLabel("Delete##turnreplay"));
    if (portui::button(portTrLabel("Delete##turnreplay"))) {
      portTurnReplayDelete(i);
      ImGui::PopID();
      break;
    }
    ImGui::PopID();
  }
}

const bool sAdded = [] {
  portSettingsAddSection("Practice", "Turn replays",
                         "Stylish turns you saved from their instant replay, to watch again this session.", 0, section,
                         "replay replays instant stylish superguard turn highlight camera");
  portSettingsAddOverlay(tick, event);
  return true;
}();

} // namespace
