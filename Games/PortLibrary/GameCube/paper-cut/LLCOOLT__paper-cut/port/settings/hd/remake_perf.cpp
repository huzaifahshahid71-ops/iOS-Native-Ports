// Remake look: quality tier and cost log (remake_perf.h).
#include "remake_perf.h"
#include "port/bg_write.h" /* (portLogFlushSoon: the log's lines out at most every 50 ms) */

#include <algorithm>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include <aurora/aurora.h>
#include <aurora/gfx.h>
#include <dolphin/gx.h>
#include <dolphin/gx/GXAurora.h>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE
#include <os/proc.h>
#endif
#endif

#include "port/flight.h"
#include "port/handheld.h"
#include "port/mem_guard.h"
#include "port/remake_look.h"
#include "port/remake_tiers.h"
#include "port/settings.h"
#include "port/thermal.h"

extern "C" int portRemakeMapsChosen(void); // remake_3d.cpp
extern "C" double portProcessCpuMs(void);  // cpu_time_pc.c
extern "C" int seqGetSeq(void);            // seqdrv.c (its SequenceType: SEQ_GAME 2)
extern "C" int fadeIsFinish(void);         // fadedrv.c (a BOOL)

namespace rperf {
bool budgetLight(); // (below, with the budget)
namespace {

int sTier = -1;
bool sMemTight = false; // (setMemoryTight: sticky for the session)

// a phone, or a desktop measuring with a phone's caps ($TTYD_REMAKE_PHONE=1: the tiers' phone rows and the phone's
// resolution; =0: a phone as a desktop)
bool phone() {
  static const bool v = [] {
    if (const char* e = std::getenv("TTYD_REMAKE_PHONE"); e != nullptr && e[0] != '\0') {
      return e[0] != '0';
    }
#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
    return true;
#else
    return false;
#endif
  }();
  return v;
}

void tierCheck();

// the setting (0 Auto, 1 High, 2 Balanced, 3 Light), or the test override, to the tier
int readTier() {
  static int* setting = portSettingsDeclare("remake_quality", 0, 0, 3);
  int v = setting != nullptr ? *setting : 0;
  if (const char* e = std::getenv("TTYD_REMAKE_QUALITY"); e != nullptr && e[0] != '\0') {
    v = std::strcmp(e, "high") == 0 ? 1 : std::strcmp(e, "balanced") == 0 ? 2 : std::strcmp(e, "light") == 0 ? 3
        : std::strcmp(e, "auto") == 0 ? 0 : std::clamp(std::atoi(e), 0, 3);
  }
  // (once memory ran short, Light for the rest of the session: no flip back and forth, each a reload)
  static bool sMemLight = false;
  if (v == 0) {
    // (or under 1 GB spare under the memory budget: a phone whose limit is small next to what the game holds)
    sMemLight = sMemLight || memoryLeft() < (uint64_t(1536) << 20) || budgetLight();
  }
  // the table (port/remake_tiers.h): Auto is High on a desktop, Balanced on a phone, Light on low memory; a hot
  // device's Auto one tier lighter (port/thermal.h)
  // A Steam Deck or a Linux handheld: Auto is Light, as with little memory (a tester's Deck ran the remake look at a
  // few frames a second on Auto, High there as on any computer; on a PC, Light took the remake rooms' frame from
  // about 120 ms to 60 ms of work)
  const bool handheldPc = portSteamDeck() != 0 || portHandheld() != 0;
  return portRemakeTierPick(v, phone() ? 1 : 0, portLowMemoryGfx() || handheldPc, sMemLight ? 1 : 0,
                            portThermalStep());
}

using Clock = std::chrono::steady_clock;

struct Window {
  uint64_t c[kCounters]{};
  double texUs = 0, modelUs = 0, roomUs = 0, lightUs = 0;
  unsigned lightReads = 0;
  double texWorst = 0, modelWorst = 0;
  std::string texName, modelName, roomName;
  void clear() { *this = Window{}; }
};

Window sFrame, sSecond;
std::string sRoom = "-";
Clock::time_point sLast{}, sSecondStart{};
unsigned sFrames = 0, sSlow = 0;
double sSum = 0, sWorst = 0, sAvg = 0, sDrawModel = 0, sDrawMap = 0;
uint32_t sPipesWas = 0, sPipesSecond = 0;
uint32_t sOnDemandWas = 0; // (aurora_get_stats onDemandPipelines: the room change line's counts)
uint64_t sFramesSeen = 0;
// a building entry's frames (entryStart)
struct Entry {
  std::string what;
  int left = 0;              // frames still to sum (0: none running)
  unsigned frames = 0, hitches = 0;
  double worst = 0, sum = 0, before = 0; // (before: the running average when it began)
  uint32_t pipes = 0, queuedMost = 0;
  uint64_t tex = 0, models = 0, bntx = 0;
  double texMs = 0, modelMs = 0, lightMs = 0;
  unsigned lightReads = 0;
  int worstAt = -1; // (the frame of the worst, from the start)
  uint32_t worstPipes = 0;
  double worstLightMs = 0; // (the light state's load in the worst frame)
  std::string texNames;     // (the first textures decoded in it)
  uint32_t pipes0 = 0;      // (of them, in its first frame: a room's, behind the transition's black)
  uint64_t tex0 = 0, models0 = 0;
};
Entry sEntry;
constexpr int kEntryFrames = 240; // (2 s at 120 fps: the door, the blend to black, the light state, the inside)

void entryPrint() {
  const Entry& e = sEntry;
  std::printf("[remakeperf] entry %s: %u frames, %.2f ms avg (before %.2f), worst %.1f at frame %d (%u new pipelines, "
              "light state %.1f ms in it), %u hitches | new pipelines %u (queued at most %u), textures decoded %llu "
              "(%.1f ms), models loaded %llu (%.1f ms), texture files read %llu, light state loads %.1f ms "
              "(%u files read)\n",
              e.what.c_str(), e.frames, e.frames > 0 ? e.sum / double(e.frames) : 0.0, e.before, e.worst, e.worstAt,
              e.worstPipes, e.worstLightMs, e.hitches, e.pipes, e.queuedMost, (unsigned long long)e.tex, e.texMs,
              (unsigned long long)e.models, e.modelMs, (unsigned long long)e.bntx, e.lightMs, e.lightReads);
  std::printf("[remakeperf] entry %s: in its first 2 frames %u new pipelines, %llu textures decoded, %llu models "
              "loaded; after them %u, %llu, %llu\n",
              e.what.c_str(), e.pipes0, (unsigned long long)e.tex0, (unsigned long long)e.models0, e.pipes - e.pipes0,
              (unsigned long long)(e.tex - e.tex0), (unsigned long long)(e.models - e.models0));
  if (!e.texNames.empty()) {
    std::printf("[remakeperf] entry %s: textures decoded: %s\n", e.what.c_str(), e.texNames.c_str());
  }
  portLogFlushSoon();
}

// a room change's frames (changeStart, from setRoom): the transition (the load and the new room's fade in), then the
// kChangeFrames frames after its fade ends, each summed in one "[remakeperf] room change" line: what was built
// (pipelines), made drawable (textures) and loaded (models) in each. The test pass gates on the second part: each of
// those after the fade held a visible frame (on a phone a pipeline is tens of ms)
struct Change {
  std::string from, to;
  int phase = 0;           // 0 none, 1 the transition, 2 the frames after the fade
  unsigned frames = 0;     // (the transition's frames)
  unsigned gameFrames = 0; // (of them, in the field: the fade in)
  unsigned after = 0;      // (the frames after the fade so far)
  uint32_t pipes = 0, pipesAfter = 0, queuedAfter = 0, pipesFade = 0;
  uint64_t tex = 0, texAfter = 0, models = 0, modelsAfter = 0, texFade = 0, modelsFade = 0;
  double worstFade = 0;
  double sum = 0, worst = 0, worstAfter = 0;
  std::string texNames, modelNames; // (the first made drawable or loaded after the fade)
};
Change sChange;
constexpr unsigned kChangeFrames = 240;     // (2 s at 120 fps, 4 s at 60)
constexpr unsigned kChangeMaxFrames = 3600; // (a transition never seen to end: a cutscene, a battle)

void changePrint(const char* how) {
  const Change& c = sChange;
  // (the transition: the load and the fade's first 2 frames, black; from the fade's 3rd frame the room shows, each
  // frame held there is the fade stuttering)
  std::printf("[remakeperf] room change %s -> %s: transition %u frames (%.0f ms, worst %.1f ms): pipelines on demand %u, "
              "textures made drawable %llu, models loaded %llu | fade in shown %u frames (worst %.1f ms): "
              "pipelines on demand %u, textures made drawable %llu, models loaded %llu | after the fade %u frames%s (worst "
              "%.1f ms): pipelines on demand %u (queued at most %u), textures made drawable %llu, models loaded %llu | "
              "shown: pipelines on demand %u, textures made drawable %llu\n",
              c.from.c_str(), c.to.c_str(), c.frames, c.sum, c.worst, c.pipes, (unsigned long long)c.tex,
              (unsigned long long)c.models, c.gameFrames > 2 ? c.gameFrames - 2 : 0u, c.worstFade, c.pipesFade,
              (unsigned long long)c.texFade, (unsigned long long)c.modelsFade, c.after, how, c.worstAfter,
              c.pipesAfter, c.queuedAfter, (unsigned long long)c.texAfter, (unsigned long long)c.modelsAfter,
              c.pipesFade + c.pipesAfter, (unsigned long long)(c.texFade + c.texAfter));
  if (!c.texNames.empty() || !c.modelNames.empty()) {
    std::printf("[remakeperf] room change %s -> %s: shown, textures %s; models %s\n", c.from.c_str(),
                c.to.c_str(), c.texNames.empty() ? "-" : c.texNames.c_str(),
                c.modelNames.empty() ? "-" : c.modelNames.c_str());
  }
  portLogFlushSoon();
}

void changeStart(const std::string& from, const std::string& to) {
  if (sChange.phase != 0) {
    changePrint(sChange.phase == 1 ? " (another room before its fade ended)" : " (cut short by another room)");
  }
  sChange = Change{};
  sChange.from = from;
  sChange.to = to;
  sChange.phase = 1;
}

void note(double us, const char* name, double& total, double& worst, std::string& worstName) {
  total += us;
  if (us > worst) {
    worst = us;
    worstName = name != nullptr ? name : "?";
  }
}

} // namespace

uint64_t memoryLeft() {
  if (const char* e = std::getenv("TTYD_REMAKE_MEMLEFT"); e != nullptr && e[0] != '\0') {
    return uint64_t(std::strtoull(e, nullptr, 10)) << 20;
  }
#if defined(__APPLE__) && TARGET_OS_IPHONE
  if (__builtin_available(iOS 13.0, *)) {
    return uint64_t(os_proc_available_memory());
  }
  return UINT64_MAX;
#elif defined(__ANDROID__) || defined(__linux__)
  FILE* f = std::fopen("/proc/meminfo", "r");
  if (f == nullptr) {
    return UINT64_MAX;
  }
  char line[128];
  uint64_t kb = 0;
  bool found = false;
  while (std::fgets(line, sizeof(line), f) != nullptr) {
    if (std::sscanf(line, "MemAvailable: %llu kB", reinterpret_cast<unsigned long long*>(&kb)) == 1) {
      found = true;
      break;
    }
  }
  std::fclose(f);
  return found ? kb << 10 : UINT64_MAX;
#else
  return UINT64_MAX;
#endif
}

bool memoryShort() { return memoryLeft() < (uint64_t(700) << 20); }

namespace {
constexpr int64_t kBudgetPercent = 60;   // the peak kept under this share of the limit
constexpr int64_t kRoomLoadMiB = 640;    // a remake room's load at 256 (an iPhone 17 Pro: tik_07 +600, gor_03 +590)
constexpr int64_t kLightUnderMiB = 1024; // Auto's tier Light under this much spare at its first read
} // namespace

int64_t budgetSpare() {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_BUDGET");
    return e != nullptr && e[0] == '0';
  }();
  const unsigned limit = off ? 0u : portMemGuardLimitMiB();
  // (as the phone counts it: a computer measuring one counts its growth over its own start-up, mem_guard.h)
  const unsigned use = limit != 0 ? portMemGuardBudgetInUseMiB() : 0u;
  if (limit == 0 || use == 0) {
    return INT64_MAX;
  }
  return int64_t(limit) * kBudgetPercent / 100 - int64_t(use);
}

