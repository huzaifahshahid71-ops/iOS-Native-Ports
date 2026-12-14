// Clip that (port/include/port/clip.h): the last moments of play kept in memory, saved as a video on one press.
//
// The keeping: just before each frame is copied out (portClipBeforeCopyDisp, shot_aurora.c, after every other
// capture of that frame), about 30 times a second, the presented picture is asked for (aurora_capture_picture);
// Aurora hands it over a frame or two later on the GPU's thread (onPicture), where it is made small at once
// (four samples of the source for each pixel, letterboxed into the clip's size) and turned into NV12 in one of a
// few spare buffers. A thread of the keeping's own packs each (zlib, fastest) into the ring, the oldest going once
// the ring holds its seconds or its bytes. No spare buffer (the packing behind): that picture is skipped, and the
// clip shows the one before for it. The sound comes from the device's own blocks (hw_pc.c portClipAudioTap, on the
// audio thread): the front pair, at the device's rate, into a ring of its own, each picture stamped with where the
// sound stood when it was asked for.
//
// The press (portClipNow: the binding, the Start menu's key): the ring is taken whole (a fresh one starts after the
// save) and a thread of its own writes the video: 30 frames a second from the first picture's time to the last's,
// each the latest picture by then, unpacked and turned back into RGBA; the sound from the first picture's stamp,
// made 48 kHz; both to the system's encoder (video_export.h portVideoEncoderSystem; Linux: a system ffmpeg). A
// notice says where it went. The keeping waits while a clip is written (memory: only one at a time).
#include "port/clip.h"
#include "port/bindings.h"
#include "port/companion_menu.h"
#include "port/discover.h"
#include "port/labs.h"
#include "port/mem_guard.h"
#include "port/replay.h"
#include "port/savestate.h"
#include "port/settings.h"
#include "port/statesync.h"
#include "port/tr.h"
#include "port/video_export.h"
#include "../file_util.h"

#include <SDL3/SDL.h>
#include <aurora/picture.h>
#include <zlib.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <memory>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern "C" {
extern void (*gPortTestExitWait)(void); // fingerprint_pc.c: a test's quick exit waits for this
int portPlaybillMenuUp(void);      // playbill_aurora.c: the Start menu is open
}

