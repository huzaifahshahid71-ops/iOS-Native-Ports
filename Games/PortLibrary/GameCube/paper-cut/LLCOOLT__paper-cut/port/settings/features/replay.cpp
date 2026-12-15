// Replays (port/include/port/replay.h, docs/REPLAYS.md): the Practice tab's
// Replays section, and the file.
//
// Record: the game starts again (Restart now's machinery) from quick resume's
// save, where the player is, or from the title, and plays in lockstep (the
// game clock virtual from a base the file keeps, as online co-op's); from its
// first pad read every frame's input is kept (replay_pc.c). Stop and save
// writes <user>/replays/<name> <date>.pcreplay. Play: the game starts again
// with the replay's settings for that run (portSettingsSetForRun, as online's
// guest), its memory card in a folder of its own, its start save, its clock,
// and its input; Esc or B leaves (the game starts again as it was before).
//
// The file, little-endian ("bytes": a u32 length, then them):
//   "PCRPLAY1"; bytes Paper Cut's version, the disc's ID, the mods, the name,
//   the date; u64 the clock's base; u8 the start (0 the title, 1 a save),
//   u8 its card slot; bytes the settings ("key=value" lines: every one but
//   this device's own); u32 card files, each bytes name, bytes data; bytes
//   the start save (a .gci, or none); u32 frames; u32 runs, each u32 frames
//   and 2 x 16 bytes (both players' controllers, as online co-op's); u32
//   checks, each u32 frame and u64 fingerprint (every 600 frames); then,
//   optional, the ghost track ("GHST...") and a leaderboard run's "MODE"
//   trailer (u32 6, u8 the board, u8 finished, u32 the run's frames), then
//   Master Quest's set ("MQST", bytes its text, "" the curated one: the
//   playback plays it whatever master_quest_sets.txt has), then the built-in
//   randomizer's settings ("RAND", bytes their JSON: the open world's new
//   files and the classic randomizer's start take them, whatever this
//   player's randomizer.json has), then the file's format and game logic
//   ("VERS", u32 8, u32 format, u32 logic: port/include/port/replay_compat.h;
//   files before 0.6.0 have none, and are known by their version string).
#include "../../archipelago/ttyd_rando.h"
#include "port/mem_guard.h"
#include "port/boards.h"
#include "port/labs.h"
#include "port/translations.h"
#include "port/companion_menu.h"
#include "port/pause_forms.h"
#include "port/offscreen.h"
#include "port/lua_mods.h"
#include "port/mods.h"
#include "port/master_quest.h"
#include "port/build_id.h"
#include "port/playmodes.h"
#include "port/replay.h"
#include "port/replay_compat.h"
#include "port/restart.h"
#include "port/statesync.h"
#include "port/resume.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/versions.h"
#include "port/video_export.h"
#include "../settings_ui.h"
#include "../file_util.h"
#include "../device_keys.h"

#include <SDL3/SDL.h>
#include <aurora/card.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <utility>
#include <vector>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

using portui::hint;

extern "C" {
void CARDSetBasePath(const char* path, int chan); // Aurora (dolphin/card.h)
void portLockstepBegin(long long base);             // os_time_aurora.c
long long portRealTime(void);
void portRestartForReplay(void); // restart.cpp
int seqGetSeq(void);             // seqdrv.c (0 the logos)
}

namespace {

constexpr const char kMagic[8] = {'P', 'C', 'R', 'P', 'L', 'A', 'Y', '1'};
// three or four players: a pad count after the frames, then that many pads a run (older builds
// don't open these; a replay with controllers 3 and 4 never there is still written as PCRPLAY1)
constexpr const char kMagic2[8] = {'P', 'C', 'R', 'P', 'L', 'A', 'Y', '2'};

// controllers 3 and 4 are there in some run (the replay needs PCRPLAY2)
bool usesMorePads(const std::vector<PortReplayRun>& runs) {
  for (const PortReplayRun& run : runs) {
    for (int i = PORT_REPLAY_PADS_OLD; i < PORT_REPLAY_PADS; i++) {
      if (static_cast<signed char>(run.pads[i][10]) != -1) { // (the pad's err: PAD_ERR_NO_CONTROLLER)
        return true;
      }
    }
  }
  return false;
}
constexpr const char* kExt = ".pcreplay";

// this device's own (device_keys.h): never in a replay, never changed by one (the intro and PAL's
// 50 Hz, which a preset leaves alone, are the run's: they change the frames)
bool device(const std::string& key) { return portdevice::owns(key); }

// settings that change play, are on by default and came after replays did: settings.txt leaves a
// default out, so a recording names each one's value, and one a replay doesn't name is off, as it
// played before the setting was there
constexpr const char* kOnSince[] = {"luigi_high_jump"};

using portfile::readFile;

bool writeFile(const std::string& path, const std::string& data) {
  return portfile::writeAll(path, data); // (whole or not at all: a full disk keeps the old file)
}

// "key=value" lines -> key -> value
std::map<std::string, std::string> parseSettings(const std::string& text) {
  std::map<std::string, std::string> out;
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    std::string line = text.substr(at, end - at);
    at = end + 1;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const size_t eq = line.find('=');
    if (eq != std::string::npos && eq > 0) {
      out[line.substr(0, eq)] = line.substr(eq + 1);
    }
  }
  return out;
}

// --- the file's bytes ---

struct Writer {
  std::string b;
  void u8(unsigned v) { b.push_back(static_cast<char>(v)); }
  void u32(unsigned v) {
    for (int i = 0; i < 4; i++) {
      u8((v >> (8 * i)) & 255);
    }
  }
  void u64(unsigned long long v) {
    u32(static_cast<unsigned>(v));
    u32(static_cast<unsigned>(v >> 32));
  }
  void bytes(const std::string& s) {
    u32(static_cast<unsigned>(s.size()));
    b += s;
  }
};

struct Reader {
  const unsigned char* p;
  size_t left;
  bool ok = true;
  unsigned u8() {
    if (left < 1) {
      ok = false;
      return 0;
    }
    left--;
    return *p++;
  }
  unsigned u32() {
    unsigned v = 0;
    for (int i = 0; i < 4; i++) {
      v |= u8() << (8 * i);
    }
    return v;
  }
  unsigned long long u64() {
    const unsigned long long lo = u32();
    return lo | (static_cast<unsigned long long>(u32()) << 32);
  }
  std::string bytes() {
    const unsigned n = u32();
    if (!ok || n > left) {
      ok = false;
      return {};
    }
    std::string s(reinterpret_cast<const char*>(p), n);
    p += n;
    left -= n;
    return s;
  }
};

struct Replay {
  std::string version, game, mods, name, date;
  unsigned long long base = 0;
  unsigned start = 0, slot = 3;
  std::string settings;
  std::vector<std::pair<std::string, std::string>> card;
  std::string save;
  unsigned frames = 0;
  std::vector<PortReplayRun> runs;
  std::vector<PortReplayCheck> checks;
  std::string ghost; // the ghost track ("GHST...", ghost_aurora.c), or none: after the checks, older builds stop before it
  // a leaderboard run's (port/include/port/boards.h): its board (-1 none), whether it finished, its time in frames
  int board = -1;
  unsigned boardDone = 0, boardFrames = 0;
  // Master Quest's set as the recording had it (portMasterQuestSelectedText); none in older replays
  bool hasMasterQuest = false;
  std::string masterQuest;
  // the built-in randomizer's settings (ttyd_rando.h: the open world's new files, the classic's start); none in older replays
  bool hasRando = false;
  std::string rando;
  // the file's format and game logic (replay_compat.h): from its VERS trailer, or, in a file before it, its
  // format from its version string and its logic 0 (portReplayCompat places it by the version string)
  int format = PORT_REPLAY_FORMAT;
  int logic = PORT_GAME_LOGIC;
  // a later Paper Cut's file (a magic after PCRPLAY2): only its version string is read
  bool newerFile = false;
};

constexpr char kModeTag[4] = {'M', 'O', 'D', 'E'};
constexpr char kMasterQuestTag[4] = {'M', 'Q', 'S', 'T'};
constexpr char kRandoTag[4] = {'R', 'A', 'N', 'D'};
constexpr char kVersTag[4] = {'V', 'E', 'R', 'S'};

// the ghost track's length at p (ghost_aurora.c's layout), or left when it can't be told
size_t ghostLength(const unsigned char* p, size_t left) {
  auto at = [&](size_t o) -> unsigned {
    return o + 4 <= left ? unsigned(p[o]) | unsigned(p[o + 1]) << 8 | unsigned(p[o + 2]) << 16 | unsigned(p[o + 3]) << 24
                         : 0xFFFFFFFFu;
  };
  size_t o = 8;
  const unsigned maps = at(o);
  if (maps > 4096) {
    return left;
  }
  o += 4 + size_t(maps) * 16;
  const unsigned anims = at(o);
  if (anims > 4096) {
    return left;
  }
  o += 4 + size_t(anims) * 32;
  const unsigned samples = at(o);
  if (samples > 0x1000000) {
    return left;
  }
  o += 4 + size_t(samples) * 20;
  return o <= left ? o : left;
}

