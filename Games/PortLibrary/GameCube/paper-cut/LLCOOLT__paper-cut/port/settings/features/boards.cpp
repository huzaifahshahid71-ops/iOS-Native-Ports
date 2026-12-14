// Leaderboards backed by replays (port/include/port/boards.h,
// docs/LEADERBOARDS.md): the Modes tab's Leaderboards section, the relay's
// side, and the checks.
//
// - Record a run: the game starts again recording from where the player is
//   (replay.cpp), armed for the board; the recording is saved as the run ends.
// - Check and upload: the game starts again playing the run's replay; if the
//   run ends on the same frame as it did, its replay (zlib, with its ghost
//   track when that fits the relay's size, so others can race it) goes to the
//   board. A run that doesn't play out the same is not sent.
// - Watch: an entry's replay downloaded to <user>/replays/boards/ and played;
//   as it ends this game tells the relay whether the run took the same frames
//   here (each game once), which the board shows as its checks.
// - Race its ghost: the same download, then a ghost race of it (replay.cpp);
//   a run sent without its ghost gets one by being watched to its end.
// What this device checked is kept in <user>/replays/checked.txt.
// The Start menu's Settings tab has the same on its Modes page (port/include/port/pause_forms.h).
#include "port/file_pc.h"
#include "port/labs.h"
#include "port/detach.h"
#include "port/boards.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/http.h"
#include "port/build_id.h"
#include "port/online.h"
#include "port/online_menu.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versions.h"
#include "../settings_ui.h"
#include "../file_util.h"
#include "../relay_util.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <zlib.h>

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

using portui::hint;

extern "C" {
int portReplayCanRestart(void);
int portReplayCanRecordHere(void);
int portReplayRestartForBoard(int board, const char* name);
int portReplayRestartPlay(const char* path, const char* env, const char* value);
int portReplayRestartRace(const char* path);
int portReplayPlayingBoard(int* board, unsigned* frames, int* done);
const char* portReplayPlayingPath(void);
}
namespace port_replay {
bool boardRun(const std::string& path, int& board, unsigned& frames, bool& done, std::string& name, std::string& date,
              std::string& game, std::string& version);
bool forUpload(const std::string& path, std::string& bytes, bool withGhost);
bool hasGhost(const std::string& path);
bool samePlay(const std::string& path);
} // namespace port_replay

