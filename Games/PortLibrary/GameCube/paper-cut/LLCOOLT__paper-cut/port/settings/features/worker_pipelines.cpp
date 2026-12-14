// Custom draws' pipelines built on the main thread (or, behind a remake room's cover, a thread of their own) (port/include/port/worker_pipelines.h)

#include "port/worker_pipelines.h"

#include "port/bg_write.h"
#include "port/build_id.h"
#include "../hd/remake_3d_api/room_lit_hold.h"

#include <SDL3/SDL_log.h>

#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <mutex>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <set>
#include <string>
#include <thread>
#include <tuple>
#include <utility>
#include <vector>

namespace wpipe {
namespace {

std::mutex& registryMutex() {
  static std::mutex m;
  return m;
}

std::vector<Cache*>& registry() {
  static std::vector<Cache*> r;
  return r;
}

uint64_t keyOf(uint64_t layoutKey, int variant) {
  return layoutKey ^ (static_cast<uint64_t>(static_cast<uint32_t>(variant)) * 0x9E3779B97F4A7C15ull);
}

// one error scope's answer for a pipeline just built
struct ScopeWait {
  Cache* cache;
  uint64_t key;
};

void popInto(const wgpu::Device& dev, Cache* cache, uint64_t key) {
  dev.PopErrorScope(
      wgpu::CallbackMode::AllowSpontaneous,
      [](wgpu::PopErrorScopeStatus status, wgpu::ErrorType type, wgpu::StringView message, ScopeWait* w) {
        if (status == wgpu::PopErrorScopeStatus::Success && type != wgpu::ErrorType::NoError) {
          std::string why(message.data != nullptr ? message.data : "",
                          message.data == nullptr || message.length == WGPU_STRLEN ? 0 : message.length);
          why = why.substr(0, why.find('\n')); // (the first line: Dawn's own, then its long context)
          w->cache->refuse(w->key, why.c_str());
        }
        delete w;
      },
      new ScopeWait{cache, key});
}

// one build at a time across the pump and the ahead thread (the builders make their shared device objects once,
// unguarded in places): the pump waits for the ahead thread's build in hand, which pauses between builds
std::mutex& buildMutex() {
  static std::mutex m;
  return m;
}

// AHEAD (worker_pipelines.h): the pipelines built, noted in the cache folder for the next run
struct Noted {
  std::string cache;
  int variant;
  aurora::gfx::RenderTargetLayout layout;
};
std::mutex sNoteMutex;
std::string sNotePath;               // (empty: no notes, ahead off)
std::vector<std::string> sNoteLines; // every line known (this run's builds and the last run's notes)
std::set<std::string> sNoteSet;
bool sNoteDirty = false;
constexpr size_t kNoteMax = 512;
std::atomic<bool> sAheadRunning{false};
// (Preparing graphics waits for these too: portWorkerPipelinesAheadLeft) the ahead entries queued, and those done
std::atomic<unsigned> sAheadQueued{0}, sAheadDone{0};
// The notes' first line: "# built <build> <GPU and driver>", written once a run's ahead pass built them all. A start
// whose notes carry this run's line has them in Dawn's cache already (port/patches/aurora/0128: kept by the prune), so
// Preparing graphics doesn't wait for them: they build behind the title, and a room's fade in is held for any it asks
// for first (portWorkerPipelinesCoverHold). Any other start (a fresh install, a new build, a new GPU or driver, a run
// that ended before its pass did) waits as before. (12-11: an AYN Thor showed the stage 12 s at every start)
std::string sNoteStamp;              // this run's line
bool sNoteStamped = false;           // the notes carry it (read so, or this run's pass built them all)
std::atomic<bool> sAheadFresh{false}; // this run's ahead entries are new to the cache: Preparing graphics waits
// the queue's order (Cache::Entry::seq): a fade's hold waits for those its room asked for at first (queuedUpTo)
std::atomic<uint64_t> sQueueSeq{0};
// (a fade in held for its pipelines: the ahead thread pauses, its builds, not asked for, never ahead of the hold's)
std::atomic<bool> sAheadYield{false};
// the threads of this file that build (the ahead builder, the cover's builder): how many run now, and a count that
// steps whenever one starts or ends (portWorkerPipelinesThreads: the in-between frames' audit leaves the globals
// these threads write out of its comparison while they run)
std::atomic<int> sThreadsActive{0};
std::atomic<unsigned> sThreadEpoch{0};
void threadMark(int delta) {
  sThreadsActive.fetch_add(delta);
  sThreadEpoch.fetch_add(1);
}
thread_local bool sOnBuilder = false; // (the cover's builder thread: portWorkerPipelinesAsync)

bool aheadOn() {
  const char* e = std::getenv("TTYD_WPIPE_AHEAD");
  return e == nullptr || std::strcmp(e, "0") != 0;
}

std::string noteLine(const char* cache, int variant, const aurora::gfx::RenderTargetLayout& l) {
  std::string s = std::string(cache) + " " + std::to_string(variant) + " " + std::to_string(l.key) + " " +
                  std::to_string(l.colorAttachmentCount);
  for (uint32_t i = 0; i < l.colorAttachmentCount && i < l.colorAttachments.size(); ++i) {
    const auto& a = l.colorAttachments[i];
    s += " " + std::to_string(static_cast<uint32_t>(a.semantic)) + " " + std::to_string(static_cast<uint32_t>(a.format));
  }
  s += " " + std::to_string(static_cast<uint32_t>(l.depthStencilFormat)) + " " + std::to_string(l.sampleCount);
  return s;
}

bool noteParse(const std::string& line, Noted& out) {
  char name[128];
  int variant = 0, n = 0;
  unsigned long long key = 0;
  unsigned count = 0;
  if (std::sscanf(line.c_str(), "%127s %d %llu %u%n", name, &variant, &key, &count, &n) != 4 ||
      count > aurora::gfx::MaxColorAttachments) {
    return false;
  }
  aurora::gfx::RenderTargetLayout l{};
  l.key = key;
  l.colorAttachmentCount = count;
  const char* p = line.c_str() + n;
  for (unsigned i = 0; i < count; ++i) {
    unsigned sem = 0, fmt = 0;
    int m = 0;
    if (std::sscanf(p, "%u %u%n", &sem, &fmt, &m) != 2) {
      return false;
    }
    p += m;
    l.colorAttachments[i].semantic = static_cast<aurora::gfx::ColorAttachmentSemantic>(sem);
    l.colorAttachments[i].format = static_cast<wgpu::TextureFormat>(fmt);
  }
  unsigned depth = 0, samples = 0;
  if (std::sscanf(p, "%u %u", &depth, &samples) != 2 || (samples != 1 && samples != 4)) {
    return false;
  }
  l.depthStencilFormat = static_cast<wgpu::TextureFormat>(depth);
  l.sampleCount = samples;
  out = Noted{name, variant, l};
  return true;
}

void noteBuilt(const char* cache, int variant, const aurora::gfx::RenderTargetLayout& layout) {
  std::lock_guard lock{sNoteMutex};
  if (sNotePath.empty()) {
    return;
  }
  std::string line = noteLine(cache, variant, layout);
  if (sNoteSet.size() < kNoteMax && sNoteSet.insert(line).second) {
    sNoteLines.push_back(std::move(line));
    sNoteDirty = true;
  }
}

void noteWrite() {
  std::string text;
  std::string path;
  {
    std::lock_guard lock{sNoteMutex};
    if (!sNoteDirty || sNotePath.empty()) {
      return;
    }
    sNoteDirty = false;
    if (sNoteStamped && !sNoteStamp.empty()) {
      text += sNoteStamp;
      text += '\n';
    }
    for (const std::string& l : sNoteLines) {
      text += l;
      text += '\n';
    }
    path = sNotePath;
  }
  // (written off the game thread, whole: a room's first frames built a dozen custom pipelines and wrote the notes
  // file again after each, 1.5 s of a room change's game thread in the writes on a PC, 12-05)
  portBgReplace(path.c_str(), text.data(), text.size());
}

// one ahead entry's error scopes: a layout the device refuses (another setting's) is dropped, never refused (that
// turned the cache's draws off): a draw that asks for it later queues it as usual
void aheadPop(const wgpu::Device& dev, Cache* cache, uint64_t key) {
  dev.PopErrorScope(
      wgpu::CallbackMode::AllowSpontaneous,
      [](wgpu::PopErrorScopeStatus status, wgpu::ErrorType type, wgpu::StringView, ScopeWait* w) {
        if (status == wgpu::PopErrorScopeStatus::Success && type != wgpu::ErrorType::NoError) {
          w->cache->aheadDrop(w->key);
        }
        delete w;
      },
      new ScopeWait{cache, key});
}

#include "worker_pipelines_seed.inc"

} // namespace

bool Cache::aheadQueue(const aurora::gfx::RenderTargetLayout& layout, int variant) {
  const uint64_t key = keyOf(layout.key, variant);
  std::lock_guard lock{mMutex};
  if (mEntries.count(key) != 0) {
    return false;
  }
  Entry e;
  e.state = State::Ahead;
  e.variant = variant;
  e.layout = layout;
  mEntries.emplace(key, std::move(e));
  return true;
}

bool Cache::aheadBuildOne(const wgpu::Device& dev) {
  uint64_t key = 0;
  Entry e;
  {
    std::lock_guard lock{mMutex};
    auto it = mEntries.begin();
    while (it != mEntries.end() && !(it->second.state == State::Ahead && !it->second.pipeline)) {
      ++it;
    }
    if (it == mEntries.end()) {
      return false;
    }
    key = it->first;
    e = it->second;
  }
  wgpu::RenderPipeline p;
  {
    std::lock_guard build{buildMutex()};
    dev.PushErrorScope(wgpu::ErrorFilter::Internal);
    dev.PushErrorScope(wgpu::ErrorFilter::OutOfMemory);
    dev.PushErrorScope(wgpu::ErrorFilter::Validation);
    p = mBuild(dev, e.layout, e.variant);
    {
      std::lock_guard lock{mMutex};
      const auto it = mEntries.find(key);
      // (Queued: a draw asked for it meanwhile; this build serves it, the pump's own is left unused)
      if (it != mEntries.end() && (it->second.state == State::Ahead || it->second.state == State::Queued) &&
          !it->second.pipeline) {
        if (p) {
          it->second.pipeline = p;
          it->second.state = State::Ready;
        } else if (it->second.state == State::Ahead) {
          mEntries.erase(it);
        }
      }
    }
    aheadPop(dev, this, key);
    aheadPop(dev, this, key);
    aheadPop(dev, this, key);
  }
  return true;
}

void Cache::aheadDrop(uint64_t key) {
  std::lock_guard lock{mMutex};
  const auto it = mEntries.find(key);
  if (it != mEntries.end() && (it->second.state == State::Ready || it->second.state == State::Ahead)) {
    mEntries.erase(it); // (a draw that asks again queues it for the pump)
  }
}

Cache::Cache(const char* name, Build build) : mName(name), mBuild(build) {
  std::lock_guard lock{registryMutex()};
  registry().push_back(this);
}

wgpu::RenderPipeline Cache::get(const aurora::gfx::DrawContext& ctx, int variant) {
  const uint64_t key = keyOf(ctx.layout.key, variant);
  std::lock_guard lock{mMutex};
  const auto it = mEntries.find(key);
  if (it == mEntries.end()) {
    Entry e;
    e.variant = variant;
    e.layout = ctx.layout;
    e.seq = sQueueSeq.fetch_add(1) + 1;
    mEntries.emplace(key, std::move(e));
    return {};
  }
  if (it->second.state == State::Ahead) {
    it->second.state = State::Queued; // (a draw wants it before the ahead thread got to it: the pump builds it now)
    it->second.seq = sQueueSeq.fetch_add(1) + 1;
  }
  return it->second.state == State::Ready ? it->second.pipeline : wgpu::RenderPipeline{};
}

bool Cache::settled(const aurora::gfx::DrawContext& ctx, int variant) {
  const uint64_t key = keyOf(ctx.layout.key, variant);
  std::lock_guard lock{mMutex};
  const auto it = mEntries.find(key);
  if (it == mEntries.end()) {
    Entry e;
    e.variant = variant;
    e.layout = ctx.layout;
    e.seq = sQueueSeq.fetch_add(1) + 1;
    mEntries.emplace(key, std::move(e));
    return false;
  }
  if (it->second.state == State::Ahead) {
    it->second.state = State::Queued; // (wanted now: the pump builds it at this frame's end)
    it->second.seq = sQueueSeq.fetch_add(1) + 1;
  }
  return it->second.state == State::Ready || it->second.state == State::Refused;
}

void Cache::refuse(uint64_t key, const char* why) {
  std::lock_guard lock{mMutex};
  const auto it = mEntries.find(key);
  if (it == mEntries.end() || it->second.state == State::Refused) {
    return;
  }
  it->second.state = State::Refused;
  it->second.pipeline = nullptr;
  if (!mRefused) {
    SDL_Log("[pipelines] %s: the device refused a pipeline, that draw is off: %s", mName, why);
  }
  mRefused = true;
}

unsigned Cache::queuedCount() const {
  std::lock_guard lock{mMutex};
  unsigned n = 0;
  for (const auto& [key, e] : mEntries) {
    n += e.state == State::Queued && !e.pipeline ? 1u : 0u;
  }
  return n;
}

unsigned Cache::queuedUpTo(uint64_t seq) const {
  std::lock_guard lock{mMutex};
  unsigned n = 0;
  for (const auto& [key, e] : mEntries) {
    n += e.state == State::Queued && !e.pipeline && e.seq <= seq ? 1u : 0u;
  }
  return n;
}

bool Cache::refused() const {
  std::lock_guard lock{mMutex};
  return mRefused;
}

void Cache::pump(const wgpu::Device& dev) {
  std::vector<std::pair<uint64_t, Entry>> todo;
  {
    std::lock_guard lock{mMutex};
    for (const auto& [key, e] : mEntries) {
      if (e.state == State::Queued && !e.pipeline) {
        todo.emplace_back(key, e);
      }
    }
  }
  if (todo.empty()) {
    return;
  }
  // (a draw waits for these: the ahead thread's build in hand, if any, is waited for, never a frame more)
  std::lock_guard build{buildMutex()};
  for (auto& [key, e] : todo) {
    {
      std::lock_guard lock{mMutex};
      const auto it = mEntries.find(key);
      if (it == mEntries.end() || it->second.state != State::Queued || it->second.pipeline) {
        continue; // (the ahead thread built it meanwhile)
      }
    }
    // (three scopes: a validation error, running out of memory, or the driver failing the compile)
    dev.PushErrorScope(wgpu::ErrorFilter::Internal);
    dev.PushErrorScope(wgpu::ErrorFilter::OutOfMemory);
    dev.PushErrorScope(wgpu::ErrorFilter::Validation);
    const auto t0 = std::chrono::steady_clock::now();
    wgpu::RenderPipeline p = mBuild(dev, e.layout, e.variant);
    // (a slow one said: which custom draw's pipeline, where, and how long)
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    if (ms >= 50.0) {
      std::printf("[pipelines] %s variant %d (layout %016llx): built %s in %.0f ms\n", mName, e.variant,
                  (unsigned long long)e.layout.key, sOnBuilder ? "behind the cover" : "on the game thread", ms);
    }
    {
      std::lock_guard lock{mMutex};
      const auto it = mEntries.find(key);
      if (it != mEntries.end() && it->second.state == State::Queued) {
        if (p) {
          it->second.pipeline = p;
          it->second.state = State::Ready;
        } else {
          it->second.state = State::Refused;
          if (!mRefused) {
            SDL_Log("[pipelines] %s: no pipeline made, that draw is off", mName);
          }
          mRefused = true;
        }
      }
    }
    if (p) {
      noteBuilt(mName, e.variant, e.layout);
    }
    popInto(dev, this, key);
    popInto(dev, this, key);
    popInto(dev, this, key);
  }
}

} // namespace wpipe