namespace {

constexpr int kFps = 30;
constexpr int kSpare = 3; // NV12 buffers waiting to be packed

int* sOn; // clip_that

// the clip's size and length, by the device (fixed for the run)
struct Shape {
  int w = 848, h = 480; // the video (multiples of 16: every system encoder takes them)
  int seconds = 30;
  size_t budget = 320u << 20; // the packed pictures' bytes at most
};
const Shape& shape() {
  static Shape s;
  static bool sMade;
  if (!sMade) {
    sMade = true;
    const int ram = SDL_GetSystemRAM(); // MB
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    s.w = 640;
    s.h = 368;
    s.seconds = 20;
    s.budget = 96u << 20;
#else
    if (ram > 0 && ram < 12 * 1024) {
      s.w = 640;
      s.h = 368;
      s.budget = 160u << 20;
    }
#endif
    std::printf("[clip] %dx%d, %d s at most, %zu MB (the device: %d MB)\n", s.w, s.h, s.seconds, s.budget >> 20, ram);
    std::fflush(stdout);
  }
  return s;
}

bool settingOn() { return sOn != nullptr && *sOn != 0 && portLabOn("clip_that") != 0; }

// --- the ring ---

struct Picture {
  Uint64 at = 0;           // when it was asked for (ns)
  unsigned long long sound = 0; // the sound's frames so far then
  std::vector<unsigned char> packed;
};

struct Raw {
  Uint64 at;
  unsigned long long sound;
  std::vector<unsigned char> nv12;
};
struct ClipShared {
  std::mutex lock;
  std::condition_variable work;
  std::deque<Picture> ring;
  std::vector<std::vector<unsigned char>> spares; // NV12 buffers free
  std::deque<Raw> queue; // made small, waiting to be packed
  std::vector<short> sound; // a ring of stereo frames
};
// Heap-allocated so detached worker threads never touch destroyed statics on exit().
ClipShared& sClipShared = *new ClipShared;
std::mutex& sLock = sClipShared.lock; // the ring, the spares, the queue, the sound
std::condition_variable& sWork = sClipShared.work;
std::deque<Picture>& sRing = sClipShared.ring;
size_t sRingBytes;
std::vector<std::vector<unsigned char>>& sSpares = sClipShared.spares;
std::deque<Raw>& sQueue = sClipShared.queue;
bool sPackerStarted;

std::atomic<bool> sSaving{false};  // a clip is being written: no keeping meanwhile
std::atomic<bool> sCutShort{false}; // the game is quitting: the clip ends at the picture it is on, closed whole
std::atomic<bool> sAsked{false};   // a picture asked for and not yet answered
std::atomic<Uint64> sAskedAt{0};
std::atomic<unsigned long long> sAskedSound{0};
Uint64 sLastAsk;

// the sound: the front pair at the device's rate, the last seconds + 2
std::vector<short>& sSound = sClipShared.sound;
size_t sSoundAt;           // the next frame's place in it
unsigned long long sSoundTotal; // frames ever (sLock)
std::atomic<unsigned long long> sSoundNow{0};
int sSoundRate;

void packer() {
  for (;;) {
    Raw raw;
    {
      std::unique_lock<std::mutex> lock(sLock);
      sWork.wait(lock, [] { return !sQueue.empty(); });
      raw = std::move(sQueue.front());
      sQueue.pop_front();
    }
    Picture p;
    p.at = raw.at;
    p.sound = raw.sound;
    uLongf n = compressBound(static_cast<uLong>(raw.nv12.size()));
    p.packed.resize(n);
    const bool ok = compress2(p.packed.data(), &n, raw.nv12.data(), static_cast<uLong>(raw.nv12.size()), 1) == Z_OK;
    p.packed.resize(ok ? n : 0);
    p.packed.shrink_to_fit();
    std::lock_guard<std::mutex> lock(sLock);
    sSpares.push_back(std::move(raw.nv12));
    if (!ok || sSaving) {
      continue; // (a clip being written took the ring: this picture is from before the press, dropped)
    }
    const Shape& s = shape();
    sRingBytes += p.packed.size();
    sRing.push_back(std::move(p));
    const Uint64 keep = static_cast<Uint64>(s.seconds) * SDL_NS_PER_SECOND;
    while (!sRing.empty() && (sRingBytes > s.budget || sRing.back().at - sRing.front().at > keep)) {
      sRingBytes -= sRing.front().packed.size();
      sRing.pop_front();
    }
  }
}

// the keeping running now: the setting, and nothing in the way
bool keeping() {
  if (!settingOn() || sSaving || portVideoExporting() || portMemGuardLow()) {
    return false;
  }
  return true;
}

std::atomic<bool> sKeep{false}; // keeping(), as the game's thread last saw it (for the audio thread)

// the device's sound blocks, while the keeping runs
void soundTap(const short* pcm, unsigned frames, int channels, int rate) {
  if (!sKeep || sSaving || channels < 1 || rate <= 0) {
    return;
  }
  std::lock_guard<std::mutex> lock(sLock);
  const size_t ring = static_cast<size_t>(rate) * static_cast<size_t>(shape().seconds + 2);
  if (rate != sSoundRate || sSound.size() != ring * 2) {
    sSoundRate = rate; // (a new device rate: the sound so far no longer fits, begun again)
    sSound.assign(ring * 2, 0);
    sSoundAt = 0;
  }
  for (unsigned i = 0; i < frames; i++) {
    const short l = pcm[static_cast<size_t>(i) * channels];
    const short r = channels > 1 ? pcm[static_cast<size_t>(i) * channels + 1] : l;
    sSound[sSoundAt * 2] = l;
    sSound[sSoundAt * 2 + 1] = r;
    sSoundAt = (sSoundAt + 1) % ring;
  }
  sSoundTotal += frames;
  sSoundNow = sSoundTotal;
}

// --- on the GPU's thread: the picture, made small at once ---

std::vector<unsigned char> sSmall; // (only ever one capture in flight: onPicture's own)

void onPicture(void*, const unsigned char* rgba, unsigned int w, unsigned int h) {
  const Uint64 at = sAskedAt.load();
  const unsigned long long sound = sAskedSound.load();
  sAsked = false;
  if (rgba == nullptr || w < 2 || h < 2 || sSaving) {
    return;
  }
  const Shape& s = shape();
  std::vector<unsigned char> nv12;
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (sSpares.empty()) {
      return; // (the packing is behind: this one skipped)
    }
    nv12 = std::move(sSpares.back());
    sSpares.pop_back();
  }
  // the picture's shape kept, black bars round it
  const double scale = std::min(static_cast<double>(s.w) / w, static_cast<double>(s.h) / h);
  const int dw = std::clamp(static_cast<int>(w * scale) & ~1, 2, s.w);
  const int dh = std::clamp(static_cast<int>(h * scale) & ~1, 2, s.h);
  const int ox = (s.w - dw) / 2 & ~1, oy = (s.h - dh) / 2 & ~1;
  sSmall.assign(static_cast<size_t>(s.w) * s.h * 4, 0);
  const double fx = static_cast<double>(w) / dw, fy = static_cast<double>(h) / dh;
  for (int y = 0; y < dh; y++) {
    const unsigned y0 = std::min(h - 1, static_cast<unsigned>((y + 0.25) * fy));
    const unsigned y1 = std::min(h - 1, static_cast<unsigned>((y + 0.75) * fy));
    const unsigned char* r0 = rgba + static_cast<size_t>(y0) * w * 4;
    const unsigned char* r1 = rgba + static_cast<size_t>(y1) * w * 4;
    unsigned char* o = sSmall.data() + (static_cast<size_t>(oy + y) * s.w + ox) * 4;
    for (int x = 0; x < dw; x++, o += 4) {
      const size_t x0 = std::min<size_t>(w - 1, static_cast<size_t>((x + 0.25) * fx)) * 4;
      const size_t x1 = std::min<size_t>(w - 1, static_cast<size_t>((x + 0.75) * fx)) * 4;
      for (int c = 0; c < 3; c++) {
        o[c] = static_cast<unsigned char>((r0[x0 + c] + r0[x1 + c] + r1[x0 + c] + r1[x1 + c] + 2) / 4);
      }
      o[3] = 255;
    }
  }
  nv12.resize(static_cast<size_t>(s.w) * s.h * 3 / 2);
  portVideoRgbaToNv12(sSmall.data(), s.w, s.h, nv12.data());
  {
    std::lock_guard<std::mutex> lock(sLock);
    sQueue.push_back(Raw{at, sound, std::move(nv12)});
  }
  sWork.notify_one();
}

