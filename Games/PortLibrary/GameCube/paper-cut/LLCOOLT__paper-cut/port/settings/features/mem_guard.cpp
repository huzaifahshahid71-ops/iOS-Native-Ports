// The memory guard on phones and tablets (port/include/port/mem_guard.h): graphics capped by the device's
// memory at start, stepped down when memory runs low, and a note at the next start when the system closed
// the game while it played (iOS and Android end such an app without a crash report: the player saw nothing).
// Off on computers.
#include "port/mem_guard.h"
#include "../file_util.h" // writeAll
#include "port/bg_write.h"
#include "port/flight.h"
#include "port/remake_elf.h"
#include "port/display.h"
#include "port/settings.h"
#include "port/tr.h"
#include "port/ui_kit.h"

#include <SDL3/SDL.h>
#include <aurora/aurora.h>
#include <imgui.h>

#include <algorithm>
#include <atomic>
#include <cfloat>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

#if defined(__APPLE__)
#include <TargetConditionals.h>
#endif
#if defined(__APPLE__) && TARGET_OS_IPHONE
#include <mach/mach.h>
#include <os/proc.h>
#elif defined(__APPLE__)
#include <mach/mach.h>
#elif defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX // (std::min and std::max below)
#endif
#include <windows.h>
#include <psapi.h>
#elif defined(__linux__)
#include <unistd.h>
#endif

#if defined(__ANDROID__) || (defined(__APPLE__) && TARGET_OS_IPHONE)
#define MEM_GUARD_PHONE 1
#else
#define MEM_GUARD_PHONE 0
#endif

extern "C" void AuroraFlushStaticTextureCaches(void); // (dolphin/gx/GXAurora.h: at the next frame's start)
extern "C" void AuroraTrimPipelines(void);            // (dolphin/gx/GXAurora.h: the pipelines unused for 2 s)
extern "C" void AuroraReduceGpuMemory(void);          // (dolphin/gx/GXAurora.h: the GPU memory pooled, let go)
extern "C" void portRemakeMemoryTrim(int step);       // (remake_3d.cpp: the remake look's models not drawn here)
extern "C" unsigned int AuroraOutOfMemoryCount(void);  // (dolphin/gx/GXAurora.h: video memory ran out, never fatal)
extern "C" int seqGetSeq(void);             // seqdrv.c (2 the field)
extern "C" int portRemakeUpscale(int chosen);     // remake_perf.cpp: none on a phone with the remake rooms on
extern "C" int portRemakeSupersample(int chosen); // remake_perf.cpp: likewise
extern "C" const char* portModGameMap(void); // port/mod_host.h: the room now
extern "C" int portRemakeMoviePlaying(void); // port/remake_movie.h

