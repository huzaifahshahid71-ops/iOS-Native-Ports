// HD textures (Labs "hd_textures", port/include/port/hd_textures.h, docs/HD_TEXTURES.md): the game's textures made
// sharper once, on the player's own device, from the player's own disc, and loaded as a texture pack.
//
// Setting texture_hd: Off, Smooth 2x/4x (the classic scalers: MMPX for pixel art, the edge-following filter for
// painted art) or HD 2x/4x (realesr-animevideov3, the network in WGSL on Aurora's WebGPU device: hd/hd_gpu.cpp).
// texture_hd_pm64: a linked Paper Mario 64's sprites by the classic pixel-art scaler (the default) or
// the network.
//
// Preparing runs in the launcher, or in the game (Prepare pressed while playing: the game's own open disc read a
// little between its frames, the network on a smaller share of the GPU, each texture registered as it is made, the
// area being played first). Turning the set on or off, a new set or scale, or Delete apply at once in the game
// (gameFrame). The disc's TPL images are read (a little each frame),
// keyed exactly as Aurora names texture packs (XXH64 of the base level, size, format), sorted into kinds (fonts,
// text, effects, masks, ramps and tiny textures left alone), bled, padded by their wrap mode, upscaled (the
// network's tiles on the main thread, about half the GPU's time; the rest on worker threads), their alpha scaled on
// its own path and thresholded for cut-outs, checked against their source (the classic scaler where a check
// fails), and written as BC7 DDS with mips (PNG on phones and where the GPU has no BC). Each set has a manifest:
// a stopped or cancelled run goes on where it stopped. The folder is the player's: no export, no upload.
#include "../hd/hd_core.h"
#include "../settings_ui.h"
#include "../hd/hd_gpu.h"
#include "../hd/pack_compress.h"
#include "../file_util.h"

#include <dolphin/dvd.h>
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/aurora.h> // aurora_set_device_lost_handler (port/patches/aurora/0095)
#include <aurora/dvd.h>
#include <aurora/gfx.hpp>
#include <aurora/texture.hpp>

#include "port/display.h"
#include "port/hd_textures.h"
#include "port/labs.h"
#include "port/mod_host.h"
#include "port/pm64.h"
#include "port/quit.h"
#include "port/restart.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_click.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <chrono>
#include <cmath>
#include <condition_variable>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <fstream>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
#include <vector>

extern "C" const unsigned char portHdWeights[];   // port/assets/hd/realesr-animevideov3.pcsr (CMakeLists.txt)
extern "C" const unsigned int portHdWeights_size;

namespace {

namespace fs = std::filesystem;

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
constexpr bool kPhone = true;
#else
constexpr bool kPhone = false;
#endif

constexpr const char* kLab = "hd_textures";
// The network's share of the GPU: a tile goes in batches of a few layers (hd_gpu.h), each waited for before the
// next, so no one submission holds the GPU long (playtest 0.6.0: an AMD driver removed the device with a whole tile
// in one command list); each frame waits for them at most this long. In the launcher about half a frame; between
// the game's frames a little, one layer at a time.
constexpr double kBudgetMs = kPhone ? 4.0 : 10.0;
constexpr double kGameBudgetMs = kPhone ? 1.0 : 2.0;
constexpr int kLayersPerBatch = 4; // (about 10 ms on a 3090 for a desktop's 256 tile; a phone's is a quarter of it)
constexpr int kGameLayersPerBatch = kPhone ? 2 : 1;
constexpr int kMaxPendingItems = 48; // textures waiting for the GPU before the workers wait

int* sChoice;
int* sPm64;
int* sLostCount; // hd_lost: runs in a row that ended with the graphics device lost (0 after one that ends Done)
int* sLostAsk;   // hd_lost_ask: the question after one waits for the next start

uint64_t nowMs() {
  return uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::steady_clock::now().time_since_epoch())
                      .count());
}