// --- the save ---

void nv12ToRgba(const unsigned char* nv12, int w, int h, unsigned char* rgba) {
  const unsigned char* uv = nv12 + static_cast<size_t>(w) * h;
  for (int y = 0; y < h; y++) {
    const unsigned char* yy = nv12 + static_cast<size_t>(y) * w;
    const unsigned char* c = uv + static_cast<size_t>(y / 2) * w;
    unsigned char* o = rgba + static_cast<size_t>(y) * w * 4;
    for (int x = 0; x < w; x++, o += 4) {
      // BT.709, the video range (portVideoRgbaToNv12's, backwards)
      const int Y = (yy[x] - 16) * 298;
      const int U = c[x & ~1] - 128, V = c[(x & ~1) + 1] - 128;
      o[0] = static_cast<unsigned char>(std::clamp((Y + 459 * V + 128) >> 8, 0, 255));
      o[1] = static_cast<unsigned char>(std::clamp((Y - 55 * U - 136 * V + 128) >> 8, 0, 255));
      o[2] = static_cast<unsigned char>(std::clamp((Y + 541 * U + 128) >> 8, 0, 255));
      o[3] = 255;
    }
  }
}

std::mutex sSaidLock;
std::string sSaid, sSaidEnglish; // the save's result, said on the game's thread (the notice)
std::atomic<bool> sSaidReady{false};

void say(const std::string& shown, const std::string& english) {
  std::lock_guard<std::mutex> lock(sSaidLock);
  sSaid = shown;
  sSaidEnglish = english;
  sSaidReady = true;
}

std::string clipPath() {
  SDL_Time now = 0;
  SDL_GetCurrentTime(&now);
  SDL_DateTime t{};
  SDL_TimeToDateTime(now, &t, true);
  char name[64];
  std::snprintf(name, sizeof(name), "Clip %04d-%02d-%02d %02d-%02d-%02d.mp4", t.year, t.month, t.day, t.hour, t.minute,
                t.second);
  return portfile::join(portVideoFolder(), name);
}

