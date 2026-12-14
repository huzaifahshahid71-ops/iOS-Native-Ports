// Device check (Graphics > Quality; tagged Experimental): a check of about a minute while the player plays on, in
// the room they are in, that measures this device's frames and suggests graphics settings, saying why.
//
//   1. the player's own settings, as they are;
//   2. if those are slow: the costly options off (the graphics watchdog's first step, gfx_guard_aurora.c:
//      supersampling, the screen-space lighting, paper shadows and edges, bloom, Remaster's ambient occlusion,
//      depth of field and rim light, the picture filters, stereoscopic 3D, in-between frames);
//   3. if still slow: also the picture at 480 lines.
// Each part: 2 s to settle, then 10 s of frames measured (only frames of play: the field or a battle, no Start
// menu, settings page or pause; port/src/common/device_check_pc.c). A part that keeps up with the frame rate
// asked for (the mean within 8%, the slowest 5% within 1.6x) ends it. settings.txt is left alone meanwhile
// (portSettingsHoldSaves) and the player's values come back after; the result card (over the held game, in the
// game's look) says what it found, and Use these keeps the suggestion, Keep mine the player's own.
// The remake look and HD textures aren't switched (their cost is memory and loading, not frames): the card says
// whether they fit, from the frames' room to spare and the device's graphics memory (portLowMemoryGfx).
//
// Started from the page's button (the page closes) or the Start menu's row; it waits until the game plays.
// Never online or in a replay. Keys while the card is up: {A} or Enter, Use these; {B} or Esc, Keep mine; a click
// or a tap on either. Tests: $TTYD_DEVICE_CHECK_TEST=<n>: its parts 0.5 s + 2 s, the card's picture (device_check)
// at n / 2 frames up and Keep mine at n; $TTYD_DEVICE_CHECK_START=1: asked as soon as the game plays;
// "[device check] ..." lines.
#include "port/display.h"
#include "port/menu_buttons.h"
#include "port/pause_forms.h"
#include "port/practice.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

extern "C" void portSettingsToggle(void);         // settings_ui.cpp
extern "C" void portShotRequest(const char* name); // shot_aurora.c
extern "C" int portDeviceCheckPlayable(void);     // device_check_pc.c
extern "C" int portLowMemoryGfx(void);            // handheld_aurora.c