fs::path u8path(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

std::string userPath() {
  const char* p = portSettingsUserPath();
  std::string s = p != nullptr ? p : ".";
  while (!s.empty() && (s.back() == '/' || s.back() == '\\')) {
    s.pop_back();
  }
  return s;
}

int scaleOf(int choice) { return choice == 1 || choice == 3 ? 2 : 4; }
bool neuralOf(int choice) { return choice >= 3; }

std::string hdRoot() { return userPath() + "/textures/" PORT_HD_FOLDER; }
// the set's folder: its scaler, scale and rules, so a change starts a new set (the old stays until deleted)
std::string setDir(int choice) {
  return hdRoot() + "/" + (neuralOf(choice) ? "animevideov3" : "classic") + "-" + std::to_string(scaleOf(choice)) +
         "x-r" + std::to_string(hd::kRulesVersion);
}
std::string pm64Dir(int choice, int method) {
  return hdRoot() + "/pm64-" + (method == 1 ? "animevideov3" : "mmpx") + "-" + std::to_string(scaleOf(choice)) +
         "x-r" + std::to_string(hd::kRulesVersion);
}

bool writeFileAtomic(const std::string& path, const std::vector<uint8_t>& bytes) {
  const std::string tmp = path + ".tmp";
  {
    std::ofstream f(u8path(tmp), std::ios::binary | std::ios::trunc);
    if (!f) {
      return false;
    }
    f.write(reinterpret_cast<const char*>(bytes.data()), std::streamsize(bytes.size()));
    f.close(); // (on a full disk only the close fails: never renamed over the good file then)
    if (!f) {
      std::error_code rm;
      fs::remove(u8path(tmp), rm);
      return false;
    }
  }
  std::error_code ec;
  fs::rename(u8path(tmp), u8path(path), ec);
  return !ec;
}

// ---------------------------------------------------------------- the job

struct Item {
  hd::Source src;
  std::string dir;  // the set's folder it goes to
  bool neural = false;
  int scale = 4;    // its own (a texture over 512 px gets 2x in a 4x set)
  hd::Image rgba;   // decoded
  hd::Image padded; // bled, its wrap's neighbours round it (the network's input)
  hd::Image out;    // the network's result, 4x the texture's size
  hd::Image alphaPadded, alphaOut; // its alpha as grey, the same way (a texture with transparency; else empty)
  int piecesLeft = 0;
  int rule = hd::kRuleAuto;
  int order = 3; // the order it is made in: 0 the save's area, 1 characters, 2 battles and menus, 3 the rest
  bool binary = true, pixelArt = false;
};

// a rectangle of an item's padded image placed in a tile: its core (hd::kPad in from each side) is the result
struct Piece {
  Item* item;
  int sx, sy, w, h; // in the padded image
  int cx, cy;       // its core's place in the texture (the padded image's minus kPad)
  bool alpha = false; // the alpha's image (alphaPadded -> alphaOut), else the colour's
  int ax = 0, ay = 0;
};

enum Phase { kIdle, kCollect, kRun, kDone, kCancelled, kFailed };

struct Job {
  Phase phase = kIdle;
  std::string note; // the last result or error (English, for portTr)
  std::string noteArg;
  bool paused = false;
  int choice = 0, pm64Method = 0;
  int format = 0; // kPng, kBc7 (desktops) or kAstc (phones): compressed as the GPU samples it, in a quarter the memory
  bool inGame = false; // the game started while it ran: it goes on between the game's frames, each texture
                       // registered as it is made
  bool gameDisc = false;    // reading the game's own open disc (Prepare pressed in the game): never closed here
  bool startInGame = false; // Prepare pressed in the game: once read, the run goes on as inGame
  std::string area;    // the save's area ("gor", "hei"): its maps' textures first
  std::string dir, pmDir;

  // reading the disc, a little each frame
  std::vector<std::string> dirs;
  bool discOpen = false;
  // the launcher's disc lent to another reader (portHdDiscYield: its pictures, the remake's icons and windows):
  // opened again on the next step, the walk going on where it was
  bool discLent = false;
  std::string discPath;
  int pm64Next = -1; // the next PM64 sprite (-1: the disc first)
  std::vector<std::unique_ptr<Item>> items;
  std::unordered_set<std::string> seen;
  std::unordered_set<std::string> finished; // from the manifest: done or left alone before
  std::unordered_set<std::string> made;     // from the manifest: done before (with its file there)

  // progress
  std::atomic<int> done{0}, skipped{0}, failed{0}, fellBack{0}, kept{0};
  int total = 0;
  uint64_t startMs = 0;
  double bytesNeeded = 0;

  // the workers
  std::vector<std::thread> threads;
  std::mutex mu;
  std::condition_variable cv;
  std::deque<Item*> todo, post;
  bool stop = false;
  int pendingNeural = 0; // items whose pieces wait for or are on the GPU (mu)
  std::mutex manifestMu;
  std::ofstream manifest;

  // the GPU (main thread only)
  hd::GpuNet net;
  std::atomic<bool> gpu{false};
  std::deque<Piece> pieces; // (mu)
  std::vector<Piece> inFlight;
  int tiles = 0;       // tiles back from the network this run
  bool gentle = false; // after a lost device: one layer a batch, half the wait
  hd::Weights weights;
  ~Job() {
    {
      std::lock_guard<std::mutex> lk(mu);
      stop = true;
    }
    cv.notify_all();
    for (auto& t : threads) {
      if (t.joinable()) {
        t.join();
      }
    }
  }
};
Job sJob;

// The graphics device lost while a run is under way (playtest 0.6.0: an AMD driver reset, DXGI_ERROR_DEVICE_REMOVED,
// while the launcher prepared HD textures; Aurora aborted). Aurora asks onDeviceLost first (its patch 0095) and,
// while a run is under way, it is taken: no abort. The next frame here (takeLost) ends the run as Cancel does
// (everything made is kept: each file whole, written then renamed, and in the manifest), notes it and starts the
// program again (nothing more can be drawn on a lost device): the launcher, or in the game where the player was.
// That start asks: Try again (it goes on where it stopped, in smaller batches; after a second loss in a row the rest
// by the classic scaler, which needs no graphics card) or Not now.
std::atomic<bool> sRunning{false}; // startJob to endJob
std::atomic<bool> sLost{false};
std::mutex sLostMu;
std::string sLostWhy;
constexpr const char* kLostNote = "The graphics card stopped while preparing: what is made is kept. Prepare again to "
                                  "go on.";

// Before the network touches the device (its buffers, a batch, a wait, the result): Aurora's render worker idle.
// It records and submits each frame on its own thread on the same device, and Dawn's device takes one thread at a
// time: the network's work sent from this thread while a frame was being submitted broke the device's pending
// command list (playtest 0.6.0 on AMD: DXGI_ERROR_DEVICE_REMOVED; on NVIDIA the same run crashes in the driver at
// Submit, or loses the device with "closing pending command list failed with E_FAIL"). The worker only takes what
// this thread hands it at the frame's end, so once it is drained nothing else uses the device until then.
void quietGpu() { aurora::gfx::synchronize(); }

bool onDeviceLost(const char* message) { // (any thread)
  if (!sRunning.load()) {
    return false; // (not while preparing: Aurora's abort and crash report, as before)
  }
  {
    std::lock_guard lock(sLostMu);
    sLostWhy = message != nullptr ? message : "";
  }
  sLost = true;
  return true;
}

void hdLog(const char* fmt, const std::string& a = {}) { std::printf("[hd] %s%s\n", fmt, a.c_str()); }

// a note (English, as the page shows it through portTr) with its argument in place of its %s, for the log
std::string noteText(const char* note, const std::string& arg) {
  if (std::strstr(note, "%s") == nullptr) {
    return arg.empty() ? std::string(note) : std::string(note) + " " + arg;
  }
  char text[1024];
  std::snprintf(text, sizeof(text), note, arg.c_str());
  return text;
}

void manifestLine(const std::string& line) {
  std::lock_guard lock(sJob.manifestMu);
  if (sJob.manifest) {
    sJob.manifest << line << '\n';
    sJob.manifest.flush();
  }
}

// a set's manifest read back: what is done (with its file there) or was left alone; made: the done ones only
void readManifest(const std::string& dir, std::unordered_set<std::string>& finished,
                  std::unordered_set<std::string>* made = nullptr) {
  std::ifstream f(u8path(dir + "/manifest.txt"));
  std::string line;
  while (std::getline(f, line)) {
    const size_t sp = line.find(' ');
    if (sp == std::string::npos) {
      continue;
    }
    const std::string name = line.substr(0, sp), what = line.substr(sp + 1, 4);
    std::error_code ec;
    if (what == "done" && (fs::exists(u8path(dir + "/" + name + ".dds"), ec) || fs::exists(u8path(dir + "/" + name + ".png"), ec))) {
      finished.insert(name);
      if (made != nullptr) {
        made->insert(name);
      }
    } else if (what == "skip") {
      finished.insert(name);
    }
  }
}

enum { kPng = 0, kBc7 = 1, kAstc = 2 };

// files made while the game runs, for it to register (main thread, gameFrame)
std::mutex sMadeMu;
std::vector<std::string> sMadeFiles;

void writeResult(Item& it, const hd::Image& img, const char* how, const hd::Quality& q) {
  const std::string name = hd::keyName(it.src);
  std::vector<uint8_t> bytes;
  std::string ext = ".dds";
  // a cut-out's mips keep its cover (no holes in thin grass in the distance)
  const bool cutout = it.binary && hd::hasTransparency(img);
  // its mips down to the source's own smallest level, no further (an edge-on wall no blurrier than the game's)
  const int levels = hd::hdLevels(it.src, img.w / std::max(1, it.src.w));
  if (sJob.format == kBc7) {
    bytes = hd::encodeDdsBc7(img, cutout, levels);
  } else if (sJob.format == kAstc) {
    bytes = hd::encodeDdsAstc(img, cutout, levels);
  }
  if (bytes.empty()) {
    bytes = hd::encodePng(img);
    ext = ".png";
  }
  if (bytes.empty() || !writeFileAtomic(it.dir + "/" + name + ext, bytes)) {
    manifestLine(name + " fail write " + it.src.path);
    sJob.failed++;
    return;
  }
  char line[320];
  std::snprintf(line, sizeof(line), "%s done %s %dx psnr %.1f alpha %.3f line %.3f islands %d %s%s",
                name.c_str(), how, it.scale, q.psnr, q.alphaIoU, q.lineIoU, q.islands, it.src.path.c_str(),
                q.ok ? "" : (" check " + q.why).c_str());
  manifestLine(line);
  if (sJob.inGame) {
    std::lock_guard lock(sMadeMu);
    sMadeFiles.push_back(it.dir + "/" + name + ext);
  }
  sJob.done++;
}

// the classic scalers' result (Smooth sets, pixel art, a failed check, no GPU)
void finishClassic(Item& it, const char* how) {
  const hd::Image up = hd::classicUp(it.rgba, it.scale, it.pixelArt);
  const hd::Quality q = hd::check(it.rgba, up, it.binary);
  writeResult(it, up, how, q);
}

void finishNeural(Item& it);

// worker: a texture read, sorted, and made (classic) or readied for the GPU (true: its pieces wait for it)
bool prepare(Item& it) {
  if (!hd::decodeGx(it.src.texels.data(), it.src.texels.size(), it.src.w, it.src.h, it.src.format, it.rgba)) {
    manifestLine(hd::keyName(it.src) + " skip format " + it.src.path);
    sJob.skipped++;
    return false;
  }
  std::string why;
  if (hd::classify(it.src, it.rgba, why, it.pixelArt) == hd::kSkip) {
    manifestLine(hd::keyName(it.src) + " skip " + why + " " + it.src.path);
    sJob.skipped++;
    return false;
  }
  it.binary = hd::binaryAlpha(it.rgba);
  if (std::max(it.src.w, it.src.h) > 512) {
    it.scale = std::min(it.scale, 2); // (the result already reaches 1024-2048 px)
  }
  const bool pm64 = it.src.origin == hd::kPm64;
  it.rule = pm64 ? hd::kRuleNetwork : hd::ruleFor(it.src.path);
  const bool wantNet = pm64 ? sJob.pm64Method == 1 : (it.neural && !it.pixelArt && it.rule != hd::kRuleClassic);
  if (!wantNet || !sJob.gpu) {
    finishClassic(it, pm64 && sJob.pm64Method == 0 ? "mmpx" : "classic");
    return false;
  }
  it.padded = hd::networkInput(it.rgba, it.src.wrapS, it.src.wrapT);
  it.out.resize(it.src.w * 4, it.src.h * 4);
  // the alpha through the network too (smooth cut-out outlines), for a texture with any transparency
  const bool alpha = hd::hasTransparency(it.rgba);
  if (alpha) {
    it.alphaPadded = hd::alphaNetworkInput(it.rgba, it.src.wrapS, it.src.wrapT);
    it.alphaOut.resize(it.src.w * 4, it.src.h * 4);
  }
  // pieces of at most a tile, each with its own padding
  const int tile = sJob.net.tileSize(), core = tile - 2 * hd::kPad;
  std::vector<Piece> mine;
  for (int pass = 0; pass < (alpha ? 2 : 1); pass++) {
    for (int cy = 0; cy < it.src.h; cy += core) {
      for (int cx = 0; cx < it.src.w; cx += core) {
        const int cw = std::min(core, it.src.w - cx), ch = std::min(core, it.src.h - cy);
        mine.push_back(Piece{&it, cx, cy, cw + 2 * hd::kPad, ch + 2 * hd::kPad, cx, cy, pass == 1});
      }
    }
  }
  std::unique_lock lock(sJob.mu);
  // room among the textures waiting for the GPU; meanwhile the ones it has finished are made here. (Every worker
  // waiting here with nobody to take its results back made a run stop for good once 48 textures waited: the
  // network's sets never got past their first tiles.)
  while (!sJob.stop && sJob.pendingNeural >= kMaxPendingItems) {
    if (sJob.post.empty()) {
      sJob.cv.wait(lock);
      continue;
    }
    Item* back = sJob.post.front();
    sJob.post.pop_front();
    lock.unlock();
    finishNeural(*back);
    back->rgba = {};
    back->src.texels.clear();
    back->src.texels.shrink_to_fit();
    lock.lock();
    sJob.pendingNeural--;
    sJob.cv.notify_all();
  }
  if (sJob.stop) {
    return true;
  }
  it.piecesLeft = int(mine.size());
  sJob.pendingNeural++;
  sJob.pieces.insert(sJob.pieces.end(), mine.begin(), mine.end());
  return true;
}

// worker: the network's result back: halved for 2x, its alpha, checked, written
void finishNeural(Item& it) {
  const hd::Made m = hd::networkOutput(it.rgba, std::move(it.out), std::move(it.alphaOut), it.src.wrapS,
                                       it.src.wrapT, it.scale, it.binary, it.rule);
  hd::Quality q = hd::check(it.rgba, m.img, it.binary);
  it.padded = {};
  it.alphaPadded = {};
  if (hd::outlineNoWorse(it.src.path, it.rgba, q, it.scale, it.pixelArt, it.binary)) {
    q.ok = true; // (a map's outline measure the classic scaler fails as badly: the network's result kept)
  }
  if (!q.ok) {
    sJob.fellBack++;
    manifestLine(hd::keyName(it.src) + " fallback " + q.why + " " + it.src.path);
    finishClassic(it, "classic-fallback");
    return;
  }
  char how[64];
  std::snprintf(how, sizeof(how), "%s,kept=%.2f", m.how.c_str(), m.kept);
  writeResult(it, m.img, how, q);
}

void workerMain() {
  for (;;) {
    Item* it = nullptr;
    bool fromNet = false;
    {
      std::unique_lock lock(sJob.mu);
      sJob.cv.wait(lock, [] { return sJob.stop || !sJob.post.empty() || (!sJob.paused && !sJob.todo.empty()); });
      if (sJob.stop) {
        return;
      }
      if (!sJob.post.empty()) {
        it = sJob.post.front();
        sJob.post.pop_front();
        fromNet = true;
      } else {
        it = sJob.todo.front();
        sJob.todo.pop_front();
      }
    }
    bool handed = false;
    if (fromNet) {
      finishNeural(*it);
      std::lock_guard lock(sJob.mu);
      sJob.pendingNeural--;
      sJob.cv.notify_all();
    } else {
      handed = prepare(*it);
    }
    if (!handed) {
      it->rgba = {}; // (made or left alone: its memory back)
      it->src.texels.clear();
      it->src.texels.shrink_to_fit();
    }
  }
}

void stopWorkers() {
  {
    std::lock_guard lock(sJob.mu);
    sJob.stop = true;
  }
  sJob.cv.notify_all();
  for (std::thread& t : sJob.threads) {
    if (t.joinable()) {
      t.join();
    }
  }
  sJob.threads.clear();
}

void endJob(Phase phase, const char* note, const std::string& arg = {}) {
  const bool wasRunning = sJob.phase == kCollect || sJob.phase == kRun;
  const bool ran = sJob.phase == kRun;
  sRunning = false;
  stopWorkers();
  if (sJob.net.ready()) {
    quietGpu(); // (its buffers let go of with the renderer idle)
  }
  if (sJob.discOpen) {
    aurora_dvd_close();
    sJob.discOpen = false;
  }
  sJob.discLent = false;
  sJob.gameDisc = false; // (the game's: left open)
  sJob.startInGame = false;
  sJob.net.shutdown();
  sJob.pieces.clear();
  sJob.inFlight.clear();
  sJob.todo.clear();
  sJob.post.clear();
  sJob.items.clear();
  sJob.seen.clear();
  sJob.finished.clear();
  sJob.made.clear();
  {
    std::lock_guard lock(sJob.manifestMu);
    sJob.manifest.close();
  }
  sJob.phase = phase;
  sJob.inGame = false;
  sJob.note = note;
  sJob.noteArg = arg;
  std::printf("[hd] %s\n", noteText(note, arg).c_str());
  if (wasRunning && phase != kDone) { // (Done says its own counts, portHdLauncherFrame)
    std::printf("[hd] ended %s: %d of %d made, %d left to the game's own, %d by the classic scaler after a check, "
                "%d failed, %d made before\n",
                phase == kCancelled ? "cancelled" : "failed", sJob.done.load(), ran ? sJob.total : 0,
                sJob.skipped.load(), sJob.fellBack.load(), sJob.failed.load(), sJob.kept.load());
  }
  std::fflush(stdout);
}

// the order a texture is made in: the save's area's maps first (play can start before the set is done), then
// the characters, battles and menus, then the rest
int orderOf(const std::string& path, const std::string& area) {
  if (!area.empty() && path.compare(0, 2 + area.size(), "m/" + area) == 0) {
    return 0;
  }
  if (path.compare(0, 2, "a/") == 0) {
    return 1;
  }
  for (const char* start : {"b/", "battle/", "icon", "mariost", "stg"}) {
    if (path.compare(0, std::strlen(start), start) == 0) {
      return 2;
    }
  }
  return 3;
}

// the save's area, as the game last noted it (gameFrame)
std::string readArea() {
  std::string a = portfile::readFile(hdRoot() + "/area.txt");
  while (!a.empty() && (a.back() == '\n' || a.back() == '\r' || a.back() == ' ')) {
    a.pop_back();
  }
  return a.size() <= 8 ? a : std::string();
}

void addSource(hd::Source&& src, const std::string& dir, bool neural, int scale) {
  const std::string name = hd::keyName(src);
  const std::string key = dir + "/" + name;
  if (!sJob.seen.insert(key).second) {
    return;
  }
  if (sJob.finished.count(name) != 0) {
    if (sJob.made.count(name) != 0) {
      sJob.kept++; // (made before; one left alone before isn't counted as made)
    }
    return;
  }
  auto it = std::make_unique<Item>();
  it->src = std::move(src);
  it->dir = dir;
  it->neural = neural;
  it->scale = scale;
  it->order = it->src.origin == hd::kPm64 ? 3 : orderOf(it->src.path, sJob.area);
  sJob.bytesNeeded += double(it->src.w) * it->src.h * scale * scale * (sJob.format != kPng ? 1.34 : 2.2);
  sJob.items.push_back(std::move(it));
}

// the images of one TPL file of the disc
void addTpl(const std::string& path, const std::vector<uint8_t>& data) {
  for (const hd::TplImage& t : hd::parseTpl(data.data(), data.size())) {
    hd::Source s;
    s.w = t.w;
    s.h = t.h;
    s.format = t.format;
    s.wrapS = t.wrapS;
    s.wrapT = t.wrapT;
    s.levels = t.levels;
    s.origin = hd::kTtyd;
    s.path = path;
    const size_t bytes = hd::gxBaseSize(t.w, t.h, t.format);
    s.texels.assign(data.begin() + t.dataOffset, data.begin() + t.dataOffset + long(bytes));
    s.hash = hd::hashTexels(s.texels.data(), s.texels.size());
    addSource(std::move(s), sJob.dir, neuralOf(sJob.choice), scaleOf(sJob.choice));
  }
}

bool readDiscFile(const std::string& path, std::vector<uint8_t>& out, bool headOnly) {
  DVDFileInfo info;
  if (!DVDOpen(path.c_str(), &info)) {
    return false;
  }
  alignas(32) uint8_t head[32];
  bool ok;
  if (headOnly) {
    ok = info.length >= 32 && DVDReadPrio(&info, head, 32, 0, 2) >= 12;
    if (ok) {
      out.assign(head, head + 12);
    }
  } else {
    out.assign((info.length + 31) & ~31u, 0);
    ok = DVDReadPrio(&info, out.data(), s32(out.size()), 0, 2) >= 0;
    out.resize(info.length);
  }
  DVDClose(&info);
  return ok;
}

// one PM64 NPC sprite's rasters (its own palette; every palette for the partners') as the GX RGBA8 textures
// port/src/common/pm64_pc.c makes of them (portPm64RasterTexture: 4x4 tiles, padded with transparent texels)
void addPm64Sprite(int index) {
  const Pm64Sprite* s = portPm64NpcSprite(index);
  if (s == nullptr) {
    return;
  }
  const int rasters = portPm64SpriteRasterCount(s), palettes = portPm64SpritePaletteCount(s);
  for (int r = 0; r < rasters; r++) {
    int w = 0, h = 0, own = 0;
    if (!portPm64SpriteRaster(s, r, &w, &h, &own) || w == 0 || h == 0) {
      continue;
    }
    for (int pal = 0; pal < palettes; pal++) {
      if (pal != own && index >= 16) {
        continue;
      }
      std::vector<uint8_t> rgba(size_t(w) * size_t(h) * 4);
      if (!portPm64SpriteRGBA(s, r, pal, rgba.data())) {
        continue;
      }
      const int tw = (w + 3) / 4, th = (h + 3) / 4;
      hd::Source src;
      src.w = tw * 4;
      src.h = th * 4;
      src.format = hd::kRGBA8;
      src.origin = hd::kPm64;
      src.path = "pm64/" + std::to_string(index) + "/" + std::to_string(r) + "/" + std::to_string(pal);
      src.texels.assign(size_t(tw) * size_t(th) * 64, 0);
      for (int ty = 0; ty < th; ty++) {
        for (int tx = 0; tx < tw; tx++) {
          uint8_t* tile = &src.texels[(size_t(ty) * size_t(tw) + size_t(tx)) * 64];
          for (int k = 0; k < 16; k++) {
            const int px = tx * 4 + (k & 3), py = ty * 4 + (k >> 2);
            if (px < w && py < h) {
              const uint8_t* p = &rgba[(size_t(py) * size_t(w) + size_t(px)) * 4];
              tile[k * 2] = p[3];
              tile[k * 2 + 1] = p[0];
              tile[32 + k * 2] = p[1];
              tile[32 + k * 2 + 1] = p[2];
            }
          }
        }
      }
      src.hash = hd::hashTexels(src.texels.data(), src.texels.size());
      addSource(std::move(src), sJob.pmDir, sJob.pm64Method == 1, scaleOf(sJob.choice));
    }
  }
}

std::string discPath() {
  std::string p = portfile::resolvePath(portfile::readFile(userPath() + "/last_disc.txt"));
  while (!p.empty() && (p.back() == '\n' || p.back() == '\r' || p.back() == ' ')) {
    p.pop_back();
  }
  return p;
}

void startRun();

// Tests: $TTYD_HD_PREPARE_ONLY="a/a_mario,m/gor_01/" prepares only the disc files whose paths start with one of
// those (a set of a few files, made in seconds, for a row that runs Prepare itself); unset, every file
bool testSubsetSkips(const std::string& path) {
  static const char* sOnly = SDL_getenv("TTYD_HD_PREPARE_ONLY");
  if (sOnly == nullptr || sOnly[0] == '\0') {
    return false;
  }
  for (const char* p = sOnly; *p != '\0';) {
    const char* end = std::strchr(p, ',');
    const size_t n = end != nullptr ? size_t(end - p) : std::strlen(p);
    if (n > 0 && path.compare(0, n, p, n) == 0) {
      return false;
    }
    p += n + (end != nullptr ? 1 : 0);
  }
  return true;
}

// reading the disc: a few milliseconds of it each frame, so the launcher keeps drawing (in the game, two: its frames
// don't hitch)
void collectStep() {
  const uint64_t until = nowMs() + (sJob.gameDisc ? 2 : 6);
  std::vector<uint8_t> data;
  if (sJob.discLent) {
    // (the other reader is done with it: ours again, the walk where it was; what was read is kept)
    sJob.discLent = false;
    if (!aurora_dvd_open(sJob.discPath.c_str())) {
      endJob(kCancelled, "The disc was needed elsewhere: prepare again to go on.");
      return;
    }
    sJob.discOpen = true;
    hdLog("the disc ours again: reading goes on");
  }
  while (nowMs() < until && sJob.phase == kCollect) {
    if ((sJob.discOpen || sJob.gameDisc) && !sJob.dirs.empty()) {
      const std::string dir = sJob.dirs.back();
      sJob.dirs.pop_back();
      DVDDir d;
      if (!DVDOpenDir(dir.c_str(), &d)) {
        continue;
      }
      DVDDirEntry e;
      while (DVDReadDir(&d, &e)) {
        if (e.name == nullptr) {
          continue;
        }
        const std::string path = (dir == "/" ? "/" : dir + "/") + e.name;
        if (e.isDir) {
          sJob.dirs.push_back(path);
        } else if (testSubsetSkips(path.substr(1))) {
          continue;
        } else if (readDiscFile(path, data, true) && data[0] == 0x00 && data[1] == 0x20 && data[2] == 0xAF &&
                   data[3] == 0x30 && readDiscFile(path, data, false)) {
          addTpl(path.substr(1), data);
        }
      }
      DVDCloseDir(&d);
      continue;
    }
    if (sJob.discOpen || sJob.gameDisc) {
      if (sJob.discOpen) {
        aurora_dvd_close(); // (the launcher's; the game's own stays open)
      }
      sJob.discOpen = false;
      sJob.gameDisc = false;
      sJob.pm64Next = portPm64Linked() != PM64_NONE ? 0 : -1;
      continue;
    }
    if (sJob.pm64Next >= 0 && sJob.pm64Next < portPm64NpcSpriteCount()) {
      addPm64Sprite(sJob.pm64Next++);
      continue;
    }
    startRun();
  }
}

void startRun() {
  sJob.total = int(sJob.items.size());
  // room for it: what is left to make, and some to spare
  std::error_code ec;
  const fs::space_info space = fs::space(u8path(sJob.dir), ec);
  const double need = sJob.bytesNeeded * 1.1 + 256.0 * 1024 * 1024;
  if (!ec && double(space.available) < need) {
    char gb[32];
    std::snprintf(gb, sizeof(gb), "%.1f", need / (1024.0 * 1024 * 1024));
    endJob(kFailed, "Not enough free space: about %s GB needed.", gb);
    return;
  }
  // the network on Aurora's device; without one, the classic scaler makes everything
  sJob.gpu = false;
  // after the graphics device was lost: smaller batches; lost twice in a row, no network (the classic scaler
  // needs no graphics card)
  const int lost = sLostCount != nullptr ? *sLostCount : 0;
  sJob.gentle = lost > 0;
  sJob.tiles = 0;
  const bool wantNet = (neuralOf(sJob.choice) || sJob.pm64Method == 1) && lost < 2;
  if (lost >= 2 && (neuralOf(sJob.choice) || sJob.pm64Method == 1)) {
    hdLog("the graphics device was lost twice in a row: the rest by the classic scaler");
  }
  if (wantNet) {
    std::string err;
    if (!sJob.weights.parse(portHdWeights, portHdWeights_size, err)) {
      hdLog("weights: ", err);
    } else if (const wgpu::Device device = aurora::gfx::device(); device && !aurora_device_lost()) {
      quietGpu();
      sJob.gpu = sJob.net.init(device, sJob.weights, kPhone ? 128 : 256, kLayersPerBatch, err);
      if (!sJob.gpu) {
        hdLog("the network: ", err);
      }
    }
  }
  {
    std::lock_guard lock(sJob.manifestMu);
    sJob.manifest.open(u8path(sJob.dir + "/manifest.txt"), std::ios::app);
  }
  if (sJob.pmDir != sJob.dir && !sJob.pmDir.empty()) {
    fs::create_directories(u8path(sJob.pmDir), ec);
  }
  // the set's description, and the note to the player
  {
    char head[512];
    std::snprintf(head, sizeof(head),
                  "{\n  \"model\": \"%s\",\n  \"weights\": \"%08x\",\n  \"scale\": %d,\n  \"rules\": %d,\n"
                  "  \"format\": \"%s\",\n  \"network\": %s\n}\n",
                  neuralOf(sJob.choice) ? "realesr-animevideov3" : "classic", unsigned(sJob.weights.fnv),
                  scaleOf(sJob.choice), hd::kRulesVersion, sJob.format == kBc7 ? "bc7" : sJob.format == kAstc ? "astc" : "png", sJob.gpu ? "true" : "false");
    const std::string h = head;
    writeFileAtomic(sJob.dir + "/manifest.json", std::vector<uint8_t>(h.begin(), h.end()));
    const std::string readme =
        "These textures were made on this device from your own copy of the game, for your own use only.\n"
        "Please don't share them: they are made from Nintendo's art. Delete this folder to remove them.\n";
    writeFileAtomic(hdRoot() + "/README.txt", std::vector<uint8_t>(readme.begin(), readme.end()));
  }
  sJob.stop = false;
  sJob.pendingNeural = 0;
  for (auto& it : sJob.items) {
    sJob.todo.push_back(it.get());
  }
  std::stable_sort(sJob.todo.begin(), sJob.todo.end(), [](const Item* a, const Item* b) { return a->order < b->order; });
  sJob.phase = kRun;
  sJob.startMs = nowMs();
  const unsigned cores = std::max(2u, std::thread::hardware_concurrency());
  const unsigned workers = std::max(1u, std::min(8u, cores / 2));
  for (unsigned i = 0; i < workers; i++) {
    sJob.threads.emplace_back(workerMain);
  }
  hdLog("preparing ", std::to_string(sJob.total) + " textures (" + std::to_string(sJob.kept.load()) +
                        " made before) into " + sJob.dir +
                        (sJob.gpu ? (sJob.gentle ? ", the network on the GPU in single layers" : ", the network on the GPU")
                                  : ", classic"));
  if (sJob.startInGame) {
    // Prepare pressed in the game: the set registered now (an empty one too), each texture added as it is made
    sJob.startInGame = false;
    portHdTexturesRegister();
  }
}

// the GPU's share, on the main thread: the tile in flight's batches (waited for at most the frame's budget), its
// result shared out, the next tile packed
void gpuStep() {
  if (!sJob.gpu) {
    return;
  }
  const double budget = (sJob.inGame ? kGameBudgetMs : kBudgetMs) * (sJob.gentle ? 0.5 : 1.0);
  quietGpu(); // (the renderer idle for everything below: the batches, the waits, the result, the next tile)
  {
    // the network's progress in the log, every 10 s
    static uint64_t sToldAt = 0;
    if (nowMs() - sToldAt >= 10000) {
      sToldAt = nowMs();
      size_t waiting;
      {
        std::lock_guard lock(sJob.mu);
        waiting = sJob.pieces.size();
      }
      std::printf("[hd] network: %d tiles back, %zu pieces waiting, %zu in the tile on the GPU (%s%s), %d made\n",
                  sJob.tiles, waiting, sJob.inFlight.size(), sJob.net.idle() ? "idle" : "busy",
                  sJob.net.ready() ? "" : ", stopped", sJob.done.load());
      std::fflush(stdout);
    }
  }
  hd::Image out;
  if (sJob.net.poll(out, budget)) {
    sJob.tiles++;
    // tests: $TTYD_HD_TEST_LOSE=<tiles>: the graphics device let go after that many tiles, as a driver's reset
    // loses it (only on a run not after a loss: the start after it tries again and finishes)
    static const char* sLoseAt = SDL_getenv("TTYD_HD_TEST_LOSE");
    if (sLoseAt != nullptr && sJob.tiles == std::atoi(sLoseAt) && sLostCount != nullptr && *sLostCount == 0) {
      hdLog("test: the graphics device let go after tiles: ", std::to_string(sJob.tiles));
      // (through Aurora: its pipeline threads' builds under way end first and none starts after; a Destroy() from
      // here raced them and Dawn crashed or hung in one, before this run's loss was ever handled)
      aurora_device_let_go();
    }
    const int s = 4;
    std::vector<Item*> finished;
    for (const Piece& p : sJob.inFlight) {
      const int cw = p.w - 2 * hd::kPad, ch = p.h - 2 * hd::kPad;
      hd::Image& dst = p.alpha ? p.item->alphaOut : p.item->out;
      for (int y = 0; y < ch * s; y++) {
        std::memcpy(dst.at(p.cx * s, p.cy * s + y), out.at((p.ax + hd::kPad) * s, (p.ay + hd::kPad) * s + y),
                    size_t(cw * s) * 4);
      }
      if (--p.item->piecesLeft == 0) {
        finished.push_back(p.item);
      }
    }
    sJob.inFlight.clear();
    {
      std::lock_guard lock(sJob.mu);
      sJob.post.insert(sJob.post.end(), finished.begin(), finished.end());
    }
    sJob.cv.notify_all();
  } else if (!sJob.net.ready() && !sLost.load()) {
    // the device gave up (but isn't lost: that ends the run, takeLost): everything left by the classic scaler
    hdLog("the network stopped: ", sJob.net.error());
    sJob.gpu = false;
    std::lock_guard lock(sJob.mu);
    std::unordered_set<Item*> back;
    for (const Piece& p : sJob.inFlight) {
      back.insert(p.item);
    }
    for (const Piece& p : sJob.pieces) {
      back.insert(p.item);
    }
    sJob.inFlight.clear();
    sJob.pieces.clear();
    for (Item* it : back) {
      it->neural = false;
      it->pixelArt = it->pixelArt || it->src.origin == hd::kPm64;
      it->piecesLeft = 0;
      sJob.pendingNeural--;
      sJob.todo.push_front(it);
    }
    sJob.cv.notify_all();
    return;
  }
  if (!sJob.net.idle() || sJob.paused || sLost.load()) {
    return;
  }
  sJob.net.setLayersPerStep(sJob.gentle ? 1 : sJob.inGame ? kGameLayersPerBatch : kLayersPerBatch);
  // shelf packing of the waiting pieces into one tile
  const int T = sJob.net.tileSize();
  hd::Image tile;
  tile.resize(T, T);
  {
    std::lock_guard lock(sJob.mu);
    int x = 0, y = 0, shelf = 0;
    while (!sJob.pieces.empty()) {
      Piece p = sJob.pieces.front();
      if (x + p.w > T) {
        x = 0;
        y += shelf;
        shelf = 0;
      }
      if (y + p.h > T) {
        break;
      }
      p.ax = x;
      p.ay = y;
      const hd::Image& from = p.alpha ? p.item->alphaPadded : p.item->padded;
      for (int r = 0; r < p.h; r++) {
        std::memcpy(tile.at(x, y + r), from.at(p.sx, p.sy + r), size_t(p.w) * 4);
      }
      x += p.w;
      shelf = std::max(shelf, p.h);
      sJob.inFlight.push_back(p);
      sJob.pieces.pop_front();
    }
  }
  if (!sJob.inFlight.empty()) {
    sJob.net.submit(tile);
  }
}

// inGame: Prepare pressed while the game runs: its own open disc is read (never opened or closed here)
void startJob(bool inGame = false) {
  if (sJob.phase == kCollect || sJob.phase == kRun) {
    return;
  }
  sJob.choice = *sChoice;
  sJob.pm64Method = *sPm64;
  if (sJob.choice <= 0) {
    return;
  }
  const std::string disc = inGame ? std::string("the game's") : discPath();
  if (disc.empty()) {
    endJob(kFailed, "Choose your disc in the launcher's Library first.");
    return;
  }
  sJob.dir = setDir(sJob.choice);
  sJob.pmDir = pm64Dir(sJob.choice, sJob.pm64Method);
  std::error_code ec;
  fs::create_directories(u8path(sJob.dir), ec);
  if (ec) {
    endJob(kFailed, "Couldn't make the folder %s.", sJob.dir);
    return;
  }
  // compressed as the GPU samples it (BC7 on desktops, ASTC on phones: a quarter of RGBA8's memory), PNG
  // where it has neither
  sJob.format = kPng;
  if (const wgpu::Device device = aurora::gfx::device()) {
    if (device.HasFeature(wgpu::FeatureName::TextureCompressionBC)) {
      sJob.format = kBc7;
    } else if (device.HasFeature(wgpu::FeatureName::TextureCompressionASTC)) {
      sJob.format = kAstc;
    }
  }
  sJob.area = readArea();
  if (const char* area = inGame ? portModGameArea() : nullptr; area != nullptr && area[0] != '\0' &&
                                                                std::strlen(area) <= 8) {
    sJob.area = area; // (the area being played: its textures first)
  }
  sJob.inGame = false;
  sJob.finished.clear();
  sJob.made.clear();
  readManifest(sJob.dir, sJob.finished, &sJob.made);
  readManifest(sJob.pmDir, sJob.finished, &sJob.made);
  sJob.items.clear();
  sJob.seen.clear();
  sJob.done = sJob.skipped = sJob.failed = sJob.fellBack = sJob.kept = 0;
  sJob.bytesNeeded = 0;
  sJob.paused = false;
  sJob.note.clear();
  if (inGame) {
    sJob.gameDisc = true;
    sJob.startInGame = true;
  } else {
    if (!aurora_dvd_open(disc.c_str())) {
      endJob(kFailed, "Couldn't open your disc.");
      return;
    }
    sJob.discOpen = true;
  }
  sJob.discLent = false;
  sJob.discPath = inGame ? std::string() : disc;
  sJob.dirs = {"/"};
  sJob.pm64Next = -1;
  sJob.phase = kCollect;
  aurora_set_device_lost_handler(onDeviceLost); // (a lost device from now on ends the run, not the program)
  sRunning = true;
  hdLog("reading the disc ", disc);
}

float buttonWidth(const char* label, float min); // (the page's, below)

// a run ended Done: the losses in a row start again from none
void lostClear() {
  if (sLostCount != nullptr && (*sLostCount != 0 || *sLostAsk != 0)) {
    *sLostCount = 0;
    *sLostAsk = 0;
    portSettingsSave();
  }
}

// each frame (the launcher's and the game's), first: a device lost while preparing (onDeviceLost) ends the run,
// keeping what is made, and the program starts again, the question waiting
void takeLost() {
  if (!sLost.exchange(false)) {
    return;
  }
  std::string why;
  {
    std::lock_guard lock(sLostMu);
    why = sLostWhy;
  }
  const bool inGame = !gPortLauncherShown;
  hdLog("the graphics device was lost while preparing: ", why);
  endJob(kFailed, kLostNote);
  if (sLostCount != nullptr) {
    *sLostCount = std::min(9, *sLostCount + 1);
    *sLostAsk = 1;
  }
  portSettingsSave();
  std::printf("[hd] lost %d time(s) in a row: starting again (%s), the question waiting\n",
              sLostCount != nullptr ? *sLostCount : 0, inGame ? "the game, where it was" : "the launcher");
  std::fflush(stdout);
  if (portRestartSupported()) {
    if (inGame) {
      portRestartRequest(1); // (where the player was, once the memory card is idle)
      return;
    }
    if (portRestartToLauncher()) {
      return; // (it doesn't: this one has ended)
    }
  }
  // no restart here (a phone, or it couldn't): said plainly, then the end, since nothing more can be drawn
  SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Paper Cut",
                           portTr("The graphics card stopped while HD textures were being prepared. What was made is "
                                  "kept. Open Paper Cut again to go on."),
                           aurora_get_window());
  portQuitNow("the graphics device was lost while preparing HD textures");
}

