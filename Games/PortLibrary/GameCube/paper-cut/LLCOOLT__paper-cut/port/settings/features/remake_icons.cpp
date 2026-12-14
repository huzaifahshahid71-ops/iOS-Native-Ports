// Remake icons (Experimental "remake_icons", port/include/port/remake_icons.h, docs/REMAKE_ICONS.md): the game's
// item and badge icons as the Switch remake draws them.
//
// Setting texture_remake_icons (Graphics, under HD textures): Off or On; with it, the section under the row: the
// remake's folder (the link the remake's music uses, music.cpp), what was found there, and Rebuild. The set makes
// itself (remake_art_auto.cpp) once a folder with the icons is linked, in the launcher or while the game runs: the
// disc's icon.tpl is read (on the main thread; in the game through its open disc, a file a frame), the remake's
// ui/icon/icon.bntx.zst read from the player's folder, then a worker thread decodes each icon the
// table names (port/settings/hd/remake_icons_table.inc: BC7, no ASTC, so phones are quick too), fits it to the
// game's icon and writes it as a texture-pack file (BC7 DDS where the GPU has BC, else PNG) into
// <user>/textures/_remake/icons-t<table>/ with a manifest. At game start the set is registered below the player's
// packs and mods and above HD textures. The folder is the player's: no export, no upload.
#include "../hd/hd_core.h"
#include "../hd/remake_icons.h"
#include "../hd/remake_tex.h"
#include "../hd/remake_ui.h" // uiName
#include "../file_util.h"
#include "remake_art_auto.h"

#include <dolphin/dvd.h>
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/dvd.h>
#include <aurora/gfx.hpp>
#include <aurora/texture.hpp>

#include "port/mem_guard.h"
#include "port/hd_textures.h"
#include "port/labs.h"
#include "port/remake_elf.h"
#include "port/remake_icons.h"
#include "port/remake_music.h"
#include "port/remake_names.h" // the tables' remake files are keys: found by their names (uiName)
#include "port/remake_script_prep.h" // portRemakeScriptWait: the scripts' cache made before the exit
#include "port/remake_toggle.h"
#include "port/settings.h"
#include "port/tr.h"

#include <imgui.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace {

namespace fs = std::filesystem;

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
constexpr bool kPhone = true;
#else
constexpr bool kPhone = false;
#endif

constexpr const char* kLab = "remake_icons";

int* sOn;

fs::path u8path(const std::string& s) { return fs::path(std::u8string(s.begin(), s.end())); }

std::string userPath() {
  const char* p = portSettingsUserPath();
  std::string s = p != nullptr ? p : ".";
  while (!s.empty() && (s.back() == '/' || s.back() == '\\')) {
    s.pop_back();
  }
  return s;
}

std::string setDir() {
  return userPath() + "/textures/" PORT_REMAKE_FOLDER "/icons-t" + std::to_string(rtex::kIconTableVersion);
}

// the Tattle pictures: not a texture pack (the Tattle card draws them: portRemakeTattleCapture)
std::string tattleDir() {
  return userPath() + "/textures/" PORT_REMAKE_FOLDER "/tattle-t" + std::to_string(rtex::kIconTableVersion);
}

bool setMade() {
  std::error_code ec;
  return fs::exists(u8path(setDir() + "/manifest.txt"), ec);
}

// the icons made in the set (its manifest's "done" lines)
int countMade() {
  const std::string text = portfile::readFile(setDir() + "/manifest.txt");
  int n = 0;
  for (size_t at = text.find(" done "); at != std::string::npos; at = text.find(" done ", at + 1)) {
    n++;
  }
  return n;
}

std::string discPath() {
  std::string p = portfile::resolvePath(portfile::readFile(userPath() + "/last_disc.txt"));
  while (!p.empty() && (p.back() == '\n' || p.back() == '\r' || p.back() == ' ')) {
    p.pop_back();
  }
  return p;
}

// ---------------------------------------------------------------- the folder

// what the remake's folder has for the icons (English, for portTr)
struct Found {
  bool folder = false;
  bool icons = false;
  bool packed = false;
  std::string path;
};
Found sFound;
std::string sFoundFor = "\x01"; // the folder sFound was looked up for