bool budgetShort() {
  const int64_t spare = budgetSpare();
  return spare != INT64_MAX && spare < kRoomLoadMiB;
}

bool budgetLight() {
  const int64_t spare = budgetSpare();
  return spare != INT64_MAX && spare < kLightUnderMiB;
}

void budgetSay(const char* room) {
  const int64_t spare = budgetSpare();
  if (spare == INT64_MAX) {
    return;
  }
  const unsigned limit = portMemGuardLimitMiB();
  char line[240];
  std::snprintf(line, sizeof(line),
                "remake memory budget %s: this app's limit %u MB, budget %lld MB (%lld%%), in use %u MB, %lld MB "
                "spare; textures at %d, %s",
                room, limit, static_cast<long long>(int64_t(limit) * kBudgetPercent / 100),
                static_cast<long long>(kBudgetPercent), portMemGuardBudgetInUseMiB(), static_cast<long long>(spare),
                texCap(), tierName(tier()));
  std::printf("[remakeperf] %s\n", line);
  portLogFlushSoon();
  portFlightMark("%s", line);
}

int tier() {
  if (sTier < 0) {
    sTier = readTier();
    tierCheck();
  }
  return sTier;
}

namespace {
int sRoomLight = -1, sRoomShadows = 2; // (latched once a room: tierRefresh)
} // namespace

