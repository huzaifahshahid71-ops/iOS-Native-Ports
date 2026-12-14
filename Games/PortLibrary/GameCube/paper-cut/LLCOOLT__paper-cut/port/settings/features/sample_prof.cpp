// A sampling profiler for the game thread (Windows, $TTYD_SAMPLE_PROF=1; tests and measurement only): a thread
// stops the game thread every millisecond, reads its call stack and lets it go on, so a slow room change shows where
// its time went, the waits included (a wall-clock profile: a frame spent waiting on the GPU or a lock shows the wait's
// caller). The samples are grouped by phase (portSampleProfPhase: the room's cover, its first seconds shown), and each
// phase's top functions (inclusive and own) and stacks are written at portSampleProfDump or at exit, to
// $TTYD_SAMPLE_PROF_OUT (else stdout). Off: nothing runs and nothing is kept.
#include <cstdio>
#include <cstdlib>
#include <cstring>

extern "C" {
void portSampleProfPhase(const char* phase);
void portSampleProfDump(void);
void portSampleProfFrame(double ms, const char* note);
}

#if defined(_WIN32) && defined(_M_X64)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <dbghelp.h>
#include <tlhelp32.h>

#include <algorithm>
#include <atomic>
#include <map>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
constexpr int kDepth = 48;
constexpr size_t kMaxSamples = 400000;
constexpr int kMaxPhases = 64;

struct Sample {
  unsigned char phase;
  unsigned char n;
  unsigned char ran; // (the thread ran since its last sample: 0.5 M cycles or more; 0 = it waited, mostly)
  unsigned short gapMs, takeMs; // (since the thread's last sample; the stack's own taking, its suspend included)
  DWORD64 pc[kDepth];
};

std::atomic<bool> sOn{false};
HANDLE sGame = nullptr;
DWORD sGameId = 0;
Sample* sSamples = nullptr;
std::atomic<size_t> sCount{0};
std::atomic<int> sPhase{-1}; // (-1: not sampling)
char sPhaseNames[kMaxPhases][96];
int sPhaseCount = 0;
std::mutex sDumpMutex;

// the threads sampled besides the game's, found by their names: Aurora's FIFO processor (the GX commands' worker)
// and its render worker (Dawn's encoding and submits: what the game thread's frame slot waits on)
constexpr int kThreads = 3;
HANDLE sThreads[kThreads] = {nullptr, nullptr, nullptr}; // (0: the game thread, sGame)
const wchar_t* const kThreadFind[kThreads] = {nullptr, L"FIFO", L"render worker"};
const char* const kThreadTag[kThreads] = {"", " [fifo]", " [render]"};
unsigned sFifoLook = 0;

// Long frames (portSampleProfFrame): one frame's samples on their own, for a frame of seconds that a phase's totals
// hide (12-05: a room's first seconds shown held one frame of 3 to 5 s on a PC, the process nearly idle in it)
struct LongFrame {
  size_t from, to;
  double ms;
  char note[400];
};
constexpr double kLongFrameMs = 400.0;
constexpr size_t kMaxLongFrames = 64;
LongFrame sLong[kMaxLongFrames];
size_t sLongCount = 0;
size_t sFrameFrom = 0;

void findFifo() {
  HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPTHREAD, 0);
  if (snap == INVALID_HANDLE_VALUE) {
    return;
  }
  THREADENTRY32 te;
  te.dwSize = sizeof te;
  const DWORD pid = GetCurrentProcessId();
  for (BOOL ok = Thread32First(snap, &te); ok && (sThreads[1] == nullptr || sThreads[2] == nullptr);
       ok = Thread32Next(snap, &te)) {
    if (te.th32OwnerProcessID != pid || te.th32ThreadID == sGameId) {
      continue;
    }
    HANDLE th = OpenThread(THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_LIMITED_INFORMATION, FALSE,
                           te.th32ThreadID);
    if (th == nullptr) {
      continue;
    }
    PWSTR desc = nullptr;
    bool kept = false;
    if (SUCCEEDED(GetThreadDescription(th, &desc)) && desc != nullptr) {
      for (int t = 1; t < kThreads && !kept; t++) {
        if (sThreads[t] == nullptr && wcsstr(desc, kThreadFind[t]) != nullptr) {
          sThreads[t] = th;
          kept = true;
        }
      }
    }
    if (!kept) {
      CloseHandle(th);
    }
    if (desc != nullptr) {
      LocalFree(desc);
    }
  }
  CloseHandle(snap);
}