const Found& found() {
  const char* folder = portRemakeMusicFolder();
  if (sFoundFor != folder) {
    sFoundFor = folder;
    sFound = Found{};
    sFound.folder = folder[0] != '\0';
    char path[1400];
    if (sFound.folder && portRemakeFolderFile(rtNameOf(rtex::kIconFile), path, sizeof(path))) {
      sFound.icons = true;
      sFound.path = path;
    }
    if (sFound.folder && !sFound.icons) {
      PortRemakeCheck c;
      portRemakeMusicCheck(&c);
      sFound.packed = c.packed > 0;
    }
    std::printf("[remake icons] folder %s: %s\n", folder[0] != '\0' ? folder : "(none)",
                sFound.icons ? sFound.path.c_str() : "no icon set");
    std::fflush(stdout);
  }
  return sFound;
}

const char* foundText(const Found& f) {
  if (!f.folder) {
    return "No folder picked. Pick the folder you extracted from your own copy of the remake.";
  }
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return rtRemakeVersionMessage(); // (another release of the remake: nothing of it is read)
  }
  if (f.icons) {
    return "The remake's icons are there.";
  }
  if (f.packed) {
    return "That folder has packed game files, which Paper Cut never opens. Pick the folder already extracted "
           "from your copy.";
  }
  return "The remake's icons aren't in that folder. Pick the extracted folder that has ui/icon in it.";
}

bool readRemakeFile(const std::string& path, std::vector<uint8_t>& out) {
  FILE* f = portRemakeOpenRead(path.c_str());
  if (f == nullptr) {
    return false;
  }
  std::vector<uint8_t> raw;
  uint8_t buf[1 << 16];
  size_t n;
  while ((n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
    raw.insert(raw.end(), buf, buf + n);
    if (raw.size() > (256u << 20)) {
      break;
    }
  }
  std::fclose(f);
  if (raw.size() >= 4 && raw[0] == 0x28 && raw[1] == 0xB5 && raw[2] == 0x2F && raw[3] == 0xFD) {
    return rtex::unzstd(raw.data(), raw.size(), out);
  }
  out = std::move(raw);
  return !out.empty();
}

// ---------------------------------------------------------------- the job

// kCollect: the disc's files being read on the main thread (while the game runs, one a frame), then kRun
enum Phase { kIdle, kRun, kDone, kFailed, kCancelled, kCollect };
struct Job {
  std::atomic<int> phase{kIdle};
  std::atomic<int> done{0}, total{0};
  std::atomic<bool> stop{false};
  std::atomic<int> finished{0}; // one more each run that ended (the ready state looked at again)
  std::thread worker;
  rtex::IconSetResult result;
  std::string note;    // English, for portTr (one %s: noteArg)
  std::string noteArg;
  std::string failedFor; // the folder (and disc) a failed run had: not tried again by itself for the same
  std::vector<std::vector<uint8_t>> tpls; // kCollect: the disc's files read so far (rtex::kDiscFiles' order)
  ~Job() {
    stop = true;
    if (worker.joinable()) {
      worker.join();
    }
  }
};
Job sJob;

// The set is ready when its run ended whole: ready.txt (the folder it was made from) is written last, making.txt
// first, so a run that stopped part way (closed, crashed) is made again. A set made before the sets prepared
// themselves (a manifest, neither file) is taken as it is.
std::string readyPath() { return setDir() + "/ready.txt"; }
std::string makingPath() { return setDir() + "/making.txt"; }

std::string trimmed(std::string s) {
  while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == ' ')) {
    s.pop_back();
  }
  return s;
}

bool setReady() {
  static int sState = -1;
  static std::string sFor = "\x01";
  static int sGen = -1;
  const char* folder = portRemakeMusicFolder();
  if (sState >= 0 && sFor == folder && sGen == sJob.finished) {
    return sState != 0;
  }
  sFor = folder;
  sGen = sJob.finished;
  std::error_code ec;
  const std::string made = portfile::readFile(readyPath());
  if (!made.empty()) {
    // (made from another folder: made again from this one; the same folder moved with the app's container on a
    // phone's update is the same: portRemakeSameFolder, its new path kept)
    sState = portRemakeSameFolder(trimmed(made).c_str(), folder) ? 1 : 0;
    if (sState != 0 && trimmed(made) != folder) {
      portfile::writeAll(readyPath(), folder, std::strlen(folder));
    }
  } else if (folder[0] != '\0' && setMade() && !fs::exists(u8path(makingPath()), ec)) {
    portfile::writeAll(readyPath(), folder, std::strlen(folder));
    sState = 1;
  } else {
    sState = 0;
  }
  return sState != 0;
}

// what a failed run is kept for: the folder, and whether the game's disc was open (one that failed in the launcher
// is tried again once the game runs)
std::string failKey() {
  return std::string(portRemakeMusicFolder()) + (rmauto::gameDisc() ? "|game" : "|launcher");
}

// the other table versions' sets (made by an older Paper Cut): no longer read
void dropOldVersions() {
  std::error_code ec;
  const fs::path root = u8path(userPath() + "/textures/" PORT_REMAKE_FOLDER);
  const std::string keep = "-t" + std::to_string(rtex::kIconTableVersion);
  for (fs::directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    const auto& e = *it;
    const std::string name = e.path().filename().string();
    if ((name.rfind("icons-t", 0) == 0 || name.rfind("tattle-t", 0) == 0) &&
        name.substr(name.find("-t")) != keep && e.is_directory(ec)) {
      fs::remove_all(e.path(), ec);
      std::printf("[remake icons] an older version's set removed: %s\n", name.c_str());
    }
  }
}

void joinWorker() {
  if (sJob.worker.joinable()) {
    sJob.worker.join();
  }
}

void fail(const char* note, const std::string& arg = {}) {
  sJob.note = note;
  sJob.noteArg = arg;
  sJob.failedFor = failKey();
  sJob.phase = kFailed;
  sJob.finished++;
  char text[512];
  if (std::strstr(note, "%s")) {
    std::snprintf(text, sizeof(text), note, arg.c_str()); // (the note's %s is its argument, as the page shows it)
  } else {
    std::snprintf(text, sizeof(text), "%s %s", note, arg.c_str());
  }
  std::printf("[remake icons] %s\n", text);
  std::fflush(stdout);
}

// the disc's picture files the table uses (rtex::kDiscFiles; the first, icon.tpl, must be read)
bool readDiscIcons(std::vector<std::vector<uint8_t>>& out) {
  const std::string disc = discPath();
  if (disc.empty()) {
    return false;
  }
  portHdDiscYield(); // (HD textures' disc read, if one is under way, stops with its own note)
  if (!aurora_dvd_open(disc.c_str())) {
    return false;
  }
  for (const char* name : rtex::kDiscFiles) {
    DVDFileInfo info;
    std::vector<uint8_t> bytes;
    if (DVDOpen(name, &info)) {
      bytes.assign((info.length + 31) & ~31u, 0);
      if (DVDReadPrio(&info, bytes.data(), s32(bytes.size()), 0, 2) >= 0) {
        bytes.resize(info.length);
      } else {
        bytes.clear();
      }
      DVDClose(&info);
    }
    out.push_back(std::move(bytes));
  }
  aurora_dvd_close();
  return !out.empty() && !out[0].empty();
}

// the remake files the set reads (the table's files and the Tattle pictures), each found in the folder now, on
// the main thread: the folder can be a content URI on Android
std::unordered_map<std::string, std::string> remakePaths() {
  std::unordered_map<std::string, std::string> out;
  std::vector<std::string> rel = {rtex::kIconFile, rtex::kTattleFile};
  int count = 0;
  const rtex::IconRow* rows = rtex::iconTable(count);
  for (int i = 0; i < count; i++) {
    if (rows[i].file != nullptr) {
      rel.emplace_back(rows[i].file);
    }
  }
  for (const std::string& r : rel) {
    char path[1400];
    const std::string name = rtex::uiName(r);
    if (out.find(name) == out.end() && portRemakeFolderFile(name.c_str(), path, sizeof(path))) {
      out.emplace(name, path);
    }
  }
  return out;
}

