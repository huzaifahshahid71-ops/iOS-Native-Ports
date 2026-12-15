// Link your Paper Mario 64 ROM (Enhancements > Paper Mario 64; port/include/port/pm64.h,
// docs/ROM_LINK.md): the player's own ROM picked with the system's file
// dialog, as the disc is, checked by its SHA-1 and read into a cache in the
// user folder (<user>/pm64/); unlinking deletes the cache. Then "Paper Mario 64
// partners" puts the N64 partners in the game (port/src/common/pm64_partner_pc.c).
// The Start menu has the same on its Paper Mario 64 page (a form): the link's state, the file
// picker, the ROMs found in the user folder and Downloads (A links one: no system dialog needed,
// so a controller alone does it), Unlink, and the Paper Mario 64 music.
#include "port/pause_forms.h"
#include "port/pm64.h"
#include "port/pm64_rom_id.h"
#include "port/player_menu.h" // portPlayerMenuStartMenuUp
#include "port/offscreen.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/ui_kit.h"
#include "port/your_games.h"
#include "../settings_ui.h" // gPortLauncherShown
#include "../enhancement_presets.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#include <dolphin/vi.h> // VIGetRetraceCount: the unlinked note's game frames
#ifdef __APPLE__
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" // portIosPickedDone
#endif
#endif

#include <algorithm>
#include <cfloat>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <set>
#include <string>
#include <vector>

extern "C" void portSettingsOpenAt(const char* tab); // settings_ui.cpp: the page open on a tab
extern "C" int seqGetSeq(void); // seqdrv.c (2 the field: SEQ_GAME)

