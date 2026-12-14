// The weekend goal (port/include/port/community_goal.h): the week's shared target, this device's part of it sent to
// the project's own relay once a session (opt-in), the board at the Box Office, and the Wardrobe's reward.
#include "port/community_goal.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/playbill.h"
#include "port/settings.h"
#include "port/stats.h"
#include "port/tr.h"
#include "../relay_util.h"
#include "../file_util.h"
#include "../settings_ui.h"

#include "port/detach.h"
#include "port/http.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <set>
#include <string>
#include <vector>

namespace {

// the rotation: the relay's GOALS (port/relay/src/index.js), the same list in the same order
struct Kind {
  const char* name;  // English: the board's "2,000 Superguards"
  int stat;          // PORT_STAT_*
  long long target;
  long long most;    // the most one session adds
};
const Kind kKinds[] = {
    {"Superguards", PORT_STAT_SUPERGUARDS, 2000, 1500},
    {"Enemies defeated", PORT_STAT_ENEMIES, 20000, 6000},
    {"Coins gained", PORT_STAT_COINS, 250000, 50000},
    {"Stylish moves", PORT_STAT_STYLISH, 5000, 3000},
    {"Battles won", PORT_STAT_BATTLES_WON, 5000, 1500},
    {"Hammer swings", PORT_STAT_FIELD_HAMMERS, 50000, 20000},
    {"Jumps", PORT_STAT_FIELD_JUMPS, 200000, 60000},
    {"Star Points", PORT_STAT_STAR_POINTS, 100000, 30000},
};
constexpr int kKindCount = int(sizeof(kKinds) / sizeof(kKinds[0]));
constexpr int kHelpsForReward = 3;
constexpr const char* kReward = "look.community";

int kindOf(long long week) { return int((week * 5 + 3) % kKindCount); }

int* sOn; // community_goal

bool labOn() { return portLabOn("weekend_goal") != 0; }
bool on() { return sOn != nullptr && *sOn != 0 && labOn(); }

// the clock (UTC): seconds, days, weeks since Monday 1969-12-29 (the raid's)
long long nowSeconds() {
  if (const char* t = SDL_getenv("TTYD_GOAL_NOW"); t != nullptr && t[0] != '\0') {
    return std::atoll(t);
  }
  SDL_Time now = 0;
  SDL_GetCurrentTime(&now);
  return now / SDL_NS_PER_SECOND;
}
long long weekOf(long long seconds) { return (seconds / 86400 + 3) / 7; }
// adds are taken from Friday 00:00 to the Monday 06:00 after (the relay's goalOpen)
bool openAt(long long week, long long seconds) {
  return seconds >= (week * 7 + 1) * 86400 && seconds < (week * 7 + 4) * 86400 + 6 * 3600;
}
// the weekend now (this week's, or last week's until Monday 06:00), else -1
long long weekendNow() {
  const long long s = nowSeconds();
  const long long w = weekOf(s);
  return openAt(w, s) ? w : openAt(w - 1, s) ? w - 1 : -1;
}

// --- the device's file ---

struct State {
  std::string token;
  long long week = -1, base = 0, sent = 0;
  std::set<long long> helped, met;
} sState;
bool sRead;
std::mutex sLock; // sState, the board (the fetch's thread)

std::string path() { return std::string(portSettingsUserPath()) + "/weekend_goal.txt"; }

void write() {
  std::string t = "token " + sState.token + "\nweek " + std::to_string(sState.week) + " " + std::to_string(sState.base) +
                  " " + std::to_string(sState.sent) + "\nhelped";
  for (long long w : sState.helped) {
    t += " " + std::to_string(w);
  }
  t += "\nmet";
  for (long long w : sState.met) {
    t += " " + std::to_string(w);
  }
  t += "\n";
  portfile::writeAll(path(), t); // (whole or not at all: a full disk keeps the old file)
}

void read() {
  if (sRead || portSettingsUserPath() == nullptr) {
    return;
  }
  sRead = true;
  size_t size = 0;
  if (char* text = static_cast<char*>(SDL_LoadFile(path().c_str(), &size))) {
    std::string all(text, size);
    SDL_free(text);
    size_t at = 0;
    while (at < all.size()) {
      size_t end = all.find('\n', at);
      end = end == std::string::npos ? all.size() : end;
      const std::string line = all.substr(at, end - at);
      at = end + 1;
      std::vector<std::string> w;
      for (size_t p = 0; p < line.size();) {
        const size_t sp = line.find(' ', p);
        w.push_back(line.substr(p, sp == std::string::npos ? std::string::npos : sp - p));
        p = sp == std::string::npos ? line.size() : sp + 1;
      }
      if (w.size() == 2 && w[0] == "token" && w[1].size() == 16) {
        sState.token = w[1];
      } else if (w.size() == 4 && w[0] == "week") {
        sState.week = std::atoll(w[1].c_str());
        sState.base = std::atoll(w[2].c_str());
        sState.sent = std::atoll(w[3].c_str());
      } else if (!w.empty() && (w[0] == "helped" || w[0] == "met")) {
        for (size_t i = 1; i < w.size(); i++) {
          (w[0] == "helped" ? sState.helped : sState.met).insert(std::atoll(w[i].c_str()));
        }
      }
    }
  }
  if (sState.token.size() != 16) {
    unsigned char bytes[8];
    for (unsigned char& b : bytes) {
      b = static_cast<unsigned char>(SDL_rand(256)); // (a device's own; never sent as it is: the relay hashes it)
    }
    char hexText[17];
    for (int i = 0; i < 8; i++) {
      std::snprintf(hexText + i * 2, 3, "%02x", bytes[i]);
    }
    sState.token = hexText;
    write();
  }
}

long long statNow(int kind) {
  const PortStats* t = portStatsTotals();
  return t != nullptr ? t->v[kKinds[kind].stat] : 0;
}

// this device's part this weekend not yet sent
long long pending() {
  const long long w = weekendNow();
  if (w < 0 || sState.week != w) {
    return 0;
  }
  return std::clamp(statNow(kindOf(w)) - sState.base - sState.sent, 0LL, kKinds[kindOf(w)].most);
}

// --- the relay ---

struct Board {
  long long week = -1, total = 0, helpers = 0, target = 0;
  bool open = false, known = false;
  std::string why; // English: the last fetch's trouble
} sBoard;
std::atomic<bool> sBusy{false};
Uint64 sReadAt;      // the last read's ticks (at most one every 10 minutes)
bool sSentThisRun;   // once a session
Uint64 sOnSince;     // ticks since it was on this run (the session's send waits 15 minutes into play)
std::set<long long> sAskedPast; // past weekends helped, looked up this run

void granted() {
  if (portUnlockGrant(kReward)) {
    std::printf("[goal] reward: %s\n", kReward);
    std::fflush(stdout);
  }
}

// a line from the relay: "goal <WEEK> <KIND> <TARGET> <TOTAL> <HELPERS> <OPEN>"
bool take(const std::string& text, long long added) {
  long long w, k, target, total, helpers, open;
  if (std::sscanf(text.c_str(), "goal %lld %lld %lld %lld %lld %lld", &w, &k, &target, &total, &helpers, &open) != 6) {
    return false;
  }
  std::lock_guard<std::mutex> lock(sLock);
  if (added > 0 && w == sState.week) {
    sState.sent += added;
    sState.helped.insert(w);
  }
  if (sState.helped.count(w) != 0 && total >= target) {
    sState.met.insert(w);
  }
  write();
  if (w == weekendNow() || sBoard.week < 0 || sBoard.week == w) {
    sBoard.week = w;
    sBoard.total = total;
    sBoard.helpers = helpers;
    sBoard.target = target;
    sBoard.open = open != 0;
    sBoard.known = true;
    sBoard.why.clear();
  }
  std::printf("[goal] week %lld: %lld of %lld, %lld helpers%s%s\n", w, total, target, helpers,
              added > 0 ? ", added " : "", added > 0 ? std::to_string(added).c_str() : "");
  std::fflush(stdout);
  return true;
}

void ask(long long week, long long add) {
  const std::string base = portrelay::relayBase();
  if (base.empty() || sBusy.exchange(true)) {
    if (base.empty()) {
      std::lock_guard<std::mutex> lock(sLock);
      sBoard.why = "This build has no relay.";
    }
    return;
  }
  std::string body;
  if (add > 0) {
    body = "add " + std::to_string(kindOf(week)) + " " + std::to_string(add) + " " + sState.token;
  }
  portDetach([](std::string url, std::string post, long long week, long long add) {
    std::vector<uint8_t> out;
    std::string error;
    int status = 0;
    bool ok = post.empty() ? port_http::fetch(url, out, 4096, error)
                           : port_http::post(url, post, "text/plain", out, status, 4096, error) && status == 200;
    const std::string text(out.begin(), out.end());
    if (ok && !take(text, add)) {
      ok = false;
      error = "not an answer";
    }
    if (!ok) {
      std::lock_guard<std::mutex> lock(sLock);
      sBoard.why = text.rfind("Not here", 0) == 0 || status == 404 ? "The weekend goal isn't on the relay yet."
                   : text.rfind("today:", 0) == 0                  ? "The relay is resting until midnight UTC."
                   : text.rfind("closed:", 0) == 0                 ? "This goal's weekend is over."
                                                                   : "The relay couldn't be reached.";
      std::printf("[goal] week %lld: %s (%d %s)\n", week, error.c_str(), status, text.substr(0, 60).c_str());
      std::fflush(stdout);
    }
    sBusy = false;
  }, base + "/goal/" + std::to_string(week), body, week, add);
}

// the board looked at: read it (at most every 10 minutes)
void lookedAt() {
  if (!on()) {
    return;
  }
  const long long w = weekendNow() >= 0 ? weekendNow() : weekOf(nowSeconds());
  const Uint64 t = SDL_GetTicks();
  if (sReadAt == 0 || t - sReadAt > 10 * 60 * 1000) {
    sReadAt = t;
    ask(w, 0);
  }
}

// the session's one send
bool sendNow() {
  const long long w = weekendNow();
  const long long n = pending();
  if (!on() || w < 0 || n <= 0 || sSentThisRun) {
    return false;
  }
  sSentThisRun = true;
  ask(w, n);
  return true;
}

// each frame: the weekend's start count, the session's send, a past weekend's result looked up once
void watch(int) {
  if (!on()) {
    sOnSince = 0;
    return;
  }
  read();
  if (sOnSince == 0) {
    sOnSince = SDL_GetTicks();
  }
  static bool sUsed;
  if (!sUsed) {
    sUsed = true;
    portDiscoverUsed("weekend_goal");
  }
  const long long w = weekendNow();
  if (w >= 0 && sState.week != w && portStatsTotals() != nullptr) {
    std::lock_guard<std::mutex> lock(sLock);
    sState.week = w;
    sState.base = statNow(kindOf(w)); // (counted from here: what was done before joining isn't the weekend's)
    sState.sent = 0;
    write();
    std::printf("[goal] weekend %lld: %s, from %lld\n", w, kKinds[kindOf(w)].name, sState.base);
    std::fflush(stdout);
  }
  static const char* sAfter = SDL_getenv("TTYD_GOAL_SEND_AFTER");
  const Uint64 wait = static_cast<Uint64>(sAfter != nullptr ? std::atoi(sAfter) : 900) * 1000;
  if (!sSentThisRun && !sBusy && w >= 0 && SDL_GetTicks() - sOnSince >= wait && pending() > 0) {
    sendNow();
  }
  // a past weekend helped and not yet known to be met: looked up once a run (its reward)
  if (!sBusy) {
    for (long long h : sState.helped) {
      if (h != w && sState.met.count(h) == 0 && sAskedPast.insert(h).second) {
        ask(h, 0);
        break;
      }
    }
  }
  if (!sState.met.empty() || int(sState.helped.size()) >= kHelpsForReward) {
    granted();
  }
}

std::string number(long long v) {
  std::string s = std::to_string(v), out;
  for (size_t i = 0; i < s.size(); i++) {
    out += s[i];
    if ((s.size() - i - 1) % 3 == 0 && i + 1 < s.size()) {
      out += ',';
    }
  }
  return out;
}

// the settings page: under the switch
void below(int) {
  if (!on()) {
    return;
  }
  read();
  lookedAt();
  const long long w = weekendNow();
  const int k = kindOf(w >= 0 ? w : weekOf(nowSeconds()));
  std::lock_guard<std::mutex> lock(sLock);
  ImGui::TextWrapped(portTr("This weekend's goal: %s %s"), number(kKinds[k].target).c_str(), portTr(kKinds[k].name));
  if (sBoard.known) {
    ImGui::TextWrapped(portTr("Everyone so far: %s, from %s helpers"), number(sBoard.total).c_str(),
                       number(sBoard.helpers).c_str());
  }
  if (w < 0) {
    portui::hint("The goal opens on Friday (UTC) and runs to Sunday.");
  } else {
    ImGui::TextWrapped(portTr("Yours: %s, %s sent"), number(pending() + sState.sent).c_str(), number(sState.sent).c_str());
  }
  ImGui::TextWrapped(portTr("Weekends helped: %d"), int(sState.helped.size()));
  if (!sBoard.why.empty()) {
    ImGui::TextDisabled("%s", portTr(sBoard.why.c_str()));
  }
  if (portUnlockOwned(kReward)) {
    portui::hint("You have the Wardrobe's Weekend colours.");
  }
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("community_goal", 0, 0, 1);
  portSettingsAddToggle("Multiplayer", "Weekend goal",
                        "Joins everyone's weekend goal on Paper Cut's relay: once a session, the count for it "
                        "(Superguards, coins...) is sent, nothing else. Off: nothing is sent.",
                        0, "community_goal", "weekend goal community shared target everyone relay box office");
  portSettingsSetBelow("community_goal", below);
  portSettingsAddOverlay(watch, nullptr);
  return true;
}();

} // namespace