bool tierRefresh() {
  const int was = sTier;
  sTier = readTier();
  if (was != sTier && on()) {
    std::printf("[remakeperf] quality %s\n", tierName(sTier));
    portLogFlushSoon();
  }
  // the rooms' lighting and shadows (Remake rooms, remake_look.h), latched here so a room keeps one way all through
  const int lightWas = sRoomLight, shadowsWas = sRoomShadows;
  sRoomLight = portRemakeRoomLight();
  sRoomShadows = portRemakeLookPart(PORT_RM_SHADOWS);
  if (lightWas != sRoomLight || shadowsWas != sRoomShadows) {
    std::printf("[remakeperf] room lighting %s, shadows %s\n",
                sRoomLight == 0 ? "full" : sRoomLight == 1 ? "lighter" : "off",
                sRoomShadows >= 2 ? "all" : sRoomShadows == 1 ? "characters" : "none");
    portLogFlushSoon();
  }
  return (was >= 0 && was != sTier) || (lightWas >= 0 && lightWas != sRoomLight);
}

int roomLight() { return sRoomLight < 0 ? portRemakeRoomLight() : sRoomLight; }
int roomShadows() { return sRoomLight < 0 ? portRemakeLookPart(PORT_RM_SHADOWS) : sRoomShadows; }
int roomTier() { return roomLight() >= 1 ? 2 : tier(); }