namespace {

// (left allocated at exit, as sRead below: the reader thread may still be at a slow file as the
// program quits, and takes the lock to say it's done)
std::mutex& sLock = *new std::mutex;
std::string& sPicked = *new std::string; // from the file dialog's thread (sLock; never destroyed either)
std::atomic<bool> sPending{false};
std::string sMessage;
// the last outcome in English, for the Start menu (its text translated there: the game's font)
const char* sOutcome = nullptr;
std::set<std::string> sOutcomes; // (stable addresses for them)

const char* outcome(const std::string& english) {
  return sOutcomes.insert(english).first->c_str();
}

void queue(const char* path);

std::string& sPickError = *new std::string; // the dialog couldn't show (portPickerError's text; sLock)

// One picker at a time: set by pick(), cleared by its answer (a second tap, or the tap that closed the
// picker reaching the page too, is ignored while it's out)
std::atomic<bool> sPicking{false};
std::atomic<bool> sReading{false};
std::atomic<Uint64> sLinkedAt{0}; // (SDL_GetTicks of the last link: a picker error right after it is stale)

void picked(void*, const char* const* files, int) {
  if (files == nullptr) { // (an error, not a cancel: said by work())
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    const Uint64 linkedAt = sLinkedAt;
    std::lock_guard<std::mutex> lock(sLock);
    if (sReading || (sPending && !sPicked.empty()) || (linkedAt != 0 && SDL_GetTicks() - linkedAt < 3000)) {
      std::printf("[pm64] a picker error after a pick, dropped: the pick's outcome stays\n");
    } else {
      sPickError = why;
      sPending = true;
    }
  } else if (files[0] != nullptr) {
    queue(files[0]);
  }
  sPicking = false;
}

// the launcher's shorter word on the last try (portPm64LinkPoll)
std::string sShort;

// a refusal by the SHA-1 (portPm64LinkRom's err: "That isn't a Paper Mario ROM ... SHA-1 <hex>")
constexpr char kUnknownPrefix[] = "That isn't a Paper Mario ROM";
constexpr char kUnknown[] = "That ROM isn't one Paper Cut knows. Only an unmodified Paper Mario ROM links (US, Japan, "
                            "Europe or iQue): not a hack, a patched or translated ROM, or another game.";
// the same when its header says it is Paper Mario: a release's ROM, changed (%s: the release)
constexpr char kChanged[] = "That's Paper Mario (%s), but not an unmodified copy: a hack, a patched or translated "
                            "ROM or a bad dump doesn't link. Dump your cartridge again, or use the ROM as it came.";
constexpr char kChangedShort[] = "That Paper Mario ROM was changed: only an unmodified one links.";

// (the largest Paper Mario ROM, the European one, is 64 MB: anything past this, a disc image say, is refused unread)
constexpr Sint64 kRomMax = 64 * 1024 * 1024;
constexpr Sint64 kRomMin = 0x1000;
constexpr char kTooBig[] = "That file is too big to be a Paper Mario ROM.";
constexpr char kNotRom[] = "That file isn't an N64 ROM.";
constexpr char kUnreadable[] = "That file couldn't be read.";
constexpr char kOnline[] = "Not while playing online: link or unlink once the session is over.";

// The read, the check and the new cache's write, on a thread of its own: a slow card, a phone's content://
// file or the European ROM's 64 MB (its SHA-1, the table searches and a synced write, seconds on a phone)
// never stop the page. A phone's render thread held that long as the app came back from the file picker
// found its window's surface gone (Vulkan's VK_ERROR_SURFACE_LOST_KHR, playtest 0.7.0-2). Its outcome waits
// under sLock for work() on the page's thread, which only puts the new cache in place (portPm64LinkCommit).
struct Read {
  std::string path;
  void* rom = nullptr;       // (only with the thread-less fallback: checked on the page's thread then)
  size_t size = 0;
  const char* err = nullptr; // (English: kTooBig, kNotRom, kUnreadable)
  int version = PM64_NONE;   // prepared: the cache waits as rom_cache.new
  int claims = PM64_NONE;    // refused: what its header claims (port/include/port/pm64_rom_id.h)
  char linkErr[256] = {};    // refused: portPm64LinkPrepare's reason
  bool prepared = false;     // version/claims/linkErr are the check's outcome
  bool done = false;
};
Read& sRead = *new Read; // (sLock; never destroyed: see sLock)

void readFile(Read& r) {
  SDL_IOStream* io = SDL_IOFromFile(r.path.c_str(), "rb");
  if (io == nullptr) {
    r.err = kUnreadable;
    return;
  }
  const Sint64 n = SDL_GetIOSize(io); // (-1 when a stream can't say: then read, up to the cap)
  if (n > kRomMax) {
    r.err = kTooBig;
  } else if (n >= 0 && n < kRomMin) {
    r.err = kNotRom;
  } else {
    const size_t cap = n >= 0 ? size_t(n) : size_t(kRomMax) + 1;
    unsigned char* buf = static_cast<unsigned char*>(SDL_malloc(cap));
    size_t got = 0;
    if (buf == nullptr) {
      r.err = kUnreadable;
    } else {
      while (got < cap) {
        const size_t step = SDL_ReadIO(io, buf + got, cap - got);
        if (step == 0) {
          break;
        }
        got += step;
      }
      if (n >= 0 && got != size_t(n)) {
        r.err = kUnreadable;
      } else if (Sint64(got) > kRomMax) {
        r.err = kTooBig;
      } else if (Sint64(got) < kRomMin) {
        r.err = kNotRom;
      }
      if (r.err != nullptr) {
        SDL_free(buf);
      } else {
        r.rom = buf;
        r.size = got;
      }
    }
  }
  SDL_CloseIO(io);
}

// the ROM checked and its cache written beside the one in use (any thread); the ROM freed
void prepare(Read& r) {
  r.version = portPm64LinkPrepare(r.rom, r.size, r.linkErr, sizeof(r.linkErr));
  // (a refused ROM is big-endian by now: what its header claims)
  r.claims = r.version == PM64_NONE ? portPm64RomHeaderVersion(static_cast<const uint8_t*>(r.rom), r.size)
                                    : PM64_NONE;
  SDL_free(r.rom);
  r.rom = nullptr;
  r.size = 0;
  r.prepared = true;
}

int readThreadWith(bool check) {
  Read r;
  {
    std::lock_guard<std::mutex> lock(sLock);
    r.path = sRead.path;
  }
  readFile(r);
  if (check && r.err == nullptr) {
    prepare(r);
  }
  std::lock_guard<std::mutex> lock(sLock);
  sRead = r;
  sRead.done = true;
  return 0;
}

int readThread(void*) {
  return readThreadWith(true);
}

void refuse(const char* english) {
  sMessage = sShort = portTr(english);
  sOutcome = english;
  std::printf("[pm64] link refused: %s\n", english);
  std::fflush(stdout);
}

// The dialog's answer, a dropped ROM or one found: read through SDL (Android's content:// files too)
// and checked on a thread of its own, its new cache written there too, then (finish) put in place on the
// page's (or launcher's) thread; the ROM itself isn't kept. One implementation for the settings page, the
// Start menu's form and the launcher.
void finish(Read& r);

void linkPath(const std::string& path) {
  if (portStateSyncLinked()) {
    refuse(kOnline); // (everyone in a session agreed on the partners: one player's link can't change them)
    return;
  }
  if (sReading) {
    queue(path.c_str()); // (one at a time: this one waits for the read under way, then the latest goes)
    return;
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    sRead = Read();
    sRead.path = path;
  }
  sReading = true;
  sShort = portTr("Reading the ROM...");
  SDL_Thread* t = SDL_CreateThread(readThread, "pm64 link", nullptr);
  if (t != nullptr) {
    SDL_DetachThread(t);
  } else {
    readThreadWith(false); // (no threads here: read now; checked in work())
  }
}

void finish(Read& r) {
  char err[256];
  if (!r.prepared) {
    prepare(r); // (the thread-less fallback)
  }
  if (portStateSyncLinked()) {
    if (r.version != PM64_NONE) {
      portPm64LinkDiscard();
    }
    refuse(kOnline);
    return;
  }
  std::snprintf(err, sizeof(err), "%s", r.linkErr);
  // (the only part on the page's thread: the old cache forgotten, the new one renamed into place)
  const int v = r.version != PM64_NONE ? portPm64LinkCommit(r.version, err, sizeof(err)) : PM64_NONE;
  const int claims = r.claims;
  sOutcome = v == PM64_NONE ? outcome(err) : nullptr;
  if (v == PM64_NONE) {
    if (std::strncmp(err, kUnknownPrefix, sizeof(kUnknownPrefix) - 1) == 0) {
      const char* sha = std::strstr(err, "SHA-1 ");
      if (claims != PM64_NONE) {
        // a release's ROM, changed (a hack, a patch, a fan translation, a bad dump)
        char text[400];
        std::snprintf(text, sizeof(text), portTr(kChanged), portTr(portPm64VersionName(claims)));
        sShort = text;
        sOutcome = kChangedShort;
      } else {
        sShort = portTr(kUnknown);
      }
      sMessage = sShort + (sha != nullptr ? std::string(" (") + sha + ")" : std::string());
    } else {
      sMessage = sShort = portTr(err);
    }
    std::printf("[pm64] link refused: %s\n", err);
  } else {
    char text[300];
    std::snprintf(text, sizeof(text), portTr("Linked: Paper Mario (%s). The ROM itself isn't kept."),
                  portTr(portPm64VersionName(v)));
    sMessage = text;
    sShort = portTr("Paper Mario linked: its partners can join you.");
    sLinkedAt = SDL_GetTicks();
    portPm64LinkSource(r.path.c_str()); // (an older cache's new parts come from here: portPm64CacheRepair)
    std::printf("[pm64] linked %s\n", portPm64VersionName(v));
    portPresetPm64Linked(); // "Turn on all Paper Mario 64 content?" (enhancement_presets.cpp)
  }
  std::fflush(stdout);
}

void work() {
  if (sReading) {
    Read r;
    {
      std::lock_guard<std::mutex> lock(sLock);
      if (sRead.done) {
        r = sRead;
        sRead = Read();
      }
    }
    if (r.done) {
      sReading = false;
#if defined(__APPLE__) && TARGET_OS_IPHONE
      portIosPickedDone(r.path.c_str()); // (the picker's copy in tmp/: read, so gone; the cache has it)
#endif
      if (r.err != nullptr) {
        refuse(r.err);
      } else {
        finish(r);
      }
    }
  }
  if (!sPending || sReading) {
    return;
  }
  std::string path, error;
  {
    std::lock_guard<std::mutex> lock(sLock);
    path.swap(sPicked);
    error.swap(sPickError);
    sPending = false;
  }
  if (!error.empty()) {
    sMessage = sShort = error;
    sOutcome = "Couldn't open the file picker."; // (the Start menu's row: the game's font)
  }
  if (!path.empty()) {
    linkPath(path);
  }
}

// Unlink, but not online (see linkPath)
const char* unlinkRom() {
  if (portStateSyncLinked()) {
    refuse(kOnline);
    return kOnline;
  }
  portPm64Unlink();
  sMessage = sShort = portTr("Unlinked: the cache is deleted.");
  sOutcome = "Unlinked: the cache is deleted.";
  return "Unlinked: the cache is deleted.";
}

void queue(const char* path) {
  std::lock_guard<std::mutex> lock(sLock);
  sPicked = path;
  sPending = true;
}

// the system's file picker (the answer: work())
void pick() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "z64;n64;v64;bin;rom"}, {nullptr, "*"}};
  kFilters[0].name = portTr("Nintendo 64 ROM"); // (kept until the dialog answers)
  kFilters[1].name = portTr("All files");
  if (!portOffscreen() && sPicking.exchange(true)) { // (offscreen: not shown, never answered)
    return; // (one is out: its answer comes)
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

void section(int inGame) {
  (void)inGame;
  work();
  const int v = portPm64Linked();
  if (v != PM64_NONE) {
    ImGui::TextWrapped(portTr("Linked: Paper Mario (%s)."), portTr(portPm64VersionName(v)));
  } else {
    ImGui::TextWrapped("%s", portTr("Not linked."));
  }
  if (portui::button(portTrLabel(v != PM64_NONE ? "Link another ROM...##pm64_pick" : "Choose your Paper Mario ROM...##pm64_pick"))) {
    pick();
  }
  if (v != PM64_NONE) {
    portui::sameLineOrButton(portTrLabel("Unlink##pm64_unlink"));
    if (ImGui::Button(portTrLabel("Unlink##pm64_unlink"))) {
      unlinkRom();
    }
  }
  if (sReading) {
    ImGui::TextWrapped("%s", portTr("Reading the ROM..."));
  } else if (!sMessage.empty()) {
    ImGui::TextWrapped("%s", sMessage.c_str());
  }
  portYourGamesPointer("pm64");
}

// --- The Start menu's form ---

// N64 ROM files in the user folder, its pm64 folder and Downloads (looked for again every few seconds)
std::vector<std::string> sFound;
Uint64 sFoundAt;

// the release a ROM file's header claims (its first 4 KB, any byte order), PM64_NONE none: a ROM of the release
// already linked isn't offered again
int releaseOf(const std::string& path) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return PM64_NONE;
  }
  static uint8_t head[0x1000];
  const size_t got = SDL_ReadIO(io, head, sizeof(head));
  SDL_CloseIO(io);
  return got == sizeof(head) && portPm64RomToBigEndian(head, sizeof(head)) == 1
             ? portPm64RomHeaderVersion(head, sizeof(head))
             : PM64_NONE;
}

