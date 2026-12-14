#if defined(__APPLE__)
#include <TargetConditionals.h>
#if TARGET_OS_IPHONE

#include "ios_virtual_pad.h"
#include "core/input.h"
#include <cstdint>
namespace mkb { void SetOverlayOpen(bool open); bool IsOverlayOpen(); void AddRawTouchDelta(int64_t dx, int64_t dy); }
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <execinfo.h>
#include <fcntl.h>
#include <signal.h>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

static char g_crash_log_path[1024] = {0};

static void IosSignalHandler(int sig, siginfo_t* info, void* /*ucontext*/) {
    int fd = ::open(g_crash_log_path, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (fd >= 0) {
        char header[256];
        int len = std::snprintf(header, sizeof(header),
            "=== PSI-OPS iOS CRASH ===\nSignal: %d (%s)\nFault Addr: %p\nBacktrace:\n",
            sig, strsignal(sig), info ? info->si_addr : nullptr);
        if (len > 0) (void)::write(fd, header, size_t(len));
        void* frames[64];
        int n = ::backtrace(frames, 64);
        ::backtrace_symbols_fd(frames, n, fd);
        ::close(fd);
    }
    ::signal(sig, SIG_DFL);
    ::raise(sig);
}

__attribute__((constructor))
static void InstallIosDebugLogger() {
    const char* home = std::getenv("HOME");
    if (!home) return;
    char log_path[1024];
    std::snprintf(log_path, sizeof(log_path), "%s/Documents/psiops_ios_debug.log", home);
    std::snprintf(g_crash_log_path, sizeof(g_crash_log_path), "%s/Documents/psiops_crash.log", home);

    (void)std::freopen(log_path, "w", stdout);
    (void)std::freopen(log_path, "a", stderr);
    std::setvbuf(stdout, nullptr, _IONBF, 0);
    std::setvbuf(stderr, nullptr, _IONBF, 0);

    std::time_t now = std::time(nullptr);
    std::fprintf(stderr, "=== Psi-Ops iOS Boot Log (%s) ===\nHOME=%s\n", std::ctime(&now), home);

    struct sigaction sa{};
    sa.sa_sigaction = &IosSignalHandler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO | SA_RESETHAND;
    for (int sig : {SIGSEGV, SIGBUS, SIGABRT, SIGILL, SIGTRAP}) {
        ::sigaction(sig, &sa, nullptr);
    }
}


static std::atomic<int32_t> g_touch_look_dx{0};
static std::atomic<int32_t> g_touch_look_dy{0};

extern "C" void ctrl_log(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    std::vfprintf(stderr, fmt, ap);
    va_end(ap);
}

extern "C" void mkb_set_vk(int, int) {}

extern "C" void pmenu_toggle(void) {
    mkb::SetOverlayOpen(!mkb::IsOverlayOpen());
}

extern "C" int pmenu_is_open(void) {
    return mkb::IsOverlayOpen() ? 1 : 0;
}

extern "C" void mkb_add_touch_look(long dx, long dy) {
    mkb::AddRawTouchDelta(int64_t(dx), int64_t(dy));
}

namespace ios_vpad {

void PollIntoPad(input::Pad& out) {
    if (!ios_vpad_active()) return;
    struct { uint64_t lo, hi; } state_qwords{0, 0};
    uint8_t* state = reinterpret_cast<uint8_t*>(&state_qwords);
    ios_vpad_fill_state(state);

    uint16_t btns = 0;
    std::memcpy(&btns, state + 4, 2);
    uint8_t lt = *(state + 6);
    uint8_t rt = *(state + 7);
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
    std::memcpy(&lx, state + 8, 2);
    std::memcpy(&ly, state + 10, 2);
    std::memcpy(&rx, state + 12, 2);
    std::memcpy(&ry, state + 14, 2);

    int32_t ldx = g_touch_look_dx.exchange(0, std::memory_order_relaxed);
    int32_t ldy = g_touch_look_dy.exchange(0, std::memory_order_relaxed);
    if (ldx != 0 || ldy != 0) {
        rx = int16_t(std::clamp(int32_t(rx) + ldx * 600, -32767, 32767));
        ry = int16_t(std::clamp(int32_t(ry) - ldy * 600, -32767, 32767));
    }

    out.connected = true;
    out.buttons |= (btns & 0x00FFu);
    uint8_t* a = out.analog;
    if (btns & 0x1000u) *(a + 0) = 255; // A
    if (btns & 0x2000u) *(a + 1) = 255; // B
    if (btns & 0x4000u) *(a + 2) = 255; // X
    if (btns & 0x8000u) *(a + 3) = 255; // Y
    if (btns & 0x0200u) *(a + 4) = 255; // RB -> Black
    if (btns & 0x0100u) *(a + 5) = 255; // LB -> White
    if (lt > *(a + 6)) *(a + 6) = lt;
    if (rt > *(a + 7)) *(a + 7) = rt;

    if (std::abs(int(lx)) > std::abs(int(out.lx))) out.lx = lx;
    if (std::abs(int(ly)) > std::abs(int(out.ly))) out.ly = ly;
    if (std::abs(int(rx)) > std::abs(int(out.rx))) out.rx = rx;
    if (std::abs(int(ry)) > std::abs(int(out.ry))) out.ry = ry;
}

}  // namespace ios_vpad
#endif
#endif