void writer(std::deque<Picture> ring, std::vector<short> sound, int rate) {
  const Shape& s = shape();
  const std::string path = clipPath();
  SDL_CreateDirectory(portVideoFolder());
  PortVideoEncoder enc{};
  char err[512] = "";
  bool open = portVideoEncoderSystem(&enc, path.c_str(), s.w, s.h, kFps, err, sizeof(err)) != 0;
#if defined(__linux__) && !defined(__ANDROID__)
  if (!open) {
    err[0] = '\0';
    open = portVideoEncoderFfmpeg(&enc, path.c_str(), s.w, s.h, kFps, err, sizeof(err)) != 0;
  }
#endif
  std::printf("[clip] writer: encoder %s%s%s, %zu pictures\n", open ? "open" : "not open", err[0] != '\0' ? ": " : "",
              err, ring.size());
  std::fflush(stdout);
  if (!open) {
    std::printf("[clip] no encoder: %s\n", err);
    std::fflush(stdout);
    say(portTr("The clip couldn't be saved: this device has no video encoder Paper Cut can use."),
        "The clip couldn't be saved: this device has no video encoder Paper Cut can use.");
    sSaving = false;
    return;
  }
  const Uint64 t0 = ring.front().at, t1 = ring.back().at;
  const unsigned frames = static_cast<unsigned>((t1 - t0) * kFps / SDL_NS_PER_SECOND) + 1;
  std::vector<unsigned char> nv12(static_cast<size_t>(s.w) * s.h * 3 / 2), rgba(static_cast<size_t>(s.w) * s.h * 4);
  size_t shown = SIZE_MAX, at = 0;
  bool ok = true;
  const Uint64 began = SDL_GetTicksNS();
  std::printf("[clip] writer: %u frames to write\n", frames);
  std::fflush(stdout);
  // the sound: from the first picture's place, as long as the video, made 48 kHz (linear between frames), given
  // to the encoder a frame's worth after each picture. Interleaved, as the replay export does: Media Foundation's
  // sink writer holds a stream that runs ahead of the other (its throttling), and with every picture first and the
  // sound after it waited about half a second on each picture (nx_s9: 302 frames, 82 s for the first 150)
  const unsigned long long want48 = static_cast<unsigned long long>(frames) * PORT_VIDEO_AUDIO_RATE / kFps;
  const size_t have = sound.size() / 2;
  unsigned long long given = 0;
  std::vector<short> out;
  out.reserve(9600);
  auto soundTo = [&](unsigned long long upTo) {
    for (; given < upTo && given < want48; given++) {
      const double src = static_cast<double>(given) * rate / PORT_VIDEO_AUDIO_RATE;
      const size_t a = static_cast<size_t>(src);
      const double k = src - a;
      for (int c = 0; c < 2; c++) {
        const double x0 = a < have ? sound[a * 2 + c] : 0, x1 = a + 1 < have ? sound[(a + 1) * 2 + c] : x0;
        out.push_back(static_cast<short>(std::clamp(x0 + (x1 - x0) * k, -32768.0, 32767.0)));
      }
    }
    if (!out.empty()) {
      ok = enc.audio(enc.self, out.data(), static_cast<unsigned>(out.size() / 2)) != 0 && ok;
      out.clear();
    }
  };
  unsigned done = 0; // the pictures written (fewer than frames when the game quits meanwhile: sCutShort)
  for (unsigned f = 0; f < frames && ok && !sCutShort; f++) {
    if (f > 0 && f % 150 == 0) {
      std::printf("[clip] writer: %u of %u frames (%llu ms)\n", f, frames,
                  static_cast<unsigned long long>((SDL_GetTicksNS() - began) / SDL_NS_PER_MS));
      std::fflush(stdout);
    }
    const Uint64 t = t0 + static_cast<Uint64>(f) * SDL_NS_PER_SECOND / kFps;
    while (at + 1 < ring.size() && ring[at + 1].at <= t) {
      at++;
    }
    if (at != shown) {
      uLongf n = static_cast<uLongf>(nv12.size());
      if (uncompress(nv12.data(), &n, ring[at].packed.data(), static_cast<uLong>(ring[at].packed.size())) == Z_OK) {
        nv12ToRgba(nv12.data(), s.w, s.h, rgba.data());
      }
      shown = at;
    }
    ok = enc.video(enc.self, rgba.data(), f) != 0;
    if (ok) {
      soundTo(static_cast<unsigned long long>(f + 1) * PORT_VIDEO_AUDIO_RATE / kFps);
      done = f + 1;
    }
  }
  if (ok && done == frames) {
    soundTo(want48);
  } else if (ok) {
    std::printf("[clip] writer: the game is quitting: the clip ends at %u of %u frames\n", done, frames);
    std::fflush(stdout);
  }
  ok = ok && done > 0;
  const unsigned long long ms = (SDL_GetTicksNS() - began) / SDL_NS_PER_MS;
  std::printf("[clip] writer: pictures and sound in (%s, %llu ms, %.1f ms a frame), closing\n",
              ok ? "ok" : "the encoder stopped", ms, frames > 0 ? static_cast<double>(ms) / frames : 0.0);
  std::fflush(stdout);
  err[0] = '\0';
  ok = enc.close(enc.self, ok ? 1 : 0, err, sizeof(err)) != 0 && ok;
  const double secs = static_cast<double>(done) / kFps;
  std::printf("[clip] %s: %u frames (%.1f s), %s%s%s\n", ok ? "saved" : "failed", done, secs, path.c_str(),
              err[0] != '\0' ? ": " : "", err);
  std::fflush(stdout);
  if (ok) {
    say(portTrf("Clip saved (%d s): %s", static_cast<int>(secs + 0.5), path.c_str()),
        "Clip saved: " + path);
  } else {
    SDL_RemovePath(path.c_str());
    say(portTr("The clip couldn't be saved: the encoder stopped."), "The clip couldn't be saved: the encoder stopped.");
  }
  sSaving = false;
}

