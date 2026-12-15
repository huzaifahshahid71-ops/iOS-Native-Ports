#include <TargetConditionals.h>
#if defined(__APPLE__) && TARGET_OS_IPHONE

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <execinfo.h>
#include <fcntl.h>
#include <signal.h>
#include <sys/stat.h>
#include <unistd.h>

static int g_boot_fd = -1;

extern "C" void NierBootLog(const char* msg) {
  if (g_boot_fd < 0) {
    const char* home = std::getenv("HOME");
    if (!home || !*home) return;
    char dir[1024];
    std::snprintf(dir, sizeof(dir), "%s/Documents", home);
    mkdir(dir, 0755);
    char path[1024];
    std::snprintf(path, sizeof(path), "%s/Documents/boot_trace.txt", home);
    g_boot_fd = open(path, O_WRONLY | O_CREAT | O_APPEND, 0644);
  }
  if (g_boot_fd >= 0 && msg) {
    write(g_boot_fd, msg, std::strlen(msg));
    write(g_boot_fd, "\n", 1);
    fsync(g_boot_fd);
  }
}

static void CrashSignalHandler(int sig) {
  char buf[128];
  std::snprintf(buf, sizeof(buf), "\n=== CRASH SIGNAL %d ===", sig);
  NierBootLog(buf);
  if (g_boot_fd >= 0) {
    void* frames[64];
    int count = backtrace(frames, 64);
    backtrace_symbols_fd(frames, count, g_boot_fd);
    fsync(g_boot_fd);
    close(g_boot_fd);
  }
  _exit(128 + sig);
}

__attribute__((constructor(101))) static void InitIosBootLog() {
  const char* home = std::getenv("HOME");
  if (home && *home) {
    char path[1024];
    std::snprintf(path, sizeof(path), "%s/Documents/boot_trace.txt", home);
    unlink(path);
  }
  setenv("MVK_CONFIG_LOG_LEVEL", "2", 1);
  setenv("NIER_VTX_EXPAND", "1", 1);
  setenv("MVK_CONFIG_LOG_LEVEL", "2", 1);
  NierBootLog("=== NieR iOS Boot Constructor Reached ===");
  if (g_boot_fd >= 0) {
    dup2(g_boot_fd, STDERR_FILENO);
    setvbuf(stderr, nullptr, _IONBF, 0);
  }
  if (g_boot_fd >= 0) {
    dup2(g_boot_fd, STDERR_FILENO);
    setvbuf(stderr, nullptr, _IONBF, 0);
  }
  signal(SIGABRT, CrashSignalHandler);
  signal(SIGSEGV, CrashSignalHandler);
  signal(SIGBUS, CrashSignalHandler);
  signal(SIGILL, CrashSignalHandler);
  signal(SIGTRAP, CrashSignalHandler);
}

#endif