namespace {

constexpr int kEntries = 10;
constexpr size_t kMaxReplay = 1 << 20; // the relay's limit (compressed)

enum { IDLE, LOADING, READY, FAILED, OLD_RELAY };

struct Entry {
  std::string id, name, date;
  unsigned frames = 0;
  int checks = 0, fails = 0;
};

struct Board {
  int state = IDLE;
  std::vector<Entry> entries;
};

std::mutex sLock;
Board sBoards[PORT_BOARD_COUNT];

// the boards offered: the roguelike's daily run and the boards after it only while its Lab is on
// (port/include/port/labs.h); the chapters' with their setting and the Playbill's Lab (port/include/port/side_jobs.h)
bool boardShown(int board) {
  if (portBoardChapter(board) > 0) {
    const int* v = portSettingsFind("chapter_boards");
    return (v == nullptr || *v != 0) && portLabOn("chapters2");
  }
  return board < PORT_BOARD_ROGUE || portLabOn("rogue");
}
int boardCount() {
  int n = 0;
  for (int b = 0; b < PORT_BOARD_COUNT; b++) {
    n += boardShown(b);
  }
  return n;
}
// the n-th board offered, and a board's place among them (0 for one not offered)
int boardAt(int n) {
  for (int b = 0; b < PORT_BOARD_COUNT; b++) {
    if (boardShown(b) && n-- == 0) {
      return b;
    }
  }
  return 0;
}
int boardPlace(int board) {
  int n = 0;
  for (int b = 0; b < board && b < PORT_BOARD_COUNT; b++) {
    n += boardShown(b);
  }
  return boardShown(board) ? n : 0;
}
std::string sNews; // the last upload's, download's or check's answer (UTF-8, shown under the board)
bool sBusy;        // an upload or a download under way
int sPicked;       // the board shown
std::string sPlayPath, sPlayEntry; // a downloaded entry to play (started on the main thread: overlay)
bool sPlayRace;                    // ... to race its ghost instead
// the last Watch and Check and upload that couldn't happen, in English: the Start menu's rows say it in the
// help box (sNews is shown only on the full page); cleared as another starts
const char* sWatchSaid;
const char* sRunsSaid;

// --- where and what ---

std::string gameId() {
  char id[8];
  std::snprintf(id, sizeof(id), "%.6s", portVersionSelf()->id);
  return id;
}

bool fiftyHz() {
  const int* v = portSettingsFind("pal_50hz");
  return PORT_GAME_ID[3] == 'P' && v != nullptr && *v != 0;
}

// the relay's board: its kind, and "-50" for the EU release played at 50 Hz (its frames are longer)
std::string boardKey(int board) { return std::string(portBoardKey(board)) + (fiftyHz() ? "-50" : ""); }

// the boards' address (the services', or the relay's: relay_util.h)
std::string relayHttps() { return portrelay::relayBase(); }

std::string query(int board) { return "board=" + boardKey(board) + "&game=" + gameId() + "&v=" + PORT_VERSION; }

using portrelay::percent;

using portrelay::unpercent;

// what "Restart and record a run" does for a board (English: shown through portTr)
const char* recordHint(int board) {
  if (board == PORT_BOARD_PIT) {
    return "The game starts again from where you are, recording; the clock starts as you enter the Pit's "
           "floor 1 and stops on floor 100. Then check and upload it below.";
  }
  if (board == PORT_BOARD_PIT1000) {
    return "The game starts again from where you are, recording, and a Pit of 1000 run starts in the field from "
           "floor 1, on the same floors for everyone (controller or keyboard picks: the pointer isn't recorded). It "
           "is never kept to continue: the deepest floor ranks first, then the fastest. Then check and upload it "
           "below.";
  }
  if (board == PORT_BOARD_ROGUE) {
    return "The game starts again from where you are, recording, and today's roguelike run starts in the field "
           "(controller or keyboard picks: the pointer isn't recorded). The deepest floor ranks first, then the "
           "fastest. Then check and upload it below.";
  }
  if (portBoardChapter(board) > 0) {
    return "The game starts again from where you are, recording, and this chapter starts on the Stage kit, the same "
           "for everyone; the clock stops at the chapter's end. Needs the story finished. Then check and upload it "
           "below.";
  }
  if (board >= PORT_BOARD_RUSH2_NORMAL && board <= PORT_BOARD_RUSH2_EXPERT) {
    return "The game starts again from where you are, recording, and the remixed boss rush starts in the field at this "
           "board's difficulty (Normal with the mid-game loadout, Hard and Expert with the late game's); the clock "
           "stops as the last boss falls. Then check and upload it below.";
  }
  return "The game starts again from where you are, recording, and the boss rush starts in the field with "
         "this board's loadout; the clock stops as the last boss falls. Then check and upload it below.";
}

// board: whose score it is (-1: the board shown)
std::string clock(unsigned frames, int board = -1) {
  int floor = 0;
  unsigned plain = 0;
  if (portBoardScoreOf(board < 0 ? sPicked : board, frames, &floor, &plain)) {
    // (the rogue and Pit of 1000 boards' score: the floor reached, then the time)
    char text[48];
    std::snprintf(text, sizeof(text), portTr("Floor %d, %s"), floor, clock(plain, board < 0 ? sPicked : board).c_str());
    return text;
  }
  const unsigned fps = fiftyHz() ? 50 : 60;
  const unsigned cs = unsigned((unsigned long long)frames * 100 / fps);
  char text[32];
  if (cs >= 360000) {
    std::snprintf(text, sizeof(text), "%u:%02u:%02u.%02u", cs / 360000, cs / 6000 % 60, cs / 100 % 60, cs % 100);
  } else {
    std::snprintf(text, sizeof(text), "%u:%02u.%02u", cs / 6000, cs / 100 % 60, cs % 100);
  }
  return text;
}

std::string replayDir() { return std::string(portSettingsUserPath()) + "/replays"; }

using portfile::readFile;

// the relay's refusal ("<why>: <words>") in English for the page
const char* refusal(const std::string& text, int status) {
  const std::string why = text.substr(0, text.find(':'));
  if (why == "slower") {
    return text.find("your run") != std::string::npos ? "Your run on this board is as fast or faster."
                                                       : "The board's runs are all faster.";
  }
  if (why == "today") {
    return "No more of those today: try tomorrow.";
  }
  if (why == "big") {
    return "That replay is larger than a board keeps.";
  }
  if (why == "gone") {
    return "That run isn't on the board any more.";
  }
  if (status == 404) {
    return "Leaderboards aren't on this relay yet.";
  }
  return "The relay refused it.";
}

void news(const std::string& text) {
  std::lock_guard<std::mutex> lock(sLock);
  sNews = text;
  sBusy = false;
  std::printf("[boards] %s\n", text.c_str());
  std::fflush(stdout);
}

// news, in English, kept for the Start menu's row too (row: &sWatchSaid or &sRunsSaid)
void newsFor(const char** row, const char* english) {
  {
    std::lock_guard<std::mutex> lock(sLock);
    *row = english;
  }
  news(portTr(english));
}

// --- the board ---

void fetchBoard(int board, std::string url) {
  std::vector<uint8_t> body;
  std::string error;
  std::vector<Entry> entries;
  int state = READY;
  if (!port_http::fetch(url, body, 64 * 1024, error, "text/plain")) {
    state = error.find("404") != std::string::npos ? OLD_RELAY : FAILED;
    std::printf("[boards] %s: %s\n", url.c_str(), error.c_str());
    std::fflush(stdout);
  } else {
    const std::string text(body.begin(), body.end());
    if (text.compare(0, 6, "board ") != 0) {
      state = OLD_RELAY;
    }
    size_t at = text.find('\n');
    while (state == READY && at != std::string::npos && at < text.size()) {
      const size_t end = text.find('\n', at + 1);
      const std::string line = text.substr(at + 1, end == std::string::npos ? std::string::npos : end - at - 1);
      at = end;
      char id[32], date[16], name[160];
      Entry e;
      // (an id goes into a file's name and a URL: letters, digits, '-' and '_' only, whatever the relay says)
      const auto plainId = [](const char* s) {
        for (; *s != '\0'; s++) {
          const char c = *s;
          if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-' || c == '_')) {
            return false;
          }
        }
        return true;
      };
      if (std::sscanf(line.c_str(), "%31s %u %d %d %15s %159s", id, &e.frames, &e.checks, &e.fails, date, name) == 6 &&
          plainId(id) && entries.size() < size_t(kEntries)) {
        e.id = id;
        e.date = date;
        e.name = unpercent(name).substr(0, 24);
        entries.push_back(e);
      }
    }
    std::printf("[boards] board %d: %s, %d entries\n", board, state == READY ? "fetched" : "an older relay's answer",
                int(entries.size()));
    std::fflush(stdout);
  }
  std::lock_guard<std::mutex> lock(sLock);
  sBoards[board].state = state;
  sBoards[board].entries = std::move(entries);
}