std::string encode(const Replay& r) {
  Writer w;
  const bool four = usesMorePads(r.runs);
  const int pads = four ? PORT_REPLAY_PADS : PORT_REPLAY_PADS_OLD;
  w.b.assign(four ? kMagic2 : kMagic, sizeof(kMagic));
  w.bytes(r.version);
  w.bytes(r.game);
  w.bytes(r.mods);
  w.bytes(r.name);
  w.bytes(r.date);
  w.u64(r.base);
  w.u8(r.start);
  w.u8(r.slot);
  w.bytes(r.settings);
  w.u32(static_cast<unsigned>(r.card.size()));
  for (const auto& [name, data] : r.card) {
    w.bytes(name);
    w.bytes(data);
  }
  w.bytes(r.save);
  w.u32(r.frames);
  if (four) {
    w.u8(static_cast<unsigned>(pads));
  }
  w.u32(static_cast<unsigned>(r.runs.size()));
  for (const PortReplayRun& run : r.runs) {
    w.u32(run.frames);
    w.b.append(reinterpret_cast<const char*>(run.pads), static_cast<size_t>(pads) * PORT_REPLAY_PAD_BYTES);
  }
  w.u32(static_cast<unsigned>(r.checks.size()));
  for (const PortReplayCheck& c : r.checks) {
    w.u32(c.frame);
    w.u64(c.hash);
  }
  w.b += r.ghost;
  if (r.board >= 0) {
    w.b.append(kModeTag, 4);
    w.u32(6);
    w.u8(static_cast<unsigned>(r.board));
    w.u8(r.boardDone);
    w.u32(r.boardFrames);
  }
  if (r.hasMasterQuest) {
    // (after MODE: builds before it stop at MODE, or at a tag that isn't MODE)
    w.b.append(kMasterQuestTag, 4);
    w.bytes(r.masterQuest);
  }
  if (r.hasRando) {
    // (after MQST: builds before it leave what follows MQST)
    w.b.append(kRandoTag, 4);
    w.bytes(r.rando);
  }
  // the format and the game logic, last (builds before it leave what follows RAND); an older file written
  // again (a board's upload) keeps its own logic, 0 when its version string doesn't place it
  w.b.append(kVersTag, 4);
  w.u32(8);
  w.u32(PORT_REPLAY_FORMAT);
  w.u32(static_cast<unsigned>(r.logic > 0 ? r.logic : 0));
  return w.b;
}

// headerOnly: up to the settings (the list's). A later Paper Cut's file (PCRPLAY3 on) is read as far as its
// version string (which every format keeps first), newerFile set: what it says why it can't play.
bool decode(const std::string& data, Replay& r, bool headerOnly = false) {
  const int magic = portReplayMagicNumber(reinterpret_cast<const unsigned char*>(data.data()), data.size());
  if (magic > 2) {
    Reader head{reinterpret_cast<const unsigned char*>(data.data()) + sizeof(kMagic), data.size() - sizeof(kMagic)};
    r.version = head.bytes();
    r.game = head.bytes();
    r.newerFile = true;
    r.format = PORT_REPLAY_FORMAT + 1;
    return head.ok;
  }
  if (data.size() < sizeof(kMagic) || (std::memcmp(data.data(), kMagic, sizeof(kMagic)) != 0 &&
                                       std::memcmp(data.data(), kMagic2, sizeof(kMagic2)) != 0)) {
    return false;
  }
  const bool four = std::memcmp(data.data(), kMagic2, sizeof(kMagic2)) == 0;
  Reader rd{reinterpret_cast<const unsigned char*>(data.data()) + sizeof(kMagic), data.size() - sizeof(kMagic)};
  r.version = rd.bytes();
  r.game = rd.bytes();
  r.mods = rd.bytes();
  r.name = rd.bytes();
  r.date = rd.bytes();
  r.base = rd.u64();
  r.start = rd.u8();
  r.slot = rd.u8();
  // (a file before the VERS trailer: 0.3.0's or 0.4.x/0.5.x's layout, its logic placed by its version string)
  r.format = portReplayFormatOf(r.version.c_str());
  r.logic = 0;
  if (headerOnly || !rd.ok) {
    return rd.ok;
  }
  r.settings = rd.bytes();
  const unsigned files = rd.u32();
  for (unsigned i = 0; i < files && rd.ok; i++) {
    std::string name = rd.bytes();
    std::string bytes = rd.bytes();
    r.card.emplace_back(std::move(name), std::move(bytes));
  }
  r.save = rd.bytes();
  r.frames = rd.u32();
  const unsigned pads = four ? rd.u8() : PORT_REPLAY_PADS_OLD;
  if (pads < PORT_REPLAY_PADS_OLD || pads > PORT_REPLAY_PADS) {
    return false;
  }
  const size_t bytes = static_cast<size_t>(pads) * PORT_REPLAY_PAD_BYTES;
  const unsigned runs = rd.u32();
  for (unsigned i = 0; i < runs && rd.ok; i++) {
    PortReplayRun run{};
    run.frames = rd.u32();
    if (rd.left < bytes) {
      rd.ok = false;
      break;
    }
    std::memcpy(run.pads, rd.p, bytes);
    for (unsigned k = pads; k < PORT_REPLAY_PADS; k++) {
      run.pads[k][10] = 0xFF; // (not in the file: no controller there, PAD_ERR_NO_CONTROLLER)
    }
    rd.p += bytes;
    rd.left -= bytes;
    r.runs.push_back(run);
  }
  const unsigned checks = rd.u32();
  for (unsigned i = 0; i < checks && rd.ok; i++) {
    PortReplayCheck c{};
    c.frame = rd.u32();
    c.hash = rd.u64();
    r.checks.push_back(c);
  }
  if (rd.ok && portGhostHasTrack(rd.p, rd.left)) {
    const size_t n = ghostLength(rd.p, rd.left);
    r.ghost.assign(reinterpret_cast<const char*>(rd.p), n);
    rd.p += n;
    rd.left -= n;
  }
  if (rd.ok && rd.left >= 8 && std::memcmp(rd.p, kModeTag, 4) == 0) {
    rd.p += 4;
    rd.left -= 4;
    const unsigned size = rd.u32();
    if (size >= 6 && size <= rd.left) {
      const unsigned board = rd.u8();
      r.boardDone = rd.u8();
      r.boardFrames = rd.u32();
      r.board = board < PORT_BOARD_COUNT ? int(board) : -1;
      rd.p += size - 6; // (a longer trailer from a later build: the rest skipped)
      rd.left -= size - 6;
    }
  }
  if (rd.ok && rd.left >= 8 && std::memcmp(rd.p, kMasterQuestTag, 4) == 0) {
    rd.p += 4;
    rd.left -= 4;
    Reader mq = rd;
    std::string text = mq.bytes();
    if (mq.ok) {
      r.masterQuest = std::move(text);
      r.hasMasterQuest = true;
      rd = mq;
    }
  }
  if (rd.ok && rd.left >= 8 && std::memcmp(rd.p, kRandoTag, 4) == 0) {
    rd.p += 4;
    rd.left -= 4;
    Reader rr = rd;
    std::string text = rr.bytes();
    if (rr.ok) {
      r.rando = std::move(text);
      r.hasRando = true;
      rd = rr;
    }
  }
  if (rd.ok && rd.left >= 16 && std::memcmp(rd.p, kVersTag, 4) == 0) {
    Reader vr{rd.p + 4, rd.left - 4};
    const unsigned size = vr.u32();
    if (vr.ok && size >= 8 && size <= vr.left) {
      const unsigned format = vr.u32();
      const unsigned logic = vr.u32();
      r.format = format > 0 && format < 0x10000 ? int(format) : PORT_REPLAY_FORMAT + 1;
      r.logic = logic < 0x10000 ? int(logic) : 0x10000;
      vr.p += size - 8; // (a longer trailer from a later build: the rest skipped)
      vr.left -= size - 8;
      rd = vr;
    }
  }
  return rd.ok;
}

// --- across versions (replay_compat.h) ---

PortReplayCompat compatOf(const Replay& r) {
  if (r.newerFile) {
    return PORT_REPLAY_NEWER_FORMAT;
  }
  return portReplayCompat(r.format, r.logic, r.version.c_str(), portBuildVersion());
}

// why a replay of this compat can't be played here, in plain words (empty: it can)
std::string refusal(const Replay& r, PortReplayCompat compat) {
  char text[400];
  switch (compat) {
  case PORT_REPLAY_OLDER_LOGIC:
    std::snprintf(text, sizeof(text),
                  portTr("Made with Paper Cut %s, whose game plays differently from this version: it can't be "
                         "played here. Paper Cut %s plays it."),
                  r.version.c_str(), r.version.c_str());
    return text;
  case PORT_REPLAY_NEWER_LOGIC:
  case PORT_REPLAY_NEWER_FORMAT:
    std::snprintf(text, sizeof(text), portTr("Made with a newer Paper Cut (%s): update to play it."),
                  r.version.c_str());
    return text;
  default:
    return {};
  }
}

// --- where things are ---

std::string replayDir() { return std::string(portSettingsUserPath()) + "/replays"; }
std::string playDir() { return replayDir() + "/.playback"; } // a playback's card and save

std::string gameId() {
  char id[8];
  std::snprintf(id, sizeof(id), "%.6s", portVersionSelf()->id);
  return id;
}

// the card's folder of this game (Aurora's GCI folder) under base, or Aurora's own
std::string cardDir(const char* base) {
  char path[1024];
  char game[5];
  std::memcpy(game, portVersionSelf()->id, 4);
  game[4] = '\0';
  aurora_card_get_path(game, AURORA_CARD_GCI_DIRECTORY, 0, path, sizeof(path));
  std::string dir = path;
  if (base != nullptr) {
    // either may end in a separator (SDL_GetPrefPath's does): joined with exactly one
    const std::string user = portfile::trimTrailing(portSettingsUserPath());
    // (no user folder known yet: "" would match every path, and back() of it is undefined)
    if (!user.empty() && dir.compare(0, user.size(), user) == 0 &&
        (dir.size() == user.size() || portfile::isSeparator(dir[user.size()]) || portfile::isSeparator(user.back()))) {
      dir = portfile::join(base, dir.substr(user.size()));
    }
  }
  return dir;
}

std::string modsList() {
  // the mods on that change the game, as online play compares them (port/include/port/mods.h):
  // not the mods folder's bookkeeping, mods turned off or draw-only ones
  std::string list = portModsOnlineList();
  // the Lua mods' files too (a replay plays the same only with the same Lua)
  if (const char* lua = portLuaHash(); lua[0] != '\0') {
    list += std::string("|lua:") + lua;
  }
  // the player's translation: its text decides when a window's done, so a replay plays the same only with it
  // (port/include/port/translations.h)
  if (const char* tr = portTranslationReplayToken(); tr[0] != '\0') {
    list += std::string("|") + tr;
  }
  return list;
}

std::string now(bool forFile) {
  SDL_Time t = 0;
  SDL_DateTime dt{};
  SDL_GetCurrentTime(&t);
  SDL_TimeToDateTime(t, &dt, true);
  char text[40];
  std::snprintf(text, sizeof(text), forFile ? "%04d-%02d-%02d %02d.%02d.%02d" : "%04d-%02d-%02d %02d:%02d:%02d",
                dt.year, dt.month, dt.day, dt.hour, dt.minute, dt.second);
  return text;
}

