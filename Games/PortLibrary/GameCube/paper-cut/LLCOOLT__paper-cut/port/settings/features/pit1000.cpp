// The Pit of 1000 (port/include/port/pit1000.h, docs/PIT_OF_1000.md) on the Modes tab and in the Start menu's
// Settings tab: its start (or the run kept to continue), its seed, the rules each hundred floors bring, the runs played,
// and over the picture the run's floor, time and rules, and a card with the result when a run ends.
#include "../settings_ui.h"
#include "port/pit1000.h"
#include "port/companion_menu.h"
#include "port/date_seed.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/results.h"
#include "port/settings.h"
#include "port/story_test.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include <imgui.h>
#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Pit of 1000";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";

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
  return r == PIT1000_WON ? "Reached the bottom" : r == PIT1000_LOST ? "Lost" : "Given up";
}

const char* kindWord(int k) {
  return k == PIT1000_BOSS ? "Boss floor" : k == PIT1000_REST ? "Rest floor" : "Battle floor";
}

// --- the settings page ---

void rulesList() {
  for (int i = 0; i < PIT1000_RULES; i++) {
    ImGui::BulletText(portTr("Floor %d: %s"), (i + 1) * 100, portTr(portPit1000RuleName(i)));
    ImGui::SameLine();
    ImGui::TextDisabled("%s", portTr(portPit1000RuleAbout(i)));
  }
}

// the run going on or kept, over the ended ones (the history has only those: after a run left on floor 11, "New
// best!" on the results, the list said "No runs yet.", r62_adfix_d3 08_runs); false: none. game: the font's form
bool runNowLine(char* out, size_t size, bool game) {
  if (portPit1000Active()) {
    std::snprintf(out, size, game ? portTrGame("This run: floor %d (%s)") : portTr("This run: floor %d (%s)"),
                  portPit1000Floor(), clock(portPit1000Elapsed()).c_str());
    return true;
  }
  if (portPit1000CanContinue()) {
    std::snprintf(out, size, game ? portTrGame("Kept: continue from floor %d") : portTr("Kept: continue from floor %d"),
                  portPit1000KeptFloor());
    return true;
  }
  return false;
}

