// The texture pack list (Experimental "texture_packs", port/include/port/texture_packs.h): the textures folder's packs
// one by one (folders and zips, each with an optional pack.json), on or off; their PNGs compressed for the GPU as they
// load (BC7 or ASTC 4x4, cached); the folder watched while the game runs (a change reloads the packs); and the scene's
// textures dumped as PNGs on one key, to make a pack from. The Start menu's form (the game's UI kit) and the full
// page's section (with the packs' thumbnails) show the same list.
#include "../hd/hd_core.h"
#include "../launcher_shot.h"
#include "../hd/pack_compress.h"
#include "../file_util.h"

#include <aurora/aurora.h>
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <dolphin/gx/GXAurora.h>
#include <aurora/imgui.h>
#include <aurora/texture.hpp>

#include "port/bindings.h"
#include "port/hd_textures.h"
#include "port/remake_icons.h"
#include "port/remake_toggle.h"
#include "port/json.h"
#include "port/labs.h"
#include "port/mods.h"
#include "port/offscreen.h"
#include "port/pause_forms.h"
#include "port/settings.h"
#include "port/texture_packs.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <exception>
#include <filesystem>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <thread>
#include <vector>

extern "C" void portSettingsOpenAt(const char* tab); // settings_ui.cpp
namespace aurora {
extern AuroraConfig g_config; // (Aurora's own: its texture dumps switch, as mods.cpp sets it)
}

