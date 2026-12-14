// Bring your own translation (port/include/port/translations.h, docs/TRANSLATIONS.md; GitHub #69): the
// player's translation patch, applied on their device to their own disc image and kept as the files it
// changes (<user>/translations/<id>/), then chosen in the launcher or under Language > Translation.
//
// Adding one (a thread of its own, so the launcher keeps drawing): the patch is read for what it is, the
// launcher's disc images are checked by their CRC-32 for the one it's for (a known translation by the CRC
// its page publishes; a BPS patch by the CRC it carries; any other is tried on this release's disc first),
// what was found is shown (Add / Cancel, a name for one Paper Cut doesn't know), then it's applied into a
// temporary image in the user folder with a progress bar, the files that differ from the disc are kept and
// the temporary image is deleted. The player's disc file is only ever read.
//
// At the game's start (portTranslationsDiscOpened, from disc_aurora.c) the chosen translation is checked
// against the disc that opened (its ID) and its files (all there, each its size); then they go over the
// disc's (port/mods/mods.cpp), and the game's language, Paper Cut's menus and the language row follow it.
#include "port/labs.h" // portLabOn
#include "port/offscreen.h"
#include "port/patch_apply.h"
#include "port/savestate.h" // portSaveStateNotice
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/translations.h"
#include "../file_util.h"
#include "../settings_ui.h" // gPortLauncherShown
#include "../launcher_look.h"

#include <SDL3/SDL.h>
#include <imgui.h>
#ifdef __APPLE__
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include "port/ios_pc.h" // portIosPickedDone
#endif
#endif

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <set>
#include <string>
#include <vector>

extern "C" void portSettingsLanguageSlotName(int slot, const char* name); // settings_ui.cpp