// the worker, once the disc's files are read (main thread): the remake's files found, the set's folders cleared
// (never while the game has them registered: remake_art_auto.cpp lets go of them first), making.txt, the thread
void launchJob() {
  std::vector<std::vector<uint8_t>> tpls = std::move(sJob.tpls);
  sJob.tpls.clear();
  if (tpls.empty() || tpls[0].empty()) {
    fail("Couldn't read your disc's icons.");
    return;
  }
  auto paths = remakePaths();
  const std::string dir = setDir();
  std::error_code ec;
  fs::remove_all(u8path(dir), ec);
  fs::remove_all(u8path(tattleDir()), ec);
  fs::create_directories(u8path(dir), ec);
  const fs::space_info space = fs::space(u8path(dir), ec);
  if (!ec && space.available < (128u << 20)) {
    fail("Not enough free space: about %s GB needed.", "0.2");
    return;
  }
  portfile::writeAll(makingPath(), "making\n", 7);
  bool dds = false;
  if (!kPhone) {
    if (const wgpu::Device device = aurora::gfx::device()) {
      dds = device.HasFeature(wgpu::FeatureName::TextureCompressionBC);
    }
  }
  sJob.stop = false;
  sJob.done = 0;
  int rows = 0, tattleRows = 0;
  rtex::iconTable(rows);
  rtex::tattleTable(tattleRows);
  sJob.total = rows + tattleRows;
  const std::string folder = portRemakeMusicFolder();
  const std::string key = failKey();
  sJob.phase = kRun;
  std::printf("[remake icons] making %d icons and %d Tattle pictures into %s (%s, %s)\n", rows, tattleRows,
              dir.c_str(), dds ? "bc7" : "png", rmauto::gameDisc() ? "while the game runs" : "in the launcher");
  std::fflush(stdout);
  sJob.worker = std::thread([tpls = std::move(tpls), paths = std::move(paths), dir, dds, rows, folder, key] {
    rmauto::workerStart();
    const rtex::RemakeReader read = [&paths](const std::string& rel, std::vector<uint8_t>& out) {
      const auto p = paths.find(rtex::uiName(rel));
      return p != paths.end() && readRemakeFile(p->second, out);
    };
    try {
      sJob.result = rtex::makeIconSet(tpls, read, dir, dds, [](int done, int) {
        sJob.done = done;
        rmauto::workerBreath();
        return !sJob.stop.load();
      });
      if (!sJob.stop) {
        // the Tattle pictures (ASTC: the slow part on a phone, about a second each)
        const rtex::IconSetResult t = rtex::makeTattleSet(read, tattleDir(), [rows](int done, int) {
          sJob.done = rows + done;
          rmauto::workerBreath();
          return !sJob.stop.load();
        });
        std::printf("[remake icons] Tattle pictures: %d made, %d missing, %d failed%s%s\n", t.made, t.missing,
                    t.failed, t.error.empty() ? "" : ": ", t.error.c_str());
      }
    } catch (const std::exception& e) {
      // (a damaged or unexpected file of the player's folder: this set fails, said so; never the game's end)
      sJob.result = rtex::IconSetResult{};
      sJob.result.error = std::string("a file couldn't be read: ") + e.what();
    }
    const std::string readme =
        "These icons were made on this device from your own copy of the remake, for your own use only.\n"
        "Please don't share them: they are Nintendo's art. Delete this folder to remove them.\n";
    portfile::writeAll(userPath() + "/textures/" PORT_REMAKE_FOLDER "/README.txt", readme.data(), readme.size());
    std::printf("[remake icons] %d made, %d not in the remake's set, %d not on this disc, %d failed%s%s\n",
                sJob.result.made, sJob.result.missing, sJob.result.notOnDisc, sJob.result.failed,
                sJob.result.error.empty() ? "" : ": ", sJob.result.error.c_str());
    const int phase = sJob.stop ? kCancelled : sJob.result.made > 0 ? kDone : kFailed;
    if (phase == kDone) {
      // the set whole: ready.txt last, then the older versions' sets go
      std::error_code ec2;
      portfile::writeAll(dir + "/ready.txt", folder.data(), folder.size());
      fs::remove(u8path(dir + "/making.txt"), ec2);
      dropOldVersions();
    } else if (phase == kFailed) {
      sJob.note = "Couldn't make the remake's icons from that folder.";
      sJob.noteArg.clear();
      sJob.failedFor = key;
    }
    std::fflush(stdout);
    sJob.phase = phase;
    sJob.finished++;
    portRemakePrepareEnded();
  });
}

// a run started (remake_art_auto.cpp, or Rebuild): in the launcher the disc is opened and read at once, as before;
// while the game runs its open disc is read a file a frame (collectStep), then the worker starts
void startJob() {
  if (sJob.phase == kRun || sJob.phase == kCollect) {
    return;
  }
  joinWorker();
  sJob.note.clear();
  sJob.noteArg.clear();
  sJob.failedFor.clear();
  sFoundFor = "\x01"; // (looked at again: files added since)
  const Found& f = found();
  if (!f.icons || rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    fail(foundText(f));
    return;
  }
  sJob.tpls.clear();
  if (rmauto::gameDisc()) {
    sJob.phase = kCollect;
    return;
  }
  if (discPath().empty()) {
    fail("Choose your disc in the launcher's Library first.");
    return;
  }
  if (!readDiscIcons(sJob.tpls)) {
    sJob.tpls.clear();
    fail("Couldn't read your disc's icons.");
    return;
  }
  launchJob();
}