void refreshBoard(int board) {
  const std::string relay = relayHttps();
  std::lock_guard<std::mutex> lock(sLock);
  if (sBoards[board].state == LOADING) {
    return;
  }
  if (relay.empty()) {
    sBoards[board].state = FAILED;
    return;
  }
  sBoards[board].state = LOADING;
  portDetach(fetchBoard, board, relay + "/board?" + query(board));
}

// --- zlib ---

bool deflateAll(const std::string& in, std::string& out) {
  uLongf size = compressBound(uLong(in.size()));
  out.resize(size);
  if (compress2(reinterpret_cast<Bytef*>(out.data()), &size, reinterpret_cast<const Bytef*>(in.data()), uLong(in.size()),
                9) != Z_OK) {
    return false;
  }
  out.resize(size);
  return true;
}

bool inflateAll(const uint8_t* in, size_t size, std::string& out, size_t limit) {
  z_stream z{};
  if (inflateInit(&z) != Z_OK) {
    return false;
  }
  z.next_in = const_cast<Bytef*>(in);
  z.avail_in = uInt(size);
  char chunk[65536];
  int r;
  do {
    z.next_out = reinterpret_cast<Bytef*>(chunk);
    z.avail_out = sizeof(chunk);
    r = inflate(&z, Z_NO_FLUSH);
    if (r != Z_OK && r != Z_STREAM_END) {
      break;
    }
    out.append(chunk, sizeof(chunk) - z.avail_out);
  } while (r != Z_STREAM_END && out.size() < limit);
  inflateEnd(&z);
  return r == Z_STREAM_END;
}

// --- uploads, downloads, checks (threads of their own) ---

void postRun(int board, unsigned frames, const std::string& packed, const std::string& name);

void upload(int board, unsigned frames, std::string path, std::string name) {
  std::string bytes, packed;
  if (!port_replay::forUpload(path, bytes, true) || !deflateAll(bytes, packed)) {
    newsFor(&sRunsSaid, "The run's replay couldn't be read.");
    return;
  }
  if (packed.size() > kMaxReplay && (!port_replay::forUpload(path, bytes, false) || !deflateAll(bytes, packed))) {
    newsFor(&sRunsSaid, "The run's replay couldn't be read.");
    return;
  }
  if (packed.size() > kMaxReplay) {
    newsFor(&sRunsSaid, "That replay is larger than a board keeps.");
    return;
  }
  postRun(board, frames, packed, name);
}

// a checked run's replay (packed) to the board, and the answer told
void postRun(int board, unsigned frames, const std::string& packed, const std::string& name) {
  const std::string url = relayHttps() + "/board?" + query(board) + "&frames=" + std::to_string(frames) +
                          "&name=" + percent(name);
  std::vector<uint8_t> out;
  int status = 0;
  std::string error;
  if (!port_http::post(url, packed, "application/octet-stream", out, status, 4096, error)) {
    newsFor(&sRunsSaid, "The relay couldn't be reached.");
    return;
  }
  const std::string text(out.begin(), out.end());
  int rank = 0;
  char id[32];
  if (status == 200 && std::sscanf(text.c_str(), "ok %31s %d", id, &rank) == 2) {
    char line[200];
    std::snprintf(line, sizeof(line), portTr("Uploaded: number %d on the board."), rank);
    news(line);
    refreshBoard(board);
  } else {
    newsFor(&sRunsSaid, refusal(text, status));
  }
}

void download(int board, std::string id, bool race) {
  const std::string url = relayHttps() + "/replay?" + query(board) + "&id=" + id;
  std::vector<uint8_t> packed;
  std::string error, bytes;
  if (!port_http::fetch(url, packed, kMaxReplay, error, "application/octet-stream")) {
    newsFor(&sWatchSaid, error.find("404") != std::string::npos ? "That run isn't on the board any more."
                                                                 : "The replay couldn't be downloaded.");
    return;
  }
  if (!inflateAll(packed.data(), packed.size(), bytes, 64u << 20)) {
    newsFor(&sWatchSaid, "The replay couldn't be downloaded.");
    return;
  }
  const std::string dir = replayDir() + "/boards";
  SDL_CreateDirectory(dir.c_str());
  const std::string path = dir + "/" + boardKey(board) + "-" + id + ".pcreplay";
  if (!portfile::writeAll(path, bytes.data(), bytes.size())) {
    newsFor(&sWatchSaid, "The replay couldn't be saved.");
    return;
  }
  if (race && !port_replay::hasGhost(path)) {
    newsFor(&sWatchSaid, "This run was sent without its ghost: watch it to its end once and its ghost is kept, then "
                         "race it.");
    return;
  }
  std::lock_guard<std::mutex> lock(sLock);
  sBusy = false;
  sNews.clear();
  sPlayPath = path;
  sPlayEntry = std::to_string(board) + ":" + id;
  sPlayRace = race;
}