// a test's quick exit: the whole clip waited for (a minute at most), as the test checks it
void waitForClipWhole() {
  if (!sSaving) {
    return;
  }
  for (int i = 0; i < 600 && sSaving; i++) {
    SDL_Delay(100);
  }
  std::printf("[clip] the test's exit waited: %s\n", sSaving ? "still writing (a minute passed)" : "written");
  std::fflush(stdout);
}

// the game going while a clip is written: a short wait for it to finish (2 s), then the clip ends at the picture
// it is on and its file is closed whole (a shorter clip, never a broken file); the quit never looks hung
void waitForClip() {
  if (!sSaving) {
    return;
  }
  std::printf("[clip] the game waits for the clip being written\n");
  std::fflush(stdout);
  for (int i = 0; i < 20 && sSaving; i++) {
    SDL_Delay(100);
  }
  if (sSaving) {
    sCutShort = true;
    for (int i = 0; i < 50 && sSaving; i++) { // (the encoder's close: well under a second as a rule)
      SDL_Delay(100);
    }
  }
  std::printf("[clip] the wait is over: %s\n",
              !sSaving ? (sCutShort ? "written, ended early" : "written") : "still closing (5 s passed)");
  std::fflush(stdout);
}

// the game's thread, each frame: the result said; a test's press
void watch(int) {
  if (sSaidReady.exchange(false)) {
    std::string shown, english;
    {
      std::lock_guard<std::mutex> lock(sSaidLock);
      shown = sSaid;
      english = sSaidEnglish;
    }
    portSaveStateNoticeMade(shown.c_str(), english.c_str());
  }
  // (counted here: the input script's frame count runs only with a script)
  static const char* sAt = SDL_getenv("TTYD_CLIP_AT");
  static bool sPressed;
  static unsigned sFrames;
  sFrames++;
  if (sAt != nullptr && !sPressed && sFrames >= static_cast<unsigned>(std::atoi(sAt))) {
    sPressed = true;
    portClipNow();
  }
  // the tap set while the setting is on (none otherwise: the device's blocks untouched)
  sKeep = keeping();
  portClipAudioTap = settingOn() ? soundTap : nullptr;
  static bool sUsed;
  if (!sUsed && settingOn()) {
    sUsed = true;
    portDiscoverUsed("clip_that");
  }
}

int clipAction(int, int repeat) {
  if (!settingOn()) {
    return 0; // (the key or button is nobody's while it is off)
  }
  if (!repeat) {
    portClipNow();
  }
  return 1;
}

