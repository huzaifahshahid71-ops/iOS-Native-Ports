// Settings > Graphics > GPU driver (port/include/port/gpu_driver.h, GitHub #107): Android on arm64, Adreno GPUs,
// behind the Experimental switch lab_gpu_driver. The system driver (the default) and each driver package the player
// added, picked for the next start; Import... (Android's file picker: a .zip the player downloaded themselves, with
// meta.json and the driver's .so, copied into <internal storage>/gpu_drivers/<id>/), Get drivers... (the release
// files of a few public Turnip driver projects on GitHub, port/include/port/gpu_driver_feed.h: the list fetched when
// the player taps it, a file downloaded when they tap that, then checked and added as Import... adds one) and
// Remove. Nothing is fetched without a tap. Rows and buttons are ImGui's, so touch, a controller and the keys all
// work them.
#include "port/gpu_driver.h"

#if PORT_GPU_DRIVERS

#include "port/detach.h"
#include "port/gpu_driver_feed.h"
#include "port/http.h"
#include "port/lan_http.h"
#include "port/mods.h" // portModsZipList / portModsZipExtract
#include "port/offscreen.h"
extern "C" const char* portCrashGpu(void); // (port/platform.h, C)
#include "port/settings.h"
#include "port/tr.h"

#include "../file_util.h"
#include "../settings_ui.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

