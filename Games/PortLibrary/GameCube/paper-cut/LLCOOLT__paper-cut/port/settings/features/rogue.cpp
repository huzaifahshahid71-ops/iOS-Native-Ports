// The roguelike mode (port/include/port/rogue.h, docs/ROGUELIKE.md) on the Modes tab and in the Start menu's Settings
// tab: its start (or the run kept to continue), its difficulty, floors and seed, the runs played (R11), and over the
// picture the run's floor and time, and a card with the result when a run ends.
#include "port/rogue.h"
#include "../settings_ui.h"
#include "port/rogue_meta.h"
#include "port/companion_menu.h"
#include "port/date_seed.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/results.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Roguelike";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";
constexpr const char* kDifficulties[ROGUE_DIFFICULTIES] = {"Easy", "Normal", "Hard", "Your own rules"};
constexpr const char* kFloors[ROGUE_FLOOR_CHOICES] = {"5 floors", "10 floors", "20 floors", "30 floors"};

std::string clock(unsigned long long ms) {
  char text[32];
  const unsigned long long s = ms / 1000;
  if (s >= 3600) {
    std::snprintf(text, sizeof(text), "%llu:%02llu:%02llu", s / 3600, s / 60 % 60, s % 60);
  } else {
    std::snprintf(text, sizeof(text), "%llu:%02llu", s / 60, s % 60);
  }
  return text;
}

const char* resultWord(int r) {
  return r == ROGUE_WON ? "Won" : r == ROGUE_LOST ? "Lost" : "Left early";
}

const char* kindWord(int k) {
  if (k == ROGUE_AREA) {
    return "On location"; // (R3: a chapter area)
  }
  // (the tour's words: the stops' names on its map, rogue_route_aurora.c)
  return k == ROGUE_BOSS       ? "A Crystal Star boss"
         : k == ROGUE_REST     ? "A Toad inn"
         : k == ROGUE_SHOP     ? "A shop" // (R5: rogue_meta.h)
         : k == ROGUE_EVENT    ? "Something odd"
         : k == ROGUE_ELITE    ? "A tough fight"
         : k == ROGUE_TREASURE ? "A treasure chest"
                               : "A fight";
}

const char* difficultyWord(int d) {
  return kDifficulties[d >= 0 && d < ROGUE_DIFFICULTIES ? d : ROGUE_NORMAL];
}

// --- the settings page ---

// the run going on or kept, over the ended ones the history lists (as the Pit of 1000's: a run left or going on
// read "No runs yet.", r62_adfix_d3); false: none. game: the font's form
bool runNowLine(char* out, size_t size, bool game) {
  if (portRogueActive()) {
    std::snprintf(out, size, game ? portTrGame("This run: floor %d (%s)") : portTr("This run: floor %d (%s)"),
                  portRogueFloor(), clock(portRogueElapsed()).c_str());
    return true;
  }
  if (portRogueCanContinue()) {
    std::snprintf(out, size, "%s", game ? portTrGame("A run is kept to continue.") : portTr("A run is kept to continue."));
    return true;
  }
  return false;
}

void historyTable() {
  PortRogueTotals t;
  portRogueHistoryTotals(&t);
  char now[128];
  const bool hasNow = runNowLine(now, sizeof(now), false);
  if (hasNow) {
    ImGui::TextUnformatted(now);
  }
  if (t.runs == 0) {
    if (!hasNow) {
      ImGui::TextDisabled("%s", portTr("No runs yet."));
    }
    return;
  }
  ImGui::Text(portTr("Runs: %d, won: %d, best floor: %d"), t.runs, t.wins, t.bestFloor);
  if (t.fastestWin > 0) {
    ImGui::Text(portTr("Fastest win: %s"), clock(t.fastestWin).c_str());
  }
  if (t.commonCauseRuns > 0) {
    ImGui::Text(portTr("Most runs ended by: %s (%d)"), t.commonCause, t.commonCauseRuns);
  }
  if (ImGui::BeginTable("##rogue_runs", 6,
                        ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_BordersInnerH)) {
    ImGui::TableSetupColumn(portTr("Date"));
    ImGui::TableSetupColumn(portTr("Difficulty"));
    ImGui::TableSetupColumn(portTr("Floor"));
    ImGui::TableSetupColumn(portTr("Result"));
    ImGui::TableSetupColumn(portTr("Time"));
    ImGui::TableSetupColumn(portTr("Ended by"));
    ImGui::TableHeadersRow();
    const int n = std::min(portRogueHistoryCount(), 20);
    for (int i = 0; i < n; i++) {
      PortRogueRun r;
      if (!portRogueHistoryGet(i, &r)) {
        break;
      }
      char date[16];
      portDateText(r.day, date, sizeof(date));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(date);
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(portTr(difficultyWord(r.difficulty)));
      ImGui::TableNextColumn();
      ImGui::Text("%d / %d", r.reached, r.floors);
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(portTr(resultWord(r.result)));
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(clock(r.ms).c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.cause);
    }
    ImGui::EndTable();
  }
  if (ImGui::Button(portTrLabel("Clear the history##rogue"))) {
    portRogueHistoryClear();
  }
}