const char* tierName(int t) { return portRemakeTierName(t); }

bool phoneRows() { return phone(); }

int texCap() {
  static const int forced = [] {
    const char* e = std::getenv("TTYD_REMAKE_TEXCAP"); // (tests: any power of two)
    return e != nullptr ? std::atoi(e) : 0;
  }();
  if (forced >= 16) {
    return forced;
  }
  if (sMemTight) {
    return 128;
  }
  PortRemakeTierPlan plan;
  portRemakeTierPlan(tier(), phone() ? 1 : 0, &plan);
  return plan.texCap;
}

void setMemoryTight() {
  if (!sMemTight) {
    sMemTight = true;
    std::printf("[remakeperf] little memory left: remake textures at 128 for the rest of the session\n");
    portLogFlushSoon();
  }
}

bool on() {
  static const bool v = [] {
    const char* e = std::getenv("TTYD_REMAKE_PERF");
    return e != nullptr && e[0] != '\0' && e[0] != '0';
  }();
  return v;
}

void add(Counter c, uint64_t n) {
  sFrame.c[c] += n;
}

void texTime(double us, const char* name) {
  note(us, name, sFrame.texUs, sFrame.texWorst, sFrame.texName);
  if (sEntry.left > 0 && sEntry.texNames.size() < 160) {
    sEntry.texNames += std::string(sEntry.texNames.empty() ? "" : ", ") + (name != nullptr ? name : "?");
  }
  if ((sChange.phase == 2 || (sChange.phase == 1 && sChange.gameFrames > 2)) && sChange.texNames.size() < 200) {
    sChange.texNames += std::string(sChange.texNames.empty() ? "" : ", ") + (name != nullptr ? name : "?");
  }
}
void modelTime(double us, const char* name) {
  note(us, name, sFrame.modelUs, sFrame.modelWorst, sFrame.modelName);
  if ((sChange.phase == 2 || (sChange.phase == 1 && sChange.gameFrames > 2)) && sChange.modelNames.size() < 200) {
    sChange.modelNames += std::string(sChange.modelNames.empty() ? "" : ", ") + (name != nullptr ? name : "?");
  }
}
void roomTime(double us, const char* name) {
  sFrame.roomUs += us;
  sFrame.roomName = name != nullptr ? name : "?";
}
void lightTime(double us, unsigned fileReads) {
  sFrame.lightUs += us;
  sFrame.lightReads += fileReads;
}
void setRoom(const char* name) {
  const std::string was = sRoom;
  sRoom = name != nullptr && name[0] != '\0' ? name : "-";
  if (on() && sRoom != was && sRoom != "-") {
    changeStart(was, sRoom);
  }
}