namespace {

constexpr int kMaxListed = 32;

struct Installed {
  PortTranslationInfo info{};
  std::string dir;   // its folder
  std::string label; // its name in the list: "Português (BR) (EU)"
};

std::mutex& sListLock = *new std::mutex; // (sList: the job's thread adds to it)
std::vector<Installed>& sList = *new std::vector<Installed>;
std::vector<std::string> sChoiceNames;
std::vector<const char*> sChoicePtrs;
bool sLoaded;
int* sChoice; // 0 none, else sList[n - 1]
int* sKey;    // the chosen one's id, hashed (the list's order changes as translations come and go)
int sLastChoice = -1;
bool sDiscOpened; // portTranslationsDiscOpened ran: the run's translation is settled
const char* sWhy; // said over the game once (a translation left off)
std::string sWhyText;
int sWhyFrames;

// the active translation's overlay
struct OverlayEntry {
  std::string disc, host;
  uint64_t size;
};
std::vector<OverlayEntry> sOverlay;

std::string userDir() {
  const char* u = portSettingsUserPath();
  return u != nullptr ? std::string(u) : std::string();
}
std::string rootDir() { return userDir() + "/translations"; }

int keyOf(const std::string& id) { // FNV-1a, 31 bits, never 0
  uint32_t h = 2166136261u;
  for (unsigned char c : id) {
    h = (h ^ c) * 16777619u;
  }
  h &= 0x7FFFFFFF;
  return h == 0 ? 1 : static_cast<int>(h);
}

const char* regionTag(const char* gameId) {
  return gameId[3] == 'J' ? "JP" : gameId[3] == 'P' ? "EU" : gameId[3] == 'E' ? "US" : "?";
}

const char* regionName(const char* gameId) {
  return gameId[3] == 'J' ? "Japanese" : gameId[3] == 'P' ? "European" : gameId[3] == 'E' ? "US" : "other";
}

// the translations in the user folder (each folder of it with a translation.txt)
void reload() {
  std::vector<Installed> list;
  const std::string root = rootDir();
  int count = 0;
  char** names = SDL_GlobDirectory(root.c_str(), nullptr, 0, &count);
  for (int i = 0; names != nullptr && i < count; i++) {
    if (names[i][0] == '.' || std::strchr(names[i], '/') != nullptr || std::strchr(names[i], '\\') != nullptr) {
      continue; // (the job's own: a part not finished, a temporary image)
    }
    Installed t;
    t.dir = root + "/" + names[i];
    const std::string text = portfile::readFile(t.dir + "/translation.txt");
    std::snprintf(t.info.id, sizeof(t.info.id), "%s", names[i]);
    if (text.empty() || !portTranslationParse(text.data(), text.size(), &t.info)) {
      continue;
    }
    t.label = std::string(t.info.name) + " (" + regionTag(t.info.gameId) + ")";
    list.push_back(std::move(t));
    if (list.size() >= kMaxListed) {
      break;
    }
  }
  SDL_free(names);
  std::sort(list.begin(), list.end(), [](const Installed& a, const Installed& b) { return a.label < b.label; });
  std::lock_guard<std::mutex> lock(sListLock);
  sList = std::move(list);
  sChoiceNames.clear();
  sChoiceNames.push_back("None (the disc's own text)");
  for (const Installed& t : sList) {
    sChoiceNames.push_back(t.label);
  }
  sChoicePtrs.clear();
  for (const std::string& n : sChoiceNames) {
    sChoicePtrs.push_back(n.c_str());
  }
  portSettingsSetChoices("translation", sChoicePtrs.data(), static_cast<int>(sChoicePtrs.size()));
  // the choice by its id, wherever it is in the list now
  int at = 0;
  for (size_t i = 0; i < sList.size() && *sKey != 0; i++) {
    if (keyOf(sList[i].info.id) == *sKey) {
      at = static_cast<int>(i) + 1;
    }
  }
  *sChoice = at;
  sLastChoice = at;
  sLoaded = true;
}

const Installed* chosen() {
  return *sChoice >= 1 && *sChoice <= static_cast<int>(sList.size()) ? &sList[size_t(*sChoice - 1)] : nullptr;
}

bool forThisBuild(const Installed* t) { return t != nullptr && std::strcmp(t->info.gameId, PORT_GAME_ID) == 0; }

// The choice's effects before the game runs (the launcher, the settings page): the language row's name, the
// European release's text language set to the slot it takes, Paper Cut's menus in its language.
// the translation in effect: none while the feature is hidden (TTYD_LABS=none, lab_translations=0), its saved
// choice kept for when it shows again
const Installed* inEffect() { return portLabOn("translations") ? chosen() : nullptr; }

void follow() {
  const Installed* t = inEffect();
  const int slot = forThisBuild(t) ? portTranslationSlotIndex(t->info.slot) : -1;
  portSettingsLanguageSlotName(slot, slot >= 0 ? t->info.name : nullptr);
  if (!sDiscOpened) {
    portTranslationSetActive(forThisBuild(t) ? &t->info : nullptr);
  }
}

// each frame: the list read once the user folder is known, a new choice remembered by its id
void refresh() {
  if (!sLoaded) {
    if (userDir().empty()) {
      return;
    }
    reload();
    follow();
  }
  if (*sChoice != sLastChoice) {
    sLastChoice = *sChoice;
    const Installed* t = chosen();
    *sKey = t != nullptr ? keyOf(t->info.id) : 0;
    const int slot = forThisBuild(t) ? portTranslationSlotIndex(t->info.slot) : -1;
    if (slot >= 0 && std::strcmp(PORT_GAME_ID, "G8MP01") == 0) {
      portSettings()->language = slot + 1; // (the row shows it: the translation's name in that language's place)
    }
    follow();
    portSettingsApply();
    portSettingsSave();
  }
}

// --- adding one: the job ---

enum Phase { kIdle, kChecking, kFound, kApplying, kComparing, kDone, kFailed };

struct Candidate {
  std::string path;
  std::string id; // its disc ID
  uint64_t size = 0;
  uint32_t crc = 0;
  bool checked = false; // crc known
  bool matched = false; // its CRC is the patch's (BPS) or a known translation's source
};

struct Job {
  std::atomic<int> phase{kIdle};
  std::atomic<bool> cancel{false};
  std::atomic<uint64_t> done{0}, total{1};
  std::mutex lock; // the strings
  std::string patchPath, patchName;
  std::string message; // what was found, or why it failed
  std::string step;    // what the bar is doing
  PortPatchInfo info{};
  std::vector<Candidate> discs;
  const PortKnownTranslation* known = nullptr;
  char name[96] = "";
  bool autoConfirm = false; // (tests: $TTYD_TRANSLATION_ADD)
  std::string addedId;
};
Job& sJob = *new Job;

std::string& sPicked = *new std::string; // the picker's answer (sPickLock)
std::mutex& sPickLock = *new std::mutex;
std::atomic<bool> sPickPending{false};
std::atomic<bool> sPicking{false};

// a file through SDL (Android's content:// URIs too), read at offsets
struct IoFile {
  SDL_IOStream* io = nullptr;
  std::mutex m;
};

int64_t ioRead(void* user, uint64_t at, void* out, size_t len) {
  auto* f = static_cast<IoFile*>(user);
  std::lock_guard<std::mutex> lock(f->m);
  if (SDL_SeekIO(f->io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return -1;
  }
  size_t got = 0;
  while (got < len) {
    const size_t n = SDL_ReadIO(f->io, static_cast<uint8_t*>(out) + got, len - got);
    if (n == 0) {
      break;
    }
    got += n;
  }
  return static_cast<int64_t>(got);
}

int ioWrite(void* user, uint64_t at, const void* data, size_t len) {
  auto* f = static_cast<IoFile*>(user);
  std::lock_guard<std::mutex> lock(f->m);
  if (SDL_SeekIO(f->io, static_cast<Sint64>(at), SDL_IO_SEEK_SET) < 0) {
    return 0;
  }
  return SDL_WriteIO(f->io, data, len) == len ? 1 : 0;
}

int onProgress(void* user, uint64_t done, uint64_t total) {
  (void)user;
  sJob.done = done;
  sJob.total = total > 0 ? total : 1;
  return sJob.cancel ? 1 : 0;
}

void setStep(const char* english) {
  std::lock_guard<std::mutex> lock(sJob.lock);
  sJob.step = portTr(english);
}

void fail(const std::string& why) {
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    sJob.message = why;
  }
  std::printf("[translation] not added: %s\n", why.c_str());
  std::fflush(stdout);
  sJob.phase = kFailed;
}

// the launcher's disc images (library.txt), the last one played first
std::vector<std::string> libraryDiscs() {
  std::vector<std::string> out;
  auto add = [&out](const std::string& stored) {
    std::string p = stored;
    while (!p.empty() && (p.back() == '\r' || p.back() == ' ')) {
      p.pop_back();
    }
    if (!p.empty()) {
      p = portfile::resolvePath(p);
      if (std::find(out.begin(), out.end(), p) == out.end()) {
        out.push_back(p);
      }
    }
  };
  add(portfile::readFile(userDir() + "/last_disc.txt"));
  const std::string lib = portfile::readFile(userDir() + "/library.txt");
  size_t at = 0;
  while (at < lib.size()) {
    const size_t end = std::min(lib.find('\n', at), lib.size());
    add(lib.substr(at, end - at));
    at = end + 1;
  }
  return out;
}

// A plain disc image of one of the game's releases (the ID and the GameCube mark): a compressed image's
// bytes aren't the disc's, so a patch can't go on it (the player keeps playing from it all the same).
bool plainGameDisc(const std::string& path, Candidate& c) {
  SDL_IOStream* io = SDL_IOFromFile(path.c_str(), "rb");
  if (io == nullptr) {
    return false;
  }
  uint8_t h[0x20] = {};
  const bool read = SDL_ReadIO(io, h, sizeof(h)) == sizeof(h);
  const Sint64 size = SDL_GetIOSize(io);
  SDL_CloseIO(io);
  if (!read || size <= 0 || h[0x1C] != 0xC2 || h[0x1D] != 0x33 || h[0x1E] != 0x9F || h[0x1F] != 0x3D ||
      std::memcmp(h, "G8M", 3) != 0) {
    return false;
  }
  c.path = path;
  c.id.assign(reinterpret_cast<const char*>(h), 6);
  c.size = static_cast<uint64_t>(size);
  return true;
}

uint32_t crcOf(const std::string& path, bool* ok) {
  IoFile f;
  f.io = SDL_IOFromFile(path.c_str(), "rb");
  *ok = false;
  if (f.io == nullptr) {
    return 0;
  }
  PortPatchReader r{&f, ioRead, static_cast<uint64_t>(SDL_GetIOSize(f.io))};
  int good = 0;
  const uint32_t crc = portPatchCrc32File(&r, onProgress, nullptr, &good);
  SDL_CloseIO(f.io);
  *ok = good != 0;
  return crc;
}

// The first part: what the patch is, and which of the player's discs it's for.
int checkThread(void*) {
  std::string path, forced;
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    path = sJob.patchPath;
  }
  if (const char* d = SDL_getenv("TTYD_TRANSLATION_DISC")) {
    forced = d;
  }
  IoFile f;
  f.io = SDL_IOFromFile(path.c_str(), "rb");
  if (f.io == nullptr) {
    fail(portTr("The patch file couldn't be opened."));
    return 0;
  }
  PortPatchReader patch{&f, ioRead, static_cast<uint64_t>(SDL_GetIOSize(f.io))};
  char why[300];
  PortPatchInfo info;
  const bool ok = portPatchProbe(&patch, &info, why, sizeof(why)) != 0;
  SDL_CloseIO(f.io);
  if (!ok) {
    fail(portTr(why));
    return 0;
  }
  // the player's plain disc images of the game
  std::vector<Candidate> discs;
  for (const std::string& p : forced.empty() ? libraryDiscs() : std::vector<std::string>{forced}) {
    Candidate c;
    if (plainGameDisc(p, c)) {
      discs.push_back(c);
    }
  }
  if (discs.empty()) {
    fail(portTr("A patch goes on a plain disc image (.iso or .gcm) of your game: add one in Your discs first. "
                "(A compressed image, .rvz or .ciso, can't take a patch; play from it as before once the "
                "translation is added.)"));
    return 0;
  }
  // their CRC-32s: the one a known translation, or the patch itself, names
  setStep("Checking your disc images...");
  uint64_t all = 0;
  for (const Candidate& c : discs) {
    all += c.size;
  }
  const PortKnownTranslation* known = nullptr;
  uint64_t base = 0;
  for (Candidate& c : discs) {
    if (sJob.cancel) {
      break;
    }
    IoFile d;
    d.io = SDL_IOFromFile(c.path.c_str(), "rb");
    if (d.io == nullptr) {
      continue;
    }
    PortPatchReader r{&d, ioRead, c.size};
    int good = 0;
    struct Base {
      uint64_t base, all;
    } b{base, all};
    c.crc = portPatchCrc32File(
        &r,
        [](void* u, uint64_t done, uint64_t) {
          const Base* b = static_cast<const Base*>(u);
          sJob.done = b->base + done;
          sJob.total = b->all;
          return sJob.cancel ? 1 : 0;
        },
        &b, &good);
    SDL_CloseIO(d.io);
    base += c.size;
    c.checked = good != 0;
    if (!c.checked) {
      continue;
    }
    std::printf("[translation] disc %s %s: CRC-32 %08X\n", c.id.c_str(), c.path.c_str(), c.crc);
    if (info.format == PORT_PATCH_BPS) {
      c.matched = c.crc == info.sourceCrc;
    } else if (const PortKnownTranslation* k = portTranslationKnownForDisc(c.crc, 0)) {
      c.matched = true;
      known = known != nullptr ? known : k;
    }
  }
  if (sJob.cancel) {
    sJob.phase = kIdle;
    return 0;
  }
  if (info.format == PORT_PATCH_BPS && std::none_of(discs.begin(), discs.end(), [](const Candidate& c) {
        return c.matched;
      })) {
    char text[300];
    std::snprintf(text, sizeof(text),
                  portTr("None of your disc images is the one this patch is for (it wants a disc with CRC-32 %08X)."),
                  info.sourceCrc);
    fail(text);
    return 0;
  }
  // the order they're tried in: a matched one, then this release's, then the others
  std::stable_sort(discs.begin(), discs.end(), [](const Candidate& a, const Candidate& b) {
    const int ra = a.matched ? 0 : a.id == PORT_GAME_ID ? 1 : 2;
    const int rb = b.matched ? 0 : b.id == PORT_GAME_ID ? 1 : 2;
    return ra < rb;
  });
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    sJob.info = info;
    sJob.discs = discs;
    sJob.known = known;
    const Candidate& c = discs.front();
    char text[400];
    if (known != nullptr) {
      std::snprintf(sJob.name, sizeof(sJob.name), "%s", known->name);
      // (by the disc's CRC: the translation is told apart for sure once applied, by what it changes)
      std::snprintf(text, sizeof(text),
                    portTr("Found: %s, for the %s disc (%s), it seems: your disc image %s is the one it's made "
                           "for. If it's another translation, give it its own name."),
                    known->name, portTr(regionName(known->gameId)), known->credits, c.path.c_str());
    } else {
      if (sJob.name[0] == '\0') {
        std::snprintf(sJob.name, sizeof(sJob.name), "%s", portTr("My translation"));
      }
      std::snprintf(text, sizeof(text),
                    c.matched ? portTr("Found: a translation patch for the %s disc (its checksum matches your disc "
                                       "image %s). Name it, then add it.")
                              : portTr("Found: a translation patch. Paper Cut doesn't know it: it will be tried on "
                                       "your %s disc image %s (and your other discs if that isn't the one). Name "
                                       "it, then add it."),
                    portTr(regionName(c.id.c_str())), c.path.c_str());
    }
    sJob.message = text;
    if (const char* n = SDL_getenv("TTYD_TRANSLATION_NAME")) { // (tests: the name the player would type)
      std::snprintf(sJob.name, sizeof(sJob.name), "%s", n);
    }
  }
  sJob.phase = kFound;
  return 0;
}