// the question after a lost device, at the start after it: Try again (on where it stopped) or Not now.
// Tests: $TTYD_HD_LOST_ANSWER=retry|later answers it.
void lostQuestion(bool inGame) {
  if (sLostAsk == nullptr || *sLostAsk == 0 || sJob.phase == kCollect || sJob.phase == kRun ||
      aurora_device_lost()) {
    return;
  }
  static const char* sAnswer = SDL_getenv("TTYD_HD_LOST_ANSWER");
  const int answer = sAnswer == nullptr || sAnswer[0] == '\0' ? 0 : std::strcmp(sAnswer, "retry") == 0 ? 1 : 2;
  const char* title = portTrLabel("HD textures stopped##hd_lost");
  if (!ImGui::IsPopupOpen(title)) {
    ImGui::OpenPopup(title);
    std::printf("[hd] asked: the graphics device was lost while preparing (%d in a row)\n", *sLostCount);
    std::fflush(stdout);
  }
  const ImGuiIO& io = ImGui::GetIO();
  ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y * 0.5f), ImGuiCond_Always,
                          ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(ImVec2(std::min(ImGui::GetFontSize() * 30.f, io.DisplaySize.x * 0.9f), 0.f));
  if (!ImGui::BeginPopupModal(title, nullptr, ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoResize |
                                                  ImGuiWindowFlags_NoMove)) {
    return;
  }
  ImGui::TextWrapped("%s", portTr("The graphics card stopped while HD textures were being prepared, so Paper Cut "
                                  "started again. What was made is kept."));
  ImGui::TextWrapped("%s", *sLostCount >= 2 ? portTr("It stopped again: Try again makes the rest with the classic "
                                                     "scaler, which doesn't need the graphics card.")
                                            : portTr("Try again goes on where it stopped, in smaller steps."));
  ImGui::Spacing();
  const char* retry = portTrLabel("Try again##hd_lost_retry");
  const bool retried = ImGui::Button(retry, ImVec2(buttonWidth(retry, ImGui::GetFontSize() * 7.f), 0)) ||
                       answer == 1;
  ImGui::SameLine();
  const char* later = portTrLabel("Not now##hd_lost_later");
  const bool notNow = ImGui::Button(later, ImVec2(buttonWidth(later, ImGui::GetFontSize() * 7.f), 0)) ||
                      answer == 2;
  if (retried || notNow) {
    *sLostAsk = 0;
    portSettingsSave();
    sAnswer = nullptr;
    std::printf("[hd] answered: %s\n", retried ? "Try again" : "Not now");
    std::fflush(stdout);
    ImGui::CloseCurrentPopup();
    if (retried) {
      startJob(inGame);
    } else {
      sJob.note = kLostNote;
      sJob.noteArg.clear();
    }
  }
  ImGui::EndPopup();
}

