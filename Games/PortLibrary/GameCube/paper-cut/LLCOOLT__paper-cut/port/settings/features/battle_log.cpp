// Battle log's reader (port/include/port/battle_notes.h; the log itself: port/src/common/battle_log_pc.c): the
// battle's turns as a list over the held frame, in the game's look (the UI kit's window, the game's font), the way
// the Message log reads its pages (message_log.cpp). Opened from a battle's Tactics (Battle log), by its key (U on
// the keyboard; Controls > Bindings) or the settings row's button; the last battle's log stays to read after it,
// until the next battle starts. The game waits while it is open (online it goes on under it). Read text aloud reads
// the newest turn as it opens.
//
//   wheel, a finger's drag, Up/Down, PageUp/PageDown, Home/End   scroll
//   stick / d-pad (while held)                                    scroll
//   U (its key), the game's B (its key, the controller's back), Esc, the foot's {B} Back key (a click, a tap),
//   a right click                                                 back to the game
#include "port/battle_notes.h"
#include "port/bindings.h"
#include "port/discover.h"
#include "port/menu_buttons.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/speech.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" void portSettingsToggle(void);         // settings_ui.cpp
extern "C" void portShotRequest(const char* name); // shot_aurora.c (port/platform.h, C only)

namespace {

int* sOn; // "battle_log"

bool on() {
  if (sOn == nullptr) {
    sOn = portSettingsDeclare("battle_log", 1, 0, 1);
  }
  return sOn != nullptr && *sOn != 0;
}

struct {
  bool open, held, toBottom, fromPage;
  int wasHeld;
  float scroll;
  int first;
  int openedFrames;
  Uint64 last;
  float fingerY, fingerMoved;
  bool fingerDown;
} sView;

float sCloseRect[4]; // the foot's {B} Back key as last drawn (the window's pixels); x1 <= x0: none

void open(const char* how) {
  if (sView.open || !on()) {
    return;
  }
  if (portReplayActive()) {
    portSaveStateNotice("Battle log: not in a replay.");
    return;
  }
  sView.open = true;
  sView.toBottom = true;
  sView.scroll = 0.f;
  sView.openedFrames = 0;
  sView.fingerDown = false;
  sView.last = SDL_GetTicksNS();
  sView.held = !portStateSyncOn();
  if (sView.held) {
    sView.wasHeld = portFrameAdvanceHeld();
    portFrameAdvanceHold(PORT_FRAME_HOLD_FEATURE);
  }
  gPortMsgWindowsHidden = 1;
  portDiscoverUsed("battle_log");
  {
    static char newest[2048];
    if (portBattleLogNewestTurn(newest, sizeof(newest)) > 0) {
      portSpeechMenu(newest); // (Read text aloud: the newest turn, as the list opens on it)
    }
  }
  std::printf("[battle log] open (%s, %d events, %s)\n", how, portBattleLogCount(),
              sView.held ? "the game held" : "online: not held");
  std::fflush(stdout);
}

void close() {
  if (!sView.open) {
    return;
  }
  sView.open = false;
  sCloseRect[2] = sCloseRect[0];
  gPortMsgWindowsHidden = 0;
  if (sView.held) {
    portFrameAdvanceHold(sView.wasHeld);
    sView.held = false;
  }
  std::printf("[battle log] closed: the game goes on (%d frames shown)\n", sView.openedFrames);
  std::fflush(stdout);
}

// --- drawn by the kit ---------------------------------------------------------------------------------------------

constexpr float kLineScale = 0.70f, kLineStep = 20.f, kHintScale = 0.6f, kKeyScale = 0.7f;
constexpr unsigned kHeading = 0x2050B0FFu; // a turn's heading (PORT_UI_BLUE)
constexpr unsigned kDetail = 0x383838FFu;  // what came of an action

void post() {
  static char lines[400][160];
  static int kinds[400];
  const float hw = portUiSafeHalfWidth();
  const float w = std::min(560.f, 2.f * hw - 32.f), x = -w * 0.5f;
  const float top = std::min(portUiSafeTop() - 26.f, 196.f), foot = std::max(portUiSafeBottom() + 12.f, -200.f);
  const float h = top - foot;
  const int cols = std::max(24, int((w - 56.f) / 12.f));
  int n = portBattleLogLines(lines, kinds, 400, cols);
  if (n == 0) {
    std::snprintf(lines[0], sizeof(lines[0]), "%s", portUiGameText("Nothing yet: a battle's turns show here."));
    kinds[0] = 1;
    n = 1;
  }
  portUiKitOverHud(); // (online, drawn in the game's frame: over the battle's HUD and its units' status icons)
  portUiPostFlat("btllog-dim", -portUiHalfWidth() - 8.f, 248.f, 2.f * portUiHalfWidth() + 16.f, 496.f, 0x000000A0u,
                 0.f);
  portUiPostWindowKind("btllog", PORT_UI_WIN_MENU, x, top, w, h, PORT_UI_WHITE);
  portUiPostTitle("btllog", 0.f, top + 14.f, std::min(240.f, w - 40.f), portUiGameText("Battle log"));
  // the way back: the game's B as its button picture on the kit's key plate at the foot, as the Badges window's (a
  // click or a tap on it too); no desktop Close key, no words for a key
  const char* backText = portUiGameText("{B} Back");
  const float keyW = std::max(120.f, portUiMeasure(backText, kKeyScale) + 32.f), keyH = 28.f;
  const float keyX = -keyW * 0.5f, keyY = foot + 14.f + keyH;
  portUiPostWindowKind("btllog-close", PORT_UI_WIN_MENU, keyX, keyY, keyW, keyH, PORT_UI_KEY);
  portUiPostText("btllog-close", 0.f, keyY - (keyH - 24.f * kKeyScale) * 0.5f, kKeyScale, PORT_UI_INK,
                 PORT_UI_CENTRE | PORT_UI_SQUEEZE, keyW - 12.f, backText);
  portUiHitRect(keyX, keyY, keyW, keyH, sCloseRect);
  float linesTop = top - 26.f;
  if (!sView.held) { // (online the game goes on under it: said once, under the title)
    const char* note = portUiGameText("Online, the game goes on under it.");
    portUiPostText("btllog", 0.f, linesTop, kHintScale, PORT_UI_DIM, PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 48.f,
                   note);
    linesTop -= 24.f * kHintScale + 6.f;
  }
  const float listFoot = keyY + 8.f; // (the list stops over the key)
  const int visible = std::max(1, int((linesTop - listFoot - 4.f) / kLineStep));
  const int last = std::max(0, n - visible);
  if (sView.toBottom) {
    sView.first = last;
    sView.toBottom = false;
  }
  if (sView.scroll != 0.f) {
    const int step = int(std::trunc(sView.scroll));
    sView.first += step;
    sView.scroll -= float(step);
  }
  sView.first = std::clamp(sView.first, 0, last);
  for (int i = sView.first; i < n && i < sView.first + visible; i++) {
    const unsigned ink = kinds[i] == 0 ? kHeading : kinds[i] == 2 ? kDetail : PORT_UI_INK;
    portUiPostText("btllog", x + 24.f, linesTop - float(i - sView.first) * kLineStep, kLineScale, ink,
                   PORT_UI_LEFT | PORT_UI_SQUEEZE, w - 48.f, lines[i]);
  }
  if (n > visible) {
    char pos[32];
    std::snprintf(pos, sizeof(pos), "%d-%d/%d", sView.first + 1, std::min(n, sView.first + visible), n);
    portUiPostText("btllog", x + w - 20.f, keyY - 2.f, 0.55f, PORT_UI_DIM, PORT_UI_RIGHT, 0.f, pos);
  }
}

void heldPoster() {
  if (sView.open && sView.held) {
    post();
  }
}

void poster() {
  if (sView.open && !sView.held) {
    post();
  }
}

SDL_Gamepad* pad() { return SDL_GetGamepadFromPlayerIndex(0); }

// Tests: $TTYD_BATTLE_LOG_TEST=<events>: once the log has that many, it opens 30 presented frames later (as the
// key would); $TTYD_BATTLE_LOG_CLOSE=<frames> (default 180): its picture (btllog_open) at half that and closed at
// that many, the battle going on
void testFrame() {
  static const char* spec = SDL_getenv("TTYD_BATTLE_LOG_TEST");
  static const char* closeSpec = SDL_getenv("TTYD_BATTLE_LOG_CLOSE");
  static int frame, at = -1;
  if (spec != nullptr && at != -2) {
    if (at < 0 && portBattleLogCount() >= std::max(1, std::atoi(spec))) {
      at = 30;
    }
    if (at > 0 && ++frame == at) {
      at = -2;
      open("test");
    }
  }
  if (!sView.open || (spec == nullptr && closeSpec == nullptr)) {
    return;
  }
  const int closeAt = closeSpec != nullptr ? std::max(20, std::atoi(closeSpec)) : 180;
  if (sView.openedFrames == closeAt / 2) {
    portShotRequest("btllog_open");
  } else if (sView.openedFrames >= closeAt) {
    close();
    std::printf("[battle log] test: closed\n");
    std::fflush(stdout);
  }
}

void frame(int pageOpen) {
  testFrame();
  if (portBattleLogOpenAsked()) { // Tactics' Battle log (the game's frame asked; opened here, between frames)
    open("Tactics");
  }
  if (sView.fromPage && pageOpen) { // the settings row's button: the page closes, the log opens
    sView.fromPage = false;
    portSettingsToggle();
    open("the settings row");
    return;
  }
  sView.fromPage = false;
  if (!sView.open) {
    return;
  }
  if (!on()) {
    close();
    return;
  }
  sView.openedFrames++;
  if (sView.held && !portFrameAdvanceHeld()) {
    sView.held = false; // (a save state's load let the game go: the game's frames draw it now)
  }
  const Uint64 now = SDL_GetTicksNS();
  const float dt = std::min(float(now - sView.last) / 1e9f, 0.1f);
  sView.last = now;
  if (sView.held && !pageOpen) {
    if (SDL_Gamepad* p = pad()) {
      float y = float(SDL_GetGamepadAxis(p, SDL_GAMEPAD_AXIS_LEFTY)) / 32767.f;
      y = std::fabs(y) < 0.2f ? 0.f : y;
      y += float(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_DPAD_DOWN)) -
           float(SDL_GetGamepadButton(p, SDL_GAMEPAD_BUTTON_DPAD_UP));
      sView.scroll += std::clamp(y, -1.f, 1.f) * 14.f * dt;
    }
  }
}