void rogueSection(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("A run of floors from the game's own rooms, enemies and bosses, made from a seed. "
                                  "Mario starts alone at level 1; after each fight, pick one of three rewards: a "
                                  "badge, an item, a partner or an upgrade. A Game Over ends the run. Your file is "
                                  "never touched: Mario is as he was when the run ends."));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to start a run."));
  } else if (portRogueActive()) {
    ImGui::Text(portTr("Floor %d of %d, %s"), portRogueFloor(), portRogueFloors(), clock(portRogueElapsed()).c_str());
    ImGui::SameLine();
    ImGui::TextDisabled(portTr("(seed %u)"), portRogueSeed());
    if (ImGui::Button(portTrLabel("Leave the run##rogue"))) {
      portRogueStop();
      sMessage.clear();
    }
  } else {
    if (ImGui::Button(portTrLabel("Start a run##rogue"))) {
      const char* why = nullptr;
      sMessage = portRogueStart(&why) ? "" : portTr(why);
    }
    if (portRogueCanContinue()) {
      portui::sameLineOrButton(portTrLabel("Continue the run##rogue"));
      if (ImGui::Button(portTrLabel("Continue the run##rogue"))) {
        const char* why = nullptr;
        sMessage = portRogueContinue(&why) ? "" : portTr(why);
      }
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  portui::dottedHeading(portTr("Your runs"));
  historyTable();
}

// --- the Start menu's form (port/include/port/pause_forms.h) ---

enum { kRowStart, kRowContinue, kRowLeave };
constexpr int kRunRows = 6; // (the newest runs on the form; the full page lists them all)

// Your runs as the form's own rows (a page of lines before: near empty, one small line): its row with the runs won,
// then a row a run under it, the day and how far it got; the run kept is the Continue row above
int runsRows(PortPauseRow* out, int max) {
  int n = 0;
  PortRogueTotals t;
  portRogueHistoryTotals(&t);
  if (n < max) {
    PortPauseRow b = portPauseRow("Your runs",
                                  "The runs played, the newest first: each one's day, the floor reached of its floors "
                                  "and how it ended. Here: the runs won of all those played.",
                                  t.runs == 0 ? "None yet" : nullptr, -1);
    if (t.runs > 0) {
      std::snprintf(b.value, sizeof(b.value), portTrGame("%d of %d won"), t.wins, t.runs);
    }
    out[n++] = b;
  }
  for (int i = 0; i < portRogueHistoryCount() && i < kRunRows && n < max; i++) {
    PortRogueRun r;
    if (!portRogueHistoryGet(i, &r)) {
      break;
    }
    PortPauseRow row = portPauseRow(nullptr,
                                    "A run played: its day, the floor reached of its floors and how it ended. Its "
                                    "time and what ended it are on the full page.",
                                    nullptr, -1);
    portDateText(r.day, row.text, sizeof(row.text));
    char word[48];
    std::snprintf(word, sizeof(word), "%s", portTrGame(resultWord(r.result)));
    std::snprintf(row.value, sizeof(row.value), "%d/%d, %s", r.reached, r.floors, word);
    out[n++] = row;
  }
  return n;
}

int rogueRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 4) {
    return 0;
  }
  if (portRogueActive()) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
    std::snprintf(r.text, sizeof(r.text), "%d / %d  %s", portRogueFloor(), portRogueFloors(),
                  clock(portRogueElapsed()).c_str());
    out[n++] = r;
    out[n++] = portPauseRow("Leave the run", "Mario goes back to the room he started from, as he was.", nullptr,
                            kRowLeave, PORT_PAUSE_ROW_CONFIRM);
  } else {
    out[n++] = portPauseRow("Start a run", "Floors of the game's rooms, enemies and bosses, from level 1 with Mario "
                            "alone; pick one of three rewards after each fight. Your file is never touched.",
                            nullptr, kRowStart, PORT_PAUSE_ROW_CONFIRM);
    if (portRogueCanContinue()) {
      out[n++] = portPauseRow("Continue the run", "The run left when the game was closed, from its next floor.",
                              nullptr, kRowContinue, PORT_PAUSE_ROW_CONFIRM);
    }
  }
  n += runsRows(out + n, max - n);
  return n;
}