int remainingMinutes() {
  const int made = sJob.done + sJob.skipped + sJob.failed;
  const uint64_t spent = nowMs() - sJob.startMs;
  if (made < 8 || spent < 2000) {
    return -1;
  }
  return int(double(spent) / made * (sJob.total - made) / 60000.0) + 1;
}

// ---------------------------------------------------------------- the set in the game

std::vector<aurora::texture::ReplacementGroup> sGroups;
std::vector<std::string> sGroupDirs; // the folders sGroups registered
uintmax_t sStamp = 0;                // their manifests' sizes when registered (portHdTexturesRegister)

bool folderHasFiles(const std::string& dir) {
  std::error_code ec;
  return fs::exists(u8path(dir + "/manifest.txt"), ec);
}

// the textures made in a set (not the ones left to the game's own)
int countDone(const std::string& dir) {
  std::unordered_set<std::string> finished, made;
  readManifest(dir, finished, &made);
  return int(made.size());
}

// cosmetics' look-ups: the HD texture of a key, decoded (a few kept)
struct Cached {
  std::string name;
  hd::Image img;
  bool found = false;
};
std::deque<Cached> sCache;

const Cached& lookup(const std::string& name) {
  for (const Cached& c : sCache) {
    if (c.name == name) {
      return c;
    }
  }
  Cached c;
  c.name = name;
  const std::string base = setDir(*sChoice) + "/" + name;
  for (const char* ext : {".dds", ".png"}) {
    const std::vector<uint8_t> bytes = portfile::readAll(base + ext);
    if (!bytes.empty() && hd::decodeFile(bytes, c.img)) {
      c.found = true;
      break;
    }
  }
  if (sCache.size() >= 24) {
    sCache.pop_back();
  }
  sCache.push_front(std::move(c));
  return sCache.front();
}