// a folder made for the translation's files, deleted again if it doesn't finish
struct Written {
  std::string dir;
  std::vector<std::string> files; // disc paths
  uint64_t bytes = 0;
};

void removeWritten(const Written& w) {
  std::set<std::string, std::greater<std::string>> dirs; // (deepest first)
  for (const std::string& p : w.files) {
    SDL_RemovePath((w.dir + "/files" + p).c_str());
    for (size_t at = p.rfind('/'); at != std::string::npos && at > 0; at = p.rfind('/', at - 1)) {
      dirs.insert(p.substr(0, at));
    }
  }
  for (const std::string& d : dirs) {
    SDL_RemovePath((w.dir + "/files" + d).c_str());
  }
  SDL_RemovePath((w.dir + "/files").c_str());
  SDL_RemovePath((w.dir + "/translation.txt").c_str());
  SDL_RemovePath((w.dir + "/files.txt").c_str());
  SDL_RemovePath(w.dir.c_str());
}

struct DiffCtx {
  IoFile* image;
  Written* w;
  bool failed = false;
  bool text = false;      // it changed a message file
  bool knownText = false; // it changed one under the known translation's textDir, with its language's mark
  const PortKnownTranslation* maybe = nullptr; // the known translation for this disc, if any
  int kind = PORT_TRANSLATION_COSMETIC;
  std::set<std::string> textDirs; // the /msg/<X>/ folders it changed
};

