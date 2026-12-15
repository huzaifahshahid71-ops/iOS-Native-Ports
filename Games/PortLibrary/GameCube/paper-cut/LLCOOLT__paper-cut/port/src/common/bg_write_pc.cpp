// Small files written off the game thread (port/include/port/bg_write.h; built with the room scripts' library, for
// both backends): one writer thread, the jobs in the order asked; appends to the same file in a row are joined into
// one open.
#include "port/bg_write.h"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <string>
#include <system_error>
#include <thread>

namespace {
namespace fs = std::filesystem;

struct Job {
  bool replace = false;
  std::string path, data;
};

std::mutex sMutex;
std::condition_variable sWake, sIdle;
std::deque<Job> sJobs;
bool sBusy = false;
bool sStarted = false;

fs::path pathOf(const std::string& p) {
#if defined(__cpp_char8_t)
  return fs::path(reinterpret_cast<const char8_t*>(p.c_str()));
#else
  return fs::u8path(p);
#endif
}

void run(const Job& j) {
  {
    // (its folder made when missing, here: a folder's make on the game thread held a room's frame for a second on a
    // PC whose disk was busy, 12-05)
    std::error_code ec;
    const fs::path dir = pathOf(j.path).parent_path();
    if (!dir.empty() && !fs::exists(dir, ec)) {
      fs::create_directories(dir, ec);
    }
  }
  if (j.replace) {
    const std::string fresh = j.path + ".new";
    {
      std::ofstream f(pathOf(fresh), std::ios::binary | std::ios::trunc);
      if (!f) {
        return;
      }
      f.write(j.data.data(), std::streamsize(j.data.size()));
      f.close(); // (the write is only known whole once flushed: on a full disk the close is what fails, and the
                 // rename then put an empty file over the good one, discover.txt on a full phone, 12-13)
      if (!f) {
        std::error_code rm;
        fs::remove(pathOf(fresh), rm);
        return;
      }
    }
    std::error_code ec;
    fs::rename(pathOf(fresh), pathOf(j.path), ec);
    return;
  }
  std::ofstream f(pathOf(j.path), std::ios::binary | std::ios::app);
  f.write(j.data.data(), std::streamsize(j.data.size()));
}

void worker() {
  std::unique_lock<std::mutex> lock(sMutex);
  for (;;) {
    sWake.wait(lock, [] { return !sJobs.empty(); });
    Job j = std::move(sJobs.front());
    sJobs.pop_front();
    // (the appends to the same file queued behind it: one open)
    while (!j.replace && !sJobs.empty() && !sJobs.front().replace && sJobs.front().path == j.path) {
      j.data += sJobs.front().data;
      sJobs.pop_front();
    }
    sBusy = true;
    lock.unlock();
    run(j);
    lock.lock();
    sBusy = false;
    if (sJobs.empty()) {
      sIdle.notify_all();
    }
  }
}

void push(Job&& j) {
  std::lock_guard<std::mutex> lock(sMutex);
  if (!sStarted) {
    sStarted = true;
    std::thread(worker).detach();
  }
  if (j.replace) {
    // (a newer whole file makes an older one still queued for the same path moot)
    for (auto it = sJobs.begin(); it != sJobs.end(); ++it) {
      if (it->replace && it->path == j.path) {
        it->data = std::move(j.data);
        sWake.notify_one();
        return;
      }
    }
  }
  sJobs.push_back(std::move(j));
  sWake.notify_one();
}
} // namespace

extern "C" void portBgAppend(const char* path, const char* data, size_t n) {
  if (path == nullptr || path[0] == '\0' || data == nullptr || n == 0) {
    return;
  }
  push(Job{false, path, std::string(data, n)});
}

extern "C" void portBgReplace(const char* path, const char* data, size_t n) {
  if (path == nullptr || path[0] == '\0') {
    return;
  }
  push(Job{true, path, std::string(data != nullptr ? data : "", data != nullptr ? n : 0)});
}

extern "C" void portBgFlush(void) {
  std::unique_lock<std::mutex> lock(sMutex);
  sIdle.wait(lock, [] { return sJobs.empty() && !sBusy; });
}