const bool sAdded = [] {
  sOn = portSettingsDeclare("clip_that", 0, 0, 1);
  portSettingsAddToggle("Tools", "Clip that",
                        "Keeps the last 30 seconds of play: {CLIP} or the Start menu's Clip that key saves them as a "
                        "video in the Videos folder.",
                        0, "clip_that", "clip video record last seconds share instant replay save mp4 moment");
  portBindingsSetHandler(PORT_BIND_CLIP, clipAction);
  portSettingsAddOverlay(watch, nullptr);
  return true;
}();

} // namespace

extern "C" int portClipActive(void) { return keeping() ? 1 : 0; }

extern "C" int portClipShown(void) {
  return settingOn() && !portStateSyncOn() && !gPortCompanionMenu ? 1 : 0;
}

extern "C" void portClipBeforeCopyDisp(void) {
  if (!keeping() || portPlaybillMenuUp() || sAsked) {
    return;
  }
  const Uint64 now = SDL_GetTicksNS();
  if (now - sLastAsk < SDL_NS_PER_SECOND / kFps - SDL_NS_PER_MS * 2) {
    return;
  }
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (!sPackerStarted) {
      sPackerStarted = true;
      const Shape& s = shape();
      for (int i = 0; i < kSpare; i++) {
        sSpares.emplace_back(static_cast<size_t>(s.w) * s.h * 3 / 2);
      }
      std::thread(packer).detach(); // (never waited for: it sleeps while nothing comes)
    }
    if (sSpares.empty()) {
      return;
    }
  }
  sAskedAt = now;
  sAskedSound = sSoundNow.load();
  sAsked = true;
  if (aurora_capture_picture(onPicture, nullptr)) {
    sLastAsk = now;
  } else {
    sAsked = false; // (another capture this frame: the next one)
  }
}

extern "C" int portClipNow(void) {
  auto refuse = [](const char* why) {
    std::printf("[clip] not now: %s\n", why);
    std::fflush(stdout);
    portSaveStateNotice(why);
    return 0;
  };
  if (!settingOn()) {
    return refuse("Clip that is off: Settings, Tools, Editors.");
  }
  if (portMemGuardLow()) {
    return refuse("Clip that is off: this device is short of memory.");
  }
  if (portVideoExporting()) {
    return refuse("Not while a replay is saved as a video.");
  }
  if (sSaving) {
    return refuse("A clip is being saved: a moment.");
  }
  std::deque<Picture> ring;
  std::vector<short> sound;
  int rate = 0;
  {
    std::lock_guard<std::mutex> lock(sLock);
    if (sRing.size() < 2) {
      return refuse("Nothing to clip yet: play a moment first.");
    }
    sSaving = true;
    ring.swap(sRing);
    sRingBytes = 0;
    // the sound from the first picture's stamp to now, oldest first
    rate = sSoundRate > 0 ? sSoundRate : 48000;
    const size_t size = sSound.size() / 2;
    const unsigned long long from = ring.front().sound;
    const unsigned long long frames = size == 0 || sSoundTotal <= from ? 0 : std::min<unsigned long long>(sSoundTotal - from, size);
    sound.resize(static_cast<size_t>(frames) * 2);
    for (unsigned long long i = 0; i < frames; i++) {
      const size_t at = (sSoundAt + size - static_cast<size_t>(frames) + static_cast<size_t>(i)) % size;
      sound[static_cast<size_t>(i) * 2] = sSound[at * 2];
      sound[static_cast<size_t>(i) * 2 + 1] = sSound[at * 2 + 1];
    }
  }
  std::printf("[clip] saving %zu pictures\n", ring.size());
  std::fflush(stdout);
  // the game quit while a clip is written: a player's quit (atexit) waits 2 s, then the clip ends early, closed
  // whole (waitForClip); a test's quick exit (_Exit: gPortTestExitWait) waits for all of it, a minute at most
  static const bool sWaitAtExit = [] {
    std::atexit(waitForClip);
    gPortTestExitWait = waitForClipWhole;
    return true;
  }();
  (void)sWaitAtExit;
  portSaveStateNotice("Saving the clip...");
  std::thread(writer, std::move(ring), std::move(sound), rate).detach(); // (its end: sSaving false, said by watch)
  return 1;
}