namespace {
std::string sCacheDir;

// (first frame) the last run's notes read and queued, built on a thread one by one
void aheadStart(const std::vector<wpipe::Cache*>& caches, const wgpu::Device& dev) {
  using namespace wpipe;
  if (sCacheDir.empty() || !aheadOn()) {
    return;
  }
  std::vector<Noted> notes;
  {
    // this run's stamp: the build, and the GPU and its driver (Dawn's cache keys change with them)
    std::string stamp = std::string("# built ") + portBuildVersion();
    wgpu::AdapterInfo info{};
    if (dev.GetAdapter().GetInfo(&info) == wgpu::Status::Success) {
      char ids[48];
      std::snprintf(ids, sizeof ids, " %04x:%04x ", info.vendorID, info.deviceID);
      stamp += ids;
      stamp += std::string(info.description.data != nullptr ? info.description.data : "",
                           info.description.data == nullptr || info.description.length == WGPU_STRLEN
                               ? 0
                               : info.description.length);
    }
    for (char& ch : stamp) {
      ch = ch == '\n' || ch == '\r' ? ' ' : ch;
    }
    if (stamp.size() > 400) {
      stamp.resize(400); // (the notes' lines are read 512 bytes at most)
    }
    std::lock_guard lock{sNoteMutex};
    sNoteStamp = stamp;
    sNotePath = sCacheDir + "/custom_pipelines.txt";
    if (FILE* f = std::fopen(sNotePath.c_str(), "rb"); f != nullptr) {
      char buf[512];
      while (std::fgets(buf, sizeof buf, f) != nullptr) {
        std::string line = buf;
        while (!line.empty() && (line.back() == '\n' || line.back() == '\r')) {
          line.pop_back();
        }
        if (line.rfind("# built ", 0) == 0) {
          sNoteStamped = line == sNoteStamp;
          continue;
        }
        Noted n;
        if (sNoteSet.size() < kNoteMax && noteParse(line, n) && sNoteSet.insert(line).second) {
          sNoteLines.push_back(line);
          notes.push_back(std::move(n));
        }
      }
      std::fclose(f);
    }
  }
  // a fresh install (no notes yet) and a cache new to this version: the seed's lines too, after the notes' own (a
  // first room asked for 37 of them on its first frame, 16 s of one frame on the game thread, 12-06)
  for (const char* line : kSeed) {
    Noted n;
    if (noteParse(line, n)) {
      notes.push_back(std::move(n));
    }
  }
  size_t queued = 0;
  for (const Noted& n : notes) {
    for (Cache* c : caches) {
      if (n.cache == c->name()) {
        queued += c->aheadQueue(n.layout, n.variant) ? 1 : 0;
        break;
      }
    }
  }
  if (queued == 0) {
    return;
  }
  {
    std::lock_guard lock{sNoteMutex};
    sAheadFresh = !sNoteStamped;
  }
  SDL_Log("[pipelines] ahead: %zu custom draws' pipelines to build ahead, %s", queued,
          sAheadFresh.load() ? "new to this build, GPU or driver (Preparing graphics waits for them)"
                             : "built by an earlier run of this build (in the background, Preparing graphics doesn't wait)");
  sAheadQueued = static_cast<unsigned>(queued);
  sAheadRunning = true;
  wpipe::threadMark(1);
  std::thread([caches, dev, queued] {
    const auto t0 = std::chrono::steady_clock::now();
    size_t built = 0;
    for (Cache* c : caches) {
      for (;;) {
        while (sAheadYield.load()) {
          std::this_thread::sleep_for(std::chrono::milliseconds(4));
        }
        if (!c->aheadBuildOne(dev)) {
          break;
        }
        built++;
        sAheadDone.fetch_add(1);
        std::this_thread::sleep_for(std::chrono::milliseconds(2)); // (the pump's turn, if it waits)
      }
    }
    const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
    SDL_Log("[pipelines] ahead: %zu of %zu custom draws' pipelines built ahead (the last run's notes, the seed) in "
            "%.0f ms",
            built, queued, ms);
    {
      std::lock_guard lock{sNoteMutex};
      if (!sNoteStamped && !sNotePath.empty()) {
        sNoteStamped = true; // (all built: the next start finds them in the cache)
        sNoteDirty = true;
      }
    }
    sAheadDone = sAheadQueued.load();
    sAheadRunning = false;
    wpipe::threadMark(-1);
  }).detach();
}
// While a remake room's cover holds (portWorkerPipelinesAsync, 12-05): the pump's builds go to a thread of their
// own, not the game thread's frame. A first visit's (or a first run's) room asked for a hundred custom pipelines in
// its first covered frame and the game thread built them one by one in it (a PC: 21.8 s in one frame, nothing else of
// the room loading meanwhile). Now the game thread's frames go on (models, textures, maps, Aurora's own pipelines on
// its compile threads) while this thread builds, one at a time under the same build lock as before; the cover holds
// until none is left (portWorkerPipelinesWaiting). Outside a cover the pump builds on the game thread as before (a
// draw's pipeline ready the next frame). $TTYD_WPIPE_ASYNC=0: always on the game thread
std::atomic<bool> sAsync{false};
std::mutex sBuilderMutex;
std::condition_variable sBuilderCv;
bool sBuilderStarted = false; // (detached: it waits on its condition for the run's length)
bool sBuilderBusy = false;
std::vector<wpipe::Cache*> sBuilderCaches;
wgpu::Device sBuilderDev;

bool envOff0(const char* k) {
  const char* e = std::getenv(k);
  return e != nullptr && std::strcmp(e, "0") == 0;
}

// Any room's fade (12-06): a fresh install's first room (a disc room in the remake look's light) asked for 37 custom
// pipelines in its first frame, under the fade in, and the game thread built them all in that frame (16 s on a PC; a
// phone's system closes an app that long unanswering). Now, while a fade hides the picture (portFadeCovered: a fade
// out that ended, a fade in at its first tenth), the queued ones go to the builder thread as behind a remake room's
// cover, and the fade in is held closed until none is left (portWorkerPipelinesCoverHold, at most kFadeHoldMs): the
// room is first seen whole, and the fade plays as ever. Game thread only. $TTYD_WPIPE_ASYNC=0: on the game thread
//
// What it waits for (12-07: a battle's fade in stayed black long after its menu was up, its first strike played
// unseen): the set asked for until the fade in's first kFadeSetFrames held frames, never the ones the frames after
// add (a battle's units, decals and reflections behind the black asked one after another, and each kept the hold);
// the ahead thread pauses while it holds (its builds, not asked for, waited ahead of the hold's under the build lock);
// once let go it is not taken again until the picture shows; and a press lets it go (fadedrv.c: the game goes on
// behind a fade, a battle's menu or Mario's control never played blind)
constexpr double kFadeHoldMs = 45000.0;
constexpr unsigned kFadeSetFrames = 4;
bool sFadeHold = false;
bool sFadeHoldSpent = false; // (let go: not again until the fade no longer covers)
std::chrono::steady_clock::time_point sFadeHoldT0;
unsigned sFadeHoldAsked = 0;
unsigned sPumpFrame = 0;        // (the pump's frames: the game thread's)
bool sFadeInAsked = false;      // a fade in asked to be held (portWorkerPipelinesCoverHold) ...
unsigned sFadeInFrame0 = 0;     // ... first at this pump frame
uint64_t sFadeHoldSeq = 0;      // the set waited for: queued up to here (0: still open, every queued one counts)

void fadeHoldEnd(const char* why, double ms, unsigned left) {
  sFadeHold = false;
  sFadeHoldSpent = sFadeInAsked; // (one let go before any fade in asked: the room's own fade in may still hold)
  wpipe::sAheadYield = false;
  SDL_Log("[pipelines] the fade in held %.0f ms for the custom draws' pipelines its room asked for (%u asked, %u "
          "left: %s)",
          ms, sFadeHoldAsked, left, why);
}

// (game thread) whether the hold holds now: its set built, or its limit, lets it go
bool fadeHoldCheck() {
  if (!sFadeHold) {
    return false;
  }
  if (sFadeInAsked && sFadeHoldSeq == 0 && sPumpFrame - sFadeInFrame0 >= kFadeSetFrames) {
    sFadeHoldSeq = std::max<uint64_t>(wpipe::sQueueSeq.load(), 1); // (the set closed: later asks build, unwaited)
  }
  unsigned left = 0;
  if (sFadeHoldSeq != 0) {
    std::vector<wpipe::Cache*> caches;
    {
      std::lock_guard lock{wpipe::registryMutex()};
      caches = wpipe::registry();
    }
    for (wpipe::Cache* c : caches) {
      left += c->queuedUpTo(sFadeHoldSeq);
    }
  } else {
    left = portWorkerPipelinesWaiting();
  }
  const double ms =
      std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - sFadeHoldT0).count();
  if (left == 0) {
    fadeHoldEnd("its set built", ms, left);
    return false;
  }
  if (ms >= kFadeHoldMs) {
    fadeHoldEnd("its time limit", ms, left);
    return false;
  }
  return true;
}
bool sAheadStarted = false;

