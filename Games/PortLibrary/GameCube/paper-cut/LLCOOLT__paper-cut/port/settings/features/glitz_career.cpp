// The Glitz Pit career (port/include/port/glitz_career.h) on the Modes tab and in the Start menu's Settings tab: its
// start (or the kept career continued, or left), its difficulty, the career's record and its sponsors; over the
// picture, its rank and fans while it is played.
#include "port/glitz_career.h"
#include "../settings_ui.h"
#include "port/companion_menu.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/overlay_place.h"
#include "port/pause_forms.h"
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
constexpr const char* kSection = "Glitz Pit career";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";
constexpr const char* kLab = "glitz_career";

const char* const kDifficulty[] = {"Easy", "Normal", "Hard"};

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

// where the career stands, in the menu language (game: the game's font's encoding)
void standing(const PortGlitzCareerInfo& c, char* out, size_t size, bool game) {
  auto tr = [game](const char* en) { return game ? portTrGame(en) : portTr(en); };
  if (c.finished == GLITZ_CAREER_RETIRED) {
    std::snprintf(out, size, "%s", tr("Retired"));
  } else if (c.step >= GLITZ_CAREER_STEPS) {
    std::snprintf(out, size, "%s", tr("Hall of Fame: every title defence won"));
  } else if (c.step >= GLITZ_CAREER_RANKS) {
    std::snprintf(out, size, tr("Champion, %d of %d title defences won"), c.defences, GLITZ_CAREER_DEFENCES);
  } else if (c.rank > GLITZ_CAREER_RANKS) {
    std::snprintf(out, size, "%s", tr("Unranked rookie"));
  } else {
    std::snprintf(out, size, tr("Ranked number %d"), c.rank);
  }
}

// --- the settings page ---

void careerSection(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("A fighter's career in the Glitz Pit, about an hour: pick your matches from "
                                  "Grubba's offers, climb from 20th place to the belt, then defend it against "
                                  "remixed challengers. Between matches, one free turn: train, sign a sponsor deal "
                                  "or rest. The career has its own Mario; savings and prizes are sent home to your "
                                  "file when you leave."));
  PortGlitzCareerInfo c;
  const bool have = portGlitzCareerInfo(&c) != 0;
  if (have) {
    char line[160];
    standing(c, line, sizeof(line), false);
    ImGui::TextUnformatted(line);
    ImGui::Text(portTr("Fans: %d (best %d)   Wins: %d   Losses: %d   Level %d   %s"), c.fans, c.bestFans, c.wins,
                c.losses, c.level, clock(c.ms).c_str());
    ImGui::Text(portTr("Sponsors: %d of %d   Difficulty: %s"), c.perks, GLITZ_CAREER_PERKS,
                portTr(kDifficulty[std::clamp(c.difficulty, 0, 2)]));
    if (c.next[0] != '\0' && c.step < GLITZ_CAREER_STEPS && !c.finished) {
      ImGui::Text(portTr("Next opponent: %s"), c.next);
    }
    ImGui::Text(portTr("Best streak: %d   Savings to send home: %d coins   Sent home: %d coins"), c.bestStreak,
                c.savings, c.sentHome);
  }
  if (c.recordCareers > 0 || c.recordRank > 0) {
    ImGui::TextDisabled(portTr("Record: best place %d, %d title defences, %d fans, %d careers finished"),
                        c.recordRank > 0 ? c.recordRank : GLITZ_CAREER_RANKS + 1, c.recordDefences, c.recordFans,
                        c.recordCareers);
  }
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to start a career."));
  } else if (c.active) {
    if (ImGui::Button(portTrLabel("Leave the career##glitz_career"))) {
      portGlitzCareerLeave();
      sMessage.clear();
    }
  } else {
    if (have && !c.finished && ImGui::Button(portTrLabel("Continue the career##glitz_career"))) {
      const char* why = nullptr;
      sMessage = portGlitzCareerStart(0, &why) ? "" : portTr(why);
    }
    if (have && !c.finished) {
      ImGui::SameLine();
    }
    if (ImGui::Button(portTrLabel("New career##glitz_career"))) {
      if (have && !c.finished) {
        ImGui::OpenPopup("##glitz_career_new");
      } else {
        const char* why = nullptr;
        sMessage = portGlitzCareerStart(1, &why) ? "" : portTr(why);
      }
    }
    if (ImGui::BeginPopup("##glitz_career_new")) {
      ImGui::TextUnformatted(portTr("The career kept is given up for a new one."));
      if (ImGui::Button(portTrLabel("Start over##glitz_career_new"))) {
        const char* why = nullptr;
        sMessage = portGlitzCareerStart(1, &why) ? "" : portTr(why);
        ImGui::CloseCurrentPopup();
      }
      portui::sameLineOrButton(portTrLabel("Cancel##glitz_career_new"));
      if (ImGui::Button(portTrLabel("Cancel##glitz_career_new"))) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  portui::dottedHeading(portTr("Sponsors"));
  for (int i = 0; i < GLITZ_CAREER_PERKS; i++) {
    const bool signedOn = have && c.fans >= portGlitzCareerPerkFans(i);
    if (signedOn) {
      ImGui::BulletText(portTr("%d fans: %s"), portGlitzCareerPerkFans(i), portGlitzCareerPerkName(i));
    } else {
      ImGui::TextDisabled(portTr("%d fans: %s"), portGlitzCareerPerkFans(i), portGlitzCareerPerkName(i));
    }
  }
}

// --- the Start menu's form (port/include/port/pause_forms.h) ---

enum { kRowContinue, kRowNew, kRowLeave, kRowGrubba, kRowJolene };

int careerRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 4 || !portLabOn(kLab)) {
    return 0;
  }
  PortGlitzCareerInfo c;
  const bool have = portGlitzCareerInfo(&c) != 0;
  if (have) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
    standing(c, r.text, sizeof(r.text), true);
    std::snprintf(r.value, sizeof(r.value), portTrGame("%d fans"), c.fans);
    out[n++] = r;
  }
  if (c.active && c.inLocker && max >= 4) {
    out[n++] = portPauseRow("Talk to Grubba", "His match offers, as walking up to him and pressing A.", nullptr,
                            kRowGrubba, 0);
    out[n++] = portPauseRow("Talk to Jolene",
                            "Your free turn, the shop, a rest, the career record, leave or retire, as walking up to her "
                            "and pressing A.",
                            nullptr, kRowJolene, 0);
  }
  if (c.active) {
    out[n++] = portPauseRow("Leave the career",
                            "Mario goes back to the room he started from, as your file has him. The career is "
                            "kept: continue it later.",
                            nullptr, kRowLeave, PORT_PAUSE_ROW_CONFIRM);
    return n;
  }
  if (have && !c.finished) {
    out[n++] = portPauseRow("Continue the career", "Back to the locker room, where the career was left.", nullptr,
                            kRowContinue, PORT_PAUSE_ROW_CONFIRM);
  }
  out[n++] = portPauseRow("New career",
                          "About an hour from 20th place to the Hall of Fame, at the difficulty set on the Modes "
                          "page. A career kept is given up.",
                          nullptr, kRowNew, PORT_PAUSE_ROW_CONFIRM);
  return n;
}