void entryStart(const char* what) {
  if (!on()) {
    return;
  }
  if (sEntry.left > 0) {
    entryPrint(); // (another entry before this one's frames ran out: its frames so far)
  }
  sEntry = Entry{};
  sEntry.what = what != nullptr ? what : "?";
  sEntry.left = kEntryFrames;
  sEntry.before = sAvg;
  std::printf("[remakeperf] entry %s: begins (running %.2f ms)\n", sEntry.what.c_str(), sAvg);
  portLogFlushSoon();
}

uint64_t sLastLoads = 0;
uint64_t lastFrameLoads() { return sLastLoads; }

void frame(double modelUs, double mapUs) {
  sLastLoads = sFrame.c[kTexDecoded] + sFrame.c[kModelLoads] + sFrame.c[kBntxReads];
  if (!on()) {
    sFrame.clear();
    return;
  }
  const Clock::time_point now = Clock::now();
  const AuroraStats* a = aurora_get_stats();
  const uint32_t pipes = a != nullptr ? a->createdPipelines : 0;
  const uint32_t newPipes = pipes >= sPipesWas ? pipes - sPipesWas : 0;
  sPipesWas = pipes;
  // (a draw's pipeline neither built nor queued when it asked: built while the frame waits, or its draw skipped.
  // The room change line counts these: createdPipelines also counts the warmup's and the sets' builds on the
  // compile threads, which hold no frame)
  const uint32_t od = a != nullptr ? a->onDemandPipelines : 0;
  const uint32_t newOd = od >= sOnDemandWas ? od - sOnDemandWas : 0;
  sOnDemandWas = od;
  if (sLast.time_since_epoch().count() == 0) {
    sLast = sSecondStart = now;
    sFrame.clear();
    return;
  }
  const double ms = std::chrono::duration<double, std::milli>(now - sLast).count();
  sLast = now;
  sFramesSeen++;
  // a spike: much slower than the frames before it (their running average), and slow enough to be felt
  if (sFramesSeen > 30 && ms > std::max(25.0, sAvg * 1.6)) {
    char tex[200] = "", mdl[200] = "", room[160] = "";
    if (sFrame.c[kTexDecoded] > 0) {
      std::snprintf(tex, sizeof(tex), ", textures %llu decoded in %.1f ms (slowest %s %.1f ms, %llu KB)",
                    (unsigned long long)sFrame.c[kTexDecoded], sFrame.texUs / 1000.0, sFrame.texName.c_str(),
                    sFrame.texWorst / 1000.0, (unsigned long long)(sFrame.c[kTexBytes] >> 10));
    }
    if (sFrame.c[kModelLoads] > 0) {
      std::snprintf(mdl, sizeof(mdl), ", models %llu loaded in %.1f ms (slowest %s %.1f ms; %llu texture files read)",
                    (unsigned long long)sFrame.c[kModelLoads], sFrame.modelUs / 1000.0, sFrame.modelName.c_str(),
                    sFrame.modelWorst / 1000.0, (unsigned long long)sFrame.c[kBntxReads]);
    }
    if (sFrame.roomUs > 0) {
      std::snprintf(room, sizeof(room), ", room %s loaded in %.1f ms", sFrame.roomName.c_str(), sFrame.roomUs / 1000.0);
    }
    std::printf("[remakeperf] spike %.1f ms (running %.1f) in %s: remake draw %.1f ms (room %.1f, models %.1f), "
                "aurora draws %u, new pipelines %u (queued %u), upload %u KB%s%s%s\n",
                ms, sAvg, sRoom.c_str(), (modelUs + mapUs) / 1000.0, mapUs / 1000.0, modelUs / 1000.0,
                a != nullptr ? a->drawCallCount : 0, newPipes, a != nullptr ? a->queuedPipelines : 0,
                a != nullptr ? a->lastTextureUploadSize >> 10 : 0, tex, mdl, room);
    portLogFlushSoon();
    sSlow++;
  }
  if (sEntry.left > 0) {
    Entry& e = sEntry;
    e.left--;
    e.frames++;
    e.sum += ms;
    if (ms > e.worst) {
      e.worst = ms;
      e.worstAt = int(e.frames) - 1;
      e.worstPipes = newPipes;
      e.worstLightMs = sFrame.lightUs / 1000.0;
    }
    e.lightMs += sFrame.lightUs / 1000.0;
    e.lightReads += sFrame.lightReads;
    e.hitches += ms > std::max(2.0 * e.before, e.before + 8.0) ? 1u : 0u;
    e.pipes += newPipes;
    e.queuedMost = std::max(e.queuedMost, a != nullptr ? a->queuedPipelines : 0u);
    e.tex += sFrame.c[kTexDecoded];
    e.texMs += sFrame.texUs / 1000.0;
    e.models += sFrame.c[kModelLoads];
    e.bntx += sFrame.c[kBntxReads];
    e.modelMs += sFrame.modelUs / 1000.0;
    if (e.frames <= 2) {
      e.pipes0 += newPipes;
      e.tex0 += sFrame.c[kTexDecoded];
      e.models0 += sFrame.c[kModelLoads];
    }
    if (e.left == 0) {
      entryPrint();
    }
  }
  if (sChange.phase == 1) {
    Change& c = sChange;
    // the fade's end: the field's sequence (seqGetSeq SEQ_GAME, 2) for 2 frames and its fade in done (fadeIsFinish)
    const bool field = seqGetSeq() == 2;
    c.gameFrames += field ? 1u : 0u;
    if (c.gameFrames > 2) {
      c.pipesFade += newOd;
      c.texFade += sFrame.c[kTexDecoded];
      c.modelsFade += sFrame.c[kModelLoads];
      c.worstFade = std::max(c.worstFade, ms);
    } else {
      c.frames++;
      c.sum += ms;
      c.worst = std::max(c.worst, ms);
      c.pipes += newOd;
      c.tex += sFrame.c[kTexDecoded];
      c.models += sFrame.c[kModelLoads];
    }
    if (field && c.gameFrames >= 2 && fadeIsFinish() != 0) {
      c.phase = 2;
    } else if (c.frames >= kChangeMaxFrames) {
      changePrint(" (no fade end seen)");
      c.phase = 0;
    }
  } else if (sChange.phase == 2) {
    Change& c = sChange;
    c.after++;
    c.worstAfter = std::max(c.worstAfter, ms);
    c.pipesAfter += newOd;
    c.queuedAfter = std::max(c.queuedAfter, a != nullptr ? a->queuedPipelines : 0u);
    c.texAfter += sFrame.c[kTexDecoded];
    c.modelsAfter += sFrame.c[kModelLoads];
    if (c.after >= kChangeFrames) {
      changePrint("");
      c.phase = 0;
    }
  }
  sAvg = sAvg == 0 ? ms : sAvg * 0.95 + ms * 0.05;
  sFrames++;
  sSum += ms;
  sWorst = std::max(sWorst, ms);
  sDrawModel += modelUs;
  sDrawMap += mapUs;
  sPipesSecond += newPipes;
  for (int i = 0; i < kCounters; i++) {
    sSecond.c[i] += sFrame.c[i];
  }
  sSecond.texUs += sFrame.texUs;
  sSecond.modelUs += sFrame.modelUs;
  sSecond.roomUs += sFrame.roomUs;
  const uint64_t draws = sFrame.c[kDraws], tris = sFrame.c[kTris];
  sFrame.clear();
  if (std::chrono::duration<double>(now - sSecondStart).count() < 1.0) {
    return;
  }
  AuroraResourceStats r{};
  if (aurora_get_backend() != BACKEND_AUTO) {
    AuroraGetResourceStats(&r);
  }
  const double n = sFrames > 0 ? double(sFrames) : 1.0;
  // (the process's CPU time a frame: what the frame costs this machine, whatever else runs on it)
  static double cpuWas = portProcessCpuMs();
  const double cpuNow = portProcessCpuMs(), cpuFrame = (cpuNow - cpuWas) / n;
  cpuWas = cpuNow;
  std::printf("[remakeperf] second in %s, quality %s: %u frames, %.1f ms avg, worst %.1f, %u spikes, cpu %.1f ms a "
              "frame | remake draw "
              "%.2f ms (room %.2f, models %.2f), last frame %llu shapes %llu k tris | decoded %llu textures (%.1f ms, "
              "%llu MB), %llu shared; %llu models (%.1f ms), %llu texture files read, %llu shared; room load %.1f ms | "
              "aurora draws %u, new pipelines %u (queued %u), uploads %u, textures %u (%llu MB), content %llu MB\n",
              sRoom.c_str(), tierName(tier()), sFrames, sSum / n, sWorst, sSlow, cpuFrame,
              (sDrawModel + sDrawMap) / n / 1000.0,
              sDrawMap / n / 1000.0, sDrawModel / n / 1000.0, (unsigned long long)draws,
              (unsigned long long)(tris / 1000), (unsigned long long)sSecond.c[kTexDecoded], sSecond.texUs / 1000.0,
              (unsigned long long)(sSecond.c[kTexBytes] >> 20), (unsigned long long)sSecond.c[kTexShared],
              (unsigned long long)sSecond.c[kModelLoads], sSecond.modelUs / 1000.0,
              (unsigned long long)sSecond.c[kBntxReads], (unsigned long long)sSecond.c[kBntxShared],
              sSecond.roomUs / 1000.0, a != nullptr ? a->drawCallCount : 0, sPipesSecond,
              a != nullptr ? a->queuedPipelines : 0, r.textureUploads, r.textures,
              (unsigned long long)(r.textureBytes >> 20), (unsigned long long)(r.contentBytes >> 20));
  portLogFlushSoon();
  sSecond.clear();
  sSecondStart = now;
  sFrames = sSlow = 0;
  sSum = sWorst = sDrawModel = sDrawMap = 0;
  sPipesSecond = 0;
}