// one thread's stack into s (false: not taken)
bool takeStack(HANDLE th, Sample& s) {
  if (SuspendThread(th) == (DWORD)-1) {
    return false;
  }
  CONTEXT ctx;
  std::memset(&ctx, 0, sizeof ctx);
  ctx.ContextFlags = CONTEXT_FULL;
  int n = 0;
  if (GetThreadContext(th, &ctx)) {
    // (no allocation while the thread is stopped: it may hold the heap's lock)
    while (n < kDepth && ctx.Rip != 0) {
      s.pc[n++] = ctx.Rip;
      DWORD64 base = 0;
      PRUNTIME_FUNCTION f = RtlLookupFunctionEntry(ctx.Rip, &base, nullptr);
      if (f == nullptr) {
        // a leaf function: its return address is at the stack's top
        ctx.Rip = *reinterpret_cast<DWORD64*>(ctx.Rsp);
        ctx.Rsp += 8;
        continue;
      }
      PVOID handler = nullptr;
      DWORD64 frame = 0;
      RtlVirtualUnwind(UNW_FLAG_NHANDLER, base, ctx.Rip, f, &ctx, &handler, &frame, nullptr);
    }
  }
  ResumeThread(th);
  s.n = (unsigned char)n;
  return n > 0;
}

DWORD WINAPI sampler(LPVOID) {
  // (a high-resolution timer: Sleep(1) is 15.6 ms at the system's default tick)
  HANDLE timer = CreateWaitableTimerExW(nullptr, nullptr, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
  for (;;) {
    if (timer != nullptr) {
      LARGE_INTEGER due;
      due.QuadPart = -10000; // (1 ms)
      SetWaitableTimer(timer, &due, 0, nullptr, nullptr, FALSE);
      WaitForSingleObject(timer, INFINITE);
    } else {
      Sleep(1);
    }
    const int phase = sPhase.load(std::memory_order_relaxed);
    static ULONGLONG tickWas[kThreads] = {0, 0, 0};
    if (phase < 0) {
      std::memset(tickWas, 0, sizeof tickWas); // (no gap counted across the time not sampled)
      continue;
    }
    const size_t i = sCount.load(std::memory_order_relaxed);
    if (i >= kMaxSamples) {
      continue;
    }
    // the game thread, then Aurora's FIFO processor (the GX commands' worker: what the game thread's waits on it
    // spend), its samples under the phase's "[fifo]" twin
    if ((sThreads[1] == nullptr || sThreads[2] == nullptr) && ++sFifoLook % 500 == 1) {
      findFifo();
    }
    size_t at = i;
    static ULONG64 cyclesWas[kThreads] = {0, 0, 0};
    for (int t = 0; t < kThreads && at < kMaxSamples; t++) {
      HANDLE th = t == 0 ? sGame : sThreads[t];
      if (th == nullptr) {
        continue;
      }
      Sample& s = sSamples[at];
      ULONG64 cycles = 0;
      QueryThreadCycleTime(th, &cycles);
      const ULONGLONG t0 = GetTickCount64();
      if (takeStack(th, s)) {
        s.phase = (unsigned char)(phase + t * kMaxPhases);
        s.ran = cycles - cyclesWas[t] > 500000 ? 1 : 0; // (a third of its millisecond or more: not a wait; a stop's own cost is far less)
        // (the time since this thread's last sample: a long one is a stack that couldn't be taken, the thread held
        // in the kernel (a page read in, a driver's call) or this sampler not run, the machine itself stalled)
        const ULONGLONG t1 = GetTickCount64();
        const ULONGLONG gap = tickWas[t] != 0 ? t1 - tickWas[t] : 0;
        s.gapMs = (unsigned short)(gap > 65535 ? 65535 : gap);
        s.takeMs = (unsigned short)(t1 - t0 > 65535 ? 65535 : t1 - t0);
        tickWas[t] = t1;
        at++;
      }
      cyclesWas[t] = cycles;
    }
    sCount.store(at, std::memory_order_relaxed);
  }
  return 0;
}

bool init() {
  static int state = 0; // 0 unread, 1 on, 2 off
  if (state == 0) {
    const char* e = std::getenv("TTYD_SAMPLE_PROF");
    state = e != nullptr && e[0] == '1' ? 1 : 2;
    if (state == 1) {
      sSamples = static_cast<Sample*>(
          VirtualAlloc(nullptr, sizeof(Sample) * kMaxSamples, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
      DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &sGame,
                      THREAD_SUSPEND_RESUME | THREAD_GET_CONTEXT | THREAD_QUERY_INFORMATION |
                          THREAD_QUERY_LIMITED_INFORMATION,
                      FALSE, 0);
      sGameId = GetCurrentThreadId();
      if (sSamples == nullptr || sGame == nullptr) {
        state = 2;
      } else {
        HANDLE t = CreateThread(nullptr, 0, sampler, nullptr, 0, nullptr);
        if (t != nullptr) {
          SetThreadPriority(t, THREAD_PRIORITY_TIME_CRITICAL);
          CloseHandle(t);
        }
        sOn = true;
        std::atexit(portSampleProfDump);
      }
    }
  }
  return state == 1;
}

std::string symName(HANDLE proc, DWORD64 pc, std::unordered_map<DWORD64, std::string>& cache) {
  auto it = cache.find(pc);
  if (it != cache.end()) {
    return it->second;
  }
  alignas(SYMBOL_INFO) char buf[sizeof(SYMBOL_INFO) + 512];
  SYMBOL_INFO* si = reinterpret_cast<SYMBOL_INFO*>(buf);
  std::memset(buf, 0, sizeof buf);
  si->SizeOfStruct = sizeof(SYMBOL_INFO);
  si->MaxNameLen = 511;
  DWORD64 disp = 0;
  std::string name;
  if (SymFromAddr(proc, pc, &disp, si)) {
    name = si->Name;
    IMAGEHLP_MODULE64 mod;
    std::memset(&mod, 0, sizeof mod);
    mod.SizeOfStruct = sizeof mod;
    if (SymGetModuleInfo64(proc, pc, &mod) && _stricmp(mod.ModuleName, "ttyd-us") != 0 &&
        _strnicmp(mod.ModuleName, "ttyd", 4) != 0) {
      name = std::string(mod.ModuleName) + "!" + name;
    }
  } else {
    IMAGEHLP_MODULE64 mod;
    std::memset(&mod, 0, sizeof mod);
    mod.SizeOfStruct = sizeof mod;
    char tmp[64];
    std::snprintf(tmp, sizeof tmp, "0x%llx", (unsigned long long)pc);
    name = SymGetModuleInfo64(proc, pc, &mod) ? std::string(mod.ModuleName) + "!" + tmp : tmp;
  }
  cache.emplace(pc, name);
  return name;
}
} // namespace

extern "C" void portSampleProfPhase(const char* phase) {
  if (!init()) {
    return;
  }
  if (phase == nullptr) {
    sPhase = -1;
    return;
  }
  for (int i = 0; i < sPhaseCount; i++) {
    if (std::strcmp(sPhaseNames[i], phase) == 0) {
      sPhase = i;
      return;
    }
  }
  if (sPhaseCount >= kMaxPhases) {
    sPhase = -1;
    return;
  }
  std::snprintf(sPhaseNames[sPhaseCount], sizeof sPhaseNames[0], "%s", phase);
  sPhase = sPhaseCount++;
}

// (each frame, from the game thread) the frame just ended took ms: a long one keeps its samples' range, dumped on its
// own with the phase's (note: what else the frame held, said with it)
extern "C" void portSampleProfFrame(double ms, const char* note) {
  if (!sOn) {
    return;
  }
  const size_t now = sCount.load(std::memory_order_relaxed);
  if (ms >= kLongFrameMs && sLongCount < kMaxLongFrames && now > sFrameFrom) {
    LongFrame& f = sLong[sLongCount++];
    f.from = sFrameFrom;
    f.to = now;
    f.ms = ms;
    std::snprintf(f.note, sizeof f.note, "%s", note != nullptr ? note : "");
  }
  sFrameFrom = now;
}

extern "C" void portSampleProfDump(void) {
  if (!sOn) {
    return;
  }
  std::lock_guard<std::mutex> lock(sDumpMutex);
  const int was = sPhase.exchange(-1);
  Sleep(5); // (the sampler's last sample done)
  const size_t count = sCount.load();
  HANDLE proc = GetCurrentProcess();
  SymSetOptions(SYMOPT_UNDNAME | SYMOPT_DEFERRED_LOADS);
  static bool symInit = false;
  if (!symInit) {
    symInit = SymInitialize(proc, nullptr, TRUE) != FALSE;
  }
  const char* outPath = std::getenv("TTYD_SAMPLE_PROF_OUT");
  FILE* out = outPath != nullptr ? std::fopen(outPath, "a") : nullptr;
  FILE* o = out != nullptr ? out : stdout;
  std::unordered_map<DWORD64, std::string> cache;
  for (int ph = 0; ph < kThreads * kMaxPhases; ph++) {
    if (ph % kMaxPhases >= sPhaseCount) {
      continue;
    }
    std::map<std::string, size_t> incl, excl, chains, apps;
    size_t total = 0;
    for (size_t i = 0; i < count; i++) {
      const Sample& s = sSamples[i];
      if (s.phase != ph || s.n == 0) {
        continue;
      }
      total++;
      std::vector<std::string> names;
      names.reserve(s.n);
      for (int k = 0; k < s.n; k++) {
        names.push_back(symName(proc, s.pc[k], cache));
      }
      excl[names[0]]++;
      std::vector<std::string> seen;
      for (const std::string& nm : names) {
        if (std::find(seen.begin(), seen.end(), nm) == seen.end()) {
          seen.push_back(nm);
          incl[nm]++;
        }
      }
      std::string chain;
      for (int k = 0; k < (int)names.size() && k < 7; k++) {
        if (k) chain += " < ";
        chain += names[k];
      }
      chains[chain]++;
      // (the same with the system's own frames left out: the game's code that asked)
      std::string app;
      int na = 0;
      for (const std::string& nm : names) {
        if (nm.find('!') != std::string::npos || nm.rfind("std::", 0) == 0) {
          continue;
        }
        if (na) app += " < ";
        app += nm;
        if (++na == 6) break;
      }
      apps[app]++;
    }
    if (total == 0) {
      continue;
    }
    std::fprintf(o, "[sampleprof] phase %s%s: %zu samples (~%zu ms)\n", sPhaseNames[ph % kMaxPhases],
                 kThreadTag[ph / kMaxPhases], total, total);
    auto top = [&](const char* what, std::map<std::string, size_t>& m, size_t n) {
      std::vector<std::pair<size_t, std::string>> v;
      for (auto& kv : m) v.emplace_back(kv.second, kv.first);
      std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
      for (size_t i = 0; i < v.size() && i < n; i++) {
        std::fprintf(o, "[sampleprof]   %s %5.1f%% %6zu  %s\n", what, 100.0 * v[i].first / total, v[i].first,
                     v[i].second.c_str());
      }
    };
    top("incl", incl, 70);
    top("self", excl, 30);
    top("stack", chains, 20);
    top("app", apps, 40);
  }
  // each long frame's own samples: the game thread's and the FIFO worker's stacks, and how many of them ran
  for (size_t L = 0; L < sLongCount; L++) {
    const LongFrame& f = sLong[L];
    for (int t = 0; t < kThreads; t++) {
      std::map<std::string, size_t> chains;
      size_t total = 0, ran = 0, gapsMs = 0, worstGap = 0, worstTake = 0;
      std::string gapChain;
      for (size_t i = f.from; i < f.to && i < count; i++) {
        const Sample& s = sSamples[i];
        if (s.n == 0 || s.phase / kMaxPhases != t) {
          continue;
        }
        total++;
        ran += s.ran;
        gapsMs += s.gapMs > 20 ? s.gapMs : 0;
        worstTake = (std::max)(worstTake, size_t(s.takeMs));
        std::string chain;
        int na = 0;
        for (int k = 0; k < s.n && na < 9; k++) {
          const std::string nm = symName(proc, s.pc[k], cache);
          // (the system's frames on top, then the game's: whose wait it is)
          if (k > 3 && (nm.find('!') != std::string::npos || nm.rfind("std::", 0) == 0)) {
            continue;
          }
          if (na) chain += " < ";
          chain += nm;
          na++;
        }
        chains[chain]++;
        if (s.gapMs > worstGap) {
          worstGap = s.gapMs;
          gapChain = chain;
        }
      }
      std::fprintf(o,
                   "[sampleprof] long frame %.1f ms (%s) %s: %zu samples, the thread ran in %zu of them (%.0f%%)%s%s\n",
                   f.ms, sPhaseNames[sSamples[f.from].phase % kMaxPhases], t == 0 ? "game thread" : kThreadTag[t] + 1, total,
                   ran, total > 0 ? 100.0 * ran / total : 0.0, t == 0 && f.note[0] ? " | " : "",
                   t == 0 ? f.note : "");
      if (worstGap > 20) { // (a stack not taken for a while: the thread in the kernel, or the sampler not run)
        std::fprintf(o, "[sampleprof]   long gaps: %zu ms without a sample in all, the longest %zu ms (a stack took "
                        "%zu ms at most to take), before: %s\n", gapsMs, worstGap, worstTake, gapChain.c_str());
      }
      std::vector<std::pair<size_t, std::string>> v;
      for (auto& kv : chains) v.emplace_back(kv.second, kv.first);
      std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
      for (size_t i = 0; i < v.size() && i < 8; i++) {
        std::fprintf(o, "[sampleprof]   long %5.1f%% %6zu  %s\n", total ? 100.0 * v[i].first / total : 0.0,
                     v[i].first, v[i].second.c_str());
      }
    }
  }
  std::fflush(o);
  if (out != nullptr) {
    std::fclose(out);
  }
  sCount = 0;
  sFrameFrom = 0;
  sLongCount = 0;
  sPhaseCount = 0;
  (void)was;
}

#else
extern "C" void portSampleProfPhase(const char*) {}
extern "C" void portSampleProfDump(void) {}
extern "C" void portSampleProfFrame(double, const char*) {}
#endif