void aheadOnce(const std::vector<wpipe::Cache*>& caches, const wgpu::Device& dev) {
  if (!sAheadStarted) {
    sAheadStarted = true;
    aheadStart(caches, dev);
  }
}

void builderLoop() {
  wpipe::sOnBuilder = true;
  for (;;) {
    std::vector<wpipe::Cache*> caches;
    wgpu::Device dev;
    {
      std::unique_lock lock{sBuilderMutex};
      sBuilderCv.wait(lock, [] { return sBuilderBusy; });
      caches = sBuilderCaches;
      dev = sBuilderDev;
    }
    for (wpipe::Cache* c : caches) {
      c->pump(dev);
    }
    {
      std::lock_guard lock{sBuilderMutex};
      sBuilderBusy = false;
    }
    wpipe::threadMark(-1);
    sBuilderCv.notify_all();
  }
}

} // namespace

extern "C" void portWorkerPipelinesInit(const char* cacheDir) {
  sCacheDir = cacheDir != nullptr ? cacheDir : "";
}

extern "C" void portWorkerPipelinesPump(void) {
  std::vector<wpipe::Cache*> caches;
  {
    std::lock_guard lock{wpipe::registryMutex()};
    caches = wpipe::registry();
  }
  wgpu::Device dev = aurora::gfx::device();
  if (!dev) {
    return;
  }
  aheadOnce(caches, dev);
  sPumpFrame++;
  unsigned queued = 0;
  for (wpipe::Cache* c : caches) {
    queued += c->queuedCount();
  }
  fadeHoldCheck(); // (said and let go once its set is built, whether a fade in asked or not)
  // (behind a fade: the same, and the fade in held for them, once per covering)
  const bool covered = !sAsync.load(std::memory_order_relaxed) && portFadeCovered() != 0;
  if (!covered && !sFadeHold) {
    sFadeHoldSpent = false;
  }
  const bool fade = covered && queued > 0;
  if ((sAsync.load(std::memory_order_relaxed) || fade) && !envOff0("TTYD_WPIPE_ASYNC")) {
    if (fade && !sFadeHold && !sFadeHoldSpent) {
      sFadeHold = true;
      sFadeHoldT0 = std::chrono::steady_clock::now();
      sFadeHoldAsked = 0;
      sFadeInAsked = false;
      sFadeHoldSeq = 0;
      wpipe::sAheadYield = true;
    }
    // behind a room's cover: the builder thread takes what is queued, the game thread goes on with the room's load
    std::lock_guard lock{sBuilderMutex};
    if (!sBuilderBusy && queued > 0) {
      if (fade && sFadeHold && sFadeHoldSeq == 0) {
        sFadeHoldAsked += queued;
      }
      if (!sBuilderStarted) {
        sBuilderStarted = true;
        std::thread(builderLoop).detach();
      }
      sBuilderCaches = caches;
      sBuilderDev = dev;
      wpipe::threadMark(1);
      sBuilderBusy = true;
      sBuilderCv.notify_all();
    }
  } else {
    {
      std::lock_guard lock{sBuilderMutex};
      if (sBuilderBusy) { // (never two pumps at once, and never the game thread waiting for the builder's pass)
        wpipe::noteWrite();
        return;
      }
    }
    for (wpipe::Cache* c : caches) {
      c->pump(dev);
    }
  }
  wpipe::noteWrite();
}