// the keyboard's key for the game's B (Controls > Bindings), the one the foot's {B} shows
// (either column: a player who put B on a second key closes it with that one too)
bool gameBKey(SDL_Scancode k) { return portBindingsGameRowKeyIs(PORT_GAME_ROW_B, k) != 0; }

// a key that scrolls: the game's stick or D-pad up or down as the player bound them (either column; the arrows and W
// and S by default), never those keys by name: -1 up, 1 down, 0 neither
int scrollKey(SDL_Scancode k) {
  if (portBindingsGameRowKeyIs(PORT_GAME_ROW_STICK_UP, k) || portBindingsGameRowKeyIs(PORT_GAME_ROW_DPAD_UP, k)) {
    return -1;
  }
  if (portBindingsGameRowKeyIs(PORT_GAME_ROW_STICK_DOWN, k) || portBindingsGameRowKeyIs(PORT_GAME_ROW_DPAD_DOWN, k)) {
    return 1;
  }
  return 0;
}

bool onClose(float x, float y) {
  return sCloseRect[2] > sCloseRect[0] && x >= sCloseRect[0] && x <= sCloseRect[2] && y >= sCloseRect[1] &&
         y <= sCloseRect[3];
}

int event(const void* e) {
  const SDL_Event* ev = static_cast<const SDL_Event*>(e);
  if (!sView.open) {
    return 0;
  }
  switch (ev->type) {
  case SDL_EVENT_KEY_DOWN: {
    const SDL_Scancode k = ev->key.scancode;
    switch (k) {
    case SDL_SCANCODE_ESCAPE:
      if (!ev->key.repeat) {
        close();
      }
      return 1;
    default:
      break;
    }
    if (gameBKey(k)) { // the game's B on the keyboard (the foot's {B} picture names it; online too: it closes)
      if (!ev->key.repeat) {
        close();
      }
      return 1;
    }
    if (const int dir = scrollKey(k)) {
      if (!sView.held) {
        return 0; // online, these are the game's
      }
      sView.scroll += static_cast<float>(dir);
      return 1;
    }
    switch (k) {
    case SDL_SCANCODE_PAGEUP:
    case SDL_SCANCODE_PAGEDOWN:
      sView.scroll += k == SDL_SCANCODE_PAGEUP ? -10.f : 10.f;
      return 1;
    case SDL_SCANCODE_HOME:
      sView.scroll = -1e5f;
      return 1;
    case SDL_SCANCODE_END:
      sView.toBottom = true;
      return 1;
    default:
      return 0;
    }
  }
  case SDL_EVENT_MOUSE_WHEEL:
    sView.scroll -= ev->wheel.y * 3.f;
    return 1;
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
    if (ev->button.button == SDL_BUTTON_LEFT && onClose(ev->button.x, ev->button.y)) {
      close();
      return 1;
    }
    if (ev->button.button == SDL_BUTTON_RIGHT) { // (the mouse's back, as in the game's menus)
      close();
      return 1;
    }
    return sView.held ? 1 : 0;
  case SDL_EVENT_FINGER_DOWN:
  case SDL_EVENT_FINGER_MOTION:
  case SDL_EVENT_FINGER_UP: {
    if (ImGui::GetCurrentContext() == nullptr) {
      return 0;
    }
    const ImVec2 d = ImGui::GetIO().DisplaySize;
    const float fx = ev->tfinger.x * d.x, fy = ev->tfinger.y * d.y;
    if (ev->type == SDL_EVENT_FINGER_DOWN) {
      sView.fingerDown = true;
      sView.fingerY = fy;
      sView.fingerMoved = 0.f;
    } else if (ev->type == SDL_EVENT_FINGER_MOTION && sView.fingerDown) {
      const float lines = (sView.fingerY - fy) / std::max(1.f, d.y / 24.f);
      sView.scroll += lines;
      sView.fingerMoved += std::fabs(sView.fingerY - fy);
      sView.fingerY = fy;
    } else if (ev->type == SDL_EVENT_FINGER_UP) {
      const bool tap = sView.fingerDown && sView.fingerMoved < d.y / 60.f;
      sView.fingerDown = false;
      if (tap && onClose(fx, fy)) {
        close();
      }
    }
    return sView.held ? 1 : 0;
  }
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN:
    if (portMenuEventRole(ev) == PORT_MENU_BACK) { // (online too: the foot promises {B})
      close();
      return 1;
    }
    return 0;
  default:
    return 0;
  }
}