extern "C" int portGoalBoxRows(PortPauseRow* out, int max, int base) {
  if (!labOn() || max < PORT_GOAL_BOX_ROWS) {
    return 0;
  }
  read();
  int n = 0;
  const long long w = weekendNow();
  const int k = kindOf(w >= 0 ? w : weekOf(nowSeconds()));
  char text[64];
  PortPauseRow h = portPauseRow(nullptr, nullptr, nullptr, -1, PORT_PAUSE_ROW_HEADING);
  std::snprintf(h.text, sizeof(h.text), portTrGame("Weekend goal: %s %s"), number(kKinds[k].target).c_str(),
                portTrGame(kKinds[k].name));
  out[n++] = h;
  if (!on()) {
    out[n++] = portPauseRow("Join in", "Your count for the goal (nothing else) goes to Paper Cut's relay once a "
                            "session, from Friday to Sunday. You can stop in Settings, Multiplayer.",
                            nullptr, base + 0, PORT_PAUSE_ROW_CONFIRM);
    return n;
  }
  lookedAt();
  std::lock_guard<std::mutex> lock(sLock);
  PortPauseRow all = portPauseRow("Everyone so far", "Everyone's count this weekend, and how many helped. {A} "
                                  "looks again (once every few minutes).", nullptr, base + 1);
  if (sBoard.known) {
    std::snprintf(all.value, sizeof(all.value), "%s / %s", number(sBoard.total).c_str(),
                  number(sBoard.target).c_str());
  } else {
    all.valueTr = sBusy ? "Asking..." : "Not known"; // (short: on the row's own line)
  }
  out[n++] = all;
  PortPauseRow mine = portPauseRow("Yours", "What you did for it this weekend; it's sent once a session. {A} sends "
                                   "it now.", nullptr, base + 2);
  if (w < 0) {
    mine.valueTr = "From Friday";
    mine.flags = PORT_PAUSE_ROW_DIM;
  } else {
    std::snprintf(text, sizeof(text), "%s", number(pending() + sState.sent).c_str());
    std::snprintf(mine.value, sizeof(mine.value), "%s", text);
  }
  out[n++] = mine;
  PortPauseRow prize = portPauseRow("Weekend colours", "A Wardrobe colour set: help on a weekend whose goal is met, "
                                    "or on three weekends.", nullptr, base + 3);
  if (portUnlockOwned(kReward)) {
    prize.valueTr = "Owned";
  } else {
    std::snprintf(prize.value, sizeof(prize.value), "%d/%d", std::min(int(sState.helped.size()), kHelpsForReward),
                  kHelpsForReward);
  }
  prize.flags = PORT_PAUSE_ROW_DIM;
  out[n++] = prize;
  return n;
}

extern "C" const char* portGoalBoxAct(int row, int dir) {
  if (dir != 0) {
    return nullptr;
  }
  if (row == 0) {
    if (sOn != nullptr) {
      *sOn = 1;
      portSettingsSave();
      std::printf("[goal] joined from the Box Office\n");
      std::fflush(stdout);
    }
    return "Joined: thank you! Your count goes to the relay once a session.";
  }
  if (row == 1) {
    sReadAt = 0; // (asked for: looked again, still at most once a few minutes after this)
    lookedAt();
    return nullptr;
  }
  if (row == 2) {
    if (weekendNow() < 0) {
      return "The goal opens on Friday (UTC).";
    }
    if (sSentThisRun) {
      return "Sent already this session: the rest goes next time.";
    }
    return sendNow() ? "Sent." : "Nothing new to send yet.";
  }
  if (portUnlockOwned(kReward)) {
    return "Wear it in the Wardrobe: Theme, Weekend.";
  }
  return "Help on a weekend whose goal is met, or on three weekends.";
}
