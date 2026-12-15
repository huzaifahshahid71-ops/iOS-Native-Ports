// The remake's 2D art prepares itself (no Prepare step to know about). The sets are made on this
// device from the player's own files, as before (remake_icons.cpp: icons and Tattle pictures; remake_ui.cpp: menus
// and windows), nothing shipped or downloaded; this only decides when.
//
// Each presented frame (an overlay, so the launcher and the game alike): a set to make (a folder with its files
// linked, found at start, or changed; its output missing, made from another folder, or of an older table version:
// each set's folder is named by its table's version) is started, one set at a time, icons first. A run is a worker
// thread below the game's threads with a pause between pieces while the game runs (longer on phones); its disc files
// are read on the main thread, in the game through the game's own open disc, a file a frame.
//
// Until a set is whole the game draws its own pictures; once it is, the set is registered at a quiet frame
// (portRemakeLookQuietFrame: the logos, or a room with no menu up and no room change asked), both sets in the same
// frame, Aurora's texture cache cleared (portModsRemakeTexturesAgain), so a picture is the game's or the remake's,
// never both. A set is let go the same way before it is made again (Rebuild, another folder). One quiet line says
// how far it is, in the game's corner while it runs ("Getting the remake's art ready: N%"), on Your games' rows in
// the launcher. Rebuild (troubleshooting) is under the Remake look row's lines.
#include "port/labs.h"
#include "port/menu_tap.h"
#include "port/practice.h"
#include "port/mods.h"
#include "port/remake_icons.h"
#include "port/remake_look.h"
#include "port/remake_music.h"
#include "port/remake_names.h"
#include "port/remake_toggle.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include "remake_art_auto.h"

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace {

constexpr const char* kLab = "remake_icons";

struct Set {
  const char* name;
  int (*state)(int* done, int* total);
  void (*start)(void);
  void (*step)(void);
  void (*forget)(void);
  int (*chosen)(void);
  int (*wanted)(void);
  void (*choose)(int want);
};
const Set kSets[2] = {
    {"icons", portRemakeIconsPrepState, portRemakeIconsPrepare, portRemakeIconsStep, portRemakeIconsForget,
     portRemakeIconsChosen, portRemakeIconsWanted, portRemakeIconsChoose},
    {"windows", portRemakeUiPrepState, portRemakeUiPrepare, portRemakeUiStep, portRemakeUiForget,
     portRemakeUiChosen, portRemakeUiWanted, portRemakeUiChoose},
};

int sState[2] = {PORT_REMAKE_PREP_NO_FILES, PORT_REMAKE_PREP_NO_FILES};
int sDone[2], sTotal[2];
bool sInRun[2];         // the set is part of this run of making (its share counted in the percent)
bool sRebuild = false;  // Rebuild pressed: both sets let go (in the game), then forgotten and made again
int sPercent = -1;
Uint64 sLookedAt = 0;

bool running() {
  return sState[0] == PORT_REMAKE_PREP_RUNNING || sState[1] == PORT_REMAKE_PREP_RUNNING;
}

void look() {
  for (int i = 0; i < 2; i++) {
    sState[i] = kSets[i].state(&sDone[i], &sTotal[i]);
  }
}

// the percent over the sets of this run (a set still to make counts as none of it done)
void percent() {
  int done = 0, total = 0;
  for (int i = 0; i < 2; i++) {
    if (sState[i] == PORT_REMAKE_PREP_NOT_MADE || sState[i] == PORT_REMAKE_PREP_RUNNING) {
      sInRun[i] = true;
    }
    if (!sInRun[i]) {
      continue;
    }
    total += std::max(1, sTotal[i]);
    done += sState[i] == PORT_REMAKE_PREP_RUNNING ? std::min(sDone[i], sTotal[i])
            : sState[i] == PORT_REMAKE_PREP_NOT_MADE ? 0
                                                     : std::max(1, sTotal[i]);
  }
  const bool busy = running() || sState[0] == PORT_REMAKE_PREP_NOT_MADE || sState[1] == PORT_REMAKE_PREP_NOT_MADE;
  if (!busy || total == 0) {
    sPercent = -1;
    sInRun[0] = sInRun[1] = false;
    return;
  }
  sPercent = std::min(99, done * 100 / total);
}

// the game's registration brought to what each set wants (made, whole, its row on), at a quiet frame only; while a
// set is still to make or being made, sets are only let go, never taken on: both arrive together, once
void choose(bool game) {
  const bool busy = running() || sState[0] == PORT_REMAKE_PREP_NOT_MADE || sState[1] == PORT_REMAKE_PREP_NOT_MADE;
  bool want[2];
  bool differs = false;
  for (int i = 0; i < 2; i++) {
    const bool chosen = kSets[i].chosen() != 0;
    want[i] = !sRebuild && sState[i] != PORT_REMAKE_PREP_NOT_MADE && kSets[i].wanted() != 0;
    if (busy && want[i] && !chosen) {
      want[i] = false; // (held back until the last set is whole)
    }
    differs = differs || want[i] != chosen;
  }
  if (!differs) {
    return;
  }
  if (!game) {
    // (the launcher: nothing registered yet; the game's start registers what is ready)
    for (int i = 0; i < 2; i++) {
      kSets[i].choose(want[i] ? 1 : 0);
    }
    return;
  }
  if (!portRemakeLookQuietFrame()) {
    return;
  }
  for (int i = 0; i < 2; i++) {
    kSets[i].choose(want[i] ? 1 : 0);
  }
  portModsRemakeTexturesAgain();
  std::printf("[remake art] registered at a quiet frame: icons %s, windows %s\n",
              kSets[0].chosen() ? "on" : "off", kSets[1].chosen() ? "on" : "off");
  std::fflush(stdout);
}

// the corner line while the game runs: small and dim, by the screen's safe area only (no touch-control layout),
// never while the settings page or a menu is up
void notice(bool game, int pageOpen) {
  if (!game || pageOpen || sPercent < 0 || !portRemakeLookOn() || portMenuOpen() || gPortLauncherShown) {
    return;
  }
  char text[160];
  std::snprintf(text, sizeof(text), portTr("Getting the remake's art ready: %d%%"), sPercent);
  const ImGuiViewport* vp = ImGui::GetMainViewport();
  ImFont* font = ImGui::GetFont();
  const float size = ImGui::GetFontSize() * 0.8f;
  const ImVec2 extent = font->CalcTextSizeA(size, FLT_MAX, 0.f, text);
  const float pad = size * 0.6f;
  const ImVec2 at(vp->WorkPos.x + vp->WorkSize.x - extent.x - pad, vp->WorkPos.y + pad);
  ImDrawList* dl = ImGui::GetForegroundDrawList();
  dl->AddText(font, size, ImVec2(at.x + 1.f, at.y + 1.f), IM_COL32(0, 0, 0, 110), text);
  dl->AddText(font, size, at, IM_COL32(255, 255, 255, 170), text);
  static bool sSaid = false; // (tests: the line shown, once a run)
  if (!sSaid) {
    sSaid = true;
    std::printf("[remake art] notice shown: %s (at %.0f, %.0f of %.0f x %.0f)\n", text, at.x, at.y, vp->WorkSize.x,
                vp->WorkSize.y);
    std::fflush(stdout);
  }
}

void tick(int pageOpen) {
  if (!portLabOn(kLab)) {
    return;
  }
  const bool game = rmauto::gameDisc();
  for (const Set& s : kSets) {
    s.step();
  }
  // (each state reads the folder's files: twice a second, every frame while a run goes)
  const Uint64 now = SDL_GetTicks();
  if (running() || sRebuild || now - sLookedAt >= 500 || sLookedAt == 0) {
    sLookedAt = now;
    look();
    percent();
    if (sRebuild) {
      // let go first (the game's frames keep drawing the set's files otherwise), then made again
      choose(game);
      if (!running() && !kSets[0].chosen() && !kSets[1].chosen()) {
        sRebuild = false;
        for (const Set& s : kSets) {
          s.forget();
        }
        std::printf("[remake art] rebuild: both sets made again\n");
        std::fflush(stdout);
        look();
      }
    }
    if (!sRebuild && !running()) {
      for (int i = 0; i < 2; i++) {
        if (sState[i] != PORT_REMAKE_PREP_NOT_MADE) {
          continue;
        }
        if (game && kSets[i].chosen()) {
          break; // (registered from before: let go at a quiet frame first, below)
        }
        if (!rtNamesReady()) { // (the sets name the remake's pictures by keys: the player's names first)
          rtNamesBuildAsync(portPracticeUserDir());
          break;
        }
        std::printf("[remake art] %s: made by itself (%s)\n", kSets[i].name,
                    game ? "while the game runs" : "in the launcher");
        std::fflush(stdout);
        kSets[i].start();
        look();
        break;
      }
    }
    if (!sRebuild) {
      choose(game);
    }
  }
  notice(game, pageOpen);
}

const bool sAdded = [] {
  portSettingsAddOverlay(tick, nullptr);
  return true;
}();

} // namespace

