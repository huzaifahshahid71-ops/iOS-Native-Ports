// The loop finder (port/include/port/music.h; Experimental: lab "loop_finder"): for the player's own music, a clean
// loop point found by listening for where the music repeats, heard at its seam and nudged, then kept.
//
// Audio > Soundtrack > Music folder, inside it: the folder's files (and battle/'s), one picked, Find a loop. On a
// thread of its own the file is decoded whole (portMusicDecodeAll, up to 12 minutes) and its sound measured every
// ~23 ms in three bands (low, middle, high: one-pole filters, the log of each band's power). Every lag of at least
// 10 seconds (and a fifth of the file) is tried: the 6-second stretch where the music at t and at t + lag sound
// most alike, the lag where that is closest wins (a track that plays its body twice). The loop starts where that
// likeness begins and ends a lag later, both then set to the sample: the end moved within two measures' steps to
// where the waves line up best, the start within a few ms to where the two sides of the seam meet with the least
// jump. Listen plays the seam (3 s before the end, then on from the start) on the device by itself; the nudges move
// either side by 10 ms; Keep writes it for the file, and the file loops there from the next time it plays, over its
// own LOOPSTART tags. Use its own tags takes the kept loop away.
//
//   <music folder>/loops.txt   "<file, from the music folder>\t<start frame>\t<end frame>" a line
//
// Logs "[loops] ...". Tests: $TTYD_LOOP_FIND=<file, from the music folder> finds its loop when the page first draws.
#include "port/discover.h"
#include "port/labs.h"
#include "port/music.h"
#include "port/settings.h"
#include "port/tr.h"
#include "../settings_ui.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace {

bool on() { return portLabOn("loop_finder") != 0; }

std::string folder() {
  std::string f = portMusicFolder();
  for (char& c : f) {
    if (c == '\\') {
      c = '/';
    }
  }
  while (!f.empty() && f.back() == '/') {
    f.pop_back();
  }
  return f;
}

// --- the kept loops ---

std::mutex sLoopsLock;
std::map<std::string, std::pair<unsigned, unsigned>> sLoops; // file (from the music folder) -> start, end
bool sLoopsRead;

std::string relative(std::string path) {
  for (char& c : path) {
    if (c == '\\') {
      c = '/';
    }
  }
  const std::string f = folder() + "/";
  if (path.size() > f.size() && SDL_strncasecmp(path.c_str(), f.c_str(), f.size()) == 0) {
    return path.substr(f.size());
  }
  return path;
}

void readLoops() {
  std::lock_guard<std::mutex> lock(sLoopsLock);
  if (sLoopsRead) {
    return;
  }
  sLoopsRead = true;
  size_t size = 0;
  char* text = static_cast<char*>(SDL_LoadFile((folder() + "/loops.txt").c_str(), &size));
  if (text == nullptr) {
    return;
  }
  const std::string all(text, size);
  SDL_free(text);
  size_t at = 0;
  while (at < all.size()) {
    size_t end = all.find('\n', at);
    end = end == std::string::npos ? all.size() : end;
    std::string line = all.substr(at, end - at);
    at = end + 1;
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    const size_t t1 = line.find('\t'), t2 = t1 == std::string::npos ? t1 : line.find('\t', t1 + 1);
    if (line.empty() || line[0] == '#' || t2 == std::string::npos) {
      continue;
    }
    const unsigned s = static_cast<unsigned>(std::strtoul(line.c_str() + t1 + 1, nullptr, 10));
    const unsigned e = static_cast<unsigned>(std::strtoul(line.c_str() + t2 + 1, nullptr, 10));
    if (e > s) {
      sLoops[line.substr(0, t1)] = {s, e};
    }
  }
}

void writeLoops() {
  std::string text = "# Loops kept by Paper Cut's loop finder: file, start, end (in the file's samples)\n";
  {
    std::lock_guard<std::mutex> lock(sLoopsLock);
    for (const auto& [file, loop] : sLoops) {
      text += file + "\t" + std::to_string(loop.first) + "\t" + std::to_string(loop.second) + "\n";
    }
  }
  portfile::writeAll(folder() + "/loops.txt", text); // (whole or not at all: a full disk keeps the old file)
}