void section(int inGame) {
  ImGui::BeginDisabled(!inGame || !on());
  if (ImGui::Button(portTrLabel("Open the battle log##battle_log"))) {
    sView.fromPage = true;
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::TextDisabled("%s", portTr(portBattleLogCount() > 0 ? "The last battle's turns." : "No battle yet."));
}

const bool sAdded = [] {
  gPortBattleLogReader = 1;
  portSettingsDeclare("battle_log", 1, 0, 1);
  portSettingsAddToggle("Accessibility", "Battle log",
                        "Tactics gets Battle log, and {BATTLELOG} opens it too: the battle's turns as a list, "
                        "who did what, the damage, guards and statuses. Read text aloud reads it.",
                        0, "battle_log",
                        "battle log history turns what happened damage status guard recap list read aloud tactics");
  portSettingsAddSection("Accessibility", "Read the battle log",
                         "The last battle's turns, to read at your own pace: newest at the bottom. The game waits "
                         "while it is open (online it goes on).",
                         PORT_SETTING_IN_GAME, section, "battle log history turns read");
  portSettingsSetInside("Read the battle log", "Battle log"); // (its button in the row's panel: 8 rows a page)
  portSettingsAddOverlay(frame, event);
  portUiAddHeldPoster(heldPoster);
  portUiAddPoster(poster);
  portBindingsSetHandler(PORT_BIND_BATTLE_LOG, [](int, int repeat) {
    if (!on()) {
      return 0; // (the key is free for others while the log is off)
    }
    if (!repeat) {
      sView.open ? close() : open("its key");
    }
    return 1;
  });
  return true;
}();

} // namespace