// a name as a file's: no path or reserved characters
std::string fileSafe(const std::string& name) {
  std::string out;
  for (char c : name) {
    out += std::strchr("\\/:*?\"<>|", c) != nullptr || static_cast<unsigned char>(c) < 32 ? '_' : c;
  }
  while (!out.empty() && (out.back() == ' ' || out.back() == '.')) {
    out.pop_back();
  }
  return out.empty() ? "Replay" : out;
}

std::string frameTime(unsigned frames) {
  const unsigned s = frames / 60;
  char text[32];
  std::snprintf(text, sizeof(text), "%u:%02u:%02u", s / 3600, s / 60 % 60, s % 60);
  return text;
}

// --- a ghost kept beside a replay that has none (ghost_aurora.c's portGhostMakeFromPlayback) ---
//
// A replay from before ghost tracks, or a leaderboard run sent without one, gets one by being watched to its end
// in step: its Mario is kept as the playback plays and written to <file>.ghost (the same "GHST" bytes a recording
// puts in the file), which the race takes when the file has none of its own.

std::string sidecarPath(const std::string& path) { return path + ".ghost"; }

std::string sidecarGhost(const std::string& path) {
  std::string g = readFile(sidecarPath(path));
  if (!portGhostHasTrack(reinterpret_cast<const unsigned char*>(g.data()), g.size())) {
    g.clear();
  }
  return g;
}

// this replay's ghost: its own track, else the one kept beside it ("" none)
std::string ghostOf(const std::string& path, const Replay& r) { return !r.ghost.empty() ? r.ghost : sidecarGhost(path); }

// --- this run's replay ---

Replay sRec;          // recording: what the file will hold (the start)
Replay sPlay;         // playback: the file's
std::string sPlayPath;
bool sMakingGhost; // this playback keeps its Mario for a ghost (the file has none of its own nor beside it)
bool sVersionDiffers, sModsDiffer;
char sName[64] = "Replay";
std::string sMessage;
std::string sSavedPath;
// the next start's environment (portReplayRestartEnv): name -> value
std::vector<std::pair<std::string, std::string>> sNextEnv;

std::string stopAndSave() {
  if (!portReplayRecording()) {
    return {};
  }
  portReplayRecordEnd();
  size_t runCount = 0, checkCount = 0;
  const PortReplayRun* runs = portReplayRuns(&runCount);
  const PortReplayCheck* checks = portReplayChecks(&checkCount);
  sRec.runs.assign(runs, runs + runCount);
  sRec.checks.assign(checks, checks + checkCount);
  sRec.frames = portReplayFrame();
  sRec.name = sName[0] != '\0' ? sName : "Replay";
  sRec.ghost.assign(portGhostBlob(nullptr, 0), '\0'); // where Mario was, for ghost races
  if (!sRec.ghost.empty()) {
    portGhostBlob(reinterpret_cast<unsigned char*>(sRec.ghost.data()), sRec.ghost.size());
  }
  if (SDL_getenv("TTYD_REPLAY_NO_GHOST") != nullptr) {
    sRec.ghost.clear(); // tests: a replay as builds before ghost tracks wrote it (its ghost made by a playback)
  }
  std::string path;
  if (const char* out = SDL_getenv("TTYD_REPLAY_OUT")) { // tests: here
    path = out;
  } else {
    SDL_CreateDirectory(replayDir().c_str());
    path = replayDir() + "/" + fileSafe(sRec.name) + " " + now(true) + kExt;
  }
  if (!writeFile(path, encode(sRec))) {
    std::fprintf(stdout, "[replay] couldn't write %s: %s\n", path.c_str(), SDL_GetError());
    sMessage = portTr("The replay couldn't be saved.");
    return {};
  }
  std::printf("[replay] saved %s (%u frames)\n", path.c_str(), sRec.frames);
  std::fflush(stdout);
  sSavedPath = path;
  sMessage = std::string(portTr("Replay saved:")) + " " + path;
  return path;
}

// the recording's start, at start-up: what the playback needs to start the same
void beginRecording() {
  sRec = Replay{};
  sRec.version = portBuildVersion();
  sRec.game = gameId();
  sRec.mods = modsList();
  sRec.date = now(false);
  if (const char* name = SDL_getenv("TTYD_REPLAY_NAME")) {
    std::snprintf(sName, sizeof(sName), "%s", name);
  }
  sRec.base = static_cast<unsigned long long>(portRealTime());
  portSettingsSave(); // settings.txt as they are now
  std::string settings;
  const auto now = parseSettings(readFile(std::string(portSettingsUserPath()) + "/settings.txt"));
  for (const auto& [key, value] : now) {
    if (!device(key)) {
      settings += key + "=" + value + "\n";
    }
  }
  for (const char* key : kOnSince) {
    if (now.find(key) == now.end()) {
      const int* v = portSettingsFind(key);
      settings += std::string(key) + "=" + std::to_string(v != nullptr ? *v : 0) + "\n";
    }
  }
  sRec.settings = settings;
  // Master Quest's set as master_quest_sets.txt has it now (the settings name it only by its hash)
  sRec.hasMasterQuest = true;
  sRec.masterQuest = portMasterQuestSelectedText();
  // and this game on the same text for the run (an edit of the set meanwhile changes neither)
  portMasterQuestSetForRun(sRec.masterQuest.data(), sRec.masterQuest.size());
  // the built-in randomizer's as this start-up applied them (a seed made now when it is on with
  // none), and this game on the same for the run (the page changed meanwhile changes neither)
  sRec.hasRando = true;
  sRec.rando = portRandoSessionText(portSettingsUserPath());
  portRandoSettingsForRun(sRec.rando);
  const std::string dir = cardDir(nullptr);
  int count = 0;
  if (char** found = SDL_GlobDirectory(dir.c_str(), "*.gci", 0, &count)) {
    for (int i = 0; i < count; i++) {
      sRec.card.emplace_back(found[i], readFile(dir + "/" + found[i]));
    }
    SDL_free(found);
  }
  const char* save = SDL_getenv("TTYD_LOAD_SAVE");
  if (save != nullptr && save[0] != '\0') {
    sRec.save = readFile(save);
    const char* slot = SDL_getenv("TTYD_LOAD_SAVE_SLOT");
    sRec.slot = slot != nullptr && slot[0] >= '0' && slot[0] <= '3' ? static_cast<unsigned>(slot[0] - '0') : 3;
    sRec.start = sRec.save.empty() ? 0 : 1;
  }
  // a leaderboard run's (boards.cpp): armed now, so its start comes on the same frame in the playback
  // (its number in full: the chapter boards are 8 and on, past one digit)
  if (const char* board = SDL_getenv("TTYD_BOARD_RUN"); board != nullptr && board[0] >= '0' && board[0] <= '9' &&
                                                        std::atoi(board) < PORT_BOARD_COUNT) {
    sRec.board = std::atoi(board);
    portBoardRunArm(sRec.board);
  }
  portLockstepBegin(static_cast<long long>(sRec.base));
  portReplayRecordBegin();
  std::printf("[replay] recording from %s\n", sRec.start ? "a save" : "the title");
  std::fflush(stdout);
}

// a playback's start, at start-up (race: a ghost race's, from the same start); false: the game starts as usual
// tests ($TTYD_GHOST_RACE_EXIT): a race that can't begin would never reach its exit frame (the program only ends
// N frames INTO a race): ended at once, failing, instead of running to the test's timeout
void raceTestCantBegin() {
  if (SDL_getenv("TTYD_GHOST_RACE_EXIT") != nullptr) {
    std::printf("[ghost] test: the race didn't begin\n");
    std::fflush(stdout);
    std::_Exit(5);
  }
}