namespace {

constexpr int kRing = 16;              // samples kept in the record
constexpr Uint64 kPollMs = 1000;       // the room left looked at (or the step gap, when shorter)
constexpr unsigned kJumpMiB = 192;     // a climb this big since the last sample: one written at once
constexpr Uint64 kSampleMs = 10000;    // a sample written
constexpr Uint64 kStepGapMs = 10000;   // steps (and flushes) at most this often...
constexpr Uint64 kStepGapMaxMs = 300000; // ...the gap doubling once nothing is left to turn down

const char* const kUpscaleNames[] = {"off", "2x", "4x"};
const char* const kSuperNames[] = {"off", "2x", "3x", "4x"};
const char* const kPackNames[] = {"Auto", "Low", "Medium", "High", "Maximum"};

bool sOn;
std::string sRecord;     // memory_record.txt
unsigned sRamMiB;
unsigned sLimitMiB;      // iOS: this app's own limit (in use + left at the start; 0 elsewhere)
std::string sHeader;     // the record's first lines
std::atomic<int> sBackground{0};
std::atomic<int> sWarnings{0};
std::atomic<int> sWarnPending{0};
std::atomic<int> sWritePending{0};
bool sEnded;             // a clean exit written: nothing after it
int sStep;
Uint64 sLastStep, sStepGap = kStepGapMs, sPollMs = kPollMs, sLastPoll, sLastSample;
unsigned long long sFrames;
int sWarnAt = -1, sKillAt = -1;
bool sKillBg;
bool sClosedOnScreen; // the last run's record: closed by the system while on screen (portMemGuardClosedOnScreen)

// the most in use (MiB): since the last portMemGuardPeakMiB(1), and over the run (read each frame and at each
// portMemGuardInUseMiB: a room's load climbs between frames)
std::atomic<unsigned> sPeakMiB{0}, sRunPeakMiB{0};

struct Sample {
  unsigned seconds, inUse, room;
  int background, warnings, step;
};
Sample sRing[kRing];
int sRingCount;

// the cards: short notes at the top of the screen, one after another
struct Card {
  std::string title, text;
};
std::vector<Card> sCards;
Uint64 sCardFrom; // when the first card was first drawn (0: not yet)
constexpr Uint64 kCardMs = 11000;

unsigned envNumber(const char* name, unsigned fallback) {
  const char* v = SDL_getenv(name);
  return v != nullptr && v[0] != '\0' ? static_cast<unsigned>(std::strtoul(v, nullptr, 10)) : fallback;
}

// /proc/<file>'s "<key>: <n> kB" line, in MiB (0: none)
#if defined(__linux__)
unsigned procMeminfo(const char* key) {
  FILE* f = std::fopen("/proc/meminfo", "r");
  char line[160];
  unsigned long kb = 0;
  const size_t n = std::strlen(key);
  if (f == nullptr) {
    return 0;
  }
  while (std::fgets(line, sizeof(line), f) != nullptr) {
    if (std::strncmp(line, key, n) == 0 && line[n] == ':') {
      kb = std::strtoul(line + n + 1, nullptr, 10);
      break;
    }
  }
  std::fclose(f);
  return static_cast<unsigned>(kb >> 10);
}
#endif

// the device's memory, in MiB
unsigned ramMiB() {
  const int mib = SDL_GetSystemRAM();
  return envNumber("TTYD_MEM_GUARD_RAM", mib > 0 ? static_cast<unsigned>(mib) : 0);
}

// this app's memory, in MiB (0: unknown): what the system counts against it
unsigned inUseMiB() {
#if defined(__APPLE__) // (a Mac's too: the same footprint, for measuring a phone's load there)
  task_vm_info_data_t info;
  mach_msg_type_number_t count = TASK_VM_INFO_COUNT;
  if (task_info(mach_task_self(), TASK_VM_INFO, reinterpret_cast<task_info_t>(&info), &count) == KERN_SUCCESS) {
    return static_cast<unsigned>(info.phys_footprint >> 20);
  }
  return 0;
#elif defined(__linux__)
  // resident pages (/proc/self/statm's second number)
  FILE* f = std::fopen("/proc/self/statm", "r");
  unsigned long size = 0, resident = 0;
  if (f == nullptr) {
    return 0;
  }
  const int got = std::fscanf(f, "%lu %lu", &size, &resident);
  std::fclose(f);
  const long page = sysconf(_SC_PAGESIZE);
  return got == 2 && page > 0 ? static_cast<unsigned>((static_cast<unsigned long long>(resident) * page) >> 20) : 0;
#elif defined(_WIN32)
  PROCESS_MEMORY_COUNTERS_EX pmc{};
  pmc.cb = sizeof(pmc);
  if (K32GetProcessMemoryInfo(GetCurrentProcess(), reinterpret_cast<PROCESS_MEMORY_COUNTERS*>(&pmc), sizeof(pmc))) {
    return static_cast<unsigned>(pmc.PrivateUsage >> 20); // (the CPU side only: a discrete GPU's memory is its own)
  }
  return 0;
#else
  return 0;
#endif
}

// the room left before the system steps in, in MiB (0: unknown)
unsigned roomMiB() {
  unsigned room = 0;
#if defined(__APPLE__) && TARGET_OS_IPHONE
  room = static_cast<unsigned>(os_proc_available_memory() >> 20); // (this app's own limit, less its use)
#elif defined(__linux__)
  room = procMeminfo("MemAvailable"); // (the whole system's: Android's low-memory killer watches it)
#elif defined(_WIN32)
  MEMORYSTATUSEX m;
  m.dwLength = sizeof(m);
  if (GlobalMemoryStatusEx(&m)) {
    room = static_cast<unsigned>(m.ullAvailPhys >> 20);
  }
#endif
  return envNumber("TTYD_MEM_GUARD_ROOM", room);
}

// room under this is low: iOS's figure is the app's own, Android's the system's (a twentieth of it, 256 MB at least)
unsigned lowRoomMiB() {
#if defined(__APPLE__) && TARGET_OS_IPHONE
  return std::max(256u, sLimitMiB / 10);
#else
  return std::max(256u, sRamMiB / 20);
#endif
}

std::string limitText() {
  char text[48] = "";
  if (sLimitMiB != 0) {
    std::snprintf(text, sizeof(text), " (this app's limit %u MB)", sLimitMiB);
  }
  return text;
}

const char* nameOf(const char* const* names, int count, const int* v) {
  return v != nullptr && *v >= 0 && *v < count ? names[*v] : "?";
}

// "supersampling off (2x chosen)": the one in use where it isn't the one chosen. The header said the chosen ones
// alone: "texture upscaling 2x, supersampling 2x" on an iPhone whose remake rooms had supersampling off (11-30)
std::string inUseText(const char* const* names, int count, const int* chosen, int (*rule)(int)) {
  const char* c = nameOf(names, count, chosen);
  if (chosen == nullptr) {
    return c;
  }
  const int use = rule(*chosen);
  if (use == *chosen) {
    return c;
  }
  return std::string(nameOf(names, count, &use)) + " (" + c + " chosen)";
}

std::string settingsLine() {
  char text[240];
  std::snprintf(text, sizeof(text), "texture upscaling %s, supersampling %s, texture pack memory %s",
                inUseText(kUpscaleNames, 3, portSettingsFind("texture_upscale"), portRemakeUpscale).c_str(),
                inUseText(kSuperNames, 4, portSettingsFind("supersample"), portRemakeSupersample).c_str(),
                nameOf(kPackNames, 5, portSettingsFind("texture_pack_memory")));
  return text;
}

std::string sampleLine(const Sample& s) {
  char line[160];
  std::snprintf(line, sizeof(line), "%u s %s: %u MB in use, %u MB left, %d warnings, step %d", s.seconds,
                s.background ? "in the background" : "on screen", s.inUse, s.room, s.warnings, s.step);
  return line;
}

// the record written whole (a small file), through a new file put in place: a run ended while writing it
// leaves the last one whole
void writeRecord(const char* end) {
  if (sRecord.empty() || sEnded) {
    return;
  }
  std::string text = sHeader;
  for (int i = 0; i < sRingCount; i++) {
    text += sampleLine(sRing[i]) + "\n";
  }
  if (end != nullptr) {
    text += std::string("end: ") + end + "\n";
    sEnded = true;
  }
  // (a sample: by the writer thread. A fast climb writes one each poll through a room's load, and the file's create,
  // write and rename on the game thread held its frames, 12-05. The end: here, after the writes queued before it, as
  // the run may end right after it)
  if (end == nullptr) {
    portBgReplace(sRecord.c_str(), text.data(), text.size());
    return;
  }
  portBgFlush();
  // (through .tmp, the close checked: SDL_SaveFile doesn't check it, and on a full disk only the close fails)
  portfile::writeAll(sRecord, text.data(), text.size(), portfile::kNoSync);
}

void sample() {
  Sample s;
  s.seconds = static_cast<unsigned>(SDL_GetTicks() / 1000);
  s.inUse = inUseMiB();
  s.room = roomMiB();
  s.background = sBackground.load();
  s.warnings = sWarnings.load();
  s.step = sStep;
  if (sRingCount == kRing) {
    std::memmove(sRing, sRing + 1, sizeof(Sample) * (kRing - 1));
    sRingCount--;
  }
  sRing[sRingCount++] = s;
  sLastSample = SDL_GetTicks();
  writeRecord(nullptr);
}

void card(const char* title, const std::string& text) {
  sCards.push_back(Card{title != nullptr ? title : "", text});
}

// a declared setting at value for the run, settings.txt keeping the player's (held once: a second change
// for the run keeps the first hold's, the player's own)
bool setForRun(const char* key, int value) {
  int* v = portSettingsFind(key);
  if (v == nullptr || *v == value) {
    return false;
  }
  portSettingsExtraHoldRun(key, value); // (the player changing it after makes their value the saved one)
  return true;
}

void add(std::string& list, const char* what) {
  list += list.empty() ? "" : ", ";
  list += what;
}

// --- at start ---

// what the last run's record says (memory_record.txt, then kept as memory_record_last.txt)
void lookAtLastRun() {
  size_t size = 0;
  char* data = static_cast<char*>(SDL_LoadFile(sRecord.c_str(), &size));
  if (data == nullptr) {
    return; // (a first start, or the guard was off)
  }
  const std::string text(data, size);
  SDL_free(data);
  const std::string last = sRecord.substr(0, sRecord.size() - 4) + "_last.txt";
  SDL_RemovePath(last.c_str());
  SDL_RenamePath(sRecord.c_str(), last.c_str());
  std::vector<std::string> lines;
  for (size_t at = 0; at < text.size();) {
    size_t end = text.find('\n', at);
    end = end == std::string::npos ? text.size() : end;
    std::string line = text.substr(at, end - at);
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    if (!line.empty() && line[0] != '#') {
      lines.push_back(line);
    }
    at = end + 1;
  }
  const std::string tail = lines.empty() ? std::string() : lines.back();
  if (tail.rfind("end:", 0) == 0) {
    std::printf("[memory] the last run ended cleanly\n");
    return;
  }
  if (tail.find(" in the background:") != std::string::npos) {
    std::printf("[memory] the last run ended in the background (the system's own business): no note\n");
    return;
  }
  if (tail.find(" on screen:") == std::string::npos) {
    return; // (no sample: ended before its first)
  }
  if (portCrashReportFound()) {
    std::printf("[memory] the last run crashed: its report is the crash notice's\n");
    return;
  }
  sClosedOnScreen = true;
  std::printf("[memory] the last run was closed by the system while on screen (no clean exit, no crash report):\n");
  for (const std::string& line : lines) {
    std::printf("[memory] record: %s\n", line.c_str());
  }
  std::fflush(stdout);
  unsigned inUse = 0, room = 0;
  const size_t colon = tail.find(": ");
  if (colon != std::string::npos) {
    std::sscanf(tail.c_str() + colon + 2, "%u MB in use, %u MB left", &inUse, &room);
  }
  char body[600];
  if (inUse != 0) {
    std::snprintf(body, sizeof(body),
                  portTr("Last time, your device ended the game while you played, most likely to free memory "
                         "(%d MB in use, %d MB left)."),
                  static_cast<int>(inUse), static_cast<int>(room));
  } else {
    std::snprintf(body, sizeof(body), "%s",
                  portTr("Last time, your device ended the game while you played, most likely to free memory."));
  }
  card(portTr("The system closed Paper Cut"),
       std::string(body) + " " +
           portTr("If it happens again, lower Texture upscaling or Supersampling in Settings > Graphics."));
}

// the device's tier by its memory: 0 under 4 GB, 1 under 8 GB, 2 more (or unknown)
// the device's tier. On iOS by this app's own limit, not the device's memory: an iPhone 17 Pro has 12 GB, but the
// system ends this app at about 3.4 GB (memory_record 11-30: 837 MB in use and 2538 left at the start), and its
// tier 2 allowed 3x supersampling and 4x texture upscaling
int tier() {
  if (sLimitMiB != 0) {
    return sLimitMiB < 2500 ? 0 : sLimitMiB < 4500 ? 1 : 2;
  }
  return sRamMiB == 0 ? 2 : sRamMiB < 3500 ? 0 : sRamMiB < 7000 ? 1 : 2;
}

// the capped settings: their keys, the highest value each tier allows (texture pack memory: Auto 0, then Low..
// Maximum), and the note's line for each, "<setting> <capped> on this device (<chosen> chosen)"
struct Capped {
  const char* key;
  int extra; // the cap: the tier plus this
  const char* label;
  const char* const* names;
  int count;
  const char* line; // (portTr: the names in it translated too)
};
const Capped kCapped[] = {
    {"texture_upscale", 0, "texture upscaling", kUpscaleNames, 3, "Texture upscaling %s on this device (%s chosen)"},
    {"supersample", 0, "supersampling", kSuperNames, 4, "Supersampling %s on this device (%s chosen)"},
    {"texture_pack_memory", 1, "texture pack memory", kPackNames, 5,
     "Texture pack memory %s on this device (%s chosen)"},
};

// the graphics capped by the device's memory, for the run: the note says each one, as capped and as chosen
// (it once said "Graphics lightened for this device's memory, this session only" and no more: an iPhone 17 Pro
// with Supersampling 4x chosen saw it every start, nothing saying what or why)
void capForDevice() {
  std::string changed, note;
  char what[160];
  for (const Capped& c : kCapped) {
    const int max = tier() + c.extra;
    int* v = portSettingsFind(c.key);
    if (v == nullptr || *v <= max) {
      continue;
    }
    const int was = *v;
    setForRun(c.key, max);
    const char* to = c.names[std::min(max, c.count - 1)];
    const char* from = c.names[std::min(was, c.count - 1)];
    std::snprintf(what, sizeof(what), "%s %s (from %s)", c.label, to, from);
    add(changed, what);
    std::snprintf(what, sizeof(what), portTr(c.line), portTr(to), portTr(from));
    note += note.empty() ? "" : "\n";
    note += what;
    if (std::strcmp(c.key, "texture_upscale") == 0) {
      portTextureUpscaleSet(max);
    }
  }
  std::printf("[memory] a device with %u MB: %s%s\n", sRamMiB, changed.empty() ? "the graphics as chosen" : "for this run ",
              changed.c_str());
  std::fflush(stdout);
  if (!note.empty()) {
    card(nullptr, note);
  }
}

// --- while playing ---

// A step's lighter settings (supersampling, texture upscaling, the pack's memory, the resolution) change the
// picture: applied mid-room, every texture swapped for a softer one and the picture went soft at once, on screen (the
// rule: nothing on screen pops or swaps). They wait for the next room change now, behind its
// transition; what a step lets go of that isn't on screen (caches, pipelines, models not drawn) goes at once. Short
// of half the low mark, or $TTYD_MEM_GUARD_NOW=1, they apply at once as before (the system ending the game is worse)
int sPendingSteps = 0;      // bits: the steps whose settings wait (1 << step)
std::string sPendingMap;    // the room they wait to leave
std::string sPendingWhy;

bool visibleNow(unsigned room) {
  static const bool now = envNumber("TTYD_MEM_GUARD_NOW", 0) != 0;
  const char* map = portModGameMap();
  return now || map == nullptr || map[0] == 0 || (room != 0 && room < lowRoomMiB() / 2) ||
         portRemakeMoviePlaying() != 0 || seqGetSeq() != 2;
}

std::string applyStepSettings(int step) {
  std::string changed;
  PortSettings* ps = portSettings();
  if (step == 1) {
    if (setForRun("supersample", 0)) {
      add(changed, "supersampling off");
    }
    if (const int* up = portSettingsFind("texture_upscale"); up != nullptr && *up > 0) {
      const int to = *up - 1;
      setForRun("texture_upscale", to);
      portTextureUpscaleSet(to);
      add(changed, to == 0 ? "texture upscaling off" : "texture upscaling 2x");
    }
    if (const int* pack = portSettingsFind("texture_pack_memory"); pack != nullptr && *pack > 1) {
      setForRun("texture_pack_memory", 1);
      add(changed, "texture pack memory Low");
    }
  } else if (sStep == 2) {
    if (setForRun("texture_upscale", 0)) {
      portTextureUpscaleSet(0);
      add(changed, "texture upscaling off");
    }
    if (ps->resolution != 1) {
      portSettingsSetForRun("resolution", "1");
      add(changed, "the picture at 480 lines");
    }
  }
  return changed;
}

void applySettingsNow(std::string changed, const char* why) {
  if (changed.empty()) {
    return;
  }
  std::printf("[memory] %s: for this run: %s\n", why, changed.c_str());
  std::fflush(stdout);
  portFlightMark("memory guard: %s: %s", why, changed.c_str());
  portSettingsApply();
  card(nullptr, portTr("Memory running low: lighter graphics for this session"));
}

void stepDown(const char* why) {
  const Uint64 now = SDL_GetTicks();
  if (sLastStep != 0 && now - sLastStep < sStepGap) {
    return;
  }
  sLastStep = now;
  sStep++;
  std::string changed;
  const bool atOnce = visibleNow(roomMiB());
  if (atOnce) {
    changed = applyStepSettings(sStep);
  } else if (sStep <= 2) {
    sPendingSteps |= 1 << sStep;
    const char* map = portModGameMap();
    sPendingMap = map != nullptr ? map : "";
    sPendingWhy = why;
    changed = "(lighter settings at the next room change)";
  }
  if (changed.empty() && sStepGap < kStepGapMaxMs) {
    sStepGap = std::min(sStepGap * 2, kStepGapMaxMs); // (only the textures to let go: less often)
  }
  // every step lets go of what is held and not drawn now, whether or not a setting changed: the static textures'
  // caches (made again from their bytes as drawn), the pipelines no draw asked for in two seconds (built again when
  // one does), the remake look's models this room hasn't drawn and its held texture files; from the second, the
  // remake rooms' textures at their smallest from the next room on. (Before, steps 3 and 4 changed nothing and
  // flushed only the texture caches: an iPhone at step 4 still gained 200 MB a room, 11-30)
  const unsigned before = inUseMiB();
  AuroraFlushStaticTextureCaches();
  AuroraTrimPipelines();
  AuroraReduceGpuMemory(); // (the staging, upload buffers and heaps the GPU backend pooled: after the next submit)
  portRemakeMemoryTrim(sStep);
  const unsigned inUse = inUseMiB(), room = roomMiB();
  if (before > inUse) {
    std::printf("[memory] step %d let go of %u MB at once\n", sStep, before - inUse);
  }
  portFlightMark("memory guard: %s (%u MB in use, %u MB left): step %d", why, inUse, room, sStep);
  std::printf("[memory] %s (%u MB in use, %u MB left): step %d, for this run: %s%s\n", why, inUse, room, sStep,
              changed.c_str(), changed.empty() ? "the textures let go" : ", the textures let go");
  std::fflush(stdout);
  if (atOnce && !changed.empty()) {
    portSettingsApply();
    card(nullptr, portTr("Memory running low: lighter graphics for this session"));
  }
  sample();
}

// (each frame) the steps' waiting settings at the room change (the new room loading behind its transition), or at
// once once memory runs that short
void pendingSteps() {
  if (sPendingSteps == 0) {
    return;
  }
  const char* map = portModGameMap();
  const bool left = map == nullptr || sPendingMap != map;
  if (!left && !visibleNow(roomMiB())) {
    return;
  }
  std::string changed;
  for (int step = 1; step <= 2; step++) {
    if ((sPendingSteps & (1 << step)) != 0) {
      const std::string c = applyStepSettings(step);
      if (!c.empty()) {
        add(changed, c.c_str());
      }
    }
  }
  sPendingSteps = 0;
  // (behind a room change's transition, the map still the old one, is the room change too)
  const bool changing = left || map == nullptr || map[0] == 0 || seqGetSeq() != 2;
  applySettingsNow(changed, changing ? "the room changed, a memory step's settings" : "little memory left");
}

void drawCards() {
  if (sCards.empty()) {
    return;
  }
  const Uint64 now = SDL_GetTicks();
  if (sCardFrom == 0) {
    // (a card waits for the game under way: not over the logos, the title, the opening storybook (dmo_00, the
    // curtain's top: a phone) or a remake movie; its time starts when it shows)
    const char* map = portModGameMap();
    if (seqGetSeq() != 2 || (map != nullptr && std::strncmp(map, "dmo", 3) == 0) || portRemakeMoviePlaying()) {
      return;
    }
    sCardFrom = now;
    std::printf("[memory] note shown: %s%s%s\n", sCards.front().title.c_str(),
                sCards.front().title.empty() ? "" : ": ", sCards.front().text.c_str());
    std::fflush(stdout);
  }
  if (now - sCardFrom >= kCardMs) {
    sCards.erase(sCards.begin());
    sCardFrom = 0;
    return;
  }
  if (portCleanFrame()) {
    return; // (media captures: nothing over the picture)
  }
  // a notice at the top in the game's window (port/ui_kit.h): the title over the text
  const Card& c = sCards.front();
  // (the cards are translated already, card()'s callers: never looked up again)
  const std::string game = portUiGameTextMade(c.title.empty() ? c.text.c_str() : (c.title + "\n" + c.text).c_str());
  if (game.size() < 240) {
    portUiPostNotice("memcard", PORT_UI_AT_TOP, 0, game.c_str());
  } else { // (longer than a posted text holds: the title and the text as two notices)
    portUiPostNotice("memcard", PORT_UI_AT_TOP, 0, portUiGameTextMade(c.title.c_str()));
    portUiPostNotice("memcard2", PORT_UI_AT_TOP, 0, portUiGameTextMade(c.text.c_str()));
  }
}

// a computer measuring a phone (its limit $TTYD_MEM_GUARD_LIMIT, off a phone): portMemGuardBudgetInUseMiB
bool emulated() { return !MEM_GUARD_PHONE && sLimitMiB != 0; }
std::atomic<unsigned> sEmuBase{0}; // this computer's in use at the first remake room's load (0: not yet)
unsigned phoneBase() {
  static const unsigned v = envNumber("TTYD_MEM_GUARD_PHONE_BASE", 1200);
  return v;
}
// a figure of this computer's as the phone would count it (see portMemGuardBudgetInUseMiB)
unsigned asPhone(unsigned use) {
  const unsigned base = sEmuBase.load();
  return (base != 0 && use > base ? use - base : 0) + phoneBase();
}

void sayPeak() {
  static bool said = false;
  const unsigned peak = sRunPeakMiB.load();
  if (said || peak == 0) {
    return;
  }
  said = true;
  if (emulated()) {
    const unsigned phone = asPhone(peak);
    std::printf("[memory] peak over the run: %u MB in use (%u%% of this app's limit, %u MB), as the phone counts it: "
                "this computer's %u MB less its %u MB at the first remake room, plus the phone's %u MB\n",
                phone, phone * 100 / sLimitMiB, sLimitMiB, peak, sEmuBase.load(), phoneBase());
  } else if (sLimitMiB != 0) {
    std::printf("[memory] peak over the run: %u MB in use (%u%% of this app's limit, %u MB)\n", peak,
                peak * 100 / sLimitMiB, sLimitMiB);
  } else {
    std::printf("[memory] peak over the run: %u MB in use\n", peak);
  }
  std::fflush(stdout);
}

void notePeak(unsigned use) {
  for (unsigned was = sPeakMiB.load(); use > was && !sPeakMiB.compare_exchange_weak(was, use);) {
  }
  for (unsigned was = sRunPeakMiB.load(); use > was && !sRunPeakMiB.compare_exchange_weak(was, use);) {
  }
}

void onExit() {
  sayPeak();
  writeRecord("a clean exit");
}

bool SDLCALL onEvent(void*, SDL_Event* e) {
  switch (e->type) {
  case SDL_EVENT_WILL_ENTER_BACKGROUND: // (iOS: the app switcher, a call, the lock; Android: paused)
  case SDL_EVENT_DID_ENTER_BACKGROUND:
    if (sBackground.exchange(1) == 0) {
      sWritePending = 1;
    }
    break;
  case SDL_EVENT_DID_ENTER_FOREGROUND:
    if (sBackground.exchange(0) != 0) {
      sWritePending = 1;
    }
    break;
  case SDL_EVENT_LOW_MEMORY:
    // (on screen only: Android trims a put-away app's memory, as a matter of course)
    if (sBackground.load() == 0) {
      sWarnings++;
      sWarnPending = 1;
    }
    break;
  case SDL_EVENT_TERMINATING:
    if (SDL_IsMainThread()) {
      writeRecord("the system ended it as asked");
    }
    break;
  default:
    break;
  }
  // a change of state written now on the game's thread (iOS may suspend it right after), else at the next frame
  if (sWritePending.load() && SDL_IsMainThread() && !sEnded) {
    sWritePending = 0;
    sample();
  }
  return true;
}

const bool sAdded = [] {
  portSettingsAddOverlay([](int) { portMemGuardFrame(); }, nullptr);
  portUiAddPoster(drawCards); // (the notes, posted in the game's frame)
  return true;
}();

} // namespace

