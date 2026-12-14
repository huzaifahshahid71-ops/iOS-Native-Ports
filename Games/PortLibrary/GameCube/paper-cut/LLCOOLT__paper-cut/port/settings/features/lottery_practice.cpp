// Practice > Happy Lottery (port/include/port/lottery_practice.h, port/src/common/lottery_practice_pc.c;
// Experimental "lottery_practice" with a switch of its own, GitHub #93): the Pianta Parlor's lottery, which no
// saved word or flag holds, to see and set: the ticket, today's number, the days to each prize and the
// clock-change mark; the next visit made a prize day (or a new number), the ticket's number, the mark cleared.
// In a game only; not online or in a replay (the setters' check).
#include "port/lottery_practice.h"
#include "../settings_ui.h"
#include "port/practice_tools.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_click.h"
#include <imgui.h>
#include <algorithm>
#include <cstdio>
#include <cstdlib>

namespace {

constexpr unsigned kInGame = PORT_SETTING_IN_GAME;
constexpr const char* kRefused = "Not changed: only in a game, offline.";

void lotterySection(int) {
  if (const char* why = portPracticeEditRefusal()) { // online, a replay: no edits (port/include/port/practice_tools.h)
    ImGui::TextDisabled("%s", portTr(why));
    return;
  }
  static const char* sMessage = "";
  // what the lottery holds now (logged as the section shows it, when it changes: tests read the draw from it)
  static int sLogged[3] = {-2, -2, -2};
  const int now[3] = {portLotteryTicket(), portLotteryToday(), portLotteryClockMarked()};
  if (now[0] != sLogged[0] || now[1] != sLogged[1] || now[2] != sLogged[2]) {
    std::printf("[lottery] page: ticket %04d, today %04d, clock-change mark %d\n", now[0], now[1], now[2]);
    std::fflush(stdout);
    std::copy(now, now + 3, sLogged);
  }
  if (portLotteryHeld()) {
    ImGui::Text("%s", portTrf("Ticket: %04d", portLotteryTicket()));
  } else {
    ImGui::Text("%s", portTr("No ticket yet."));
  }
  if (portLotteryClockMarked()) {
    ImGui::Text("%s", portTr("Today's number: none (the clock-change mark)."));
  } else if (portLotteryToday() < 0) {
    ImGui::Text("%s", portTr("Today's number: not drawn yet."));
  } else {
    ImGui::Text("%s", portTrf("Today's number: %04d", portLotteryToday()));
  }
  if (portLotteryHeld() && portLotteryDaysTo(0) >= 0) {
    ImGui::TextWrapped("%s", portTrf("Days to each prize: all four digits %d, the last three %d, the last two %d, "
                                     "the last digit %d.",
                                     portLotteryDaysTo(0), portLotteryDaysTo(1), portLotteryDaysTo(2),
                                     portLotteryDaysTo(3)));
  }
  // the next visit (the first item: a test's focus lands on its first button)
  ImGui::TextUnformatted(portTr("The next visit to the board or to Lucky draws:"));
  static const char* const kPrizes[] = {"All four digits##lottery_win0", "The last three##lottery_win1",
                                        "The last two##lottery_win2", "The last digit##lottery_win3",
                                        "A new number##lottery_new"};
  for (int i = 0; i < 5; i++) {
    if (i > 0) {
      portui::sameLineOrButton(portTrLabel(kPrizes[i]));
    }
    if (portui::button(portTrLabel(kPrizes[i]))) {
      sMessage = portLotteryNextVisit(i) ? "Set for the next visit." : kRefused;
    }
  }
  // the ticket's number
  static int sNumber = 0, sSeen = -2; // (the field follows the ticket whenever the ticket changes)
  if (portLotteryTicket() != sSeen) {
    sSeen = portLotteryTicket();
    sNumber = sSeen < 0 ? 0 : sSeen;
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 6.f);
  if (ImGui::InputInt("##lottery_number", &sNumber, 0, 0)) {
    sNumber = sNumber < 0 ? 0 : sNumber > 9999 ? 9999 : sNumber;
  }
  portui::sameLineOrButton(portTrLabel("Set the ticket's number##lottery_ticket"));
  if (portui::button(portTrLabel("Set the ticket's number##lottery_ticket"))) {
    // (a test's ui_click lottery_ticket=N hands the button the number the field would have held)
    const char* typed = portUiClickValue();
    if (typed != nullptr && typed[0] != '\0') {
      sNumber = std::clamp(std::atoi(typed), 0, 9999);
    }
    sMessage = portLotterySetTicket(sNumber) ? "The ticket's number is set." : kRefused;
  }
  // the clock-change mark (buttons, so a test's ui_click or the keys press them as a player does)
  const bool marked = portLotteryClockMarked() != 0;
  ImGui::TextUnformatted(portTr(marked ? "Clock-change mark: on" : "Clock-change mark: off"));
  const char* const markLabel = marked ? "Clear the mark##lottery_unmark" : "Set the mark##lottery_mark";
  portui::sameLineOrButton(portTrLabel(markLabel));
  if (portui::button(portTrLabel(markLabel))) {
    sMessage = !portLotterySetClockMark(marked ? 0 : 1) ? kRefused
               : marked                                 ? "The mark is cleared."
                                                        : "The lottery is marked.";
  }
  if (sMessage[0] != '\0') {
    ImGui::TextDisabled("%s", portTr(sMessage));
  }
  portui::hint("The game marks the lottery when the clock is set back: the board shows a notice and Lucky deals "
               "again a day later. A ticket and the Lottery Pick are given if there is none. Counts as practice.");
}

struct Register {
  Register() {
    portSettingsAddSection("Practice", "Lottery editor",
                           "The Pianta Parlor's lottery: the ticket, today's number, the prize days and the "
                           "clock-change mark.",
                           kInGame, lotterySection,
                           "happy lottery lucky pianta parlor ticket number prize clock time date day skip wait cheat practice");
  }
} sRegister;

} // namespace
