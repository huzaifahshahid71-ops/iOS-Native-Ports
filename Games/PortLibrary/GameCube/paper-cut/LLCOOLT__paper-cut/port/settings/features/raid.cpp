// The raid boss (port/include/port/raid.h, port/src/aurora/raid_aurora.c, docs/RAID.md): the Modes
// tab's section (this week's raid, its start offline, the last result and the week's board on the
// relay), the Start menu's form (Modes: start it, the week's raid on a page of its own), and the
// fight's state over the picture. Everything here only reads the raid; the start from the Start menu
// is in the game's frame (the same in every game online), the page's only off a session.
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/detach.h"
#include "port/companion_menu.h"
#include "port/http.h"
#include "port/hub.h"
#include "port/layout.h"
#include "port/overlay_place.h"
#include "port/mod_host.h"
#include "port/mode_hud.h"
#include "port/pause_forms.h"
#include "port/raid.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versions.h"
#include "../settings_ui.h"
#include "../relay_util.h"

#include <imgui.h>

#include <algorithm>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using portui::hint;

namespace {

constexpr const char* kTab = "Modes";

// the phases, as the HUD and the page name them (English; translated as shown)
constexpr const char* kPhaseName[PORT_RAID_PHASES] = {"Phase 1: the warm-up", "Phase 2: the shell",
                                                      "Phase 3: the fury", "Phase 4: the last stand"};

std::string weekText(int week) {
  char text[16];
  portRaidWeekText(week, text, sizeof(text));
  return text;
}

std::string clock(unsigned frames) {
  const unsigned s = frames / 60;
  char text[32];
  std::snprintf(text, sizeof(text), "%u:%02u", s / 60, s % 60);
  return text;
}

// --- the relay's board for a week ----------------------------------------------------------

struct Entry {
  int turns = 0;
  unsigned frames = 0;
  int players = 0;
  std::string name;
};

struct RaidShared {
  std::mutex lock;
  std::vector<Entry> board;
  std::string boardError;
  std::string message;
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
RaidShared& sRaidShared = *new RaidShared;
std::mutex& sLock = sRaidShared.lock;
std::vector<Entry>& sBoard = sRaidShared.board;
std::string& sBoardError = sRaidShared.boardError;
int sBoardWeek = -1, sBoardBoss = -1, sBoardClears = 0, sYourRank = 0;
bool sBusy = false;
unsigned sSentSerial = 0;
char sName[32];
bool sNameRead = false;
std::string& sMessage = sRaidShared.message;

std::string namePath() { return std::string(portSettingsUserPath()) + "/raid_name.txt"; }

void readName() {
  if (sNameRead) {
    return;
  }
  sNameRead = true;
  if (FILE* f = portFopen(namePath().c_str(), "r")) {
    if (std::fgets(sName, sizeof(sName), f) != nullptr) {
      sName[std::strcspn(sName, "\r\n")] = '\0';
    }
    std::fclose(f);
  }
}

void saveName() {
  if (FILE* f = portFileWriteOpen(namePath().c_str(), "w")) {
    std::fprintf(f, "%s\n", sName);
    portFileWriteClose(f, namePath().c_str()); // (whole or not at all: a full disk keeps the old file)
  }
}

using portrelay::relayBase;

using portrelay::percent;

using portrelay::unpercent;

// "raid <WEEK> <BOSS> <CLEARS> [<YOUR RANK>]", then "<rank> <turns> <frames> <players> <name> <game>" lines
void fetchBoard(std::string url) {
  std::vector<uint8_t> body;
  std::string error;
  const bool ok = port_http::fetch(url, body, 64 * 1024, error);
  std::lock_guard<std::mutex> lock(sLock);
  sBusy = false;
  if (!ok) {
    sBoardError = error;
    return;
  }
  const std::string text(body.begin(), body.end());
  std::vector<Entry> got;
  int week = -1, boss = -1, clears = 0, rank = 0;
  bool header = false;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    const std::string line = text.substr(at, end - at);
    at = end + 1;
    char name[160] = "", game[16] = "";
    int r = 0, turns = 0, players = 0;
    unsigned frames = 0;
    if (std::sscanf(line.c_str(), "raid %d %d %d %d", &week, &boss, &clears, &rank) >= 3) {
      header = true;
    } else if (std::sscanf(line.c_str(), "%d %d %u %d %159s %15s", &r, &turns, &frames, &players, name, game) >= 5) {
      got.push_back({turns, frames, players, unpercent(name)});
    }
  }
  if (!header) {
    sBoardError = "The board's answer wasn't understood.";
    return;
  }
  sBoard = got;
  sBoardWeek = week;
  sBoardBoss = boss;
  sBoardClears = clears;
  sYourRank = rank;
  sBoardError.clear();
}

// the clear's names: the session's players (online), else the name typed here
std::string partyName(const PortRaidResult* r) {
  std::string names;
  for (int i = 0; i < PORT_RAID_NAMES; i++) {
    if (r->names[i][0] != '\0') {
      names += (names.empty() ? "" : " & ") + std::string(r->names[i]);
    }
  }
  return names.empty() ? std::string(sName) : names;
}

void askBoard(int week, const PortRaidResult* send) {
  std::lock_guard<std::mutex> lock(sLock);
  if (sBusy) {
    return;
  }
  const std::string base = relayBase();
  if (base.empty()) {
    sBoardError = "This build has no relay.";
    return;
  }
  std::string url = base + "/raid/" + std::to_string(week);
  if (send != nullptr) {
    char game[8];
    std::snprintf(game, sizeof(game), "%.6s", portVersionSelf()->id);
    url += "?name=" + percent(partyName(send)) + "&boss=" + std::to_string(send->boss) +
           "&turns=" + std::to_string(send->turns) + "&frames=" + std::to_string(send->frames) +
           "&players=" + std::to_string(send->players) + "&game=" + game + "&v=" + PORT_VERSION;
    sSentSerial = send->serial;
  }
  sBusy = true;
  portDetach(fetchBoard, url);
}

// --- Showdown's lobby list (raid.h portRaidLobbyFetch): the relay's /rooms under this week's tag ------------

std::mutex sLobbyLock;
int sLobbyFetch = 0; // 0 none or not yet, 1 answered, -1 failed
std::string sLobbyText;

void fetchLobbies(std::string url) {
  std::vector<uint8_t> body;
  std::string error;
  const bool ok = port_http::fetch(url, body, 16 * 1024, error);
  std::lock_guard<std::mutex> lock(sLobbyLock);
  sLobbyText.assign(body.begin(), body.end());
  sLobbyFetch = ok && sLobbyText.compare(0, 6, "rooms ") == 0 ? 1 : -1;
}

} // namespace