// the set's textures out of the game (Aurora's texture cache cleared: the game's own drawn again at once)
void unregisterSet() {
  for (auto& g : sGroups) {
    aurora::texture::unregister_replacements(g);
  }
  sGroups.clear();
  sGroupDirs.clear();
  sStamp = 0;
  sCache.clear();
}

// ---------------------------------------------------------------- the page

// a button's width for its label as shown (translated, its ##id left out), at least min
float buttonWidth(const char* label, float min = 0.f) {
  return std::max(min, ImGui::CalcTextSize(label, nullptr, true).x + ImGui::GetStyle().FramePadding.x * 2.f +
                           ImGui::GetFontSize() * 0.5f);
}

void section(int inGame) {
  const int choice = *sChoice;
  if (choice <= 0) {
    ImGui::TextWrapped("%s", portTr("Choose HD textures above first."));
    return;
  }
  const std::string dir = setDir(choice);
  if (sJob.phase == kCollect) {
    // the run under way: its Cancel, and no Prepare or Delete (Delete would take the folder it writes into)
    ImGui::TextUnformatted(portTr("Reading your disc..."));
    ImGui::ProgressBar(0.f, ImVec2(-FLT_MIN, 0), "");
    const char* cancel = portTrLabel("Cancel##hd_cancel");
    if (ImGui::Button(cancel, ImVec2(buttonWidth(cancel, ImGui::GetFontSize() * 7.f), 0))) {
      endJob(kCancelled, "Cancelled: what is made is kept, and the game uses it.");
    }
    return;
  } else if (sJob.phase == kRun) {
    const int made = sJob.done + sJob.skipped + sJob.failed;
    const float share = sJob.total > 0 ? float(made) / float(sJob.total) : 1.f;
    ImGui::ProgressBar(share, ImVec2(-FLT_MIN, 0));
    const int left = remainingMinutes();
    if (sJob.paused) {
      ImGui::Text(portTr("Paused: %d of %d"), made, sJob.total);
    } else if (left > 0) {
      ImGui::Text(portTr("Preparing: %d of %d, about %d min left"), made, sJob.total, left);
    } else {
      ImGui::Text(portTr("Preparing: %d of %d"), made, sJob.total);
    }
    if (!sJob.gpu && (neuralOf(sJob.choice) || sJob.pm64Method == 1)) {
      ImGui::TextWrapped("%s", portTr("The graphics device can't run the network here: using the classic scaler."));
    }
    const float size = ImGui::GetFontSize();
    // (Pause and Resume one width, the longer's, so the row doesn't move as it turns)
    const float pauseW = std::max(buttonWidth(portTrLabel("Pause##hd_pause"), size * 7.f),
                                  buttonWidth(portTrLabel("Resume##hd_pause")));
    if (ImGui::Button(portTrLabel(sJob.paused ? "Resume##hd_pause" : "Pause##hd_pause"), ImVec2(pauseW, 0))) {
      std::lock_guard lock(sJob.mu);
      sJob.paused = !sJob.paused;
      sJob.cv.notify_all();
    }
    ImGui::SameLine();
    const char* cancel = portTrLabel("Cancel##hd_cancel");
    if (ImGui::Button(cancel, ImVec2(buttonWidth(cancel, size * 7.f), 0))) {
      endJob(kCancelled, "Cancelled: what is made is kept, and the game uses it.");
    }
    return;
  } else if (folderHasFiles(dir)) {
    ImGui::Text(portTr("Ready: %d textures."), countDone(dir));
  } else {
    ImGui::TextUnformatted(portTr("Not prepared yet."));
  }
  if (!sJob.note.empty()) {
    ImGui::TextWrapped(portTr(sJob.note.c_str()), sJob.noteArg.c_str());
  } else if (sLostCount != nullptr && *sLostCount > 0) {
    ImGui::TextWrapped("%s", portTr(kLostNote)); // (the last run ended with the graphics card stopped)
  }
  if (inGame) {
    ImGui::TextWrapped("%s", portTr("While you play: each texture shows as soon as it is made, the area you are in "
                                    "first."));
  }
  const float size = ImGui::GetFontSize();
  const char* prepare = portTrLabel("Prepare HD textures##hd_go");
  const float prepareW = buttonWidth(prepare, size * 12.f);
  const float rowW = ImGui::GetContentRegionAvail().x;
  // (a test's queued click too: ui_click hd_go, port/include/port/ui_click.h)
  if (ImGui::Button(prepare, ImVec2(prepareW, 0)) || portUiClickTake(prepare)) {
    startJob(inGame != 0);
  }
  if (folderHasFiles(dir)) {
    const char* del = portTrLabel("Delete this set##hd_delete");
    const float delW = buttonWidth(del, size * 10.f);
    if (prepareW + ImGui::GetStyle().ItemSpacing.x + delW <= rowW) { // (beside Prepare where it fits, else under)
      ImGui::SameLine();
    }
    if (ImGui::Button(del, ImVec2(delW, 0))) {
      ImGui::OpenPopup("##hd_delete_ask");
    }
    if (ImGui::BeginPopup("##hd_delete_ask")) {
      ImGui::TextUnformatted(portTr("Delete these HD textures? They can be prepared again."));
      if (ImGui::Button(portTrLabel("Delete##hd_delete_yes"))) {
        // (in the game: the set's textures taken out first, the game's own back at once, then the files)
        unregisterSet();
        std::error_code ec;
        fs::remove_all(u8path(dir), ec);
        if (sPm64 != nullptr && (*sPm64 == 0 || *sPm64 == 1)) {
          fs::remove_all(u8path(pm64Dir(choice, *sPm64)), ec);
        }
        sCache.clear();
        lostClear(); // (a new set from none)
        if (inGame) {
          portHdTexturesRegister(); // (whatever is left: none of this set)
        }
        ImGui::CloseCurrentPopup();
      }
      portui::sameLineOrButton(portTrLabel("Keep##hd_delete_no"));
      if (ImGui::Button(portTrLabel("Keep##hd_delete_no"))) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }
  }
  ImGui::TextWrapped("%s", portTr("Made on this device from your own disc; nothing is uploaded or shared."));
}