bool beginPlayback(const char* path, bool race = false) {
  sPlayPath = path;
  if (!decode(readFile(path), sPlay)) {
    std::printf("[replay] %s isn't a replay (or isn't whole)\n", path);
    std::fflush(stdout);
    return false;
  }
  if (sPlay.game != gameId()) {
    std::printf("[replay] refused: made with the disc %s, this is %s\n", sPlay.game.c_str(), gameId().c_str());
    std::fflush(stdout);
    return false;
  }
  // another version's: the same game logic plays in step; an earlier or later release's doesn't (a race
  // only needs where its Mario was: any but a later format's)
  const PortReplayCompat compat = compatOf(sPlay);
  if (compat == PORT_REPLAY_NEWER_FORMAT ||
      (!race && (compat == PORT_REPLAY_OLDER_LOGIC || compat == PORT_REPLAY_NEWER_LOGIC))) {
    std::printf("[replay] refused: made with Paper Cut %s (format %d, game logic %d; this is %s, format %d, game "
                "logic %d): %s\n",
                sPlay.version.c_str(), sPlay.format,
                sPlay.logic > 0 ? sPlay.logic : portReplayLogicOf(sPlay.version.c_str()), portBuildVersion(),
                PORT_REPLAY_FORMAT, PORT_GAME_LOGIC,
                compat == PORT_REPLAY_OLDER_LOGIC ? "an earlier release's game" : "a newer release's");
    std::fflush(stdout);
    sMessage = refusal(sPlay, compat);
    return false;
  }
  if (compat == PORT_REPLAY_SAME && sPlay.version != portBuildVersion()) {
    std::printf("[replay] made with Paper Cut %s: the same game logic (%d) as this one\n", sPlay.version.c_str(),
                PORT_GAME_LOGIC);
  }
  if (sPlay.format < PORT_REPLAY_FORMAT) {
    std::printf("[replay] an older file (format %d): read as this one's\n", sPlay.format);
  }
  sVersionDiffers = compat == PORT_REPLAY_UNKNOWN;
  sModsDiffer = sPlay.mods != modsList();
  if (sVersionDiffers) {
    std::printf("[replay] made with Paper Cut %s, this is %s: it may go out of step\n", sPlay.version.c_str(),
                portBuildVersion());
  }
  if (sModsDiffer) {
    std::printf("[replay] made with other mods (%s): it may go out of step\n", sPlay.mods.c_str());
  }
  // the replay's settings for this run; this player's own that it doesn't have, at their defaults
  const auto wanted = parseSettings(sPlay.settings);
  portSettingsSave();
  for (const auto& [key, value] : parseSettings(readFile(std::string(portSettingsUserPath()) + "/settings.txt"))) {
    int def = 0;
    if (device(key) || wanted.find(key) != wanted.end()) {
      continue;
    }
    if (!portSettingsDefault(key.c_str(), &def)) {
      portSettingsExtraToDefault(key.c_str()); // declared on first use: at its default once it is
    } else if (std::to_string(def) != value) {
      portSettingsSetForRun(key.c_str(), std::to_string(def).c_str());
    }
  }
  for (const auto& [key, value] : wanted) {
    if (!device(key)) {
      portSettingsSetForRun(key.c_str(), value.c_str());
    }
  }
  for (const char* key : kOnSince) {
    if (wanted.find(key) == wanted.end()) {
      portSettingsSetForRun(key, "0");
    }
  }
  if (sPlay.hasMasterQuest) {
    // the recording's set, whatever this player's master_quest_sets.txt has
    portMasterQuestSetForRun(sPlay.masterQuest.data(), sPlay.masterQuest.size());
  }
  if (sPlay.hasRando) {
    // the recording's randomizer settings (portReplayEarly put them in place before the classic
    // randomizer applied: this only makes sure, for the open world's new files)
    portRandoSettingsForRun(sPlay.rando);
  }
  portSettingsHoldSavesFor(PORT_HOLD_SAVES_REPLAY, 1); // nothing of it saved to this player's settings.txt
  portSettingsApply();
  // its card, in a folder of the playback's own
  const std::string base = playDir();
  const std::string dir = cardDir(base.c_str());
  SDL_CreateDirectory(dir.c_str());
  int count = 0;
  if (char** old = SDL_GlobDirectory(dir.c_str(), "*.gci", 0, &count)) {
    for (int i = 0; i < count; i++) {
      SDL_RemovePath((dir + "/" + old[i]).c_str());
    }
    SDL_free(old);
  }
  for (const auto& [name, data] : sPlay.card) {
    if (name.find('/') == std::string::npos && name.find('\\') == std::string::npos &&
        name.find("..") == std::string::npos) {
      writeFile(dir + "/" + name, data);
    }
  }
  CARDSetBasePath(base.c_str(), -1);
  if (sPlay.start == 1 && !sPlay.save.empty()) {
    const std::string save = base + "/start.gci";
    writeFile(save, sPlay.save);
    portWarpRequestResume(save.c_str(), static_cast<int>(sPlay.slot));
  }
  portLockstepBegin(static_cast<long long>(sPlay.base));
  if (sPlay.board >= 0) {
    portBoardRunArm(sPlay.board); // a leaderboard run's start, as in its recording
  }
  if (race) {
    // a ghost race: the same start, the player's own input, the replay's Mario drawn as a ghost (its own track,
    // or the one a playback kept beside it)
    const std::string ghost = ghostOf(path, sPlay);
    if (!portGhostRaceBegin(reinterpret_cast<const unsigned char*>(ghost.data()), ghost.size(), sPlay.name.c_str())) {
      std::printf("[replay] %s has no ghost to race\n", path);
      raceTestCantBegin();
    }
    std::fflush(stdout);
    return true;
  }
  // (no ghost of its own nor beside it: its Mario kept as it plays, for a race once it has played to its end)
  sMakingGhost = sPlay.ghost.empty() && sidecarGhost(path).empty();
  portGhostMakeFromPlayback(sMakingGhost ? 1 : 0);
  portReplayPlayBegin(sPlay.runs.data(), sPlay.runs.size(), sPlay.checks.data(), sPlay.checks.size());
  std::printf("[replay] playing %s: '%s', %s, from %s\n", path, sPlay.name.c_str(), sPlay.date.c_str(),
              sPlay.start ? "a save" : "the title");
  std::fflush(stdout);
  return true;
}

// --- restarts ---

// (not online: "sync what matters" merges from the other game, which a replay can't play back)
bool canRestart() { return portRestartSupported() && !portStateSyncOn(); }

// start the game again recording: from quick resume's save (where the player is), or the title
void restartRecording(bool fromSave) {
  sNextEnv.clear();
  sNextEnv.emplace_back("TTYD_REPLAY_RECORD", "1");
  sNextEnv.emplace_back("TTYD_REPLAY_NAME", sName);
  if (fromSave) {
    portResumeWriteNow(); // the last clean save, with quick resume off too
    char path[1024], sidecar[1024];
    portResumePath(path, sizeof(path), portVersionSelf()->id, 0);
    portResumePath(sidecar, sizeof(sidecar), portVersionSelf()->id, 1);
    std::string slot = readFile(sidecar);
    slot = slot.empty() || slot[0] < '0' || slot[0] > '3' ? "3" : slot.substr(0, 1);
    sNextEnv.emplace_back("TTYD_LOAD_SAVE", path);
    sNextEnv.emplace_back("TTYD_LOAD_SAVE_SLOT", slot);
  }
  portRestartForReplay();
}

void restartPlaying(const std::string& path) {
  sNextEnv.clear();
  sNextEnv.emplace_back("TTYD_REPLAY_PLAY", path);
  portRestartForReplay();
}

void restartRacing(const std::string& path) {
  sNextEnv.clear();
  sNextEnv.emplace_back("TTYD_GHOST_RACE", path);
  portRestartForReplay();
}

// a replay saved as a video (port/include/port/video_export.h): the game starts again playing it, into out
void restartExporting(const std::string& path, const std::string& out, int height) {
  sNextEnv.clear();
  sNextEnv.emplace_back("TTYD_REPLAY_PLAY", path);
  sNextEnv.emplace_back("TTYD_VIDEO_EXPORT", out);
  sNextEnv.emplace_back("TTYD_VIDEO_HEIGHT", std::to_string(height));
  portRestartForReplay();
}

// the last export's result, said after the restart that followed it ($TTYD_VIDEO_DONE): its folder, and a notice
// over the game for a few seconds
std::string sVideoFolder;
std::string sVideoNotice;
Uint64 sVideoNoticeAt;
// the Replays section's video size: 0 720p, 1 1080p (kept in settings.txt)
int* videoHeight() {
  static int* sHeight = portSettingsDeclare("video_height", 0, 0, 1);
  return sHeight;
}

void videoResult() {
  const char* done = SDL_getenv("TTYD_VIDEO_DONE");
  if (done == nullptr || done[0] == '\0') {
    return;
  }
  const std::string text = done;
  SDL_UnsetEnvironmentVariable(SDL_GetEnvironment(), "TTYD_VIDEO_DONE"); // (this start's only)
  const size_t tab = text.find('\t');
  const std::string kind = text.substr(0, tab);
  const std::string rest = tab == std::string::npos ? std::string() : text.substr(tab + 1);
  if (kind == "ok") {
    sMessage = std::string(portTr("Video saved:")) + " " + rest;
  } else if (kind == "png") {
    sMessage = std::string(portTr("No video encoder was found on this system, so the replay was saved as pictures "
                                  "and sound (a PNG sequence and a WAV file) instead:")) +
               " " + rest;
  } else if (kind == "cancel") {
    sMessage = portTr("The video export was cancelled.");
  } else {
    sMessage = std::string(portTr("The video couldn't be exported:")) + " " + rest;
  }
  if (kind == "ok" || kind == "png") {
    const size_t slash = rest.find_last_of("/\\");
    sVideoFolder = kind == "png" || slash == std::string::npos ? rest : rest.substr(0, slash);
  }
  sVideoNotice = sMessage;
  sVideoNoticeAt = 0; // (its seconds from when it can show: drawVideoNotice)
}

// out of a playback: the game as it was before it (quick resume's save, when there's one)
void restartLeaving() {
  sNextEnv.clear();
  char path[1024], sidecar[1024];
  portResumePath(path, sizeof(path), portVersionSelf()->id, 0);
  portResumePath(sidecar, sizeof(sidecar), portVersionSelf()->id, 1);
  SDL_PathInfo info;
  if (SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE) {
    std::string slot = readFile(sidecar);
    slot = slot.empty() || slot[0] < '0' || slot[0] > '3' ? "3" : slot.substr(0, 1);
    sNextEnv.emplace_back("TTYD_LOAD_SAVE", path);
    sNextEnv.emplace_back("TTYD_LOAD_SAVE_SLOT", slot);
  }
  portRestartForReplay();
}

bool quickResumeSave() {
  int slot = 0;
  size_t size = 0;
  if (portResumeImage(&slot, &size) != nullptr) {
    return true;
  }
  char path[1024];
  portResumePath(path, sizeof(path), portVersionSelf()->id, 0);
  SDL_PathInfo info;
  return SDL_GetPathInfo(path, &info) && info.type == SDL_PATHTYPE_FILE;
}

// --- the list of replays ---

struct Entry {
  std::string path, file;
  Replay head;
  bool ok = false;
  bool ghost = false; // it keeps where Mario was: it can be raced
  PortReplayCompat compat = PORT_REPLAY_SAME; // across versions (replay_compat.h)
};
std::vector<Entry> sList;
int sPicked = -1;
bool sListed;
bool sRacesListed; // (Modes > Ghost races' list, below)

std::mutex sFileLock;
std::string sOpenPath;  // from the file dialog's thread
std::string sOpenError; // the dialog couldn't open (portPickerError's text), from its thread too
std::atomic<bool> sPending{false};

void openChosen(void*, const char* const* files, int) {
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), replayDir().c_str());
    std::lock_guard<std::mutex> lock(sFileLock);
    sOpenError = why;
    sPending = true;
  } else if (files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sFileLock);
    sOpenPath = files[0];
    sPending = true;
  }
}

Entry entryFor(const std::string& path, const std::string& file) {
  Entry e;
  e.path = path;
  e.file = file;
  const std::string data = readFile(path);
  e.ok = decode(data, e.head, true);
  Replay whole;
  const bool all = e.ok && decode(data, whole);
  e.ghost = all && !ghostOf(path, whole).empty();
  if (all) { // (the VERS trailer is at the end: the header alone doesn't have it)
    e.head.format = whole.format;
    e.head.logic = whole.logic;
  }
  e.compat = compatOf(e.head);
  return e;
}