// each frame (main thread): a disc file read while collecting in the game, the worker joined once it ended
void collectStep() {
  const int phase = sJob.phase;
  if (phase == kCollect) {
    const size_t at = sJob.tpls.size();
    constexpr size_t kFiles = sizeof(rtex::kDiscFiles) / sizeof(rtex::kDiscFiles[0]);
    if (at < kFiles) {
      std::vector<uint8_t> bytes;
      rmauto::readOpenDiscFile(rtex::kDiscFiles[at], bytes);
      sJob.tpls.push_back(std::move(bytes));
    } else {
      launchJob();
    }
  } else if (phase != kRun && phase != kIdle) {
    joinWorker();
  }
}

void stopJob() {
  if (sJob.phase == kRun) {
    sJob.stop = true;
  }
  if (sJob.phase == kCollect) {
    sJob.tpls.clear();
    sJob.phase = kCancelled;
  }
  joinWorker();
}

// ---------------------------------------------------------------- the set in the game


// ---------------------------------------------------------------- the page

// the Remake look row's panel: what the folder has and how far the set is (it makes itself: no Prepare; Rebuild,
// for troubleshooting, is under the windows' lines, remake_art_auto.cpp)
void below(int inGame) {
  if (sOn == nullptr || *sOn == 0) {
    return;
  }
  const Found& f = found();
  const int phase = sJob.phase;
  if (!inGame && phase != kRun && phase != kCollect) {
    portRemakeFolderPicker("icons");
  }
  ImGui::TextWrapped("%s", portTr(foundText(f)));
  if (phase == kRun || phase == kCollect) {
    const int total = std::max(1, sJob.total.load());
    ImGui::TextWrapped(portTr("Getting the remake's art ready: %d%%"), sJob.done.load() * 100 / total);
  } else if (setReady()) {
    ImGui::Text(portTr("Ready: %d icons."), countMade());
  } else if (phase == kFailed && !sJob.note.empty()) {
    ImGui::TextWrapped(portTr(sJob.note.c_str()), sJob.noteArg.c_str());
  }
}


// the parts (on by default: they matter once the icons are on). No rows of their own since 0.6.0's one Remake look
// switch (remake_look.cpp), which holds them all at its value; tests still set them one by one
int* sHud;
int* sBattle;
int* sTattle;
int* sIconSet; // the item and badge icons themselves (Remake menus' Icons; the HUD's can be on without them)

const bool sAdded = [] {
  sOn = portSettingsDeclare("texture_remake_icons", 0, 0, 1);
  sHud = portSettingsDeclare("texture_remake_hud", 1, 0, 1);
  sBattle = portSettingsDeclare("texture_remake_battle", 1, 0, 1);
  sTattle = portSettingsDeclare("texture_remake_tattle", 1, 0, 1);
  sIconSet = portSettingsDeclare("texture_remake_icon_set", 1, 0, 1);
  return true;
}();

std::vector<aurora::texture::ReplacementGroup> sGroups;

bool on(const int* s) {
  return portLabOn(kLab) && sOn != nullptr && *sOn != 0 && s != nullptr && *s != 0 && !portRemakeLookHeld();
}

// ---------------------------------------------------------------- the Tattle pictures in the game

struct TattlePic {
  int w = 0, h = 0;
  std::vector<uint8_t> tiles; // GX RGBA8 tiles
};
std::unordered_map<int, TattlePic> sPics; // by enemy kind (an empty one: none made)

