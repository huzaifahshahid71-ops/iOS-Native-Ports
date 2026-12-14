// "This week": the modes that change with the date in one place, on the Modes tab (Every day) and in the Start
// menu's Settings tab: this week's raid boss (port/include/port/raid.h), today's daily seed (daily.cpp), today's
// battle puzzle (port/include/port/battlex.h) and today's roguelike run (port/include/port/rogue.h). Each with its
// Play (the same start as its own page's), your best, and its board's first entries where it has one (the relay's:
// the raid's week, the daily seed's day, the daily run's board). Offline, everything but the boards: the week's
// boss, the day's seed and rules, the puzzle and the run's code all come from the date.
//
// Your best: the puzzle's and the run's from their own records (puzzles.txt, the roguelike's history); the raid's
// and the daily seed's kept here as they end (<user>/this_week.txt: the week's fewest turns, the day's fastest).
// (No weekly rule set exists yet: a weekly one would go here as a fifth entry.)
#include "port/battlex.h"
#include "port/labs.h"
#include "port/boards.h"
#include "port/companion_menu.h"
#include "port/date_seed.h"
#include "port/detach.h"
#include "port/file_pc.h"
#include "port/file_write.h"
#include "port/http.h"
#include "port/party.h"
#include "port/playbill.h"
#include "port/progress_hub.h"
#include "port/pause_forms.h"
#include "port/raid.h"
#include "port/rogue.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/versions.h"
#include "../settings_ui.h"
#include "daily_board.h"
#include "../relay_util.h"

#include <imgui.h>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

using portui::hint;