int overrideFor(const char* path, unsigned* start, unsigned* end) {
  if (!on()) {
    return 0;
  }
  readLoops();
  const std::string rel = relative(path);
  std::lock_guard<std::mutex> lock(sLoopsLock);
  const auto it = sLoops.find(rel);
  if (it == sLoops.end()) {
    return 0;
  }
  *start = it->second.first;
  *end = it->second.second;
  return 1;
}

// --- the search ---

struct Found {
  bool ok = false;
  std::string why; // English
  unsigned start = 0, end = 0, length = 0, tagStart = 0, tagEnd = 0;
  int rate = 0;
  float likeness = 0; // 0-1
  std::vector<short> pcm; // the whole file (to hear the seam)
};

constexpr int kBands = 3;

Found find(const std::string& path) {
  Found f;
  short* pcm = nullptr;
  unsigned frames = 0;
  int rate = 0;
  if (!portMusicDecodeAll(path.c_str(), &pcm, &frames, &rate, &f.tagStart, &f.tagEnd, 48000u * 60u * 12u) ||
      rate <= 0) {
    std::free(pcm);
    f.why = "The file couldn't be read.";
    return f;
  }
  f.pcm.assign(pcm, pcm + static_cast<size_t>(frames) * 2);
  std::free(pcm);
  f.rate = rate;
  f.length = frames;
  const int hop = std::max(256, rate / 43);
  const int hops = static_cast<int>(frames / static_cast<unsigned>(hop));
  const int window = static_cast<int>(6.0 * rate / hop);
  const int minLag = std::max(static_cast<int>(10.0 * rate / hop), hops / 5);
  if (hops < minLag + window + 2) {
    f.why = "The file is too short to find a loop in (it needs a part that plays twice).";
    return f;
  }
  // the bands' power, as the log, a hop at a time
  std::vector<float> feat(static_cast<size_t>(hops) * kBands, 0.f), loud(static_cast<size_t>(hops), 0.f);
  const float aLow = 1.f - std::exp(-2.f * 3.14159265f * 300.f / rate);
  const float aMid = 1.f - std::exp(-2.f * 3.14159265f * 2000.f / rate);
  float lp1 = 0, lp2 = 0, top = -100.f;
  for (int h = 0; h < hops; h++) {
    double e[kBands] = {0, 0, 0};
    for (int i = 0; i < hop; i++) {
      const size_t at = (static_cast<size_t>(h) * hop + i) * 2;
      const float x = (f.pcm[at] + f.pcm[at + 1]) * (0.5f / 32768.f);
      lp1 += aLow * (x - lp1);
      lp2 += aMid * (x - lp2);
      const float b[kBands] = {lp1, lp2 - lp1, x - lp2};
      for (int k = 0; k < kBands; k++) {
        e[k] += static_cast<double>(b[k]) * b[k];
      }
    }
    float sum = 0;
    for (int k = 0; k < kBands; k++) {
      const float v = 10.f * std::log10(static_cast<float>(e[k] / hop) + 1e-9f);
      feat[static_cast<size_t>(h) * kBands + k] = v;
      sum += static_cast<float>(e[k]);
    }
    loud[static_cast<size_t>(h)] = 10.f * std::log10(sum / hop + 1e-9f);
    top = std::max(top, loud[static_cast<size_t>(h)]);
  }
  // every lag: the window where now and a lag later are most alike (silence doesn't count as alike)
  double bestScore = 1e30;
  int bestLag = -1, bestAt = -1;
  std::vector<float> d(static_cast<size_t>(hops));
  for (int lag = minLag; lag + window < hops; lag++) {
    const int n = hops - lag;
    for (int k = 0; k < n; k++) {
      float s = 0;
      for (int b = 0; b < kBands; b++) {
        s += std::fabs(feat[static_cast<size_t>(k) * kBands + b] - feat[static_cast<size_t>(k + lag) * kBands + b]);
      }
      d[static_cast<size_t>(k)] = loud[static_cast<size_t>(k)] < top - 45.f ? s + 30.f : s; // (quiet: never a match)
    }
    double run = 0;
    for (int k = 0; k < window; k++) {
      run += d[static_cast<size_t>(k)];
    }
    for (int k = 0; k + window <= n; k++) {
      if (k > 0) {
        run += d[static_cast<size_t>(k + window - 1)] - d[static_cast<size_t>(k - 1)];
      }
      if (run < bestScore) {
        bestScore = run;
        bestLag = lag;
        bestAt = k;
      }
    }
  }
  if (bestLag < 0) {
    f.why = "No part of the file plays twice: it loops as a whole.";
    return f;
  }
  const double mean = bestScore / window / kBands; // dB apart, on average
  f.likeness = static_cast<float>(std::clamp(1.0 - mean / 6.0, 0.0, 1.0));
  // the loop's start: where the likeness begins (the earliest window nearly as alike, back from the best)
  {
    int k = bestAt;
    // (the likeness measured again for the best lag, a hop at a time, backwards)
    while (k > 0) {
      float s = 0;
      for (int b = 0; b < kBands; b++) {
        s += std::fabs(feat[static_cast<size_t>(k - 1) * kBands + b] - feat[static_cast<size_t>(k - 1 + bestLag) * kBands + b]);
      }
      if (s / kBands > mean * 1.6 + 0.75) {
        break;
      }
      k--;
    }
    bestAt = k;
  }
  long long start = static_cast<long long>(bestAt) * hop;
  long long end = start + static_cast<long long>(bestLag) * hop;
  // the end to the sample: where the waves after the start and after the end line up best
  auto mono = [&](long long i) -> float {
    if (i < 0 || i >= static_cast<long long>(frames)) {
      return 0.f;
    }
    return (f.pcm[static_cast<size_t>(i) * 2] + f.pcm[static_cast<size_t>(i) * 2 + 1]) * 0.5f;
  };
  {
    const int span = std::min(4096, rate / 8);
    double best = -2;
    long long bestEnd = end;
    for (long long e = end - 2 * hop; e <= end + 2 * hop; e++) {
      if (e + span >= static_cast<long long>(frames) || e <= start) {
        continue;
      }
      double xy = 0, xx = 0, yy = 0;
      for (int i = 0; i < span; i += 2) {
        const double x = mono(start + i), y = mono(e + i);
        xy += x * y;
        xx += x * x;
        yy += y * y;
      }
      const double c = xx > 0 && yy > 0 ? xy / std::sqrt(xx * yy) : -1;
      if (c > best) {
        best = c;
        bestEnd = e;
      }
    }
    end = bestEnd;
  }
  // the start (and the end with it) within a few ms, where the seam's two sides meet with the least jump
  {
    const long long len = end - start;
    const int reach = rate / 200;
    double best = 1e30;
    long long bestStart = start;
    for (long long s = std::max(0LL, start - reach); s <= start + reach; s++) {
      const long long e = s + len;
      if (e + 1 >= static_cast<long long>(frames)) {
        break;
      }
      double j = 0;
      for (int c = 0; c < 2; c++) {
        const double a0 = f.pcm[static_cast<size_t>(s) * 2 + c], a1 = f.pcm[static_cast<size_t>(s + 1) * 2 + c];
        const double b0 = f.pcm[static_cast<size_t>(e) * 2 + c], bm = f.pcm[static_cast<size_t>(e - 1) * 2 + c];
        j += std::fabs(a0 - b0) + 0.5 * std::fabs((a1 - a0) - (b0 - bm));
      }
      if (j < best) {
        best = j;
        bestStart = s;
      }
    }
    start = bestStart;
    end = bestStart + len;
  }
  if (end > static_cast<long long>(frames) || end <= start) {
    f.why = "No loop could be placed inside the file.";
    return f;
  }
  f.ok = true;
  f.start = static_cast<unsigned>(start);
  f.end = static_cast<unsigned>(end);
  return f;
}

