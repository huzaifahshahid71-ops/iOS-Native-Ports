// The post-game places and modes on the Modes tab and in the Start menu's
// Settings tab (port/include/port/postgame.h): the trophy room (and its
// plaques over the picture while Mario stands on its pedestal) and the Paper
// Tower (its floor and time over the picture during a climb), and the daily
// shop specials (today's list, and a notice in a shop that has one).
#include "port/postgame.h"
#include "../settings_ui.h"
#include "port/overlay_place.h"
#include "port/area_maps.h"
#include "port/companion_menu.h"
#include "port/date_seed.h"
#include "port/practice_tools.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/labs.h"
#include "port/pause_forms.h"
#include "port/practice.h"
#include "port/playbill.h"
#include "port/achievements.h"
#include "port/raid.h"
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

// --- the trophy room ---

void trophySection(int inGame) {
  static std::string sMessage;
  ImGui::TextWrapped("%s", portTr("A room under Rogueport that fills as you play: the Crystal Stars on their "
                                  "pedestals, the bosses you've beaten as paper cut-outs, and a plaque for each "
                                  "achievement (stand on the pedestal to read them). Its ways out lead into "
                                  "Rogueport's underground."));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to visit it."));
    return;
  }
  if (portTrophyRoomHere()) {
    ImGui::TextDisabled("%s", portTr("Mario is in the trophy room."));
  } else if (ImGui::Button(portTrLabel("Visit the trophy room##trophy"))) {
    const char* why = nullptr;
    sMessage = portTrophyRoomVisit(&why) ? "" : portTr(why);
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

int trophyRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  out[0] = portPauseRow("Visit the trophy room", "The room opens once the menu is closed.", nullptr, 0,
                        portTrophyRoomHere() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
  if (max < 2 || !portTrophyGalleryOn()) {
    return 1;
  }
  // the gallery (Lab trophy_gallery): its plaque wall and exhibits list, by any device, from wherever Mario stands
  out[1] = portPauseRow("Plaques and exhibits", "The plaque wall opens once the menu is closed.", nullptr, 1,
                        PORT_PAUSE_ROW_CONFIRM);
  return 2;
}

const char* trophyAct(int id, int dir) {
  if (dir != 0 || (id != 0 && id != 1)) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  const char* why = nullptr;
  if (id == 1) {
    return portTrophyGalleryAsk(&why) ? "The plaque wall opens once the menu is closed." : why;
  }
  return portTrophyRoomVisit(&why) ? "The room opens once the menu is closed." : why;
}

const PortPauseForm kTrophyForm = {kTab, "Trophy room", trophyRows, trophyAct};

// the plaques: a board over the picture while Mario stands on the pedestal
void plaques() {
  if (!portTrophyRoomHere() || portTrophyGalleryOn()) {
    return; // (the gallery's Lab on: the pedestal's "!" opens its plaque wall instead of this board)
  }
  if (!portTrophyRoomOnPedestal()) {
    // low in the middle, in the game's look (port/mode_hud.h: its frame and font, padded, broken between words
    // where a language's line is longer than the box; it ran past its box's edge in Dear ImGui's small font)
    portModeHudBox(PORT_MODE_HUD_BOTTOM, 0.0f);
    portModeHudRow(portTr("Stand on the pedestal to read the plaques."), PORT_MODE_HUD_INK, nullptr, 0,
                   PORT_MODE_HUD_SMALL);
    return;
  }
  int count = 0, earned = 0; // (the listed ones: Paper Mario 64's only with a ROM)
  for (int i = 0; i < portAchievementCount(); i++) {
    count += portAchievementHidden(i) ? 0 : 1;
    earned += !portAchievementHidden(i) && portAchievementEarned(i) != nullptr ? 1 : 0;
  }
  // the game's list window with its blue title tab (port/ui_kit.h; 2D units, y up): a gold plaque with its icon
  // per achievement earned (two columns), the rest blank
  const int perColumn = 14;
  const int shown = std::min(count, perColumn * 2);
  const float w = 480.0f, rowH = 21.0f, x0 = -w * 0.5f;
  const int rows = std::min(perColumn, (shown + 1) / 2);
  const float h = 36.0f + rowH * float(rows) + (count > shown ? 22.0f : 8.0f);
  const float top = 176.0f;
  portUiPostWindow("plaques", x0, top, w, h, PORT_UI_WHITE);
  portUiPostTitle("plaques", 0.0f, top + 14.0f, 260.0f, portUiGameFormat("Plaques: %d of %d", earned, count));
  if (const char* file = portAchievementFile(); file[0] != '\0') {
    portUiPostText("plaques", x0 + w - 16.0f, top - 12.0f, 0.55f, PORT_UI_DIM, PORT_UI_RIGHT, 0.0f,
                   portUiGameFormat("%s", file));
  }
  // earned first, in the list's order, then the ones still to earn
  int order[256];
  int n = 0;
  for (int pass = 0; pass < 2; pass++) {
    for (int i = 0; i < portAchievementCount() && n < 256; i++) {
      if (!portAchievementHidden(i) && (portAchievementEarned(i) != nullptr) == (pass == 0)) {
        order[n++] = i;
      }
    }
  }
  const float tileW = w * 0.5f - 24.0f;
  for (int k = 0; k < shown; k++) {
    const int i = order[k];
    const bool got = portAchievementEarned(i) != nullptr;
    const float x = x0 + 16.0f + float(k / perColumn) * (w * 0.5f - 8.0f);
    const float y = top - 30.0f - float(k % perColumn) * rowH;
    portUiPostFlat("plaques", x, y, tileW, rowH - 3.0f, got ? 0xE8C060FFu : 0xE4E4E4FFu, 5.0f);
    if (got) {
      portUiPostIcon("plaques", x + 10.0f, y - (rowH - 3.0f) * 0.5f, portAchievementIcon(i), 0.4f, 0xFFu);
    }
    if (got) {
      portUiPostText("plaques", x + 22.0f, y - 2.0f, 0.58f, PORT_UI_INK, PORT_UI_SQUEEZE, tileW - 28.0f,
                     portUiGameText(portAchievementName(i)));
    } else {
      portUiPostText("plaques", x + tileW * 0.5f, y - 2.0f, 0.58f, PORT_UI_GREY, PORT_UI_CENTRE, 0.0f, "?");
    }
  }
  if (count > shown) {
    portUiPostText("plaques", 0.0f, top - h + 20.0f, 0.55f, PORT_UI_DIM, PORT_UI_CENTRE, w - 32.0f,
                   portUiGameFormat("And %d more in Journal > Progress", count - shown));
  }
  // the raid plaque (port/include/port/raid.h): the raids won and the bosses beaten, under the board
  if (const int wins = portAchievementCounter("raid_wins"); wins > 0) {
    const int bosses = portAchievementCounter("raid_bosses");
    std::string names;
    for (int b = 0; b < portRaidBossCount(); b++) {
      if ((bosses >> b) & 1) {
        names += (names.empty() ? "" : ", ") + std::string(portTr(portRaidBossName(b)));
      }
    }
    // its own window under the board
    const float py = std::max(top - h - 8.0f, -190.0f);
    portUiPostWindowKind("plaques-raid", PORT_UI_WIN_MENU, x0, py, w, 44.0f, PORT_UI_WHITE); // (as the board over it)
    portUiPostText("plaques-raid", x0 + 16.0f, py - 4.0f, 0.62f, PORT_UI_GOLD, PORT_UI_SQUEEZE, w - 32.0f,
                   portUiGameFormat("Raid plaque: %d raids won", wins));
    portUiPostText("plaques-raid", x0 + 16.0f, py - 22.0f, 0.55f, PORT_UI_INK, PORT_UI_SQUEEZE, w - 32.0f,
                   portUiGameFormat("%s", names.c_str()));
  }
}

// --- the Paper Tower ---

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

const char* challengeName(int c) {
  switch (c) {
  case PORT_TOWER_PAPER:
    return "Paper-mode gaps";
  case PORT_TOWER_TUBE:
    return "Tube-mode gaps";
  case PORT_TOWER_WIND:
    return "Wind walls";
  case PORT_TOWER_MIXED:
    return "Mixed gates";
  case PORT_TOWER_BATTLE:
    return "Battle";
  default:
    return "Walk";
  }
}

void towerSection(int inGame) {
  static std::string sMessage;
  static int sSeenResult;
  int floor = 0, cleared = 0;
  unsigned long long ms = 0;
  const int results = portTowerResult(&floor, &ms, &cleared);
  if (results != sSeenResult) {
    sSeenResult = results;
    char text[128];
    std::snprintf(text, sizeof(text), cleared ? portTr("Climbed all %d floors in %s.") : portTr("The climb ended on floor %d after %s."),
                  cleared ? PORT_TOWER_FLOORS : floor, clock(ms).c_str());
    sMessage = text;
  }
  ImGui::TextWrapped("%s", portTr("A climb of 30 floors made of the game's own rooms, remixed: Paper-mode gaps you "
                                  "slip through sideways, low walls you roll under in Tube mode, and wind walls that "
                                  "blow you back unless you turn side-on. Every fifth floor is a battle from the Pit "
                                  "of 100 Trials. Walk back out of a floor's way in to start it again. Once the game "
                                  "is finished."));
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to climb it."));
    return;
  }
  if (portTowerActive()) {
    ImGui::Text(portTr("Floor %d of %d, %s"), portTowerFloor(), PORT_TOWER_FLOORS, clock(portTowerElapsed()).c_str());
    ImGui::SameLine();
    ImGui::TextDisabled("(%s)", portTr(challengeName(portTowerChallenge())));
    if (ImGui::Button(portTrLabel("Leave the tower##tower"))) {
      portTowerStop();
    }
    portui::sameLineOrButton(portTrLabel("Skip this floor##tower"));
    if (ImGui::Button(portTrLabel("Skip this floor##tower"))) {
      const char* why = nullptr;
      if (!portTowerSkip(&why)) {
        sMessage = portTr(why);
      }
    }
    ImGui::TextDisabled("%s", portTr("A skipped floor counts as help: the climb sets no best and earns no achievements."));
  } else {
    if (ImGui::Button(portTrLabel("Climb the Paper Tower##tower"))) {
      const char* why = nullptr;
      sMessage = portTowerStart(&why) ? "" : portTr(why);
    }
  }
  if (portTowerBest(&floor, &ms)) {
    if (ms > 0) {
      ImGui::Text(portTr("Best: the top in %s"), clock(ms).c_str());
    } else {
      ImGui::Text(portTr("Best: floor %d"), floor);
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the playbill (Lab "paper_tower2") ---

const char* const kRoman[7] = {"", "I", "II", "III", "IV", "V", "VI"};
int* sGilt = nullptr; // paper_tower_gilt: the gilded flats worn (once the Playbill's look is owned)
int sPickAct = 0; // the pause form's "Start from an act" pick (0: the highest reached)

bool playbillOn() {
  return portLabOn("paper_tower2") != 0;
}

// a time as 0:12.3, and a delta as +1.2 / -0.8
std::string tenths(unsigned long long ms) {
  char text[32];
  std::snprintf(text, sizeof(text), "%llu:%02llu.%llu", ms / 60000, ms / 1000 % 60, ms / 100 % 10);
  return text;
}
std::string delta(long long ms) {
  char text[32];
  const unsigned long long a = (unsigned long long)(ms < 0 ? -ms : ms);
  std::snprintf(text, sizeof(text), "%c%llu.%llu", ms < 0 ? '-' : '+', a / 1000, a / 100 % 10);
  return text;
}

// the floor's obstacles' names, joined
std::string kindsLine(const PortTowerInfo& in) {
  std::string line;
  int last = -1;
  for (int k = 0; k < in.kindCount; k++) {
    if (in.kinds[k] == last) {
      continue;
    }
    last = in.kinds[k];
    if (!line.empty()) {
      line += " + ";
    }
    line += portTr(portTowerKindName(in.kinds[k]));
  }
  return line;
}

const char* cueText(int cue) {
  return cue == PORT_TOWER_CUE_NO_ITEMS ? "Bonus: win without using an item" : "Bonus: end the battle with half your HP";
}

void playbillHud(const PortTowerInfo& in) {
  char line[128], right[48];
  // the box at the top right: the act and scene, the clock, the playbill's strip of 30 floors (6 acts), the
  // last floor's split against the best on this seed, the falls and Star Pieces
  std::snprintf(line, sizeof(line), portTr("Act %s, Scene %d"), kRoman[in.act], in.scene);
  std::snprintf(right, sizeof(right), "%s", clock(portTowerElapsed()).c_str());
  portModeHudBox(PORT_MODE_HUD_RIGHT, 200.0f);
  portModeHudRow(line, PORT_MODE_HUD_INK, right, PORT_MODE_HUD_INK, PORT_MODE_HUD_NORMAL);
  // the title card, in the same box as each floor begins (one box at the top right: clear of the status bar and
  // of the touch controls at every width): what stands in the scene, the overture's hint, the par; a battle's cue
  if (in.floorFrames < 240) {
    if (in.battle) {
      portModeHudRow(portTr("Curtain call"), PORT_MODE_HUD_TITLE, nullptr, 0, PORT_MODE_HUD_NORMAL);
      portModeHudRow(portTr(cueText(in.cue)), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
    } else {
      std::snprintf(line, sizeof(line), portTr("Par %s"), clock(in.parMs).c_str());
      portModeHudRow(kindsLine(in).c_str(), PORT_MODE_HUD_TITLE, line, PORT_MODE_HUD_DIM, PORT_MODE_HUD_NORMAL);
      if (in.teach && in.kindCount > 0) {
        portModeHudRow(portTr(portTowerKindHint(in.kinds[0])), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
      }
    }
  } else if (in.bumpAge < 150 && in.bumpKind != 0 && !in.battle) {
    // stopped or caught: the obstacle's hint again
    portModeHudRow(portTr(portTowerKindHint(in.bumpKind)), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  portModeHudBar((float)(in.floor - 1) / (float)PORT_TOWER_FLOORS, 0, PORT_TOWER_ACTS);
  if (in.lastDeltaFloor != 0 && in.floorFrames < 300) {
    const int f = in.lastDeltaFloor < 0 ? -in.lastDeltaFloor : in.lastDeltaFloor;
    std::snprintf(line, sizeof(line), portTr("Floor %d"), f);
    if (in.lastDeltaFloor > 0) {
      std::snprintf(right, sizeof(right), "%s", delta(in.lastDelta).c_str());
      portModeHudRow(line, PORT_MODE_HUD_DIM, right, in.lastDelta <= 0 ? PORT_MODE_HUD_GOOD : PORT_MODE_HUD_BAD,
                     PORT_MODE_HUD_SMALL);
    } else {
      portModeHudRow(line, PORT_MODE_HUD_DIM, portTr("first time"), PORT_MODE_HUD_DIM, PORT_MODE_HUD_SMALL);
    }
  }
  std::snprintf(line, sizeof(line), portTr("Falls %d"), in.falls);
  std::snprintf(right, sizeof(right), portTr("Star Pieces %d"), in.stars);
  portModeHudRow(line, PORT_MODE_HUD_DIM, right, PORT_MODE_HUD_GOLD, PORT_MODE_HUD_SMALL);
}

int towerRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 4) {
    return 0;
  }
  if (!portTowerActive()) {
    out[n++] = portPauseRow("Climb the Paper Tower", "30 floors of the game's rooms, remixed, after the credits.",
                            nullptr, 0, portTowerUnlocked() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
    const int reached = playbillOn() ? portTowerActReached() : 1;
    if (reached > 1) {
      if (sPickAct < 2 || sPickAct > reached) {
        sPickAct = reached;
      }
      PortPauseRow r = portPauseRow("Start from an act",
                                    "Practice from an act this seed's climb has reached: no best, no rewards. Left "
                                    "and right pick the act.",
                                    nullptr, 4, portTowerUnlocked() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
      std::snprintf(r.value, sizeof(r.value), "%s", kRoman[sPickAct]);
      out[n++] = r;
    }
    if (playbillOn() && portUnlockOwned("look.tower_gilt") && n < max) {
      PortPauseRow r = portPauseRow("Gilded flats",
                                    "The scenery flats in gold and crimson, earned by the whole climb. Left and "
                                    "right, or confirm, wear them or not.",
                                    nullptr, 5, PORT_PAUSE_ROW_CONFIRM);
      std::snprintf(r.value, sizeof(r.value), "%s", portTr(sGilt != nullptr && *sGilt ? "On" : "Off"));
      out[n++] = r;
    }
    return n;
  }
  PortPauseRow r = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
  std::snprintf(r.text, sizeof(r.text), "%d / %d  %s", portTowerFloor(), PORT_TOWER_FLOORS,
                clock(portTowerElapsed()).c_str());
  out[n++] = r;
  out[n++] = portPauseRow("Leave the tower", "Mario goes back to the room he started from.", nullptr, 1,
                          PORT_PAUSE_ROW_CONFIRM);
  PortTowerInfo in;
  if (portTowerInfo(&in) && in.v2 && !in.battle) {
    out[n++] = portPauseRow("Retry this scene", "Back to the scene's way in; the clock runs on.", nullptr, 3, 0);
  }
  out[n++] = portPauseRow("Skip this floor", "On to the next floor; the climb counts as helped.", nullptr, 2,
                          PORT_PAUSE_ROW_CONFIRM);
  return n;
}

const char* towerAct(int id, int dir) {
  const char* why = nullptr;
  if (id == 5) {
    if (sGilt != nullptr) {
      *sGilt = !*sGilt;
      portSettingsSave();
    }
    return nullptr;
  }
  if (id == 4 && dir != 0) {
    const int reached = portTowerActReached();
    sPickAct += dir;
    sPickAct = sPickAct < 2 ? reached : sPickAct > reached ? 2 : sPickAct;
    return nullptr;
  }
  if (dir != 0 || id < 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (id == 0) {
    return portTowerStart(&why) ? "The climb starts once the menu is closed." : why;
  }
  if (id == 1) {
    portTowerStop();
    return "The climb ends once the menu is closed.";
  }
  if (id == 3) {
    return portTowerRetry(&why) ? "The scene starts again once the menu is closed." : why;
  }
  if (id == 4) {
    return portTowerStartAct(sPickAct, &why) ? "The climb starts once the menu is closed." : why;
  }
  return portTowerSkip(&why) ? "On to the next floor once the menu is closed." : why;
}

const PortPauseForm kTowerForm = {kTab, "The Paper Tower", towerRows, towerAct};

void towerHud() {
  if (!portTowerActive() || portBattleBubbleUp()) { // (none across a battle's speech bubble)
    return;
  }
  PortTowerInfo in;
  if (portTowerInfo(&in) && in.v2) {
    if (!portOverlayStepAside()) {
      playbillHud(in);
    }
    return;
  }
  char line[128];
  std::snprintf(line, sizeof(line), portTr("Paper Tower: floor %d/%d   %s"), portTowerFloor(), PORT_TOWER_FLOORS,
                clock(portTowerElapsed()).c_str());
  const char* kind = portTr(challengeName(portTowerChallenge()));
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  // at the top right in the game's look, steady under the status bar's rows (port/mode_hud.h)
  portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
  portModeHudRow(line, PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
  portModeHudRow(kind, portTowerHelped() ? PORT_MODE_HUD_DIM : PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
}

// --- daily shop specials ---

void dailySection(int inGame) {
  char date[16];
  portDateText(portDateDay(), date, sizeof(date));
  ImGui::Text(portTr("Today's specials (%s, UTC):"), date);
  for (int i = 0; i < portDailyShopCount(); i++) {
    int item = 0, price = 0, usual = 0;
    if (!portDailyShopSpecial(i, &item, &price, &usual)) {
      ImGui::TextDisabled("%s", portTr("Turn on Daily shop specials above to see them."));
      return;
    }
    char name[64];
    if (inGame) {
      portPracticeItemName(item, name, sizeof(name));
    } else {
      std::snprintf(name, sizeof(name), "%s", portTr("a rare item"));
    }
    // the shop's town by the game's own name for its area (the Journal's), or the area's code
    const char* area = portAreaName(portDailyShopName(i));
    char town[64];
    std::snprintf(town, sizeof(town), "%s", area != nullptr ? area : portDailyShopName(i));
    ImGui::BulletText(portTr("%s: %s for %d coins (usually %d)"), town, name, price, usual);
  }
  if (!inGame) {
    ImGui::TextDisabled("%s", portTr("Load a save file to see the items' names."));
  }
}

extern "C" const char* msgSearch(const char* tag); // the game's text (msgdrv.c)

// an item's name in the game's encoding, for the game's font: the JP release's text by the item's key
// (portPracticeItemName's there), the others' UTF-8 name made Latin-1 again
std::string gameItemName(int item) {
  char name[64];
  std::string out;
  portPracticeItemName(item, name, sizeof(name));
  if (PORT_GAME_ID[3] == 'J') {
    const char* text = msgSearch(name);
    for (const char* p = text != nullptr ? text : name; *p != 0; p++) {
      if (*p == '<') { // (a control tag)
        while (*p != 0 && *p != '>') {
          p++;
        }
        if (*p == 0) {
          break;
        }
      } else if (*p != '\n') {
        out += *p;
      }
    }
    return out;
  }
  for (const unsigned char* p = reinterpret_cast<const unsigned char*>(name); *p != 0; p++) {
    if (*p < 0x80) {
      out += char(*p);
    } else if ((*p == 0xC2 || *p == 0xC3) && p[1] != 0) {
      out += char(((*p & 0x03) << 6) | (p[1] & 0x3F));
      p++;
    }
  }
  return out;
}

// the Start menu's page of today's specials: a shop and its item a line
int dailyLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  for (int i = 0; i < portDailyShopCount() && n + 1 < max; i++) {
    int item = 0, price = 0, usual = 0;
    if (!portDailyShopSpecial(i, &item, &price, &usual)) {
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", portTrGame("Turn on Daily shop specials above to see them."));
      return n;
    }
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s:", portTrGame(portDailyShopName(i)));
    char line[PORT_PAUSE_LINE];
    std::snprintf(line, sizeof(line), portTrGame("%s for %d coins (usually %d)"), gameItemName(item).c_str(), price,
                  usual);
    std::snprintf(out[n++], PORT_PAUSE_LINE, "  %s", line);
  }
  return n;
}

const PortPauseInfo kDailyInfo = {"Daily shop specials: today's", dailyLines, nullptr, nullptr, nullptr, nullptr, 0};

int dailyRows(PortPauseRow* out, int max) {
  if (max < 1) {
    return 0;
  }
  // (the date by this computer's clock: only what's drawn differs between games)
  PortPauseRow r = portPauseRow("Daily shop specials: today's", "Five shops each put one rare item on a shelf at 30% off, a "
                                "different one each day and the same for everyone that day (by the UTC date).",
                                nullptr, 0);
  portDateText(portDateDay(), r.value, sizeof(r.value));
  out[0] = r;
  return 1;
}

const char* dailyAct(int id, int dir) {
  if (id == 0 && dir == 0) {
    portPauseInfoOpen(&kDailyInfo);
  }
  return nullptr;
}

const PortPauseForm kDailyForm = {kTab, "Daily shop specials: today's", dailyRows, dailyAct};

void dailyHud() {
  static int sShop = -1;
  static unsigned sShownAt;
  const int shop = portDailyShopHere();
  if (shop != sShop) {
    sShop = shop;
    sShownAt = static_cast<unsigned>(ImGui::GetTime() * 1000.0);
  }
  if (shop < 0 || static_cast<unsigned>(ImGui::GetTime() * 1000.0) - sShownAt > 7000u) {
    return;
  }
  int item = 0, price = 0, usual = 0;
  if (!portDailyShopSpecial(shop, &item, &price, &usual)) {
    return;
  }
  char name[64], line[160];
  portPracticeItemName(item, name, sizeof(name));
  std::snprintf(line, sizeof(line), portTr("Today's special: %s, %d coins (usually %d)"), name, price, usual);
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  // at the top in the middle, in the game's look, under the status bar's rows (port/mode_hud.h)
  portModeHudBox(PORT_MODE_HUD_CENTRE, 0.0f);
  portModeHudRow(line, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_NORMAL);
}

void hud(void*) {
  plaques();
  towerHud();
  dailyHud();
}

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Trophy room", nullptr, 0, trophySection,
                           "trophy room crystal stars bosses cut-outs plaques achievements post game");
    portPauseAddForm(&kTrophyForm);
    portSettingsDeclare("paper_tower_seed", 0, 0, 99999);
    sGilt = portSettingsDeclare("paper_tower_gilt", 1, 0, 1);
    portSettingsAddSection(kTab, "The Paper Tower", nullptr, PORT_SETTING_CHANGES_PLAY, towerSection,
                           "paper tower climb floors post game challenge paper mode tube mode wind");
    portSettingsAddSlider(kTab, "Paper Tower seed",
                          "The rooms, their gates and the battles of a climb: 0 for the day's (the same for everyone "
                          "that day), any other number for that climb every time.",
                          PORT_SETTING_CHANGES_PLAY, "paper_tower_seed", 0, 99999, "%d", "paper tower seed daily");
    portPauseAddForm(&kTowerForm);
    portSettingsDeclare("daily_specials", 0, 0, 1);
    portSettingsAddToggle(kTab, "Daily shop specials",
                          "Five shops each sell one rare item at 30% off, a different one each day and the same for "
                          "everyone. It takes one shelf's place for the day. From the next room.",
                          PORT_SETTING_CHANGES_PLAY, "daily_specials", "daily shop specials discount sale rare items");
    portSettingsAddSection(kTab, "Daily shop specials: today's", nullptr, 0, dailySection, "daily shop specials today");
    portPauseAddForm(&kDailyForm);
    portModHostAddDraw(hud, nullptr);
  }
} sRegister;

} // namespace

extern "C" int portTowerGilt(void) {
  return sGilt != nullptr && *sGilt && portUnlockOwned("look.tower_gilt");
}