void lookFor() {
  if (sFoundAt != 0 && SDL_GetTicks() - sFoundAt < 3000) {
    return;
  }
  sFoundAt = SDL_GetTicks();
  sFound.clear();
  std::vector<std::string> dirs = {portSettingsUserPath(), std::string(portSettingsUserPath()) + "/pm64"};
  if (const char* d = SDL_GetUserFolder(SDL_FOLDER_DOWNLOADS)) {
    dirs.push_back(d);
  }
  const int linked = portPm64Linked();
  for (const std::string& dir : dirs) {
    int n = 0;
    char** files = SDL_GlobDirectory(dir.c_str(), "*.*64", SDL_GLOB_CASEINSENSITIVE, &n);
    for (int i = 0; files != nullptr && i < n && sFound.size() < 8; i++) {
      const std::string name = files[i];
      const std::string ext = name.size() > 4 ? name.substr(name.size() - 4) : "";
      if ((SDL_strcasecmp(ext.c_str(), ".z64") == 0 || SDL_strcasecmp(ext.c_str(), ".n64") == 0 ||
           SDL_strcasecmp(ext.c_str(), ".v64") == 0) &&
          !(linked != PM64_NONE && releaseOf(dir + "/" + name) == linked)) { // (the release linked: not offered)
        sFound.push_back(dir + "/" + name);
      }
    }
    SDL_free(files);
  }
}

