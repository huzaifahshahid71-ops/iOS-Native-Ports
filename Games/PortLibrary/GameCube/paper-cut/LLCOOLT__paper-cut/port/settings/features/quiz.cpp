// The Modes tab's quiz party (port/include/port/party.h, port/src/aurora/quiz_aurora.c): what it is, and its
// start, here and in the Start menu's Settings tab (Modes); it begins once the menu is closed.
#include "port/companion_menu.h"
#include "port/party.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"

#include <imgui.h>

#include <string>

namespace {

constexpr const char* kTab = "Modes";

std::string sMessage;

void section(int inGame) {
  ImGui::TextWrapped("%s", portTr("Thwomp's Quiz Show: the game's own quiz host asks about the game itself, from its "
                                  "own items, badges, enemies, Tattles, places, music, Crystal Stars and partners. Two "
                                  "to four players play rounds (pictures and tunes, closest number, a final where the "
                                  "first right answer wins); one player alone takes Thwomp's Trial: five right before "
                                  "three wrong. Answer with {A}, {B}, {X} or {Y}, or a click or a tap."));
  ImGui::BeginDisabled(!inGame || portQuizActive());
  if (ImGui::Button(portTrLabel("Start a quiz party##quiz"))) {
    const char* why = nullptr;
    sMessage = portQuizStart(&why) ? portTr("The quiz begins once this page is closed.") : portTr(why);
  }
  ImGui::EndDisabled();
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Start it while a file is in play."));
  }
  int score = 0;
  const int winner = portQuizLastWinner(&score);
  if (winner == 0) {
    ImGui::Text(portTr("The last quiz: a draw at %d points."), score);
  } else if (winner > 0) {
    ImGui::Text(portTr("The last quiz: player %d won with %d points."), winner, score);
  }
  ImGui::TextDisabled("%s", portTr("The field stands still while it's up. Not during a replay."));
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

int formRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Start a quiz party", "Thwomp's Quiz Show for one to four players, once the menu closes.", nullptr, 0,
                        portQuizActive() ? PORT_PAUSE_ROW_DIM : 0);
  return 1;
}

const char* formAct(int id, int dir) {
  if (id != 0 || dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  const char* why = nullptr;
  return portQuizStart(&why) ? "The quiz begins once the menu is closed." : why;
}

const PortPauseForm kForm = {kTab, "Quiz party", formRows, formAct};

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Quiz party", nullptr, 0, section,
                           "quiz party trivia questions players controllers quizmo game show thwomp trial");
    portPauseAddForm(&kForm);
  }
} sRegister;

} // namespace