namespace {

struct Package {
  std::string id;    // its folder under gpu_drivers/
  std::string label; // "Turnip (Vulkan 1.3.284)"
  std::string vendor;
};

std::mutex sLock;
std::vector<Package> sPackages;
bool sListed;
std::atomic<bool> sBusy{false}; // an import running (its thread)
std::atomic<bool> sPicking{false};
std::string sMessage;           // the last import's or removal's outcome (translated)
std::string sPicked;            // a picked file, for the import thread
bool sPickedPending;

constexpr uint64_t kMaxPackage = 512ull << 20; // (a driver package is tens of MB)

std::string dir() {
  return portGpuDriverDir();
}

bool isFolder(const std::string& path) {
  SDL_PathInfo info;
  return SDL_GetPathInfo(path.c_str(), &info) && info.type == SDL_PATHTYPE_DIRECTORY;
}

// a package folder and everything in it (never through a link)
void removeTree(const std::string& path, int depth = 0) {
  if (depth > portfile::kMaxTreeDepth || portfile::isLink(path)) {
    SDL_RemovePath(path.c_str());
    return;
  }
  if (isFolder(path)) {
    std::vector<std::string> names;
    SDL_EnumerateDirectory(
        path.c_str(),
        [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
          static_cast<std::vector<std::string>*>(user)->push_back(name);
          return SDL_ENUM_CONTINUE;
        },
        &names);
    for (const std::string& n : names) {
      removeTree(portfile::join(path, n), depth + 1);
    }
  }
  SDL_RemovePath(path.c_str());
}

bool readMeta(const std::string& folder, PortGpuDriverMeta& meta) {
  const std::string text = portfile::readFile(portfile::join(folder, "meta.json"));
  return !text.empty() && portGpuDriverParseMeta(text.data(), text.size(), &meta, nullptr, 0);
}

// the packages in gpu_drivers/ (folders with a meta.json naming a .so that is there)
void list() {
  std::vector<Package> found;
  std::vector<std::string> names;
  const std::string base = dir();
  if (!base.empty()) {
    SDL_EnumerateDirectory(
        base.c_str(),
        [](void* user, const char*, const char* name) -> SDL_EnumerationResult {
          if (name[0] != '.') {
            static_cast<std::vector<std::string>*>(user)->push_back(name);
          }
          return SDL_ENUM_CONTINUE;
        },
        &names);
  }
  std::sort(names.begin(), names.end());
  for (const std::string& n : names) {
    const std::string folder = portfile::join(base, n);
    PortGpuDriverMeta meta;
    if (!isFolder(folder) || !readMeta(folder, meta)) {
      continue;
    }
    SDL_PathInfo info;
    if (!SDL_GetPathInfo(portfile::join(folder, meta.library).c_str(), &info) || info.type != SDL_PATHTYPE_FILE) {
      continue;
    }
    char label[200];
    portGpuDriverLabel(&meta, label, sizeof(label));
    found.push_back({n, label, meta.vendor});
  }
  std::lock_guard<std::mutex> lock(sLock);
  sPackages.swap(found);
  sListed = true;
}

void say(const std::string& text) {
  std::lock_guard<std::mutex> lock(sLock);
  sMessage = text;
}

std::string textOf(const char* english, const std::string& arg) {
  char text[600];
  std::snprintf(text, sizeof(text), portTr(english), arg.c_str());
  return text;
}

bool installStaged(const std::string& staged); // false: why said

// --- Import: the picked .zip copied in, then checked and unpacked as a download is ---

void importPackage(std::string picked) {
  std::vector<uint8_t> bytes;
  const std::string base = dir();
  const std::string staged = portfile::join(base, ".incoming.zip");
  std::printf("[gpu driver] importing %s\n", picked.c_str());
  if (base.empty() || !portfile::readPicked(picked, kMaxPackage, bytes) || bytes.empty()) {
    say(portTr("That file can't be read."));
    sBusy = false;
    return;
  }
  if (bytes.size() < 4 || bytes[0] != 'P' || bytes[1] != 'K') {
    say(portTr("That isn't a driver package: pick the .zip as you downloaded it (with meta.json and the driver's .so "
               "in it)."));
    sBusy = false;
    return;
  }
  if (!portfile::writeAll(staged, bytes.data(), bytes.size())) {
    say(portTr("There isn't room on this device to add it."));
    sBusy = false;
    return;
  }
  bytes.clear();
  bytes.shrink_to_fit();
  installStaged(staged);
}

// --- Get drivers...: the projects' release lists, and one file downloaded ---

std::atomic<int> sFeed{0}; // 0 not asked, 1 fetching, 2 listed, 3 failed (sFeedMessage says why)
std::vector<port_gpu_feed::Offer> sOffers;
std::string sFeedMessage; // (translated)
std::atomic<bool> sGetView{false}; // the list shown instead of the packages
int sGetPage;
int sFocus; // the keyboard and a controller's focus to move: 1 into the list, 2 back to Get drivers...
port_http::Progress sProgress; // the download under way
std::string sDownloading;      // its file's name, "" none

// tests: $TTYD_GPU_DRIVER_FEED, the lists from this computer: "file:<path>" or "http://127.0.0.1:<port>/<path>",
// "{repo}" in it replaced by the project's owner_repo; then the offers' addresses may be such files too
const char* testFeed() {
  static const char* sFeedEnv = std::getenv("TTYD_GPU_DRIVER_FEED");
  return sFeedEnv != nullptr && sFeedEnv[0] != '\0' ? sFeedEnv : nullptr;
}

std::string feedUrl(const std::string& repo) {
  const char* test = testFeed();
  if (test == nullptr) {
    return port_gpu_feed::releasesUrl(repo);
  }
  std::string url = test, name = repo;
  std::replace(name.begin(), name.end(), '/', '_');
  if (const size_t at = url.find("{repo}"); at != std::string::npos) {
    url.replace(at, 6, name);
  }
  return url;
}

// url's body chunk by chunk into sink: GitHub through port/http.h; a test's file or local server
bool getAny(const std::string& url, const port_http::Sink& sink, uint64_t max, port_http::Progress* progress,
            std::string& why, const char* accept) {
  if (testFeed() != nullptr && url.rfind("file:", 0) == 0) {
    FILE* f = std::fopen(url.c_str() + 5, "rb");
    if (f == nullptr) {
      why = "can't connect (no such test file)";
      return false;
    }
    uint8_t buf[65536];
    size_t n;
    uint64_t got = 0;
    bool ok = true;
    while (ok && (n = std::fread(buf, 1, sizeof(buf), f)) > 0) {
      got += n;
      if (got > max) {
        why = "larger than expected";
        ok = false;
      } else if (!sink(buf, n)) {
        why = "the transfer broke off";
        ok = false;
      } else if (progress != nullptr) {
        progress->done = got;
      }
    }
    std::fclose(f);
    return ok;
  }
  if (testFeed() != nullptr && url.rfind("http://", 0) == 0) {
    std::string host, path;
    int port = 0;
    if (!port_lan::splitUrl(url, host, port, path) || (host != "127.0.0.1" && host != "localhost")) {
      why = "can't connect (a test's address is on this computer only)";
      return false;
    }
    return port_lan::get(url, sink, max, progress, why);
  }
  return port_http::get(url, sink, max, progress, why, accept);
}

// a failed fetch or download in the player's words: %s the file's name for a download, "" the list
std::string failureText(const std::string& why, const std::string& file) {
  using port_gpu_feed::Failure;
  const Failure f = port_gpu_feed::classify(why);
  if (file.empty()) {
    switch (f) {
    case Failure::RateLimited:
      return portTr("GitHub is limiting how often this network can ask for the list just now. Try again in an hour.");
    case Failure::Offline:
      return portTr("GitHub can't be reached: is this device online? Try again when it is.");
    default:
      return portTr("GitHub didn't send the list just now. Try again later.");
    }
  }
  switch (f) {
  case Failure::RateLimited:
    return textOf("%s couldn't be downloaded: GitHub is limiting downloads from this network just now. Try again in "
                  "an hour.",
                  file);
  case Failure::Offline:
    return textOf("%s couldn't be downloaded: GitHub can't be reached. Is this device online?", file);
  case Failure::TooBig:
    return textOf("%s couldn't be downloaded: it is bigger than a driver package can be (50 MB).", file);
  default:
    return textOf("%s couldn't be downloaded: the download broke off. Try again.", file);
  }
}

void fetchList() {
  std::vector<port_gpu_feed::Offer> offers;
  std::string lastWhy;
  int reached = 0;
  for (int i = 0; portGpuDriverRepo(i) != nullptr; i++) {
    const std::string repo = portGpuDriverRepo(i);
    std::string body, why;
    const bool got = getAny(
        feedUrl(repo),
        [&](const uint8_t* d, size_t n) {
          body.append(reinterpret_cast<const char*>(d), n);
          return true;
        },
        port_gpu_feed::kMaxList, nullptr, why, "application/vnd.github+json");
    if (!got || !port_gpu_feed::parseReleases(repo, body, testFeed() != nullptr, offers, why)) {
      std::printf("[gpu driver] the release list of %s couldn't be read (%s)\n", repo.c_str(), why.c_str());
      lastWhy = why;
      if (port_gpu_feed::classify(why) == port_gpu_feed::Failure::RateLimited) {
        break; // (the same answer for the others: GitHub counts this network's asks)
      }
      continue;
    }
    reached++;
  }
  port_gpu_feed::sortNewest(offers);
  std::printf("[gpu driver] get drivers: %zu files from %d projects\n", offers.size(), reached);
  std::fflush(stdout);
  std::lock_guard<std::mutex> lock(sLock);
  sOffers.swap(offers);
  sGetPage = 0;
  if (reached == 0) {
    sFeedMessage = failureText(lastWhy, "");
    sFeed = 3;
  } else {
    sFeedMessage = sOffers.empty() ? portTr("No drivers were found on GitHub just now. Try again later.") : "";
    sFeed = 2;
  }
}

void downloadOffer(port_gpu_feed::Offer o) {
  const std::string base = dir();
  const std::string staged = portfile::join(base, ".incoming.zip");
  const bool local = testFeed() != nullptr && (o.url.rfind("file:", 0) == 0 || o.url.rfind("http://", 0) == 0);
  // (checked again here: only an allowed project's own release file, a .zip with "turnip" in its name, at most 50 MB)
  if (base.empty() ||
      (!local && !portGpuDriverOfferOk(o.repo.c_str(), o.asset.c_str(), o.url.c_str(), o.size))) {
    say(textOf("%s couldn't be downloaded: it isn't a driver file Paper Cut lists.", o.asset));
    sBusy = false;
    return;
  }
  std::printf("[gpu driver] downloading %s from %s\n", o.asset.c_str(), o.repo.c_str());
  std::fflush(stdout);
  FILE* out = std::fopen(staged.c_str(), "wb");
  if (out == nullptr) {
    say(portTr("There isn't room on this device to add it."));
    sBusy = false;
    return;
  }
  sProgress.done = 0;
  sProgress.total = o.size;
  sProgress.cancel = false;
  uint64_t got = 0;
  bool notZip = false, writeFailed = false;
  std::string why;
  const bool ok = getAny(
      o.url,
      [&](const uint8_t* d, size_t n) {
        if (got == 0 && n >= 2 && (d[0] != 'P' || d[1] != 'K')) {
          notZip = true;
          return false;
        }
        got += n;
        if (got > PORT_GPU_DRIVER_MAX_DOWNLOAD) {
          return false;
        }
        writeFailed = std::fwrite(d, 1, n, out) != n;
        return !writeFailed;
      },
      PORT_GPU_DRIVER_MAX_DOWNLOAD, &sProgress, why, "application/octet-stream");
  const bool closed = std::fclose(out) == 0;
  {
    std::lock_guard<std::mutex> lock(sLock);
    sDownloading.clear();
  }
  if (!ok || !closed || notZip || got < 4) {
    SDL_RemovePath(staged.c_str());
    std::printf("[gpu driver] the download of %s failed (%s)\n", o.asset.c_str(),
                notZip ? "not a zip" : why.c_str());
    std::fflush(stdout);
    if (notZip || (ok && got < 4)) {
      say(textOf("%s isn't a driver package: it has no meta.json and driver .so in it.", o.asset));
    } else if (got > PORT_GPU_DRIVER_MAX_DOWNLOAD) {
      say(failureText("larger than expected", o.asset));
    } else if (writeFailed || !closed) {
      say(portTr("There isn't room on this device to add it."));
    } else {
      say(failureText(why, o.asset));
    }
    sBusy = false;
    return;
  }
  if (installStaged(staged)) { // (the same checks as Import...'s)
    sGetView = false;           // (back to the packages: the new one picked)
  }
}

// --- the package in .incoming.zip checked and unpacked into its own folder (Import... and Get drivers...) ---

bool installStaged(const std::string& staged) {
  const std::string base = dir();
  std::string why;
  std::vector<std::pair<std::string, uint32_t>> files;
  std::string prefix;
  bool haveMeta = false;
  if (portModsZipList(staged, files, why)) {
    // meta.json at the top, or in the one folder everything is in
    for (const auto& f : files) {
      if (f.first == "meta.json") {
        haveMeta = true;
        prefix.clear();
        break;
      }
      const size_t slash = f.first.find('/');
      if (slash != std::string::npos && f.first.compare(slash + 1, std::string::npos, "meta.json") == 0) {
        haveMeta = true;
        prefix = f.first.substr(0, slash + 1);
      }
    }
  }
  std::vector<uint8_t> metaBytes;
  PortGpuDriverMeta meta;
  char metaWhy[200] = "";
  if (!haveMeta || !portModsReadZip(staged, prefix + "meta.json", metaBytes) ||
      !portGpuDriverParseMeta(reinterpret_cast<const char*>(metaBytes.data()), metaBytes.size(), &meta, metaWhy,
                              sizeof(metaWhy))) {
    say(metaWhy[0] != '\0' ? portTr(metaWhy)
                           : portTr("That isn't a driver package: it has no meta.json. Pick a driver package made for "
                                    "emulators (a .zip with meta.json and the driver's .so)."));
    SDL_RemovePath(staged.c_str());
    sBusy = false;
    return false;
  }
  bool haveLibrary = false;
  for (const auto& f : files) {
    haveLibrary |= f.first == prefix + meta.library;
  }
  char label[200];
  portGpuDriverLabel(&meta, label, sizeof(label));
  if (!haveLibrary) {
    say(textOf("%s: the driver library its meta.json names isn't in the package.", label));
    SDL_RemovePath(staged.c_str());
    sBusy = false;
    return false;
  }
  char slug[80];
  portGpuDriverSlug(&meta, slug, sizeof(slug));
  std::string id = slug;
  for (int n = 2; isFolder(portfile::join(base, id)); n++) { // (the same driver again: a folder of its own)
    id = std::string(slug) + "-" + std::to_string(n);
  }
  const std::string part = portfile::join(base, ".incoming");
  removeTree(part);
  const bool ok = portModsZipExtract(staged, prefix, part, [](uint64_t) { return true; }, why);
  SDL_RemovePath(staged.c_str());
  if (!ok || !SDL_RenamePath(part.c_str(), portfile::join(base, id).c_str())) {
    removeTree(part);
    say(textOf("%s couldn't be added: there isn't room on this device, or the package is damaged.", label));
    sBusy = false;
    return false;
  }
  std::printf("[gpu driver] imported %s as %s (%s)\n", label, id.c_str(), meta.library);
  std::fflush(stdout);
  list();
  portGpuDriverSelect(id.c_str()); // (picked: the reason to import one)
  say(textOf("%s is added and picked: it is used from the next start.", label));
  sBusy = false;
  return true;
}

void picked(void*, const char* const* files, int) {
  if (files == nullptr) {
    char why[1024];
    portPickerError(why, sizeof(why), nullptr);
    say(why);
  } else if (files[0] != nullptr) {
    std::lock_guard<std::mutex> lock(sLock);
    sPicked = files[0];
    sPickedPending = true;
  }
  sPicking = false;
}

void pick() {
  static SDL_DialogFileFilter kFilters[] = {{nullptr, "zip"}, {nullptr, "*"}};
  kFilters[0].name = portTr("GPU driver package (.zip)");
  kFilters[1].name = portTr("All files");
  if (sBusy || (!portOffscreen() && sPicking.exchange(true))) {
    return;
  }
  portShowOpenFileDialog(picked, nullptr, SDL_GetKeyboardFocus(), kFilters, 2, nullptr, false);
}

// the GPU's name as Aurora logged it ("Adreno (TM) 740, Vulkan"), "" before the graphics started
std::string gpuName() {
  const char* g = portCrashGpu();
  return g != nullptr ? g : "";
}

bool adreno() {
  const std::string g = gpuName();
  return portGpuDriverAdreno() || g.find("Adreno") != std::string::npos || g.find("Turnip") != std::string::npos;
}

// --- Get drivers...'s list, drawn in the section instead of the packages ---

constexpr int kPerPage = 4; // (two lines each: the page stays within layout B's rows)

void startFetch() {
  int idle = 0, failed = 3;
  if (sFeed.compare_exchange_strong(idle, 1) || sFeed.compare_exchange_strong(failed, 1)) {
    {
      std::lock_guard<std::mutex> lock(sLock);
      sFeedMessage.clear();
    }
    portDetach(fetchList);
  }
}

void startDownload(const port_gpu_feed::Offer& o) {
  if (sBusy.exchange(true)) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    sDownloading = o.asset;
  }
  say(textOf("Downloading %s...", o.asset));
  portDetach(downloadOffer, o);
}