void refresh() {
  sListed = true;
  sList.clear();
  sPicked = -1;
  const std::string dir = replayDir();
  int count = 0;
  if (char** found = SDL_GlobDirectory(dir.c_str(), (std::string("*") + kExt).c_str(), 0, &count)) {
    for (int i = 0; i < count; i++) {
      sList.push_back(entryFor(dir + "/" + found[i], found[i]));
    }
    SDL_free(found);
  }
  std::sort(sList.begin(), sList.end(), [](const Entry& a, const Entry& b) { return a.head.date > b.head.date; });
}

// what's to say about playing this one; false: it can't be played here
bool playable(const Entry& e, std::string& why) {
  if (!e.ok) {
    why = portTr("This file isn't a replay, or isn't whole.");
    return false;
  }
  if (e.head.game != gameId()) {
    char text[200];
    std::snprintf(text, sizeof(text), portTr("Made with another release's disc (%s): it can't be played here."),
                  e.head.game.c_str());
    why = text;
    return false;
  }
  if (e.compat != PORT_REPLAY_SAME && e.compat != PORT_REPLAY_UNKNOWN) {
    why = refusal(e.head, e.compat);
    return false;
  }
  if (e.compat == PORT_REPLAY_UNKNOWN) {
    char text[200];
    std::snprintf(text, sizeof(text),
                  portTr("Made with Paper Cut %s (this is %s): it may go out of step. You'll be told if it does."),
                  e.head.version.c_str(), portBuildVersion());
    why = text;
  }
  return true;
}

// "Export video" for the picked replay (it plays here: ok), with its size; greyed as Play is (online play, a
// recording under way, an app that can't start itself again)
void exportRow(const Entry& e, bool ok) {
  if (!ok || !portLabOn("video_export")) { // (a Lab: port/include/port/labs.h)
    return;
  }
  int* height = videoHeight();
  bool changed = ImGui::RadioButton("720p##video_height", height, 0);
  ImGui::SameLine();
  changed |= ImGui::RadioButton("1080p##video_height", height, 1);
  if (changed) {
    portSettingsSave();
  }
  ImGui::SameLine();
  ImGui::BeginDisabled(!canRestart() || portReplayRecording());
  if (ImGui::Button(portTrLabel("Export video##replay_export"))) {
    const std::string name = e.head.name.empty() ? std::string("Replay") : e.head.name;
    const std::string out = portfile::join(portVideoFolder(), fileSafe(name) + " " + now(true) + ".mp4");
    restartExporting(e.path, out, *height == 1 ? 1080 : 720);
  }
  ImGui::EndDisabled();
  // where the video goes (portVideoFolder): the system's Videos folder's Paper Cut folder on a computer; on a
  // phone or tablet (or with a user folder of its own) the Videos folder in Paper Cut's own files
  const std::string user = portfile::trimTrailing(portSettingsUserPath());
  if (std::string(portVideoFolder()).compare(0, user.size(), user) == 0) {
    hint("Export video: the game starts again and plays the replay, as fast as this device can, into an MP4 "
         "video in the Videos folder in Paper Cut's own files. Esc or {BACK} cancels.");
  } else {
    hint("Export video: the game starts again and plays the replay, as fast as this computer can, into an MP4 "
         "video in the Videos folder (Paper Cut). Esc or {BACK} cancels.");
  }
}

// the videos' folder, after an export (not on phones and tablets: no file manager opens a folder there)
void videoFolderRow() {
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  if (sVideoFolder.empty() || !portLabOn("video_export")) {
    return;
  }
  if (ImGui::Button(portTrLabel("Open the videos folder##video_folder"))) {
    if (!portOpenFolder(sVideoFolder.c_str())) {
      char why[1200];
      sMessage = portOpenError(why, sizeof(why), sVideoFolder.c_str(), true);
    }
  }
#endif
}

// --- Delete: the picked file (and the ghost kept beside it), asked first ---

std::string sConfirmDelete; // the file Delete was pressed for, waiting for its answer

// the replay at path gone, with the ghost kept beside it: "" done, else why not
std::string deleteFile(const std::string& path) {
  if (!SDL_RemovePath(path.c_str())) {
    return std::string(portTr("The replay couldn't be deleted:")) + " " + SDL_GetError();
  }
  SDL_PathInfo info;
  const std::string ghost = sidecarPath(path);
  if (SDL_GetPathInfo(ghost.c_str(), &info)) {
    SDL_RemovePath(ghost.c_str());
  }
  std::printf("[replay] deleted %s\n", path.c_str());
  std::fflush(stdout);
  return {};
}

// a reason Delete is greyed now, or nullptr (the file a recording or a playback is using stays)
const char* deleteRefusal() {
  if (portReplayRecording() || portReplayActive() || portGhostRacing()) {
    return "Not during a replay or a recording: stop it first.";
  }
  return nullptr;
}

// the picked row's Delete, and its question once pressed; true when the list changed (e is gone)
bool deleteRow(const Entry& e) {
  const char* refusal = deleteRefusal();
  ImGui::BeginDisabled(refusal != nullptr);
  ImGui::SameLine();
  static bool sFocusKeep; // the question just asked: the controller's or keyboard's focus put on Keep it
  if (ImGui::Button(portTrLabel("Delete##replay_delete"))) {
    sConfirmDelete = e.path;
    sFocusKeep = true;
  }
  ImGui::EndDisabled();
  if (refusal != nullptr) {
    ImGui::SameLine();
    hint(refusal);
    sConfirmDelete.clear();
    return false;
  }
  if (sConfirmDelete != e.path) {
    return false;
  }
  const std::string name = e.ok ? e.head.name : e.file;
  ImGui::TextWrapped(portTr("Delete '%s' for good? It can't be undone."), name.c_str());
  // (the safe answer first, and the focus on it: a stray A or Enter keeps the file)
  if (sFocusKeep) {
    ImGui::SetKeyboardFocusHere();
    sFocusKeep = false;
  }
  if (ImGui::Button(portTrLabel("Keep it##replay_delete_no"))) {
    sConfirmDelete.clear();
  }
  portui::sameLineOrButton(portTrLabel("Delete it##replay_delete_yes"));
  if (ImGui::Button(portTrLabel("Delete it##replay_delete_yes"))) {
    const std::string why = deleteFile(e.path);
    sConfirmDelete.clear();
    refresh();
    sMessage = why.empty() ? std::string(portTr("Replay deleted.")) : why;
    return true;
  }
  return false;
}

void section(int inGame) {
  (void)inGame;
  if (sPending) {
    std::string open, error;
    {
      std::lock_guard<std::mutex> lock(sFileLock);
      open.swap(sOpenPath);
      error.swap(sOpenError);
      sPending = false;
    }
    if (!error.empty()) {
      sMessage = error;
    }
    if (!open.empty()) {
      const size_t slash = open.find_last_of("/\\");
      sList.insert(sList.begin(), entryFor(open, slash == std::string::npos ? open : open.substr(slash + 1)));
      sPicked = 0;
    }
  }
  if (!sListed) {
    refresh();
  }
  if (portReplayRecording()) {
    ImGui::Text(portTr("Recording: %s (%u frames)."), frameTime(portReplayFrame()).c_str(), portReplayFrame());
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
    ImGui::InputText(portTrLabel("Name##replay_name"), sName, sizeof(sName));
    if (ImGui::Button(portTrLabel("Stop and save##replay_stop"))) {
      stopAndSave();
      refresh();
    }
  } else if (portGhostRacing()) {
    ImGui::Text(portTr("Racing the ghost of '%s'."), portGhostRaceName());
    if (ImGui::Button(portTrLabel("Stop the race##ghost_leave"))) {
      restartLeaving();
    }
    ImGui::SameLine();
    hint("The game starts again as it was before the race (also Shift+Esc).");
  } else if (portReplayPlaying()) {
    ImGui::Text(portTr("Playing '%s': %u of %u frames."), sPlay.name.c_str(), portReplayFrame(), portReplayLength());
    if (ImGui::Button(portTrLabel("Stop the replay##replay_leave"))) {
      restartLeaving();
    }
    ImGui::SameLine();
    hint("The game starts again as it was before the replay.");
  } else {
    const bool restartable = canRestart();
    const bool fromSave = quickResumeSave();
    static int sFrom = 0; // 0 where you are (quick resume's save), 1 the title
    if (!fromSave) {
      sFrom = 1;
    }
    ImGui::TextUnformatted(portTr("Record"));
    ImGui::BeginDisabled(!fromSave);
    ImGui::RadioButton(portTrLabel("From where you are##replay_from"), &sFrom, 0);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::RadioButton(portTrLabel("From the title##replay_from"), &sFrom, 1);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 14.f);
    ImGui::InputText(portTrLabel("Name##replay_name"), sName, sizeof(sName));
    ImGui::BeginDisabled(!restartable);
    if (ImGui::Button(portTrLabel("Restart and record##replay_record"))) {
      restartRecording(sFrom == 0);
    }
    ImGui::EndDisabled();
    if (!portRestartSupported()) {
      hint("Recording and playing start the game again, which this app can't do by itself.");
    } else if (portStateSyncOn()) {
      hint("Not during online play.");
    } else {
      hint("Recording starts the game again (as Restart now), from quick resume's save or the title, so that "
           "the replay plays out exactly. Save states, warps, fast-forward and the Tools tab's edits are "
           "off while recording.");
    }
  }
  if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  videoFolderRow();

  ImGui::Dummy(ImVec2(0, ImGui::GetFontSize() * 0.5f));
  ImGui::TextUnformatted(portTr("Your replays"));
  if (sList.empty()) {
    hint("None yet: they're kept in the replays folder of the user folder.");
  }
  if (ImGui::BeginListBox("##replays",
                          ImVec2(-FLT_MIN, ImGui::GetTextLineHeightWithSpacing() * std::clamp<float>(
                                                                                       float(sList.size()), 2.f, 8.f)))) {
    for (int i = 0; i < static_cast<int>(sList.size()); i++) {
      const Entry& e = sList[i];
      char label[300];
      if (e.ok) {
        std::snprintf(label, sizeof(label), "%s  (%s)##replay%d", e.head.name.c_str(), e.head.date.c_str(), i);
      } else {
        std::snprintf(label, sizeof(label), "%s##replay%d", e.file.c_str(), i);
      }
      if (ImGui::Selectable(label, sPicked == i)) {
        sPicked = i;
      }
    }
    ImGui::EndListBox();
  }
  if (ImGui::Button(portTrLabel("Refresh##replays"))) {
    refresh();
  }