void historyTable() {
  PortPit1000Totals t;
  portPit1000HistoryTotals(&t);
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
  ImGui::Text(portTr("Runs: %d, best floor: %d (%s)"), t.runs, t.bestFloor, clock(t.bestMs).c_str());
  if (ImGui::BeginTable("##pit1000_runs", 5,
                        ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_BordersInnerH)) {
    ImGui::TableSetupColumn(portTr("Date"));
    ImGui::TableSetupColumn(portTr("Floor"));
    ImGui::TableSetupColumn(portTr("Result"));
    ImGui::TableSetupColumn(portTr("Time"));
    ImGui::TableSetupColumn(portTr("Ended by"));
    ImGui::TableHeadersRow();
    const int n = std::min(portPit1000HistoryCount(), 20);
    for (int i = 0; i < n; i++) {
      PortPit1000Run r;
      if (!portPit1000HistoryGet(i, &r)) {
        break;
      }
      char date[16];
      portDateText(r.day, date, sizeof(date));
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(date);
      ImGui::TableNextColumn();
      ImGui::Text("%d", r.reached);
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(portTr(resultWord(r.result)));
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(clock(r.ms).c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(r.cause);
    }
    ImGui::EndTable();
  }
  if (ImGui::Button(portTrLabel("Clear the history##pit1000"))) {
    portPit1000HistoryClear();
  }
}

void pitSection(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("An endless Pit down to floor 1000. The first 99 floors are the Pit of 100 Trials' own; "
                                  "past them every floor is a fight from anywhere in the game, stronger the deeper "
                                  "you go. A rest every 10 floors, a boss every 50, a new rule every 100. The run is "
                                  "kept every 10 floors: leave and continue it later. Mario goes as your file has him, "
                                  "and your file is never touched."));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to start a run."));
  } else if (portPit1000Active()) {
    ImGui::Text(portTr("Floor %d of %d, %s"), portPit1000Floor(), PIT1000_FLOORS, clock(portPit1000Elapsed()).c_str());
    ImGui::SameLine();
    ImGui::TextDisabled(portTr("(seed %u)"), portPit1000Seed());
    if (ImGui::Button(portTrLabel("Leave the Pit of 1000##pit1000"))) {
      portPit1000Stop();
      sMessage.clear();
    }
  } else {
    if (ImGui::Button(portTrLabel("Start a run##pit1000"))) {
      const char* why = nullptr;
      sMessage = portPit1000Start(&why) ? "" : portTr(why);
    }
    if (portPit1000CanContinue()) {
      ImGui::SameLine();
      char label[96];
      std::snprintf(label, sizeof(label), portTr("Continue from floor %d"), portPit1000KeptFloor());
      if (ImGui::Button((std::string(label) + "##pit1000_continue").c_str())) {
        const char* why = nullptr;
        sMessage = portPit1000Continue(&why) ? "" : portTr(why);
      }
      ImGui::TextDisabled("%s", portTr("Starting a new run gives up the one kept."));
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  portui::dottedHeading(portTr("The rules"));
  rulesList();
  portui::dottedHeading(portTr("Your runs"));
  historyTable();
}

// --- the Start menu's form (port/include/port/pause_forms.h) ---

enum { kRowStart, kRowContinue, kRowLeave, kRowRules };
constexpr int kRunRows = 6; // (the newest runs on the form; the full page lists them all)

// Your runs as the form's own rows (a page of lines before: near empty, one small line): its row with the best floor,
// then a row a run under it, the day and how deep it got; the run kept is the Continue row above
int runsRows(PortPauseRow* out, int max) {
  int n = 0;
  PortPit1000Totals t;
  portPit1000HistoryTotals(&t);
  if (n < max) {
    PortPauseRow b = portPauseRow("Your runs",
                                  "The runs played, the newest first: each one's day, the deepest floor and how it "
                                  "ended. Here: the deepest floor a run reached, and that run's time.",
                                  t.runs == 0 ? "None yet" : nullptr, -1);
    if (t.runs > 0) {
      std::snprintf(b.value, sizeof(b.value), portTrGame("Best %d (%s)"), t.bestFloor, clock(t.bestMs).c_str());
    }
    out[n++] = b;
  }
  for (int i = 0; i < portPit1000HistoryCount() && i < kRunRows && n < max; i++) {
    PortPit1000Run r;
    if (!portPit1000HistoryGet(i, &r)) {
      break;
    }
    PortPauseRow row = portPauseRow(nullptr,
                                    "A run played: its day, the deepest floor and how it ended. Its time and what "
                                    "ended it are on the full page.",
                                    nullptr, -1);
    portDateText(r.day, row.text, sizeof(row.text));
    char word[48];
    std::snprintf(word, sizeof(word), "%s", portTrGame(resultWord(r.result)));
    std::snprintf(row.value, sizeof(row.value), portTrGame("Floor %d, %s"), r.reached, word);
    out[n++] = row;
  }
  return n;
}

int rulesLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  for (int i = 0; i < PIT1000_RULES && n < max; i++) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, portTrGame("Floor %d: %s"), (i + 1) * 100,
                  portTrGame(portPit1000RuleName(i)));
  }
  return n;
}

const PortPauseInfo kRulesInfo = {"The rules", rulesLines, nullptr, nullptr, nullptr, nullptr, 0};

int pitRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 5) {
    return 0;
  }
  if (portPit1000Active()) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
    std::snprintf(r.text, sizeof(r.text), "%d / %d  %s", portPit1000Floor(), PIT1000_FLOORS,
                  clock(portPit1000Elapsed()).c_str());
    out[n++] = r;
    out[n++] = portPauseRow("Leave the Pit of 1000",
                            "Mario goes back to the room he started from, as he was. The run is kept from its last "
                            "rest or boss: continue it later.",
                            nullptr, kRowLeave, PORT_PAUSE_ROW_CONFIRM);
  } else {
    out[n++] = portPauseRow("Start a run", "Down the Pit to floor 1000: a rest every 10 floors, a boss every 50, a "
                            "new rule every 100. Mario goes as your file has him; your file is never touched.",
                            nullptr, kRowStart, PORT_PAUSE_ROW_CONFIRM);
    if (portPit1000CanContinue()) {
      PortPauseRow c = portPauseRow("Continue the run", "The run kept, from its last rest or boss.", nullptr,
                                    kRowContinue, PORT_PAUSE_ROW_CONFIRM);
      std::snprintf(c.value, sizeof(c.value), portTrGame("Floor %d"), portPit1000KeptFloor());
      out[n++] = c;
    }
  }
  out[n++] = portPauseRow("The rules", "What each hundredth floor adds, in the order they join.", nullptr, kRowRules);
  n += runsRows(out + n, max - n);
  return n;
}