enum { kRowState = 1, kRowPick, kRowUnlink, kRowMusic, kRowFound = 100 };
constexpr const char* kMusic[] = {"Off", "Paper Mario 64's", "Paper Mario 64's and the game's, by area"};
constexpr const char kStateNote[] = "Your own Paper Mario ROM (US, Japan, Europe or iQue), read on this device only "
                                    "into a cache in the user folder; the ROM itself isn't kept.";
constexpr const char kPickNote[] = "Opens the system's file picker. Or put the ROM in Paper Cut's user folder or in "
                                   "Downloads: it's listed below, to link with {A}.";
constexpr const char kFoundNote[] = "A ROM file found in the user folder or Downloads: {A} links it.";
constexpr const char kUnlinkNote[] = "Deletes the cache made from the ROM; the Paper Mario 64 settings wait until "
                                     "a ROM is linked again.";
constexpr const char kMusicNote[] = "With the ROM linked, each place and battle plays a fitting Paper Mario song, "
                                    "everywhere or in about half the areas (also Audio > Soundtrack).";

int formRows(PortPauseRow* out, int max) {
  work();
  lookFor();
  const int v = portPm64Linked();
  int n = 0;
  if (max < 6) {
    return 0;
  }
  // (what the last try did, a refusal's reason, is the state row's note in the help box: a sentence as a row's
  // own label was squeezed unreadably small in the list, as pm64_save's was)
  out[n] = portPauseRow("Your Paper Mario ROM", sOutcome != nullptr ? sOutcome : kStateNote,
                        v != PM64_NONE ? nullptr : "Not linked", kRowState);
  if (v != PM64_NONE) {
    std::snprintf(out[n].value, sizeof(out[n].value), "Paper Mario (%s)", portTrGame(portPm64VersionName(v)));
  }
  n++;
  out[n++] = portPauseRow(v != PM64_NONE ? "Link another ROM..." : "Choose your Paper Mario ROM...", kPickNote, nullptr,
                          kRowPick);
  for (size_t i = 0; i < sFound.size() && n < max - 2; i++) {
    const std::string& path = sFound[i];
    const size_t slash = path.find_last_of("/\\");
    PortPauseRow r = portPauseRow(nullptr, kFoundNote, "Link", kRowFound + int(i));
    // the game's font draws the row as it is: a < would start a tag and UTF-8 shows as other
    // letters, so only plain ASCII is kept (anything else a ?)
    std::string name;
    for (const char c : path.substr(slash == std::string::npos ? 0 : slash + 1)) {
      const unsigned char u = static_cast<unsigned char>(c);
      if (u >= 0x80 && u < 0xC0) {
        continue; // (a UTF-8 letter's continuation: one ? a letter)
      }
      name += u < 0x20 || u >= 0x7F || c == '<' || c == '>' ? '?' : c;
    }
    std::snprintf(r.text, sizeof(r.text), "%s", name.c_str());
    out[n++] = r;
  }
  if (v != PM64_NONE) {
    out[n++] = portPauseRow("Unlink", kUnlinkNote, nullptr, kRowUnlink, PORT_PAUSE_ROW_CONFIRM);
  }
  const int* music = portSettingsFind("pm64_music");
  if (music != nullptr && n < max) {
    out[n++] = portPauseRow("Paper Mario 64 music", kMusicNote, kMusic[std::clamp(*music, 0, 2)], kRowMusic);
  }
  return n;
}

