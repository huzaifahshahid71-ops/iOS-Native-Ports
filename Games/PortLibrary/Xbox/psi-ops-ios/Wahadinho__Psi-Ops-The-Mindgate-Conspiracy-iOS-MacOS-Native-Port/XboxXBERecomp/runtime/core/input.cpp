// controllers through SDL: Xbox, PlayStation and Switch pads read into the console controller's report
#include "core/input.h"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <mutex>
#include <sstream>
#include <utility>
#include <vector>

#include <SDL3/SDL.h>

#include "app/app.h"
#include "core/log.h"

namespace input {

namespace {

// a controller takes the lowest free port when it is plugged in and keeps it until it is unplugged
std::mutex g_lock;
bool g_sdl = false;
#ifdef _WIN32
bool g_sdl_compat_xinput = false;
#endif
SDL_Gamepad* g_pads[4] = {};
std::atomic<bool> g_touchpad_as_back{true};
std::atomic<uint32_t> g_rumble_strength{100};
std::atomic<uint32_t> g_deadzone_left_pct{15};
std::atomic<uint32_t> g_deadzone_right_pct{15};
std::atomic<uint16_t> g_last_rumble_l[4] = {};
std::atomic<uint16_t> g_last_rumble_r[4] = {};
uint16_t g_active_rumble_l[4] = {};
uint16_t g_active_rumble_r[4] = {};
uint64_t g_rumble_refresh_ms[4] = {};
uint64_t g_test_rumble_until_ms[4] = {};
std::atomic<PresentCallback> g_present_cb{nullptr};
std::atomic<ShutdownCallback> g_shutdown_cb{nullptr};

void ApplyRadialDeadzone(int16_t& x, int16_t& y, uint32_t dz_pct) {
    if (dz_pct == 0u) return;
    double dz = std::clamp(double(dz_pct) / 100.0, 0.0, 0.45);
    double nx = double(x) / 32767.0;
    double ny = double(y) / 32767.0;
    double mag = std::hypot(nx, ny);
    if (mag <= dz) {
        x = 0;
        y = 0;
        return;
    }
    double scaled = std::min(1.0, (mag - dz) / (1.0 - dz));
    double factor = (scaled / mag) * 32767.0;
    x = int16_t(std::clamp(std::lround(nx * factor), -32768L, 32767L));
    y = int16_t(std::clamp(std::lround(ny * factor), -32768L, 32767L));
}

void LoadGameControllerDb() {
    auto try_load = [](const std::filesystem::path& p) {
        if (p.empty()) return;
        std::error_code ec;
        if (!std::filesystem::is_regular_file(p, ec)) return;
        int added = SDL_AddGamepadMappingsFromFile(p.string().c_str());
        if (added >= 0) {
            LOGR("input: loaded %d gamepad mapping(s) from %s", added, p.string().c_str());
        } else {
            LOGW("input: failed to load %s: %s", p.string().c_str(), SDL_GetError());
        }
    };
    if (const char* env = std::getenv("SDL_GAMECONTROLLERCONFIG_FILE"); env && *env) {
        try_load(std::filesystem::path(env));
    }
    const auto exe = app::ExeDir();
    try_load(exe / "gamecontrollerdb.txt");
    try_load(exe / "config" / "gamecontrollerdb.txt");
    try_load(exe / "assets" / "gamecontrollerdb.txt");
}

void RefreshSustainedRumbleLocked(uint64_t now_ms) {
    for (int i = 0; i < 4; ++i) {
        if (!g_pads[i]) continue;
        if (g_test_rumble_until_ms[i] != 0 && now_ms >= g_test_rumble_until_ms[i]) {
            g_test_rumble_until_ms[i] = 0;
            if (g_active_rumble_l[i] == 0 && g_active_rumble_r[i] == 0) {
                SDL_RumbleGamepad(g_pads[i], 0, 0, 0);
            } else {
                SDL_RumbleGamepad(g_pads[i], g_active_rumble_l[i], g_active_rumble_r[i], 65535u);
                g_rumble_refresh_ms[i] = now_ms;
            }
            continue;
        }
        if ((g_active_rumble_l[i] || g_active_rumble_r[i]) && now_ms - g_rumble_refresh_ms[i] >= 3000u) {
            SDL_RumbleGamepad(g_pads[i], g_active_rumble_l[i], g_active_rumble_r[i], 65535u);
            g_rumble_refresh_ms[i] = now_ms;
        }
    }
}

struct AutotestPadEvent {
    uint64_t start_val = 0;
    uint64_t end_val = 0;
    uint16_t buttons = 0;
    uint8_t analog[8] = {};
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
    bool has_sticks = false;
    bool by_time_ms = false;
};

struct AutotestCaptureEvent {
    uint64_t target_val = 0;
    std::filesystem::path path;
    bool triggered = false;
    bool by_time_ms = false;
};

struct AutotestState {
    std::once_flag init_once;
    bool active = false;
    std::filesystem::path out_dir;
    std::vector<AutotestPadEvent> pads;
    std::vector<AutotestCaptureEvent> captures;
    uint64_t exit_frame = 0;
    uint64_t exit_ms = 0;
    bool exit_posted = false;
    std::mutex lock;
    std::atomic<uint64_t> present_frame{0};
    std::atomic<bool> clock_started{false};
    std::chrono::steady_clock::time_point start_tp{};
};

AutotestState g_autotest;

std::string UpperAsciiToken(std::string s) {
    for (char& c : s) c = char(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

void ApplyButtonToken(const std::string& tok, AutotestPadEvent& ev) {
    std::string u = UpperAsciiToken(tok);
    if (u.empty() || u == "NONE" || u == "0") return;
    if (u == "UP" || u == "DPAD_UP") ev.buttons |= 1u << 0;
    else if (u == "DOWN" || u == "DPAD_DOWN") ev.buttons |= 1u << 1;
    else if (u == "LEFT" || u == "DPAD_LEFT") ev.buttons |= 1u << 2;
    else if (u == "RIGHT" || u == "DPAD_RIGHT") ev.buttons |= 1u << 3;
    else if (u == "START") ev.buttons |= 1u << 4;
    else if (u == "BACK") ev.buttons |= 1u << 5;
    else if (u == "LTHUMB" || u == "LS" || u == "L3") ev.buttons |= 1u << 6;
    else if (u == "RTHUMB" || u == "RS" || u == "R3") ev.buttons |= 1u << 7;
    else if (u == "A") ev.analog[0] = 0xFF;
    else if (u == "B") ev.analog[1] = 0xFF;
    else if (u == "X") ev.analog[2] = 0xFF;
    else if (u == "Y") ev.analog[3] = 0xFF;
    else if (u == "BLACK" || u == "RB") ev.analog[4] = 0xFF;
    else if (u == "WHITE" || u == "LB") ev.analog[5] = 0xFF;
    else if (u == "LT" || u == "LTRIGGER") ev.analog[6] = 0xFF;
    else if (u == "RT" || u == "RTRIGGER") ev.analog[7] = 0xFF;
}

void EnsureAutotestLoaded() {
    std::call_once(g_autotest.init_once, [] {
        const char* script_env = std::getenv("XBE_AUTOTEST_SCRIPT");
        if (!script_env || !*script_env) return;
        std::filesystem::path script_path(script_env);
        std::ifstream f(script_path);
        if (!f) {
            LOGE("autotest: failed to open XBE_AUTOTEST_SCRIPT=%s", script_env);
            return;
        }
        const char* out_env = std::getenv("XBE_AUTOTEST_OUT_DIR");
        if (!out_env || !*out_env) out_env = std::getenv("XBE_CAPTURE_DIR");
        g_autotest.out_dir = (out_env && *out_env) ? std::filesystem::path(out_env) : app::ExeDir();
        std::error_code ec;
        std::filesystem::create_directories(g_autotest.out_dir, ec);

        std::string line;
        while (std::getline(f, line)) {
            size_t hash = line.find('#');
            if (hash != std::string::npos) line.resize(hash);
            std::istringstream iss(line);
            std::string cmd;
            if (!(iss >> cmd)) continue;
            std::string ucmd = UpperAsciiToken(cmd);
            if (ucmd == "PAD" || ucmd == "PAD_MS") {
                AutotestPadEvent ev{};
                ev.by_time_ms = (ucmd == "PAD_MS");
                std::string btns;
                if (!(iss >> ev.start_val >> ev.end_val >> btns)) continue;
                std::stringstream bss(btns);
                std::string tok;
                while (std::getline(bss, tok, ',')) ApplyButtonToken(tok, ev);
                int lx = 0, ly = 0, rx = 0, ry = 0, lt = 0, rt = 0;
                if (iss >> lx >> ly >> rx >> ry) {
                    ev.lx = int16_t(std::clamp(lx, -32768, 32767));
                    ev.ly = int16_t(std::clamp(ly, -32768, 32767));
                    ev.rx = int16_t(std::clamp(rx, -32768, 32767));
                    ev.ry = int16_t(std::clamp(ry, -32768, 32767));
                    ev.has_sticks = true;
                    if (iss >> lt) ev.analog[6] = std::max(ev.analog[6], uint8_t(std::clamp(lt, 0, 255)));
                    if (iss >> rt) ev.analog[7] = std::max(ev.analog[7], uint8_t(std::clamp(rt, 0, 255)));
                }
                g_autotest.pads.push_back(ev);
            } else if (ucmd == "CAPTURE" || ucmd == "CAPTURE_MS") {
                uint64_t target = 0;
                std::string fname;
                if (!(iss >> target >> fname)) continue;
                std::filesystem::path p(fname);
                if (p.is_relative()) p = g_autotest.out_dir / p;
                g_autotest.captures.push_back({target, std::move(p), false, ucmd == "CAPTURE_MS"});
            } else if (ucmd == "EXIT") {
                uint64_t frame = 0;
                if (iss >> frame) g_autotest.exit_frame = std::max(g_autotest.exit_frame, frame);
            } else if (ucmd == "EXIT_MS") {
                uint64_t ms = 0;
                if (iss >> ms) g_autotest.exit_ms = std::max(g_autotest.exit_ms, ms);
            }
        }
        g_autotest.active = true;
        LOGR("autotest: loaded %s (pads=%zu captures=%zu exit_frame=%llu exit_ms=%llu out=%s)",
             script_path.string().c_str(), g_autotest.pads.size(), g_autotest.captures.size(),
             (unsigned long long)g_autotest.exit_frame, (unsigned long long)g_autotest.exit_ms,
             g_autotest.out_dir.string().c_str());
    });
}
#ifndef _WIN32
std::atomic<bool> g_hotplug_dirty{false};

bool SDLCALL PadEventWatch(void*, SDL_Event* e) {
    if (e && (e->type == SDL_EVENT_GAMEPAD_ADDED || e->type == SDL_EVENT_GAMEPAD_REMOVED)) {
        g_hotplug_dirty.store(true, std::memory_order_release);
    }
    return true;
}
#endif

void AddPad(SDL_JoystickID id) {
    for (SDL_Gamepad* pad : g_pads)
        if (pad && SDL_GetGamepadID(pad) == id) return;
    SDL_Gamepad** slot = std::find(std::begin(g_pads), std::end(g_pads), nullptr);
    if (slot == std::end(g_pads)) return;
    *slot = SDL_OpenGamepad(id);
    const char* name = *slot ? SDL_GetGamepadName(*slot) : SDL_GetError();
    LOGI("input: controller %d %s: %s", int(slot - g_pads) + 1, *slot ? "plugged in" : "failed to open", name ? name : "");
}

void RemovePad(SDL_JoystickID id) {
    for (int i = 0; i < 4; i++) {
        if (!g_pads[i] || SDL_GetGamepadID(g_pads[i]) != id) continue;
        SDL_CloseGamepad(g_pads[i]);
        g_pads[i] = nullptr;
        LOGI("input: controller %d unplugged", i + 1);
    }
}

// once a millisecond at most, however many ports and threads read
void UpdatePads() {
    static uint64_t last = 0;
    uint64_t now = SDL_GetTicks();
    if (!g_sdl || now == last) return;
    last = now;
    RefreshSustainedRumbleLocked(now);
#ifdef _WIN32
    SDL_PumpEvents();
    SDL_Event e;
    while (SDL_PeepEvents(&e, 1, SDL_GETEVENT, SDL_EVENT_FIRST, SDL_EVENT_LAST) == 1) {
        if (e.type == SDL_EVENT_GAMEPAD_ADDED) AddPad(e.gdevice.which);
        else if (e.type == SDL_EVENT_GAMEPAD_REMOVED) RemovePad(e.gdevice.which);
    }
#else
    // On Linux NEVER call SDL_PumpEvents() or SDL_PeepEvents(FIRST..LAST) off the main thread!
    // When video is not active (headless), SDL_UpdateGamepads() safely refreshes joystick state.
    const bool has_video = (SDL_WasInit(SDL_INIT_VIDEO) != 0);
    if (!has_video) SDL_UpdateGamepads();
    static uint64_t last_scan = 0;
    if (g_hotplug_dirty.exchange(false, std::memory_order_acq_rel) || (!has_video && now - last_scan >= 250)) {
        last_scan = now;
        int count = 0;
        SDL_JoystickID* ids = SDL_GetGamepads(&count);
        for (int i = 0; i < 4; ++i) {
            if (!g_pads[i]) continue;
            SDL_JoystickID cur_id = SDL_GetGamepadID(g_pads[i]);
            bool present = false;
            if (ids) {
                for (int j = 0; j < count; ++j) {
                    if (ids[j] == cur_id) {
                        present = true;
                        break;
                    }
                }
            }
            if (!present || !SDL_GamepadConnected(g_pads[i])) RemovePad(cur_id);
        }
        if (ids) {
            for (int j = 0; j < count; ++j) AddPad(ids[j]);
            SDL_free(ids);
        }
    }
#endif
}

}  // namespace

void Init() {
#ifdef _WIN32
    bool is_wine = app::IsWineOrProton();
    bool compat_xinput = is_wine || app::Get().controller_xinput_compat;
    if (g_sdl) {
        if (compat_xinput != g_sdl_compat_xinput) ReinitIfNeeded();
        return;  // started already for the launcher or game code window
    }
    // WGI reads triggers apart and HIDAPI takes PlayStation/Switch pads. On Wine/Proton or when XInput compat is
    // enabled (Steam Deck / Win10 LTSC / virtual pads), prefer XInput + HIDAPI over WGI.
    SDL_SetHint(SDL_HINT_JOYSTICK_THREAD, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_WGI, compat_xinput ? "0" : "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_RAWINPUT, "0");
    SDL_SetHint(SDL_HINT_XINPUT_ENABLED, compat_xinput ? "1" : "0");
    SDL_SetHint(SDL_HINT_JOYSTICK_DIRECTINPUT, "0");
    if (!SDL_Init(SDL_INIT_GAMEPAD)) {
        LOGE("input: SDL failed to start, no controllers: %s", SDL_GetError());
        return;
    }
    int v = SDL_GetVersion();
    g_sdl_compat_xinput = compat_xinput;
#else
    if (g_sdl) return;
    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    if (!SDL_InitSubSystem(SDL_INIT_GAMEPAD)) {
        LOGE("input: SDL failed to start gamepad subsystem, no controllers: %s", SDL_GetError());
        return;
    }
    SDL_AddEventWatch(PadEventWatch, nullptr);
    int v = SDL_GetVersion();
#endif
    LoadGameControllerDb();
    LOGR("input: SDL %d.%d.%d backend=%s", SDL_VERSIONNUM_MAJOR(v), SDL_VERSIONNUM_MINOR(v), SDL_VERSIONNUM_MICRO(v),
         BackendLabel());
    std::lock_guard lock(g_lock);
    g_sdl = true;
    int count = 0;
    if (SDL_JoystickID* ids = SDL_GetGamepads(&count)) {
        for (int i = 0; i < count; i++) AddPad(ids[i]);
        SDL_free(ids);
    }
}

void ReinitIfNeeded() {
#ifdef _WIN32
    bool want = app::IsWineOrProton() || app::Get().controller_xinput_compat;
    if (!g_sdl || want == g_sdl_compat_xinput) return;
    {
        std::lock_guard lock(g_lock);
        for (int i = 0; i < 4; ++i) {
            if (g_pads[i]) {
                SDL_CloseGamepad(g_pads[i]);
                g_pads[i] = nullptr;
            }
        }
        g_sdl = false;
    }
    SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
    Init();
#endif
}

const char* BackendLabel() {
#ifdef _WIN32
    if (g_sdl_compat_xinput) return app::IsWineOrProton() ? "XInput + HIDAPI [Wine/Proton]" : "XInput + HIDAPI [Compat]";
    return "WGI + HIDAPI";
#else
    const char* deck = std::getenv("SteamDeck");
    if (deck && std::strcmp(deck, "1") == 0) return "SDL3 evdev + HIDAPI [Steam Deck]";
    return "SDL3 evdev + HIDAPI";
#endif
}

Pad Poll(int port) {
    EnsureAutotestLoaded();
    Pad p;
    if (g_autotest.active) {
        if (port == 0) {
            p.connected = true;
            uint64_t f = g_autotest.present_frame.load(std::memory_order_acquire);
            uint64_t ms = 0;
            if (g_autotest.clock_started.load(std::memory_order_acquire)) {
                auto elapsed = std::chrono::steady_clock::now() - g_autotest.start_tp;
                if (elapsed > std::chrono::steady_clock::duration::zero())
                    ms = uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(elapsed).count());
            }
            for (const AutotestPadEvent& ev : g_autotest.pads) {
                uint64_t cur = ev.by_time_ms ? ms : f;
                if (cur < ev.start_val || cur > ev.end_val) continue;
                p.buttons |= ev.buttons;
                for (int i = 0; i < 8; ++i) p.analog[i] = std::max(p.analog[i], ev.analog[i]);
                if (ev.has_sticks) {
                    p.lx = ev.lx;
                    p.ly = ev.ly;
                    p.rx = ev.rx;
                    p.ry = ev.ry;
                }
            }
        }
        if (app::kGame.pad) app::kGame.pad(port, p);
        return p;
    }
    {
        std::lock_guard lock(g_lock);
        UpdatePads();
        if (SDL_Gamepad* pad = port >= 0 && port < 4 ? g_pads[port] : nullptr) {
            p.connected = true;
            constexpr SDL_GamepadButton kButtons[] = {
                SDL_GAMEPAD_BUTTON_DPAD_UP,   SDL_GAMEPAD_BUTTON_DPAD_DOWN,  SDL_GAMEPAD_BUTTON_DPAD_LEFT,
                SDL_GAMEPAD_BUTTON_DPAD_RIGHT, SDL_GAMEPAD_BUTTON_START,     SDL_GAMEPAD_BUTTON_BACK,
                SDL_GAMEPAD_BUTTON_LEFT_STICK, SDL_GAMEPAD_BUTTON_RIGHT_STICK};
            for (int i = 0; i < 8; i++) p.buttons |= uint16_t(SDL_GetGamepadButton(pad, kButtons[i]) << i);
            if (g_touchpad_as_back.load(std::memory_order_relaxed) &&
                SDL_GetGamepadButton(pad, SDL_GAMEPAD_BUTTON_TOUCHPAD))
                p.buttons |= uint16_t(1u << 5);  // Xbox BACK
            // A B X Y black white
            constexpr SDL_GamepadButton kAnalog[] = {SDL_GAMEPAD_BUTTON_SOUTH, SDL_GAMEPAD_BUTTON_EAST,
                                                     SDL_GAMEPAD_BUTTON_WEST,  SDL_GAMEPAD_BUTTON_NORTH,
                                                     SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER};
            for (int i = 0; i < 6; i++) p.analog[i] = SDL_GetGamepadButton(pad, kAnalog[i]) ? 0xFF : 0;
            auto axis = [&](SDL_GamepadAxis a) { return int(SDL_GetGamepadAxis(pad, a)); };
            // 0 to 32767 into 0 to 255
            p.analog[6] = uint8_t(std::max(axis(SDL_GAMEPAD_AXIS_LEFT_TRIGGER), 0) >> 7);
            p.analog[7] = uint8_t(std::max(axis(SDL_GAMEPAD_AXIS_RIGHT_TRIGGER), 0) >> 7);
            // SDL's sticks have y down
            // not plain negation: -32768 has no positive
            p.lx = int16_t(axis(SDL_GAMEPAD_AXIS_LEFTX));
            p.ly = int16_t(-1 - axis(SDL_GAMEPAD_AXIS_LEFTY));
            p.rx = int16_t(axis(SDL_GAMEPAD_AXIS_RIGHTX));
            p.ry = int16_t(-1 - axis(SDL_GAMEPAD_AXIS_RIGHTY));
            ApplyRadialDeadzone(p.lx, p.ly, g_deadzone_left_pct.load(std::memory_order_relaxed));
            ApplyRadialDeadzone(p.rx, p.ry, g_deadzone_right_pct.load(std::memory_order_relaxed));
        }
    }
    if (app::kGame.pad) app::kGame.pad(port, p);
    return p;
}

uint16_t HeldOnAnyController() {
    constexpr std::pair<SDL_GamepadButton, uint16_t> kNavButtons[] = {
        {SDL_GAMEPAD_BUTTON_DPAD_UP, 0x0001},       {SDL_GAMEPAD_BUTTON_DPAD_DOWN, 0x0002},
        {SDL_GAMEPAD_BUTTON_DPAD_LEFT, 0x0004},     {SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 0x0008},
        {SDL_GAMEPAD_BUTTON_START, 0x0010},         {SDL_GAMEPAD_BUTTON_BACK, 0x0020},
        {SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 0x0100}, {SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 0x0200},
        {SDL_GAMEPAD_BUTTON_SOUTH, 0x1000},         {SDL_GAMEPAD_BUTTON_EAST, 0x2000},
        {SDL_GAMEPAD_BUTTON_WEST, 0x4000},          {SDL_GAMEPAD_BUTTON_NORTH, 0x8000}};
    std::lock_guard lock(g_lock);
    UpdatePads();
    uint16_t held = 0;
    for (SDL_Gamepad* pad : g_pads)
        for (auto [button, mask] : kNavButtons)
            if (pad && SDL_GetGamepadButton(pad, button)) held |= mask;
    return held;
}

// the motors run until set again (refreshed periodically while non-zero so SDL3/Bluetooth never times out)
void Rumble(int port, uint16_t left, uint16_t right) {
    if (app::kGame.rumble) app::kGame.rumble(port, left, right);
    if (port < 0 || port >= 4) return;
    g_last_rumble_l[port].store(left, std::memory_order_relaxed);
    g_last_rumble_r[port].store(right, std::memory_order_relaxed);
    uint32_t pct = std::min(100u, g_rumble_strength.load(std::memory_order_relaxed));
    uint16_t sl = uint16_t((uint32_t(left) * pct) / 100u);
    uint16_t sr = uint16_t((uint32_t(right) * pct) / 100u);
    std::lock_guard lock(g_lock);
    g_active_rumble_l[port] = sl;
    g_active_rumble_r[port] = sr;
    g_rumble_refresh_ms[port] = SDL_GetTicks();
    if (g_pads[port]) {
        SDL_RumbleGamepad(g_pads[port], sl, sr, (sl || sr) ? 65535u : 0u);
    }
}

void SetRumbleStrength(uint32_t pct) {
    pct = std::min(100u, pct);
    g_rumble_strength.store(pct, std::memory_order_relaxed);
    std::lock_guard lock(g_lock);
    uint64_t now = SDL_GetTicks();
    for (int i = 0; i < 4; ++i) {
        uint16_t raw_l = g_last_rumble_l[i].load(std::memory_order_relaxed);
        uint16_t raw_r = g_last_rumble_r[i].load(std::memory_order_relaxed);
        uint16_t sl = uint16_t((uint32_t(raw_l) * pct) / 100u);
        uint16_t sr = uint16_t((uint32_t(raw_r) * pct) / 100u);
        g_active_rumble_l[i] = sl;
        g_active_rumble_r[i] = sr;
        g_rumble_refresh_ms[i] = now;
        if (g_pads[i] && (raw_l || raw_r || pct == 0u)) {
            SDL_RumbleGamepad(g_pads[i], sl, sr, (sl || sr) ? 65535u : 0u);
        }
    }
}

uint32_t GetRumbleStrength() { return g_rumble_strength.load(std::memory_order_relaxed); }

void TestRumblePulse(int port, uint16_t left, uint16_t right, uint32_t duration_ms) {
    if (port < 0 || port >= 4) return;
    uint32_t pct = std::min(100u, g_rumble_strength.load(std::memory_order_relaxed));
    uint16_t sl = uint16_t((uint32_t(left) * pct) / 100u);
    uint16_t sr = uint16_t((uint32_t(right) * pct) / 100u);
    std::lock_guard lock(g_lock);
    if (g_pads[port]) {
        uint32_t dur = std::clamp(duration_ms, 50u, 2000u);
        SDL_RumbleGamepad(g_pads[port], sl, sr, dur);
        g_test_rumble_until_ms[port] = SDL_GetTicks() + dur;
    }
}

void GetLastRumble(int port, uint16_t& left, uint16_t& right) {
    if (port < 0 || port >= 4) {
        left = 0;
        right = 0;
        return;
    }
    left = g_last_rumble_l[port].load(std::memory_order_relaxed);
    right = g_last_rumble_r[port].load(std::memory_order_relaxed);
}

void SetDeadzones(uint32_t left_pct, uint32_t right_pct) {
    g_deadzone_left_pct.store(std::min(40u, left_pct), std::memory_order_relaxed);
    g_deadzone_right_pct.store(std::min(40u, right_pct), std::memory_order_relaxed);
}

void Shutdown() {
    if (ShutdownCallback cb = g_shutdown_cb.load(std::memory_order_acquire)) cb();
    std::lock_guard lock(g_lock);
    for (int i = 0; i < 4; ++i) {
        g_active_rumble_l[i] = 0;
        g_active_rumble_r[i] = 0;
        g_test_rumble_until_ms[i] = 0;
        if (g_pads[i]) SDL_RumbleGamepad(g_pads[i], 0, 0, 0);
    }
}

DeviceInfo GetDeviceInfo(int port) {
    DeviceInfo info;
    std::lock_guard lock(g_lock);
    UpdatePads();
    if (port >= 0 && port < 4 && g_pads[port]) {
        SDL_Gamepad* pad = g_pads[port];
        info.connected = true;
        const char* name = SDL_GetGamepadName(pad);
        info.name = name ? name : "Gamepad";
        info.vid = SDL_GetGamepadVendor(pad);
        info.pid = SDL_GetGamepadProduct(pad);
        SDL_GamepadType gtype = SDL_GetGamepadType(pad);
        info.is_dualsense = (info.vid == 0x054Cu && (info.pid == 0x0CE6u || info.pid == 0x0DF2u)) ||
                            gtype == SDL_GAMEPAD_TYPE_PS5;
        info.is_xbox = (info.vid == 0x045Eu) || gtype == SDL_GAMEPAD_TYPE_XBOX360 ||
                       gtype == SDL_GAMEPAD_TYPE_XBOXONE;
        info.is_switch = (info.vid == 0x057Eu) || gtype == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO ||
                         gtype == SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
        info.is_steam_deck = (info.vid == 0x28DEu && info.pid == 0x1205u);
    }
    return info;
}

void SetTouchpadAsBack(bool enabled) { g_touchpad_as_back.store(enabled, std::memory_order_relaxed); }
bool GetTouchpadAsBack() { return g_touchpad_as_back.load(std::memory_order_relaxed); }
void SetPresentCallback(PresentCallback cb) { g_present_cb.store(cb, std::memory_order_release); }
void SetShutdownCallback(ShutdownCallback cb) { g_shutdown_cb.store(cb, std::memory_order_release); }

bool AutotestActive() {
    EnsureAutotestLoaded();
    return g_autotest.active;
}

void AutotestOnPresent(uint64_t present_frame, std::filesystem::path& out_capture_bmp, bool& out_should_exit) {
    out_capture_bmp.clear();
    out_should_exit = false;
    EnsureAutotestLoaded();
    if (g_autotest.active) {
        g_autotest.present_frame.store(present_frame, std::memory_order_release);
        std::lock_guard<std::mutex> lock(g_autotest.lock);
        auto now = std::chrono::steady_clock::now();
        if (!g_autotest.clock_started.load(std::memory_order_relaxed)) {
            g_autotest.start_tp = now;
            g_autotest.clock_started.store(true, std::memory_order_release);
        }
        uint64_t ms =
            uint64_t(std::chrono::duration_cast<std::chrono::milliseconds>(now - g_autotest.start_tp).count());
        bool any_pending_cap = false;
        for (AutotestCaptureEvent& cap : g_autotest.captures) {
            uint64_t cur = cap.by_time_ms ? ms : present_frame;
            if (!cap.triggered && cur >= cap.target_val) {
                if (out_capture_bmp.empty()) {
                    cap.triggered = true;
                    out_capture_bmp = cap.path;
                    LOGR("autotest: capture triggered frame=%llu ms=%llu -> %s", (unsigned long long)present_frame,
                         (unsigned long long)ms, cap.path.string().c_str());
                } else {
                    any_pending_cap = true;
                }
            } else if (!cap.triggered &&
                       ((!cap.by_time_ms && g_autotest.exit_frame > 0 && cap.target_val <= g_autotest.exit_frame) ||
                        (cap.by_time_ms && g_autotest.exit_ms > 0 && cap.target_val <= g_autotest.exit_ms))) {
                any_pending_cap = true;
            }
        }
        bool hit_exit = (g_autotest.exit_frame > 0 && present_frame >= g_autotest.exit_frame) ||
                        (g_autotest.exit_ms > 0 && ms >= g_autotest.exit_ms);
        if (!any_pending_cap && out_capture_bmp.empty() && hit_exit && !g_autotest.exit_posted) {
            g_autotest.exit_posted = true;
            out_should_exit = true;
            LOGR("autotest: clean exit requested at frame=%llu ms=%llu", (unsigned long long)present_frame,
                 (unsigned long long)ms);
        }
    }
    if (PresentCallback cb = g_present_cb.load(std::memory_order_acquire)) {
        std::filesystem::path cb_cap;
        bool cb_exit = false;
        cb(present_frame, cb_cap, cb_exit);
        if (out_capture_bmp.empty() && !cb_cap.empty()) out_capture_bmp = std::move(cb_cap);
        if (cb_exit) out_should_exit = true;
    }
}

}  // namespace input