const char* careerAct(int id, int dir) {
  const char* why = nullptr;
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  if (id == kRowGrubba || id == kRowJolene) {
    portGlitzCareerTalk(id == kRowGrubba ? 1 : 2);
    return "The talk starts once the menu is closed.";
  }
  if (id == kRowLeave) {
    portGlitzCareerLeave();
    return "The career is left once the menu is closed.";
  }
  return portGlitzCareerStart(id == kRowNew, &why) ? "The career goes on once the menu is closed." : why;
}

const PortPauseForm kCareerForm = {kTab, kSection, careerRows, careerAct};

// --- over the picture: rank and fans ---

void hud(void*) {
  PortGlitzCareerInfo c;
  if (!portGlitzCareerActive() || !portGlitzCareerInfo(&c)) {
    // the career left: what was sent home to the file, on the modes' result card (8 s of the field)
    static char sHome[600];
    const unsigned serial = portGlitzCareerHomeResult(sHome, sizeof(sHome));
    if (serial != 0 && !portOverlayStepAside()) {
      portModeHudResult("glitz-career-home", serial, portUiGameText(sHome));
    }
    return;
  }
  char line[160], more[160], turn[160];
  standing(c, line, sizeof(line), false);
  std::snprintf(more, sizeof(more), portTr("%d fans, %d sponsors"), c.fans, c.perks);
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  // at the top right in the game's look, steady under the status bar's rows (port/mode_hud.h)
  portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
  portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
  portModeHudRow(more, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  if (c.streak >= 2) {
    std::snprintf(turn, sizeof(turn), portTr("%d wins in a row"), c.streak);
    portModeHudRow(turn, PORT_MODE_HUD_GOOD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  if (c.freeTurn) {
    portModeHudRow(portTr("Free turn: talk to Jolene"), PORT_MODE_HUD_BLUE, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
}

struct Register {
  Register() {
    portSettingsDeclare("glitz_career_difficulty", 1, 0, 2);
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, careerSection,
                           "glitz pit career ranking champion grubba jolene fans sponsors locker room rank");
    portSettingsAddChoice(kTab, "Glitz Pit career difficulty",
                          "For a new career: Easy keeps your rank after a loss and rests are cheap; Hard makes "
                          "the fighters tougher and a loss costs a place.",
                          PORT_SETTING_CHANGES_PLAY, "glitz_career_difficulty", kDifficulty, 3,
                          "glitz pit career difficulty easy hard");
    portPauseAddForm(&kCareerForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace
