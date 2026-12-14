// Remake menus and windows (Experimental, with the "remake_icons" Lab; port/include/port/remake_icons.h,
// docs/REMAKE_ICONS.md): the game's speech balloons and window frames rebuilt from the Switch remake's own.
//
// Setting texture_remake_ui (Graphics, under Remake icons): Off or On; with it, the section under the row: what was
// found in the remake's folder (the link the remake's music and icons use) and Rebuild. The set makes itself
// (remake_art_auto.cpp) once a folder with the windows is linked, in the launcher or while the game runs: the disc's
// frame textures are read (a few files, on the main thread; in the game through its open disc, a file a frame),
// then a worker thread reads the remake's frames from the player's folder and rebuilds each of the game's pieces by
// the table's recipe (port/settings/hd/remake_ui_table.inc) into <user>/textures/_remake/ui-t<table>/. The set is
// registered next to the remake's icons (below the player's packs and mods, above HD textures) at game start, or
// once made, at a quiet frame. The folder is the player's: no export, no upload.
#include "../hd/hd_core.h"
#include "../hd/remake_tex.h"
#include "../hd/remake_ui.h"
#include "../file_util.h"
#include "remake_art_auto.h"

#include <dolphin/dvd.h>
#include <dolphin/gx.h> // GXTexObj, for aurora/texture.hpp
#include <aurora/dvd.h>
#include <aurora/gfx.hpp>
#include <aurora/texture.hpp>

#include "port/hd_textures.h"
#include "port/labs.h"
#include "port/remake_elf.h"
#include "port/remake_icons.h"
#include "port/remake_music.h"
#include "port/remake_names.h" // the table's remake files are keys: found by their names (rtNameOf)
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
#include <map>
#include <string>
#include <thread>
#include <unordered_map>
#include <unordered_set>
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
  return userPath() + "/textures/" PORT_REMAKE_FOLDER "/ui-t" + std::to_string(rtex::kUiTableVersion);
}

bool setMade() {
  std::error_code ec;
  return fs::exists(u8path(setDir() + "/manifest.txt"), ec);
}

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

// whether the picked folder has the remake's windows (English, for portTr)
const char* foundText(bool folder, bool found) {
  if (!folder) {
    return "No folder picked. Pick the folder you extracted from your own copy of the remake.";
  }
  if (!found && rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return rtRemakeVersionMessage(); // (another release of the remake: nothing of it is read)
  }
  return found ? "The remake's windows are there."
               : "The remake's windows aren't in that folder. Pick the extracted folder that has ui/cmn in it.";
}
bool sFound = false;
std::string sFoundFor = "\x01";
bool found() {
  const char* folder = portRemakeMusicFolder();
  if (sFoundFor != folder) {
    const char* probe = rtNameOf(rtex::kUiProbeFile);
    char path[1400];
    sFound = folder[0] != '\0' && portRemakeFolderFile(probe, path, sizeof(path));
    // (kept for the folder once the probe's name is known: before the names are made it is looked for again)
    sFoundFor = rtNameHasKey(probe) ? std::string(1, '\x01') : std::string(folder);
  }
  return sFound && rtRemakeVersion() != RT_REMAKE_UNSUPPORTED;
}