const char* formAct(int id, int dir) {
  if (id == kRowPick && dir == 0) {
    pick();
    return nullptr;
  }
  if (id == kRowUnlink && dir == 0) {
    return unlinkRom();
  }
  if (id >= kRowFound && id < kRowFound + int(sFound.size()) && dir == 0) {
    queue(sFound[size_t(id - kRowFound)].c_str()); // (as if picked: work() links it)
    return nullptr;
  }
  if (id == kRowMusic) { // (the Soundtrack row's three other keys as it sets them: soundtrackSet, music.cpp)
    int* music = portSettingsFind("pm64_music");
    if (music == nullptr) {
      return nullptr;
    }
    *music = (*music + (dir < 0 ? 2 : 1)) % 3;
    if (*music != 0) {
      if (int* k = portSettingsFind("music_shuffle")) {
        *k = 0;
      }
      if (int* k = portSettingsFind("custom_music")) {
        *k = 1;
      }
      if (int* k = portSettingsFind("music_shuffle_custom")) {
        *k = 0;
      }
      if (int* k = portSettingsFind("remake_music")) { // (one soundtrack at a time: music.cpp's kRemake)
        *k = 0;
      }
      if (int* k = portSettingsFind("spm_music")) { // (and music.cpp's kSpm)
        *k = 0;
      }
      if (int* k = portSettingsFind("ss_music")) { // (and music.cpp's kSs)
        *k = 0;
      }
    }
    portSettingsApply();
    portSettingsSave();
    return nullptr;
  }
  return nullptr;
}