// One row for the four ways to sharper textures (settings merge 6): Texture upscaling (display.cpp's
// texture_upscale, a filter as each texture loads), HD textures (texture_hd: Smooth or HD, made once from the
// disc) and the Paper Mario 64 sprites' way (texture_hd_pm64: Smooth's Pixel art, HD's AI). Picking Smooth or HD
// is the HD textures switch's opt-in. The keys stay as saved: the row reads them (load-time upscaling while no
// set is prepared, else the set), so a player who never pressed Prepare keeps their Texture upscaling.
const char* const kSharper[] = {"Off",       "Sharper as they load 2x", "Sharper as they load 4x", "Smooth 2x",
                                "Smooth 4x", "HD 2x",                   "HD 4x"};
int* sUpscale; // texture_upscale: 0 off, 1 2x, 2 4x

bool preparedNow(int choice) { // (a second's answer kept: the row reads it each frame)
  static int sFor = -1;
  static bool sYes;
  static Uint64 sAt;
  const Uint64 now = SDL_GetTicks();
  if (choice != sFor || now - sAt > 1000) {
    sFor = choice;
    sAt = now;
    sYes = choice > 0 && folderHasFiles(setDir(choice));
  }
  return sYes;
}

int sharperGet() {
  const int up = sUpscale != nullptr ? *sUpscale : 0, hd = sChoice != nullptr ? *sChoice : 0;
  const bool hdOn = hd > 0 && portLabOn(kLab) != 0;
  if (up > 0 && !(hdOn && preparedNow(hd))) {
    return up; // (Texture upscaling on, no set prepared)
  }
  return hdOn ? hd + 2 : 0;
}