extern "C" void portRaidLobbyFetch(const char* version) {
  const std::string base = relayBase();
  {
    std::lock_guard<std::mutex> lock(sLobbyLock);
    sLobbyText.clear();
    sLobbyFetch = base.empty() ? -1 : 0;
  }
  if (base.empty() || version == nullptr) {
    return;
  }
  char game[8];
  std::snprintf(game, sizeof(game), "%.6s", portVersionSelf()->id);
  portDetach(fetchLobbies, base + "/rooms?game=" + game + "&v=" + percent(version));
}

extern "C" int portRaidLobbyFetched(char* out, int cap) {
  std::lock_guard<std::mutex> lock(sLobbyLock);
  if (sLobbyFetch != 0 && out != nullptr && cap > 0) {
    std::snprintf(out, static_cast<size_t>(cap), "%s", sLobbyText.c_str());
  }
  const int was = sLobbyFetch;
  if (was != 0) {
    sLobbyFetch = 0; // (taken: the next ask starts again)
  }
  return was;
}

namespace {

// --- the page ----------------------------------------------------------------------------------

void weekLines(int week) {
  int a = 0, b = 0;
  const int boss = portRaidOfWeek(week, &a, &b);
  ImGui::Text(portTr("This week (from %s, UTC): %s"), weekText(week).c_str(), portTr(portRaidBossName(boss)));
  ImGui::BulletText(portTr("HP: %d with two players, %d with three, %d with four"), portRaidHp(boss, 2),
                    portRaidHp(boss, 3), portRaidHp(boss, 4));
  ImGui::BulletText(portTr("The shell's attacks borrow %s"), portTr(portRaidBorrowName(a)));
  ImGui::BulletText(portTr("The last stand's borrow %s and %s"), portTr(portRaidBorrowName(a)),
                    portTr(portRaidBorrowName(b)));
  int na = 0, nb = 0;
  const int next = portRaidOfWeek(week + 1, &na, &nb);
  ImGui::TextDisabled(portTr("Next week: %s"), portTr(portRaidBossName(next)));
}

void section(int inGame) {
  readName();
  const int week = portRaidWeek();
  if (portRaidV2On()) {
    // Showdown: its lobbies are the Start menu's (Modes, Party games, Raid boss); this page says the week's show
    ImGui::TextWrapped("%s", portTr("Showdown: one of the game's bosses in three acts, for one to four players. "
                                    "Its box shows its next attack each turn; Stylish moves, guards and duo moves "
                                    "fill the applause meter for a standing ovation. Open a lobby anyone can join, "
                                    "or play with friends or alone, from the Start menu: Modes, Party games, Raid "
                                    "boss. A new boss every Monday (UTC)."));
    int a = 0, b = 0;
    const int boss = portRaidOfWeek(week, &a, &b);
    ImGui::Text(portTr("This week (from %s, UTC): %s"), weekText(week).c_str(), portTr(portRaidBossName(boss)));
    ImGui::BulletText(portTr("HP: %d alone, %d with two, %d with three, %d with four"), portRaidHpV2(boss, 1),
                      portRaidHpV2(boss, 2), portRaidHpV2(boss, 3), portRaidHpV2(boss, 4));
    ImGui::BulletText(portTr("Its cues borrow %s and %s"), portTr(portRaidBorrowName(a)),
                      portTr(portRaidBorrowName(b)));
    ImGui::BulletText(portTr("Par: %d turns for three stars"), portRaidParV2());
    int na = 0, nb = 0;
    ImGui::TextDisabled(portTr("Next week: %s"), portTr(portRaidBossName(portRaidOfWeek(week + 1, &na, &nb))));
  } else {
  ImGui::TextWrapped("%s", portTr("A boss of the game's own, much stronger, for a full party: two to four players "
                                  "online, with controllers on this computer, or with Brothers mode's Luigi. Four "
                                  "phases: a duo move breaks its shell, everyone's Superguards stop its fury, and "
                                  "its attacks borrow other bosses'. A new boss every Monday (UTC), the same for "
                                  "everyone."));
  weekLines(week);
  }
  hint("Mario's side is lent the boss rush's late-game loadout for the fight (level 30, every partner "
       "upgraded); your badges stay as they are. Win or lose, Mario is back where he was.");
  const PortRaidStatus* st = portRaidStatus();
  ImGui::BeginDisabled(!inGame || st->active);
  static bool sRefused; // (the answer in orange: a refusal, said at once, never only a log line)
  if (ImGui::Button(portTrLabel("Start this week's raid##raid"))) {
    if (const char* why = portRaidRefusal()) {
      sMessage = portTr(why);
      sRefused = true;
    } else {
      portRaidAsk();
      sMessage = portTr("The raid begins once this page is closed (with two players or more).");
      sRefused = false;
    }
  }
  ImGui::EndDisabled();
  if (!inGame) {
    hint("Start it while a file is in play.");
  }
  if (const char* late = portRaidAskRefusal()) { // (asked, then refused in the game's frame: things changed)
    sMessage = portTr(late);
    sRefused = true;
  }
  if (!sMessage.empty()) {
    if (sRefused) {
      ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.6f, 0.3f, 1.0f));
    }
    ImGui::TextWrapped("%s", sMessage.c_str());
    if (sRefused) {
      ImGui::PopStyleColor();
    }
  }

  const PortRaidResult* last = portRaidLast();
  if (last->result != 0) {
    ImGui::Separator();
    if (last->result == 1) {
      ImGui::Text(portTr("Last raid: %s beaten in %d turns (%s), %d players"), portTr(portRaidBossName(last->boss)),
                  last->turns, clock(last->frames).c_str(), last->players);
      if (last->names[0][0] != '\0') { // (an online raid's players)
        ImGui::TextDisabled("%s", partyName(last).c_str());
      } else {
        ImGui::SetNextItemWidth(ImGui::GetFontSize() * 10.0f);
        if (ImGui::InputTextWithHint(portTrLabel("##raidname"), portTr("Your party's name"), sName, sizeof(sName))) {
          saveName();
        }
        ImGui::SameLine();
      }
      bool busy;
      {
        std::lock_guard<std::mutex> lock(sLock);
        busy = sBusy;
      }
      ImGui::BeginDisabled(busy || sSentSerial == last->serial || partyName(last).empty() ||
                           last->week < week - 1);
      if (ImGui::Button(portTrLabel("Send our clear##raid"))) {
        askBoard(last->week, last);
      }
      ImGui::EndDisabled();
    } else {
      ImGui::Text(portTr("Last raid: %s, not beaten (it ended in phase %d)"), portTr(portRaidBossName(last->boss)),
                  last->phase);
    }
  }

  portui::dottedHeading(portTr("This week's board"));
  bool busy;
  {
    std::lock_guard<std::mutex> lock(sLock);
    busy = sBusy;
  }
  ImGui::BeginDisabled(busy);
  if (ImGui::Button(portTrLabel("Show the board##raid"))) {
    askBoard(week, nullptr);
  }
  ImGui::EndDisabled();
  std::lock_guard<std::mutex> lock(sLock);
  if (!sBoardError.empty()) {
    ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.3f, 1.0f), "%s", portTr(sBoardError.c_str()));
  }
  if (sBoardWeek >= 0) {
    ImGui::Text(portTr("Week of %s: %d parties cleared it"), weekText(sBoardWeek).c_str(), sBoardClears);
    if (sYourRank > 0) {
      ImGui::SameLine();
      ImGui::Text(portTr("(you: #%d)"), sYourRank);
    }
    if (sBoardWeek == week && sBoardBoss >= 0 && sBoardBoss != portRaidOfWeek(week, nullptr, nullptr)) {
      ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.3f, 1.0f), "%s",
                         portTr("The relay has another boss this week: is this computer's date right?"));
    }
    for (size_t i = 0; i < sBoard.size(); i++) {
      ImGui::Text(portTr("%2d. %d turns  %s  %dP  %s"), static_cast<int>(i + 1), sBoard[i].turns,
                  clock(sBoard[i].frames).c_str(), sBoard[i].players, sBoard[i].name.c_str());
    }
  }
}