namespace {

// the post pass's and bloom's work in a frame of w x h pixels at a tier: texture fetches per frame (millions). The
// contact shade: its rays plus 5 depth loads per pixel; the rim its taps; the background blur its taps on about a
// third of the pixels; bloom a full-frame pass per tap (18 or 7)
double frameMtaps(const PortRemakeTierPlan& p, double w, double h) {
  const double px = w * h;
  const double post = px * (p.aoSamples + 5 + p.rimTaps + 1) + px / 3.0 * p.dofTaps;
  const double bloom = px * (p.bloomRadius > 2.0f ? 18 : 7);
  const double sun = px * (p.sunTaps * 4 + 5); // (each tap a 2x2 compare, and the depth around for the normal)
  return (post + bloom + sun) / 1e6;
}

// $TTYD_REMAKE_TIERCHECK=1: the tiers' table as this build has it, once, at the first tier read: the Auto pick for
// each device, memory and heat, then each tier's parts (all drawn at every tier), costs, and a frame's work at
// the phone's and a desktop's size; tests/port/remake_tier_test.c asserts the same table
void tierCheck() {
  static bool done = false;
  const char* e = std::getenv("TTYD_REMAKE_TIERCHECK");
  if (done || e == nullptr || e[0] != '1') {
    return;
  }
  done = true;
  for (int ph = 0; ph < 2; ph++) {
    for (int mem = 0; mem < 2; mem++) {
      for (int th = 0; th <= 2; th++) {
        std::printf("[tiercheck] auto %s %s heat %d: %s\n", ph ? "phone" : "desktop", mem ? "low memory" : "memory ok",
                    th, portRemakeTierName(portRemakeTierPick(0, ph, 0, mem, th)));
      }
    }
  }
  for (int t = 0; t <= 2; t++) {
    for (int ph = 0; ph < 2; ph++) {
      PortRemakeTierPlan p;
      portRemakeTierPlan(t, ph, &p);
      // a 2622x1206 iPhone at the tier's resolution (Auto), or a 1920x1080 desktop
      const float res = ph ? portRemakePhoneResolution(0, t, 0, 1206.0f, 0) : 0.0f;
      const double h = ph ? (res > 0 ? res * 480.0 : 1206.0) : 1080.0, w = ph ? h * 2622.0 / 1206.0 : 1920.0;
      std::printf("[tiercheck] %s %s: parts textures %d shade %d rim %d grading %d blur %d bloom %d fx %d sun %d | "
                  "textures %d aniso %d lamps %d | shade %d rays, blur %d taps, rim %d taps, bloom %.1f, sun map %d "
                  "x%d %d taps | resolution %.2f (%.0fx%.0f) | %.1f M fetches a frame\n",
                  portRemakeTierName(t), ph ? "phone" : "desktop", p.textures, p.contactShade, p.rim, p.grading,
                  p.backgroundBlur, p.bloom, p.ambientFx, p.sunShadow, p.texCap, p.aniso, p.lampCap, p.aoSamples,
                  p.dofTaps, p.rimTaps, p.bloomRadius, p.sunMap, p.sunCascades, p.sunTaps, res, w, h,
                  frameMtaps(p, w, h));
    }
  }
  portLogFlushSoon();
}

} // namespace

} // namespace rperf

