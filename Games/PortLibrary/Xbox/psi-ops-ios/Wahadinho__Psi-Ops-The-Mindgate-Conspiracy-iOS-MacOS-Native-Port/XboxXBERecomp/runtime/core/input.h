#pragma once
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <string>

namespace input {

// the console controller's report, analog buttons are 0-255
struct Pad {
    bool connected = false;
    uint16_t buttons = 0;  // dpad up/down/left/right, start, back, left thumb, right thumb
    uint8_t analog[8] = {};  // A B X Y black white left trigger right trigger
    int16_t lx = 0, ly = 0, rx = 0, ry = 0;
};

struct DeviceInfo {
    bool connected = false;
    std::string name;
    uint16_t vid = 0;
    uint16_t pid = 0;
    bool is_dualsense = false;
    bool is_xbox = false;
    bool is_switch = false;
    bool is_steam_deck = false;
};

void Init();  // window thread, before boot; the game code window starts it earlier
void Shutdown();  // flushes callbacks and stops active rumble motors on exit
void ReinitIfNeeded();  // re-initializes SDL gamepad backend when controller_xinput_compat changes in launcher
const char* BackendLabel();
uint16_t HeldOnAnyController();  // face buttons as XINPUT_GAMEPAD_A/B/X/Y masks, GameInfo::pad left out
// the controller on that port, then GameInfo::pad
Pad Poll(int port);
void Rumble(int port, uint16_t left, uint16_t right);
void SetRumbleStrength(uint32_t pct);  // 0..100%
uint32_t GetRumbleStrength();
void TestRumblePulse(int port, uint16_t left, uint16_t right, uint32_t duration_ms = 250);
void GetLastRumble(int port, uint16_t& left, uint16_t& right);
void SetDeadzones(uint32_t left_pct, uint32_t right_pct);  // optional radial deadzone 0..40%
DeviceInfo GetDeviceInfo(int port);
void SetTouchpadAsBack(bool enabled);
bool GetTouchpadAsBack();

// Generic host present/shutdown hooks (used by input recorder, replay, and M&K autotest).
using PresentCallback = void (*)(uint64_t present_frame, std::filesystem::path& out_capture_bmp, bool& out_should_exit);
using ShutdownCallback = void (*)();
void SetPresentCallback(PresentCallback cb);
void SetShutdownCallback(ShutdownCallback cb);

// Generic frame/time-indexed autotest script driver (XBE_AUTOTEST_SCRIPT / XBE_AUTOTEST_OUT_DIR).
// Runs strictly inside the host runtime (zero OS-level SendInput) across Win64 D3D12 and Linux Vulkan.
bool AutotestActive();
void AutotestOnPresent(uint64_t present_frame, std::filesystem::path& out_capture_bmp, bool& out_should_exit);

}  // namespace input
