// Message log (Accessibility > Message log; L on the keyboard): the last 200
// pages of the message windows, who said them when the game says so, to read
// again. Two ways to read it:
//  - its key (L, Back + X): anywhere, in a talk or a battle too, the game held
//    where it is (frame advance's hold, as photo mode) and the log drawn over
//    the held frame by the UI kit in the game's look (port/include/port/ui_kit.h
//    portUiAddHeldPoster); closed, the game goes on from that same frame.
//    Online the other player's game can't be held: the log still opens, the
//    game going on under it (the kit's ordinary poster draws it then).
//  - the Start menu's Settings tab (Accessibility > Message log > Read the
//    message log): the same lines on a page of the menu.
// The pages come from message_text.cpp, as text to speech's do.
//
//   wheel, a finger's drag, Up/Down, PageUp/PageDown, Home/End   scroll
//   stick / d-pad (while held)                                    scroll
//   L, the game's B (its key, the controller's back), Esc, the foot's {B} Back key (a click or a tap),
//   a right click                                                 back to the game
#include "port/menu_buttons.h"
#include "port/bindings.h"
#include "port/pause_forms.h"
#include "port/practice.h"
#include "port/replay.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/speech.h" // (gPortMsgWindowsHidden)
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include "../message_text.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <string>
#include <vector>

extern "C" void portSettingsToggle(void);          // settings_ui.cpp
extern "C" void portShotRequest(const char* name);  // shot_aurora.c (port/platform.h, C only)

namespace {

constexpr size_t kKeep = 200;

struct Entry {
  std::string speaker; // UTF-8, empty when the game doesn't say
  std::string text;    // UTF-8
  std::string game;    // the words as the game has them (its encoding: the game's font)
};
std::deque<Entry> sLog;

struct {
  bool open, held, toBottom, fromPage;
  int wasHeld;   // portFrameAdvanceHeld() before it (given back)
  float scroll;  // lines to scroll at the next draw (keys, stick, wheel, drag)
  int first;     // the top line shown
  int openedFrames; // presented frames since it opened (tests)
  Uint64 last;
  float fingerY;    // a finger down on the window: where (the window's pixels), and how far it moved
  float fingerMoved;
  bool fingerDown;
} sView;

// the Close key as last drawn, in the window's pixels (x0, y0, x1, y1); x1 <= x0: none
float sCloseRect[4];

// who says it: the speaking NPC's name in the message data, when it is one a
// player can read (the game keeps its own, often Japanese, names there: those
// are left out)
std::string speakerOf(const char* name) {
  if (name == nullptr || name[0] == '\0') {
    return "";
  }
  for (const char* c = name; *c != '\0'; c++) {
    const unsigned char u = static_cast<unsigned char>(*c);
    if (u < 0x20 || u >= 0x7F) {
      return "";
    }
  }
  return name;
}

void add(const void*, const std::string& words, const char* speaker, bool fresh) {
  if (!fresh) {
    return; // paged back to: already here
  }
  Entry e{speakerOf(speaker), msgtext::utf8(words.c_str()), words};
  if (e.text.empty()) {
    return;
  }
  sLog.push_back(std::move(e));
  while (sLog.size() > kKeep) {
    sLog.pop_front();
  }
  static const bool sPrint = SDL_getenv("TTYD_MESSAGE_LOG_PRINT") != nullptr; // tests: each page on stdout
  if (sPrint) {
    std::printf("[message log] %s%s%s\n", sLog.back().speaker.c_str(), sLog.back().speaker.empty() ? "" : ": ",
                sLog.back().text.c_str());
    std::fflush(stdout);
  }
}

// The log's lines in the game's encoding, wrapped at cols columns, newest last: each page with its speaker
// ("Name: ..."), a blank line between pages; at most max (the newest)
int logLinesAt(char (*out)[PORT_PAUSE_LINE], int max, int cols) {
  std::vector<std::string> lines;
  for (const Entry& e : sLog) {
    const std::string page = e.speaker.empty() ? e.game : e.speaker + ": " + e.game;
    char wrapped[2048];
    portPauseWrapCols(page.c_str(), wrapped, sizeof(wrapped), cols);
    for (char* line = wrapped; line != nullptr;) {
      char* end = std::strchr(line, '\n');
      if (end != nullptr) {
        *end = '\0';
      }
      lines.emplace_back(line);
      line = end != nullptr ? end + 1 : nullptr;
    }
    lines.emplace_back(); // (a gap between pages)
  }
  if (!lines.empty()) {
    lines.pop_back();
  }
  const size_t from = lines.size() > size_t(max) ? lines.size() - size_t(max) : 0;
  int n = 0;
  for (size_t i = from; i < lines.size(); i++) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", lines[i].c_str());
  }
  if (n == 0 && max > 0) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", portTrGame("Nothing yet: the message windows' pages show here."));
  }
  return n;
}