int keepFile(void* user, const char* path, uint64_t at, uint32_t size) {
  auto* c = static_cast<DiffCtx*>(user);
  const std::string p = path;
  // (a path from the patched image's file table: only plain names go in the folder)
  if (p.find("/../") != std::string::npos || p.find('\\') != std::string::npos || p.find(':') != std::string::npos) {
    c->failed = true;
    return 1;
  }
  const std::string host = c->w->dir + "/files" + p;
  SDL_CreateDirectory(host.substr(0, host.rfind('/')).c_str());
  SDL_IOStream* out = SDL_IOFromFile(host.c_str(), "wb");
  if (out == nullptr) {
    c->failed = true;
    return 1;
  }
  c->w->files.push_back(p);
  std::vector<uint8_t> buf(1 << 20);
  uint64_t left = size;
  const bool knownDir = c->maybe != nullptr && portTranslationIsText(path) &&
                        SDL_strncasecmp(path, c->maybe->textDir, std::strlen(c->maybe->textDir)) == 0;
  while (left > 0) {
    const size_t n = static_cast<size_t>(std::min<uint64_t>(left, buf.size()));
    if (ioRead(c->image, at, buf.data(), n) != static_cast<int64_t>(n) || SDL_WriteIO(out, buf.data(), n) != n) {
      SDL_CloseIO(out);
      c->failed = true;
      return 1;
    }
    if (knownDir && !c->knownText && portTranslationTextMarked(c->maybe, buf.data(), n)) {
      c->knownText = true;
    }
    at += n;
    left -= n;
  }
  if (!SDL_CloseIO(out)) {
    c->failed = true;
    return 1;
  }
  c->w->bytes += size;
  c->kind |= portTranslationFileKind(path);
  if (portTranslationIsText(path)) {
    c->text = true;
    const size_t second = p.find('/', 5);
    if (second != std::string::npos) {
      c->textDirs.insert(p.substr(0, second + 1));
    }
  }
  return 0;
}