namespace {

constexpr const char* kTab = "Modes";
constexpr const char* kSection = "This week";
constexpr const char* kSecondScreen = "Not on the second screen: use the game's Start menu.";
constexpr int kTop = 3; // a board's entries shown

// --- what each one is now -------------------------------------------------------------------

std::string mmss(unsigned frames) {
  const unsigned s = frames / 60;
  char text[32];
  if (s >= 3600) {
    std::snprintf(text, sizeof(text), "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
  } else {
    std::snprintf(text, sizeof(text), "%u:%02u", s / 60, s % 60);
  }
  return text;
}

std::string dateText(int date) {
  char text[16];
  std::snprintf(text, sizeof(text), "%04d-%02d-%02d", date / 10000, date / 100 % 100, date % 100);
  return text;
}

int raidBoss(int week) { return portRaidOfWeek(week, nullptr, nullptr); }

std::string rogueCode(unsigned day) {
  char code[16];
  portRogueDailyCode(day, code, sizeof(code));
  return code;
}

// --- your best: the raid's week and the daily seed's day, kept as they end ----------------------

struct Best {
  int raidWeek = -1, raidTurns = 0;
  unsigned raidFrames = 0;
  int dailyDate = 0;
  unsigned dailyFrames = 0;
  // the streak (the Journal's Progress book, port/include/port/progress_hub.h): days in a row one of the day's
  // challenges was started, one missed day a week forgiven (graceWeek: the week, day / 7, it was used in)
  unsigned streakDay = 0;
  int streakDays = 0, streakBest = 0, graceWeek = -1;
};

std::mutex sBestLock;
Best sBest;
bool sBestRead = false;

std::string bestPath() { return std::string(portSettingsUserPath()) + "/this_week.txt"; }

void readBest() {
  if (sBestRead) {
    return;
  }
  sBestRead = true;
  FILE* f = portFopen(bestPath().c_str(), "r");
  if (f == nullptr) {
    return;
  }
  char line[128];
  while (std::fgets(line, sizeof(line), f) != nullptr) {
    int a = 0, b = 0;
    unsigned c = 0;
    if (std::sscanf(line, "raid %d %d %u", &a, &b, &c) == 3) {
      sBest.raidWeek = a;
      sBest.raidTurns = b;
      sBest.raidFrames = c;
    } else if (std::sscanf(line, "daily %d %u", &a, &c) == 2) {
      sBest.dailyDate = a;
      sBest.dailyFrames = c;
    } else {
      unsigned day = 0;
      int days = 0, best = 0, grace = -1;
      if (std::sscanf(line, "streak %u %d %d %d", &day, &days, &best, &grace) == 4) {
        sBest.streakDay = day;
        sBest.streakDays = days;
        sBest.streakBest = best;
        sBest.graceWeek = grace;
      }
    }
  }
  std::fclose(f);
}

void writeBest() {
  if (FILE* f = portFileWriteOpen(bestPath().c_str(), "w")) { // (to .tmp, renamed over it once whole)
    std::fprintf(f, "# Paper Cut: This week's bests (Modes > This week)\n");
    if (sBest.raidWeek >= 0) {
      std::fprintf(f, "raid %d %d %u\n", sBest.raidWeek, sBest.raidTurns, sBest.raidFrames);
    }
    if (sBest.dailyDate != 0) {
      std::fprintf(f, "daily %d %u\n", sBest.dailyDate, sBest.dailyFrames);
    }
    if (sBest.streakDay != 0) {
      std::fprintf(f, "streak %u %d %d %d\n", sBest.streakDay, sBest.streakDays, sBest.streakBest, sBest.graceWeek);
    }
    portFileWriteClose(f, bestPath().c_str()); // (a full disk keeps the old file)
  }
}

// each presented frame: a raid won or a daily file's goal reached is kept when it beats this week's or day's
void watch(int) {
  static unsigned sRaidSerial;
  static unsigned sDailyDone;
  const PortRaidResult* r = portRaidLast();
  const int fileDate = portDailyFileDate();
  const unsigned done = fileDate != 0 ? portDailyDoneFrames() : 0;
  if ((r->result == 1 && r->serial != sRaidSerial) || (done != 0 && done != sDailyDone)) {
    std::lock_guard<std::mutex> lock(sBestLock);
    readBest();
    bool changed = false;
    if (r->result == 1 && r->serial != sRaidSerial) {
      if (r->week != sBest.raidWeek || r->turns < sBest.raidTurns ||
          (r->turns == sBest.raidTurns && r->frames < sBest.raidFrames)) {
        if (r->week >= sBest.raidWeek) {
          sBest.raidWeek = r->week;
          sBest.raidTurns = r->turns;
          sBest.raidFrames = r->frames;
          changed = true;
        }
      }
    }
    if (done != 0 && done != sDailyDone) {
      if (fileDate > sBest.dailyDate || (fileDate == sBest.dailyDate && done < sBest.dailyFrames)) {
        sBest.dailyDate = fileDate;
        sBest.dailyFrames = done;
        changed = true;
      }
    }
    if (changed) {
      writeBest();
      std::printf("[thisweek] best kept: raid week %d %d turns, daily %d %u frames\n", sBest.raidWeek,
                  sBest.raidTurns, sBest.dailyDate, sBest.dailyFrames);
      std::fflush(stdout);
    }
  }
  sRaidSerial = r->result == 1 ? r->serial : sRaidSerial;
  sDailyDone = done;
}

// your best as a short text (English pieces through tr: portTr for the page, portTrGame for the Start menu)
std::string raidBest(const char* (*tr)(const char*)) {
  std::lock_guard<std::mutex> lock(sBestLock);
  readBest();
  if (sBest.raidWeek != portRaidWeek()) {
    return tr("Not yet"); // (short: on its row's own line in the Start menu)
  }
  char text[64];
  std::snprintf(text, sizeof(text), tr("%d turns (%s)"), sBest.raidTurns, mmss(sBest.raidFrames).c_str());
  return text;
}

std::string dailyBest(const char* (*tr)(const char*)) {
  std::lock_guard<std::mutex> lock(sBestLock);
  readBest();
  if (sBest.dailyDate != portDailyToday()) {
    return tr("Not yet"); // (short: on its row's own line in the Start menu)
  }
  return mmss(sBest.dailyFrames);
}

std::string puzzleBest(const char* (*tr)(const char*)) {
  int turns = 0;
  if (!portPuzzleSolved(portPuzzleDaily(), &turns)) {
    return tr("Not solved yet today"); // (its own key: "Not solved yet" is the Trouble Center's jobs, plural)
  }
  char text[64];
  std::snprintf(text, sizeof(text), turns == 1 ? tr("Solved in 1 turn") : tr("Solved in %d turns"), turns);
  return text;
}

// today's puzzle at a glance: its track (the goal's kind), difficulty and par; and its goal
std::string puzzleFacts(const char* (*tr)(const char*)) {
  const PortPuzzleInfo* p = portPuzzleInfo(portPuzzleDaily());
  if (p == nullptr) {
    return "";
  }
  char text[160];
  std::snprintf(text, sizeof(text), tr("%s, difficulty %d of 5, par %d"), tr(portPuzzleTrackName(p->track)),
                p->difficulty, p->par);
  return text;
}

std::string puzzleGoal(const char* (*tr)(const char*)) {
  char text[256];
  portPuzzleGoalText(portPuzzleInfo(portPuzzleDaily()), tr, text, sizeof(text));
  return text;
}

// today's daily run's best in the history: a win, the fastest; else the deepest floor
std::string rogueBest(const char* (*tr)(const char*)) {
  const unsigned day = portDateDay();
  const unsigned seed = portRogueDailySeed(day);
  const int floors = portRogueFloorsOf(ROGUE_DAILY_FLOORS);
  bool any = false, won = false;
  int deepest = 0;
  unsigned long long fastest = 0;
  PortRogueRun run;
  for (int i = 0; i < portRogueHistoryCount() && portRogueHistoryGet(i, &run); i++) {
    if (run.day != day || run.seed != seed || run.difficulty != ROGUE_DAILY_DIFFICULTY || run.floors != floors) {
      continue;
    }
    any = true;
    if (run.result == ROGUE_WON && (!won || run.ms < fastest)) {
      won = true;
      fastest = run.ms;
    }
    deepest = run.reached > deepest ? run.reached : deepest;
  }
  if (!any) {
    return tr("Not played yet");
  }
  char text[64];
  if (won) {
    std::snprintf(text, sizeof(text), tr("Won in %s"), mmss(unsigned(fastest * 60 / 1000)).c_str());
  } else {
    std::snprintf(text, sizeof(text), tr("Floor %d of %d"), deepest, floors);
  }
  return text;
}

// --- the boards (the relay's), fetched together -------------------------------------------------

enum { kBoardRaid, kBoardDaily, kBoardRogue, kBoards };

struct Line {
  std::string name; // UTF-8, cleaned
  int turns = 0, players = 0, floor = 0; // the raid's turns and players; the run's floor (0: a time alone)
  unsigned frames = 0;
};

struct Board {
  bool asked = false, busy = false, failed = false;
  std::vector<Line> top;
  int count = 0; // its entries in all (cleared, finished), when it says
};

std::mutex sLock;
Board sBoards[kBoards];
bool sOffline = false; // no relay in this build

std::vector<std::string> lines(const std::vector<uint8_t>& body) {
  std::vector<std::string> out;
  std::string text(body.begin(), body.end());
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    out.push_back(text.substr(at, end - at));
    at = end + 1;
  }
  return out;
}

// a name from the relay: untrusted text, kept short and without the menus' markup
std::string cleanName(const std::string& in) {
  std::string out;
  for (char c : portrelay::unpercent(in)) {
    if (static_cast<unsigned char>(c) < 0x20 || c == '<' || c == '>' || c == '{' || c == '}') {
      continue;
    }
    out += c;
  }
  return out.substr(0, 24);
}

void fetch(int which, std::string url) {
  std::vector<uint8_t> body;
  std::string error;
  const bool ok = port_http::fetch(url, body, 64 * 1024, error);
  std::vector<Line> top;
  int count = 0;
  bool understood = false;
  if (ok) {
    for (const std::string& line : lines(body)) {
      char name[160] = "", game[16] = "", id[32] = "", date[16] = "";
      int a = 0, b = 0, c = 0, rank = 0, turns = 0, players = 0;
      unsigned frames = 0;
      unsigned long long ms = 0;
      if (which == kBoardRaid) {
        if (std::sscanf(line.c_str(), "raid %d %d %d", &a, &b, &c) == 3) {
          understood = true;
          count = c;
        } else if (std::sscanf(line.c_str(), "%d %d %u %d %159s %15s", &rank, &turns, &frames, &players, name,
                               game) >= 5 &&
                   int(top.size()) < kTop) {
          Line l;
          l.name = cleanName(name);
          l.turns = turns;
          l.players = players;
          l.frames = frames;
          top.push_back(l);
        }
      } else if (which == kBoardDaily) {
        if (std::sscanf(line.c_str(), "daily %d %d", &a, &c) == 2) {
          understood = true;
          count = c;
        } else if (std::sscanf(line.c_str(), "%d %llu %159s %15s", &rank, &ms, name, game) >= 3 &&
                   int(top.size()) < kTop) {
          Line l;
          l.name = cleanName(name);
          l.frames = unsigned(ms * 60 / 1000);
          top.push_back(l);
        }
      } else {
        if (line.compare(0, 6, "board ") == 0) {
          understood = true;
        } else if (understood &&
                   std::sscanf(line.c_str(), "%31s %u %d %d %15s %159s", id, &frames, &a, &b, date, name) == 6 &&
                   int(top.size()) < kTop) {
          Line l;
          l.name = cleanName(name);
          if (!portBoardScore(frames, &l.floor, &l.frames)) {
            l.floor = 0;
            l.frames = frames;
          }
          top.push_back(l);
          count++;
        }
      }
    }
  }
  std::lock_guard<std::mutex> lock(sLock);
  Board& board = sBoards[which];
  board.busy = false;
  board.failed = !ok || !understood;
  if (!board.failed) {
    board.top = std::move(top);
    board.count = count;
  }
  std::printf("[thisweek] board %d: %s (%d entries)\n", which, board.failed ? "not fetched" : "fetched",
              int(board.top.size()));
  std::fflush(stdout);
}

std::string gameId() {
  char id[8];
  std::snprintf(id, sizeof(id), "%.6s", portVersionSelf()->id);
  return id;
}

// every board fetched again (its last answer shown until the new one comes)
void refresh() {
  const std::string base = portrelay::relayBase();
  std::lock_guard<std::mutex> lock(sLock);
  sOffline = base.empty();
  if (sOffline) {
    std::printf("[thisweek] boards: no relay in this build (offline: the rest is shown)\n");
    std::fflush(stdout);
    return;
  }
  std::printf("[thisweek] boards: fetching the raid's, the daily seed's and the daily run's\n");
  std::fflush(stdout);
  const std::string version = std::string("&game=") + gameId() + "&v=" + PORT_VERSION;
  std::string urls[kBoards];
  urls[kBoardRaid] = base + "/raid/" + std::to_string(portRaidWeek());
  char day[16];
  std::snprintf(day, sizeof(day), "%08d", portDailyToday());
  urls[kBoardDaily] = base + "/daily/" + day;
  // (the rogue board's key: the day's code without its dash, "-50" for the EU release at 50 Hz, as boards.cpp's)
  const std::string code = rogueCode(portDateDay());
  const int* hz = portSettingsFind("pal_50hz");
  const bool fifty = PORT_GAME_ID[3] == 'P' && hz != nullptr && *hz != 0;
  const std::string plain = code.size() >= 7 ? code.substr(0, 3) + code.substr(4, 3) : code;
  urls[kBoardRogue] = base + "/board?board=rogue-" + plain + (fifty ? "-50" : "") + version;
  for (int i = 0; i < kBoards; i++) {
    if (i == kBoardDaily) {
      // (the daily seed's day: the Daily seed row's one fetch, its answer shown here too: daily_board.h. Fetched
      // here on its own, a time just sent there never showed here)
      portDailyBoardAsk(portDailyToday());
      continue;
    }
    if (sBoards[i].busy) {
      continue;
    }
    sBoards[i].asked = true;
    sBoards[i].busy = true;
    portDetach(fetch, i, urls[i]);
  }
}

void refreshOnce() {
  bool asked;
  {
    std::lock_guard<std::mutex> lock(sLock);
    asked = sBoards[0].asked || sOffline;
  }
  if (!asked) {
    refresh();
  }
}

// a board's lines now (English through tr), for the page and the Start menu alike
// the daily seed's board as the Daily seed row has it (daily_board.h), in this page's form: today's only
Board dailyShared() {
  PortDailyBoardView v;
  portDailyBoardView(&v);
  Board b;
  const bool today = v.date == portDailyToday();
  b.asked = v.asked;
  b.busy = v.busy;
  b.failed = v.failed && !today;
  if (today) {
    b.count = v.count;
    for (const PortDailyBoardLine& l : v.top) {
      if (int(b.top.size()) >= kTop) {
        break;
      }
      Line line;
      line.name = cleanName(l.name.c_str());
      line.frames = unsigned(l.ms * 60 / 1000);
      b.top.push_back(line);
    }
  } else if (!v.busy) {
    b.asked = false; // (the row's answer is another day's, a daily file's: nothing of today's to show)
  }
  static int sSaidCount = -1;
  if (today && v.count != sSaidCount) {
    sSaidCount = v.count;
    std::printf("[thisweek] daily seed board: the Daily seed row's answer, %d finished, %d shown\n", v.count,
                int(b.top.size()));
    std::fflush(stdout);
  }
  return b;
}

std::vector<std::string> boardLines(int which, const char* (*tr)(const char*)) {
  std::vector<std::string> out;
  const bool game = tr == portTrGame;
  const Board shared = which == kBoardDaily ? dailyShared() : Board();
  std::lock_guard<std::mutex> lock(sLock);
  const Board& b = which == kBoardDaily ? shared : sBoards[which];
  if (sOffline) {
    out.push_back(tr("The boards: offline, no relay to fetch them from."));
    return out;
  }
  if (b.busy && b.top.empty()) {
    out.push_back(tr("Fetching the board..."));
    return out;
  }
  if (b.failed && b.top.empty()) {
    out.push_back(tr("The board couldn't be fetched (offline?)."));
    return out;
  }
  if (!b.asked) {
    return out;
  }
  if (b.top.empty()) {
    out.push_back(tr("Nobody on the board yet."));
    return out;
  }
  for (size_t i = 0; i < b.top.size(); i++) {
    const Line& l = b.top[i];
    char value[96], name[96], line[200];
    if (which == kBoardRaid) {
      std::snprintf(value, sizeof(value), tr("%d turns (%s)"), l.turns, mmss(l.frames).c_str());
    } else if (l.floor > 0) {
      std::snprintf(value, sizeof(value), tr("Floor %d, %s"), l.floor, mmss(l.frames).c_str());
    } else {
      std::snprintf(value, sizeof(value), "%s", mmss(l.frames).c_str());
    }
    if (game) {
      portTextForGame(l.name.c_str(), name, sizeof(name)); // (the game's font: its encoding)
    } else {
      std::snprintf(name, sizeof(name), "%s", l.name.c_str());
    }
    if (which == kBoardRaid) {
      std::snprintf(line, sizeof(line), "%d. %s  %dP  %s", int(i + 1), value, l.players, name);
    } else {
      std::snprintf(line, sizeof(line), "%d. %s  %s", int(i + 1), value, name);
    }
    out.push_back(line);
  }
  return out;
}

// --- the streak: days in a row one of the day's challenges was started; one missed day a week forgiven ------

int streakNow(int* best) {
  std::lock_guard<std::mutex> lock(sBestLock);
  readBest();
  const unsigned today = portDateDay();
  if (best != nullptr) {
    *best = sBest.streakBest;
  }
  if (sBest.streakDay == 0 || sBest.streakDays <= 0 || today < sBest.streakDay) {
    return 0;
  }
  const unsigned gap = today - sBest.streakDay;
  // (today or yesterday: still going; two days on, the missed one is forgiven once a week)
  if (gap <= 1 || (gap == 2 && sBest.graceWeek != int((today - 1) / 7))) {
    return sBest.streakDays;
  }
  return 0;
}

void streakStarted() {
  std::lock_guard<std::mutex> lock(sBestLock);
  readBest();
  const unsigned today = portDateDay();
  if (today == 0 || today == sBest.streakDay) {
    return;
  }
  const unsigned gap = sBest.streakDay != 0 && today > sBest.streakDay ? today - sBest.streakDay : 0;
  if (gap == 1) {
    sBest.streakDays++;
  } else if (gap == 2 && sBest.graceWeek != int((today - 1) / 7)) {
    sBest.graceWeek = int((today - 1) / 7); // (the missed day's week)
    sBest.streakDays++;
  } else {
    sBest.streakDays = 1;
  }
  sBest.streakDay = today;
  if (sBest.streakDays > sBest.streakBest) {
    sBest.streakBest = sBest.streakDays;
  }
  writeBest();
  std::printf("[thisweek] streak: %d days (best %d)\n", sBest.streakDays, sBest.streakBest);
  std::fflush(stdout);
}

// --- the Play buttons: each the same start as its own page's -------------------------------------

const char* playRaid(bool page) {
  if (const char* why = portRaidRefusal()) {
    return why;
  }
  if (page) {
    portRaidAsk(); // (the settings page's thread: the game's frame tries it)
    return "The raid begins once this page is closed (with two players or more).";
  }
  const char* why = nullptr;
  if (!portRaidStart(&why)) {
    return why;
  }
  streakStarted();
  return "The raid begins once the menu is closed.";
}

const char* playPuzzle(bool page) {
  const char* why = nullptr;
  if (!portPuzzleStart(portPuzzleDaily(), 1, &why)) {
    return why;
  }
  streakStarted();
  return page ? "The puzzle begins once this page is closed." : "The puzzle begins once the menu is closed.";
}

const char* playRogue(bool page) {
  const char* why = nullptr;
  if (!portRogueStartDaily(&why)) {
    return why;
  }
  streakStarted();
  return page ? "The run starts once this page is closed." : "The run starts once the menu is closed.";
}

const char* playDaily() {
  const char* said = portDailyPlayToday();
  if (portDailyTodaySet()) {
    streakStarted();
  }
  return said;
}

// --- the settings page ---------------------------------------------------------------------------

void boardText(int which) {
  for (const std::string& line : boardLines(which, portTr)) {
    ImGui::TextDisabled("%s", line.c_str());
  }
}

void section(int inGame) {
  static std::string sMessage;
  refreshOnce();
  ImGui::TextWrapped("%s", portTr("What changes with the date, in one place: this week's raid boss, today's daily "
                                  "seed, today's battle puzzle and today's roguelike run. The same for everyone "
                                  "(the date in UTC), and all of it but the boards works offline."));
  if (!inGame) {
    hint("Start them while a file is in play.");
  }

  // (each part only while its mode is on: Enhancements > Field > Modes, port/include/port/labs.h's portModeOn)
  if (portModeOn("raid")) {
    const int week = portRaidWeek();
    char week0[16];
    portRaidWeekText(week, week0, sizeof(week0));
    portui::heading(portTr("Raid boss"));
    ImGui::Text(portTr("This week (from %s, UTC): %s"), week0, portTr(portRaidBossName(raidBoss(week))));
    ImGui::Text(portTr("Your best: %s"), raidBest(portTr).c_str());
    boardText(kBoardRaid);
    ImGui::BeginDisabled(!inGame || portRaidActive());
    if (ImGui::Button(portTrLabel("Play the raid##thisweek"))) {
      sMessage = portTr(playRaid(true));
    }
    ImGui::EndDisabled();
  }

  char seed[32];
  const char *ruleA = nullptr, *ruleB = nullptr;
  int shines = 0;
  const bool rando = portDailyTodayInfo(seed, sizeof(seed), &ruleA, &ruleB, &shines) != 0;
  const bool daily = portModeOn("daily_seed") != 0;
  if (daily) {
    portui::heading(portTr("Daily seed"));
  }
  if (!daily) {
  } else if (rando) {
    ImGui::Text(portTr("Today (%s, UTC): seed %s"), dateText(portDailyToday()).c_str(), seed);
    ImGui::BulletText("%s", portTr(ruleA));
    ImGui::BulletText("%s", portTr(ruleB));
    ImGui::BulletText("%s", portTr(shines ? "Shine Sprites shuffled too" : "Shine Sprites where the game has them"));
    ImGui::Text(portTr("Your best: %s"), dailyBest(portTr).c_str());
    boardText(kBoardDaily);
    ImGui::BeginDisabled(portDailyTodaySet() != 0);
    if (ImGui::Button(portTrLabel("Play today's seed##thisweek"))) {
      sMessage = portTr(playDaily());
    }
    ImGui::EndDisabled();
    if (portDailyTodaySet() != 0) {
      ImGui::SameLine();
      ImGui::TextDisabled("%s", portTr("Today's seed is set: begin a new file from the title screen."));
    }
  } else {
    hint("The randomizer works on the US version only, so the daily seed does too.");
  }

  if (portModeOn("puzzles")) {
    const PortPuzzleInfo* p = portPuzzleInfo(portPuzzleDaily());
    portui::heading(portTr("Today's puzzle"));
    if (p != nullptr) {
      ImGui::Text("%d. %s %s", portPuzzleDaily() + 1, portTr(p->name),
                  std::string(size_t(p->difficulty), '*').c_str());
      ImGui::TextUnformatted(puzzleFacts(portTr).c_str());
      ImGui::TextWrapped("%s", puzzleGoal(portTr).c_str());
      ImGui::Text(portTr("Your best: %s"), puzzleBest(portTr).c_str());
    }
    ImGui::BeginDisabled(!inGame || portPuzzleActive(nullptr, nullptr, nullptr) >= 0);
    if (ImGui::Button(portTrLabel("Play today's puzzle##thisweek"))) {
      sMessage = portTr(playPuzzle(true));
    }
    ImGui::EndDisabled();
  }

  if (portLabOn("rogue") && portModeOn("rogue")) { // (the roguelike a Lab: port/include/port/labs.h)
    portui::heading(portTr("Today's roguelike run"));
    ImGui::Text(portTr("Code %s: Normal, %d floors"), rogueCode(portDateDay()).c_str(),
                portRogueFloorsOf(ROGUE_DAILY_FLOORS));
    ImGui::Text(portTr("Your best: %s"), rogueBest(portTr).c_str());
    boardText(kBoardRogue);
    ImGui::BeginDisabled(!inGame || portRogueActive());
    if (ImGui::Button(portTrLabel("Play today's run##thisweek"))) {
      sMessage = portTr(playRogue(true));
    }
    ImGui::EndDisabled();
  }

  ImGui::Separator();
  if (ImGui::Button(portTrLabel("Fetch the boards again##thisweek"))) {
    refresh();
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
}

// --- the Start menu: a heading and a Play row for each (its value your best), and a page of them all ---

int pageLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  auto line = [&](const std::string& text) {
    if (n < max) {
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", text.c_str());
    }
  };
  auto with = [&](const char* format, const std::string& value) {
    char text[PORT_PAUSE_LINE];
    std::snprintf(text, sizeof(text), portTrGame(format), value.c_str());
    line(std::string("  ") + text);
  };
  // a board's lines under its heading; offline, the one line said once for every board (r60: it stood under the
  // daily seed's and the run's, twice)
  bool offlineSaid = false;
  auto boards = [&](int which) {
    {
      std::lock_guard<std::mutex> lock(sLock);
      if (sOffline && offlineSaid) {
        return;
      }
    }
    for (const std::string& l : boardLines(which, portTrGame)) {
      line("  " + l);
    }
    std::lock_guard<std::mutex> lock(sLock);
    offlineSaid = offlineSaid || sOffline;
  };
  const int week = portRaidWeek();
  char head[PORT_PAUSE_LINE];
  if (portModeOn("raid")) {
    std::snprintf(head, sizeof(head), portTrGame("Raid boss: %s"), portTrGame(portRaidBossName(raidBoss(week))));
    line(head);
    with("Your best: %s", raidBest(portTrGame));
    boards(kBoardRaid);
  }
  char seed[32];
  const char *ruleA = nullptr, *ruleB = nullptr;
  int shines = 0;
  if (portModeOn("daily_seed") && portDailyTodayInfo(seed, sizeof(seed), &ruleA, &ruleB, &shines)) {
    std::snprintf(head, sizeof(head), portTrGame("Daily seed: %s"), seed);
    line(head);
    line(std::string("  - ") + portTrGame(ruleA));
    line(std::string("  - ") + portTrGame(ruleB));
    with("Your best: %s", dailyBest(portTrGame));
    boards(kBoardDaily);
  }
  if (const PortPuzzleInfo* p = portModeOn("puzzles") ? portPuzzleInfo(portPuzzleDaily()) : nullptr) {
    std::snprintf(head, sizeof(head), portTrGame("Today's puzzle: %s"), portTrGame(p->name));
    line(head);
    line(std::string("  ") + puzzleFacts(portTrGame));
    line(std::string("  ") + puzzleGoal(portTrGame));
    with("Your best: %s", puzzleBest(portTrGame));
  }
  if (portModeOn("rogue")) {
    std::snprintf(head, sizeof(head), portTrGame("Today's roguelike run: %s"), rogueCode(portDateDay()).c_str());
    line(head);
    with("Your best: %s", rogueBest(portTrGame));
    boards(kBoardRogue);
  }
  return n;
}

int pageButton(int button) {
  if (button == 'A') {
    refresh();
  }
  return 0;
}

const char* pageHelp() { return "{A} fetches the boards again."; }

const PortPauseInfo kPage = {"This week", pageLines, pageButton, pageHelp, nullptr, nullptr, 0};

enum { kRowRaid, kRowDaily, kRowPuzzle, kRowRogue, kRowAll, kRowBill = 50 };

PortPauseRow heading(const std::string& text) {
  PortPauseRow h = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
  std::snprintf(h.text, sizeof(h.text), "%s", text.c_str());
  return h;
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 11) {
    return 0;
  }
  char text[64];
  // (each part only while its mode is on: Enhancements > Field > Modes, port/include/port/labs.h's portModeOn)
  if (portModeOn("raid")) {
    std::snprintf(text, sizeof(text), portTrGame("Raid boss: %s"),
                  portTrGame(portRaidBossName(raidBoss(portRaidWeek()))));
    out[n++] = heading(text);
    PortPauseRow r = portPauseRow("Play the raid", "This week's raid for two to four players: it begins once the menu "
                                  "is closed. Win or lose, Mario is back here after.",
                                  nullptr, kRowRaid, portRaidActive() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
    std::snprintf(r.value, sizeof(r.value), "%s", raidBest(portTrGame).c_str());
    out[n++] = r;
  }

  char seed[32];
  const char *ruleA = nullptr, *ruleB = nullptr;
  int shines = 0;
  if (portModeOn("daily_seed") && portDailyTodayInfo(seed, sizeof(seed), &ruleA, &ruleB, &shines)) {
    std::snprintf(text, sizeof(text), portTrGame("Daily seed: %s"), seed);
    out[n++] = heading(text);
    const bool set = portDailyTodaySet() != 0;
    PortPauseRow d = portPauseRow("Play today's seed",
                                  set ? "Today's seed is set: begin a new file from the title screen."
                                      : "Today's seed and its rules are set for a new file (your own settings are "
                                        "kept to put back on the Daily seed page).",
                                  nullptr, kRowDaily, set ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
    std::snprintf(d.value, sizeof(d.value), "%s", dailyBest(portTrGame).c_str());
    out[n++] = d;
  }

  if (const PortPuzzleInfo* p = portModeOn("puzzles") ? portPuzzleInfo(portPuzzleDaily()) : nullptr) {
    std::snprintf(text, sizeof(text), portTrGame("Today's puzzle: %s"), portTrGame(p->name));
    out[n++] = heading(text);
    out[n++] = heading(puzzleFacts(portTrGame));
    PortPauseRow z = portPauseRow("Play today's puzzle", "The same puzzle for everyone today: it begins once the menu "
                                  "is closed.",
                                  nullptr, kRowPuzzle,
                                  portPuzzleActive(nullptr, nullptr, nullptr) >= 0 ? PORT_PAUSE_ROW_DIM
                                                                                   : PORT_PAUSE_ROW_CONFIRM);
    std::snprintf(z.value, sizeof(z.value), "%s", puzzleBest(portTrGame).c_str());
    out[n++] = z;
  }

  if (portLabOn("rogue") && portModeOn("rogue")) { // (the roguelike a Lab: port/include/port/labs.h)
    std::snprintf(text, sizeof(text), portTrGame("Today's roguelike run: %s"), rogueCode(portDateDay()).c_str());
    out[n++] = heading(text);
    PortPauseRow g = portPauseRow("Play today's run", "The same run for everyone today: Normal, 10 floors.", nullptr,
                                  kRowRogue, portRogueActive() ? PORT_PAUSE_ROW_DIM : PORT_PAUSE_ROW_CONFIRM);
    std::snprintf(g.value, sizeof(g.value), "%s", rogueBest(portTrGame).c_str());
    out[n++] = g;
  }

  if (portLabOn("playbill") && portModeOn("box_office")) { // (the Box Office's bill: port/include/port/playbill.h)
    int acts[PB_WEEK_ACTS], played[PB_WEEK_ACTS];
    portPlaybillWeek(acts, played);
    std::snprintf(text, sizeof(text), portTrGame("This week's bill: +%d each, +%d for all three"),
                  portPlaybillWeekBonus(), portPlaybillWeekFullHouse());
    out[n++] = heading(text);
    for (int i = 0; i < PB_WEEK_ACTS && n < max - 1; i++) {
      out[n++] = portPauseRow(portPlaybillModeName(acts[i]), "Finish one run, match or climb of it this week.",
                              played[i] ? "Done" : "Not yet", kRowBill + i);
    }
  }

  out[n++] = portPauseRow("Everything and the boards", "Each one's details, your best, and the boards' first "
                          "places (fetched as it opens; offline, the rest still shows).",
                          nullptr, kRowAll);
  return n;
}

const char* formAct(int id, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowAll) { // (a page to read: on the second screen too)
    std::printf("[thisweek] the page of them all: raid boss %s, puzzle %d, run %s\n",
                portRaidBossName(raidBoss(portRaidWeek())), portPuzzleDaily() + 1, rogueCode(portDateDay()).c_str());
    std::fflush(stdout);
    refreshOnce();
    portPauseInfoOpen(&kPage);
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return kSecondScreen;
  }
  switch (id) {
  case kRowRaid:
    return playRaid(false);
  case kRowDaily:
    return playDaily();
  case kRowPuzzle:
    return playPuzzle(false);
  case kRowRogue:
    return playRogue(false);
  }
  return nullptr;
}

const PortPauseForm kForm = {kTab, kSection, formRows, formAct, PORT_PAUSE_FORM_OWN};

struct Register {
  Register() {
    portSettingsAddSection(kTab, kSection, nullptr, PORT_SETTING_CHANGES_PLAY, section,
                           "this week today weekly daily raid boss seed puzzle roguelike run board best play");
    portPauseAddForm(&kForm);
    portSettingsAddOverlay(watch, nullptr);
  }
} sRegister;

} // namespace