// a PNG as GX RGBA8 tiles (p left empty when it can't be read)
void loadTiles(const std::string& path, TattlePic& p) {
  const std::string text = portfile::readFile(path);
  hd::Image img;
  if (text.empty() || !hd::decodeFile(std::vector<uint8_t>(text.begin(), text.end()), img) || img.w <= 0) {
    return;
  }
  p.w = img.w;
  p.h = img.h;
  const int tw = (img.w + 3) / 4, th = (img.h + 3) / 4;
  p.tiles.assign(size_t(tw) * size_t(th) * 64, 0);
  for (int ty = 0; ty < th; ty++) {
    for (int tx = 0; tx < tw; tx++) {
      uint8_t* tile = p.tiles.data() + (size_t(ty) * size_t(tw) + size_t(tx)) * 64;
      for (int k = 0; k < 16; k++) {
        const int x = tx * 4 + (k & 3), y = ty * 4 + (k >> 2);
        if (x < img.w && y < img.h) {
          const uint8_t* s = img.at(x, y);
          tile[k * 2] = s[3];
          tile[k * 2 + 1] = s[0];
          tile[32 + k * 2] = s[1];
          tile[32 + k * 2 + 1] = s[2];
        }
      }
    }
  }
}

const TattlePic& tattlePic(int kind) {
  if (const auto it = sPics.find(kind); it != sPics.end()) {
    return it->second;
  }
  if (sPics.size() > 48) { // (a long look through the log: what was loaded goes, the card's own is loaded again)
    sPics.clear();
  }
  TattlePic& p = sPics[kind];
  loadTiles(tattleDir() + "/" + std::to_string(kind) + ".png", p);
  return p;
}

// the per-item picks' pictures (portRemakeIconPickTex), by pick, loaded when first drawn
std::unordered_map<int, TattlePic> sPickPics;

std::string pickPath(int i) { return setDir() + "/picks/" + std::to_string(i) + ".png"; }

} // namespace

extern "C" int portRemakeTattleCapture(int kind, unsigned tw, unsigned th) {
  if (!on(sTattle) || tw == 0 || th == 0) {
    return 0;
  }
  const TattlePic& p = tattlePic(kind);
  if (p.tiles.empty()) {
    return 0;
  }
  // framed as the card frames a model (win_log.c's capture): centred, the larger way filling about 55% of the picture
  // (the game's models keep that margin inside the card's frame; at 80% wings and feet ran into it)
  const float s = 0.55f * std::min(float(tw) / float(p.w), float(th) / float(p.h));
  const float rw = float(p.w) * s, rh = float(p.h) * s, rx = (float(tw) - rw) * 0.5f, ry = (float(th) - rh) * 0.5f;
  // an orthographic view of the capture's viewport, y down
  float proj[4][4] = {};
  proj[0][0] = 2.f / float(tw);
  proj[0][3] = -1.f;
  proj[1][1] = -2.f / float(th);
  proj[1][3] = 1.f;
  proj[2][2] = -0.5f;
  proj[2][3] = -1.f;
  proj[3][3] = 1.f;
  GXSetProjection(proj, GX_ORTHOGRAPHIC);
  float ident[3][4] = {{1.f, 0.f, 0.f, 0.f}, {0.f, 1.f, 0.f, 0.f}, {0.f, 0.f, 1.f, 0.f}};
  GXLoadPosMtxImm(ident, GX_PNMTX0);
  GXSetCurrentMtx(GX_PNMTX0);
  GXTexObj obj;
  GXInitTexObj(&obj, const_cast<uint8_t*>(p.tiles.data()), u16(p.w), u16(p.h), GX_TF_RGBA8, GX_CLAMP, GX_CLAMP,
               GX_FALSE);
  GXInitTexObjLOD(&obj, GX_LINEAR, GX_LINEAR, 0.0f, 0.0f, 0.0f, GX_FALSE, GX_FALSE, GX_ANISO_1);
  GXLoadTexObj(&obj, GX_TEXMAP0);
  GXSetNumChans(0);
  GXSetNumTexGens(1);
  GXSetTexCoordGen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, GX_FALSE, GX_PTIDENTITY);
  GXSetNumIndStages(0);
  GXSetNumTevStages(1);
  GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR_NULL);
  GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
  GXSetTevSwapMode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP0);
  GXSetBlendMode(GX_BM_NONE, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR); // (straight colour and alpha, as the card reads)
  GXSetColorUpdate(GX_TRUE);
  GXSetAlphaUpdate(GX_TRUE);
  GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
  GXSetZMode(GX_FALSE, GX_ALWAYS, GX_FALSE);
  GXSetCullMode(GX_CULL_NONE);
  GXSetFog(GX_FOG_NONE, 0.0f, 0.0f, 0.0f, 0.0f, GXColor{0xFF, 0xFF, 0xFF, 0xFF});
  GXClearVtxDesc();
  GXSetVtxDesc(GX_VA_POS, GX_DIRECT);
  GXSetVtxDesc(GX_VA_TEX0, GX_DIRECT);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
  GXSetVtxAttrFmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_F32, 0);
  // the whole viewport, so what is outside the picture is cleared to transparent (its edge is: a margin was kept)
  const float W = float(tw), H = float(th);
  auto u = [&](float x) { return (x - rx) / rw; };
  auto v = [&](float y) { return (y - ry) / rh; };
  GXBegin(GX_QUADS, GX_VTXFMT0, 4);
  GXPosition3f32(0.f, 0.f, -1.f);
  GXTexCoord2f32(u(0.f), v(0.f));
  GXPosition3f32(W, 0.f, -1.f);
  GXTexCoord2f32(u(W), v(0.f));
  GXPosition3f32(W, H, -1.f);
  GXTexCoord2f32(u(W), v(H));
  GXPosition3f32(0.f, H, -1.f);
  GXTexCoord2f32(u(0.f), v(H));
  GXEnd();
  return 1;
}

