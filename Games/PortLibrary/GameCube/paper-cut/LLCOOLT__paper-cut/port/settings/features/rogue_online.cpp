// The roguelike's seed codes, today's run and its online runs (port/include/port/rogue.h, rogue_net_aurora.c;
// docs/ROGUELIKE.md "Seed codes and the daily run", "Online"): a section of its own on the Modes tab and in the Start
// menu's Settings tab (the run's own section is rogue.cpp's), and over the picture the others' runs (versus, race)
// or the host's floor (a co-op guest).
#include "port/rogue.h"
#include "../settings_ui.h"
#include "port/companion_menu.h"
#include "port/date_seed.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include <SDL3/SDL_clipboard.h>
#include <SDL3/SDL_stdinc.h>
#include <imgui.h>
#include <cfloat>
#include <cstdio>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Roguelike: seeds and online";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";
constexpr const char* kCodeChars = "0123456789ABCDEFGHJKMNPQRSTVWXYZ-";

int setting(const char* key, int fallback) {
  const int* v = portSettingsFind(key);
  return v != nullptr ? *v : fallback;
}

// the code of the run the settings make (a seed of 0 is a new one each run: no code)
bool settingsCode(char* out, int size) {
  const int seed = setting("rogue_seed", 0);
  if (seed == 0) {
    return false;
  }
  portRogueCode(unsigned(seed), setting("rogue_difficulty", ROGUE_NORMAL), setting("rogue_floors", 1), out, size);
  return true;
}

// a code taken into the settings: English, what came of it
const char* takeCode(const char* text) {
  unsigned seed = 0;
  int difficulty = 0, floors = 0;
  if (!portRogueCodeRead(text, &seed, &difficulty, &floors)) {
    return "That isn't a run's code.";
  }
  int* s = portSettingsFind("rogue_seed");
  int* d = portSettingsFind("rogue_difficulty");
  int* f = portSettingsFind("rogue_floors");
  if (s == nullptr || d == nullptr || f == nullptr) {
    return "That isn't a run's code.";
  }
  *s = int(seed);
  *d = difficulty;
  *f = floors;
  portSettingsSave();
  std::printf("[rogue] code %s taken: seed %u, difficulty %d, floors choice %d\n", text, seed, difficulty, floors);
  std::fflush(stdout);
  return "Code taken: the run's seed, difficulty and floors are set.";
}

const char* pasteCode() {
  const char* said = "That isn't a run's code.";
  if (char* clip = SDL_GetClipboardText()) {
    said = takeCode(clip);
    SDL_free(clip);
  }
  return said;
}

void todayCode(char* out, int size) { portRogueDailyCode(portDateDay(), out, size); }

// --- the settings page ---