const char* rogueAct(int id, int dir) {
  const char* why = nullptr;
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  if (id == kRowLeave) {
    portRogueStop();
    return "The run ends once the menu is closed.";
  }
  if (id == kRowContinue) {
    return portRogueContinue(&why) ? "The run goes on once the menu is closed." : why;
  }
  return portRogueStart(&why) ? "The run starts once the menu is closed." : why;
}

const PortPauseForm kRogueForm = {kTab, kSection, rogueRows, rogueAct};

// --- over the picture: the floor and time, and the result card ---

void hud(void*) {
  if (portRogueActive()) {
    char line[128];
    std::snprintf(line, sizeof(line), portTr("Roguelike: floor %d/%d   %s"), portRogueFloor(), portRogueFloors(),
                  clock(portRogueElapsed()).c_str());
    const char* kind = portTr(kindWord(portRogueFloorKind()));
    if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
      return;
    }
    // at the top right in the game's look, steady under the status bar's rows (port/mode_hud.h)
    portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
    portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
    if (portRogueEncore() > 0) {
      char encore[64];
      std::snprintf(encore, sizeof(encore), portTr("Encore %d"), portRogueEncore());
      portModeHudRow(kind, PORT_MODE_HUD_GOLD, encore, PORT_MODE_HUD_GOLD, PORT_MODE_HUD_SMALL);
    } else {
      portModeHudRow(kind, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
    }
  }
  static int sSeen = -1;
  static double sShownAt;
  int result = 0, floor = 0;
  unsigned long long ms = 0;
  const int count = portRogueResult(&result, &floor, &ms);
  if (sSeen < 0) {
    sSeen = count; // (none shown for a run ended before the page first drew)
  }
  if (count != sSeen) {
    sSeen = count;
    sShownAt = ImGui::GetTime();
  }
  if (sShownAt > 0.0 && portResultsUp() != 0) {
    // (the results screen first: the notice after it closes, as the Pit of 1000's; at once it stood behind the
    // panel's title tab, r62_adfix_d3)
    sShownAt = ImGui::GetTime();
    return;
  }
  if (sShownAt <= 0.0 || ImGui::GetTime() - sShownAt > 8.0 || portRogueEndShown()) {
    return; // (the curtain call says it: rogue_end_aurora.c)
  }
  // the result: a notice at the top in the game's window (port/ui_kit.h), opening with its sound
  std::string text;
  if (result == ROGUE_WON) {
    text = portUiGameFormat("Run won: %d floors in %s", floor, clock(ms).c_str());
  } else if (result == ROGUE_LOST) {
    text = portUiGameFormat("Run lost on floor %d after %s", floor, clock(ms).c_str());
    if (portRogueResultCause()[0] != '\0') {
      text += std::string("\n") + portUiGameFormat("Ended by %s", portRogueResultCause());
    }
  } else {
    text = portUiGameFormat("Run left on floor %d after %s", floor, clock(ms).c_str());
  }
  portUiPostNotice("rogue-result", PORT_UI_AT_TOP, PORT_UI_SOUND, text.c_str());
}

struct Register {
  Register() {
    portSettingsDeclare("rogue_difficulty", ROGUE_NORMAL, 0, ROGUE_DIFFICULTIES - 1);
    portSettingsDeclare("rogue_floors", 1, 0, ROGUE_FLOOR_CHOICES - 1);
    portSettingsDeclare("rogue_seed", 0, 0, 99999);
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, rogueSection,
                           "roguelike rogue run floors seed draft pick badges items partners pit bosses history");
    portSettingsAddChoice(kTab, "Roguelike difficulty",
                          "How hard a run is. Easy: a stronger start, weaker enemies. Normal: the "
                          "game's own numbers. Hard: stronger enemies, fewer rests. Your own "
                          "rules: your difficulty and challenges.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_difficulty", kDifficulties, ROGUE_DIFFICULTIES,
                          "roguelike difficulty easy normal hard");
    portSettingsAddChoice(kTab, "Roguelike floors", "How long a run is: a boss every tenth floor and on the last.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_floors", kFloors, ROGUE_FLOOR_CHOICES,
                          "roguelike floors length");
    portSettingsAddSlider(kTab, "Roguelike seed",
                          "0: a new run each time. Any other number: that same run every time, to "
                          "share.",
                          PORT_SETTING_CHANGES_PLAY, "rogue_seed", 0, 99999, "%d", "roguelike seed share");
    portPauseAddForm(&kRogueForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
