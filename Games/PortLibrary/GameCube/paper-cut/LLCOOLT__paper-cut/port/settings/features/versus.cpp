// The Modes tab's "Versus battle" (port/include/port/versus.h): what it is,
// where its set-up is (the Start menu, in the game's windows), and a start
// with the set-up as it was last; who won the last fight.
//
// The Glitz Pit Showdown (Lab "versus_sets"): its own rows in the Start menu's Modes (a form, in the game's
// windows: the controller, the keyboard, a click or a tap on a row): the format, Grubba's cards, the underdog's
// cheer, the crowd meter, a night's players and their names, Swap sides, Start, and the record.
#include "port/companion_menu.h"
#include "../settings_ui.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/versus.h"
#include <imgui.h>
#include <cstdio>
#include <string>

namespace {

std::string sMessage;

void versusSection(int inGame) {
  ImGui::TextWrapped("%s", portTr("Mario and his partners against Luigi and his, two players on one screen, in the Glitz "
                                  "Pit's ring. Each side has a level to share between HP, FP and BP, up to three "
                                  "partners to swap between, badges up to its BP and a few items."));
  ImGui::TextDisabled("%s", portTr("Set both sides up in the Start menu: the Settings tab's Versus battle button. Mario's "
                                   "player is the first controller, Luigi's the second."));
  ImGui::BeginDisabled(!inGame || portVersusOn());
  if (ImGui::Button(portTrLabel("Fight with the last set-up"))) {
    const char* why = nullptr;
    sMessage = portVersusStart(&why) ? "" : portTr(why);
  }
  portui::sameLineOrButton(portTrLabel("Climb the ladder"));
  if (ImGui::Button(portTrLabel("Climb the ladder"))) {
    const char* why = nullptr;
    sMessage = portVersusLadderStart(&why) ? "" : portTr(why);
  }
  ImGui::EndDisabled();
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Start it while a file is in play."));
  }
  ImGui::TextDisabled("%s", portTr("The ladder: Mario's side as set up against the computer's Luigi, fight after fight, "
                                   "each Luigi a level higher and harder to beat, until Mario falls."));
  int best = 0, last = -1;
  const int rung = portVersusLadder(&best, &last);
  const int winner = portVersusWinner();
  if (rung > 0) {
    ImGui::Text("%s %d", portTr("On the ladder, rung"), rung);
  } else if (winner >= 0 && !portVersusOn() && last < 0) {
    ImGui::Text("%s", portTr(winner == 0 ? "The last fight: Mario's side won." : "The last fight: Luigi's side won."));
  }
  if (rung == 0 && last >= 0) {
    ImGui::Text("%s %d", portTr("The last ladder, rungs won:"), last);
  }
  if (best > 0) {
    ImGui::Text("%s %d", portTr("The most rungs won:"), best);
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Glitz Pit Showdown ---

constexpr int kFormats[] = {PORT_VERSUS_FORMAT_ONE, PORT_VERSUS_FORMAT_BO3, PORT_VERSUS_FORMAT_BO5,
                            PORT_VERSUS_FORMAT_KING, PORT_VERSUS_FORMAT_ROBIN};
constexpr int kFormatCount = int(sizeof(kFormats) / sizeof(kFormats[0]));

enum {
  kRowFormat,
  kRowCards,
  kRowUnderdog,
  kRowCrowd,
  kRowEntrants,
  kRowName, // + the entrant
  kRowSwap = kRowName + PORT_VERSUS_ENTRANTS,
  kRowStart,
  kRowNow,
  kRowRecord,
  kRowRecordRun,
  kRowRecordChampion,
};

std::string sShowMessage;

void showdownSection(int inGame) {
  ImGui::TextWrapped("%s", portTr("A night at the Glitz Pit: a best-of set between the brothers, or 2 to 4 players "
                                  "passing the controllers, winner stays on or a round robin. Grubba draws a card "
                                  "for each bout, the crowd cheers style, and the record is kept."));
  ImGui::TextDisabled("%s", portTr("Set it up in the Start menu: Modes, Glitz Pit Showdown, and the Versus battle "
                                   "page's last row."));
  PortVersusRecord r;
  portVersusRecordGet(&r);
  ImGui::Text("%s %d - %d", portTr("Sets won, Mario's side and Luigi's:"), r.sets[0], r.sets[1]);
  ImGui::Text("%s %d - %d", portTr("Bouts won, Mario's side and Luigi's:"), r.bouts[0], r.bouts[1]);
  if (r.nights > 0) {
    ImGui::Text("%s %d, %s %s", portTr("Nights:"), r.nights, portTr("the last champion:"), r.lastChampion);
  }
  ImGui::BeginDisabled(!inGame || portVersusOn());
  if (ImGui::Button(portTrLabel("Start the Showdown##showdown"))) {
    const char* why = nullptr;
    sShowMessage = portVersusStart(&why) ? "" : portTr(why);
  }
  ImGui::EndDisabled();
  if (!sShowMessage.empty()) {
    ImGui::TextWrapped("%s", sShowMessage.c_str());
  }
}

const char* onOff(int v) {
  return v ? "On" : "Off";
}

int showdownRows(PortPauseRow* out, int max) {
  if (!portVersusShowdownOn()) {
    return 0;
  }
  const PortVersusSetup* s = portVersusSetup();
  const int night = s->rules.format == PORT_VERSUS_FORMAT_KING || s->rules.format == PORT_VERSUS_FORMAT_ROBIN;
  int n = 0;
  auto add = [&](const PortPauseRow& r) {
    if (n < max) out[n++] = r;
  };
  add(portPauseRow("Glitz Pit Showdown", nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING));
  add(portPauseRow("Format", "What Fight! starts: one fight, a best-of set, or a night of bouts for 2 to 4 players.",
                   portVersusFormatName(s->rules.format), kRowFormat));
  add(portPauseRow("Grubba's cards", "Each bout, Grubba draws a rule for both sides: no items, no badges, 1 HP...",
                   onOff(s->rules.cards), kRowCards));
  add(portPauseRow("Underdog cheer",
                   "In a set, the last bout's loser starts the next with 2 Star Power units and 5 more HP.",
                   onOff(s->rules.underdog), kRowUnderdog));
  add(portPauseRow("Crowd meter",
                   "Style the audience pays for fills a side's meter, dull turns drain it. Full: a Star Power unit.",
                   onOff(s->rules.crowd), kRowCrowd));
  if (night) {
    PortPauseRow r = portPauseRow("Players", "How many take part in the night: 2 to 4, two at a time.", nullptr,
                                  kRowEntrants);
    std::snprintf(r.value, sizeof(r.value), "%d", s->rules.entrants);
    add(r);
    for (int i = 0; i < s->rules.entrants; i++) {
      r = portPauseRow(nullptr, "A player's name for the night: A, a click or a tap types it.", nullptr, kRowName + i);
      char name[PORT_VERSUS_NAME + 16];
      portVersusEntrantName(i, name, sizeof(name), 1);
      std::snprintf(r.text, sizeof(r.text), "%s", name);
      add(r);
    }
  }
  add(portPauseRow("Swap sides", "The two sides trade loadouts: the same builds, the other player on each.", nullptr,
                   kRowSwap, PORT_PAUSE_ROW_CONFIRM));
  add(portPauseRow("Start the Showdown", "Starts the format above with the Versus battle page's set-up.", nullptr,
                   kRowStart, portVersusOn() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM));
  // where it stands, and the record
  PortVersusShowdownInfo info;
  portVersusShowdownInfo(&info);
  if (info.running || info.done) {
    PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, kRowNow, PORT_PAUSE_ROW_DIM);
    char line[96];
    if (info.seat[0] >= 0 && info.done) {
      char name[PORT_VERSUS_NAME + 16];
      portVersusEntrantName(info.champion, name, sizeof(name), 0);
      std::snprintf(line, sizeof(line), "%s %s", portTr("The night's champion:"), name);
    } else if (info.done) {
      std::snprintf(line, sizeof(line), "%s %d - %d", portTr(info.champion ? "Luigi's side took the set:"
                                                                            : "Mario's side took the set:"),
                    info.sideWins[0], info.sideWins[1]);
    } else {
      std::snprintf(line, sizeof(line), "%s %d", portTr("Bout"), info.bout);
    }
    portTextForGame(line, r.text, sizeof(r.text));
    add(r);
  }
  PortVersusRecord rec;
  portVersusRecordGet(&rec);
  {
    PortPauseRow r = portPauseRow("Sets won", "Mario's side, then Luigi's, in every set so far.", nullptr, kRowRecord,
                                  PORT_PAUSE_ROW_DIM);
    std::snprintf(r.value, sizeof(r.value), "%d - %d", rec.sets[0], rec.sets[1]);
    add(r);
    r = portPauseRow("Longest run of sets", "The most sets one side has won in a row.", nullptr, kRowRecordRun,
                     PORT_PAUSE_ROW_DIM);
    std::snprintf(r.value, sizeof(r.value), "%d", rec.bestRun);
    add(r);
    if (rec.nights > 0) {
      r = portPauseRow("Last champion", "Who won the last night of bouts.", nullptr, kRowRecordChampion,
                       PORT_PAUSE_ROW_DIM);
      std::snprintf(r.value, sizeof(r.value), "%s", rec.lastChampion); // (ASCII: the pause page's letters)
      add(r);
    }
  }
  return n;
}

int sNaming = -1; // the entrant whose name is being typed

void nameTyped(const char* text) {
  PortVersusSetup* s = portVersusSetup();
  if (sNaming < 0 || sNaming >= PORT_VERSUS_ENTRANTS) {
    return;
  }
  std::snprintf(s->rules.names[sNaming], sizeof(s->rules.names[0]), "%s", text);
  portVersusSave();
  sNaming = -1;
}

const char* showdownAct(int id, int dir) {
  PortVersusSetup* s = portVersusSetup();
  const int step = dir == 0 ? 1 : dir;
  if (id < 0 || !portVersusShowdownOn()) {
    return nullptr;
  }
  if (portVersusOn() && id != kRowNow) {
    return "A versus fight is on already.";
  }
  switch (id) {
    case kRowFormat: {
      int i = 0;
      while (i < kFormatCount && kFormats[i] != s->rules.format) i++;
      s->rules.format = kFormats[((i < kFormatCount ? i : 0) + step + kFormatCount) % kFormatCount];
      break;
    }
    case kRowCards:
      s->rules.cards = !s->rules.cards;
      break;
    case kRowUnderdog:
      s->rules.underdog = !s->rules.underdog;
      break;
    case kRowCrowd:
      s->rules.crowd = !s->rules.crowd;
      break;
    case kRowEntrants:
      s->rules.entrants = (s->rules.entrants - 2 + step + (PORT_VERSUS_ENTRANTS - 1)) % (PORT_VERSUS_ENTRANTS - 1) + 2;
      break;
    case kRowSwap:
      if (dir != 0) return nullptr;
      if (gPortCompanionMenu) return portPauseSecondScreenAct(id, dir);
      portVersusSwapSides();
      return "Swapped: each side has the other's loadout now.";
    case kRowStart: {
      if (dir != 0) return nullptr;
      if (gPortCompanionMenu) return portPauseSecondScreenAct(id, dir);
      const char* why = nullptr;
      return portVersusStart(&why) ? "It starts once the menu is closed." : why;
    }
    default:
      if (id >= kRowName && id < kRowName + PORT_VERSUS_ENTRANTS && dir == 0) {
        sNaming = id - kRowName;
        portPauseTextOpen("Player's name", s->rules.names[sNaming], PORT_VERSUS_NAME - 1, PORT_PAUSE_CHARS_NAME,
                          nameTyped);
      }
      return nullptr;
  }
  portVersusSave();
  return nullptr;
}

const PortPauseForm kShowdownForm = {"Modes", "Glitz Pit Showdown", showdownRows, showdownAct};

struct Register {
  Register() {
    portSettingsAddSection("Modes", "Versus battle", nullptr, PORT_SETTING_CHANGES_PLAY, versusSection,
                           "versus vs luigi two players pvp battle fight glitz pit modes");
    portSettingsAddSection("Modes", "Glitz Pit Showdown", nullptr, PORT_SETTING_CHANGES_PLAY, showdownSection,
                           "versus showdown set best of tournament winner stays on round robin grubba card crowd");
    portPauseAddForm(&kShowdownForm);
  }
} sRegister;

} // namespace