// --- the page ---

struct LoopFinderShared {
  std::mutex lock;
  std::string file; // picked (from the music folder)
  Found found;      // the last search's (sLock)
  std::string said;
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
LoopFinderShared& sLoopShared = *new LoopFinderShared;
std::mutex& sLock = sLoopShared.lock;
std::string& sFile = sLoopShared.file;
Found& sFound = sLoopShared.found;
std::atomic<bool> sBusy{false};
std::string& sSaid = sLoopShared.said;

void findNow(const std::string& file) {
  if (sBusy.exchange(true)) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    sFound = Found();
    sSaid.clear();
  }
  std::thread([file] {
    Found f = find(folder() + "/" + file);
    std::printf("[loops] %s: %s", file.c_str(), f.ok ? "found" : f.why.c_str());
    if (f.ok) {
      std::printf(" %u to %u of %u at %d Hz, likeness %.2f", f.start, f.end, f.length, f.rate, f.likeness);
    }
    std::printf("\n");
    std::fflush(stdout);
    std::lock_guard<std::mutex> lock(sLock);
    sFound = std::move(f);
    sBusy = false;
  }).detach();
}

// the files in the music folder and its battle folder
std::vector<std::string> files() {
  std::vector<std::string> out;
  for (const char* sub : {"", "battle/"}) {
    int count = 0;
    const std::string dir = folder() + "/" + sub;
    if (char** found = SDL_GlobDirectory(dir.c_str(), "*", SDL_GLOB_CASEINSENSITIVE, &count)) {
      for (int i = 0; i < count; i++) {
        const std::string name = found[i];
        const size_t dot = name.find_last_of('.');
        const std::string ext = dot == std::string::npos ? "" : name.substr(dot);
        if (SDL_strcasecmp(ext.c_str(), ".wav") == 0 || SDL_strcasecmp(ext.c_str(), ".ogg") == 0 ||
            SDL_strcasecmp(ext.c_str(), ".mp3") == 0 || SDL_strcasecmp(ext.c_str(), ".flac") == 0) {
          out.push_back(std::string(sub) + name);
        }
      }
      SDL_free(found);
    }
  }
  std::sort(out.begin(), out.end());
  return out;
}