// "Kooper joined too!": each PM64 partner as it joins with its TTYD counterpart (portPm64JoinNotice), one at a
// time, a few seconds each, a notice at the top of the screen (port/ui_kit.h: the game's window, posted in the
// game's frame; under an achievement's toast when one is up, as the kit stacks top notices)
void joinNotice() {
  static int sShowing = 0;
  static double sStart = 0.0;
  const double now = static_cast<double>(SDL_GetTicks()) / 1000.0;
  if (sShowing == 0 || now - sStart > 3.5) {
    sShowing = portPm64JoinNotice();
    sStart = now;
    if (sShowing == 0) {
      return;
    }
  }
  // the name put in by hand (a language pack's text is no format)
  std::string text = portTr("%s joined too!");
  const size_t at = text.find("%s");
  if (at != std::string::npos) {
    text.replace(at, 2, portPm64PartnerName(sShowing));
  }
  char id[24];
  std::snprintf(id, sizeof(id), "pm64join%d", sShowing); // (each partner its own window: it opens with the sound)
  portUiPostNotice(id, PORT_UI_AT_TOP, PORT_UI_SOUND, portUiGameTextMade(text.c_str())); // (translated already)
}

// a file made with the ROM, played without it (portPm64UnlinkedNotice): one note per launch, a few seconds, at the
// top of the screen as the joining notice is. Its few seconds are the field's game frames (60 a second), counted only
// while the field is up: never over a battle (the UI vet: posted from the field for 6 s of wall time, it stayed over
// the first battle turn and the action command's line), its time not spent behind a loading or a battle
void unlinkedNote() {
  constexpr unsigned kShowFrames = 6 * 60;
  constexpr int kSeqField = 2; // (seqdrv.h SEQ_GAME)
  static bool sOn = false;
  static unsigned sShown = 0, sLast = 0;
  if (!sOn) {
    if (!portPm64UnlinkedNotice()) {
      return;
    }
    sOn = true;
    sLast = VIGetRetraceCount();
  }
  const unsigned now = VIGetRetraceCount();
  const unsigned step = now - sLast;
  sLast = now;
  if (sShown >= kShowFrames || seqGetSeq() != kSeqField || portPlayerMenuStartMenuUp()) {
    // (never over a battle or the Start menu's tabs: its frames wait until the field is back)
    return;
  }
  sShown += step < 10 ? step : 1; // (a long hitch or a pause of the game's clock: a frame, not seconds)
  portUiPostNotice("pm64unlinked", PORT_UI_AT_TOP, PORT_UI_ENGLISH,
                   "Paper Mario 64 isn't linked: its partners and items show as TTYD's until you link it again.");
}

// online and in replays: this device's own files (a dimmed row there)
const PortPauseForm kForm = {"Enhancements", "Link Paper Mario 64", formRows, formAct, PORT_PAUSE_FORM_OWN};

// an N64 ROM's first word in each byte order (.z64, .v64, .n64)
bool romMagic(const unsigned char* b) {
  static const unsigned char kMagic[3][4] = {{0x80, 0x37, 0x12, 0x40}, {0x37, 0x80, 0x40, 0x12}, {0x40, 0x12, 0x37, 0x80}};
  for (const auto& m : kMagic) {
    if (std::memcmp(b, m, 4) == 0) {
      return true;
    }
  }
  return false;
}

bool romName(const char* path) {
  const size_t n = std::strlen(path);
  return n > 4 && (SDL_strcasecmp(path + n - 4, ".z64") == 0 || SDL_strcasecmp(path + n - 4, ".v64") == 0 ||
                   SDL_strcasecmp(path + n - 4, ".n64") == 0);
}

// SDL's drop events, in the launcher and over the game: a ROM dropped is linked (the mod manager
// leaves ROMs to this, mods_install.cpp); over the game the settings page opens on Paper Mario 64
int dropEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (e->type != SDL_EVENT_DROP_FILE || e->drop.data == nullptr || !portPm64LinkIsRom(e->drop.data)) {
    return 0;
  }
  queue(e->drop.data);
  if (!gPortLauncherShown) {
    portSettingsOpenAt("Paper Mario 64");
  }
  return 1;
}

// each frame over the game: a ROM dropped while the page is closed is linked all the same
void frame(int pageOpen) {
  (void)pageOpen;
  if (!gPortLauncherShown) {
    work();
  }
}