// the memory now, for a flight mark: "1189 MB in use, 2186 MB left" (what is known of it)
extern "C" const char* portMemGuardNowText(void) {
  static thread_local char text[64];
  const unsigned use = inUseMiB(), room = roomMiB();
  std::snprintf(text, sizeof(text), "%u MB in use, %u MB left", use, room);
  return text;
}

namespace {
// the remake readers' marks (port/remake_elf.h rtMark: the tables made from the player's files) in the flight record
void remakeMark(const char* line) {
  portFlightMark("%s (%s)", line, portMemGuardNowText());
}
} // namespace

extern "C" void portMemGuardStart(const char* userPath) {
  rtSetMarkHook(remakeMark); // (every device: a computer's flight record says it too)
  const char* env = SDL_getenv("TTYD_MEM_GUARD");
  sOn = env != nullptr && env[0] != '\0' ? env[0] != '0' : MEM_GUARD_PHONE;
  if (!sOn || userPath == nullptr || userPath[0] == '\0') {
    sOn = false;
    return;
  }
  sRecord = std::string(userPath);
  while (sRecord.size() > 1 && (sRecord.back() == '/' || sRecord.back() == '\\')) {
    sRecord.pop_back();
  }
  sRecord += "/memory_record.txt";
  sRamMiB = ramMiB();
#if defined(__APPLE__) && TARGET_OS_IPHONE
  if (const unsigned use = inUseMiB(), left = roomMiB(); use != 0 && left != 0) {
    sLimitMiB = envNumber("TTYD_MEM_GUARD_LIMIT", use + left);
  }
#else
  sLimitMiB = envNumber("TTYD_MEM_GUARD_LIMIT", 0); // (tests: a phone's limit on a computer)
#endif
  sWarnAt = static_cast<int>(envNumber("TTYD_MEM_GUARD_WARN_AT", 0));
  sWarnAt = sWarnAt > 0 ? sWarnAt : -1;
  sKillAt = static_cast<int>(envNumber("TTYD_MEM_GUARD_KILL_AT", 0));
  sKillAt = sKillAt > 0 ? sKillAt : -1;
  sKillBg = envNumber("TTYD_MEM_GUARD_KILL_BG", 0) != 0;
  sStepGap = std::max<Uint64>(100, envNumber("TTYD_MEM_GUARD_GAP_MS", static_cast<unsigned>(kStepGapMs)));
  sPollMs = std::min(kPollMs, sStepGap);
  lookAtLastRun();
  capForDevice();
  char header[400];
  std::snprintf(header, sizeof(header),
                "# Paper Cut's memory record: the last minutes of the run, newest last (port/include/port/mem_guard.h)\n"
                "device %u MB%s, Paper Cut %s, %s\n",
                sRamMiB, limitText().c_str(),
#ifdef PORT_VERSION
                PORT_VERSION,
#else
                "?",
#endif
                settingsLine().c_str());
  sHeader = header;
  if (!SDL_AddEventWatch(onEvent, nullptr)) {
    std::printf("[memory] no event watch: %s\n", SDL_GetError());
  }
  std::atexit(onExit);
  sample();
  sLastPoll = SDL_GetTicks();
  std::fflush(stdout);
}