namespace {

// the costly options (the watchdog's first step): off in parts 2 and 3
const char* const kCostly[] = {"supersample", "rt_lighting",   "paper_shadows", "paper_edges", "bloom",
                               "remaster_ssao", "remaster_dof", "remaster_rim", "post_filter", "stereo_3d"};
constexpr int kCostlyCount = int(sizeof(kCostly) / sizeof(kCostly[0]));

enum State { kIdle, kWaiting, kMeasuring, kCard };
enum Verdict { kFits, kLighter, kLowRes, kSlow };

struct Part {
  int which = 0; // 1 yours, 2 costly off, 3 also 480 lines
  float mean = 0.f, p95 = 0.f, fps = 0.f;
  bool fits = false;
};

struct {
  State state = kIdle;
  bool fromPage = false;
  int part = 0, parts = 0;        // the part measuring now (1..), and how many there could be
  int origCostly[kCostlyCount]{}; // the player's values
  bool hadCostly[kCostlyCount]{}; // the key exists here
  std::string origFramerate;
  int origResolution = 0;
  float settleMs = 0.f, measuredMs = 0.f;
  std::vector<float> samples;
  Part done[3];
  int doneCount = 0;
  Verdict verdict = kFits;
  int suggest = 1; // the part whose settings are suggested
  int cardFrames = 0;
  int holdIn = 0; // frames before the card holds the game: the measuring notice closes first (held, it stayed up)
  int wasHeld = 0;
  float useRect[4]{}, keepRect[4]{};
  bool test = false;
} s;

bool testOn() {
  static const char* t = SDL_getenv("TTYD_DEVICE_CHECK_TEST");
  return t != nullptr && std::atoi(t) > 0;
}

float settleFor() { return s.test ? 500.f : 2000.f; }
float measureFor() { return s.test ? 2000.f : 10000.f; }

// the frame rate the player asks for: in-between frames' rate, else the game's 60
float targetMs(int part) {
  const char* fr = portSettings()->framerate;
  const int hz = part >= 2 ? 60 : std::max(60, std::atoi(fr)); // ("display" reads 0: 60)
  return 1000.f / float(hz);
}

bool anyCostlyOn() {
  for (int i = 0; i < kCostlyCount; i++) {
    if (s.hadCostly[i] && s.origCostly[i] != 0) {
      return true;
    }
  }
  return std::strcmp(s.origFramerate.c_str(), "60") != 0;
}

void setInt(const char* key, int v) {
  char buf[16];
  std::snprintf(buf, sizeof(buf), "%d", v);
  portSettingsSetKey(key, buf);
}

// part's settings in place (1: the player's own)
void applyPart(int part) {
  for (int i = 0; i < kCostlyCount; i++) {
    if (s.hadCostly[i]) {
      setInt(kCostly[i], part >= 2 ? 0 : s.origCostly[i]);
    }
  }
  portSettingsSetKey("framerate", part >= 2 ? "60" : s.origFramerate.c_str());
  setInt("resolution", part >= 3 ? 1 : s.origResolution);
  portSettingsApply();
}

void startPart(int part) {
  s.part = part;
  s.settleMs = 0.f;
  s.measuredMs = 0.f;
  s.samples.clear();
  applyPart(part);
  std::printf("[device check] part %d of %d\n", part, s.parts);
  std::fflush(stdout);
}

const char* refusal() {
  return portDeviceCheckPlayable() == 2 ? "Device check: not online or in a replay." : nullptr;
}

void ask() {
  if (s.state != kIdle) {
    return;
  }
  if (refusal() != nullptr) {
    portSaveStateNotice(refusal());
    return;
  }
  s.test = testOn();
  for (int i = 0; i < kCostlyCount; i++) {
    const int* v = portSettingsFind(kCostly[i]);
    s.hadCostly[i] = v != nullptr;
    s.origCostly[i] = v != nullptr ? *v : 0;
  }
  s.origFramerate = portSettings()->framerate;
  s.origResolution = portSettings()->resolution;
  s.doneCount = 0;
  s.parts = 1 + (anyCostlyOn() ? 1 : 0) + (s.origResolution != 1 ? 1 : 0);
  s.state = kWaiting;
  portSettingsHoldSavesFor(PORT_HOLD_SAVES_DEVICE, 1); // (the parts' settings are never saved; the player's come back after)
  std::printf("[device check] asked: up to %d parts (framerate %s, resolution %d)\n", s.parts, s.origFramerate.c_str(),
              s.origResolution);
  std::fflush(stdout);
}

void finishMeasuring() {
  applyPart(1); // (the player's own back while the card is up)
  const Part& last = s.done[s.doneCount - 1];
  if (s.done[0].fits) {
    s.verdict = kFits;
    s.suggest = 1;
  } else if (last.fits) {
    s.verdict = last.which == 3 ? kLowRes : kLighter;
    s.suggest = last.which;
  } else {
    s.verdict = kSlow;
    s.suggest = last.which;
  }
  s.state = kCard;
  s.cardFrames = 0;
  // (the hold waits for the measuring notice's close: a held frame kept it over the card)
  s.holdIn = PORT_UI_OPEN_FRAMES + 4;
  std::printf("[device check] verdict %d: suggests part %d (%.0f fps as you have it)\n", int(s.verdict), s.suggest,
              double(s.done[0].fps));
  std::fflush(stdout);
}

void endPart() {
  std::vector<float> v = s.samples;
  std::sort(v.begin(), v.end());
  Part p;
  p.which = s.part;
  float sum = 0.f;
  for (float x : v) {
    sum += x;
  }
  p.mean = v.empty() ? 0.f : sum / float(v.size());
  p.p95 = v.empty() ? 0.f : v[std::min(v.size() - 1, v.size() * 95 / 100)];
  p.fps = p.mean > 0.f ? 1000.f / p.mean : 0.f;
  const float t = targetMs(s.part);
  p.fits = p.mean <= t * 1.08f && p.p95 <= t * 1.6f;
  s.done[s.doneCount++] = p;
  std::printf("[device check] part %d: %.2f ms mean, %.2f ms p95, %.0f fps (%d frames) %s\n", p.which, double(p.mean),
              double(p.p95), double(p.fps), int(v.size()), p.fits ? "keeps up" : "slow");
  std::fflush(stdout);
  if (p.fits) {
    finishMeasuring();
    return;
  }
  // the next lighter part there is: the costly options off (if any were on), then 480 lines (if not already)
  int next = 0;
  if (s.part == 1) {
    next = anyCostlyOn() ? 2 : (s.origResolution != 1 ? 3 : 0);
  } else if (s.part == 2) {
    next = s.origResolution != 1 ? 3 : 0;
  }
  if (next == 0) {
    finishMeasuring();
  } else {
    startPart(next);
  }
}

void closeCard(bool use) {
  if (s.state != kCard) {
    return;
  }
  if (use && s.suggest >= 2) {
    applyPart(s.suggest);
  }
  portSettingsHoldSavesFor(PORT_HOLD_SAVES_DEVICE, 0);
  if (use && s.suggest >= 2) {
    portSettingsSave();
  }
  portFrameAdvanceHold(s.wasHeld);
  s.state = kIdle;
  std::printf("[device check] %s\n", use && s.suggest >= 2 ? "used: the suggestion saved" : "kept the player's own");
  std::fflush(stdout);
}

// --- the result's lines (English: translated where shown) ------------------------------------------------------

// line i of the result, made in the language of tr (portTr for the page, portTrGame for the card): false past the last
bool resultLine(int i, const char* (*tr)(const char*), char* out, size_t size) {
  const Part& first = s.done[0];
  const Part& best = s.done[std::max(0, s.doneCount - 1)];
  int n = 0;
  auto line = [&](const char* fmt, int a, int b) {
    if (n++ == i) {
      std::snprintf(out, size, tr(fmt), a, b);
      return true;
    }
    return false;
  };
  switch (s.verdict) {
  case kFits:
    if (line("Your settings keep up here: %d frames a second.", int(first.fps + 0.5f), 0)) {
      return true;
    }
    break;
  case kLighter:
    if (line("The costly effects slow this device: %d frames a second with them, %d without. Suggested: off.",
             int(first.fps + 0.5f), int(best.fps + 0.5f))) {
      return true;
    }
    break;
  case kLowRes:
    if (line("Even without the costly effects it is slow; at 480 lines it keeps up: %d frames a second, from %d. "
             "Suggested: both.",
             int(best.fps + 0.5f), int(first.fps + 0.5f))) {
      return true;
    }
    break;
  case kSlow:
    if (line("This room is slow here even at the lightest settings: %d frames a second, from %d. Suggested: the "
             "lightest.",
             int(best.fps + 0.5f), int(first.fps + 0.5f))) {
      return true;
    }
    break;
  }
  // the remake look and HD textures, from the room to spare and the device's graphics memory
  const char* look = portLowMemoryGfx() ? "Little graphics memory here: leave the remake look and HD textures off."
                     : s.verdict == kFits && first.mean <= targetMs(1) * 0.6f
                         ? "Room to spare: HD textures and the remake look fit."
                     : s.verdict == kFits ? "HD textures fit; the remake look may be too heavy here."
                                          : "The remake look is too heavy here; HD textures fit.";
  if (line(look, 0, 0)) {
    return true;
  }
  return false;
}

// --- the card, over the held game (the UI kit) -----------------------------------------------------------------

constexpr float kLineScale = 0.66f, kKeyScale = 0.7f;

void heldPoster() {
  if (s.state != kCard || s.holdIn > 0) {
    return;
  }
  const float hw = portUiSafeHalfWidth();
  const float w = std::min(500.f, 2.f * hw - 32.f), x = -w * 0.5f;
  char lines[4][256];
  int count = 0, rows = 0;
  while (count < 4 && resultLine(count, portTrGame, lines[count], sizeof(lines[0]))) {
    rows += std::max(1, portUiTextLines(kLineScale, w - 48.f, lines[count]));
    count++;
  }
  const bool choice = s.suggest >= 2;
  const float keyH = 28.f;
  const float h = 40.f + float(rows) * 24.f * kLineScale + float(count) * 8.f + keyH + 30.f;
  const float top = h * 0.5f + 10.f;
  portUiPostFlat("devcheck-dim", -portUiHalfWidth() - 8.f, 248.f, 2.f * portUiHalfWidth() + 16.f, 496.f, 0x00000090u,
                 0.f);
  portUiPostWindowKind("devcheck", PORT_UI_WIN_MENU, x, top, w, h, PORT_UI_WHITE);
  portUiPostTitle("devcheck", 0.f, top + 14.f, std::min(220.f, w - 40.f), portUiGameText("Device check"));
  float y = top - 30.f;
  for (int i = 0; i < count; i++) {
    portUiPostText("devcheck", x + 24.f, y, kLineScale, PORT_UI_INK, PORT_UI_LEFT, w - 48.f, lines[i]);
    y -= float(std::max(1, portUiTextLines(kLineScale, w - 48.f, lines[i]))) * 24.f * kLineScale + 8.f;
  }
  // the keys, each with its button's picture (the hint line said the same in words; the keys say it now): Use these
  // and Keep mine (one, Close, when there's nothing to change), for a controller, the keyboard, a mouse or a finger
  // (each text copied: portUiGameText's buffers are reused)
  const std::string useText = portUiGameText(choice ? "{A} Use these" : "{A} Close");
  const std::string keepText = portUiGameText("{B} Keep mine");
  const float useW = portUiMeasure(useText.c_str(), kKeyScale) + 28.f;
  const float keepW = portUiMeasure(keepText.c_str(), kKeyScale) + 28.f;
  const float keyY = top - h + 14.f + keyH;
  const float total = choice ? useW + 16.f + keepW : useW;
  const float ux = -total * 0.5f;
  portUiPostWindowKind("devcheck-use", PORT_UI_WIN_MENU, ux, keyY, useW, keyH, PORT_UI_KEY);
  portUiPostText("devcheck-use", ux + useW * 0.5f, keyY - (keyH - 24.f * kKeyScale) * 0.5f, kKeyScale, PORT_UI_INK,
                 PORT_UI_CENTRE, 0.f, useText.c_str());
  portUiHitRect(ux, keyY, useW, keyH, s.useRect);
  if (choice) {
    const float kx = ux + useW + 16.f;
    portUiPostWindowKind("devcheck-keep", PORT_UI_WIN_MENU, kx, keyY, keepW, keyH, PORT_UI_KEY);
    portUiPostText("devcheck-keep", kx + keepW * 0.5f, keyY - (keyH - 24.f * kKeyScale) * 0.5f, kKeyScale,
                   PORT_UI_INK, PORT_UI_CENTRE, 0.f, keepText.c_str());
    portUiHitRect(kx, keyY, keepW, keyH, s.keepRect);
  } else {
    s.keepRect[2] = s.keepRect[0];
  }
}

// while measuring, a notice at the top: which part, and to play on
void poster() {
  static char text[160];
  if (s.state == kWaiting) {
    portUiPostNotice("devcheck-run", PORT_UI_AT_TOP, 0,
                     portUiGameText("Device check: it starts once you are back in the game."));
  } else if (s.state == kMeasuring) {
    std::snprintf(text, sizeof(text), portTrGame("Device check %d of %d: play on as usual."), s.part, s.parts);
    portUiPostNotice("devcheck-run", PORT_UI_AT_TOP, 0, text);
  }
}

bool inRect(const float r[4], float x, float y) {
  return r[2] > r[0] && x >= r[0] && x <= r[2] && y >= r[1] && y <= r[3];
}

// --- each presented frame ---------------------------------------------------------------------------------------

void frame(int pageOpen) {
  if (s.fromPage && pageOpen) { // the page's button: the page closes, the check waits for the game
    s.fromPage = false;
    portSettingsToggle();
    ask();
    return;
  }
  s.fromPage = false;
  if (s.state == kIdle && SDL_getenv("TTYD_DEVICE_CHECK_START") != nullptr) {
    static bool sTestAsked;
    if (!sTestAsked && portDeviceCheckPlayable() == 1) {
      sTestAsked = true;
      ask();
    }
  }
  if (s.state == kCard) {
    if (s.holdIn > 0) {
      if (--s.holdIn == 0) {
        s.wasHeld = portFrameAdvanceHeld();
        portFrameAdvanceHold(PORT_FRAME_HOLD_FEATURE);
      }
      return;
    }
    s.cardFrames++;
    if (s.test) {
      const int n = std::atoi(SDL_getenv("TTYD_DEVICE_CHECK_TEST"));
      if (s.cardFrames == n / 2) {
        portShotRequest("device_check");
      } else if (s.cardFrames >= n) {
        closeCard(false);
      }
    }
    return;
  }
  if (s.state != kWaiting && s.state != kMeasuring) {
    return;
  }
  const int playable = portDeviceCheckPlayable();
  if (playable == 2) { // (went online meanwhile: the player's own back, no card)
    applyPart(1);
    portSettingsHoldSavesFor(PORT_HOLD_SAVES_DEVICE, 0);
    s.state = kIdle;
    portSaveStateNotice("Device check: not online or in a replay.");
    return;
  }
  if (pageOpen || playable != 1 || portFrameAdvanceHeld()) {
    return; // (only play counts: no menu, page or hold)
  }
  if (s.state == kWaiting) {
    s.state = kMeasuring;
    startPart(1);
    return;
  }
  float interval[PORT_PERF_SAMPLES], work[PORT_PERF_SAMPLES];
  const int n = portPerfSamples(interval, work, 1);
  if (n < 1) {
    return;
  }
  const float ms = std::min(interval[n - 1], 250.f); // (a load's one long frame isn't the device's pace)
  if (s.settleMs < settleFor()) {
    s.settleMs += ms;
    return;
  }
  s.samples.push_back(ms);
  s.measuredMs += ms;
  if (s.measuredMs >= measureFor()) {
    endPart();
  }
}

int event(const void* e) {
  if (s.state != kCard || s.holdIn > 0) {
    return 0;
  }
  const SDL_Event* ev = static_cast<const SDL_Event*>(e);
  switch (ev->type) {
  case SDL_EVENT_KEY_DOWN:
    if (ev->key.repeat) {
      return 1;
    }
    if (ev->key.scancode == SDL_SCANCODE_RETURN || ev->key.scancode == SDL_SCANCODE_KP_ENTER ||
        ev->key.scancode == SDL_SCANCODE_SPACE) {
      closeCard(true);
      return 1;
    }
    if (ev->key.scancode == SDL_SCANCODE_ESCAPE || ev->key.scancode == SDL_SCANCODE_BACKSPACE) {
      closeCard(false);
      return 1;
    }
    return 0;
  case SDL_EVENT_GAMEPAD_BUTTON_DOWN: {
    const int role = portMenuEventRole(ev);
    if (role == PORT_MENU_CONFIRM) {
      closeCard(true);
      return 1;
    }
    if (role == PORT_MENU_BACK) {
      closeCard(false);
      return 1;
    }
    return 0;
  }
  case SDL_EVENT_MOUSE_BUTTON_DOWN:
    if (ev->button.button == SDL_BUTTON_LEFT) {
      if (inRect(s.useRect, ev->button.x, ev->button.y)) {
        closeCard(true);
      } else if (inRect(s.keepRect, ev->button.x, ev->button.y)) {
        closeCard(false);
      }
    }
    return 1; // (held: the game takes no clicks under it)
  case SDL_EVENT_FINGER_DOWN:
    return 1;
  case SDL_EVENT_FINGER_UP: {
    if (ImGui::GetCurrentContext() == nullptr) {
      return 1;
    }
    const ImVec2 d = ImGui::GetIO().DisplaySize;
    const float fx = ev->tfinger.x * d.x, fy = ev->tfinger.y * d.y;
    if (inRect(s.useRect, fx, fy)) {
      closeCard(true);
    } else if (inRect(s.keepRect, fx, fy)) {
      closeCard(false);
    }
    return 1;
  }
  default:
    return 0;
  }
}

// --- the page's section, and the Start menu's row ----------------------------------------------------------------

void section(int inGame) {
  ImGui::BeginDisabled(!inGame || s.state != kIdle);
  if (ImGui::Button(portTrLabel("Check this device##device_check"))) {
    s.fromPage = true;
  }
  ImGui::EndDisabled();
  if (!inGame) {
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr("Start a game first: the check measures the game as it plays."));
  }
  if (s.doneCount > 0 && s.state == kIdle) {
    char line[256];
    for (int i = 0; i < 4 && resultLine(i, portTr, line, sizeof(line)); i++) {
      ImGui::TextWrapped("%s", line);
    }
  }
}

const char kHelp[] = "About a minute while you play: it measures this device in the room you are in (a busy one is "
                     "best, like Rogueport's plaza), then suggests graphics settings and says why.";

int formRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Check this device", kHelp, nullptr, 0, PORT_PAUSE_ROW_CONFIRM);
  return 1;
}

const char* formAct(int, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (refusal() != nullptr) {
    return refusal();
  }
  ask();
  return "The check starts once the menu is closed. Play on as usual.";
}

const PortPauseForm kForm = {"Graphics", "Device check", formRows, formAct};

const bool sAdded = [] {
  portSettingsAddSection("Graphics", "Device check", kHelp, PORT_SETTING_IN_GAME, section,
                         "device check benchmark test measure fps frame rate auto settings recommend phone handheld "
                         "performance");
  portPauseAddForm(&kForm);
  portSettingsAddOverlay(frame, event);
  portUiAddHeldPoster(heldPoster);
  portUiAddPoster(poster);
  return true;
}();

} // namespace