extern "C" void portRemakePrepareEnded(void) {
  static std::atomic<int> sEnded{0};
  const char* e = std::getenv("TTYD_REMAKE_PREPARE");
  if (++sEnded >= 2 && e != nullptr && std::strcmp(e, "exit") == 0) {
    // the scripts read once here, so a run that starts from this folder has their cache (the user folder's
    // remake_script_rooms.tsv, ~1 s) and not the first boot's read, which a fast run is over before
    portRemakeScriptWait();
    std::printf("[remake] both sets prepared: TTYD_REMAKE_PREPARE=exit ends the launcher\n");
    std::fflush(stdout);
    std::fflush(stderr);
    portMemGuardQuit(); // (the memory guard's record and the run's peak: a clean end)
    std::_Exit(0);
  }
}

// the sets wanted at the last registration (portRemakeIconsRegister), whether the live remake toggle holds them off
// or not: what a flip registers again (port/include/port/remake_toggle.h)
static bool sChosen = false;

static void registerSets() {
  for (auto& g : sGroups) {
    aurora::texture::unregister_replacements(g);
  }
  sGroups.clear();
  sPics.clear();
  sPickPics.clear();
  // the per-item picks (port/include/port/remake_icons.h): on with the items part, each whose picture was made
  int picks = 0;
  const rtex::ItemPickRow* pickRows = rtex::itemPicks(picks);
  std::vector<const char*> pickItems;
  unsigned pickOn = 0;
  for (int i = 0; i < picks && i < PORT_ICON_REMAKE_PICK_COUNT; i++) {
    std::error_code ec;
    pickItems.push_back(pickRows[i].item);
    if (sChosen && !portRemakeLookHeld() && on(sIconSet) && fs::exists(u8path(pickPath(i)), ec)) {
      pickOn |= 1u << i;
    }
  }
  portRemakeIconPicksApply(pickItems.data(), int(pickItems.size()), pickOn);
  if (!sChosen || portRemakeLookHeld()) {
    return;
  }
  // below the player's own packs (0) and mods; registered after HD textures at the same priority, so above them
  const int* parts[rtex::kCatCount] = {sIconSet, sHud, sBattle};
  for (int c = 0; c < rtex::kCatCount; c++) {
    if (on(parts[c])) {
      const std::string dir = setDir() + "/" + rtex::catFolder(c);
      sGroups.push_back(aurora::texture::load_replacement_directory(u8path(dir), {.priority = -1, .mipsFromBase = true}));
      std::printf("[remake icons] set registered: %s\n", dir.c_str());
    }
  }
  std::fflush(stdout);
}

// what the game would register now: the row on and the set whole, no run making it
static bool wanted() {
  const int phase = sJob.phase;
  return portLabOn(kLab) && sOn != nullptr && *sOn != 0 && phase != kRun && phase != kCollect && setReady();
}

extern "C" void portRemakeIconsRegister(void) {
  // the game's disc is open from here on: a run under way goes on (remake_art_auto.cpp registers the set once it
  // is whole, at a quiet frame); one not started yet reads the game's open disc
  rmauto::gameDisc() = true;
  sChosen = wanted() && !portRemakeArtBusy();
  registerSets();
}