extern "C" void portMemGuardFrame(void) {
  if (ImGui::GetCurrentContext() == nullptr) {
    return;
  }
  {
    // Video memory ran out (a texture or an EFB copy the GPU couldn't make: GitHub #56's "Copy Conv Texture" on a
    // 6 GB card, an iGPU's shared memory): on every device, computers too, the same lighter graphics for the run.
    // Aurora never stops for it any more: the work is dropped, its texture caches let go (GXAurora.h).
    static unsigned sOutOfMemorySeen;
    const unsigned outOfMemory = AuroraOutOfMemoryCount();
    if (outOfMemory != sOutOfMemorySeen) {
      sOutOfMemorySeen = outOfMemory;
      std::printf("[memory] out of video memory (%u so far)\n", outOfMemory);
      stepDown("out of video memory");
    }
  }
  if (!sOn) {
    return; // (a computer: the note above only, drawCards' poster)
  }
  sFrames++;
  notePeak(inUseMiB());
  const Uint64 now = SDL_GetTicks();
  if (sWarnAt > 0 && sFrames == static_cast<unsigned long long>(sWarnAt)) {
    std::printf("[memory] test: a memory warning at frame %llu\n", sFrames);
    sWarnings++;
    sWarnPending = 1;
  }
  if (sKillAt > 0 && sFrames == static_cast<unsigned long long>(sKillAt)) {
    if (sKillBg) {
      sBackground = 1;
    }
    sample();
    std::printf("[memory] test: ended at frame %llu as the system would%s\n", sFrames,
                sKillBg ? ", in the background" : ", on screen");
    std::fflush(stdout);
    std::_Exit(9); // (no exit handlers: as a phone's system ends it)
  }
  pendingSteps();
  if (sWarnPending.exchange(0) != 0) {
    stepDown("the system's memory warning");
  } else if (now - sLastPoll >= sPollMs) {
    sLastPoll = now;
    const unsigned room = roomMiB();
    if (room != 0 && room < lowRoomMiB()) {
      stepDown("little memory left");
    } else if (sRingCount > 0) {
      // a fast climb (a remake room's load: 1.2 to 3.1 GB in five seconds on an iPhone, the 10 s samples missing
      // it) written at once, and said in the flight record, so a run the system ends shows what it was doing
      const unsigned use = inUseMiB();
      const Sample& last = sRing[sRingCount - 1];
      if (use > last.inUse + kJumpMiB) {
        portFlightMark("memory: %u MB in use (+%u MB in %u s), %u MB left", use, use - last.inUse,
                       static_cast<unsigned>(SDL_GetTicks() / 1000) - last.seconds, room);
        sample();
      }
    }
  }
  if (sWritePending.exchange(0) != 0 || now - sLastSample >= kSampleMs) {
    sample();
  }
}