// The Start menu's form (port/include/port/pause_forms.h): the log read on a page in the game's windows, in its
// own font and encoding, newest at the bottom (the Start menu already holds the game)
int logLines(char (*out)[PORT_PAUSE_LINE], int max) { return logLinesAt(out, max, 44); }

void open() {
  if (sView.open) {
    return;
  }
  if (portReplayActive()) {
    // (a replay plays the game back as recorded: held here, it would be out of step)
    portSaveStateNotice("Message log: not in a replay.");
    return;
  }
  sView.open = true;
  gPortMsgWindowsHidden = 1; // (the speech windows under it hidden: they'd show through the dimmed frame)
  sView.toBottom = true;
  sView.scroll = 0.f;
  sView.openedFrames = 0;
  sView.fingerDown = false;
  sView.last = SDL_GetTicksNS();
  // held where it is; online the other players' game can't be (it goes on, and the controller stays the game's)
  sView.held = !portStateSyncOn();
  if (sView.held) {
    sView.wasHeld = portFrameAdvanceHeld();
    portFrameAdvanceHold(PORT_FRAME_HOLD_FEATURE);
  }
  std::printf("[message log] open (%d pages, %s)\n", int(sLog.size()), sView.held ? "the game held" : "online: not held");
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
  std::printf("[message log] closed: the game goes on (%d frames shown)\n", sView.openedFrames);
  std::fflush(stdout);
}

// --- drawn by the kit (port/include/port/ui_kit.h) -------------------------------------------------------------

constexpr float kLineScale = 0.72f, kLineStep = 20.f, kHintScale = 0.6f, kKeyScale = 0.7f;

void post() {
  static char lines[256][PORT_PAUSE_LINE];
  const float hw = portUiSafeHalfWidth();
  const float w = std::min(560.f, 2.f * hw - 32.f), x = -w * 0.5f;
  const float top = std::min(portUiSafeTop() - 26.f, 196.f), foot = std::max(portUiSafeBottom() + 12.f, -200.f);
  const float h = top - foot;
  const int cols = std::max(24, int((w - 48.f) / 12.f)); // (the game's letters at 0.72: about 12 units each)
  const int n = logLinesAt(lines, 256, cols);
  // the picture behind dimmed, as under the game's own menus
  portUiPostFlat("msglog-dim", -portUiHalfWidth() - 8.f, 248.f, 2.f * portUiHalfWidth() + 16.f, 496.f, 0x000000A0u,
                 0.f);
  portUiPostWindowKind("msglog", PORT_UI_WIN_MENU, x, top, w, h, PORT_UI_WHITE);
  portUiPostTitle("msglog", 0.f, top + 14.f, std::min(240.f, w - 40.f), portUiGameText("Message log"));
  // the way back: the game's B as its button picture on the kit's key plate at the foot, as the Badges window's and
  // the Battle log's (a click or a tap on it too); no desktop Close key, no words for a key
  const char* backText = portUiGameText("{B} Back");
  const float keyW = std::max(120.f, portUiMeasure(backText, kKeyScale) + 32.f), keyH = 28.f;
  const float keyX = -keyW * 0.5f, keyY = foot + 14.f + keyH;
  portUiPostWindowKind("msglog-close", PORT_UI_WIN_MENU, keyX, keyY, keyW, keyH, PORT_UI_KEY);
  portUiPostText("msglog-close", 0.f, keyY - (keyH - 24.f * kKeyScale) * 0.5f, kKeyScale, PORT_UI_INK,
                 PORT_UI_CENTRE | PORT_UI_SQUEEZE, keyW - 12.f, backText);
  portUiHitRect(keyX, keyY, keyW, keyH, sCloseRect);
  // the lines: newest at the bottom; the view where it was scrolled to
  float linesTop = top - 26.f;
  if (!sView.held) { // (online the game goes on under it: said once, under the title)
    portUiPostText("msglog", 0.f, linesTop, kHintScale, PORT_UI_DIM, PORT_UI_CENTRE | PORT_UI_SQUEEZE, w - 48.f,
                   portUiGameText("Online, the game goes on under it."));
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
    portUiPostText("msglog", x + 24.f, linesTop - float(i - sView.first) * kLineStep, kLineScale, PORT_UI_INK,
                   PORT_UI_LEFT | PORT_UI_SQUEEZE, w - 48.f, lines[i]);
  }
  if (n > visible) {
    char pos[32];
    std::snprintf(pos, sizeof(pos), "%d-%d/%d", sView.first + 1, std::min(n, sView.first + visible), n);
    portUiPostText("msglog", x + w - 20.f, keyY - 2.f, 0.55f, PORT_UI_DIM, PORT_UI_RIGHT, 0.f, pos);
  }
}

// over the held frame (its hold's redraws) ...
void heldPoster() {
  if (sView.open && sView.held) {
    post();
  }
}