// The second part, once the player said Add: apply, keep the changed files, describe them.
int applyThread(void*) {
  std::vector<Candidate> discs;
  std::string patchPath, name;
  PortPatchInfo info;
  const PortKnownTranslation* known;
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    discs = sJob.discs;
    patchPath = sJob.patchPath;
    name = sJob.name;
    info = sJob.info;
    known = sJob.known;
  }
  const std::string root = rootDir();
  SDL_CreateDirectory(root.c_str());
  const std::string temp = root + "/.applying.iso";
  std::string why;
  for (const Candidate& disc : discs) {
    if (sJob.cancel) {
      break;
    }
    // room for a whole image for a moment (then only the changed files stay)
    std::error_code ec;
    const auto space = std::filesystem::space(std::filesystem::path(std::u8string(root.begin(), root.end())), ec);
    const uint64_t need = disc.size + (disc.size / 8) + (256ull << 20);
    if (!ec && space.available < need) {
      char text[300];
      std::snprintf(text, sizeof(text),
                    portTr("Not enough free space: adding it needs about %.1f GB free for a moment (%.1f GB is)."),
                    double(need) / 1e9, double(space.available) / 1e9);
      fail(text);
      return 0;
    }
    sJob.phase = kApplying;
    setStep("Applying the patch...");
    IoFile src, pat, out;
    src.io = SDL_IOFromFile(disc.path.c_str(), "rb");
    pat.io = SDL_IOFromFile(patchPath.c_str(), "rb");
    out.io = SDL_IOFromFile(temp.c_str(), "w+b");
    if (src.io == nullptr || pat.io == nullptr || out.io == nullptr) {
      for (IoFile* f : {&src, &pat, &out}) {
        if (f->io != nullptr) {
          SDL_CloseIO(f->io);
        }
      }
      SDL_RemovePath(temp.c_str());
      fail(portTr("The patch, your disc image or the user folder couldn't be opened."));
      return 0;
    }
    PortPatchReader s{&src, ioRead, disc.size};
    PortPatchReader p{&pat, ioRead, static_cast<uint64_t>(SDL_GetIOSize(pat.io))};
    PortPatchWriter w{&out, ioWrite, ioRead};
    uint64_t targetSize = 0;
    char whyBuf[300] = "";
    const int r = portPatchApply(&p, &s, &w, &targetSize, onProgress, nullptr, whyBuf, sizeof(whyBuf));
    SDL_CloseIO(pat.io);
    if (r != PORT_PATCH_OK) {
      SDL_CloseIO(src.io);
      SDL_CloseIO(out.io);
      SDL_RemovePath(temp.c_str());
      if (r == PORT_PATCH_CANCELLED) {
        break;
      }
      std::printf("[translation] %s on %s: %s\n", patchPath.c_str(), disc.path.c_str(), whyBuf);
      why = whyBuf;
      continue; // (another disc of the player's may be the one)
    }
    // the patched image's CRC-32, then its files against the disc's
    sJob.phase = kComparing;
    setStep("Checking the result...");
    PortPatchReader t{&out, ioRead, targetSize};
    int good = 0;
    const uint32_t targetCrc = portPatchCrc32File(&t, onProgress, nullptr, &good);
    std::printf("[translation] patched image: %llu bytes, CRC-32 %08X (the disc's %08X)\n",
                static_cast<unsigned long long>(targetSize), targetCrc, disc.crc);
    setStep("Keeping the files it changes...");
    PortTranslationInfo ti{};
    portTranslationMakeId(name.c_str(), ti.id, sizeof(ti.id));
    std::string id = ti.id;
    for (int n = 2; n < 100; n++) { // (a name in use: another folder)
      SDL_PathInfo pi;
      if (!SDL_GetPathInfo((root + "/" + id).c_str(), &pi)) {
        break;
      }
      id = std::string(ti.id) + "-" + std::to_string(n);
    }
    Written written;
    written.dir = root + "/." + id + ".part";
    SDL_CreateDirectory(written.dir.c_str());
    DiffCtx ctx;
    ctx.image = &out;
    ctx.w = &written;
    ctx.maybe = portTranslationKnownForDisc(disc.crc, 0);
    unsigned system = 0;
    int removed = 0;
    const int d = good ? portDiscDiff(&s, &t, keepFile, &ctx, &system, &removed, onProgress, nullptr, whyBuf,
                                      sizeof(whyBuf))
                       : PORT_PATCH_FAILED;
    SDL_CloseIO(src.io);
    SDL_CloseIO(out.io);
    SDL_RemovePath(temp.c_str());
    if (d != PORT_PATCH_OK || ctx.failed || written.files.empty()) {
      removeWritten(written);
      if (d == PORT_PATCH_CANCELLED && !ctx.failed) {
        break;
      }
      fail(ctx.failed ? portTr("The translation's files couldn't be written (is the storage full?).")
           : written.files.empty() && d == PORT_PATCH_OK
               ? portTr("This patch doesn't change any of the game's files Paper Cut reads (only its code, which "
                        "Paper Cut doesn't run): there's nothing to add.")
               : std::string(good ? whyBuf : portTr("The patched image couldn't be read back.")));
      return 0;
    }
    // what it is
    known = portTranslationKnown(disc.crc, targetCrc, ctx.knownText);
    if (known != nullptr && known->targetCrc == 0 && name != known->name) {
      known = nullptr; // (recognised by what it changed, but the player named it as another: theirs)
    }
    std::snprintf(ti.id, sizeof(ti.id), "%s", id.c_str());
    std::snprintf(ti.name, sizeof(ti.name), "%s", name.c_str());
    std::snprintf(ti.gameId, sizeof(ti.gameId), "%s", disc.id.c_str());
    ti.sourceCrc = disc.crc;
    ti.targetCrc = targetCrc;
    ti.files = static_cast<int>(written.files.size());
    ti.bytes = written.bytes;
    ti.system = system;
    ti.kind = ctx.kind;
    ti.removed = removed;
    if (known != nullptr) {
      std::snprintf(ti.lang, sizeof(ti.lang), "%s", known->lang);
      std::snprintf(ti.slot, sizeof(ti.slot), "%s", known->slot != nullptr ? known->slot : "");
      std::snprintf(ti.credits, sizeof(ti.credits), "%s", known->credits);
      std::snprintf(ti.known, sizeof(ti.known), "%s", known->id);
    } else if (disc.id == "G8MP01" && ctx.textDirs.size() == 1) {
      // the European disc: a translation that rewrote one language's text takes that language's place
      static const struct {
        const char* dir;
        const char* slot;
      } kDirs[] = {{"/msg/US/", "en"}, {"/msg/DE/", "de"}, {"/msg/FR/", "fr"}, {"/msg/SP/", "es"}, {"/msg/IT/", "it"}};
      for (const auto& k : kDirs) {
        if (SDL_strcasecmp(ctx.textDirs.begin()->c_str(), k.dir) == 0) {
          std::snprintf(ti.slot, sizeof(ti.slot), "%s", k.slot);
        }
      }
    }
    std::string files;
    {
      // files.txt: each kept file's size and disc path (read at the game's start; no folder walk)
      for (const std::string& f2 : written.files) {
        SDL_PathInfo pi; // not a picked path: the copy this page wrote in the user folder
        if (SDL_GetPathInfo((written.dir + "/files" + f2).c_str(), &pi)) {
          files += std::to_string(pi.size) + "\t" + f2 + "\n";
        }
      }
    }
    char desc[2048];
    const size_t n = portTranslationFormat(&ti, desc, sizeof(desc));
    const std::string final = root + "/" + id;
    if (n == 0 || !portfile::writeAll(written.dir + "/files.txt", files.data(), files.size()) ||
        !portfile::writeAll(written.dir + "/translation.txt", desc, n) ||
        !SDL_RenamePath(written.dir.c_str(), final.c_str())) {
      removeWritten(written);
      fail(portTr("The translation couldn't be saved in the user folder."));
      return 0;
    }
    std::printf("[translation] added %s (%s, %s): %d files, %llu bytes, slot %s, %s%s\n", ti.name, ti.id, ti.gameId,
                ti.files, static_cast<unsigned long long>(ti.bytes), ti.slot[0] ? ti.slot : "-",
                ti.kind == PORT_TRANSLATION_DATA ? "data" : "cosmetic", known != nullptr ? ", known" : "");
    std::fflush(stdout);
    {
      std::lock_guard<std::mutex> lock(sJob.lock);
      sJob.addedId = ti.id;
      char text[400];
      std::snprintf(text, sizeof(text), portTr("Added: %s, for the %s disc. Choose it as the translation to play in it."),
                    ti.name, portTr(regionName(ti.gameId)));
      sJob.message = text;
      if (system & PORT_DISC_DOL) {
        sJob.message += " ";
        sJob.message += portTr("(It also changes the game's code, which Paper Cut doesn't run: anything the patch "
                               "changes there isn't in Paper Cut.)");
      }
    }
    sJob.phase = kDone;
    return 0;
  }
  if (sJob.cancel) {
    std::lock_guard<std::mutex> lock(sJob.lock);
    sJob.message = portTr("Cancelled: nothing was added.");
    sJob.phase = kFailed;
    return 0;
  }
  fail(why.empty() ? portTr("None of your disc images is the one this patch is for.")
                   : portTr("None of your disc images is the one this patch is for.") + std::string(" (") + why +
                         ")");
  return 0;
}