// --- the Start menu: start it, and the week's raid on a page ------------------------------------

int infoLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0, a = 0, b = 0;
  const int week = portRaidWeek();
  const int boss = portRaidOfWeek(week, &a, &b);
  auto line = [&](const std::string& text) {
    if (n < max) {
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", text.c_str());
    }
  };
  char text[PORT_PAUSE_LINE];
  std::snprintf(text, sizeof(text), portTrGame("From %s: %s"), weekText(week).c_str(),
                portTrGame(portRaidBossName(boss)));
  line(text);
  if (portRaidV2On()) {
    std::snprintf(text, sizeof(text), portTrGame("HP: %d alone to %d with four. Par: %d turns."),
                  portRaidHpV2(boss, 1), portRaidHpV2(boss, 4), portRaidParV2());
    line(text);
    line(portTrGame("Three acts. Its box shows its next attack:"));
    std::snprintf(text, sizeof(text), portTrGame("   %s, %s, heavy hits."), portTrGame(portRaidBorrowName(a)),
                  portTrGame(portRaidBorrowName(b)));
    line(text);
    line(portTrGame("Stylish moves, guards and duo moves fill"));
    line(portTrGame("   the applause: a standing ovation dazes it,"));
    line(portTrGame("   pays Star Power and throws a Life Shroom."));
    line(portTrGame("A lobby starts in 90 s, or once four are in."));
    return n;
  }
  std::snprintf(text, sizeof(text), portTrGame("HP: %d (two players) to %d (four)"), portRaidHp(boss, 2),
                portRaidHp(boss, 4));
  line(text);
  line(portTrGame("1: the boss as it fights, stronger."));
  std::snprintf(text, sizeof(text), portTrGame("2: a shell (1 damage) a duo move breaks; %s."),
                portTrGame(portRaidBorrowName(a)));
  line(text);
  line(portTrGame("3: fury: piercing hits; half damage until"));
  line(portTrGame("   everyone has Superguarded once."));
  std::snprintf(text, sizeof(text), portTrGame("4: %s and %s; duo moves x2."), portTrGame(portRaidBorrowName(a)),
                portTrGame(portRaidBorrowName(b)));
  line(text);
  return n;
}

