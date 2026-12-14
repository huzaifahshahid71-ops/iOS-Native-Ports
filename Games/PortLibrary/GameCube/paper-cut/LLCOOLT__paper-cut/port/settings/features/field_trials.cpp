// Field trials coach (port/include/port/field_trials.h): the setting (Extras > Side jobs, off by default, tagged
// Experimental: settings_layout.cpp places it), the Start menu's rows (Modes > Field trials: the game's windows, so
// the pad, the keys, the mouse and touch all work as the menu does), the modes' box over the game
// (port/mode_hud.h: the trial, its clock, the targets left), and the full settings page's section. The coach under
// Rogueport is the first way in (port/src/aurora/field_trials_aurora.c); these rows are the second.
#include "port/companion_menu.h"
#include "port/field_trials.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"

#include <imgui.h>

#include <cstdio>
#include <string>

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "Field trials";
constexpr const char* kLab = "field_trials";

int sPick; // the trial on the Trial row

// game frames as m:ss.cc
std::string clock(unsigned frames) {
  const unsigned long long cs = (unsigned long long)frames * 100 / 60;
  char text[32];
  std::snprintf(text, sizeof(text), "%llu:%02llu.%02llu", cs / 6000, cs / 100 % 60, cs % 100);
  return text;
}

bool on() {
  const int* v = portSettingsFind("field_trials");
  return portLabOn(kLab) != 0 && v != nullptr && *v != 0;
}

// --- the Start menu's rows ---

enum { kRowTrial, kRowBest, kRowStart, kRowAgain, kRowLeave, kRowNow };

int rows(PortPauseRow* out, int max) {
  int n = 0;
  if (!on() || max < 4) {
    return 0;
  }
  const int count = portFieldTrialCount();
  const int active = portFieldTrialActive();
  if (active >= 0) {
    PortPauseRow now = portPauseRow("Trial", nullptr, nullptr, kRowNow, PORT_PAUSE_ROW_DIM);
    std::snprintf(now.value, sizeof(now.value), "%.63s", portTrGame(portFieldTrialName(active)));
    out[n++] = now;
    out[n++] = portPauseRow("Try again", "Back to the trial's start at once, every target fresh.", nullptr, kRowAgain);
    out[n++] = portPauseRow("Leave the trial",
                            "The game goes back to just as it was before the trial, then pays the medals you earned.",
                            nullptr, kRowLeave, PORT_PAUSE_ROW_CONFIRM);
    return n;
  }
  sPick = count > 0 ? (sPick % count + count) % count : 0;
  const char* closed = portFieldTrialClosed(sPick);
  PortPauseRow trial = portPauseRow("Trial", "Left and right choose the trial: one partner's field skill, in the "
                                             "game's own rooms.",
                                    nullptr, kRowTrial);
  std::snprintf(trial.value, sizeof(trial.value), "%.63s", portTrGame(portFieldTrialName(sPick)));
  out[n++] = trial;
  PortPauseRow best = portPauseRow("Best", "Each medal pays once on each save file: bronze and silver coins, gold a "
                                           "badge.",
                                   nullptr, kRowBest, PORT_PAUSE_ROW_DIM);
  if (const unsigned b = portFieldTrialBest(sPick); b != 0) {
    std::snprintf(best.value, sizeof(best.value), "%s  %.40s", clock(b).c_str(),
                  portTrGame(portFieldTrialMedalName(portFieldTrialMedalFor(sPick, b))));
  } else {
    std::snprintf(best.value, sizeof(best.value), "%s %s", portTrGame("Gold medal"),
                  clock(portFieldTrialMedalFrames(sPick, PORT_TRIAL_MEDAL_GOLD)).c_str());
  }
  out[n++] = best;
  out[n++] = portPauseRow("Start the trial", closed == nullptr ? portFieldTrialBrief(sPick) : closed, nullptr,
                          kRowStart, closed == nullptr ? 0 : PORT_PAUSE_ROW_DIM);
  return n;
}

const char* act(int id, int dir) {
  const char* why = nullptr;
  if (gPortCompanionMenu && id != kRowTrial) {
    return "Not on the second screen: use the game's Start menu.";
  }
  switch (id) {
  case kRowTrial:
    sPick += dir < 0 ? -1 : 1; // (A steps on as right does)
    return nullptr;
  case kRowStart:
    if (dir != 0) {
      return nullptr;
    }
    if (!portFieldTrialStart(sPick, &why)) {
      return why;
    }
    return "The trial is set up: close the menu and go!";
  case kRowAgain:
    if (dir != 0) {
      return nullptr;
    }
    return portFieldTrialRestart(&why) ? "Back to the start: close the menu and go!" : why;
  case kRowLeave:
    if (dir != 0) {
      return nullptr;
    }
    return portFieldTrialLeave(&why) ? "The trial is over: the game is back as it was." : why;
  default:
    return nullptr;
  }
}