// a file of the remake's folder, unpacked if it is Zstandard
bool readRemake(const std::string& rel, std::vector<uint8_t>& out) {
  char path[1400];
  if (!portRemakeFolderFile(rtex::uiName(rel).c_str(), path, sizeof(path))) {
    return false;
  }
  FILE* f = portRemakeOpenRead(path);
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

// the disc's files the table names, read now (the worker has no disc)
bool readDisc(std::map<std::string, std::vector<uint8_t>>& out) {
  const std::string disc = discPath();
  if (disc.empty()) {
    return false;
  }
  portHdDiscYield();
  if (!aurora_dvd_open(disc.c_str())) {
    return false;
  }
  for (const std::string& path : rtex::uiDiscFiles()) {
    DVDFileInfo info;
    if (DVDOpen(("/" + path).c_str(), &info)) {
      std::vector<uint8_t> bytes((info.length + 31) & ~31u, 0);
      if (DVDReadPrio(&info, bytes.data(), s32(bytes.size()), 0, 2) >= 0) {
        bytes.resize(info.length);
        out.emplace(path, std::move(bytes));
      }
      DVDClose(&info);
    }
  }
  aurora_dvd_close();
  return !out.empty();
}

// kCollect: the disc's files being read on the main thread (while the game runs, one a frame), then kRun
enum Phase { kIdle, kRun, kDone, kFailed, kCancelled, kCollect };
struct Job {
  std::atomic<int> phase{kIdle};
  std::atomic<int> done{0}, total{0};
  std::atomic<bool> stop{false};
  std::atomic<int> finished{0}; // one more each run that ended (the ready state looked at again)
  std::thread worker;
  rtex::UiSetResult result;
  std::string note;      // English, for portTr
  std::string failedFor; // the folder (and disc) a failed run had: not tried again by itself for the same
  std::map<std::string, std::vector<uint8_t>> disc; // kCollect: the disc's files read so far
  std::vector<std::string> discTodo;                // kCollect: the files still to read
  ~Job() {
    stop = true;
    if (worker.joinable()) {
      worker.join();
    }
  }
};
Job sJob;

// ready.txt (the folder it was made from) written last, making.txt first, as remake_icons.cpp's: a run that stopped
// part way is made again; a set made before the sets prepared themselves (a manifest, neither file) is taken as is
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

std::string failKey() {
  return std::string(portRemakeMusicFolder()) + (rmauto::gameDisc() ? "|game" : "|launcher");
}

// the other table versions' sets (made by an older Paper Cut): no longer read
void dropOldVersions() {
  std::error_code ec;
  const fs::path root = u8path(userPath() + "/textures/" PORT_REMAKE_FOLDER);
  const std::string keep = "ui-t" + std::to_string(rtex::kUiTableVersion);
  for (fs::directory_iterator it(root, ec), end; !ec && it != end; it.increment(ec)) {
    const auto& e = *it;
    const std::string name = e.path().filename().string();
    if (name.rfind("ui-t", 0) == 0 && name != keep && e.is_directory(ec)) {
      fs::remove_all(e.path(), ec);
      std::printf("[remake ui] an older version's set removed: %s\n", name.c_str());
    }
  }
}

void joinWorker() {
  if (sJob.worker.joinable()) {
    sJob.worker.join();
  }
}

void fail(const char* note) {
  sJob.note = note;
  sJob.failedFor = failKey();
  sJob.phase = kFailed;
  sJob.finished++;
  std::printf("[remake ui] %s\n", note);
  std::fflush(stdout);
}

// the worker, once the disc's files are read (main thread): the set's folder cleared (never while the game has it
// registered: remake_art_auto.cpp lets go of it first), making.txt, the thread
void launchJob() {
  std::map<std::string, std::vector<uint8_t>> disc = std::move(sJob.disc);
  sJob.disc.clear();
  if (disc.empty()) {
    fail("Couldn't read your disc's windows.");
    return;
  }
  const std::string dir = setDir();
  std::error_code ec;
  fs::remove_all(u8path(dir), ec);
  fs::create_directories(u8path(dir), ec);
  const fs::space_info space = fs::space(u8path(dir), ec);
  if (!ec && space.available < (64u << 20)) {
    fail("Not enough free space: about 0.1 GB needed.");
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
  int rows = 0;
  int words = 0;
  rtex::uiTable(rows);
  rtex::uiWords(words); // (the lettering, made after the table's rows)
  rows += words;
  sJob.total = rows;
  const std::string folder = portRemakeMusicFolder();
  const std::string key = failKey();
  sJob.phase = kRun;
  std::printf("[remake ui] making %d rows into %s (%s, %s)\n", rows, dir.c_str(), dds ? "bc7" : "png",
              rmauto::gameDisc() ? "while the game runs" : "in the launcher");
  std::fflush(stdout);
  sJob.worker = std::thread([disc = std::move(disc), dir, dds, folder, key] {
    rmauto::workerStart();
    try {
      sJob.result = rtex::makeUiSet(
          [&disc](const std::string& path, std::vector<uint8_t>& out) {
            const auto it = disc.find(path);
            if (it == disc.end()) {
              return false;
            }
            out = it->second;
            return true;
          },
          readRemake, dir, dds,
          [](int done, int) {
            sJob.done = done;
            rmauto::workerBreath();
            return !sJob.stop.load();
          });
    } catch (const std::exception& e) {
      // (a damaged or unexpected file of the player's folder: this set fails, said so; never the game's end)
      sJob.result = rtex::UiSetResult{};
      sJob.result.error = std::string("a file couldn't be read: ") + e.what();
    }
    const std::string readme =
        "These pictures were made on this device from your own copy of the remake, for your own use only.\n"
        "Please don't share them: they are Nintendo's art. Delete this folder to remove them.\n";
    portfile::writeAll(userPath() + "/textures/" PORT_REMAKE_FOLDER "/README.txt", readme.data(), readme.size());
    std::printf("[remake ui] %d pieces made, %d rows not in the remake, %d not on this disc, %d failed%s%s\n",
                sJob.result.made, sJob.result.missing, sJob.result.notOnDisc, sJob.result.failed,
                sJob.result.error.empty() ? "" : ": ", sJob.result.error.c_str());
    const int phase = sJob.stop ? kCancelled : sJob.result.made > 0 ? kDone : kFailed;
    if (phase == kDone) {
      std::error_code ec2;
      portfile::writeAll(dir + "/ready.txt", folder.data(), folder.size());
      fs::remove(u8path(dir + "/making.txt"), ec2);
      dropOldVersions();
    } else if (phase == kFailed) {
      sJob.note = "Couldn't make the remake's windows from that folder.";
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
  sJob.failedFor.clear();
  sFoundFor = "\x01";
  if (!found()) {
    fail(foundText(portRemakeMusicFolder()[0] != '\0', false));
    return;
  }
  sJob.disc.clear();
  if (rmauto::gameDisc()) {
    sJob.discTodo = rtex::uiDiscFiles();
    sJob.phase = kCollect;
    return;
  }
  if (discPath().empty()) {
    fail("Choose your disc in the launcher's Library first.");
    return;
  }
  if (!readDisc(sJob.disc)) {
    sJob.disc.clear();
    fail("Couldn't read your disc's windows.");
    return;
  }
  launchJob();
}

// each frame (main thread): a disc file read while collecting in the game, an ended worker joined
void collectStep() {
  const int phase = sJob.phase;
  if (phase == kCollect) {
    if (!sJob.discTodo.empty()) {
      const std::string path = sJob.discTodo.back();
      sJob.discTodo.pop_back();
      std::vector<uint8_t> bytes;
      if (rmauto::readOpenDiscFile(("/" + path).c_str(), bytes)) {
        sJob.disc.emplace(path, std::move(bytes));
      }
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
    sJob.disc.clear();
    sJob.discTodo.clear();
    sJob.phase = kCancelled;
  }
  joinWorker();
}

aurora::texture::ReplacementGroup sGroup;
bool sRegistered = false;
// one more each time the set is registered again (turned on or off): pictures made from it are made again
int sGeneration = 0;
// the pieces the registered set has made (manifest "done"): a label's words are drawn only over a made piece
std::unordered_set<std::string> sMadeKeys;

// The Start menu's labels whose words were part of the game's picture (remake_ui_table.inc's kUiPlate rows over
// w/us/win.tpl): the word Paper Cut draws over the remake's blank tab, and its outline colour (the game's lettering's)
struct Label {
  const char* key;
  const char* word;  // English, for portTrGame
  unsigned dark;     // 0xRRGGBB
  const char* shown; // the English shown, where word carries a context the translations need (null: word)
};
const Label kLabels[] = {
    {"tex1_96x40_b3df1434fe52ff08_14", "Mario", 0x6A1410},
    {"tex1_96x40_011acce4477a53fa_14", "Party", 0x6E1A44},
    {"tex1_96x40_13791284567d3e4f_14", "Gear", 0x6A4A08},
    {"tex1_96x40_96c63e3626b229c8_14", "Badges", 0x1E5A12},
    {"tex1_96x40_c06dd935791ee4c1_14", "Journal", 0x0E2E6E},
    {"tex1_88x44_18c13d6d39990751_14", "Items", 0x6A4A08},
    {"tex1_88x44_fc94a0563c883aba_14", "Important Things", 0x6A4A08},
    {"tex1_128x40_ca0e2f343db091a5_14", "All Badges", 0x1E5A12},
    {"tex1_128x40_e2ee943c36d0c3bb_14", "Equipped Badges", 0x1E5A12},
    {"tex1_224x32_d6bf422d28ab84d6_14", "Map", 0x0E2E6E},
    {"tex1_224x32_275e7ecd05ab6f7b_14", "Crystal Stars", 0x0E2E6E},
    {"tex1_224x32_01cd1a90e6bc7d8b_14", "Badges", 0x0E2E6E},
    {"tex1_224x32_2b5c7b8c8d0058b6_14", "Recipes", 0x0E2E6E},
    {"tex1_224x32_c0722c9cf0149177_14", "Tattle Log", 0x0E2E6E},
    {"tex1_104x40_be124cc2ddea0e56_14", "ABC", 0x2A2260},
    {"tex1_104x40_874c0d7268f55ff3_14", "BP Needed", 0x2A2260},
    {"tex1_104x40_b27f73715e362b97_14", "Types (sort)", 0x2A2260, "Types"},
    {"tex1_104x40_9c311961974c172c_14", "Number (sort)", 0x2A2260, "Number"},
    {"tex1_104x40_85c3ed71363d89aa_14", "Place (sort)", 0x2A2260, "Place"},
    // the file select's (w/us/name.tpl) and the name entry's
    {"tex1_160x32_3d6de6c1ddf18254_14", "Erase Data", 0x48205E},
    {"tex1_160x32_e80fef6630613c7c_14", "Copy Data", 0x48205E},
    {"tex1_160x32_6ab65cffc418c014_14", "Back", 0x48205E},
    {"tex1_240x32_ba5da0027325a80e_14", "Sound Settings", 0x0E4A52},
    {"tex1_240x32_a3306b41b956e08e_14", "Rumble Settings", 0x0E4A52},
    {"tex1_144x32_36f3c08b2558e417_14", "Mono", 0x3E4A0A},
    {"tex1_144x32_deb234447c037103_14", "Stereo", 0x3E4A0A},
    {"tex1_144x32_7d91fd843238a41a_14", "Surround", 0x3E4A0A},
    {"tex1_104x32_dc8b6aece84eb37c_14", "On (rumble)", 0x3E4A0A, "On"},
    {"tex1_104x32_9b7361ab5f56c7a3_14", "Off (rumble)", 0x3E4A0A, "Off"},
    {"tex1_88x32_54cc054821d01aa6_14", "Back", 0x6A4A08},
    {"tex1_88x32_0a64b4063e287e17_14", "Done", 0x6A4A08},
};
// a picture's label by where its texels are in memory (the menu's TPL stays loaded): -1 none
std::unordered_map<const void*, int> sLabelOf;

// the Remake look row's panel: what the folder has and how far the set is (it makes itself: no Prepare), then the
// one Rebuild for both sets, for troubleshooting (remake_art_auto.cpp)
void below(int inGame) {
  if (sOn == nullptr || *sOn == 0) {
    return;
  }
  const int phase = sJob.phase;
  if (!inGame && phase != kRun && phase != kCollect) {
    portRemakeFolderPicker("ui");
  }
  const bool has = found();
  ImGui::TextWrapped("%s", portTr(foundText(portRemakeMusicFolder()[0] != '\0', has)));
  if (phase == kRun || phase == kCollect) {
    const int total = std::max(1, sJob.total.load());
    ImGui::TextWrapped(portTr("Getting the remake's art ready: %d%%"), sJob.done.load() * 100 / total);
  } else if (setReady()) {
    ImGui::Text(portTr("Ready: %d window pieces."), countMade());
  } else if (phase == kFailed && !sJob.note.empty()) {
    ImGui::TextWrapped("%s", portTr(sJob.note.c_str()));
  }
  portRemakeArtRebuildPanel(inGame);
  ImGui::PushStyleColor(ImGuiCol_Text, ImGui::GetStyleColorVec4(ImGuiCol_TextDisabled));
  ImGui::TextWrapped("%s", portTr("Made on this device from your own copy of the remake: nothing is decrypted, "
                                  "downloaded or shared, and packed game files are never opened."));
  ImGui::PopStyleColor();
}

const bool sAdded = [] {
  // (no row of its own since 0.6.0's one Remake look switch, remake_look.cpp, which holds it at its value)
  sOn = portSettingsDeclare("texture_remake_ui", 0, 0, 1);
  return true;
}();

} // namespace

extern "C" int portRemakeUiGeneration(void) {
  return sGeneration;
}

// the set wanted at the last registration (portRemakeUiRegister), whether the live remake toggle holds it off or
// not: what a flip registers again (port/include/port/remake_toggle.h)
static bool sChosen = false;

extern "C" void portRemakeTitleWarm(void); // remake_title.cpp

// The screens the set changes by picture alone, each with its own switch (remake_ui_gc_keys.inc): with the switch
// set, its pictures are let go after the set registers (and left out of what the set made), so the game draws its own
static void keepGameLooks() {
  struct GcKey {
    const char* env;
    const char* key;
  };
  static const GcKey kGcKeys[] = {
#include "remake_ui_gc_keys.inc"
  };
  for (const GcKey& g : kGcKeys) {
    const char* e = std::getenv(g.env);
    if (e == nullptr || e[0] == 0 || (e[0] == '0' && e[1] == 0)) {
      continue;
    }
    sMadeKeys.erase(g.key);
    const auto want = aurora::texture::parse_replacement_filename(std::string(g.key) + ".png");
    if (!want) {
      continue;
    }
    auto& regs = sGroup.registrations;
    for (size_t i = 0; i < regs.size();) {
      const auto* k = std::get_if<aurora::texture::TextureSourceKey>(&regs[i].key);
      if (k != nullptr && k->textureHash == want->textureHash && k->width == want->width &&
          k->height == want->height && k->format == want->format) {
        aurora::texture::unregister_replacement(regs[i]);
        regs.erase(regs.begin() + static_cast<std::ptrdiff_t>(i));
      } else {
        i++;
      }
    }
  }
}

static void registerSet() {
  sGeneration++;
  if (sRegistered) {
    aurora::texture::unregister_replacements(sGroup);
    sGroup = {};
    sRegistered = false;
  }
  if (!sChosen || portRemakeLookHeld()) {
    return;
  }
  sGroup = aurora::texture::load_replacement_directory(u8path(setDir()), {.priority = -1, .mipsFromBase = true});
  sRegistered = true;
  sMadeKeys.clear();
  sLabelOf.clear();
  {
    const std::string text = portfile::readFile(setDir() + "/manifest.txt");
    size_t at = 0;
    while (at < text.size()) {
      size_t end = text.find('\n', at);
      if (end == std::string::npos) {
        end = text.size();
      }
      const std::string line = text.substr(at, end - at);
      const size_t sp = line.find(" done ");
      if (sp != std::string::npos) {
        sMadeKeys.insert(line.substr(0, sp));
      }
      at = end + 1;
    }
  }
  keepGameLooks();
  portRemakeTitleWarm(); // (the title's script read ahead of the title: remake_title.cpp)
  std::printf("[remake ui] set registered: %s\n", setDir().c_str());
  std::fflush(stdout);
}

// what the game would register now: the row on and the set whole, no run making it
static bool wanted() {
  const int phase = sJob.phase;
  return portLabOn(kLab) && sOn != nullptr && *sOn != 0 && phase != kRun && phase != kCollect && setReady();
}

extern "C" void portRemakeUiRegister(void) {
  // (a run under way goes on: remake_art_auto.cpp registers the set once it is whole, at a quiet frame)
  rmauto::gameDisc() = true;
  sChosen = wanted() && !portRemakeArtBusy();
  registerSet();
}

// again after the switch changed (Remake characters and menus, remake_look.cpp) or the live toggle flipped: chosen
// by the setting now, so a set turned off mid-session stops drawing everywhere (its own pictures, labels, the battle
// 2D: they read sRegistered) while the icons' set (remake_icons.cpp) goes too, and one turned on comes in; the icons
// alone going left these drawn over the GameCube's icons (on an iPhone: "doubling up on icons")
// (with the set whole and nothing of the 2D art being made: remake_art_auto.cpp, both sets arrive together)
extern "C" void portRemakeUiAgain(void) {
  sChosen = wanted() && !portRemakeArtBusy();
  registerSet();
}

// Your games (your_games.cpp) and remake_art_auto.cpp: the set's state (as portRemakeIconsPrepState's)
extern "C" int portRemakeUiPrepState(int* done, int* total) {
  const int phase = sJob.phase;
  if (phase != kRun && phase != kIdle && phase != kCollect) {
    joinWorker(); // (the worker has ended)
  }
  int rows = 0, words = 0;
  rtex::uiTable(rows);
  rtex::uiWords(words);
  const bool running = phase == kRun || phase == kCollect;
  if (done != nullptr) {
    *done = running ? sJob.done.load() : 0;
  }
  if (total != nullptr) {
    *total = rows + words;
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
  if (!found()) {
    return PORT_REMAKE_PREP_NO_FILES;
  }
  return rmauto::gameDisc() || !discPath().empty() ? PORT_REMAKE_PREP_NOT_MADE : PORT_REMAKE_PREP_NO_FILES;
}

extern "C" int portRemakeUiMade(void) {
  return setReady() ? countMade() : 0;
}

extern "C" void portRemakeUiPrepNote(char* out, size_t size) {
  std::snprintf(out, size, "%s",
                portTr(sJob.note.empty() ? foundText(portRemakeMusicFolder()[0] != '\0', found()) : sJob.note.c_str()));
}

// a run started (remake_art_auto.cpp: never while the game has the set registered)
extern "C" void portRemakeUiPrepare(void) {
  startJob();
}

extern "C" void portRemakeUiPrepCancel(void) {
  stopJob();
}

extern "C" void portRemakeUiStep(void) {
  collectStep();
}

// Rebuild (troubleshooting): the set no longer ready, made again
extern "C" void portRemakeUiForget(void) {
  stopJob();
  std::error_code ec;
  fs::remove(u8path(readyPath()), ec);
  fs::remove(u8path(setDir() + "/manifest.txt"), ec); // (so it isn't taken as a set made before)
  sJob.phase = kIdle;
  sJob.note.clear();
  sJob.failedFor.clear();
  sJob.finished++;
}

extern "C" int portRemakeUiChosen(void) { return sChosen ? 1 : 0; }

extern "C" int portRemakeUiWanted(void) { return wanted() ? 1 : 0; }

extern "C" void portRemakeUiChoose(int want) {
  sChosen = want != 0 && wanted();
}


extern "C" const char* portRemakeUiLabel(const void* texels, int w, int h, int format, unsigned* dark) {
  if (!sRegistered || texels == nullptr || w <= 0 || h <= 0) {
    return nullptr;
  }
  auto it = sLabelOf.find(texels);
  if (it == sLabelOf.end()) {
    int found = -1;
    const size_t bytes = hd::gxBaseSize(w, h, format);
    if (bytes != 0) {
      hd::Source src;
      src.w = w;
      src.h = h;
      src.format = format;
      src.hash = hd::hashTexels(static_cast<const uint8_t*>(texels), bytes);
      const std::string key = hd::keyName(src);
      for (int i = 0; i < int(sizeof(kLabels) / sizeof(kLabels[0])); i++) {
        if (key == kLabels[i].key && sMadeKeys.count(key) != 0) {
          found = i;
          break;
        }
      }
    }
    if (sLabelOf.size() > 512) {
      sLabelOf.clear(); // (a reloaded menu: its pictures moved)
    }
    it = sLabelOf.emplace(texels, found).first;
  }
  if (it->second < 0) {
    return nullptr;
  }
  if (dark != nullptr) {
    *dark = kLabels[it->second].dark;
  }
  const Label& l = kLabels[it->second];
  const char* t = portTrGame(l.word);
  return l.shown != nullptr && std::strcmp(t, l.word) == 0 ? l.shown : t;
}

extern "C" int portRemakeUiHas(const void* texels, int w, int h, int format) {
  if (!sRegistered || texels == nullptr || w <= 0 || h <= 0) {
    return 0;
  }
  // (by the picture's place in memory, as the labels: a texture's texels stay put while its file is loaded)
  static std::unordered_map<const void*, int> sHas;
  static int sHasGen = -1;
  if (sHasGen != portRemakeUiGeneration()) {
    sHas.clear();
    sHasGen = portRemakeUiGeneration();
  }
  auto it = sHas.find(texels);
  if (it == sHas.end()) {
    int has = 0;
    const size_t bytes = hd::gxBaseSize(w, h, format);
    if (bytes != 0) {
      hd::Source src;
      src.w = w;
      src.h = h;
      src.format = format;
      src.hash = hd::hashTexels(static_cast<const uint8_t*>(texels), bytes);
      has = sMadeKeys.count(hd::keyName(src)) != 0 ? 1 : 0;
    }
    if (sHas.size() > 256) {
      sHas.clear(); // (a reloaded file: its pictures moved)
    }
    it = sHas.emplace(texels, has).first;
  }
  return it->second;
}

extern "C" int portRemakeUiPicture(const void* texels, int w, int h, int format, unsigned char* rgba) {
  if (!sRegistered || texels == nullptr || rgba == nullptr || w <= 0 || h <= 0) {
    return 0;
  }
  const size_t bytes = hd::gxBaseSize(w, h, format);
  if (bytes == 0) {
    return 0;
  }
  hd::Source src;
  src.w = w;
  src.h = h;
  src.format = format;
  src.hash = hd::hashTexels(static_cast<const uint8_t*>(texels), bytes);
  return portRemakeUiOwn(hd::keyName(src).c_str(), w, h, rgba);
}

extern "C" int portRemakeUiHasNamed(const char* name) {
  return sRegistered && name != nullptr && sMadeKeys.count(name) != 0 ? 1 : 0;
}

extern "C" int portRemakeUiOwn(const char* name, int w, int h, unsigned char* rgba) {
  if (!sRegistered || name == nullptr || rgba == nullptr || w <= 0 || h <= 0) {
    return 0;
  }
  const std::string key = name;
  if (sMadeKeys.count(key) == 0) {
    return 0;
  }
  hd::Image made;
  for (const char* ext : {".dds", ".png"}) {
    const std::string file = portfile::readFile(setDir() + "/" + key + ext);
    if (!file.empty() && hd::decodeFile(std::vector<uint8_t>(file.begin(), file.end()), made)) {
      break;
    }
    made = {};
  }
  if (made.w < w || made.h < h) {
    return 0;
  }
  // down to the game's size: each texel the mean of its made block (made at kUiScale: whole blocks)
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      const int x0 = x * made.w / w, x1 = std::max(x0 + 1, (x + 1) * made.w / w);
      const int y0 = y * made.h / h, y1 = std::max(y0 + 1, (y + 1) * made.h / h);
      unsigned sum[4] = {0, 0, 0, 0}, n = 0;
      for (int yy = y0; yy < y1; yy++) {
        for (int xx = x0; xx < x1; xx++, n++) {
          const uint8_t* p = made.at(xx, yy);
          // colour weighted by alpha, so an edge's clear texels don't darken it
          for (int c = 0; c < 3; c++) {
            sum[c] += unsigned(p[c]) * p[3];
          }
          sum[3] += p[3];
        }
      }
      unsigned char* o = rgba + (size_t(y) * size_t(w) + size_t(x)) * 4;
      for (int c = 0; c < 3; c++) {
        o[c] = sum[3] != 0 ? uint8_t(sum[c] / sum[3]) : 0;
      }
      o[3] = uint8_t(sum[3] / n);
    }
  }
  return 1;
}

// Pictures Paper Cut makes for the remake's look from the player's other games' files (the remake partner ring's
// stickers of the Paper Mario 64 partners and the Pixls: port/src/aurora/remake_partywheel_aurora.c), kept as PNGs in
// the user folder beside the set's, by name, so they are made once; never shipped. kGenVersion: bumped when how they
// are made changes (the old folder is then left unused). Each has its source's mark in its name (the ROM's or the
// disc's region), so another file's are made again.
namespace {
constexpr int kGenVersion = 1;
std::string genDir() {
  return userPath() + "/textures/" PORT_REMAKE_FOLDER "/gen-v" + std::to_string(kGenVersion);
}
} // namespace

extern "C" int portRemakeGenRead(const char* name, int w, int h, unsigned char* rgba) {
  if (name == nullptr || rgba == nullptr || w <= 0 || h <= 0) {
    return 0;
  }
  const std::string file = portfile::readFile(genDir() + "/" + name + ".png");
  hd::Image img;
  if (file.empty() || !hd::decodeFile(std::vector<uint8_t>(file.begin(), file.end()), img) || img.w != w ||
      img.h != h) {
    return 0;
  }
  std::memcpy(rgba, img.px.data(), size_t(w) * size_t(h) * 4);
  return 1;
}

extern "C" void portRemakeGenWrite(const char* name, int w, int h, const unsigned char* rgba) {
  if (name == nullptr || rgba == nullptr || w <= 0 || h <= 0) {
    return;
  }
  std::error_code ec;
  fs::create_directories(u8path(genDir()), ec);
  hd::Image img;
  img.resize(w, h);
  std::memcpy(img.px.data(), rgba, img.px.size());
  const std::vector<uint8_t> png = hd::encodePng(img);
  if (!png.empty()) {
    portfile::writeAll(genDir() + "/" + name + ".png", png.data(), png.size(), portfile::kNoSync);
  }
}

// The remake's message lettering (readable_font.cpp draws it into the game's glyph sheet, per glyph): with Remake
// menus and windows on, the game's letters are the remake's dialogue font, font/YoshiFont_EN.bfotf (the Japanese
// game: YoshiFont_JP), read from the player's own folder when first wanted, never kept or shipped. A .bfotf is an
// OpenType font behind an 8-byte header, its 32-bit big-endian words XOR'd with a key: the first word is the key
// times 0x7F9A0218, the second the font's size. TTYD_REMAKE_GC_FONT (set, not "0") keeps the game's letters.
bool portRemakeFontOn() {
  const char* e = std::getenv("TTYD_REMAKE_GC_FONT");
  if (e != nullptr && e[0] != 0 && !(e[0] == '0' && e[1] == 0)) {
    return false;
  }
  return sRegistered;
}

bool portRemakeDialogueFont(bool japanese, std::vector<uint8_t>& otf) {
  otf.clear();
  if (rtRemakeVersion() == RT_REMAKE_UNSUPPORTED) {
    return false; // (another release of the remake: its font isn't read)
  }
  std::vector<uint8_t> raw;
  if (!readRemake(japanese ? "font/YoshiFont_JP.bfotf.zst" : "font/YoshiFont_EN.bfotf.zst", raw) &&
      !readRemake(japanese ? "font/YoshiFont_JP.bfotf" : "font/YoshiFont_EN.bfotf", raw)) {
    return false;
  }
  if (raw.size() < 16) {
    return false;
  }
  const auto be32 = [&](size_t at) {
    return (uint32_t(raw[at]) << 24) | (uint32_t(raw[at + 1]) << 16) | (uint32_t(raw[at + 2]) << 8) | raw[at + 3];
  };
  const uint32_t key = be32(0) ^ 0x7F9A0218u;
  const uint32_t size = be32(4) ^ key;
  if (size < 12 || size > raw.size() - 8 || size % 4 != 0) {
    std::printf("[remake ui] dialogue font: not a font this reader knows\n");
    return false;
  }
  otf.resize(size);
  for (size_t i = 0; i < size; i += 4) {
    const uint32_t w = be32(8 + i) ^ key;
    otf[i] = uint8_t(w >> 24);
    otf[i + 1] = uint8_t(w >> 16);
    otf[i + 2] = uint8_t(w >> 8);
    otf[i + 3] = uint8_t(w);
  }
  const bool cff = otf[0] == 'O' && otf[1] == 'T' && otf[2] == 'T' && otf[3] == 'O';
  const bool ttf = otf[0] == 0 && otf[1] == 1 && otf[2] == 0 && otf[3] == 0;
  if (!cff && !ttf) {
    otf.clear();
    std::printf("[remake ui] dialogue font: not a font this reader knows\n");
    return false;
  }
  std::printf("[remake ui] dialogue font: %s, %u bytes\n", japanese ? "YoshiFont_JP" : "YoshiFont_EN", size);
  std::fflush(stdout);
  return true;
}

// the Remake look row's panel (remake_look.cpp): what was made, Prepare and Delete
extern "C" void portRemakeUiPanel(int inGame) {
  below(inGame);
}