#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
  portui::sameLineOrButton(portTrLabel("Open a replay file...##replays"));
  if (portui::button(portTrLabel("Open a replay file...##replays"))) {
    static SDL_DialogFileFilter kFilter[] = {{nullptr, "pcreplay"}};
    kFilter[0].name = portTr("Paper Cut replay"); // (kept until the dialog answers)
    portShowOpenFileDialog(openChosen, nullptr, SDL_GetKeyboardFocus(), kFilter, 1, nullptr, false);
  }
#endif
  if (sPicked >= 0 && sPicked < static_cast<int>(sList.size())) {
    const Entry& e = sList[sPicked];
    std::string why;
    const bool ok = playable(e, why);
    if (!why.empty()) {
      ImGui::TextWrapped("%s", why.c_str());
    }
    // (another release's game: no playback, but its ghost can still be raced: the race needs only where its
    // Mario was)
    const bool raceable = e.ghost && (ok || (portLabOn("ghost_races") && (e.compat == PORT_REPLAY_OLDER_LOGIC ||
                                                                            e.compat == PORT_REPLAY_NEWER_LOGIC)));
    ImGui::BeginDisabled(!ok || !canRestart() || portReplayRecording());
    portui::sameLineOrButton(portTrLabel("Play##replay_play"));
    if (ImGui::Button(portTrLabel("Play##replay_play"))) {
      restartPlaying(e.path);
    }
    ImGui::EndDisabled();
    if (raceable) {
      ImGui::BeginDisabled(!canRestart() || portReplayRecording());
      portui::sameLineOrButton(portTrLabel("Race its ghost##replay_race"));
      if (ImGui::Button(portTrLabel("Race its ghost##replay_race"))) {
        restartRacing(e.path);
      }
      ImGui::EndDisabled();
    }
    if (deleteRow(e)) {
      return; // (the list was read again: e is gone)
    }
    // greyed for a reason of its own: said (the file's own reasons are above)
    if (ok && portStateSyncOn()) {
      hint("Not during online play.");
    } else if (ok && !portRestartSupported()) {
      hint("Recording and playing start the game again, which this app can't do by itself.");
    } else if (ok && portReplayRecording()) {
      hint("Not while recording: stop and save first.");
    }
    if (raceable) {
      hint("Race its ghost: the game starts again from the replay's start with you in control, and the "
           "replay's Mario runs beside you, see-through, in the same rooms. Each room says how far ahead or "
           "behind you are.");
    } else if (ok) {
      hint("This replay has no ghost yet: play it to its end once and its ghost is kept, then it can be raced.");
    }
    if (ok) {
      ImGui::SameLine();
      hint("The game starts again to play it; Esc or {BACK} stops it.");
    }
    exportRow(e, ok);
  }
}

// --- over the game ---

constexpr float kReplayLabelScale = 0.8f; // (boards.cpp's run label sits under these lines)

// the last export's result over the game, for a few seconds after the restart: a notice at the top (the game's
// window, port/ui_kit.h)
void drawVideoNotice() {
  if (sVideoNotice.empty()) {
    return;
  }
  if (sVideoNoticeAt == 0 && seqGetSeq() != 2) { // (2: SEQ_GAME)
    // (once the game is under way: over the logos its 8 s ran out unseen, and over the title it lay on the
    // PAPER MARIO logo for its whole time, u13_a)
    return;
  }
  if (sVideoNoticeAt == 0) {
    sVideoNoticeAt = SDL_GetTicks();
  }
  if (SDL_GetTicks() - sVideoNoticeAt > 8000) {
    sVideoNotice.clear();
    return;
  }
  const std::string game = portUiGameTextMade(sVideoNotice.c_str()) /* (translated already) */;
  const size_t colon = sVideoNotice.find(": ");
  if (game.size() < 240 || colon == std::string::npos) {
    portUiPostNotice("replayvideo", PORT_UI_AT_TOP, 0, game.c_str());
  } else { // (longer than a posted text holds: the message and its path as two notices)
    portUiPostNotice("replayvideo", PORT_UI_AT_TOP, 0, portUiGameTextMade(sVideoNotice.substr(0, colon + 1).c_str()));
    portUiPostNotice("replayvideo2", PORT_UI_AT_TOP, 0, portUiGameTextMade(sVideoNotice.substr(colon + 2).c_str()));
  }
}

// the replay's label top left, under the HUD's rows (the game's edged text, port/ui_kit.h; boards.cpp's run label
// goes under it)
void drawLabel() {
  if (!portReplayActive() || portVideoExporting()) {
    return; // (an export shows its own progress: video_export.cpp)
  }
  char text[256];
  int textFlags = 0;
  if (portReplayRecording()) {
    std::snprintf(text, sizeof(text), "%s %s", portTr("Recording"), frameTime(portReplayFrame()).c_str());
  } else if (portReplayFinished()) {
    // (an English key: its {BACK} token drawn as the game's button picture)
    std::snprintf(text, sizeof(text), "%s", "Replay finished: Esc or {BACK} to leave");
    textFlags = PORT_UI_ENGLISH;
  } else {
    std::snprintf(text, sizeof(text), "%s %u / %u", portTr("Replay"), portReplayFrame(), portReplayLength());
  }
  std::string extra;
  if (portReplayPlaying() && portReplayOutOfStep() >= 0) {
    char line[160];
    std::snprintf(line, sizeof(line), portTr("Out of step since frame %ld"), portReplayOutOfStep());
    extra = line;
    if (sVersionDiffers) {
      // why, most likely: another build's game code (ImGui draws the second line under it)
      std::snprintf(line, sizeof(line), portTr("Made with Paper Cut %s"), sPlay.version.c_str());
      extra += std::string("\n") + line;
    }
  } else if (portReplayPlaying() && sVersionDiffers) {
    char line[160];
    std::snprintf(line, sizeof(line), portTr("Made with Paper Cut %s"), sPlay.version.c_str());
    extra = line;
  }
  const float x = -portUiSafeHalfWidth() + 16.f, y = portUiTopClearCorner(1, 8.f);
  portUiPostText("replaylabel", x, y, kReplayLabelScale, portReplayRecording() ? PORT_UI_RED : PORT_UI_WHITE,
                 PORT_UI_EDGE | textFlags, 0.f, textFlags != 0 ? text : portUiGameText(text));
  if (!extra.empty()) {
    portUiPostText("replaylabel2", x, y - 24.f * kReplayLabelScale, kReplayLabelScale * 0.85f, 0xFFC85AFFu, PORT_UI_EDGE,
                   0.f, portUiGameTextMade(extra.c_str()));
  }
}

// the label and the export's notice, posted in the game's frame (not while a video exports: video_export.cpp)
void poster() {
  if (portVideoExporting()) {
    return;
  }
  drawLabel();
  drawVideoNotice();
}

void frame(int pageOpen) {
  (void)pageOpen;
  static bool sLeaving;
  // tests: $TTYD_REPLAY_FRAMES=N, the recording saved after N frames;
  // $TTYD_REPLAY_EXIT, the program ends once it's saved, or the playback is over
  static const char* sStopAt = SDL_getenv("TTYD_REPLAY_FRAMES");
  static const bool sExit = SDL_getenv("TTYD_REPLAY_EXIT") != nullptr;
  if (portReplayRecording() && sStopAt != nullptr && portReplayFrame() >= static_cast<unsigned>(std::atoi(sStopAt))) {
    const bool saved = !stopAndSave().empty();
    if (sExit) {
      portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
      std::_Exit(saved ? 0 : 4); // a recording that couldn't be saved fails the test
    }
  }
  // a leaderboard run's recording: saved as it ends (its time in the trailer)
  if (portReplayRecording() && sRec.board >= 0) {
    const int state = portBoardRunState();
    if (state == PORT_BOARD_RUN_DONE || state == PORT_BOARD_RUN_FAILED) {
      sRec.boardDone = state == PORT_BOARD_RUN_DONE ? 1 : 0;
      sRec.boardFrames = portBoardRunFrames();
      const std::string path = stopAndSave();
      if (!path.empty()) {
        sMessage = std::string(portTr(state == PORT_BOARD_RUN_DONE
                                          ? "Run finished and saved: check and upload it in Modes > Leaderboards."
                                          : "The run ended before its end: saved as a replay, not for the board.")) +
                   " " + path;
      }
      if (sExit) {
        portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
        std::_Exit(path.empty() ? 4 : 0);
      }
    }
  }
  // a playback that made a ghost: kept beside the file once it has played to its end in step (one out of step
  // isn't where the replay's Mario went)
  if (sMakingGhost && portReplayPlaying() && portReplayFinished()) {
    sMakingGhost = false;
    portGhostMakeFromPlayback(0);
    std::string blob(portGhostBlob(nullptr, 0), '\0');
    if (!blob.empty()) {
      portGhostBlob(reinterpret_cast<unsigned char*>(blob.data()), blob.size());
    }
    if (portReplayOutOfStep() >= 0 || blob.empty()) {
      std::printf("[replay] no ghost kept: %s\n", blob.empty() ? "Mario was never in the field" : "out of step");
    } else if (writeFile(sidecarPath(sPlayPath), blob)) {
      std::printf("[replay] ghost kept: %s (%zu bytes)\n", sidecarPath(sPlayPath).c_str(), blob.size());
      sMessage = portTr("Its ghost is kept: it can be raced now.");
      sListed = sRacesListed = false; // (the lists show it as one to race)
    } else {
      std::printf("[replay] the ghost couldn't be kept: %s\n", SDL_GetError());
    }
    std::fflush(stdout);
  }
  // tests: $TTYD_GHOST_RACE_EXIT=N, the program ends N game frames into a ghost race
  static const char* sRaceExit = SDL_getenv("TTYD_GHOST_RACE_EXIT");
  if (sRaceExit != nullptr && portGhostRacing() && portGhostRaceSeconds() * 60.0 >= std::atof(sRaceExit)) {
    float delta = 0.0f;
    const int splits = portGhostDelta(&delta);
    std::printf("[ghost] test: done (%d splits, the last %+.2f s)\n", splits, static_cast<double>(delta));
    std::fflush(stdout);
    portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
    std::_Exit(0);
  }
  if (portVideoExporting()) {
    // a replay saved as a video: its end is the export's (video_export.cpp ends a test's program once the file
    // is written); B, as Esc, cancels it
    if (portReplayStopAsked()) {
      portVideoExportCancel();
    }
    return;
  }
  if (portReplayPlaying() && sExit && portReplayFinished()) {
    std::printf("[replay] test: done\n");
    std::fflush(stdout);
    portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
    std::_Exit(portReplayOutOfStep() >= 0 ? 3 : 0);
  }
  if (portReplayPlaying() && portReplayStopAsked() && !sLeaving) {
    sLeaving = true;
    restartLeaving();
  }
}