// tests: $TTYD_GPU_DRIVER_GET=list (the list opened at start) or =<n> (and its n-th file downloaded once it is
// there), only with $TTYD_GPU_DRIVER_FEED (the lists from this computer, never GitHub's)
const char* testGetEnv() {
  static const char* sGet = std::getenv("TTYD_GPU_DRIVER_GET");
  return sGet != nullptr && sGet[0] != '\0' && testFeed() != nullptr ? sGet : nullptr;
}

bool testOpenOnce() {
  static bool sOpened;
  if (sOpened || testGetEnv() == nullptr) {
    return false;
  }
  sOpened = true;
  return true;
}

// the file to download now (once), -1 none
int testPickOnce(int count) {
  static bool sPicked;
  const char* get = testGetEnv();
  if (sPicked || get == nullptr || std::strcmp(get, "list") == 0) {
    return -1;
  }
  const int n = std::atoi(get);
  if (n < 0 || n >= count) {
    return -1;
  }
  sPicked = true;
  return n;
}

void getView() {
  portui::hint("Community Turnip drivers from public projects on GitHub, made for emulators. They may not "
               "suit every phone or tablet: if one stops the game, the next start goes back to your device's "
               "own driver. Pick one to download it and add it.");
  std::vector<port_gpu_feed::Offer> offers;
  std::string feedMessage;
  {
    std::lock_guard<std::mutex> lock(sLock);
    offers = sOffers;
    feedMessage = sFeedMessage;
  }
  const int state = sFeed;
  if (state == 1) {
    ImGui::TextWrapped("%s", portTr("Getting the list of drivers from GitHub..."));
  } else if (!feedMessage.empty()) {
    ImGui::TextWrapped("%s", feedMessage.c_str());
  }
  const int count = state == 2 ? int(offers.size()) : 0;
  const int pages = std::max(1, (count + kPerPage - 1) / kPerPage);
  sGetPage = std::clamp(sGetPage, 0, pages - 1);
  const int test = state == 2 ? testPickOnce(count) : -1;
  if (test >= 0) {
    sGetPage = test / kPerPage;
  }
  // a controller or the keys: on the list's first file once it is there (or Back), then on Get drivers... again
  const bool focusHere = sFocus == 1 && state != 1 && ImGui::GetIO().NavVisible;
  if (sFocus == 1 && state != 1) {
    sFocus = 0;
  }
  for (int i = sGetPage * kPerPage; i < std::min(count, (sGetPage + 1) * kPerPage); i++) {
    const port_gpu_feed::Offer& o = offers[size_t(i)];
    if (focusHere && i == sGetPage * kPerPage) {
      ImGui::SetKeyboardFocusHere();
    }
    std::string title = o.asset.substr(0, o.asset.size() - 4); // (without .zip)
    if (!o.release.empty() && o.release != title) {
      title += " - " + o.release;
    }
    char from[300];
    std::snprintf(from, sizeof(from), portTr("from %s on GitHub, %s"), o.repo.c_str(),
                  port_gpu_feed::sizeText(o.size).c_str());
    // (the date on the second line: the first is long enough on a phone)
    const std::string second = o.date.empty() ? std::string(from) : o.date + ", " + from;
    const std::string label = title + "\n" + second + "##gpu_driver_offer_" + std::to_string(i);
    if (ImGui::Selectable(label.c_str(), false) || test == i ||
        (i == sGetPage * kPerPage && portui::testPress("gpu_driver_offer"))) {
      startDownload(o);
    }
  }
  if (focusHere && count == 0) {
    ImGui::SetKeyboardFocusHere();
  }
  if (portui::button(portTrLabel("Back##gpu_driver_back")) || portui::testPress("gpu_driver_back")) {
    sGetView = false;
    sFocus = 2;
  }
  if (state == 3) {
    portui::sameLineOrButton(portTrLabel("Try again##gpu_driver_retry"));
    if (portui::button(portTrLabel("Try again##gpu_driver_retry"))) {
      startFetch();
    }
  }
  if (pages > 1) {
    portui::sameLineOrButton(portTrLabel("Newer##gpu_driver_newer"));
    ImGui::BeginDisabled(sGetPage == 0);
    if (portui::button(portTrLabel("Newer##gpu_driver_newer"))) {
      sGetPage--;
    }
    ImGui::EndDisabled();
    portui::sameLineOrButton(portTrLabel("Older##gpu_driver_older"));
    ImGui::BeginDisabled(sGetPage >= pages - 1);
    if (portui::button(portTrLabel("Older##gpu_driver_older")) || portui::testPress("gpu_driver_older")) {
      sGetPage++;
    }
    ImGui::EndDisabled();
    char page[80];
    std::snprintf(page, sizeof(page), portTr("Page %d of %d"), sGetPage + 1, pages);
    ImGui::SameLine();
    ImGui::TextDisabled("%s", page);
  }
}