// --- the Journal's Progress book (port/include/port/progress_hub.h): the same rows and the same starts ---------

extern "C" int portThisWeekRows(PortPauseRow* out, int max) {
  PortPauseRow rows[16];
  const int n = formRows(rows, 16);
  int k = 0;
  for (int i = 0; i < n && k < max; i++) {
    if (rows[i].id != kRowAll) { // (the page of them all is the book's right page)
      out[k++] = rows[i];
    }
  }
  return k;
}

extern "C" const char* portThisWeekAct(int id) {
  if (id < kRowRaid || id > kRowRogue) {
    return nullptr;
  }
  std::printf("[thisweek] progress book: play %d\n", id);
  std::fflush(stdout);
  return formAct(id, 0);
}

extern "C" void portThisWeekFetch(void) { refreshOnce(); }

extern "C" int portThisWeekStreak(int* best) { return streakNow(best); }

extern "C" int portThisWeekDetail(int id, char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  auto line = [&](const std::string& text) {
    if (n < max) {
      std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", text.c_str());
    }
  };
  auto best = [&](const std::string& value) {
    char text[PORT_PAUSE_LINE];
    std::snprintf(text, sizeof(text), portTrGame("Your best: %s"), value.c_str());
    line(text);
  };
  auto board = [&](int which) {
    for (const std::string& l : boardLines(which, portTrGame)) {
      line(l);
    }
  };
  char head[PORT_PAUSE_LINE];
  switch (id) {
  case kRowRaid:
    std::snprintf(head, sizeof(head), portTrGame("Raid boss: %s"), portTrGame(portRaidBossName(raidBoss(portRaidWeek()))));
    line(head);
    best(raidBest(portTrGame));
    board(kBoardRaid);
    break;
  case kRowDaily: {
    char seed[32];
    const char *ruleA = nullptr, *ruleB = nullptr;
    int shines = 0;
    if (portDailyTodayInfo(seed, sizeof(seed), &ruleA, &ruleB, &shines)) {
      std::snprintf(head, sizeof(head), portTrGame("Daily seed: %s"), seed);
      line(head);
      line(std::string("- ") + portTrGame(ruleA));
      line(std::string("- ") + portTrGame(ruleB));
    }
    best(dailyBest(portTrGame));
    board(kBoardDaily);
    break;
  }
  case kRowPuzzle:
    if (const PortPuzzleInfo* p = portPuzzleInfo(portPuzzleDaily())) {
      std::snprintf(head, sizeof(head), portTrGame("Today's puzzle: %s"), portTrGame(p->name));
      line(head);
    }
    best(puzzleBest(portTrGame));
    break;
  case kRowRogue:
    std::snprintf(head, sizeof(head), portTrGame("Today's roguelike run: %s"), rogueCode(portDateDay()).c_str());
    line(head);
    best(rogueBest(portTrGame));
    board(kBoardRogue);
    break;
  }
  return n;
}