void section(int inGame) {
  static std::string sMessage;
  static char sTyped[16];
  char code[16];
  if (settingsCode(code, sizeof(code))) {
    ImGui::Text(portTr("This run's code: %s"), code);
    portui::sameLineOrButton(portTrLabel("Copy the code##rogue_net"));
    if (ImGui::Button(portTrLabel("Copy the code##rogue_net"))) {
      SDL_SetClipboardText(code);
    }
  }
  ImGui::SetNextItemWidth(120.0f);
  ImGui::InputText("##rogue_code", sTyped, sizeof(sTyped), ImGuiInputTextFlags_CharsUppercase);
  portui::sameLineOrButton(portTrLabel("Use this code##rogue_net"));
  if (ImGui::Button(portTrLabel("Use this code##rogue_net"))) {
    sMessage = portTr(takeCode(sTyped));
  }
  portui::sameLineOrButton(portTrLabel("Paste a code##rogue_net"));
  if (ImGui::Button(portTrLabel("Paste a code##rogue_net"))) {
    sMessage = portTr(pasteCode());
  }
  portui::dottedHeading(portTr("Today's run"));
  todayCode(code, sizeof(code));
  ImGui::TextWrapped(portTr("The same run for everyone today (code %s): Normal, 10 floors. Its board: Modes > "
                            "Leaderboards, Roguelike daily run."),
                     code);
  ImGui::BeginDisabled(!inGame || portRogueActive());
  if (ImGui::Button(portTrLabel("Start today's run##rogue_net"))) {
    const char* why = nullptr;
    sMessage = portRogueStartDaily(&why) ? "" : portTr(why);
  }
  ImGui::EndDisabled();
  portui::dottedHeading(portTr("Online"));
  ImGui::TextWrapped("%s", portTr("Playing together, Start a run is everyone's: the host's run, the others along. "
                                  "Versus: everyone plays their own run of the same seed, side by side. Race: the "
                                  "same, and the first to win ends everyone's run."));
  ImGui::BeginDisabled(!inGame || portStateSyncPartyRole() != 1 || portRogueActive());
  if (ImGui::Button(portTrLabel("Versus run##rogue_net"))) {
    const char* why = nullptr;
    sMessage = portRogueNetStart(ROGUE_NET_VERSUS, &why) ? "" : portTr(why);
  }
  portui::sameLineOrButton(portTrLabel("Race##rogue_net"));
  if (ImGui::Button(portTrLabel("Race##rogue_net"))) {
    const char* why = nullptr;
    sMessage = portRogueNetStart(ROGUE_NET_RACE, &why) ? "" : portTr(why);
  }
  ImGui::EndDisabled();
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Start menu's form ---

enum { kRowCode, kRowType, kRowPaste, kRowDaily, kRowVersus, kRowRace };

const char* sTypedSaid; // what the typed code came to (shown by the form's next act)

void typedDone(const char* text) { sTypedSaid = takeCode(text); }

int rows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 6) {
    return 0;
  }
  char code[16];
  if (settingsCode(code, sizeof(code))) {
    PortPauseRow r = portPauseRow("This run's code", "Share it: the same seed, difficulty and floors.", nullptr,
                                  kRowCode);
    std::snprintf(r.value, sizeof(r.value), "%s", code);
    out[n++] = r;
  }
  out[n++] = portPauseRow("Use this code", "Type a run's code: its seed, difficulty and floors are set.", nullptr,
                          kRowType, PORT_PAUSE_ROW_CONFIRM);
  out[n++] = portPauseRow("Paste a code", "A run's code from the clipboard.", nullptr, kRowPaste);
  PortPauseRow d = portPauseRow("Start today's run", "The same run for everyone today: Normal, 10 floors.", nullptr,
                                kRowDaily, PORT_PAUSE_ROW_CONFIRM);
  todayCode(d.value, sizeof(d.value));
  out[n++] = d;
  if (portStateSyncPartyRole() == 1) {
    out[n++] = portPauseRow("Versus run", "Everyone plays their own run of the same seed, side by side.", nullptr,
                            kRowVersus, PORT_PAUSE_ROW_CONFIRM);
    out[n++] = portPauseRow("Race", "The same, and the first to win ends everyone's run.", nullptr, kRowRace,
                            PORT_PAUSE_ROW_CONFIRM);
  }
  return n;
}

const char* act(int id, int dir) {
  const char* why = nullptr;
  if (dir != 0 || id < 0 || id == kRowCode) {
    const char* said = sTypedSaid;
    sTypedSaid = nullptr;
    return said;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  switch (id) {
  case kRowType:
    portPauseTextOpen("Use this code", "", 7, kCodeChars, typedDone);
    return nullptr;
  case kRowPaste:
    return pasteCode();
  case kRowDaily:
    return portRogueStartDaily(&why) ? "The run starts once the menu is closed." : why;
  case kRowVersus:
  case kRowRace:
    return portRogueNetStart(id == kRowRace ? ROGUE_NET_RACE : ROGUE_NET_VERSUS, &why)
               ? "The run starts once the menu is closed."
               : why;
  }
  return nullptr;
}

const PortPauseForm kForm = {kTab, kSection, rows, act};

// --- over the picture: the others' runs, or the host's floor ---

const char* stateWord(int s) {
  return s == ROGUE_WON ? "Won" : s == ROGUE_LOST ? "Lost" : s == ROGUE_LEFT ? "Left early" : "";
}

void hud(void*) {
  // boxes at the top right in the game's look, under the run's own (port/mode_hud.h stacks them)
  char line[160];
  int floor = 0, floors = 0;
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  if (portRogueNetHostFloor(&floor, &floors)) {
    std::snprintf(line, sizeof(line), portTr("Following the host's run: floor %d of %d"), floor, floors);
    portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
    portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
    return;
  }
  if (!portRogueNetApart()) {
    return;
  }
  bool boxed = false;
  for (int i = 0; i < 3; i++) {
    char name[64];
    int state = -1;
    unsigned long long ms = 0;
    if (!portRogueNetRival(i, name, sizeof(name), &floor, &floors, &state, &ms)) {
      break;
    }
    if (state >= 0) {
      std::snprintf(line, sizeof(line), "%s: %d/%d  %s", name, floor, floors, portTr(stateWord(state)));
    } else {
      std::snprintf(line, sizeof(line), "%s: %d/%d", name, floor, floors);
    }
    if (!boxed) {
      portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
      boxed = true;
    }
    portModeHudRow(line, state == ROGUE_WON ? PORT_MODE_HUD_GOOD : state == ROGUE_LOST ? PORT_MODE_HUD_BAD : PORT_MODE_HUD_INK,
                   nullptr, 0, PORT_MODE_HUD_SMALL);
  }
}

struct Register {
  Register() {
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, section,
                           "roguelike rogue seed code share daily today board online versus race co-op together");
    portPauseAddForm(&kForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