// the seam heard: 3 s before the end, then 3 s from the start, on the device by itself
SDL_AudioStream* sPlay;
void listen(const Found& f) {
  if (sPlay != nullptr) {
    SDL_DestroyAudioStream(sPlay);
    sPlay = nullptr;
  }
  SDL_AudioSpec spec{SDL_AUDIO_S16, 2, f.rate};
  sPlay = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, nullptr, nullptr);
  if (sPlay == nullptr) {
    sSaid = portTr("The sound device couldn't be opened to play it.");
    return;
  }
  const unsigned span = static_cast<unsigned>(f.rate) * 3;
  const unsigned a = f.end > span ? f.end - span : 0;
  const unsigned b = std::min(f.length, f.start + span);
  SDL_PutAudioStreamData(sPlay, f.pcm.data() + static_cast<size_t>(a) * 2, static_cast<int>((f.end - a) * 4));
  SDL_PutAudioStreamData(sPlay, f.pcm.data() + static_cast<size_t>(f.start) * 2, static_cast<int>((b - f.start) * 4));
  SDL_FlushAudioStream(sPlay);
  SDL_ResumeAudioStreamDevice(sPlay);
  std::printf("[loops] listen: %u..%u then %u..%u\n", a, f.end, f.start, b);
  std::fflush(stdout);
}

std::string clock(unsigned frame, int rate) {
  if (rate <= 0) {
    return "-";
  }
  const double s = static_cast<double>(frame) / rate;
  char text[32];
  std::snprintf(text, sizeof(text), "%d:%06.3f", static_cast<int>(s / 60), std::fmod(s, 60.0));
  return text;
}