// (save states are this device's own: online and in replays one dimmed row)
const PortPauseForm kForm = {kTab, kSection, rows, act, PORT_PAUSE_FORM_OWN};

// --- over the game: the modes' box ---

// (every line at the box's normal size, the game's menu text: the small one read poorly on the see-through box)
void hud(void*) {
  const int trial = portFieldTrialActive();
  // (a finish shows on the shared results screen: field_trials_aurora.c showResult)
  if (trial < 0 || portOverlayStepAside()) {
    return;
  }
  const int state = portFieldTrialState();
  portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
  portModeHudRow(portTr(portFieldTrialName(trial)), PORT_MODE_HUD_TITLE,
                 state == PORT_TRIAL_RUNNING || state == PORT_TRIAL_FINISHED ? clock(portFieldTrialFrames()).c_str()
                                                                             : nullptr,
                 PORT_MODE_HUD_BLUE, PORT_MODE_HUD_NORMAL);
  if (state == PORT_TRIAL_STARTING || state == PORT_TRIAL_RESTARTING || state == PORT_TRIAL_LEAVING) {
    portModeHudRow(portTr("One moment..."), PORT_MODE_HUD_DIM, nullptr, 0, PORT_MODE_HUD_NORMAL);
    return;
  }
  int done = 0, count = 0, here = 0;
  portFieldTrialTargets(&done, &count, &here);
  char line[128];
  std::snprintf(line, sizeof(line), portTr("Targets: %d of %d"), done, count);
  portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
  if (state == PORT_TRIAL_READY) {
    // (the brief is the coach's: he has just said it, and a fourth line at the small size was hard to read)
    portModeHudRow(portTr("Go when you're ready: the clock starts on your first step."), PORT_MODE_HUD_GOLD, nullptr,
                   0, PORT_MODE_HUD_NORMAL);
    return;
  }
  if (state == PORT_TRIAL_RUNNING && done < count) {
    if (here > 0) {
      std::snprintf(line, sizeof(line), portTr("%d left in this room"), here);
      portModeHudRow(line, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_NORMAL);
    } else {
      portModeHudRow(portTr("The rest are in another room."), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_NORMAL);
    }
    // the next medal's time still in reach
    for (int m = PORT_TRIAL_MEDAL_GOLD; m >= PORT_TRIAL_MEDAL_BRONZE; m--) {
      const unsigned at = portFieldTrialMedalFrames(trial, m);
      if (portFieldTrialFrames() <= at) {
        portModeHudRow(portTr(portFieldTrialMedalName(m)), PORT_MODE_HUD_DIM, clock(at).c_str(), PORT_MODE_HUD_DIM,
                       PORT_MODE_HUD_NORMAL);
        break;
      }
    }
  }
  if (state == PORT_TRIAL_FINISHED) {
    portModeHudRow(portTr("Try again or leave: Start menu, Modes, Field trials."), PORT_MODE_HUD_GOLD, nullptr, 0,
                   PORT_MODE_HUD_NORMAL);
  }
}

// --- the full settings page (a tool) ---

void section(int inGame) {
  (void)inGame;
  ImGui::TextWrapped("%s", portTr("Timed trials of each partner's field skill in the game's own rooms. Start one with "
                                  "the Toad coach in the first room under Rogueport, or from the Start menu: Modes, "
                                  "Field trials."));
  for (int i = 0; i < portFieldTrialCount(); i++) {
    const unsigned b = portFieldTrialBest(i);
    if (b != 0) {
      ImGui::BulletText("%s: %s (%s)", portTr(portFieldTrialName(i)), clock(b).c_str(),
                        portTr(portFieldTrialMedalName(portFieldTrialMedalFor(i, b))));
    } else {
      ImGui::BulletText("%s: %s", portTr(portFieldTrialName(i)), portTr("not run yet"));
    }
  }
}

struct Register {
  Register() {
    portSettingsDeclare("field_trials", 0, 0, 1);
    portSettingsAddToggle("Extras", "Field trials coach",
                          "A Toad coach in the first room under Rogueport times each partner's field skill in the "
                          "game's own rooms. Medals pay coins and badges. The trials themselves: Modes > Runs > Field "
                          "trials.",
                          PORT_SETTING_CHANGES_PLAY, "field_trials",
                          "partner field trials coach koops flurrie bobbery vivian mowz medal gold badge skill");
    portSettingsAddSection(kTab, kSection, nullptr, 0, section,
                           "field trial trials partner skill coach medal gold silver bronze badge");
    portPauseAddForm(&kForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