extern "C" int portSettingChoiceMax(const int* value, const char** why) {
  if (!sOn || value == nullptr) {
    return -1; // (a computer: every choice)
  }
  for (const Capped& c : kCapped) {
    if (value == portSettingsFind(c.key)) {
      const int max = tier() + c.extra;
      if (max >= c.count - 1) {
        return -1;
      }
      if (why != nullptr) {
        *why = "Higher choices need more memory than this device has.";
      }
      return max;
    }
  }
  return -1;
}

extern "C" unsigned portMemGuardInUseMiB(void) {
  const unsigned use = inUseMiB();
  notePeak(use);
  return use;
}

extern "C" unsigned portMemGuardBudgetInUseMiB(void) {
  const unsigned use = portMemGuardInUseMiB();
  return emulated() && use != 0 ? asPhone(use) : use;
}

extern "C" void portMemGuardBudgetStart(void) {
  if (!emulated()) {
    return;
  }
  unsigned zero = 0;
  const unsigned use = inUseMiB();
  if (use != 0 && sEmuBase.compare_exchange_strong(zero, use)) {
    std::printf("[memory] phone emulation: this computer's %u MB in use at the first remake room taken as the phone's "
                "%u MB (limit %u MB): from here the budget counts the growth\n",
                use, phoneBase(), sLimitMiB);
    std::fflush(stdout);
  }
}

