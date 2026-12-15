#include "touch.hpp"

#include <atomic>
#include <chrono>
#include <cstdlib>
#include <cstring>

namespace touch {
namespace {

std::atomic<bool> g_enabled{false};
std::atomic<unsigned> g_buttons{0};
std::atomic<int> g_lx{128}, g_ly{128}, g_rx{128}, g_ry{128};
std::atomic<int> g_l2{0}, g_r2{0};
std::atomic<long long> g_tap_until{0};

long long now_ms() {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

int clamp_byte(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return value;
}

}  // namespace

void configure() {
    const char *value = std::getenv("REBLOOM_TOUCH");
    const bool on = value && (std::strcmp(value, "1") == 0 || std::strcmp(value, "on") == 0 ||
                              std::strcmp(value, "true") == 0);
    g_enabled.store(on, std::memory_order_relaxed);
}

bool enabled() { return g_enabled.load(std::memory_order_relaxed); }

void button(int button, bool down) {
    if (button < 0 || button >= ButtonCount) return;
    const unsigned bit = 1u << button;
    if (down) g_buttons.fetch_or(bit, std::memory_order_relaxed);
    else g_buttons.fetch_and(~bit, std::memory_order_relaxed);
}

void stick(int which, int x, int y) {
    x = clamp_byte(x);
    y = clamp_byte(y);
    if (which == 0) {
        g_lx.store(x, std::memory_order_relaxed);
        g_ly.store(y, std::memory_order_relaxed);
    } else {
        g_rx.store(x, std::memory_order_relaxed);
        g_ry.store(y, std::memory_order_relaxed);
    }
}

void trigger(int which, int value) {
    value = clamp_byte(value);
    if (which == 0) g_l2.store(value, std::memory_order_relaxed);
    else g_r2.store(value, std::memory_order_relaxed);
}

// A short tap on an empty part of the overlay: advance the game's text by
// pressing Cross for a moment (the launcher's "Tap to advance" switch).
void tap() { g_tap_until.store(now_ms() + 100, std::memory_order_relaxed); }

void reset() {
    g_buttons.store(0, std::memory_order_relaxed);
    g_lx.store(128, std::memory_order_relaxed);
    g_ly.store(128, std::memory_order_relaxed);
    g_rx.store(128, std::memory_order_relaxed);
    g_ry.store(128, std::memory_order_relaxed);
    g_l2.store(0, std::memory_order_relaxed);
    g_r2.store(0, std::memory_order_relaxed);
    g_tap_until.store(0, std::memory_order_relaxed);
}

State read() {
    State state;
    state.buttons = g_buttons.load(std::memory_order_relaxed);
    state.lx = g_lx.load(std::memory_order_relaxed);
    state.ly = g_ly.load(std::memory_order_relaxed);
    state.rx = g_rx.load(std::memory_order_relaxed);
    state.ry = g_ry.load(std::memory_order_relaxed);
    state.l2 = g_l2.load(std::memory_order_relaxed);
    state.r2 = g_r2.load(std::memory_order_relaxed);
    state.tapped = now_ms() < g_tap_until.load(std::memory_order_relaxed);
    return state;
}

}  // namespace touch

// C entry points for the iOS overlay (Android uses JNI for the same calls).
extern "C" void rebloom_touch_button(int button, int down) { touch::button(button, down != 0); }
extern "C" void rebloom_touch_stick(int which, int x, int y) { touch::stick(which, x, y); }
extern "C" void rebloom_touch_trigger(int which, int value) { touch::trigger(which, value); }
extern "C" void rebloom_touch_tap(void) { touch::tap(); }
extern "C" void rebloom_touch_reset(void) { touch::reset(); }