extern "C" int portRemakeQualityTier(void) { return rperf::tier(); }


// remaster_aurora.c: the remake look's post pass at the room's tier (its samples per pixel)
extern "C" void portRemakePostSamples(int* aoSamples, int* dofTaps, int* rimTaps) {
  PortRemakeTierPlan p;
  portRemakeTierPlan(rperf::tier(), rperf::phone() ? 1 : 0, &p);
  *aoSamples = p.aoSamples;
  *dofTaps = p.dofTaps;
  *rimTaps = p.rimTaps;
}

// room_lamps.cpp: the lamps lit at once at the room's tier
extern "C" int portRemakeLampCap(void) {
  PortRemakeTierPlan p;
  portRemakeTierPlan(rperf::tier(), rperf::phone() ? 1 : 0, &p);
  return p.lampCap;
}

// settings_aurora.c: a phone's internal resolution with the remake on (port/remake_tiers.h), read when the settings
// apply (a change of setting, tier or heat): Auto resolution at most the tier's lines; a resolution picked by hand
// stays; $TTYD_REMAKE_PHONERES=0 the screen's own as before
extern "C" float portRemakeResolution(int resolution) {
  static const bool off = [] {
    const char* e = std::getenv("TTYD_REMAKE_PHONERES");
    return e != nullptr && e[0] == '0';
  }();
  if (off || !rperf::phone() || !portRemakeMapsChosen()) {
    return float(resolution);
  }
  const AuroraWindowSize size = aurora_get_window_size();
  const float lines = float(std::min(size.native_fb_width, size.native_fb_height));
  if (resolution > 0) {
    // picked by hand: kept, but never past the screen's own lines (the deferred path's dozen targets follow the
    // scene's size: an iPhone's 3.4 GB was gone at 8 megapixels, memory_record 11-30)
    return lines > 0.0f && float(resolution) * 480.0f > lines ? 0.0f : float(resolution);
  }
  const int t = rperf::readTier();
  const int light = portRemakeRoomLight(); // (the rows as set now, not the room's latch: this reads on a change)
  const float r = portRemakePhoneResolution(resolution, t, portThermalStep(), lines, light);
  static float sTold = -1.0f;
  if (r != sTold) {
    sTold = r;
    std::printf("[remakeperf] phone resolution %s: %.2f (%s, rooms light %s, heat step %d, screen %.0f lines)\n",
                r > 0 ? "capped" : "the screen's own", r, rperf::tierName(t),
                light == 0 ? "full" : light == 1 ? "lighter" : "off", portThermalStep(), lines);
    portLogFlushSoon();
  }
  return r;
}