void check(int board, std::string id, unsigned frames) {
  const std::string url = relayHttps() + "/check?" + query(board) + "&id=" + id;
  std::vector<uint8_t> out;
  int status = 0;
  std::string error;
  if (port_http::post(url, std::to_string(frames > 0 ? frames : 1), "text/plain", out, status, 1024, error) &&
      status == 200) {
    std::printf("[boards] check of %s told the relay: %.*s", id.c_str(), int(out.size()), out.data());
    std::fflush(stdout);
  }
}

// --- this device's runs, and its checks ---

struct Run {
  std::string path, name, date;
  int board = 0;
  unsigned frames = 0;
  bool done = false;
  std::string checked; // "ok", "fail" or ""
};
std::vector<Run> sRuns;
bool sRunsListed;

std::string checkedFile() { return replayDir() + "/checked.txt"; }

// path -> "ok" / "fail" (the last check's)
std::string checkedOf(const std::string& path) {
  const std::string text = readFile(checkedFile());
  std::string result;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    const std::string line = text.substr(at, end - at);
    at = end + 1;
    const size_t tab = line.find('\t');
    if (tab != std::string::npos && line.substr(tab + 1) == path) {
      result = line.substr(0, tab);
    }
  }
  return result;
}

void markChecked(const std::string& path, bool ok) {
  if (FILE* f = portFopen(checkedFile().c_str(), "a")) {
    std::fprintf(f, "%s\t%s\n", ok ? "ok" : "fail", path.c_str());
    std::fclose(f);
  }
}

void listRuns() {
  sRunsListed = true;
  sRuns.clear();
  const std::string dir = replayDir();
  int count = 0;
  if (char** found = SDL_GlobDirectory(dir.c_str(), "*.pcreplay", 0, &count)) {
    for (int i = 0; i < count; i++) {
      Run r;
      bool done = false;
      std::string game, version;
      r.path = dir + "/" + found[i];
      if (port_replay::boardRun(r.path, r.board, r.frames, done, r.name, r.date, game, version) && done &&
          game == gameId() && (version == portBuildVersion() || port_replay::samePlay(r.path))) {
        // (this version's, or another build's of the same game logic: it plays in step here, replay_compat.h)
        r.done = done;
        r.checked = checkedOf(r.path);
        sRuns.push_back(r);
      }
    }
    SDL_free(found);
  }
  std::sort(sRuns.begin(), sRuns.end(), [](const Run& a, const Run& b) { return a.date > b.date; });
}

// --- the playback's check (each presented frame) ---

void playbackFrame() {
  static bool sDone;
  int board = -1, done = 0;
  unsigned frames = 0;
  if (sDone || !portReplayPlayingBoard(&board, &frames, &done)) {
    return;
  }
  const int state = portBoardRunState();
  if (state != PORT_BOARD_RUN_DONE && state != PORT_BOARD_RUN_FAILED && !portReplayFinished()) {
    return;
  }
  sDone = true;
  const unsigned took = portBoardRunFrames();
  const bool ok = done && state == PORT_BOARD_RUN_DONE && took == frames;
  const std::string path = portReplayPlayingPath();
  markChecked(path, ok);
  std::printf("[boards] check: %s (%u frames, the replay says %u)\n", ok ? "same" : "differs", took, frames);
  std::fflush(stdout);
  char line[240];
  if (ok) {
    std::snprintf(line, sizeof(line), portTr("Checked: the run took the same %s here."), clock(took, board).c_str());
  } else {
    std::snprintf(line, sizeof(line), "%s", portTr("Checked: the run didn't play out the same here."));
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    sNews = line;
  }
  if (const char* entry = SDL_getenv("TTYD_BOARD_ENTRY"); entry != nullptr && std::strchr(entry, ':') != nullptr) {
    const int b = std::atoi(entry);
    const std::string id = std::strchr(entry, ':') + 1;
    if (b >= 0 && b < PORT_BOARD_COUNT && id.size() < 32) {
      portDetach(check, b, id, state == PORT_BOARD_RUN_DONE ? took : 0);
    }
  } else if (SDL_getenv("TTYD_BOARD_UPLOAD") != nullptr && ok) {
    {
      std::lock_guard<std::mutex> lock(sLock);
      sNews = std::string(line) + " " + portTr("Uploading...");
      sBusy = true;
    }
    portDetach(upload, board, took, path, std::string(portOnlineMenuName()));
  }
}