extern "C" unsigned portMemGuardPeakMiB(int reset) {
  notePeak(inUseMiB());
  return reset != 0 ? sPeakMiB.exchange(0) : sPeakMiB.load();
}

extern "C" unsigned portMemGuardLimitMiB(void) {
  if (sLimitMiB != 0) {
    return sLimitMiB; // (iOS: in use + left at the start; a computer measuring a phone: $TTYD_MEM_GUARD_LIMIT)
  }
#if defined(__ANDROID__)
  // (no limit of the app's own: what it uses plus what the whole system still has, the low-memory killer's view)
  const unsigned use = inUseMiB(), room = roomMiB();
  return use != 0 && room != 0 ? use + room : 0;
#else
  return 0;
#endif
}

extern "C" void portMemGuardQuit(void) {
  sayPeak();
  writeRecord("a clean exit"); // (once: nothing after it; no record when the guard is off)
}

extern "C" int portMemGuardClosedOnScreen(void) {
  return sClosedOnScreen ? 1 : 0;
}

extern "C" int portMemGuardLow(void) {
  static unsigned sRam; // (a computer's too: the guard itself reads it only on a phone)
  if (sRam == 0) {
    sRam = sRamMiB != 0 ? sRamMiB : ramMiB();
    sRam = sRam != 0 ? sRam : ~0u; // (unknown: not low)
  }
  return sRam < 3500 || sStep > 0 ? 1 : 0; // (capForDevice's under-4 GB tier; any step down this run)
}

// A shared online battle's entry (statesync_battle_pc.c, its fail-safe): a phone with too little room left to load
// another battle watches it from the field instead (#112: a 3.6 GB phone stalled 12 s a frame loading one). Short:
// less than the low mark plus 512 MB left, or the run stepped down twice already. A computer never is.
extern "C" int portMemGuardBattleShort(void) {
  if (!sOn) {
    return 0;
  }
  const unsigned room = roomMiB();
  const bool shortOfRoom = room != 0 && room < lowRoomMiB() + 512;
  if (shortOfRoom || sStep >= 2) {
    std::printf("[memory] a battle's entry: %u MB left (low under %u), step %d: short\n", room, lowRoomMiB(), sStep);
    std::fflush(stdout);
    return 1;
  }
  return 0;
}