// upscale_aurora.c: the texture upscaling in use (0 off, 1 2x, 2 4x) for the one chosen. A phone with the remake rooms
// on: none. The remake's own textures are never upscaled (a PC format), but the GameCube's still drawn there are, four
// or sixteen times their memory each, and an upscaled picture comes in after its first frames, a texture changing
// resolution on screen (the rule: never). A phone ran 2x upscaling with the remake rooms on
// (tier 1 allows it) until its memory guard's second step. $TTYD_REMAKE_PHONE_UPSCALE=1 keeps the chosen one (tests)
extern "C" int portRemakeUpscale(int chosen) {
  static const bool keep = [] {
    const char* e = std::getenv("TTYD_REMAKE_PHONE_UPSCALE");
    return e != nullptr && e[0] == '1';
  }();
  if (chosen <= 0 || keep || !rperf::phone() || !portRemakeMapsChosen()) {
    return chosen;
  }
  static bool sTold = false;
  if (!sTold) {
    sTold = true;
    std::printf("[remakeperf] phone: texture upscaling off while the remake rooms are on (%dx chosen)\n", 1 << chosen);
    portLogFlushSoon();
    portFlightMark("remake rooms on a phone: texture upscaling off (%dx chosen)", 1 << chosen);
  }
  return 0;
}

// display_aurora.c: the supersampling in use (0 off, 1-3 2x-4x) for the one chosen. A phone with the remake rooms on:
// none. Their deferred lighting keeps a dozen targets the scene's size (the G-buffer's five, depths, the shadow
// result, SSAO, leaves, the reflections' and the post's), about 100 bytes a pixel; the tier's lines with
// supersampling were 8 megapixels on an iPhone 17 Pro (Aurora's phone budget allows 12), and switching the rooms on
// took it from 1.2 GB to its 3.4 GB limit in five seconds, the system ending it (memory_record, 11-30).
// $TTYD_REMAKE_PHONE_SS=1 keeps the chosen one (tests)
extern "C" int portRemakeSupersample(int chosen) {
  static const bool keep = [] {
    const char* e = std::getenv("TTYD_REMAKE_PHONE_SS");
    return e != nullptr && e[0] == '1';
  }();
  if (chosen <= 0 || keep || !rperf::phone() || !portRemakeMapsChosen()) {
    return chosen;
  }
  static bool sTold = false;
  if (!sTold) {
    sTold = true;
    std::printf("[remakeperf] phone: supersampling off while the remake rooms are on (%dx chosen)\n", chosen + 1);
    portLogFlushSoon();
    portFlightMark("remake rooms on a phone: supersampling off (%dx chosen)", chosen + 1);
  }
  return 0;
}