extern "C" int portRemakeArtBusy(void) {
  return sRebuild || running() || sState[0] == PORT_REMAKE_PREP_NOT_MADE || sState[1] == PORT_REMAKE_PREP_NOT_MADE
             ? 1
             : 0;
}

extern "C" void portRemakeArtFrame(void) {
  tick(0);
}

extern "C" int portRemakeArtProgress(void) {
  return sPercent;
}

extern "C" int portRemakeArtSettled(void) {
  if (sRebuild || running() || sState[0] == PORT_REMAKE_PREP_NOT_MADE || sState[1] == PORT_REMAKE_PREP_NOT_MADE) {
    return 0;
  }
  for (const Set& s : kSets) {
    if ((s.wanted() != 0) != (s.chosen() != 0)) {
      return 0;
    }
  }
  return 1;
}

// Rebuild, for troubleshooting only: under the Remake look row's lines (remake_ui.cpp's panel)
extern "C" void portRemakeArtRebuildPanel(int inGame) {
  (void)inGame;
  if (!portLabOn(kLab) || portRemakeMusicFolder()[0] == '\0') {
    return;
  }
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Troubleshooting: the remake's art is made again from your folder, by itself."));
  ImGui::PopStyleColor();
  ImGui::BeginDisabled(running() || sRebuild);
  if (ImGui::Button(portTrLabel("Rebuild remake art##remake_art_rebuild"))) {
    sRebuild = true;
    sLookedAt = 0;
    std::printf("[remake art] rebuild asked\n");
    std::fflush(stdout);
  }
  ImGui::EndDisabled();
}