const char* pitAct(int id, int dir) {
  const char* why = nullptr;
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  if (id == kRowRules) {
    portPauseInfoOpen(&kRulesInfo);
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  if (id == kRowLeave) {
    portPit1000Stop();
    return "The run is left once the menu is closed.";
  }
  if (id == kRowContinue) {
    return portPit1000Continue(&why) ? "The run goes on once the menu is closed." : why;
  }
  return portPit1000Start(&why) ? "The run starts once the menu is closed." : why;
}

const PortPauseForm kPitForm = {kTab, kSection, pitRows, pitAct};

// --- over the picture: the floor, time and rules, and the result card ---

void hud(void*) {
  if (portPit1000Active()) {
    char line[128], more[128];
    int hp = 0, attack = 0;
    std::snprintf(line, sizeof(line), portTr("Pit of 1000: floor %d   %s"), portPit1000Floor(),
                  clock(portPit1000Elapsed()).c_str());
    portPit1000Scale(&hp, &attack);
    const int rules = portPit1000RulesAt(portPit1000Floor());
    if (hp > 0) {
      std::snprintf(more, sizeof(more), portTr("%s, %d rules, enemies x%.1f"), portTr(kindWord(portPit1000FloorKind())),
                    rules, hp / 100.0);
    } else {
      std::snprintf(more, sizeof(more), "%s", portTr(kindWord(portPit1000FloorKind())));
    }
    if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
      return;
    }
    // at the top right in the game's look, steady under the status bar's rows (port/mode_hud.h)
    portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
    portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
    portModeHudRow(more, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  static int sSeen = -1;
  static double sShownAt;
  int result = 0, floor = 0;
  unsigned long long ms = 0;
  const int count = portPit1000Result(&result, &floor, &ms);
  if (sSeen < 0) {
    sSeen = count; // (none shown for a run ended before the page first drew)
  }
  if (count != sSeen) {
    sSeen = count;
    sShownAt = ImGui::GetTime();
  }
  // a kept run continued: where it was left, said again over its first battle (the 8 seconds from Mario's first
  // command menu, or 10 s after the start when none comes), so the player sees the floor and time it goes on from
  static bool sWasActive = false;
  static int sContinued = 0; // 1: a continue's notice waits for its battle
  static double sContinuedAt;
  const bool active = portPit1000Active() != 0;
  if (active && !sWasActive) {
    sContinued = (result == PIT1000_LEFT && count > 0 && portPit1000Floor() > 1) ? 1 : 0;
    sContinuedAt = ImGui::GetTime();
    if (sContinued) {
      sShownAt = 0.0; // (the left run's own notice, if still up, gives way to the continue's)
    }
  }
  sWasActive = active;
  if (!active) {
    sContinued = 0;
  } else if (sContinued && (portBattleCommandMenuUp() >= 0 || ImGui::GetTime() - sContinuedAt > 10.0)) {
    sContinued = 0;
    sShownAt = ImGui::GetTime();
  }
  if (sShownAt > 0.0 && portResultsUp() != 0) {
    // (the results screen says it first: the notice waits for it to close, its 8 seconds from then; drawn at once
    // it stood behind the panel's title tab, its lines cut, r62_adfix_d3 05_result)
    sShownAt = ImGui::GetTime();
    return;
  }
  if (sShownAt <= 0.0 || ImGui::GetTime() - sShownAt > 8.0) {
    return;
  }
  // the result: a notice at the top in the game's window (port/ui_kit.h), opening with its sound
  std::string text;
  if (result == PIT1000_WON) {
    text = portUiGameFormat("The bottom of the Pit of 1000, in %s", clock(ms).c_str());
  } else if (result == PIT1000_LOST) {
    text = portUiGameFormat("Pit of 1000: lost on floor %d after %s", floor, clock(ms).c_str());
    if (portPit1000ResultCause()[0] != '\0') {
      text += std::string("\n") + portUiGameFormat("Ended by %s", portPit1000ResultCause());
    }
  } else {
    text = portUiGameFormat("Pit of 1000: left on floor %d after %s", floor, clock(ms).c_str());
    if (portPit1000CanContinue()) {
      text += std::string("\n") + portUiGameFormat("Kept: continue from floor %d", portPit1000KeptFloor());
    }
  }
  portUiPostNotice("pit1000-result", PORT_UI_AT_TOP, PORT_UI_SOUND, text.c_str());
}

struct Register {
  Register() {
    portSettingsDeclare("pit1000_seed", 0, 0, 99999);
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, pitSection,
                           "pit of 1000 endless pit floors deep rules rest boss continue history leaderboard");
    portSettingsAddSlider(kTab, "Pit of 1000 seed",
                          "0: new floors, enemies and rewards each run. Any other number: the "
                          "same every time, to share.",
                          PORT_SETTING_CHANGES_PLAY, "pit1000_seed", 0, 99999, "%d", "pit of 1000 seed share");
    portPauseAddForm(&kPitForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