const PortPauseInfo kInfo = {"This week's raid", infoLines, nullptr, nullptr, nullptr, nullptr, 0};

enum {
  kRowStart = 0,
  kRowInfo = 1,
  // Showdown's
  kRowQuick = 10,
  kRowOpen = 11,
  kRowFriends = 12,
  kRowWatch = 13,
  kRowSolo = 14,
  kRowStartNow = 15,
  kRowLeave = 16,
  kRowWait = 17,
  kRowRefresh = 18,
  kRowPast = 19, // a past week's boss, refought here
  kRowBoard = 100, // + the board's entry
};

// the past boss row (the reachability sweep, 11-20: "Every Boss in Turn" and the Raid rank need all six bosses beaten,
// one a week, a week missed missed for good): any of them again, here (portRaidStartBoss: not online). Its boss: the
// one picked by left and right, this week's at first
int sPastBoss = -1;

int pastBoss() {
  const int count = portRaidBossCount();
  const int now = portRaidOfWeek(portRaidWeek(), nullptr, nullptr);
  return sPastBoss >= 0 && sPastBoss < count ? sPastBoss : now;
}

PortPauseRow pastRow(unsigned dim) {
  PortPauseRow r = portPauseRow("Fight a past boss", "Any of the six bosses again, here and offline, with this "
                                "week's rules: left and right pick the boss, it begins once the menu is closed. "
                                "A win counts for every boss beaten.", nullptr, kRowPast,
                                dim | (portStateSyncLinked() ? PORT_PAUSE_ROW_DIM : 0));
  std::snprintf(r.value, sizeof(r.value), "%s", portTrGame(portRaidBossName(pastBoss())));
  return r;
}

const char* pastAct(int dir) {
  const int count = portRaidBossCount();
  if (dir != 0) {
    sPastBoss = (pastBoss() + (dir > 0 ? 1 : count - 1)) % count;
    return nullptr;
  }
  const char* why = nullptr;
  return portRaidStartBoss(pastBoss(), &why) ? "The raid begins once the menu is closed." : why;
}