int event(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (e->type == SDL_EVENT_QUIT || e->type == SDL_EVENT_TERMINATING) {
    stopAndSave(); // a recording under way kept
    return 0;
  }
  if (portVideoExporting() && e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat && e->key.key == SDLK_ESCAPE) {
    portVideoExportCancel(); // (the export's end: then the game starts again as it was, video_export.cpp)
    return 1;
  }
  if ((portReplayPlaying() || portGhostRacing()) && e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat &&
      e->key.key == SDLK_ESCAPE && (portReplayPlaying() || (e->key.mod & SDL_KMOD_SHIFT))) { // a race: Shift+Esc
    restartLeaving();
    return 1;
  }
  return 0;
}

// --- Modes > Ghost races: every replay that can be raced (the replays folder's and the leaderboard runs
// downloaded to replays/boards), here and in the Start menu (port/include/port/pause_forms.h) ---

std::vector<Entry> sRaces;
int sRacePick;

void refreshRaces() {
  sRacesListed = true;
  sRaces.clear();
  for (const std::string& dir : {replayDir(), replayDir() + "/boards"}) {
    int count = 0;
    if (char** found = SDL_GlobDirectory(dir.c_str(), (std::string("*") + kExt).c_str(), 0, &count)) {
      for (int i = 0; i < count; i++) {
        Entry e = entryFor(dir + "/" + found[i], found[i]);
        if (e.ok && e.ghost && e.head.game == gameId()) {
          sRaces.push_back(std::move(e));
        }
      }
      SDL_free(found);
    }
  }
  std::sort(sRaces.begin(), sRaces.end(), [](const Entry& a, const Entry& b) { return a.head.date > b.head.date; });
  sRacePick = sRaces.empty() ? 0 : std::clamp(sRacePick, 0, int(sRaces.size()) - 1);
}

std::string raceLabel(const Entry& e) { return e.head.name + "  (" + e.head.date + ")"; }

void racesSection(int inGame) {
  (void)inGame;
  if (!sRacesListed) {
    refreshRaces();
  }
  if (portGhostRacing()) {
    ImGui::Text(portTr("Racing the ghost of '%s'."), portGhostRaceName());
    if (ImGui::Button(portTrLabel("Stop the race##ghost_races_leave"))) {
      restartLeaving();
    }
    ImGui::SameLine();
    hint("The game starts again as it was before the race (also Shift+Esc).");
    return;
  }
  ImGui::TextWrapped("%s", portTr("Race a replay's ghost: the game starts again from the replay's start with you in "
                                  "control, and its Mario runs beside you, see-through, in the same rooms. Each room "
                                  "is a split: how far ahead or behind the ghost you are there."));
  if (sRaces.empty()) {
    hint("No replay with a ghost yet: record one (Tools, Replays), or watch a leaderboard run to its end.");
  } else {
    std::vector<std::string> labels;
    for (const Entry& e : sRaces) {
      labels.push_back(raceLabel(e));
    }
    sRacePick = std::clamp(sRacePick, 0, int(sRaces.size()) - 1);
    ImGui::SetNextItemWidth(ImGui::GetFontSize() * 20.f);
    if (ImGui::BeginCombo(portTrLabel("Ghost##ghost_races_pick"), labels[sRacePick].c_str())) {
      for (int i = 0; i < int(labels.size()); i++) {
        if (ImGui::Selectable((labels[i] + "##race" + std::to_string(i)).c_str(), i == sRacePick)) {
          sRacePick = i;
        }
      }
      ImGui::EndCombo();
    }
    ImGui::BeginDisabled(!canRestart() || portReplayActive());
    if (ImGui::Button(portTrLabel("Race its ghost##ghost_races_go"))) {
      restartRacing(sRaces[sRacePick].path);
    }
    ImGui::EndDisabled();
    ImGui::SameLine();
  }
  if (ImGui::Button(portTrLabel("Refresh##ghost_races"))) {
    refreshRaces();
  }
  if (portStateSyncOn()) {
    hint("Not during online play.");
  } else if (!portRestartSupported()) {
    hint("Recording and playing start the game again, which this app can't do by itself.");
  } else if (portReplayActive()) {
    hint("Not while recording: stop and save first.");
  }
  hint("A leaderboard's run is raced from Modes > Leaderboards (Race its ghost), the daily seed's best among them.");
}

enum { kRaceRowPick, kRaceRowStop };

int raceRows(PortPauseRow* out, int max) {
  int n = 0;
  if (max < 1) {
    return 0;
  }
  if (portGhostRacing()) {
    PortPauseRow r = portPauseRow("Stop the race", "The game starts again as it was before the race.", nullptr,
                                  kRaceRowStop, PORT_PAUSE_ROW_CONFIRM);
    portTextForGame(portGhostRaceName(), r.value, 41); // (the race's name: UTF-8; a row's value is the game's)
    out[n++] = r;
    return n;
  }
  if (!sRacesListed) {
    refreshRaces();
  }
  const bool can = !sRaces.empty() && canRestart() && !portReplayActive();
  PortPauseRow r = portPauseRow("Race a ghost",
                                sRaces.empty() ? "No replay with a ghost yet: record one (Tools, Replays), or "
                                                 "watch a leaderboard run to its end."
                                               : "Left and right choose the replay; the game starts again from its "
                                                 "start with you in control and its Mario beside you, see-through. "
                                                 "Each room says how far ahead or behind you are.",
                                nullptr, kRaceRowPick, can ? PORT_PAUSE_ROW_CONFIRM : PORT_PAUSE_ROW_DIM);
  if (!sRaces.empty()) {
    // (the name as typed: ASCII on the game's font, the rest marked)
    std::string name;
    for (char c : sRaces[sRacePick].head.name.substr(0, 40)) {
      name += static_cast<unsigned char>(c) < 0x80 && c != '<' && c != '>' ? c : '?';
    }
    std::snprintf(r.value, sizeof(r.value), "%s", name.c_str());
  } else {
    std::snprintf(r.value, sizeof(r.value), "%s", portTrGame("None"));
  }
  out[n++] = r;
  return n;
}

const char* raceAct(int id, int dir) {
  if (id == kRaceRowPick && dir != 0) {
    const int count = int(sRaces.size());
    sRacePick = count > 0 ? (sRacePick + (dir < 0 ? -1 : 1) + count) % count : 0;
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  if (gPortCompanionMenu) {
    return "Not on the second screen: use the game's Start menu.";
  }
  if (id == kRaceRowStop) {
    if (portGhostRacing()) {
      restartLeaving();
    }
    return nullptr;
  }
  if (sRaces.empty()) {
    return "No replay with a ghost yet: record one (Tools, Replays), or watch a leaderboard run to its end.";
  }
  if (portStateSyncOn()) {
    return "Not during online play.";
  }
  if (!canRestart() || portReplayActive()) {
    return "The game can't start again here to race it.";
  }
  restartRacing(sRaces[sRacePick].path);
  return nullptr;
}

// (this device's own files: one dimmed row during a replay; a race isn't one, so Stop the race stays a row)
const PortPauseForm kRaceForm = {"Modes", "Ghost races", raceRows, raceAct, PORT_PAUSE_FORM_OWN};

const bool sAdded = [] {
  portSettingsAddSection("Practice", "Replays",
                         "Record a run's input to a small file, and play it back exactly: from where you are or from "
                         "the title.",
                         0, section, "replay replays record recording playback input movie tas demo delete remove");
  portSettingsAddSection("Modes", "Ghost races", nullptr, 0, racesSection,
                         "ghost race races replay split ahead behind leaderboard daily seed best speedrun");
  portPauseAddForm(&kRaceForm);
  portSettingsAddOverlay(frame, event);
  portUiAddPoster(poster);
  return true;
}();

} // namespace

// At start-up before the mods (main_aurora.c): a playback's randomizer settings, so the
// classic randomizer applies the recording's at the start (portApInit) as it did there
extern "C" void portReplayEarly(void) {
  const char* play = SDL_getenv("TTYD_REPLAY_PLAY");
  if (play == nullptr || play[0] == '\0') {
    play = SDL_getenv("TTYD_GHOST_RACE");
  }
  if (play == nullptr || play[0] == '\0') {
    return;
  }
  Replay r;
  if (decode(readFile(play), r) && r.hasRando) {
    portRandoSettingsForRun(r.rando);
  }
}