// Paper Mario 64 partners, how they join (settings merge 3): pm64_partners, pm64_met_all (from the start),
// pm64_join (won from their bosses) and pm64_npcs (the ones not in the party waiting in the world: on with them)
const char* const kJoin[] = {"Off", "Won from their bosses", "Join with their partner", "All from the start"};
int joinGet() {
  const int* on = portSettingsFind("pm64_partners");
  const int* all = portSettingsFind("pm64_met_all");
  const int* won = portSettingsFind("pm64_join");
  if (on == nullptr || *on == 0) {
    return 0;
  }
  return all != nullptr && *all != 0 ? 3 : won != nullptr && *won != 0 ? 1 : 2;
}
void joinSet(int v) {
  const auto set = [](const char* k, int value) {
    if (int* p = portSettingsFind(k)) {
      *p = value;
    }
  };
  set("pm64_partners", v > 0 ? 1 : 0);
  if (v == 0) {
    return;
  }
  set("pm64_met_all", v == 3 ? 1 : 0);
  if (v != 3) {
    set("pm64_join", v == 1 ? 1 : 0);
  }
  set("pm64_npcs", 1);
}

struct Pm64LinkSettings {
  Pm64LinkSettings() {
    portSettingsAddSection("Enhancements", "Link Paper Mario 64",
                           "Your own Paper Mario ROM (US, Japan, Europe or iQue) for the N64 partners. It's read on "
                           "this device only, into a cache in the user folder (its sprites, text, moves and music); "
                           "nothing from it is uploaded, and the ROM itself isn't kept. Unlink deletes the cache.",
                           0, section, "paper mario 64 pm64 n64 rom link goombario kooper bombette parakarry watt sushie "
                           "lakilester partners");
    portSettingsDeclare("pm64_partners", 1, 0, 1);
    portSettingsDeclare("pm64_met_all", 0, 0, 1);
    // the partners not in the party standing about the world (port/src/aurora/pm64_npcs_aurora.c): on with them,
    // Paper Mario 64 partners' row
    portSettingsDeclare("pm64_npcs", 0, 0, 1);
    // how they join (port/include/port/pm64.h portPm64JoinByBoss): on, once their TTYD partner has joined and their
    // chapter's Paper Mario boss is beaten (the boss list on this page, pm64_media.cpp); off, with the TTYD partner
    portSettingsDeclare("pm64_join", 1, 0, 1);
    portSettingsAddChoiceOf("Enhancements", "Paper Mario 64 partners",
                            "With your Paper Mario ROM linked: Goombario, Kooper, Bombette, Parakarry, Watt, Sushie, "
                            "Lakilester and Bow, each in a TTYD partner's place with that partner's field ability and "
                            "their own moves in battle, chosen on the Partner wheel. Won from their bosses: each waits "
                            "with its chapter's boss. Join with their partner: when Goombella, Koops, Bobbery, Yoshi, "
                            "Flurrie or Vivian does (Watt after chapter 4). Those not in your party wait around the "
                            "world: talk to one to bring them along. Online, only when everyone has the ROM linked.",
                            PORT_SETTING_CHANGES_PLAY, "pm64_partners_join", joinGet, joinSet, kJoin, 4,
                            "paper mario 64 pm64 n64 partners goombario kooper bombette parakarry watt sushie "
                            "lakilester bow join boss start world npc");
    // their own field abilities (pm64_field_pc.c): 0 full (as in Paper Mario), 1 only what the TTYD partner reaches
    static const char* const kField[] = {"Full", "Like their partner"};
    portSettingsDeclare("pm64_field", 0, 0, 1);
    portSettingsAddChoice("Enhancements", "Field abilities",
                          "Full: Parakarry's flutter flies three times as far, Lakilester floats over spikes and lava "
                          "unhurt, and Sushie carries Mario across deep water, so some parts of the game can be "
                          "skipped (never to a place with no way back). Like their partner: each reaches only what the "
                          "TTYD partner in their place does (Watt's light and sparks stay).",
                          PORT_SETTING_CHANGES_PLAY, "pm64_field", kField, 2,
                          "paper mario 64 pm64 partners field abilities parakarry flutter lakilester spikes lava "
                          "sushie swim water skip");
    // Stylish presses in their attacks (pm64_partner_pc.c's PM64_STYLISH_*: TTYD's own check and Star Power)
    portSettingsDeclare("pm64_stylish", 1, 0, 1);
    portSettingsAddToggle("Enhancements", "Stylish moves",
                          "Each of their attacks has a Stylish moment, as with TTYD's partners: press {A} as they "
                          "bounce back, land or settle after the hits, and the crowd gives more Star Power.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_stylish",
                          "paper mario 64 pm64 partners stylish moves star power audience crowd press a timing "
                          "goombario kooper bombette parakarry watt sushie lakilester bow");
    // the Spin Dash in the field (port/include/port/pm64_spin.h; GitHub #51): no ROM needed since 0.6.0 (TTYD's own
    // spin without one; Paper Mario's with one linked and its sounds on). Its row: Adventure, settings_layout.cpp
    portSettingsDeclare("pm64_spin", 0, 0, 1);
    portSettingsAddToggle("Enhancements", "Spin Dash",
                          "Mario dashes forward spinning, with Z on the keyboard or a tap of L (Spin Dash in "
                          "Bindings). With your Paper Mario ROM linked and its sounds on, it's Paper Mario's spin; "
                          "with Paper Mario 64 badges on, Rowf sells badges that improve it.",
                          PORT_SETTING_CHANGES_PLAY, "pm64_spin",
                          "paper mario 64 pm64 spin dash z l speedy spin attack dizzy attack badges first strike move "
                          "twirl whirl");
    // its look (pm64_spin_pc.c lookSet): TTYD's own spin pose, or Paper Mario's made of TTYD's pieces (a steady turn,
    // a trail of run dust and the whirlwind ribbons for motion lines); cosmetic, the dash is the same
    static const char* const kSpinLook[] = {"TTYD", "PM64"};
    portSettingsDeclare("pm64_spin_look", 0, 0, 1);
    portSettingsAddChoice("Enhancements", "Spin Dash look",
                          "TTYD: Mario spins in the pose of the game's unused spin move. PM64: a steady spin like Paper "
                          "Mario's, with a trail of dust behind and motion lines round him. Only the look; the dash is "
                          "the same.",
                          0, "pm64_spin_look", kSpinLook, 2,
                          "spin dash look style ttyd pm64 paper mario 64 dust trail motion lines speed lines whirl");
    portUiAddPoster(joinNotice);
    portUiAddPoster(unlinkedNote);
    portPauseAddForm(&kForm);
    portSettingsAddOverlay(frame, dropEvent);
  }
} sPm64Link;

} // namespace