void overlay(int pageOpen) {
  (void)pageOpen;
  playbackFrame();
  {
    // tests: $TTYD_BOARD_POST_TEST=<board>:<frames>, once, a run put on that board as Check and upload puts a
    // checked one (the same request and answer: postRun), its replay a stand-in's few bytes (the check's playback
    // is the replay tests'); with $TTYD_RELAY_HTTP the local worker answers (tools/port/relay_http_standin.mjs)
    static bool sPosted;
    const char* post = SDL_getenv("TTYD_BOARD_POST_TEST");
    if (!sPosted && post != nullptr && std::strchr(post, ':') != nullptr && !relayHttps().empty()) {
      sPosted = true;
      const int b = std::atoi(post);
      const long frames = std::atol(std::strchr(post, ':') + 1);
      std::string packed;
      if (b >= 0 && b < PORT_BOARD_COUNT && frames > 0 && deflateAll("a test's run: not a real replay", packed)) {
        std::printf("[boards] test: a run of %ld frames to board %d\n", frames, b);
        std::fflush(stdout);
        portDetach(postRun, b, unsigned(frames), packed, std::string("Test Runner"));
      }
    }
  }
  {
    std::string path, entry;
    bool race;
    {
      std::lock_guard<std::mutex> lock(sLock);
      path.swap(sPlayPath);
      entry.swap(sPlayEntry);
      race = sPlayRace;
    }
    if (!path.empty() && race && !portReplayRestartRace(path.c_str())) {
      newsFor(&sWatchSaid, "The game can't start again here to race it.");
    } else if (!path.empty() && !race && !portReplayRestartPlay(path.c_str(), "TTYD_BOARD_ENTRY", entry.c_str())) {
      newsFor(&sWatchSaid, "The game can't start again here to play it.");
    }
  }
}

// the run's label: the game's edged text top left, under the replay's label (replay.cpp's: its line and up to two
// more), posted in the game's frame (port/ui_kit.h)
void label() {
  int board = -1, done = 0;
  unsigned frames = 0;
  std::string text;
  if (portReplayPlayingBoard(&board, &frames, &done)) {
    std::lock_guard<std::mutex> lock(sLock);
    text = sNews;
    if (text.empty()) {
      char line[200];
      std::snprintf(line, sizeof(line), portTr("%s: %s so far (the run: %s)"), portTr(portBoardTitle(board)),
                    clock(portBoardRunFrames()).c_str(), clock(frames, board).c_str());
      text = line;
    }
  } else if (portReplayRecording() && portBoardRunBoard() >= 0) {
    const int state = portBoardRunState();
    char line[200];
    std::snprintf(line, sizeof(line), "%s: %s", portTr(portBoardTitle(portBoardRunBoard())),
                  state == PORT_BOARD_RUN_ARMED
                      ? portTr(portBoardRunBoard() == PORT_BOARD_PIT ? "the clock starts on floor 1"
                                                                     : "starting in the field")
                      : clock(portBoardRunFrames()).c_str());
    text = line;
  } else {
    return;
  }
  // right under the replay's line while recording (it has no second line then); 56 under it in a playback, past
  // its out-of-step lines. A fixed 56 put it on a battle's command ring round Mario (r56 uis17_board_label_rush_mid)
  const float under = portReplayRecording() ? 24.f * 0.8f + 2.f : 56.f;
  portUiPostText("boardlabel", -portUiSafeHalfWidth() + 16.f, portUiTopClearCorner(1, 8.f) - under, 0.7f, 0xFFE696FFu,
                 PORT_UI_EDGE, 0.f, portUiGameTextMade(text.c_str())); // (made of translations)
}

// --- the section ---