extern "C" int portWorkerPipelinesCoverHold(void) {
  if (!sFadeHold) {
    return 0;
  }
  if (!sFadeInAsked) {
    sFadeInAsked = true; // (a fade in waits: its first frames' asks join the set, kFadeSetFrames)
    sFadeInFrame0 = sPumpFrame;
  }
  return fadeHoldCheck() ? 1 : 0;
}

extern "C" void portWorkerPipelinesCoverLetGo(void) {
  if (sFadeHold) {
    fadeHoldEnd("the player pressed",
                std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - sFadeHoldT0).count(),
                portWorkerPipelinesWaiting());
  }
}

extern "C" void portWorkerPipelinesAhead(void) {
  std::vector<wpipe::Cache*> caches;
  {
    std::lock_guard lock{wpipe::registryMutex()};
    caches = wpipe::registry();
  }
  wgpu::Device dev = aurora::gfx::device();
  if (dev) {
    aheadOnce(caches, dev);
  }
}

extern "C" unsigned portWorkerPipelinesAheadLeft(void) {
  if (!wpipe::sAheadRunning.load()) {
    return 0;
  }
  const unsigned q = wpipe::sAheadQueued.load(), d = wpipe::sAheadDone.load();
  return q > d ? q - d : 0;
}

extern "C" unsigned portWorkerPipelinesAheadFreshLeft(void) {
  return wpipe::sAheadFresh.load() ? portWorkerPipelinesAheadLeft() : 0;
}

extern "C" unsigned portWorkerPipelinesAheadDone(void) {
  return wpipe::sAheadDone.load();
}

extern "C" unsigned portWorkerPipelinesThreads(int* active) {
  if (active != nullptr) {
    *active = wpipe::sThreadsActive.load();
  }
  return wpipe::sThreadEpoch.load();
}

extern "C" void portWorkerPipelinesAsync(int on) {
  sAsync.store(on != 0, std::memory_order_relaxed);
}

extern "C" unsigned portWorkerPipelinesWaiting(void) {
  std::vector<wpipe::Cache*> caches;
  {
    std::lock_guard lock{wpipe::registryMutex()};
    caches = wpipe::registry();
  }
  unsigned n = 0;
  for (wpipe::Cache* c : caches) {
    n += c->queuedCount();
  }
  std::lock_guard lock{sBuilderMutex};
  return n + (sBuilderBusy ? 1u : 0u);
}