void section(int inGame) {
  (void)inGame;
  // tests: $TTYD_GPU_DRIVER_IMPORT=<file>, as a pick of it in the file picker
  static const char* sTestImport = std::getenv("TTYD_GPU_DRIVER_IMPORT"); // (getenv: the env file is read after SDL took its copy)
  if (sTestImport != nullptr && sTestImport[0] != '\0' && !sBusy) {
    std::lock_guard<std::mutex> lock(sLock);
    sPicked = sTestImport;
    sPickedPending = true;
    sTestImport = nullptr;
  }
  {
    std::string next;
    {
      std::lock_guard<std::mutex> lock(sLock);
      if (sPickedPending && !sBusy) {
        next.swap(sPicked);
        sPickedPending = false;
      }
    }
    if (!next.empty()) {
      sBusy = true;
      say(portTr("Adding the driver..."));
      portDetach(importPackage, next);
    }
  }
  if (!sListed && !sBusy) {
    list();
  }
  const bool isAdreno = adreno();
  const std::string inUse = portGpuDriverInUseLabel();
  ImGui::TextWrapped(portTr("In use now: %s"), inUse.empty() ? portTr("the system driver") : inUse.c_str());
  if (!isAdreno) {
    const std::string g = gpuName();
    portui::hintText(g.empty() ? portTr("Custom drivers work on Adreno GPUs only, and this device's GPU isn't one.")
                               : textOf("Custom drivers work on Adreno GPUs only, and this device's GPU (%s) isn't one.",
                                        g.substr(0, g.find(',')))
                                     .c_str());
  } else if (const int* api = portSettingsFind("gfx_backend"); api != nullptr && *api == 2) {
    portui::hint("Used with Vulkan only: set Graphics API to Auto or Vulkan for it.");
  } else if (const int* safe = portSettingsFind("safe_graphics"); safe != nullptr && *safe != 0) {
    portui::hint("Safe graphics is on, so your device's own driver is used.");
  }
  if (isAdreno && testOpenOnce()) {
    sGetView = true;
    startFetch();
  }
  ImGui::BeginDisabled(!isAdreno || sBusy);
  std::vector<Package> packages;
  std::string message, downloading;
  {
    std::lock_guard<std::mutex> lock(sLock);
    packages = sPackages;
    message = sMessage;
    downloading = sDownloading;
  }
  if (!downloading.empty() && sProgress.total > 0) {
    char text[400];
    std::snprintf(text, sizeof(text), portTr("Downloading %s... %d%%"), downloading.c_str(),
                  int(std::min<uint64_t>(100, sProgress.done * 100 / sProgress.total)));
    message = text;
  }
  if (sGetView && isAdreno) {
    getView();
    ImGui::EndDisabled();
    if (!message.empty()) {
      ImGui::TextWrapped("%s", message.c_str());
    }
    return;
  }
  const std::string selected = portGpuDriverSelected();
  if (ImGui::Selectable(portTrLabel("System driver (default)##gpu_driver_system"), selected.empty())) {
    portGpuDriverSelect("");
    say(portTr("Your device's own driver is used from the next start."));
  }
  for (const Package& p : packages) {
    std::string text = p.label;
    if (portGpuDriverHasFailed(p.id.c_str())) {
      text += " - ";
      text += portTr("stopped the game, not used until you pick it again");
    }
    text += "##gpu_driver_" + p.id;
    if (ImGui::Selectable(text.c_str(), selected == p.id)) {
      portGpuDriverSelect(p.id.c_str());
      say(textOf("%s is picked: it is used from the next start.", p.label));
    }
  }
  if (portui::button(portTrLabel("Import...##gpu_driver_import")) || portui::testPress("gpu_driver_import")) {
    pick();
  }
  portui::sameLineOrButton(portTrLabel("Get drivers...##gpu_driver_get"));
  if (sFocus == 2) {
    if (ImGui::GetIO().NavVisible) {
      ImGui::SetKeyboardFocusHere();
    }
    sFocus = 0;
  }
  if (portui::button(portTrLabel("Get drivers...##gpu_driver_get")) || portui::testPress("gpu_driver_get")) {
    sGetView = true;
    sFocus = 1;
    startFetch(); // (the list asked for now, once: a tap, never at start)
  }
  const bool custom = !selected.empty() &&
                      std::any_of(packages.begin(), packages.end(), [&](const Package& p) { return p.id == selected; });
  if (custom) {
    portui::sameLineOrButton(portTrLabel("Remove##gpu_driver_remove"));
    if (portui::button(portTrLabel("Remove##gpu_driver_remove")) || portui::testPress("gpu_driver_remove")) {
      std::string label = selected;
      for (const Package& p : packages) {
        label = p.id == selected ? p.label : label;
      }
      // (one in use this run keeps running: its library stays loaded after its file is gone)
      portGpuDriverForget(selected.c_str());
      removeTree(portfile::join(dir(), selected));
      say(textOf("%s is removed: your device's own driver is used from the next start.", label));
      std::printf("[gpu driver] removed %s\n", selected.c_str());
      std::fflush(stdout);
      sListed = false;
    }
  }
  ImGui::EndDisabled();
  if (!message.empty()) {
    ImGui::TextWrapped("%s", message.c_str());
  }
}

const bool sAdded = [] {
  portSettingsAddSection(
      "Graphics", "GPU driver",
      "A GPU driver package (a .zip with meta.json, such as Turnip) instead of your device's own, for Adreno GPUs, as "
      "emulators load one: Import... one you downloaded, or Get drivers... from community projects on GitHub. At your "
      "own risk: if it stops the game, the next start goes back to your device's driver and tells you. From the next "
      "start.",
      PORT_SETTING_NEXT_START, section,
      "gpu driver turnip mesa adreno qualcomm vulkan custom adrenotools download get github");
  return true;
}();

} // namespace

#endif // PORT_GPU_DRIVERS