void startThread(int (*fn)(void*)) {
  SDL_Thread* t = SDL_CreateThread(fn, "translation", nullptr);
  if (t != nullptr) {
    SDL_DetachThread(t);
  } else {
    fn(nullptr);
  }
}

bool busy() {
  const int p = sJob.phase;
  return p == kChecking || p == kApplying || p == kComparing;
}

void begin(const std::string& path) {
  if (busy() || path.empty()) {
    return;
  }
  if (portStateSyncLinked()) {
    std::lock_guard<std::mutex> lock(sJob.lock);
    sJob.message = portTr("Not while playing online: add it once the session is over.");
    sJob.phase = kFailed;
    return;
  }
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    sJob.patchPath = path;
    const size_t slash = path.find_last_of("/\\");
    sJob.patchName = slash == std::string::npos ? path : path.substr(slash + 1);
    sJob.message.clear();
    sJob.name[0] = '\0';
    sJob.known = nullptr;
    sJob.addedId.clear();
  }
  sJob.cancel = false;
  sJob.done = 0;
  sJob.total = 1;
  setStep("Reading the patch...");
  sJob.phase = kChecking;
  std::printf("[translation] adding %s\n", path.c_str());
  startThread(checkThread);
}

void confirm() {
  if (sJob.phase != kFound) {
    return;
  }
  sJob.cancel = false;
  sJob.done = 0;
  sJob.phase = kApplying;
  startThread(applyThread);
}

void picked(void*, const char* const* files, int) {
  if (files != nullptr && files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sPickLock);
    sPicked = files[0];
    sPickPending = true;
  }
  sPicking = false;
}