namespace {
std::atomic<long long> sLogFlushed{0};
std::atomic<bool> sLogPending{false}; // (a line left in the buffer by portLogFlushSoon)
long long nowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch())
      .count();
}
} // namespace

extern "C" void portLogFlushSoon(void) {
  const long long now = nowMs();
  long long was = sLogFlushed.load(std::memory_order_relaxed);
  if (now - was >= 50 && sLogFlushed.compare_exchange_strong(was, now, std::memory_order_relaxed)) {
    sLogPending.store(false, std::memory_order_relaxed);
    std::fflush(stdout);
  } else {
    sLogPending.store(true, std::memory_order_relaxed);
  }
}

extern "C" void portLogFlushFrame(void) {
  // (only when a line was left: a write a frame is a stall a frame where the log's file is slow to write)
  if (sLogPending.exchange(false, std::memory_order_relaxed)) {
    sLogFlushed.store(nowMs(), std::memory_order_relaxed);
    std::fflush(stdout);
  }
}

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <fcntl.h>
#include <io.h>
#include <windows.h>

namespace {
HANDLE sLogFile = INVALID_HANDLE_VALUE; // (the log's own file: stdout's before the pipe)
HANDLE sLogRead = nullptr;
std::atomic<long long> sLogWritten{0};
// the writer's read in hand (read from the pipe, not yet all in the file): an exit's drain writes what is left of it
char sLogBuf[1 << 16];
std::atomic<long> sHandAt{0}, sHandEnd{0};

void writeAll(const char* p, DWORD n) {
  DWORD at = 0;
  while (at < n) {
    DWORD w = 0;
    if (!WriteFile(sLogFile, p + at, n - at, &w, nullptr) || w == 0) {
      break;
    }
    at += w;
  }
}

DWORD WINAPI logPipeMain(void*) {
  for (;;) {
    DWORD n = 0, avail = 0;
    // (a read only of what is there, never one left waiting: the pipe's handle is synchronous, and a ReadFile
    // waiting for bytes holds every other call on it, the drain's PeekNamedPipe too, which then waited for good
    // when nothing more came: a crash's report, the boot-fail helper's start and the quit's teardown hung)
    if (!PeekNamedPipe(sLogRead, nullptr, 0, nullptr, &avail, nullptr)) {
      return 0;
    }
    if (avail == 0) {
      Sleep(2);
      continue;
    }
    if (!ReadFile(sLogRead, sLogBuf, avail < sizeof sLogBuf ? avail : (DWORD)sizeof sLogBuf, &n, nullptr) ||
        n == 0) {
      return 0;
    }
    sHandAt.store(0, std::memory_order_relaxed);
    sHandEnd.store((long)n, std::memory_order_release);
    DWORD at = 0;
    while (at < n) {
      DWORD w = 0;
      if (!WriteFile(sLogFile, sLogBuf + at, n - at, &w, nullptr) || w == 0) {
        break;
      }
      at += w;
      sHandAt.store((long)at, std::memory_order_release);
    }
    sHandEnd.store(0, std::memory_order_release);
    sLogWritten.fetch_add(n, std::memory_order_relaxed);
  }
}

// The process ending (exit, _Exit, ExitProcess: every thread but this one already gone, the writer's too) with lines
// still in stdout's buffer or the pipe: they are written to the file here. TerminateProcess runs no callback: its
// callers settle the pipe first (portLogPipeSettle).
void NTAPI logTlsCallback(PVOID, DWORD reason, PVOID) {
  if (reason != DLL_PROCESS_DETACH || sLogRead == nullptr) {
    return;
  }
  _fflush_nolock(stdout); // (no lock: a thread ended mid-printf may hold it; the bytes go into the pipe)
  const long end = sHandEnd.load(std::memory_order_acquire), at = sHandAt.load(std::memory_order_acquire);
  if (end > at) {
    writeAll(sLogBuf + at, (DWORD)(end - at)); // (the writer's last read, ended part-way through writing it)
  }
  static char rest[1 << 16];
  for (;;) {
    DWORD avail = 0, n = 0;
    if (!PeekNamedPipe(sLogRead, nullptr, 0, nullptr, &avail, nullptr) || avail == 0 ||
        !ReadFile(sLogRead, rest, sizeof rest, &n, nullptr) || n == 0) {
      break;
    }
    writeAll(rest, n);
  }
}
} // namespace