extern "C" void portReplayStartup(void) {
  videoResult(); // the last export's, said after its restart
  if (const char* play = SDL_getenv("TTYD_REPLAY_PLAY"); play != nullptr && play[0] != '\0') {
    if (!beginPlayback(play)) {
      if (SDL_getenv("TTYD_REPLAY_EXIT") != nullptr) {
        // tests: a playback that can't begin would never finish
        std::printf("[replay] test: the playback didn't begin\n");
        std::fflush(stdout);
        std::_Exit(5);
      }
      if (const char* video = SDL_getenv("TTYD_VIDEO_EXPORT"); video != nullptr && video[0] != '\0') {
        sMessage = std::string(portTr("The video couldn't be exported:")) + " " + sMessage;
      }
    } else {
      portVideoExportStartup(sPlay.name.c_str()); // a replay saved as a video ($TTYD_VIDEO_EXPORT)
    }
  } else if (const char* race = SDL_getenv("TTYD_GHOST_RACE"); race != nullptr && race[0] != '\0') {
    if (!beginPlayback(race, true)) {
      raceTestCantBegin();
    }
  } else if (SDL_getenv("TTYD_REPLAY_RECORD") != nullptr) {
    beginRecording();
  }
}

extern "C" void portReplaySaveIfRecording(void) { stopAndSave(); }

// a replay's export done (video_export.cpp): the game starts again as it was, with env=value for its start
extern "C" void portReplayLeaveWith(const char* env, const char* value) {
  restartLeaving();
  if (env != nullptr) {
    sNextEnv.emplace_back(env, value != nullptr ? value : "");
  }
}

extern "C" int portReplayRestartRecording(const char* name, int fromSave) {
  if (!canRestart() || portReplayActive() || (fromSave && !quickResumeSave())) {
    return 0;
  }
  std::snprintf(sName, sizeof(sName), "%s", name != nullptr && name[0] != 0 ? name : "Replay");
  restartRecording(fromSave != 0);
  return 1;
}

extern "C" int portReplayCanRestart(void) { return canRestart() && !portReplayActive() ? 1 : 0; }

extern "C" int portReplayCanRecordHere(void) { return portReplayCanRestart() && quickResumeSave() ? 1 : 0; }

extern "C" int portReplayRestartForBoard(int board, const char* name) {
  if (board < 0 || board >= PORT_BOARD_COUNT || !portReplayCanRecordHere()) {
    return 0;
  }
  std::snprintf(sName, sizeof(sName), "%s", name != nullptr && name[0] != 0 ? name : portBoardTitle(board));
  restartRecording(true);
  sNextEnv.emplace_back("TTYD_BOARD_RUN", std::to_string(board));
  return 1;
}

extern "C" int portReplayRestartPlay(const char* path, const char* env, const char* value) {
  if (!portReplayCanRestart()) {
    return 0;
  }
  restartPlaying(path);
  if (env != nullptr) {
    sNextEnv.emplace_back(env, value != nullptr ? value : "1");
  }
  return 1;
}

extern "C" int portReplayPlayingBoard(int* board, unsigned* frames, int* done) {
  if (!portReplayPlaying() || sPlay.board < 0) {
    return 0;
  }
  *board = sPlay.board;
  *frames = sPlay.boardFrames;
  *done = static_cast<int>(sPlay.boardDone);
  return 1;
}

extern "C" const char* portReplayPlayingPath(void) { return sPlayPath.c_str(); }

// a ghost race of the replay at path (a leaderboard's run downloaded, boards.cpp): the game starts again
extern "C" int portReplayRestartRace(const char* path) {
  if (!portReplayCanRestart() || path == nullptr) {
    return 0;
  }
  restartRacing(path);
  return 1;
}

// racing a leaderboard run's ghost: the run's time as it was recorded (frames), when it finished
extern "C" int portReplayRaceBoardFrames(unsigned* frames) {
  if (!portGhostRacing() || sPlay.board < 0 || sPlay.boardDone == 0) {
    return 0;
  }
  *frames = sPlay.boardFrames;
  return 1;
}

namespace port_replay {

// a replay file's leaderboard run (boards.cpp's list): false when it's none
bool boardRun(const std::string& path, int& board, unsigned& frames, bool& done, std::string& name, std::string& date,
              std::string& game, std::string& version) {
  Replay r;
  if (!decode(readFile(path), r) || r.board < 0) {
    return false;
  }
  board = r.board;
  frames = r.boardFrames;
  done = r.boardDone != 0;
  name = r.name;
  date = r.date;
  game = r.game;
  version = r.version;
  return true;
}

// a replay plays in step here: the same game logic (another build's version string included)
bool samePlay(const std::string& path) {
  Replay r;
  return decode(readFile(path), r) && compatOf(r) == PORT_REPLAY_SAME;
}

// the bytes a board keeps of a replay: all of it, with its ghost track so others can race it (withGhost), or
// without (a long run's track can take a board's replay past the relay's size)
bool forUpload(const std::string& path, std::string& bytes, bool withGhost) {
  Replay r;
  if (!decode(readFile(path), r) || r.board < 0) {
    return false;
  }
  if (!withGhost) {
    r.ghost.clear();
  }
  bytes = encode(r);
  return true;
}

// the replay at path can be raced: a ghost track of its own, or one kept beside it
bool hasGhost(const std::string& path) {
  Replay r;
  return decode(readFile(path), r) && !ghostOf(path, r).empty();
}

} // namespace port_replay

// tests (input script "practice replay list|pick N|play|race|stop|record here|title|delete [yes|no]"): the Replays
// section's list and buttons, as the page makes them (refresh, a row picked, Play, Race its ghost, Stop the replay,
// Restart and record, Delete and its answer), each refused for the reason the page gives; the list in the log
// ("[replay] page ..."). 1 done, else 0 and *why.
extern "C" int portReplayPageTest(const char* what, const char* arg, const char** why) {
  static std::string sWhy;
  *why = "";
  const auto refuse = [&](const std::string& text) {
    sWhy = text;
    *why = sWhy.c_str();
    return 0;
  };
  if (std::strcmp(what, "list") == 0) {
    refresh();
    std::printf("[replay] page: %d replays\n", static_cast<int>(sList.size()));
    for (int i = 0; i < static_cast<int>(sList.size()); i++) {
      const Entry& e = sList[i];
      std::string w;
      const bool ok = playable(e, w);
      std::printf("[replay] page %d: %s (%s)%s%s%s\n", i, e.ok ? e.head.name.c_str() : e.file.c_str(),
                  e.ok ? e.head.date.c_str() : "?", ok ? " playable" : " refused: ", ok ? "" : w.c_str(),
                  e.ghost ? ", with a ghost" : "");
    }
    std::fflush(stdout);
    return 1;
  }
  if (!sListed) {
    refresh();
  }
  if (std::strcmp(what, "pick") == 0) {
    const int i = std::atoi(arg);
    if (i < 0 || i >= static_cast<int>(sList.size())) {
      return refuse("No such replay in the list.");
    }
    sPicked = i;
    std::printf("[replay] page: picked %d, %s\n", i, sList[i].ok ? sList[i].head.name.c_str() : sList[i].file.c_str());
    std::fflush(stdout);
    return 1;
  }
  if (std::strcmp(what, "delete") == 0) { // delete: the button (its question asked); delete yes|no: the answer
    if (sPicked < 0 || sPicked >= static_cast<int>(sList.size())) {
      return refuse("Pick a replay first.");
    }
    if (const char* no = deleteRefusal()) {
      return refuse(no);
    }
    const Entry& e = sList[sPicked];
    if (arg[0] == '\0') {
      sConfirmDelete = e.path;
      std::printf("[replay] page: asked to delete %d, %s\n", sPicked, e.ok ? e.head.name.c_str() : e.file.c_str());
      std::fflush(stdout);
      return 1;
    }
    if (sConfirmDelete != e.path) {
      return refuse("Press Delete first: it asks before deleting.");
    }
    sConfirmDelete.clear();
    if (std::strcmp(arg, "yes") != 0) {
      std::printf("[replay] page: kept %d\n", sPicked);
      std::fflush(stdout);
      return 1;
    }
    const std::string w = deleteFile(e.path);
    refresh();
    if (!w.empty()) {
      return refuse(w);
    }
    sMessage = portTr("Replay deleted.");
    return 1;
  }
  if (std::strcmp(what, "stop") == 0) {
    if (!portReplayPlaying() && !portGhostRacing()) {
      return refuse("No replay is playing.");
    }
    restartLeaving();
    return 1;
  }
  if (std::strcmp(what, "record") == 0) { // record here|title: Restart and record, from where you are or the title
    const bool here = std::strcmp(arg, "here") == 0;
    if (portReplayActive()) {
      return refuse("Not during a replay.");
    }
    if (!canRestart()) {
      return refuse(portStateSyncOn() ? "Not during online play."
                                      : "Recording and playing start the game again, which this app can't do by "
                                        "itself.");
    }
    if (here && !quickResumeSave()) { // (the page's "From where you are" is greyed)
      return refuse("From where you are needs quick resume's save: record from the title.");
    }
    restartRecording(here);
    return 1;
  }
  if (std::strcmp(what, "play") != 0 && std::strcmp(what, "race") != 0) {
    return refuse("practice replay list|pick N|play|race|stop|record here|title|delete [yes|no]");
  }
  if (sPicked < 0 || sPicked >= static_cast<int>(sList.size())) {
    return refuse("Pick a replay first.");
  }
  const Entry& e = sList[sPicked];
  std::string w;
  const bool ok = playable(e, w);
  if (what[0] == 'p' && !ok) {
    return refuse(w);
  }
  if (what[0] == 'r' && !(e.ghost && (ok || (portLabOn("ghost_races") && (e.compat == PORT_REPLAY_OLDER_LOGIC ||
                                                                        e.compat == PORT_REPLAY_NEWER_LOGIC))))) {
    return refuse("This replay has no ghost yet: play it to its end once and its ghost is kept, then it can be raced.");
  }
  if (portStateSyncOn()) {
    return refuse("Not during online play.");
  }
  if (!portRestartSupported()) {
    return refuse("Recording and playing start the game again, which this app can't do by itself.");
  }
  if (portReplayRecording()) {
    return refuse("Not while recording: stop and save first.");
  }
  if (what[0] == 'p') {
    restartPlaying(e.path);
  } else {
    restartRacing(e.path);
  }
  return 1;
}

extern "C" void portReplayRestartEnv(void) {
  SDL_Environment* env = SDL_GetEnvironment();
  for (const auto& [name, value] : sNextEnv) {
    SDL_SetEnvironmentVariable(env, name.c_str(), value.c_str(), true);
  }
}