void pick() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "xdelta;vcdiff;delta;bps;ips;ppf"}, {nullptr, "*"}};
  kFilters[0].name = portTr("Translation patch");
  kFilters[1].name = portTr("All files");
  if (!portOffscreen() && sPicking.exchange(true)) {
    return;
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

// the job's outcome taken on the drawing thread: the list read again once one is added (and chosen)
void work() {
  refresh();
  if (sPickPending.exchange(false)) {
    std::string p;
    {
      std::lock_guard<std::mutex> lock(sPickLock);
      p.swap(sPicked);
    }
    begin(p);
  }
  static int sSeen = kIdle;
  const int phase = sJob.phase;
  if (phase != sSeen) {
    sSeen = phase;
    if (phase == kDone) {
#if defined(__APPLE__) && TARGET_OS_IPHONE
      portIosPickedDone(sJob.patchPath.c_str()); // (the picker's copy: applied, so gone)
#endif
      reload();
      std::string id;
      {
        std::lock_guard<std::mutex> lock(sJob.lock);
        id = sJob.addedId;
      }
      for (size_t i = 0; i < sList.size(); i++) {
        if (id == sList[i].info.id) {
          *sChoice = static_cast<int>(i) + 1; // (chosen: refresh() keeps it by its id)
        }
      }
    }
    if (phase == kFound && sJob.autoConfirm) {
      confirm();
    }
  }
}

// Delete: the files it wrote, by its own list, then its folder (never a walk of the folder)
void remove(const Installed& t) {
  Written w;
  w.dir = t.dir;
  const std::string list = portfile::readFile(t.dir + "/files.txt");
  size_t at = 0;
  while (at < list.size()) {
    const size_t end = std::min(list.find('\n', at), list.size());
    const std::string line = list.substr(at, end - at);
    const size_t tab = line.find('\t');
    if (tab != std::string::npos && tab + 1 < line.size() && line[tab + 1] == '/' &&
        line.find("..") == std::string::npos) {
      w.files.push_back(line.substr(tab + 1));
    }
    at = end + 1;
  }
  removeWritten(w);
  std::printf("[translation] deleted %s\n", t.info.id);
}

// --- drawing: the launcher's entry and the settings page's, one panel ---

// parts (the launcher's): 1 the choice, 2 the rest (what the chosen one is, a patch's progress, Add, Delete); choiceW:
// the choice's width (0: as it fits)
void drawPanel(float scale, bool launcher, int parts = 3, float choiceW = 0.f) {
  work();
  auto button = [&](const char* label, bool primary = false) {
    // (a label ending in "..." opens a picker: drawn without the dots, a chevron at its right end)
    const std::string shown = portui::pageLabel(label);
    const char* use = shown.empty() ? label : shown.c_str();
    const bool pressed =
        launcher ? launcherButton(use, ImVec2(0, 0), scale, primary ? LauncherButton::Primary : LauncherButton::Normal)
                 : ImGui::Button(use);
    if (!shown.empty()) {
      if (launcher) {
        portui::pageChevronInk(primary ? IM_COL32(255, 250, 240, 255) : IM_COL32(86, 40, 30, 255), scale);
      } else {
        portui::pageChevron();
      }
    }
    return pressed;
  };
  const int phase = sJob.phase;
  const Installed* t = chosen();
  if (launcher && (parts & 1) != 0) {
    // the choice itself (the settings page has its row above this)
    ImGui::TextUnformatted(portTr("Translation"));
    ImGui::SameLine(0, 10.f * scale);
    ImGui::SetNextItemWidth(choiceW > 0.f ? choiceW
                                          : std::max(160.f * scale, ImGui::GetContentRegionAvail().x * 0.6f));
    const char* preview = *sChoice >= 0 && *sChoice < static_cast<int>(sChoicePtrs.size()) ? sChoicePtrs[*sChoice] : "";
    if (choiceW > 0.f && *sChoice == 0) {
      preview = portTr("None"); // (a narrow choice, the footlights' strip: the list still says whose text it is)
    }
    if (ImGui::BeginCombo("##translation_choice", preview)) {
      for (int i = 0; i < static_cast<int>(sChoicePtrs.size()); i++) {
        if (ImGui::Selectable(sChoicePtrs[i], *sChoice == i)) {
          *sChoice = i;
          launcherSound(LauncherSound::Select);
        }
      }
      ImGui::EndCombo();
    }
  }
  if (launcher && (parts & 2) == 0) {
    return;
  }
  if (t != nullptr) {
    std::string about = t->info.credits[0] ? std::string(t->info.credits) : std::string();
    if (!forThisBuild(t)) {
      about += (about.empty() ? "" : " ");
      about += portTrf("For the %s disc: it's used when that disc is played.", portTr(regionName(t->info.gameId)));
    } else if (t->info.slot[0] && std::strcmp(PORT_GAME_ID, "G8MP01") == 0) {
      static const char* const kSlotNames[] = {"English", "German", "French", "Spanish", "Italian"};
      about += (about.empty() ? "" : " ");
      about += portTrf("It takes the place of the game's %s.", portTr(kSlotNames[portTranslationSlotIndex(t->info.slot)]));
    }
    if (t->info.kind == PORT_TRANSLATION_DATA) {
      about += (about.empty() ? "" : " ");
      about += portTr("Online, everyone needs the same translation (it changes more than text and pictures).");
    }
    if (!about.empty()) {
      ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
      ImGui::TextWrapped("%s", about.c_str());
      ImGui::PopStyleColor();
    }
  }
  std::string message, step;
  {
    std::lock_guard<std::mutex> lock(sJob.lock);
    message = sJob.message;
    step = sJob.step;
  }
  if (phase == kChecking || phase == kApplying || phase == kComparing) {
    const float f = static_cast<float>(double(sJob.done) / double(std::max<uint64_t>(sJob.total, 1)));
    ImGui::ProgressBar(std::clamp(f, 0.f, 1.f), ImVec2(-1.f, 0.f), step.c_str());
    if (button(portTrLabel("Cancel##translation_cancel"))) {
      sJob.cancel = true;
      launcherSound(LauncherSound::Back);
    }
    return;
  }
  if (phase == kFound) {
    ImGui::TextWrapped("%s", message.c_str());
    // its name (a known one's filled in, and still the player's to change)
    ImGui::TextUnformatted(portTr("Name"));
    ImGui::SameLine();
    ImGui::SetNextItemWidth(-1.f);
    ImGui::InputText("##translation_name", sJob.name, sizeof(sJob.name));
    if (button(portTrLabel("Add it##translation_add"), true) && sJob.name[0] != '\0') {
      launcherSound(LauncherSound::Select);
      confirm();
    }
    ImGui::SameLine();
    if (button(portTrLabel("Cancel##translation_cancel"))) {
      sJob.phase = kIdle;
      launcherSound(LauncherSound::Back);
    }
    return;
  }
  if (button(portTrLabel("Add a translation patch...##translation_pick"))) {
    pick();
  }
  if (t != nullptr) {
    ImGui::SameLine();
    static bool sSure = false;
    if (!sSure) {
      if (button(portTrLabel("Delete##translation_delete"))) {
        sSure = true;
      }
    } else {
      if (button(portTrLabel("Delete it##translation_delete_sure"))) {
        const Installed copy = *t;
        *sChoice = 0;
        refresh();
        remove(copy);
        reload();
        follow();
        sSure = false;
        launcherSound(LauncherSound::Back);
      }
      ImGui::SameLine();
      if (button(portTrLabel("Keep it##translation_keep"))) {
        sSure = false;
      }
    }
  }
  if ((phase == kDone || phase == kFailed) && !message.empty()) {
    ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
    ImGui::TextWrapped("%s", message.c_str());
    ImGui::PopStyleColor();
  }
}

void below(int inGame) {
  if (inGame) {
    // (adding one reads whole disc images: from the launcher or the page before a game runs)
    work();
    const Installed* t = chosen();
    if (t != nullptr && t->info.credits[0]) {
      ImGui::TextDisabled("%s", t->info.credits);
    }
    ImGui::TextDisabled("%s", portTr("Add or delete translations in the launcher."));
    return;
  }
  drawPanel(1.f, false);
}

// the reason a translation was left off, over the game a moment after it shows (as the text language's)
void sayWhy(int pageOpen) {
  (void)pageOpen;
  if (sWhy != nullptr && ++sWhyFrames == 90) {
    portSaveStateNotice(sWhy);
    sWhy = nullptr;
  }
  if (!gPortLauncherShown) {
    work();
  }
}

bool patchName(const char* path) {
  const char* dot = std::strrchr(path, '.');
  return dot != nullptr && SDL_strcasestr(".xdelta.vcdiff.delta.bps.ips.ppf.", (std::string(dot) + ".").c_str()) != nullptr;
}

// a patch dropped on the window: added (the launcher shows it)
int dropEvent(const void* sdlEvent) {
  const SDL_Event* e = static_cast<const SDL_Event*>(sdlEvent);
  if (e->type != SDL_EVENT_DROP_FILE || e->drop.data == nullptr || !patchName(e->drop.data) || !gPortLauncherShown) {
    return 0;
  }
  begin(e->drop.data);
  return 1;
}

constexpr const char* kNone[] = {"None (the disc's own text)"};

struct TranslationSettings {
  TranslationSettings() {
    sChoice = portSettingsDeclare("translation", 0, 0, kMaxListed);
    sKey = portSettingsDeclare("translation_key", 0, 0, 0x7FFFFFFF);
    portSettingsAddChoice("Language", "Translation",
                          "A fan translation you added from its patch, applied to your own disc image on this device "
                          "and kept as the files it changes. Its language becomes the game's, and Paper Cut's menus "
                          "follow it where they have it.",
                          PORT_SETTING_NEXT_START, "translation", kNone, 1,
                          "translation translate patch fan language portugues portuguese brasil brazil xdelta");
    portSettingsSetBelow("translation", below);
    portSettingsAddOverlay(sayWhy, dropEvent);
  }
} sTranslationSettings;

} // namespace