// (settings merge 3: Paper Mario 64 partners is one choice and each of its values has the partners not in the
// party waiting around the world, pm64_npcs; port/include/port/pm64.h)
extern "C" void portPm64PartnersCarryOver(void) {
  if (!portSettingsUpgradeOnce("pm64_partners_060", portSettingsFileFound())) {
    return;
  }
  const int* npcs = portSettingsFind("pm64_npcs");
  if (portSettingsRunOverride("pm64_npcs") != nullptr || npcs == nullptr || *npcs != 0) {
    return;
  }
  const int value = joinGet();
  if (value == 0) {
    return; // (the partners off: nothing waits anywhere, and picking a value brings them)
  }
  portSettingsExtraSet("pm64_npcs", "1");
  std::printf("[pm64] partners from the settings before them: %s, around the world\n", kJoin[value]);
  std::fflush(stdout);
}

extern "C" int portPm64LinkIsRom(const char* path) {
  if (path == nullptr || path[0] == '\0') {
    return 0;
  }
  if (romName(path)) {
    return 1; // (named as one: linking it says what's wrong with it, if anything)
  }
  unsigned char head[4];
  SDL_IOStream* io = SDL_IOFromFile(path, "rb"); // (Android's content:// URIs, often without a name)
  if (io == nullptr) {
    return 0;
  }
  const size_t got = SDL_ReadIO(io, head, sizeof(head));
  SDL_CloseIO(io);
  return got == sizeof(head) && romMagic(head) ? 1 : 0;
}

extern "C" void portPm64LinkQueue(const char* path) {
  if (path != nullptr && path[0] != '\0') {
    queue(path);
  }
}

extern "C" void portPm64LinkPick(void) {
  pick();
}

extern "C" const char* portPm64LinkPoll(void) {
  work();
  return sShort.c_str();
}

extern "C" int portPm64LinkBusy(void) {
  return sPending || sReading ? 1 : 0;
}

extern "C" const char* portPm64LinkFound(int i) {
  lookFor();
  return i >= 0 && i < static_cast<int>(sFound.size()) ? sFound[size_t(i)].c_str() : nullptr;
}

// Your games (your_games.cpp): this page's own words on the last try, and its Unlink
extern "C" const char* portPm64LinkMessage(void) {
  work();
  return sReading ? portTr("Reading the ROM...") : sMessage.c_str();
}

extern "C" void portPm64LinkUnlinkNow(void) {
  unlinkRom();
}