void sharperSet(int v) {
  if (sUpscale == nullptr || sChoice == nullptr) {
    return;
  }
  if (v <= 2) {
    *sUpscale = v;
    *sChoice = 0;
    return;
  }
  *sUpscale = 0;
  *sChoice = v - 2;
  if (sPm64 != nullptr) {
    *sPm64 = v >= 5 ? 1 : 0; // (Smooth: the sprites' Pixel art, HD: AI)
  }
  if (int* lab = portSettingsFind("lab_hd_textures"); lab != nullptr) {
    *lab = 1; // (the pick is the switch's opt-in)
  }
}

const bool sAdded = [] {
  sChoice = portSettingsDeclare("texture_hd", kPhone ? 3 : 4, 0, 4);
  sPm64 = portSettingsDeclare("texture_hd_pm64", 0, 0, 1);
  sLostCount = portSettingsDeclare("hd_lost", 0, 0, 9);
  sLostAsk = portSettingsDeclare("hd_lost_ask", 0, 0, 1);
  sUpscale = portSettingsDeclare("texture_upscale", 0, 0, 2);
  portSettingsAddChoiceOf("Graphics", "HD textures",
                          "The game's textures sharper. Sharper as they load: a filter as each one loads (more video "
                          "memory). Smooth and HD: made once on this device from your own disc, by a classic scaler "
                          "or an upscaling network; prepare them below, in the launcher or while you play.",
                          0, "texture_sharper", sharperGet, sharperSet, kSharper, 7,
                          "hd textures upscale upscaling ai esrgan network sharper smooth filter remaster texture pack "
                          "pm64 paper mario 64 sprites pixel art");
  portSettingsAddSection("Graphics", "Prepare HD textures",
                         "Makes the HD textures from your own disc on this device, in the launcher or while you "
                         "play (each one shows as soon as it is made).",
                         0, section,
                         "hd textures prepare upscale make progress pause cancel delete");
  portSettingsSetInside("Prepare HD textures", "HD textures"); // (under the row)
  return true;
}();

} // namespace

extern "C" void portHdLauncherFrame(void) {
  takeLost();
  lostQuestion(false);
  if ((sJob.phase == kCollect || sJob.phase == kRun) && !portLabOn(kLab)) {
    // the Lab switched off: its page (and Cancel) gone, so the run with it; what is made is kept, unused
    endJob(kCancelled, "Cancelled: what is made is kept, and the game uses it.");
    return;
  }
  if (sJob.phase == kCollect) {
    collectStep();
  } else if (sJob.phase == kRun) {
    gpuStep();
    const int made = sJob.done + sJob.skipped + sJob.failed;
    if (made >= sJob.total) {
      std::printf("[hd] %d made, %d left to the game's own, %d by the classic scaler after a check, %d failed\n",
                  sJob.done.load(), sJob.skipped.load(), sJob.fellBack.load(), sJob.failed.load());
      endJob(kDone, "Done: %s textures made; the rest stay the game's own.",
             std::to_string(sJob.done.load() + sJob.kept.load()));
      lostClear();
    }
  }
}

extern "C" void portHdDeviceLostFrame(void) {
  // (12-07 hd_textures_prepare_lost: Aurora's frame can't begin on a lost device, its staging buffer unmapped, so
  // portAuroraBeginFrame went round for good, the launcher's frame and its takeLost never came: no frame, no
  // restart, the watchdog's stall)
  takeLost(); // (the program started again: returns only when it couldn't, or the game's restart waits for the card)
  static Uint64 sSince = 0;
  const Uint64 now = SDL_GetTicks();
  if (sSince == 0) {
    sSince = now;
  } else if (now - sSince > 10000) {
    std::printf("[hd] the graphics device is still lost 10 s on, nothing drawn: the end\n");
    std::fflush(stdout);
    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_WARNING, "Paper Cut",
                             portTr("The graphics card stopped while HD textures were being prepared. What was made "
                                    "is kept. Open Paper Cut again to go on."),
                             aurora_get_window());
    portQuitNow("the graphics device was lost while preparing HD textures");
  }
  SDL_Delay(16); // (no frame to pace the loop)
}

extern "C" void portHdDiscYield(void) {
  if (sJob.phase == kCollect && sJob.discOpen) {
    // (the other reader opens its own, read at once; ours isn't closed under it, and is opened again on the next
    // step: a Try again after a lost device, answered as the launcher drew its disc's picture, was cancelled here)
    sJob.discOpen = false;
    sJob.discLent = true;
    hdLog("the disc lent to another reader for a moment");
  } else if (sJob.phase == kCollect && sJob.gameDisc) {
    endJob(kCancelled, "The disc was needed elsewhere: prepare again to go on."); // (the game's own disc, as before)
  }
}