void section(int inGame) {
  (void)inGame;
  static bool sOpened[PORT_BOARD_COUNT];
  if (relayHttps().empty()) {
    hint("Leaderboards need the online relay, which this build has none of.");
    return;
  }
  // the board
  const char* names[PORT_BOARD_COUNT];
  for (int i = 0; i < boardCount(); i++) {
    names[i] = portTr(portBoardTitle(boardAt(i)));
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
  int place = boardPlace(sPicked);
  ImGui::Combo(portTrLabel("Board##boards"), &place, names, boardCount());
  sPicked = boardAt(std::clamp(place, 0, boardCount() - 1));
  if (!sOpened[sPicked]) {
    sOpened[sPicked] = true;
    refreshBoard(sPicked); // (as it's first shown, and on Refresh: never polled)
  }
  portui::sameLineOrButton(portTrLabel("Refresh##boards"));
  if (ImGui::Button(portTrLabel("Refresh##boards"))) {
    refreshBoard(sPicked);
  }
  Board board;
  std::string newsText;
  bool busy;
  {
    std::lock_guard<std::mutex> lock(sLock);
    board = sBoards[sPicked];
    newsText = sNews;
    busy = sBusy;
  }
  if (board.state == LOADING) {
    hint("Fetching the board...");
  } else if (board.state == OLD_RELAY) {
    hint("Leaderboards aren't on this relay yet.");
  } else if (board.state == FAILED) {
    hint("The board couldn't be fetched.");
  } else if (board.entries.empty()) {
    hint("No runs on this board yet: be the first.");
  } else if (ImGui::BeginTable("##board", 5, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
    for (int i = 0; i < int(board.entries.size()); i++) {
      const Entry& e = board.entries[i];
      ImGui::TableNextRow();
      ImGui::TableNextColumn();
      ImGui::Text("%d.", i + 1);
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(e.name.c_str());
      ImGui::TableNextColumn();
      ImGui::TextUnformatted(clock(e.frames).c_str());
      ImGui::TableNextColumn();
      if (e.fails > 0) {
        ImGui::Text(portTr("checked by %d, differed for %d"), e.checks, e.fails);
      } else {
        ImGui::Text(portTr("checked by %d"), e.checks);
      }
      ImGui::TableNextColumn();
      ImGui::PushID(i);
      ImGui::BeginDisabled(busy || !portReplayCanRestart());
      if (ImGui::SmallButton(portTrLabel("Watch##board_watch"))) {
        {
          std::lock_guard<std::mutex> lock(sLock);
          sBusy = true;
          sWatchSaid = nullptr;
          sNews = portTr("Downloading the replay...");
        }
        portDetach(download, sPicked, e.id, false);
      }
      ImGui::SameLine();
      if (portLabOn("ghost_races") && ImGui::SmallButton(portTrLabel("Race its ghost##board_race"))) {
        {
          std::lock_guard<std::mutex> lock(sLock);
          sBusy = true;
          sWatchSaid = nullptr;
          sNews = portTr("Downloading the replay...");
        }
        portDetach(download, sPicked, e.id, true);
      }
      ImGui::EndDisabled();
      ImGui::PopID();
    }
    ImGui::EndTable();
    hint("Watch plays the run's replay (the game starts again); as it ends, this game tells the board whether "
         "it played out the same here.");
    if (portLabOn("ghost_races")) {
      hint("Race its ghost: the game starts again from the run's start with you in control, and the run's Mario "
           "runs beside you, see-through. Each room says how far ahead or behind you are.");
    }
  }
  if (!newsText.empty()) {
    ImGui::TextWrapped("%s", newsText.c_str());
  }

  // a run of one's own
  ImGui::Dummy(ImVec2(0, ImGui::GetFontSize() * 0.4f));
  ImGui::TextUnformatted(portTr("Record a run"));
  ImGui::BeginDisabled(!portReplayCanRecordHere());
  if (ImGui::Button(portTrLabel("Restart and record a run##board_record"))) {
    portReplayRestartForBoard(sPicked, portBoardTitle(sPicked));
  }
  ImGui::EndDisabled();
  hint(recordHint(sPicked));
  if (!portReplayCanRecordHere()) {
    hint("Recording needs a file in play (quick resume's save) and a game that can start "
         "itself again (not on phones and tablets).");
  }

  ImGui::Dummy(ImVec2(0, ImGui::GetFontSize() * 0.4f));
  ImGui::TextUnformatted(portTr("Your runs"));
  if (!sRunsListed) {
    listRuns();
  }
  portui::sameLineOrSmallButton(portTrLabel("Refresh##board_runs"));
  if (ImGui::SmallButton(portTrLabel("Refresh##board_runs"))) {
    listRuns();
  }
  int shown = 0;
  for (int i = 0; i < int(sRuns.size()); i++) {
    const Run& r = sRuns[i];
    if (r.board != sPicked) {
      continue;
    }
    shown++;
    ImGui::PushID(i);
    ImGui::Text("%s  %s  (%s)", clock(r.frames).c_str(), r.date.c_str(),
                r.checked == "ok" ? portTr("checked") : r.checked == "fail" ? portTr("didn't play out the same")
                                                                             : portTr("not checked yet"));
    portui::sameLineOrSmallButton(portTrLabel("Check and upload##board_upload"));
    ImGui::BeginDisabled(busy || !portReplayCanRestart());
    if (ImGui::SmallButton(portTrLabel("Check and upload##board_upload"))) {
      portReplayRestartPlay(r.path.c_str(), "TTYD_BOARD_UPLOAD", "1");
    }
    ImGui::EndDisabled();
    ImGui::PopID();
  }
  if (shown == 0) {
    hint("None for this board yet (finished runs of this version are kept in the replays folder).");
  } else {
    hint("Check and upload plays the run back (the game starts again): only a run that plays out the same "
         "goes on the board, with your name from the Online tab.");
  }
}

// --- the Start menu's form (port/include/port/pause_forms.h): this device's own (its relay, its files),
// so online and in replays it is one dimmed row ---

bool sFormOpened[PORT_BOARD_COUNT]; // fetched once as the Start menu first shows the board
int sWatchPick, sRunPick;           // the board's entry and this device's run chosen

// text for the game's font: Latin-1 (the US and EU releases), ASCII on the JP one ('?' for the rest)
std::string gameText(const std::string& utf8) {
  std::string out;
  for (size_t i = 0; i < utf8.size(); i++) {
    const unsigned char c = static_cast<unsigned char>(utf8[i]);
    if (c < 0x80) {
      out += c == '<' ? '(' : c == '>' ? ')' : char(c);
    } else if (PORT_GAME_ID[3] != 'J' && (c == 0xC2 || c == 0xC3) && i + 1 < utf8.size()) {
      out += char(((c & 0x03) << 6) | (static_cast<unsigned char>(utf8[++i]) & 0x3F));
    } else if ((c & 0xC0) == 0xC0) { // (a letter the font hasn't: one mark for it)
      out += '?';
    }
  }
  return out;
}

Board formBoard() {
  std::lock_guard<std::mutex> lock(sLock);
  return sBoards[sPicked];
}

int boardLines(char (*out)[PORT_PAUSE_LINE], int max) {
  int n = 0;
  const Board board = formBoard();
  const char* state = board.state == LOADING     ? "Fetching the board..."
                      : board.state == OLD_RELAY ? "Leaderboards aren't on this relay yet."
                      : board.state == FAILED    ? "The board couldn't be fetched."
                      : board.entries.empty()    ? "No runs on this board yet: be the first."
                                                 : nullptr;
  std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", portTrGame(portBoardTitle(sPicked)));
  if (state != nullptr) {
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%s", portTrGame(state));
    return n;
  }
  for (int i = 0; i < int(board.entries.size()) && n < max; i++) {
    const Entry& e = board.entries[i];
    char checks[64];
    std::snprintf(checks, sizeof(checks), portTrGame("checked by %d"), e.checks);
    std::snprintf(out[n++], PORT_PAUSE_LINE, "%2d. %-14.14s %10s  %s", i + 1, gameText(e.name).c_str(),
                  clock(e.frames).c_str(), checks);
  }
  return n;
}

int boardButton(int button) {
  if (button == 'A') {
    refreshBoard(sPicked);
  }
  return 0;
}

const char* boardHelp() { return "{A} fetches the board again."; }

const PortPauseInfo kBoardInfo = {"Leaderboards", boardLines, boardButton, boardHelp, nullptr, nullptr, 0};

enum { kRowBoard, kRowShow, kRowWatch, kRowRace, kRowRecord, kRowRuns };

// this device's runs on the board shown
std::vector<int> boardRuns() {
  std::vector<int> out;
  for (int i = 0; i < int(sRuns.size()); i++) {
    if (sRuns[i].board == sPicked) {
      out.push_back(i);
    }
  }
  return out;
}

int boardRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 6) {
    return 0;
  }
  if (relayHttps().empty()) {
    out[n++] = portPauseRow("Board", "Leaderboards need the online relay, which this build has none of.", nullptr,
                            kRowBoard, PORT_PAUSE_ROW_DIM);
    return n;
  }
  sPicked = boardAt(boardPlace(sPicked));
  if (!sFormOpened[sPicked]) {
    sFormOpened[sPicked] = true;
    refreshBoard(sPicked); // (as it's first shown, and on the board's page: never polled)
  }
  if (!sRunsListed) {
    listRuns();
  }
  PortPauseRow b = portPauseRow("Board", "Left and right choose the board.", nullptr, kRowBoard);
  std::snprintf(b.value, sizeof(b.value), "%s", portTrGame(portBoardTitle(sPicked)));
  out[n++] = b;
  out[n++] = portPauseRow("See the board", "Its ten best runs, and how many games checked each.", nullptr, kRowShow);
  bool busy;
  const char *watchSaid, *runsSaid;
  {
    std::lock_guard<std::mutex> lock(sLock);
    busy = sBusy;
    watchSaid = sWatchSaid;
    runsSaid = sRunsSaid;
  }
  const Board board = formBoard();
  const int entries = int(board.entries.size());
  sWatchPick = entries > 0 ? std::clamp(sWatchPick, 0, entries - 1) : 0;
  // (a download under way, or the last one that couldn't play: said on the row, the full page's news)
  PortPauseRow w = portPauseRow("Watch a run",
                                busy ? "Wait: a download or upload is under way."
                                : watchSaid != nullptr
                                    ? watchSaid
                                    : "Left and right choose a run; it plays as the game starts again, and "
                                      "this game tells the board whether it played out the same here.",
                                nullptr, kRowWatch,
                                entries > 0 && !busy && portReplayCanRestart() ? PORT_PAUSE_ROW_CONFIRM
                                                                               : PORT_PAUSE_ROW_DIM);
  if (entries > 0) {
    const Entry& e = board.entries[sWatchPick];
    std::snprintf(w.value, sizeof(w.value), "%d. %.16s %s", sWatchPick + 1, gameText(e.name).c_str(),
                  clock(e.frames).c_str());
  }
  out[n++] = w;
  // (the same run as Watch's: left and right on either choose it)
  PortPauseRow race = portPauseRow("Race a run's ghost",
                                   busy ? "Wait: a download or upload is under way."
                                   : watchSaid != nullptr
                                       ? watchSaid
                                       : "Left and right choose a run; the game starts again from its start with you "
                                         "in control and its Mario beside you, see-through. Each room says how far "
                                         "ahead or behind you are.",
                                   nullptr, kRowRace,
                                   entries > 0 && !busy && portReplayCanRestart() ? PORT_PAUSE_ROW_CONFIRM
                                                                                  : PORT_PAUSE_ROW_DIM);
  std::snprintf(race.value, sizeof(race.value), "%s", w.value);
  if (portLabOn("ghost_races")) {
    out[n++] = race;
  }
  out[n++] = portPauseRow("Restart and record a run",
                          recordHint(sPicked), nullptr, kRowRecord, portReplayCanRecordHere() ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  const std::vector<int> runs = boardRuns();
  sRunPick = runs.empty() ? 0 : std::clamp(sRunPick, 0, int(runs.size()) - 1);
  PortPauseRow r = portPauseRow("Check and upload",
                                runsSaid != nullptr
                                    ? runsSaid
                                    : "Check and upload plays the run back (the game starts again): only "
                                      "a run that plays out the same goes on the board, with your name from the "
                                      "Online tab.",
                                nullptr, kRowRuns,
                                !runs.empty() && !busy && portReplayCanRestart() ? PORT_PAUSE_ROW_CONFIRM
                                                                                 : PORT_PAUSE_ROW_DIM);
  if (!runs.empty()) {
    const Run& run = sRuns[runs[sRunPick]];
    std::snprintf(r.value, sizeof(r.value), "%s %s %s", clock(run.frames).c_str(), run.date.c_str(),
                  run.checked == "ok" ? "*" : "");
  } else {
    std::snprintf(r.value, sizeof(r.value), "%s", portTrGame("None"));
  }
  out[n++] = r;
  return n;
}

const char* boardAct(int id, int dir) {
  const int step = dir < 0 ? -1 : 1;
  if (id == kRowBoard && !relayHttps().empty()) {
    sPicked = boardAt((boardPlace(sPicked) + step + boardCount()) % boardCount());
    sWatchPick = sRunPick = 0;
    return nullptr;
  }
  if ((id == kRowWatch || id == kRowRace) && dir != 0) {
    const int entries = int(formBoard().entries.size());
    sWatchPick = entries > 0 ? (sWatchPick + step + entries) % entries : 0;
    return nullptr;
  }
  if (id == kRowRuns && dir != 0) {
    const int runs = int(boardRuns().size());
    sRunPick = runs > 0 ? (sRunPick + step + runs) % runs : 0;
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (id == kRowShow) {
    portPauseInfoOpen(&kBoardInfo);
    return nullptr;
  }
  if (id == kRowBoard) {
    return "Leaderboards need the online relay, which this build has none of.";
  }
  if (gPortCompanionMenu) {
    return portPauseSecondScreenAct(id, dir);
  }
  if (id == kRowRecord) {
    if (!portReplayCanRecordHere()) {
      return "Recording needs a file in play (quick resume's save) and a game that can start itself again (not on "
             "phones and tablets).";
    }
    portReplayRestartForBoard(sPicked, portBoardTitle(sPicked));
    return nullptr;
  }
  if (id == kRowRace && !portLabOn("ghost_races")) {
    return nullptr;
  }
  if (id == kRowWatch || id == kRowRace) {
    const Board board = formBoard();
    if (board.entries.empty() || sWatchPick >= int(board.entries.size())) {
      return "No runs on this board yet.";
    }
    if (!portReplayCanRestart()) {
      return "The game can't start again here to play it.";
    }
    {
      std::lock_guard<std::mutex> lock(sLock);
      if (sBusy) {
        return "Wait: a download or upload is under way.";
      }
      sBusy = true;
      sWatchSaid = nullptr;
      sNews = portTr("Downloading the replay...");
    }
    portDetach(download, sPicked, board.entries[sWatchPick].id, id == kRowRace);
    return "Downloading the replay...";
  }
  if (id == kRowRuns) {
    const std::vector<int> runs = boardRuns();
    if (runs.empty()) {
      return "None for this board yet (finished runs of this version are kept in the replays folder).";
    }
    if (!portReplayCanRestart()) {
      return "The game can't start again here to play it.";
    }
    {
      std::lock_guard<std::mutex> lock(sLock);
      sRunsSaid = nullptr;
    }
    if (!portReplayRestartPlay(sRuns[runs[sRunPick]].path.c_str(), "TTYD_BOARD_UPLOAD", "1")) {
      return "The game can't start again here to play it.";
    }
  }
  return nullptr;
}

const PortPauseForm kBoardForm = {"Modes", "Leaderboards", boardRows, boardAct, PORT_PAUSE_FORM_OWN};

// the Playbill's "Race the best ghost" (port/include/port/boards.h): the board fetched again, its first run's
// replay downloaded, then raced as the page's Race its ghost does (overlay starts it on the main thread)
void raceBest(int board) {
  fetchBoard(board, relayHttps() + "/board?" + query(board));
  std::string id;
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (!sBoards[board].entries.empty()) {
      id = sBoards[board].entries[0].id;
    }
  }
  if (id.empty()) {
    newsFor(&sWatchSaid, "No run is on this chapter's board yet: record one and be the first.");
    return;
  }
  download(board, id, true);
}

struct Register {
  Register() {
    portPauseAddForm(&kBoardForm);
    portSettingsAddSection("Modes", "Leaderboards", nullptr, 0, section,
                           "leaderboard leaderboards board times ranking speedrun replay boss rush pit 100 trials");
    portSettingsAddOverlay(overlay, nullptr);
    portUiAddPoster(label);
  }
} sRegister;

} // namespace

extern "C" int portBoardsRaceBest(int board, const char** why) {
  if (board < 0 || board >= PORT_BOARD_COUNT || !boardShown(board)) {
    *why = "Chapter boards are off: Settings, Modes, Story.";
    return 0;
  }
  if (relayHttps().empty()) {
    *why = "Leaderboards need the online relay, which this build has none of.";
    return 0;
  }
  if (!portLabOn("ghost_races")) {
    *why = "Ghost races are off.";
    return 0;
  }
  if (!portReplayCanRestart()) {
    *why = "The game can't start again here to race it.";
    return 0;
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (sBusy) {
      *why = "The board is busy: try again in a moment.";
      return 0;
    }
    sBusy = true;
    sWatchSaid = nullptr;
  }
  portDetach(raceBest, board);
  return 1;
}

// the last word on a race asked for (English, or NULL): the Playbill's help says it
extern "C" const char* portBoardsRaceSaid(void) {
  std::lock_guard<std::mutex> lock(sLock);
  return sWatchSaid;
}