// Showdown's rows: out of a lobby, the ways in (quick join first: online is the main way to play); in one, its
// clock and players, start now (the host), leave
int formRowsV2(PortPauseRow* out, int max) {
  const PortRaidLobby* lb = portRaidLobby();
  const PortRaidStatus* st = portRaidStatus();
  const unsigned dim = st->active ? PORT_PAUSE_ROW_DIM : 0;
  int n = 0;
  auto add = [&](const PortPauseRow& r) {
    if (n < max) {
      out[n++] = r;
    }
  };
  if (lb->state == PORT_RAID_LOBBY_SEARCHING) {
    add(portPauseRow("Looking for a lobby", "This week's open lobbies are being asked for.", nullptr, kRowWait,
                     PORT_PAUSE_ROW_DIM));
  } else if (lb->state != PORT_RAID_LOBBY_OFF) {
    PortPauseRow r;
    if (lb->host) {
      r = portPauseRow(lb->state == PORT_RAID_LOBBY_DONE ? "Start again" : "Start now",
                       "Start the raid with everyone in the lobby now (alone, it is a solo raid).", nullptr,
                       kRowStartNow, dim);
    } else {
      r = portPauseRow(lb->watch ? "Watching" : "Waiting for the host",
                       "The host's game starts the raid: when four are in, when they say, or when its clock runs out.",
                       nullptr, kRowWait, PORT_PAUSE_ROW_DIM);
    }
    if (lb->secondsLeft >= 0 && lb->state == PORT_RAID_LOBBY_OPEN) {
      std::snprintf(r.value, sizeof(r.value), "%d:%02d  %d/4", lb->secondsLeft / 60, lb->secondsLeft % 60,
                    lb->players);
    } else {
      std::snprintf(r.value, sizeof(r.value), "%d/4", lb->players);
    }
    add(r);
    PortPauseRow leave = portPauseRow("Leave the lobby", lb->listed ? "Leave this raid lobby (the host's leaving passes it on)."
                                                                    : "Leave this lobby. Friends join it by its code from the Multiplayer tab.",
                                      nullptr, kRowLeave, 0);
    std::snprintf(leave.value, sizeof(leave.value), "%s", lb->code);
    add(leave);
  } else {
    // the raid board: this week's open lobbies (in a hub, first: it is the hub's board)
    auto board = [&]() {
      const int count = portRaidBoardCount();
      for (int i = 0; i < count; i++) {
        const PortRaidBoardEntry* e = portRaidBoardAt(i);
        if (e == nullptr) {
          continue;
        }
        PortPauseRow r = portPauseRow(nullptr, e->players < e->max ? "Join this lobby."
                                                                  : "This lobby is full: watch its raid.",
                                      nullptr, kRowBoard + i, dim);
        // (the host's name, UTF-8 from the relay: in the game's font's encoding)
        portTextForGame(e->name[0] != '\0' ? e->name : "Raid", r.text, sizeof(r.text));
        std::snprintf(r.value, sizeof(r.value), "%d/%d", e->players, e->max);
        add(r);
      }
      PortPauseRow ref = portPauseRow("Refresh the board", "Ask again for this week's open raid lobbies.", nullptr,
                                      kRowRefresh, 0);
      if (count >= 0) {
        std::snprintf(ref.value, sizeof(ref.value), portTrGame("%d open"), count);
      }
      add(ref);
    };
    const bool inHub = portHubState() == PORT_HUB_IN;
    if (inHub) {
      board();
    }
    PortPauseRow q = portPauseRow("Quick join", "Join this week's open raid lobby with room for you; if none is open, "
                                  "yours opens for others to find.", nullptr, kRowQuick, dim);
    std::snprintf(q.value, sizeof(q.value), "%s",
                  portTrGame(portRaidBossName(portRaidOfWeek(portRaidWeek(), nullptr, nullptr))));
    add(q);
    add(portPauseRow("Open a lobby", "Open this week's raid to anyone online: it starts in 90 s, once four are in, "
                     "or when you say.", nullptr, kRowOpen, dim));
    add(portPauseRow("Friends only", "A lobby that isn't listed: friends join it by its code from the Multiplayer "
                     "tab.", nullptr, kRowFriends, dim));
    add(portPauseRow("Watch a raid", "Watch an open lobby's raid as a spectator.", nullptr, kRowWatch, dim));
    add(portPauseRow("Play here", "Alone, or with the players on this computer and Brothers mode's Luigi: it begins "
                     "once the menu is closed.", nullptr, kRowSolo, dim));
    add(pastRow(dim));
    if (!inHub) {
      board();
    }
  }
  add(portPauseRow("This week's raid", "The boss, its acts and its cues.", nullptr, kRowInfo));
  return n;
}