// ... or, online (not held), with the game's frames
void poster() {
  if (sView.open && !sView.held) {
    post();
  }
}

SDL_Gamepad* pad() { return SDL_GetGamepadFromPlayerIndex(0); }

// Tests: $TTYD_MESSAGE_LOG_TEST=<pages>: once that many pages are in the log, the log opened 30 presented frames
// later. $TTYD_MESSAGE_LOG_CLOSE=<frames> (default 180 with the test): opened either way (its key too), its
// picture (msglog_open) taken at half that many presented frames and the log closed at that many, so a script
// held under it goes on
void testFrame() {
  static const char* spec = SDL_getenv("TTYD_MESSAGE_LOG_TEST");
  static const char* closeSpec = SDL_getenv("TTYD_MESSAGE_LOG_CLOSE");
  static int frame, at = -1;
  if (spec != nullptr && at != -2) {
    if (at < 0 && int(sLog.size()) >= std::max(1, std::atoi(spec))) {
      at = 30;
    }
    if (at > 0 && ++frame == at) {
      at = -2;
      open();
      std::printf("[message log] test: open at %.1f s, %d pages, %s\n", double(SDL_GetTicks()) / 1000.0,
                  int(sLog.size()), sView.held ? "held" : "not held");
      std::fflush(stdout);
    }
  }
  if (!sView.open || (spec == nullptr && closeSpec == nullptr)) {
    return;
  }
  const int closeAt = closeSpec != nullptr ? std::max(20, std::atoi(closeSpec)) : 180;
  if (sView.openedFrames == closeAt / 2) {
    portShotRequest("msglog_open"); // (taken of the held frame, the log on it: portShotHeld)
  } else if (sView.openedFrames >= closeAt) {
    close();
    std::printf("[message log] test: closed\n");
    std::fflush(stdout);
  }
}

// each presented frame: the tests, the full page's button, and while held the controller's scrolling
void frame(int pageOpen) {
  testFrame();
  if (sView.fromPage && pageOpen) { // the settings page's button: the page closes, the log opens
    sView.fromPage = false;
    portSettingsToggle();
    open();
    return;
  }
  sView.fromPage = false;
  if (!sView.open) {
    return;
  }
  sView.openedFrames++;
  if (sView.held && !portFrameAdvanceHeld()) {
    sView.held = false; // something else let the game go (a save state's load): the game's frames draw it now
  }
  const Uint64 now = SDL_GetTicksNS();
  const float dt = std::min(float(now - sView.last) / 1e9f, 0.1f);
  sView.last = now;
  if (sView.held && !pageOpen) { // the controller is the log's while the game is held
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
    return 0; // (L opens it: the Message log binding, below)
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
    return sView.held ? 1 : 0; // (held: the game takes no clicks under it)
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
      // a drag scrolls as a page does: the lines follow the finger (a line about 1/24 of the screen)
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
  ImGui::BeginDisabled(!inGame);
  if (ImGui::Button(portTrLabel("Open the message log##message_log"))) {
    sView.fromPage = true;
  }
  ImGui::EndDisabled();
  ImGui::SameLine();
  ImGui::TextDisabled(portTr("%d pages kept"), int(sLog.size()));
}

const char* logHelp() { return "Up and down scroll, left and right by page. {B}: back."; }

const PortPauseInfo kLogPage = {"Message log", logLines, nullptr, logHelp, nullptr, nullptr, 1};

int formRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Read the message log",
                        "The last 200 pages of the message windows, to read again at your own pace: newest at the "
                        "bottom.",
                        nullptr, 0);
  std::snprintf(out[0].value, sizeof(out[0].value), portTrGame("%d pages kept"), int(sLog.size()));
  return 1;
}

const char* formAct(int, int dir) {
  if (dir == 0) {
    portPauseInfoOpen(&kLogPage);
  }
  return nullptr;
}

const PortPauseForm kForm = {"Accessibility", "Message log", formRows, formAct};

const bool sAdded = [] {
  portSettingsAddSection("Accessibility", "Message log",
                         "The last 200 pages of the message windows, to read again at your own pace: newest at the "
                         "bottom. {LOG} opens it too. The game waits while it is open (online it goes on).",
                         PORT_SETTING_IN_GAME, section,
                         "message log history backlog transcript conversation dialogue text read again scroll back");
  portSettingsAddOverlay(frame, event);
  portUiAddHeldPoster(heldPoster);
  portUiAddPoster(poster);
  // the Message log binding (Controls > Bindings, L): open, and closed again
  portBindingsSetHandler(PORT_BIND_MESSAGE_LOG, [](int, int repeat) {
    if (!repeat) {
      sView.open ? close() : open();
    }
    return 1;
  });
  msgtext::listen(add, nullptr);
  portPauseAddForm(&kForm);
  return true;
}();

} // namespace