extern "C" {
#pragma comment(linker, "/INCLUDE:_tls_used")
#pragma comment(linker, "/INCLUDE:portLogTlsCallback")
#pragma section(".CRT$XLP", long, read)
__declspec(allocate(".CRT$XLP")) extern const PIMAGE_TLS_CALLBACK portLogTlsCallback = logTlsCallback;
}

extern "C" void portLogPipeStart(void) {
  const char* e = std::getenv("TTYD_LOGPIPE");
  if ((e != nullptr && e[0] == '0') || sLogRead != nullptr) {
    return;
  }
  const HANDLE out = reinterpret_cast<HANDLE>(_get_osfhandle(_fileno(stdout)));
  if (out == INVALID_HANDLE_VALUE || out == nullptr || GetFileType(out) != FILE_TYPE_DISK) {
    return;
  }
  HANDLE file = INVALID_HANDLE_VALUE, r = nullptr, w = nullptr;
  // (inheritable: it stays the process's STD_OUTPUT_HANDLE below, what every process this one starts is given)
  if (!DuplicateHandle(GetCurrentProcess(), out, GetCurrentProcess(), &file, 0, TRUE, DUPLICATE_SAME_ACCESS)) {
    return;
  }
  if (!CreatePipe(&r, &w, nullptr, 4u << 20)) {
    CloseHandle(file);
    return;
  }
  const int fd = _open_osfhandle(reinterpret_cast<intptr_t>(w), _O_WRONLY | _O_TEXT);
  if (fd < 0) {
    CloseHandle(file), CloseHandle(r), CloseHandle(w);
    return;
  }
  sLogFile = file;
  sLogRead = r;
  HANDLE th = CreateThread(nullptr, 0, logPipeMain, nullptr, 0, nullptr);
  if (th == nullptr) {
    _close(fd);
    CloseHandle(file), CloseHandle(r);
    sLogFile = INVALID_HANDLE_VALUE;
    sLogRead = nullptr;
    return;
  }
  SetThreadDescription(th, L"Log writer");
  CloseHandle(th);
  std::fflush(stdout);
  _dup2(fd, _fileno(stdout)); // (stdout's buffer and mode as they were: only where its bytes go changes)
  _close(fd);
  // _dup2 made the pipe the process's STD_OUTPUT_HANDLE too: the file again there, so a process this one starts (the
  // boot-fail helper and the game it starts again, a restart, the launcher's) writes to the log itself, not into a
  // pipe whose reader ends with this process (0.7.0 regression: every line after a stalled start was lost)
  SetStdHandle(STD_OUTPUT_HANDLE, file);
  std::atexit([] { portLogPipeDrain(2000); });
}

extern "C" void portLogPipeSettle(unsigned ms) {
  if (sLogRead == nullptr) {
    return;
  }
  const ULONGLONG until = GetTickCount64() + ms;
  int idle = 0; // (twice idle, 2 ms apart: the writer between its read's return and marking the bytes in hand)
  for (;;) {
    DWORD avail = 0;
    if (!PeekNamedPipe(sLogRead, nullptr, 0, nullptr, &avail, nullptr) || GetTickCount64() >= until) {
      return;
    }
    idle = avail == 0 && sHandEnd.load(std::memory_order_acquire) == 0 ? idle + 1 : 0;
    if (idle >= 2) {
      return;
    }
    Sleep(2);
  }
}

extern "C" void portLogPipeDrain(unsigned ms) {
  if (sLogRead == nullptr) {
    return;
  }
  std::fflush(stdout);
  portLogPipeSettle(ms);
}
#else
extern "C" void portLogPipeStart(void) {}
extern "C" void portLogPipeDrain(unsigned) {}
extern "C" void portLogPipeSettle(unsigned) {}
#endif