const char* formActV2(int id) {
  const char* why = nullptr;
  switch (id) {
    case kRowQuick:
      return portRaidLobbyQuick(0, &why) ? "Looking for this week's lobbies..." : why;
    case kRowWatch:
      return portRaidLobbyQuick(1, &why) ? "Looking for a raid to watch..." : why;
    case kRowOpen:
      return portRaidLobbyOpen(1, &why) ? "Your lobby is open: the raid starts in 90 s, or once four are in." : why;
    case kRowFriends:
      return portRaidLobbyOpen(0, &why) ? "Friends only: they join with the code beside Leave the lobby." : why;
    case kRowStartNow:
      portRaidLobbyStartNow();
      return "The raid begins once the menu is closed.";
    case kRowLeave:
      portRaidLobbyLeave();
      return "You left the lobby.";
    case kRowSolo:
      return portRaidStart(&why) ? "The raid begins once the menu is closed." : why;
    case kRowRefresh:
      return portRaidBoardRefresh(&why) ? "Asking for this week's lobbies..." : why;
    default:
      break;
  }
  if (id >= kRowBoard && id < kRowBoard + PORT_RAID_BOARD_MAX) {
    const PortRaidBoardEntry* e = portRaidBoardAt(id - kRowBoard);
    if (e == nullptr) {
      return "That lobby is gone: refresh the board.";
    }
    return portRaidLobbyJoin(e->code, e->players >= e->max, &why) ? "Joining the lobby..." : why;
  }
  return nullptr;
}

int formRows(PortPauseRow* out, int max) {
  if (max < 2) {
    return 0;
  }
  if (portRaidV2On()) {
    return formRowsV2(out, max);
  }
  const PortRaidStatus* st = portRaidStatus();
  PortPauseRow r = portPauseRow("Raid boss", "This week's raid for two to four players: it begins once the menu "
                                "is closed. Win or lose, Mario is back here after.",
                                nullptr, kRowStart, st->active ? PORT_PAUSE_ROW_DIM : 0);
  std::snprintf(r.value, sizeof(r.value), "%s", portTrGame(portRaidBossName(portRaidOfWeek(portRaidWeek(), nullptr,
                                                                                           nullptr))));
  out[0] = r;
  out[1] = portPauseRow("This week's raid", "The boss, its phases and what they borrow.", nullptr, kRowInfo);
  if (max < 3) {
    return 2;
  }
  out[2] = pastRow(st->active ? PORT_PAUSE_ROW_DIM : 0u);
  return 3;
}