extern "C" void portHdTexturesRegister(void) {
  const uint64_t t0 = nowMs();
  const bool on = portLabOn(kLab) && sChoice != nullptr && *sChoice > 0;
  const bool sameSet = on && *sChoice == sJob.choice && *sPm64 == sJob.pm64Method;
  if (sJob.phase == kCollect && (!sJob.gameDisc || !sameSet)) {
    // (the launcher's disc read can't share it with the game: prepare again to go on, what is made is kept; one
    // reading the game's own disc goes on, unless the set changed)
    if (!sJob.gameDisc) {
      sJob.discOpen = false; // (the game's disc is open now)
    }
    endJob(kCancelled, "Cancelled: what is made is kept, and the game uses it.");
  }
  // a run under way goes on between the game's frames (gameFrame) when it makes the set the game uses
  const bool goOn = sJob.phase == kRun && sameSet;
  if (sJob.phase == kRun && !goOn) {
    endJob(kCancelled, "Cancelled: what is made is kept, and the game uses it.");
  }
  std::vector<std::string> dirs;
  if (on) {
    for (const std::string& dir : {setDir(*sChoice), pm64Dir(*sChoice, *sPm64)}) {
      if (folderHasFiles(dir) || (goOn && (dir == sJob.dir || dir == sJob.pmDir))) {
        dirs.push_back(dir);
      }
    }
  }
  if (goOn) {
    sJob.inGame = true; // (before the folders are listed: a file made after is registered by gameFrame)
  }
  // the texture packs applied again (a mod switched) with the same set, nothing made since (its manifests the
  // same size): it stays registered as it is
  uintmax_t stamp = 0;
  for (const std::string& dir : dirs) {
    std::error_code ec;
    const uintmax_t size = fs::file_size(u8path(dir + "/manifest.txt"), ec);
    stamp = stamp * 31 + (ec ? 0 : size);
  }
  if (dirs == sGroupDirs && stamp == sStamp && !goOn) {
    return;
  }
  unregisterSet();
  sStamp = stamp;
  size_t count = 0;
  // below the player's own packs (0) and mods: theirs win. No previews read: nothing of the set is loaded until a
  // texture is first drawn (the game's own drawn meanwhile, the HD one swapped in when loaded, Aurora 0090)
  for (const std::string& dir : dirs) {
    sGroups.push_back(aurora::texture::load_replacement_directory(u8path(dir), {.priority = -1, .preview = false, .mipsFromBase = true}));
    count += sGroups.back().registrations.size();
  }
  sGroupDirs = dirs;
  if (!dirs.empty()) {
    std::printf("[hd] %zu textures registered in %llu ms (each loaded when first drawn)%s\n", count,
                static_cast<unsigned long long>(nowMs() - t0), goOn ? "; preparing goes on while the game runs" : "");
    std::fflush(stdout);
  }
}

namespace {

// between the game's frames: the save's area noted (the next preparing starts there), and a run that went on
// into the game: its GPU share, its new files registered, its end
void gameFrame(int /*pageOpen*/) {
  takeLost();
  if (!gPortLauncherShown) {
    lostQuestion(true);
  }
  static std::string sArea;
  static unsigned sTick;
  const char* area = portModGameArea();
  if (area != nullptr && area[0] != '\0' && sArea != area && std::strlen(area) <= 8) {
    sArea = area;
    std::error_code ec;
    if (portLabOn(kLab) && fs::exists(u8path(hdRoot()), ec)) {
      writeFileAtomic(hdRoot() + "/area.txt", std::vector<uint8_t>(sArea.begin(), sArea.end()));
    }
    if (sJob.inGame && sJob.phase == kRun) {
      // the new area's textures next
      std::lock_guard lock(sJob.mu);
      std::stable_partition(sJob.todo.begin(), sJob.todo.end(), [&](const Item* it) {
        return it->src.origin == hd::kTtyd && orderOf(it->src.path, sArea) == 0;
      });
    }
  }
  // live ("Whatever we can do on the fly, we should"): HD textures turned on or off, another set
  // or scale, the PM64 sprites' way: registered again at once (Aurora's cache cleared, the game's own or the new
  // set's drawn from the next frame); Sharper as they load: the filter for each texture loaded from now on
  if (!gPortLauncherShown) { // (the launcher's own frame has its run: portHdLauncherFrame)
    static int sWas[4] = {-2, -2, -2, -2};
    const int now[4] = {portLabOn(kLab) ? 1 : 0, sChoice != nullptr ? *sChoice : 0, sPm64 != nullptr ? *sPm64 : 0,
                        sUpscale != nullptr ? *sUpscale : 0};
    if (sWas[0] != -2 && now[3] != sWas[3]) {
      portTextureUpscaleSet(now[3]);
    }
    if (sWas[0] != -2 && (now[0] != sWas[0] || now[1] != sWas[1] || now[2] != sWas[2])) {
      std::printf("[hd] changed in the game (on %d, set %d, sprites %d): applied now\n", now[0], now[1], now[2]);
      std::fflush(stdout);
      portHdTexturesRegister();
    }
    std::memcpy(sWas, now, sizeof(sWas));
  }
  if (sJob.phase == kCollect && sJob.gameDisc) {
    collectStep(); // (Prepare pressed in the game: its disc read a little each frame)
    return;
  }
  if (!sJob.inGame || sJob.phase != kRun) {
    return;
  }
  gpuStep();
  const bool finished = sJob.done + sJob.skipped + sJob.failed >= sJob.total;
  if (++sTick % 30 == 0 || finished) {
    std::vector<std::string> files;
    {
      std::lock_guard lock(sMadeMu);
      files.swap(sMadeFiles);
    }
    if (!files.empty() && !sGroups.empty()) {
      for (const std::string& f : files) {
        const auto r = aurora::texture::register_replacement_file(u8path(f), {.priority = -1, .preview = false, .mipsFromBase = true});
        if (r.id != 0) {
          sGroups.back().registrations.push_back(r);
        }
      }
    }
  }
  if (finished) {
    std::printf("[hd] %d made while the game ran, %d left to the game's own, %d by the classic scaler after a "
                "check, %d failed\n",
                sJob.done.load(), sJob.skipped.load(), sJob.fellBack.load(), sJob.failed.load());
    endJob(kDone, "Done: %s textures made; the rest stay the game's own.",
           std::to_string(sJob.done.load() + sJob.kept.load()));
    lostClear();
    sJob.inGame = false;
  }
}

const bool sOverlay = [] {
  portSettingsAddOverlay(gameFrame, nullptr);
  return true;
}();

} // namespace

bool portHdRecolour(const void* texels, int w, int h, int format, size_t bytes, const std::vector<uint8_t>& was,
                    const std::vector<uint8_t>& now, std::vector<uint8_t>& out, int& outW, int& outH) {
  if (texels == nullptr || bytes == 0 || !portLabOn(kLab) || sChoice == nullptr || *sChoice <= 0 ||
      was.size() != size_t(w) * size_t(h) * 4 || now.size() != was.size()) {
    return false;
  }
  hd::Source s;
  s.w = w;
  s.h = h;
  s.format = format;
  s.hash = hd::hashTexels(static_cast<const uint8_t*>(texels), bytes);
  const Cached& c = lookup(hd::keyName(s));
  if (!c.found || c.img.w < w || c.img.h < h) {
    return false;
  }
  // each HD texel moved as its source texels' colours were (bilinear over the four nearest): the HD detail kept,
  // the recolour's shift on it
  const hd::Image& img = c.img;
  out.assign(img.px.begin(), img.px.end());
  const float sx = float(w) / float(img.w), sy = float(h) / float(img.h);
  for (int y = 0; y < img.h; y++) {
    const float fy = (float(y) + 0.5f) * sy - 0.5f;
    const int y0 = int(std::floor(fy));
    const float ty = fy - float(y0);
    for (int x = 0; x < img.w; x++) {
      const float fx = (float(x) + 0.5f) * sx - 0.5f;
      const int x0 = int(std::floor(fx));
      const float tx = fx - float(x0);
      float shift[3] = {0, 0, 0};
      for (int k = 0; k < 4; k++) {
        const int xx = std::clamp(x0 + (k & 1), 0, w - 1), yy = std::clamp(y0 + (k >> 1), 0, h - 1);
        const float wt = ((k & 1) ? tx : 1.f - tx) * ((k >> 1) ? ty : 1.f - ty);
        const size_t at = (size_t(yy) * size_t(w) + size_t(xx)) * 4;
        for (int ch = 0; ch < 3; ch++) {
          shift[ch] += wt * (float(now[at + size_t(ch)]) - float(was[at + size_t(ch)]));
        }
      }
      uint8_t* p = &out[(size_t(y) * size_t(img.w) + size_t(x)) * 4];
      for (int ch = 0; ch < 3; ch++) {
        p[ch] = uint8_t(std::clamp(float(p[ch]) + shift[ch] + 0.5f, 0.f, 255.f));
      }
    }
  }
  outW = img.w;
  outH = img.h;
  return true;
}

// Prepare seen from Your games (Settings Plan 2, G5): its own file, with this one's job
#include "port/hd_prepare.h"
#include "hd_prepare_api.inc"