void section(int) {
  if (!on()) {
    return;
  }
  readLoops();
  static bool sTest;
  if (!sTest) {
    sTest = true;
    if (const char* t = SDL_getenv("TTYD_LOOP_FIND"); t != nullptr && t[0] != '\0') {
      sFile = t;
      findNow(sFile);
    } else if (const char* p = SDL_getenv("TTYD_LOOP_PICK"); p != nullptr && p[0] != '\0') {
      sFile = p; // (picked only: a test's click on Find a loop, "srow:Loop_finder/Find_a_loop")
    }
  }
  portui::hint("Picks a clean loop point for one of your music files by itself: listen to the seam, nudge it, "
               "keep it. Your file isn't changed.");
  static std::vector<std::string> sList;
  static bool sListed;
  if (!sListed || ImGui::Button(portTrLabel("Look for files again##loops"))) {
    sListed = true;
    sList = files();
  }
  if (sList.empty()) {
    portui::hint("No music files in the music folder yet.");
    return;
  }
  ImGui::SetNextItemWidth(ImGui::GetFontSize() * 18.f);
  if (ImGui::BeginCombo(portTrLabel("File##loops"), sFile.empty() ? portTr("Pick a file") : sFile.c_str())) {
    for (const std::string& name : sList) {
      bool kept;
      {
        std::lock_guard<std::mutex> lock(sLoopsLock);
        kept = sLoops.count(name) != 0;
      }
      const std::string label = name + (kept ? std::string("  ·  ") + portTr("loop kept") : std::string());
      if (ImGui::Selectable(label.c_str(), name == sFile)) {
        sFile = name;
        std::lock_guard<std::mutex> lock(sLock);
        sFound = Found();
        sSaid.clear();
      }
    }
    ImGui::EndCombo();
  }
  if (sFile.empty()) {
    return;
  }
  ImGui::BeginDisabled(sBusy);
  if (ImGui::Button(portTrLabel(sBusy ? "Listening for the loop..." : "Find a loop"))) {
    findNow(sFile);
  }
  portui::notePlaceHere("Loop finder/Find a loop");
  ImGui::EndDisabled();
  bool kept;
  {
    std::lock_guard<std::mutex> lock(sLoopsLock);
    kept = sLoops.count(sFile) != 0;
  }
  if (kept) {
    ImGui::SameLine();
    if (ImGui::Button(portTrLabel("Use its own tags"))) {
      {
        std::lock_guard<std::mutex> lock(sLoopsLock);
        sLoops.erase(sFile);
      }
      writeLoops();
      sSaid = portTr("The kept loop is gone: the file loops at its own tags, or as a whole.");
      std::printf("[loops] %s: kept loop taken away\n", sFile.c_str());
      std::fflush(stdout);
    }
  }
  std::lock_guard<std::mutex> lock(sLock);
  Found& f = sFound;
  if (!f.ok && !f.why.empty()) {
    ImGui::TextWrapped("%s", portTr(f.why.c_str()));
  }
  if (f.ok) {
    ImGui::TextWrapped(portTr("Loop: %s to %s (of %s), %d%% alike"), clock(f.start, f.rate).c_str(),
                       clock(f.end, f.rate).c_str(), clock(f.length, f.rate).c_str(),
                       static_cast<int>(f.likeness * 100.f + 0.5f));
    if (f.tagEnd > f.tagStart) {
      ImGui::TextDisabled(portTr("Its own tags: %s to %s"), clock(f.tagStart, f.rate).c_str(),
                          clock(f.tagEnd, f.rate).c_str());
    }
    const unsigned step = static_cast<unsigned>(f.rate / 100); // 10 ms
    auto nudge = [&](const char* label, unsigned& v, int dir, unsigned lo, unsigned hi) {
      if (ImGui::Button(portTrLabel(label))) {
        const long long n = static_cast<long long>(v) + dir * static_cast<long long>(step);
        v = static_cast<unsigned>(std::clamp<long long>(n, lo, hi));
      }
    };
    ImGui::TextUnformatted(portTr("Start"));
    ImGui::SameLine();
    nudge("-10 ms##ls", f.start, -1, 0, f.end - 1);
    ImGui::SameLine();
    nudge("+10 ms##ls", f.start, 1, 0, f.end - 1);
    ImGui::SameLine();
    ImGui::TextUnformatted(portTr("End"));
    ImGui::SameLine();
    nudge("-10 ms##le", f.end, -1, f.start + 1, f.length);
    ImGui::SameLine();
    nudge("+10 ms##le", f.end, 1, f.start + 1, f.length);
    if (ImGui::Button(portTrLabel("Listen to the seam"))) {
      listen(f);
    }
    ImGui::SameLine();
    if (ImGui::Button(portTrLabel("Keep this loop"))) {
      {
        std::lock_guard<std::mutex> lk(sLoopsLock);
        sLoops[sFile] = {f.start, f.end};
      }
      writeLoops();
      portDiscoverUsed("loop_finder");
      sSaid = portTr("Kept: the file loops there from the next time it plays.");
      std::printf("[loops] %s: kept %u to %u\n", sFile.c_str(), f.start, f.end);
      std::fflush(stdout);
    }
  }
  if (!sSaid.empty()) {
    ImGui::TextWrapped("%s", sSaid.c_str());
  }
}

const bool sAdded = [] {
  gPortMusicLoopOverride = overrideFor;
  portSettingsAddSection("Audio", "Loop finder", nullptr, 0, section,
                         "loop finder point seam music custom own files ogg wav loopstart repeat nudge");
  portSettingsSetInside("Loop finder", "Music folder");
  return true;
}();

} // namespace