const char* formAct(int id, int dir) {
  if (id == kRowPast && !gPortCompanionMenu) {
    return pastAct(dir);
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowInfo) {
    portPauseInfoOpen(&kInfo);
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (portRaidV2On()) {
    return formActV2(id);
  }
  const char* why = nullptr;
  return portRaidStart(&why) ? "The raid begins once the menu is closed." : why;
}

const PortPauseForm kForm = {kTab, "Raid boss", formRows, formAct};

// --- over the picture, during a raid -------------------------------------------------------------

// Showdown's acts, as the HUD and the page name them
constexpr const char* kActName[PORT_RAID_ACTS] = {"Act I: the opening number", "Act II: the twist",
                                                  "Act III: the finale"};

// the boss's next attack, as its box says it (the telegraph): what it is and what answers it
std::string cueText(const PortRaidStatus* st) {
  char text[200] = "";
  switch (st->cue) {
    case PORT_RAID_CUE_HEAVY:
      std::snprintf(text, sizeof(text), "%s", portTr("Next: a heavy hit. Superguard it!"));
      break;
    case PORT_RAID_CUE_BORROW_A:
    case PORT_RAID_CUE_BORROW_B:
      std::snprintf(text, sizeof(text), portTr("Next: %s. Guard it!"),
                    portTr(portRaidBorrowName(st->cue == PORT_RAID_CUE_BORROW_A ? st->borrowA : st->borrowB)));
      break;
    case PORT_RAID_CUE_PIERCE:
      std::snprintf(text, sizeof(text), "%s", portTr("Next: it pierces defence. Guard it!"));
      break;
    case PORT_RAID_CUE_WINDED:
      std::snprintf(text, sizeof(text), "%s", portTr("Next: it's winded. Set up!"));
      break;
    case PORT_RAID_CUE_COMBO:
      std::snprintf(text, sizeof(text), portTr("Next: %s and %s at once!"), portTr(portRaidBorrowName(st->borrowA)),
                    portTr(portRaidBorrowName(st->borrowB)));
      break;
  }
  return text;
}

// Showdown's box: the boss and its HP, the bar in three acts, the act, the cue, the applause meter; banners for a
// new act and a standing ovation. (The same place and size as the old raid's box: its captures at 4:3 to 21:9 and on
// phones hold; every row is one short line.)
void frameV2(const PortRaidStatus* st, const char* title, const char* hp, unsigned tick, unsigned& bannerUntil) {
  static int sShownOvations = 0;
  static unsigned sOvationUntil = 0;
  if (st->ovations < sShownOvations) {
    sShownOvations = 0; // (a new fight)
  }
  if (st->ovations > sShownOvations) {
    sShownOvations = st->ovations;
    sOvationUntil = tick + 150;
  }
  const int act = std::max(1, std::min(PORT_RAID_ACTS, st->phase));
  const float f = std::max(0.0f, std::min(1.0f, float(st->hp) / float(st->maxHp)));
  portModeHudBox(PORT_MODE_HUD_BOTTOM, 300.0f);
  portModeHudRow(title, PORT_MODE_HUD_INK, hp, PORT_MODE_HUD_INK, PORT_MODE_HUD_NORMAL);
  portModeHudBar(f, 1, PORT_RAID_ACTS);
  char meter[96];
  if (st->ovation) {
    std::snprintf(meter, sizeof(meter), "%s", portTr("Standing ovation!"));
  } else {
    std::snprintf(meter, sizeof(meter), portTr("Applause %d/%d"), st->applause, st->applauseNeed);
  }
  portModeHudRow(portTr(kActName[act - 1]), PORT_MODE_HUD_INK, meter,
                 st->ovation ? PORT_MODE_HUD_GOOD : PORT_MODE_HUD_DIM, PORT_MODE_HUD_NORMAL);
  const std::string cue = st->ovation ? std::string(portTr("It's dazed: hit it hard!")) : cueText(st);
  if (!cue.empty()) {
    portModeHudRow(cue.c_str(), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  if (st->turns > st->par && st->par > 0) {
    char late[96];
    std::snprintf(late, sizeof(late), portTr("Turn %d (par %d): the crowd grows restless"), st->turns, st->par);
    portModeHudRow(late, PORT_MODE_HUD_BAD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  if (tick < sOvationUntil) {
    portModeHudBox(PORT_MODE_HUD_BOTTOM, 0.0f);
    portModeHudRow(portTr("Standing ovation!"), PORT_MODE_HUD_GOOD, nullptr, 0, PORT_MODE_HUD_BIG);
  } else if (tick < bannerUntil && st->phase > 1) {
    portModeHudBox(PORT_MODE_HUD_BOTTOM, 0.0f);
    portModeHudRow(portTr(kActName[act - 1]), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_BIG);
  }
}

void frame(void*) {
  const PortRaidStatus* st = portRaidStatus();
  static int sShownPhase;
  static unsigned sBannerUntil;
  static unsigned sTick;
  sTick++;
  if (!st->active && portRaidV2On() && portHubState() == PORT_HUB_IN && !portOverlayStepAside()) {
    // in a hub: its raid board, at the right as the modes' boxes (what is open this week, and where it is)
    const int count = portRaidBoardCount();
    char line[96];
    if (count >= 0) {
      std::snprintf(line, sizeof(line), portTr("%d open this week"), count);
    } else {
      std::snprintf(line, sizeof(line), "%s", portTr("Asking for lobbies..."));
    }
    portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
    portModeHudRow(portTr("Raid board"), PORT_MODE_HUD_INK, line, PORT_MODE_HUD_GOOD, PORT_MODE_HUD_NORMAL);
    portModeHudRow(portTr("Start menu: Modes, Party games, Raid boss"), PORT_MODE_HUD_DIM, nullptr, 0,
                   PORT_MODE_HUD_SMALL);
  }
  if (const PortRaidLobby* lb = portRaidLobby();
      !st->active && (lb->state == PORT_RAID_LOBBY_OPEN || lb->state == PORT_RAID_LOBBY_SEARCHING) &&
      !portOverlayStepAside()) {
    // in a lobby, before its raid: its clock and players at the right, so nobody needs the menu to see them
    char right[48] = "";
    if (lb->state == PORT_RAID_LOBBY_SEARCHING) {
      std::snprintf(right, sizeof(right), "%s", portTr("Asking for lobbies..."));
    } else if (lb->secondsLeft >= 0) {
      std::snprintf(right, sizeof(right), "%d:%02d  %d/4", lb->secondsLeft / 60, lb->secondsLeft % 60, lb->players);
    } else {
      std::snprintf(right, sizeof(right), "%d/4", lb->players);
    }
    portModeHudBox(PORT_MODE_HUD_RIGHT, 0.0f);
    portModeHudRow(portTr(lb->watch ? "Raid: watching" : "Raid lobby"), PORT_MODE_HUD_INK, right, PORT_MODE_HUD_GOOD,
                   PORT_MODE_HUD_NORMAL);
    if (lb->code[0] != '\0' && !lb->listed) {
      char code[64];
      std::snprintf(code, sizeof(code), portTr("Friends join with %s"), lb->code);
      portModeHudRow(code, PORT_MODE_HUD_DIM, nullptr, 0, PORT_MODE_HUD_SMALL);
    }
  }
  if (!st->active || !st->inFight || st->maxHp <= 0) {
    sShownPhase = 0;
    // the raid's end: the result card every mode shows (port/mode_hud.h), back on the field. The raid had none
    // over the picture: its result was on the settings page alone
    if (const PortRaidResult* last = portRaidLast(); last->result != 0 && !portOverlayStepAside()) {
      const char* boss = portTr(portRaidBossName(last->boss)); // (UTF-8: portUiGameFormat makes the line the game's)
      if (last->v2) {
        return; // (Showdown's end is the shared results screen: raid_aurora.c showResultsV2)
      }
      portModeHudResult("raid-result", last->serial,
                        last->result == 1 ?portUiGameFormat("Raid won: %s beaten in %d turns (%s)", boss, last->turns,
                                                             clock(last->frames).c_str())
                                          : portUiGameFormat("Raid over: %s not beaten (it ended in phase %d)", boss,
                                                             last->phase));
    }
    return;
  }
  if (st->phase != sShownPhase) {
    sShownPhase = st->phase;
    sBannerUntil = sTick + 180;
  }
  // The box at the top right, in the game's look (port/mode_hud.h: its frame and font, ink on white): the boss
  // and its HP, a bar with the phases' lines, the phase and what to do now. It stays put under the room the
  // status bar's rows take open (it used to follow the bar's slide and pop between two heights) and comes in
  // with the battle's bar, never over the curtain before it. At the right, not the middle: the left half is the
  // players' (the command ring round Mario's head, the action commands' gauge and button at the top left).
  if (portOverlayStepAside()) { // (a speech bubble up: not over its words)
    return;
  }
  char title[128];
  std::snprintf(title, sizeof(title), portTr("Raid: %s"), portTr(portRaidBossName(st->boss)));
  char hp[32];
  std::snprintf(hp, sizeof(hp), "%d / %d", st->hp, st->maxHp);
  if (st->v2) {
    frameV2(st, title, hp, sTick, sBannerUntil);
    return;
  }
  char what[160] = "";
  switch (st->phase) {
    case 2:
      if (!st->gateOpen) {
        std::snprintf(what, sizeof(what), "%s", portTr("Its shell takes 1 damage a hit: break it with a duo move."));
      }
      break;
    case 3:
      if (!st->gateOpen) {
        std::snprintf(what, sizeof(what), portTr("Superguard its fury, everyone: %d of %d"), st->guards,
                      st->guardsNeeded);
      } else {
        std::snprintf(what, sizeof(what), "%s", portTr("Staggered: hit it hard!"));
      }
      break;
    case 4:
      std::snprintf(what, sizeof(what), "%s", portTr("Duo moves do double damage."));
      break;
  }
  const float f = std::max(0.0f, std::min(1.0f, float(st->hp) / float(st->maxHp)));
  // low in the middle, over the audience: the boss fills the right to the top (Gloomtail), and the left under the
  // HP rows is Mario's command ring and his jump's A prompt
  portModeHudBox(PORT_MODE_HUD_BOTTOM, 300.0f);
  // (the title in ink, as every mode's first row: the heading's grey read as a row that can't be chosen)
  portModeHudRow(title, PORT_MODE_HUD_INK, hp, PORT_MODE_HUD_INK, PORT_MODE_HUD_NORMAL);
  portModeHudBar(f, st->gateOpen, PORT_RAID_PHASES);
  // (the phase at the line's size: small, it read about 6 pixels tall in a 640x480 picture)
  portModeHudRow(portTr(kPhaseName[st->phase - 1]), PORT_MODE_HUD_INK, nullptr, 0, PORT_MODE_HUD_NORMAL);
  if (what[0] != '\0') { // (its own row: a long hint beside the phase's name ran past the box)
    portModeHudRow(what, PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_SMALL);
  }
  // a new phase: its name large for three seconds, above the bar's box
  if (sTick < sBannerUntil && st->phase > 1) {
    portModeHudBox(PORT_MODE_HUD_BOTTOM, 0.0f);
    portModeHudRow(portTr(kPhaseName[st->phase - 1]), PORT_MODE_HUD_GOLD, nullptr, 0, PORT_MODE_HUD_BIG);
  }
}

struct Register {
  Register() {
    portSettingsAddSection(kTab, "Raid boss", nullptr, PORT_SETTING_CHANGES_PLAY, section,
                           "raid boss weekly rotation party four players superguard duo moves phases board");
    portPauseAddForm(&kForm);
    portModHostAddDraw(frame, nullptr);
  }
} sRegister;

} // namespace