extern "C" void portTranslationsDiscOpened(const char* discId) {
  if (sChoice == nullptr) {
    return;
  }
  sDiscOpened = true;
  sOverlay.clear();
  portTranslationSetActive(nullptr);
  reload();
  const Installed* t = inEffect();
  if (t == nullptr) {
    follow();
    return;
  }
  if (std::strcmp(t->info.gameId, discId) != 0) {
    sWhyText = portTrf("Translation: %s is for the %s disc, so this game plays with its own text.", t->info.name,
                       portTr(regionName(t->info.gameId)));
    sWhy = sWhyText.c_str();
    follow();
    return;
  }
  // its files: every one listed there, each its size (a folder changed by hand: none of them is used)
  std::vector<OverlayEntry> files;
  const std::string list = portfile::readFile(t->dir + "/files.txt");
  bool whole = !list.empty();
  size_t at = 0;
  while (at < list.size() && whole) {
    const size_t end = std::min(list.find('\n', at), list.size());
    const std::string line = list.substr(at, end - at);
    at = end + 1;
    const size_t tab = line.find('\t');
    if (tab == std::string::npos || tab + 1 >= line.size() || line[tab + 1] != '/' ||
        line.find("..") != std::string::npos) {
      whole = false;
      break;
    }
    OverlayEntry e;
    e.size = std::strtoull(line.substr(0, tab).c_str(), nullptr, 10);
    e.disc = line.substr(tab + 1);
    e.host = t->dir + "/files" + e.disc;
    SDL_PathInfo pi; // not a picked path: the kept copy in the user folder
    whole = SDL_GetPathInfo(e.host.c_str(), &pi) && pi.type == SDL_PATHTYPE_FILE && pi.size == e.size;
    files.push_back(std::move(e));
  }
  if (!whole) {
    sWhyText = portTrf("Translation: %s is incomplete (its folder was changed), so this game plays with its own "
                       "text. Delete it and add it again.",
                       t->info.name);
    sWhy = sWhyText.c_str();
    follow();
    return;
  }
  sOverlay = std::move(files);
  portTranslationSetActive(&t->info);
  follow();
  std::printf("[translation] %s (%s): %zu files over the disc, slot %s, menus %s\n", t->info.name, t->info.id,
              sOverlay.size(), t->info.slot[0] ? t->info.slot : "-", t->info.lang[0] ? t->info.lang : "-");
  std::fflush(stdout);
}

extern "C" int portTranslationOverlayCount(void) {
  return portTranslationActive() != nullptr ? static_cast<int>(sOverlay.size()) : 0;
}

extern "C" int portTranslationOverlayFile(int i, const char** discPath, uint64_t* size, const char** hostPath) {
  if (i < 0 || i >= portTranslationOverlayCount()) {
    return 0;
  }
  *discPath = sOverlay[size_t(i)].disc.c_str();
  *size = sOverlay[size_t(i)].size;
  *hostPath = sOverlay[size_t(i)].host.c_str();
  return 1;
}

// The launcher's entry, under the discs (launcher_ui.cpp): the choice, Add a translation patch..., the
// progress and Cancel, Delete, and the chosen one's credits.
// tests: $TTYD_TRANSLATION_ADD's patch added at the launcher's first draw of the panel
static void launcherTestAdd() {
  static bool sTest = false;
  if (!sTest) {
    sTest = true;
    if (const char* p = SDL_getenv("TTYD_TRANSLATION_ADD")) {
      sJob.autoConfirm = true;
      begin(p);
    }
  }
}

void portTranslationsLauncherDraw(float scale) {
  if (sChoice == nullptr) {
    return;
  }
  launcherTestAdd();
  drawPanel(scale, true);
}

// The same in parts (the launcher's footlights: the choice beside the text language, the rest under it): 1 the
// choice (choiceW wide, 0 as it fits), 2 the rest
void portTranslationsLauncherDrawParts(float scale, int parts, float choiceW) {
  if (sChoice == nullptr) {
    return;
  }
  launcherTestAdd();
  drawPanel(scale, true, parts, choiceW);
}

// A patch being checked, named, applied or just done (its progress, its name and Add it, or how it went to show)
bool portTranslationsLauncherBusy() {
  const int phase = sJob.phase;
  return phase != kIdle;
}

// A patch picked with the launcher's Add (by its name): added here instead of listed as a disc.
bool portTranslationsTakePicked(const char* path) {
  if (path == nullptr || !patchName(path)) {
    return false;
  }
  begin(path);
  return true;
}

// The installed translations' credits (the launcher's About), one a line ("" for none).
std::string portTranslationsCredits() {
  work();
  std::string out;
  std::lock_guard<std::mutex> lock(sListLock);
  for (const Installed& t : sList) {
    if (t.info.credits[0]) {
      out += std::string(t.info.name) + " (" + regionTag(t.info.gameId) + "): " + t.info.credits + "\n";
    }
  }
  return out;
}