namespace {

namespace fs = std::filesystem;

constexpr const char* kLab = "texture_packs";
constexpr const char* kTab = "Mods";
constexpr const char* kSection = "Texture pack list";
const char* const kCompressChoices[] = {"Off", "Auto"};

#if !defined(__ANDROID__) && !(defined(__APPLE__) && TARGET_OS_IPHONE)
#define PACKS_OPEN_FOLDERS 1
#endif

int* sWatch;    // texture_packs_watch: reload when the folder changes
int* sCompress; // texture_packs_compress: 0 off, 1 the GPU's own (BC7 or ASTC)

std::string userPath() {
  const char* p = portSettingsUserPath();
  std::string s = p != nullptr ? p : ".";
  while (!s.empty() && (s.back() == '/' || s.back() == '\\')) {
    s.pop_back();
  }
  return s;
}
std::string texturesDir() { return userPath() + "/textures"; }
std::string dumpsDir() { return userPath() + "/texture_dumps"; }
std::string stateFile() { return userPath() + "/texture_packs.txt"; }
std::string cacheDir() {
  std::string d = portModsDumpDir(); // <cache>/texture_dumps
  const size_t slash = d.find_last_of('/');
  return (slash == std::string::npos ? userPath() : d.substr(0, slash)) + "/pack_cache";
}

fs::path u8path(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }
std::string fromPath(const fs::path& p) {
  // (a name that isn't valid UTF-16 on Windows, an unpaired surrogate, throws here: a pack's file named so
  // ended the game at its start, the scan being on the main thread and the watch thread; "" leaves it out)
  try {
    const std::u8string u = p.generic_u8string();
    return std::string(u.begin(), u.end());
  } catch (const std::exception&) {
    return {};
  }
}

std::string lower(std::string s) {
  for (char& c : s) {
    c = char(std::tolower(static_cast<unsigned char>(c)));
  }
  return s;
}
bool endsWith(const std::string& s, const char* tail) {
  const size_t n = std::strlen(tail);
  return s.size() >= n && s.compare(s.size() - n, n, tail) == 0;
}
// a pack's texture: a Dolphin-named .png or .dds (not a sidecar mip: Aurora asks for those itself)
bool isTexture(const std::string& rel) {
  const std::string base = rel.substr(rel.rfind('/') + 1);
  const std::string name = lower(base);
  if ((!endsWith(name, ".png") && !endsWith(name, ".dds")) || name.find("_mip") != std::string::npos) {
    return false;
  }
  return aurora::texture::parse_replacement_filename(base).has_value();
}
// the folders the list leaves alone: the HD textures' and the remake's sets (registered by their own features)
bool reserved(const std::string& name) {
  return name == PORT_HD_FOLDER || name == PORT_REMAKE_FOLDER || name.empty() || name[0] == '.';
}

// ---------------------------------------------------------------- the packs

struct Pack {
  std::string id;   // its folder or zip name in the textures folder; "" the files loose in it
  std::string name, author, description, version, thumb; // pack.json's (thumb: a path in the pack)
  bool zip = false;
  std::string path;   // the folder or zip on disk
  std::string prefix; // a zip's one top folder ("Pack/"), its files' common start
  std::shared_ptr<const void> zipHandle;
  uint64_t zipStamp = 0;
  std::vector<std::pair<std::string, uint64_t>> files; // textures: path in the pack, a stamp (size, time)
  std::string error;
  const char* errorFormat = nullptr; // error's English format ("...: %s"), translated as it is shown (errorText)
  std::string errorDetail;           // and what fills it (the reader's own words)
  bool on = true;
  std::string vroot; // its registrations' virtual folder ("p3/")
};

std::mutex sStateLock;
std::set<std::string> sOff; // packs turned off (texture_packs.txt)
bool sStateRead = false;

void readState() {
  std::lock_guard lk(sStateLock);
  if (sStateRead) {
    return;
  }
  sStateRead = true;
  const std::string text = portfile::readFile(stateFile());
  size_t at = 0;
  while (at < text.size()) {
    size_t end = text.find('\n', at);
    if (end == std::string::npos) {
      end = text.size();
    }
    std::string line = text.substr(at, end - at);
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (line.compare(0, 4, "off ") == 0) {
      sOff.insert(line.substr(4));
    }
    at = end + 1;
  }
}

void writeState() {
  std::string text = "# Paper Cut's texture packs turned off (Settings > Games and mods > Texture pack list)\n";
  {
    std::lock_guard lk(sStateLock);
    for (const std::string& id : sOff) {
      text += "off " + id + "\n";
    }
  }
  portfile::writeAll(stateFile(), text.data(), text.size(), portfile::kNoSync);
}

bool packOn(const std::string& id) {
  readState();
  std::lock_guard lk(sStateLock);
  return sOff.count(id) == 0;
}

uint64_t stampOf(uint64_t size, int64_t time) { return size * 0x9E3779B97F4A7C15ull ^ uint64_t(time); }

bool readPackFile(const Pack& p, const std::string& rel, std::vector<uint8_t>& out) {
  if (p.zip) {
    return portModsZipRead(p.zipHandle.get(), rel, out);
  }
  out = portfile::readAll(p.path + "/" + rel);
  return !out.empty();
}

void readManifest(Pack& p, const std::string& manifestRel) {
  std::vector<uint8_t> bytes;
  if (!readPackFile(p, manifestRel, bytes)) {
    return;
  }
  port_json::Json j;
  std::string err;
  if (!port_json::parseJson(bytes, j, err) || j.type != port_json::Json::Object) {
    p.errorFormat = "pack.json can't be read: %s";
    p.errorDetail = err;
    p.error = "pack.json can't be read: " + err;
    return;
  }
  // (text only: a manifest never names code, and anything else in it is ignored)
  p.name = j.str("name").substr(0, 60);
  p.author = j.str("author").substr(0, 60);
  p.description = j.str("description").substr(0, 240);
  p.version = j.str("version").substr(0, 20);
  const std::string thumb = j.str("thumbnail");
  if (!thumb.empty() && thumb.find("..") == std::string::npos && lower(thumb).ends_with(".png")) {
    p.thumb = (p.zip ? p.prefix : std::string()) + thumb;
  }
}

void walkFolder(const std::string& root, const std::string& sub, int depth, std::vector<std::pair<std::string, uint64_t>>& out,
                bool topLevel) {
  std::vector<std::string> names;
  const std::string dir = sub.empty() ? root : root + "/" + sub;
  SDL_EnumerateDirectory(
      dir.c_str(),
      [](void* user, const char*, const char* name) {
        static_cast<std::vector<std::string>*>(user)->push_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  for (const std::string& name : names) {
    const std::string rel = sub.empty() ? name : sub + "/" + name;
    SDL_PathInfo info;
    if (!SDL_GetPathInfo((root + "/" + rel).c_str(), &info)) {
      continue;
    }
    if (info.type == SDL_PATHTYPE_DIRECTORY) {
      if (depth < 12 && !(topLevel && reserved(name))) {
        walkFolder(root, rel, depth + 1, out, false);
      }
    } else if (info.type == SDL_PATHTYPE_FILE && isTexture(rel)) {
      out.emplace_back(rel, stampOf(info.size, info.modify_time));
    }
  }
}

// the textures folder's packs, by name; the loose files last (their own pack)
std::vector<std::shared_ptr<Pack>> scan(const std::string& root) {
  std::vector<std::shared_ptr<Pack>> packs;
  std::vector<std::string> names;
  SDL_EnumerateDirectory(
      root.c_str(),
      [](void* user, const char*, const char* name) {
        static_cast<std::vector<std::string>*>(user)->push_back(name);
        return SDL_ENUM_CONTINUE;
      },
      &names);
  std::sort(names.begin(), names.end());
  auto loose = std::make_shared<Pack>();
  loose->path = root;
  loose->name = "Loose textures";
  for (const std::string& name : names) {
    if (reserved(name)) {
      continue;
    }
    SDL_PathInfo info;
    const std::string path = root + "/" + name;
    if (!SDL_GetPathInfo(path.c_str(), &info)) {
      continue;
    }
    if (info.type == SDL_PATHTYPE_DIRECTORY) {
      auto p = std::make_shared<Pack>();
      p->id = name;
      p->path = path;
      walkFolder(path, "", 0, p->files, false);
      readManifest(*p, "pack.json");
      packs.push_back(p);
    } else if (info.type == SDL_PATHTYPE_FILE && endsWith(lower(name), ".zip")) {
      auto p = std::make_shared<Pack>();
      p->id = name;
      p->path = path;
      p->zip = true;
      p->zipStamp = stampOf(info.size, info.modify_time);
      std::vector<std::pair<std::string, uint32_t>> list;
      std::string why;
      p->zipHandle = portModsZipOpen(path, list, why);
      if (p->zipHandle == nullptr) {
        p->errorFormat = "The zip can't be read: %s";
        p->errorDetail = why;
        p->error = "The zip can't be read: " + why;
      }
      // one top folder holding everything: the pack is in it
      std::string top;
      bool single = !list.empty();
      for (const auto& [rel, size] : list) {
        const size_t slash = rel.find('/');
        const std::string first = slash == std::string::npos ? std::string() : rel.substr(0, slash + 1);
        if (first.empty() || (!top.empty() && first != top)) {
          single = false;
          break;
        }
        top = first;
      }
      p->prefix = single ? top : std::string();
      for (const auto& [rel, size] : list) {
        if (isTexture(rel)) {
          p->files.emplace_back(rel, stampOf(size, int64_t(p->zipStamp)));
        }
      }
      readManifest(*p, p->prefix + "pack.json");
      packs.push_back(p);
    } else if (info.type == SDL_PATHTYPE_FILE && isTexture(name)) {
      loose->files.emplace_back(name, stampOf(info.size, info.modify_time));
    }
  }
  if (!loose->files.empty()) {
    packs.push_back(loose);
  }
  for (size_t i = 0; i < packs.size(); i++) {
    Pack& p = *packs[i];
    if (p.name.empty()) {
      p.name = p.zip && endsWith(lower(p.id), ".zip") ? p.id.substr(0, p.id.size() - 4) : p.id;
    }
    p.on = packOn(p.id);
    p.vroot = "p" + std::to_string(i) + "/";
  }
  return packs;
}

// ---------------------------------------------------------------- registration and the GPU's compression

enum Mode { kAsIs = 0, kBc7 = 1, kAstc = 2 };
std::atomic<int> sMode{kAsIs};

struct FileRef {
  std::shared_ptr<Pack> pack;
  std::string rel;   // in the pack
  std::string vpath; // as registered
  uint64_t stamp = 0;
  bool transcode = false;
};
std::deque<FileRef> sRefs;                 // the registered files (stable addresses: Aurora's user data)
std::vector<std::shared_ptr<Pack>> sPacks; // the list as registered (and shown)
std::mutex sPacksLock;
std::atomic<uint64_t> sAppliedSig{0};

bool decodePng(const std::vector<uint8_t>& bytes, hd::Image& img) {
  SDL_Surface* s = SDL_LoadPNG_IO(SDL_IOFromConstMem(bytes.data(), bytes.size()), true);
  if (s == nullptr) {
    return false;
  }
  SDL_Surface* rgba = SDL_ConvertSurface(s, SDL_PIXELFORMAT_RGBA32);
  SDL_DestroySurface(s);
  if (rgba == nullptr) {
    return false;
  }
  img.resize(rgba->w, rgba->h);
  for (int y = 0; y < rgba->h; y++) {
    std::memcpy(img.at(0, y), static_cast<const uint8_t*>(rgba->pixels) + size_t(y) * size_t(rgba->pitch),
                size_t(rgba->w) * 4);
  }
  SDL_DestroySurface(rgba);
  return true;
}

// a pack's PNG as a DDS the GPU samples as it is (BC7 or ASTC 4x4; RGBA8 for a size that isn't in 4x4 blocks),
// from the cache when it was made before
bool transcoded(const FileRef& f, std::vector<uint8_t>& out) {
  const int mode = sMode.load();
  const std::string key = f.pack->path + "|" + f.rel;
  char name[64];
  std::snprintf(name, sizeof(name), "%016llx%s",
                static_cast<unsigned long long>(hd::hashTexels(reinterpret_cast<const uint8_t*>(key.data()),
                                                               key.size()) ^ f.stamp),
                mode == kBc7 ? ".bc7.dds" : ".astc.dds");
  const std::string cached = cacheDir() + "/" + name;
  out = portfile::readAll(cached);
  if (out.size() > 148) {
    return true;
  }
  std::vector<uint8_t> png;
  hd::Image img;
  if (!readPackFile(*f.pack, f.rel, png) || !decodePng(png, img)) {
    out.clear();
    return false;
  }
  out = mode == kBc7 ? hd::encodeDdsBc7(img) : hd::encodeDdsAstc(img);
  if (out.empty()) {
    out = hd::encodeDdsRgba(img); // (a side not a multiple of 4: no blocks; uncompressed, as the PNG was)
  }
  SDL_CreateDirectory(cacheDir().c_str());
  portfile::writeAll(cached, out.data(), out.size(), portfile::kNoSync);
  return !out.empty();
}

bool readRef(void* user, const char* path, std::vector<uint8_t>& out) {
  const auto* f = static_cast<const FileRef*>(user);
  if (path != nullptr && f->vpath != path) {
    // a sidecar mip (<name>_mip1.dds): the pack's own file of that name; a compressed one carries its mips
    const std::string p = path;
    if (f->transcode || p.compare(0, f->pack->vroot.size(), f->pack->vroot) != 0) {
      return false;
    }
    return readPackFile(*f->pack, p.substr(f->pack->vroot.size()), out);
  }
  return f->transcode ? transcoded(*f, out) : readPackFile(*f->pack, f->rel, out);
}

uint64_t signature(const std::string& root);

// ---------------------------------------------------------------- the folder watched

std::mutex sWatchLock;
std::condition_variable sWatchWake;
std::atomic<bool> sWatchStop{false};
std::atomic<bool> sWatchPoke{false}; // (tests: look again now, not in a second)
bool sTestEdited = false;
std::atomic<uint64_t> sSeenSig{0}, sSeenPrev{0};
std::thread sWatchThread;

uint64_t signature(const std::string& root) {
  uint64_t h = 0xCBF29CE484222325ull;
  std::error_code ec;
  const fs::path base = u8path(root);
  for (fs::recursive_directory_iterator it(base, fs::directory_options::skip_permission_denied, ec), end;
       !ec && it != end; it.increment(ec)) {
    const fs::path rel = it->path().lexically_relative(base);
    const std::string relS = fromPath(rel);
    if (it.depth() == 0 && reserved(relS)) {
      if (it->is_directory(ec)) {
        it.disable_recursion_pending();
      }
      continue;
    }
    if (!it->is_regular_file(ec)) {
      continue;
    }
    const uint64_t size = it->file_size(ec);
    const auto time = it->last_write_time(ec).time_since_epoch().count();
    for (char c : relS) {
      h = (h ^ uint8_t(c)) * 0x100000001B3ull;
    }
    h = (h ^ stampOf(size, int64_t(time))) * 0x100000001B3ull;
  }
  return h;
}

void watchLoop(std::string root) {
  std::unique_lock lk(sWatchLock);
  while (!sWatchStop.load()) {
    lk.unlock();
    const auto t0 = std::chrono::steady_clock::now();
    const uint64_t sig = signature(root);
    const auto took = std::chrono::steady_clock::now() - t0;
    sSeenPrev.store(sSeenSig.load());
    sSeenSig.store(sig);
    lk.lock();
    // once a second, or less often when a big folder takes long to look over (a twentieth of the time at most)
    const auto wait = std::max<std::chrono::steady_clock::duration>(std::chrono::seconds(1), took * 20);
    sWatchWake.wait_for(lk, wait, [] { return sWatchStop.load() || sWatchPoke.exchange(false); });
  }
}

struct WatchJoin {
  ~WatchJoin() {
    sWatchStop.store(true);
    sWatchWake.notify_all();
    if (sWatchThread.joinable()) {
      sWatchThread.join();
    }
  }
} sWatchJoin;

// ---------------------------------------------------------------- the scene's dump

enum DumpPhase { kIdle, kCatching, kSaving, kSaid };
std::atomic<int> sDump{kIdle};
int sDumpFrames = 0;
bool sDumpTurnedOn = false;
fs::file_time_type sDumpFrom;
std::atomic<int> sDumpNew{0}, sDumpHad{0};
std::string sNotice;     // the notice shown (English format filled), and for how long
uint64_t sNoticeUntil = 0;
uint64_t sLastGameFrame = 0; // the poster's last run: a game is running

// the remake's look shows now: packs are the GameCube look's (the remake's textures are all or nothing), so none is
// registered meanwhile; the poster registers them again as the look flips
bool remakeShown() { return portRemakeLookAvailable() != 0 && portRemakeLookHeld() == 0; }
int sRemakeWas = -1;

bool gameRunning() { return sLastGameFrame != 0 && SDL_GetTicks() - sLastGameFrame < 1500; }

void say(const std::string& text, uint64_t ms = 3500) {
  sNotice = text;
  sNoticeUntil = SDL_GetTicks() + ms;
}

// Aurora's texture cache emptied: every texture in use is looked up again (and dumped, while dumps are on)
void lookUpAgain() {
  static const uint8_t kPixel[4] = {};
  const auto reg = aurora::texture::register_replacement(aurora::texture::TexturePointerKey{kPixel},
                                                         {.bytes = kPixel, .width = 1, .height = 1, .gxFormat = 6});
  aurora::texture::unregister_replacement(reg);
}

// an RGBA8 DDS Aurora dumped (its legacy 32-bit header) to an image
bool readDumpDds(const std::vector<uint8_t>& f, hd::Image& img) {
  if (f.size() < 128 || std::memcmp(f.data(), "DDS ", 4) != 0) {
    return false;
  }
  auto u32 = [&](size_t at) { return uint32_t(f[at]) | uint32_t(f[at + 1]) << 8 | uint32_t(f[at + 2]) << 16 |
                                     uint32_t(f[at + 3]) << 24; };
  const uint32_t h = u32(12), w = u32(16), bits = u32(88), rmask = u32(92);
  if (bits != 32 || rmask != 0xFF || w == 0 || h == 0 || w > 8192 || h > 8192 ||
      f.size() < 128 + size_t(w) * h * 4) {
    return false;
  }
  img.resize(int(w), int(h));
  std::memcpy(img.px.data(), f.data() + 128, size_t(w) * h * 4);
  return true;
}

// the DDS files dumped since the dump began, as PNGs in texture_dumps (one already there skipped)
void saveDumps(std::string from, std::string to, fs::file_time_type since) {
  int made = 0, had = 0;
  std::error_code ec;
  fs::create_directories(u8path(to), ec);
  for (fs::directory_iterator it(u8path(from), ec), end; !ec && it != end; it.increment(ec)) {
    const std::string name = fromPath(it->path().filename());
    if (!endsWith(lower(name), ".dds") || it->last_write_time(ec) < since) {
      continue;
    }
    const std::string png = to + "/" + name.substr(0, name.size() - 4) + ".png";
    SDL_PathInfo info;
    if (SDL_GetPathInfo(png.c_str(), &info)) {
      had++;
      continue;
    }
    hd::Image img;
    if (!readDumpDds(portfile::readAll(fromPath(it->path())), img)) {
      continue;
    }
    const std::vector<uint8_t> bytes = hd::encodePng(img);
    if (portfile::writeAll(png, bytes.data(), bytes.size(), portfile::kNoSync)) {
      made++;
    }
  }
  std::printf("[texpacks] dump: %d new PNGs in %s, %d already there\n", made, to.c_str(), had);
  std::fflush(stdout);
  sDumpNew.store(made);
  sDumpHad.store(had);
  sDump.store(kSaid);
}

void dumpFrame() {
  const int phase = sDump.load();
  if (phase == kCatching) {
    // two seconds of the scene (a menu closed in that time shows what is under it)
    if (++sDumpFrames >= 120) {
      if (sDumpTurnedOn) {
        aurora::g_config.allowTextureDumps = false;
      }
      sDump.store(kSaving);
      std::thread(saveDumps, std::string(portModsDumpDir()), dumpsDir(), sDumpFrom).detach();
    }
    say(portTr("Saving the scene's textures..."), 600);
  } else if (phase == kSaid) {
    sDump.store(kIdle);
    char text[200];
    std::snprintf(text, sizeof(text), portTr("%d new textures saved in texture_dumps (%d were there already)."),
                  sDumpNew.load(), sDumpHad.load());
    say(text, 5000);
  }
}

// ---------------------------------------------------------------- the game's frame

void testHooks(int frame); // (below the Start menu's form)

void poster() {
  sLastGameFrame = SDL_GetTicks();
  if (!portLabOn(kLab)) {
    return;
  }
  // $TTYD_TEXPACKS_DUMP_AT=<frame> (tests): the scene's dump started at that game frame, as T would
  static const int dumpAt = [] {
    const char* e = SDL_getenv("TTYD_TEXPACKS_DUMP_AT");
    return e != nullptr ? std::atoi(e) : -1;
  }();
  static int frame = 0;
  if (++frame == dumpAt) {
    const char* why = portTexPacksDumpScene();
    std::printf("[texpacks] dump at frame %d: %s\n", frame, why != nullptr ? why : "started");
    std::fflush(stdout);
  }
  testHooks(frame);
  dumpFrame();
  if (const int now = remakeShown() ? 1 : 0; now != sRemakeWas) {
    if (sRemakeWas != -1) {
      portModsReloadTextures(); // (the packs off under the remake's look, on again with the GameCube's)
    }
    sRemakeWas = now;
  }
  // the folder watched: a change seen twice in a row (a copy finished) reloads the packs
  if (sWatch != nullptr && *sWatch != 0) {
    if (!sWatchThread.joinable()) {
      sWatchStop.store(false);
      sWatchThread = std::thread(watchLoop, texturesDir());
    }
    const uint64_t seen = sSeenSig.load();
    if (sTestEdited && seen != sAppliedSig.load()) {
      sWatchPoke.store(true); // (a test's edit: the watcher looks every frame until it reloads)
      sWatchWake.notify_all();
    }
    if (seen != 0 && seen == sSeenPrev.load() && seen != sAppliedSig.load()) {
      sAppliedSig.store(seen);
      std::printf("[texpacks] the textures folder changed: packs reloaded\n");
      std::fflush(stdout);
      portModsReloadTextures();
      say(portTr("Texture packs reloaded."), 2500);
    }
  }
  if (!sNotice.empty() && SDL_GetTicks() < sNoticeUntil) {
    portUiPostNotice("texpacks", PORT_UI_AT_TOP, 0, portUiGameTextMade(sNotice.c_str()) /* (said in the menu language) */);
  }
}

int dumpKey(int down, int repeat) {
  if (!down || repeat || !portLabOn(kLab) || !gameRunning()) {
    return 0;
  }
  if (const char* why = portTexPacksDumpScene(); why != nullptr) {
    say(portTr(why));
  }
  return 1;
}

// ---------------------------------------------------------------- the Start menu's form

enum { kRowDump = 1000, kRowReload, kRowWatch, kRowCompress, kRowPage, kRowOpen, kRowOpenDumps, kRowNone };

std::vector<std::shared_ptr<Pack>> sShown; // the list the form and page show (scanned on demand)
uint64_t sShownAt = 0;
std::string sNotes[48];

// a pack's error in the menu language (UTF-8)
std::string errorText(const Pack& p) {
  return p.errorFormat != nullptr ? std::string(portTrf(p.errorFormat, p.errorDetail.c_str())) : p.error;
}

// a pack's row note in the menu language (UTF-8): its count, author and description, or its error (each format
// translated, then filled: the author's and description's own words as the pack has them)
std::string packNote(const Pack& p) {
  if (!p.error.empty()) {
    return errorText(p);
  }
  const int n = int(p.files.size());
  if (p.author.empty()) {
    return p.description.empty() ? portTrf("%d textures.", n) : portTrf("%d textures. %s", n, p.description.c_str());
  }
  return p.description.empty() ? portTrf("%d textures, by %s.", n, p.author.c_str())
                                : portTrf("%d textures, by %s. %s", n, p.author.c_str(), p.description.c_str());
}

bool sRegistered = false; // the game registered the list: shown from it (no walk of the folder on the menu's frame)

const std::vector<std::shared_ptr<Pack>>& shown(bool again = false) {
  if (!again && sRegistered) {
    std::lock_guard lk(sPacksLock);
    sShown = sPacks;
    return sShown;
  }
  if (again || sShownAt == 0 || SDL_GetTicks() - sShownAt > 3000) {
    sShown = scan(texturesDir());
    sShownAt = SDL_GetTicks();
  }
  return sShown;
}

// the name for the game's font: ASCII as it is, else '?'
void asciiName(const std::string& utf8, char* out, size_t size) {
  size_t n = 0;
  for (size_t i = 0; i < utf8.size() && n + 1 < size; i++) {
    const unsigned char c = static_cast<unsigned char>(utf8[i]);
    if (c < 0x80) {
      out[n++] = (c == '<' || c == '>' || c == '\\' || c == '`') ? '?' : char(c);
    } else if ((c & 0xC0) != 0x80) {
      out[n++] = '?';
    }
  }
  out[n] = '\0';
}

void setPackOn(const std::string& id, bool on) {
  readState();
  {
    std::lock_guard lk(sStateLock);
    if (on) {
      sOff.erase(id);
    } else {
      sOff.insert(id);
    }
  }
  writeState();
  portModsReloadTextures(); // (in the launcher: nothing until the game starts)
  sShownAt = 0;
}

int envFrame(const char* name) {
  const char* e = SDL_getenv(name);
  return e != nullptr ? std::atoi(e) : -1;
}

// Tests ($TTYD_TEXPACKS_*_AT=<game frame>): EDIT_AT overwrites the first registered folder texture with a made-up
// picture (twice its size, magenta and white checks: no game pixels), as a player saving an edit would, for the
// watcher to see; TOGGLE_AT turns the first pack off there and on again 150 frames later.
void testHooks(int frame) {
  static const int editAt = envFrame("TTYD_TEXPACKS_EDIT_AT"), toggleAt = envFrame("TTYD_TEXPACKS_TOGGLE_AT");
  if (frame == editAt) {
    for (const FileRef& f : sRefs) {
      if (f.pack->zip || !endsWith(lower(f.rel), ".png")) {
        continue;
      }
      const std::string path = f.pack->path + "/" + f.rel;
      hd::Image img;
      const auto key = aurora::texture::parse_replacement_filename(f.rel.substr(f.rel.rfind('/') + 1));
      const int w = key ? int(key->width) * 2 : 64, h = key ? int(key->height) * 2 : 64;
      img.resize(w, h);
      for (int y = 0; y < h; y++) {
        for (int x = 0; x < w; x++) {
          const bool m = ((x / 4) + (y / 4)) % 2 == 0;
          uint8_t* p = img.at(x, y);
          p[0] = 255;
          p[1] = m ? 0 : 255;
          p[2] = 255;
          p[3] = 255;
        }
      }
      const std::vector<uint8_t> png = hd::encodePng(img);
      const bool ok = portfile::writeAll(path, png.data(), png.size(), portfile::kNoSync);
      sTestEdited = ok;
      std::printf("[texpacks] test edit at frame %d: %s %s (%dx%d)\n", frame, ok ? "wrote" : "couldn't write",
                  f.rel.c_str(), w, h);
      std::fflush(stdout);
      break;
    }
  }
  if ((frame == toggleAt || frame == toggleAt + 150) && toggleAt > 0) {
    std::vector<std::shared_ptr<Pack>> packs;
    {
      std::lock_guard lk(sPacksLock);
      packs = sPacks;
    }
    if (!packs.empty()) {
      const bool on = frame != toggleAt;
      std::printf("[texpacks] test toggle at frame %d: %s %s\n", frame, packs[0]->name.c_str(), on ? "on" : "off");
      std::fflush(stdout);
      setPackOn(packs[0]->id, on);
    }
  }
}

int formRows(PortPauseRow* out, int max) {
  int n = 0;
  const auto& packs = shown();
  if (packs.empty()) {
    out[n++] = portPauseRow("No texture packs yet.",
                            "A texture pack is a folder or a .zip in the textures folder, in the save folder; its "
                            "textures are PNGs named as Dolphin names them.",
                            nullptr, kRowNone, PORT_PAUSE_ROW_DIM);
  }
  for (size_t i = 0; i < packs.size() && n < max - 8 && i < 48; i++) {
    const Pack& p = *packs[i];
    sNotes[i] = packNote(p); // (made in the menu language: shown as it is, PORT_PAUSE_ROW_NOTE_MADE)
    PortPauseRow r = portPauseRow(nullptr, sNotes[i].c_str(), p.on ? "On" : "Off", int(i),
                                  PORT_PAUSE_ROW_NOTE_MADE | (p.error.empty() ? 0u : unsigned(PORT_PAUSE_ROW_DIM)));
    asciiName(p.name, r.text, sizeof(r.text));
    out[n++] = r;
  }
  if (remakeShown()) {
    out[n++] = portPauseRow("Packs wait for the GameCube look",
                            "Texture packs change the GameCube's textures: while the remake's look shows they are "
                            "off, and they come back with the GameCube look.",
                            nullptr, kRowNone, PORT_PAUSE_ROW_DIM);
  }
  out[n++] = portPauseRow("Dump this scene's textures",
                          "Saves every texture the scene draws that no pack replaces, as a PNG named as a pack names "
                          "it, in texture_dumps. Edit one, put it in the textures folder, and it shows. Keyboard: T.",
                          nullptr, kRowDump);
  out[n++] = portPauseRow("Reload the packs", "Reads the textures folder again now.", nullptr, kRowReload);
  out[n++] = portPauseRow("Watch the textures folder",
                          "A file added, changed or removed in the textures folder reloads the packs as you play.",
                          sWatch != nullptr && *sWatch ? "On" : "Off", kRowWatch);
  out[n++] = portPauseRow("Compress for the GPU",
                          "Auto: each pack picture is compressed as it loads (BC7 on computers, ASTC on phones) and "
                          "kept for the next time: less video memory. Off: as the files are.",
                          sCompress != nullptr && *sCompress ? "Auto" : "Off", kRowCompress);
#ifdef PACKS_OPEN_FOLDERS
  out[n++] = portPauseRow("Open the textures folder", "Shows the textures folder, in the save folder.", nullptr, kRowOpen);
  out[n++] = portPauseRow("Open the dumps folder", "Shows texture_dumps, in the save folder.", nullptr, kRowOpenDumps);
#endif
  out[n++] = portPauseRow("Texture pack list...", "Paper Cut's full settings page on Mods: the packs with their "
                          "pictures.", nullptr, kRowPage);
  return n;
}

const char* formAct(int id, int dir) {
  const auto& packs = shown();
  if (id >= 0 && id < int(packs.size())) {
    const Pack& p = *packs[size_t(id)];
    if (!p.error.empty()) {
      return dir == 0 ? "This pack can't be used: the full page says why." : nullptr;
    }
    const bool on = dir == 0 ? !p.on : dir > 0;
    if (on != p.on) {
      setPackOn(p.id, on);
    }
    return nullptr;
  }
  if (id == kRowWatch && sWatch != nullptr) {
    *sWatch = dir == 0 ? !*sWatch : dir > 0;
    return nullptr;
  }
  if (id == kRowCompress && sCompress != nullptr) {
    *sCompress = dir == 0 ? !*sCompress : dir > 0;
    portModsReloadTextures();
    return nullptr;
  }
  if (dir != 0) {
    return nullptr;
  }
  switch (id) {
  case kRowDump: return portTexPacksDumpScene();
  case kRowReload:
    portModsReloadTextures();
    sShownAt = 0;
    return "The textures folder read again.";
#ifdef PACKS_OPEN_FOLDERS
  case kRowOpen:
    SDL_CreateDirectory(texturesDir().c_str());
    return portOpenFolder(texturesDir().c_str()) ? nullptr : "The folder didn't open: it is textures, in the save folder.";
  case kRowOpenDumps:
    SDL_CreateDirectory(dumpsDir().c_str());
    return portOpenFolder(dumpsDir().c_str()) ? nullptr
                                              : "The folder didn't open: it is texture_dumps, in the save folder.";
#endif
  case kRowPage: portSettingsOpenAt(kTab); return nullptr;
  default: return nullptr;
  }
}

const PortPauseForm kForm = {kTab, kSection, formRows, formAct, PORT_PAUSE_FORM_OWN};

// ---------------------------------------------------------------- the full page's section

std::map<std::string, ImTextureID> sThumbs; // by pack path + thumb (made once)

ImTextureID thumbOf(const Pack& p) {
  if (p.thumb.empty()) {
    return ImTextureID{};
  }
  const std::string key = p.path + "|" + p.thumb;
  if (auto it = sThumbs.find(key); it != sThumbs.end()) {
    return it->second;
  }
  ImTextureID tex{};
  std::vector<uint8_t> bytes;
  hd::Image img;
  if (readPackFile(p, p.thumb, bytes) && bytes.size() < (8u << 20) && decodePng(bytes, img) && img.w <= 1024 &&
      img.h <= 1024) {
    tex = aurora_imgui_add_texture(uint32_t(img.w), uint32_t(img.h), img.px.data());
    launcherShotTexture(tex, img.w, img.h, img.px.data()); // (so the UI captures draw it too)
  }
  sThumbs[key] = tex;
  return tex;
}

void section(int inGame) {
  const float row = ImGui::GetFontSize() * 3.2f;
  const auto& packs = shown();
  if (packs.empty()) {
    ImGui::TextWrapped("%s", portTr("No texture packs yet. A pack is a folder or a .zip in the textures folder; a "
                                    "pack.json in it may give its name, author, description and a thumbnail."));
  }
  for (size_t i = 0; i < packs.size(); i++) {
    const Pack& p = *packs[i];
    ImGui::PushID(int(i));
    const ImTextureID tex = thumbOf(p);
    if (tex != ImTextureID{}) {
      ImGui::Image(tex, ImVec2(row, row));
    } else {
      ImGui::Dummy(ImVec2(row, row));
    }
    ImGui::SameLine();
    ImGui::BeginGroup();
    bool on = p.on;
    if (!p.error.empty()) {
      ImGui::BeginDisabled();
    }
    if (ImGui::Checkbox(p.name.c_str(), &on)) {
      setPackOn(p.id, on);
    }
    if (!p.error.empty()) {
      ImGui::EndDisabled();
    }
    std::string line = std::string(portTrf("%d textures", int(p.files.size()))) + (p.zip ? " (zip)" : "");
    if (!p.author.empty()) {
      line += std::string(" · ") + portTrf("by %s", p.author.c_str());
    }
    if (!p.version.empty()) {
      line += " · " + p.version;
    }
    ImGui::TextDisabled("%s", line.c_str());
    if (!p.description.empty()) {
      ImGui::TextWrapped("%s", p.description.c_str());
    }
    if (!p.error.empty()) {
      ImGui::TextColored(ImVec4(0.7f, 0.1f, 0.1f, 1.f), "%s", errorText(p).c_str());
    }
    ImGui::EndGroup();
    ImGui::PopID();
  }
  if (inGame && remakeShown()) {
    ImGui::TextWrapped("%s", portTr("Texture packs change the GameCube's textures: while the remake's look shows "
                                    "they are off, and they come back with the GameCube look."));
  }
  if (ImGui::Button(portTr("Look again"))) {
    if (inGame) {
      portModsReloadTextures(); // (the list registered again from the folder)
    } else {
      shown(true);
    }
  }
  if (inGame) {
    ImGui::SameLine();
    if (ImGui::Button(portTr("Dump this scene's textures"))) {
      if (const char* why = portTexPacksDumpScene(); why != nullptr) {
        say(portTr(why));
      }
    }
  }
#ifdef PACKS_OPEN_FOLDERS
  ImGui::SameLine();
  if (ImGui::Button(portTr("Open the dumps folder"))) {
    SDL_CreateDirectory(dumpsDir().c_str());
    portOpenFolder(dumpsDir().c_str());
  }
#endif
  ImGui::TextWrapped("%s", portTr("Dumps (T while playing) are PNGs of the scene's textures that no pack replaces "
                                  "yet, from your own disc, in texture_dumps. Edit one, put it in a pack in the "
                                  "textures folder, and it shows at once. tools/port/tex_atlas.py stitches pieces "
                                  "into one picture to paint and splits it back."));
}

const bool sAdded = [] {
  sWatch = portSettingsDeclare("texture_packs_watch", 1, 0, 1);
  sCompress = portSettingsDeclare("texture_packs_compress", 1, 0, 1);
  portSettingsAddSection(kTab, kSection,
                         "Each pack of the textures folder on or off, with its name, author and picture; dump the "
                         "scene's textures to make one.",
                         0, section, "texture packs list hd dump png zip pack.json thumbnail reload recut");
  portSettingsAddToggle(kTab, "Watch the textures folder",
                        "A file added, changed or removed in the textures folder reloads the packs as you play.", 0,
                        "texture_packs_watch", "texture packs watch live reload folder");
  portPauseAddForm(&kForm);
  portUiAddPoster(poster);
  portBindingsSetHandler(PORT_BIND_TEX_DUMP, dumpKey);
  return true;
}();

} // namespace

extern "C" int portTexPacksActive(void) { return portLabOn(kLab); }

extern "C" const char* portTexPacksDumpScene(void) {
  if (!portLabOn(kLab)) {
    return "The texture pack list is off (Settings, Games and mods, Mods).";
  }
  if (!gameRunning() || portModsDumpDir()[0] == '\0') {
    return "Textures are dumped while the game runs.";
  }
  if (sDump.load() != kIdle) {
    return "The scene's textures are being saved.";
  }
  SDL_CreateDirectory(portModsDumpDir());
  sDumpTurnedOn = !aurora::g_config.allowTextureDumps;
  aurora::g_config.allowTextureDumps = true;
  // (from a second ago: a file system's coarse times)
  sDumpFrom = fs::file_time_type::clock::now() - std::chrono::seconds(2);
  sDumpFrames = 0;
  sDump.store(kCatching);
  lookUpAgain();
  return nullptr;
}

aurora::texture::ReplacementGroup portTexPacksGroup(const std::string& root) {
  aurora::texture::ReplacementGroup group;
  // (the last group is unregistered: no read of the old files is in flight)
  sRefs.clear();
  int mode = kAsIs;
  if (sCompress != nullptr && *sCompress != 0) {
    mode = AuroraTextureFormatSupported(GX_TF_BC7_PC)       ? kBc7
           : AuroraTextureFormatSupported(GX_TF_ASTC4x4_PC) ? kAstc
                                                            : kAsIs;
  }
  // $TTYD_TEXPACKS_COMPRESS=bc7|astc|none (tests): that mode whatever the GPU says (a format it can't sample draws grey)
  if (const char* e = SDL_getenv("TTYD_TEXPACKS_COMPRESS"); e != nullptr) {
    mode = std::strcmp(e, "bc7") == 0 ? kBc7 : std::strcmp(e, "astc") == 0 ? kAstc : kAsIs;
  }
  sMode.store(mode);
  static bool sSaidWhere = false;
  if (!sSaidWhere) {
    sSaidWhere = true;
    std::printf("[texpacks] packs in %s, compressed copies in %s, dumps to %s\n", root.c_str(), cacheDir().c_str(),
                dumpsDir().c_str());
  }
  // $TTYD_TEXPACKS_PREVIEW=0 (tests): no previews read ahead (a .dds's small levels, drawn until the picture is in)
  const char* previewEnv = SDL_getenv("TTYD_TEXPACKS_PREVIEW");
  const bool preview = previewEnv == nullptr || std::strcmp(previewEnv, "0") != 0;
  auto packs = scan(root);
  int files = 0, on = 0;
  const bool remake = remakeShown();
  sRemakeWas = remake ? 1 : 0;
  for (const auto& p : packs) {
    if (!p->on || !p->error.empty() || remake) {
      continue;
    }
    on++;
    for (const auto& [rel, stamp] : p->files) {
      FileRef f;
      f.pack = p;
      f.rel = rel;
      f.stamp = stamp ^ (p->zip ? p->zipStamp : 0);
      f.transcode = mode != kAsIs && endsWith(lower(rel), ".png");
      f.vpath = p->vroot + (f.transcode ? rel.substr(0, rel.size() - 4) + ".dds" : rel);
      sRefs.push_back(std::move(f));
      // (a compressed copy's mips are made here from its top level: drawn down to the game texture's size even where
      // the game doesn't mipmap it; a pack's own DDS levels and _mipN files only where it does, as in Dolphin, #109)
      const auto reg = aurora::texture::register_virtual_replacement(
          sRefs.back().vpath, {readRef, &sRefs.back()},
          {.priority = 0, .preview = preview, .mipsFromBase = sRefs.back().transcode});
      if (reg.id != 0) {
        group.registrations.push_back(reg);
        files++;
      }
    }
  }
  {
    std::lock_guard lk(sPacksLock);
    sPacks = packs;
    sRegistered = true;
  }
  sAppliedSig.store(signature(root));
  sShownAt = 0;
  std::printf("[texpacks] %d packs on of %d, %d textures registered (%s)%s\n", on, int(packs.size()), files,
              mode == kBc7 ? "BC7" : mode == kAstc ? "ASTC 4x4" : "as they are",
              remake ? ": none while the remake's look shows" : "");
  std::fflush(stdout);
  return group;
}