// again after the switch changed or the live toggle flipped: chosen by the setting now (remake_ui.cpp's the same),
// with the set whole and nothing of the 2D art being made (remake_art_auto.cpp: both sets arrive together)
extern "C" void portRemakeIconsAgain(void) {
  sChosen = wanted() && !portRemakeArtBusy();
  registerSets();
}

extern "C" const void* portRemakeIconPickTex(unsigned iconId, int* w, int* h) {
  const unsigned i = iconId - PORT_ICON_REMAKE_PICK_BASE;
  if (iconId < PORT_ICON_REMAKE_PICK_BASE || i >= PORT_ICON_REMAKE_PICK_COUNT || w == nullptr || h == nullptr ||
      !sChosen || portRemakeLookHeld() || !on(sOn)) {
    return nullptr;
  }
  auto it = sPickPics.find(int(i));
  if (it == sPickPics.end()) {
    it = sPickPics.emplace(int(i), TattlePic{}).first;
    loadTiles(pickPath(int(i)), it->second);
  }
  if (it->second.tiles.empty()) {
    return nullptr;
  }
  *w = it->second.w;
  *h = it->second.h;
  return it->second.tiles.data();
}

// Your games (your_games.cpp) and remake_art_auto.cpp: the set's state. NOT_MADE: to be made (the run starts by
// itself); FAILED: the last run for this folder failed, not tried again by itself until the folder (or the disc:
// the game started) changes
extern "C" int portRemakeIconsPrepState(int* done, int* total) {
  const int phase = sJob.phase;
  if (phase != kRun && phase != kIdle && phase != kCollect) {
    joinWorker(); // (the worker has ended)
  }
  int rows = 0, tattleRows = 0;
  rtex::iconTable(rows);
  rtex::tattleTable(tattleRows);
  const bool running = phase == kRun || phase == kCollect;
  if (done != nullptr) {
    *done = running ? sJob.done.load() : 0;
  }
  if (total != nullptr) {
    *total = rows + tattleRows;
  }
  if (running) {
    return PORT_REMAKE_PREP_RUNNING;
  }
  if (setReady()) {
    return PORT_REMAKE_PREP_READY;
  }
  if (phase == kFailed && !sJob.note.empty() && sJob.failedFor == failKey()) {
    return PORT_REMAKE_PREP_FAILED;
  }
  if (!found().icons || rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return PORT_REMAKE_PREP_NO_FILES;
  }
  // (in the launcher with no disc chosen yet: nothing to make it from until the game starts)
  return rmauto::gameDisc() || !discPath().empty() ? PORT_REMAKE_PREP_NOT_MADE : PORT_REMAKE_PREP_NO_FILES;
}

extern "C" int portRemakeIconsMade(void) {
  return setReady() ? countMade() : 0;
}

extern "C" void portRemakeIconsPrepNote(char* out, size_t size) {
  std::snprintf(out, size, portTr(sJob.note.empty() ? foundText(found()) : sJob.note.c_str()), sJob.noteArg.c_str());
}

// a run started (remake_art_auto.cpp: never while the game has the set registered)
extern "C" void portRemakeIconsPrepare(void) {
  startJob();
}

extern "C" void portRemakeIconsPrepCancel(void) {
  stopJob();
}

// each frame (remake_art_auto.cpp): a disc file read while the game runs, an ended worker joined
extern "C" void portRemakeIconsStep(void) {
  collectStep();
}

// Rebuild (troubleshooting): the set no longer ready, made again (remake_art_auto.cpp lets the game go of it first)
extern "C" void portRemakeIconsForget(void) {
  stopJob();
  std::error_code ec;
  fs::remove(u8path(readyPath()), ec);
  fs::remove(u8path(setDir() + "/manifest.txt"), ec); // (so it isn't taken as a set made before)
  sJob.phase = kIdle;
  sJob.note.clear();
  sJob.failedFor.clear();
  sJob.finished++;
}

extern "C" int portRemakeIconsChosen(void) { return sChosen ? 1 : 0; }

// what portRemakeIconsChoose would choose now
extern "C" int portRemakeIconsWanted(void) { return wanted() ? 1 : 0; }

// the set chosen or let go for the game (registered by the caller: portModsRemakeTexturesAgain, at a quiet frame)
extern "C" void portRemakeIconsChoose(int want) {
  sChosen = want != 0 && wanted();
}

// the Remake look row's panel (remake_look.cpp): what the folder has, how far the set is
extern "C" void portRemakeIconsPanel(int inGame) {
  below(inGame);
}
