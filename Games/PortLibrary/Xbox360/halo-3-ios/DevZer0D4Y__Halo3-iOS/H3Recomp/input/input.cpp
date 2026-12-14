// XInput emulation (input.h). Keyboard and mouse bindings come from the
// [controls] section of settings.ini (config/settings.h, edited with the
// launcher; the defaults are listed in the README, "Controls"). The
// keyboard, the mouse and a gamepad are merged: buttons OR together, sticks
// take the larger deflection.

#include "input/input.h"
#include "config/env.h"
#include "config/settings.h"

#include <SDL3/SDL.h>

#include <algorithm>
#include <array>
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <mutex>
#include <string>
#include <string_view>
#include <vector>

#ifdef H3_IOS
#include "ios/ios_app.h"
#include "ios/touch/touch_layout.h"
#endif

namespace h3::input
{
    namespace
    {
        using config::Action;

        // One parsed binding from settings.ini: a key, a mouse button, or
        // the mouse wheel.
        struct Binding
        {
            enum class Kind : uint8_t { Key, MouseButton, Wheel } kind;
            SDL_Scancode key = SDL_SCANCODE_UNKNOWN;
            SDL_MouseButtonFlags mouseMask = 0;
        };
        // g_bindings[action]: everything bound to it (window thread only).
        std::array<std::vector<Binding>, config::kActionCount> g_bindings;

        // The XInput button each button action presses (0 for the stick
        // directions and triggers, which are handled separately).
        constexpr uint16_t ButtonFor(Action action)
        {
            switch (action)
            {
            case Action::Jump: return kA;
            case Action::Melee: return kB;
            case Action::Equipment: return kX;
            case Action::SwitchWeapon: return kY;
            case Action::LeftBumper: return kLeftShoulder;
            case Action::RightBumper: return kRightShoulder;
            case Action::Crouch: return kLeftThumb;
            case Action::Zoom: return kRightThumb;
            case Action::Pause: return kStart;
            case Action::Scoreboard: return kBack;
            case Action::DpadUp: return kDpadUp;
            case Action::DpadDown: return kDpadDown;
            case Action::DpadLeft: return kDpadLeft;
            case Action::DpadRight: return kDpadRight;
            default: return 0;
            }
        }

        // Turns the binding names from the settings into Binding entries.
        // Unknown names are reported and skipped.
        void ParseBindings(const config::ControlSettings& controls)
        {
            static const struct
            {
                std::string_view name;
                SDL_MouseButtonFlags mask;
            } kMouseButtons[] = {
                { config::kMouseLeft, SDL_BUTTON_LMASK },
                { config::kMouseRight, SDL_BUTTON_RMASK },
                { config::kMouseMiddle, SDL_BUTTON_MMASK },
                { config::kMouseX1, SDL_BUTTON_X1MASK },
                { config::kMouseX2, SDL_BUTTON_X2MASK },
            };
            for (size_t action = 0; action < config::kActionCount; action++)
            {
                g_bindings[action].clear();
                for (const std::string& name : controls.bindings[action])
                {
                    Binding binding{ Binding::Kind::Key };
                    if (name == config::kMouseWheel)
                        binding.kind = Binding::Kind::Wheel;
                    else if (auto mouse = std::find_if(std::begin(kMouseButtons), std::end(kMouseButtons),
                                 [&](const auto& entry) { return entry.name == name; });
                             mouse != std::end(kMouseButtons))
                    {
                        binding.kind = Binding::Kind::MouseButton;
                        binding.mouseMask = mouse->mask;
                    }
                    else
                    {
                        binding.key = SDL_GetScancodeFromName(name.c_str());
                        if (binding.key == SDL_SCANCODE_UNKNOWN)
                        {
                            fprintf(stderr, "[input] unknown key \"%s\" bound to %s\n", name.c_str(),
                                config::Describe(Action(action)).key);
                            continue;
                        }
                    }
                    g_bindings[action].push_back(binding);
                }
            }
        }

        // H3_INPUT_SCRIPT="20-20.2:down,f900-905:a": buttons (or stick
        // directions and triggers) held between two times, in seconds since
        // start or (with f) presented frames, for testing without a keyboard.
        // Analog controls a script can hold (full deflection or pull), by
        // name: left/right stick directions and the triggers.
        enum class ScriptedAnalog : uint8_t
        {
            None, LeftUp, LeftDown, LeftLeft, LeftRight, RightUp, RightDown, RightLeft, RightRight, LeftTrigger, RightTrigger,
        };
        struct ScriptedPress
        {
            double start, end;
            uint16_t button;  // 0 for an analog control
            bool frames;
            ScriptedAnalog analog = ScriptedAnalog::None;
        };

        // "f<frame>t:<button>" in H3_INPUT_SCRIPT: a tap, held from that frame
        // for exactly H3_SCRIPT_TAP_READS (default 3) reads of the pad by the
        // game, whatever the frame times. Timed presses landed on menus as
        // zero, one or two moves when a hitch stretched or skipped them.
        struct ScriptedTap
        {
            uint32_t frame;
            uint16_t button;
            bool started = false, done = false;
            uint32_t reads = 0;
            uint64_t holdNs = 0;     // "f<frame>h<ms>:<button>": held this long instead of N reads
            uint64_t firstReadNs = 0;
        };
        std::vector<ScriptedTap> g_taps;  // (g_mutex)
        uint32_t g_tapPackets = 0;         // added to the packet number: taps change it

        // The analog control for a name in H3_INPUT_SCRIPT ("rup", "lt"...).
        ScriptedAnalog AnalogNamed(const std::string& name)
        {
            static const struct
            {
                const char* name;
                ScriptedAnalog analog;
            } kNames[] = {
                { "lup", ScriptedAnalog::LeftUp }, { "ldown", ScriptedAnalog::LeftDown }, { "lleft", ScriptedAnalog::LeftLeft },
                { "lright", ScriptedAnalog::LeftRight }, { "rup", ScriptedAnalog::RightUp }, { "rdown", ScriptedAnalog::RightDown },
                { "rleft", ScriptedAnalog::RightLeft }, { "rright", ScriptedAnalog::RightRight }, { "lt", ScriptedAnalog::LeftTrigger },
                { "rt", ScriptedAnalog::RightTrigger },
            };
            for (const auto& entry : kNames)
                if (name == entry.name)
                    return entry.analog;
            return ScriptedAnalog::None;
        }
        std::vector<ScriptedPress> g_script;
        uint64_t g_startTicks = 0;

        // The button bit for a name in H3_INPUT_SCRIPT ("a", "start", "up"...),
        // or 0.
        uint16_t ButtonNamed(const std::string& name)
        {
            static const struct
            {
                const char* name;
                uint16_t button;
            } kNames[] = {
                { "a", kA }, { "b", kB }, { "x", kX }, { "y", kY }, { "start", kStart }, { "back", kBack },
                { "up", kDpadUp }, { "down", kDpadDown }, { "left", kDpadLeft }, { "right", kDpadRight },
                { "lb", kLeftShoulder }, { "rb", kRightShoulder }, { "ls", kLeftThumb }, { "rs", kRightThumb },
            };
            for (const auto& entry : kNames)
                if (name == entry.name)
                    return entry.button;
            return 0;
        }

        // Parses H3_INPUT_SCRIPT into g_script.
        void ParseScript(const char* text)
        {
            std::string script = text;
            size_t position = 0;
            while (position < script.size())
            {
                size_t comma = script.find(',', position);
                std::string item = script.substr(position, comma == std::string::npos ? std::string::npos : comma - position);
                position = comma == std::string::npos ? script.size() : comma + 1;
                size_t dash = item.find('-'), colon = item.find(':');
                size_t hold = item.find('h');
                bool isHold = colon != std::string::npos && item[0] == 'f' && hold != std::string::npos && hold < colon &&
                    (dash == std::string::npos || dash > colon);
                if (isHold)
                {
                    ScriptedTap tap{ uint32_t(atoi(item.c_str() + 1)), ButtonNamed(item.substr(colon + 1)) };
                    tap.holdNs = uint64_t(atoi(item.c_str() + hold + 1)) * 1'000'000;
                    if (tap.button && tap.holdNs)
                        g_taps.push_back(tap);
                    else
                        fprintf(stderr, "[input] bad hold in H3_INPUT_SCRIPT: %s\n", item.c_str());
                    continue;
                }
                if (colon != std::string::npos && colon >= 3 && item[0] == 'f' && item[colon - 1] == 't' &&
                    (dash == std::string::npos || dash > colon))
                {
                    ScriptedTap tap{ uint32_t(atoi(item.c_str() + 1)), ButtonNamed(item.substr(colon + 1)) };
                    if (tap.button)
                        g_taps.push_back(tap);
                    else
                        fprintf(stderr, "[input] unknown button in H3_INPUT_SCRIPT: %s\n", item.c_str());
                    continue;
                }
                if (dash == std::string::npos || colon == std::string::npos || colon < dash)
                    continue;
                bool frames = !item.empty() && item[0] == 'f';
                std::string start = item.substr(frames ? 1 : 0, dash - (frames ? 1 : 0));
                std::string end = item.substr(dash + 1, colon - dash - 1);
                if (!end.empty() && end[0] == 'f')
                    end = end.substr(1);
                std::string name = item.substr(colon + 1);
                ScriptedPress press{ atof(start.c_str()), atof(end.c_str()), ButtonNamed(name), frames, AnalogNamed(name) };
                if (press.button || press.analog != ScriptedAnalog::None)
                    g_script.push_back(press);
                else
                    fprintf(stderr, "[input] unknown button in H3_INPUT_SCRIPT: %s\n", item.c_str());
            }
        }

        // Mouse: click the window to capture it (F1 or losing focus lets go).
        // Movement drives the right stick; the stick deflection follows the
        // mouse's speed over a short window, since the game samples the pad
        // only once per frame. The mouse_sensitivity setting scales it
        // (H3_MOUSE_SENSITIVITY overrides it).
        struct MouseMotion
        {
            uint64_t ticksNs;
            float dx, dy;
        };
        constexpr uint64_t kMouseWindowNs = 50'000'000;
        std::vector<MouseMotion> g_mouseMotion;  // window thread only
        float g_mouseSensitivity = 1.0f;
        float g_mouseInvertY = 1.0f;    // -1 to invert vertical mouse look
        int g_mouseWheel = 0;           // notches not yet turned into presses
        uint64_t g_wheelPressUntilNs = 0;

        // The window an event belongs to (null for global events).
        SDL_Window* EventWindow(const SDL_Event& event)
        {
            return SDL_GetWindowFromEvent(&event);
        }

        // Mouse velocity (pixels per second) to a stick axis: past the dead
        // zone as soon as the mouse moves, full deflection when fast.
        int16_t MouseAxis(float pixelsPerSecond)
        {
            constexpr float kDeadZone = 8000.0f, kScale = 40.0f;
            if (std::abs(pixelsPerSecond) < 1.0f)
                return 0;
            float magnitude = std::min(kDeadZone + std::abs(pixelsPerSecond) * kScale * g_mouseSensitivity, float(kStickMax));
            return int16_t(pixelsPerSecond < 0 ? -magnitude : magnitude);
        }

        std::mutex g_mutex;
        GamepadState g_state;
        SDL_Gamepad* g_gamepad = nullptr;
        bool g_log = false;

        // Physical controller layouts: how a pad's buttons reach the game
        // (settings.ini [controls] gamepad_layout, or H3_GAMEPAD_LAYOUT).
        // SDL reports buttons by position, but some pads (GameSir and other
        // phone controllers in some modes) send their face buttons by label
        // (Nintendo-style), or their bumpers and triggers the other way
        // round. Halo 3's own schemes (Settings > Controls: Default,
        // Southpaw, Bumper Jumper...) apply on top of this. Holding both
        // stick clicks for a second cycles the layout and saves it.
        struct GamepadLayout
        {
            const char* key;
            const char* name;
            bool swapFace, swapShoulders, swapSticks;
        };
        constexpr GamepadLayout kGamepadLayouts[] = {
            { "standard", "Standard", false, false, false },
            { "swap_face", "A/B and X/Y swapped", true, false, false },
            { "swap_shoulders", "Bumpers and triggers swapped", false, true, false },
            { "swap_face_shoulders", "A/B, X/Y, bumpers and triggers swapped", true, true, false },
            { "swap_sticks", "Sticks swapped", false, false, true },
        };
        constexpr size_t kGamepadLayoutCount = std::size(kGamepadLayouts);
        size_t g_layout = 0;                  // (Update's thread)
        uint64_t g_cycleHeldSinceNs = 0;      // both stick clicks held since, or 0
        bool g_cycled = false;                // this hold already cycled
        constexpr uint64_t kCycleHoldNs = 1'000'000'000;

        size_t FindGamepadLayout(std::string_view key)
        {
            for (size_t i = 0; i < kGamepadLayoutCount; i++)
                if (key == kGamepadLayouts[i].key)
                    return i;
            return 0;
        }

        // The next layout: announced on screen (iPhone) and saved to
        // settings.ini.
        void CycleGamepadLayout()
        {
            g_layout = (g_layout + 1) % kGamepadLayoutCount;
            const GamepadLayout& layout = kGamepadLayouts[g_layout];
            fprintf(stderr, "[input] controller layout: %s\n", layout.key);
#ifdef H3_IOS
            ios::ShowToast("Controller layout " + std::to_string(g_layout + 1) + "/" + std::to_string(kGamepadLayoutCount) + ": " +
                layout.name);
#endif
            if (!config::ActivePath().empty())
            {
                config::Settings settings = config::Active();
                settings.controls.gamepadLayout = layout.key;
                if (!config::Save(config::ActivePath(), settings))
                    fprintf(stderr, "[input] couldn't save the controller layout\n");
            }
        }

        // Rumble: the game's motor speeds (left << 16 | right), set from any
        // thread, and what the window thread last sent to the gamepad. SDL
        // rumble stops after the duration it's given, XInput motors don't:
        // a running rumble is sent again before it expires.
        std::atomic<uint32_t> g_vibration{ 0 };
        uint32_t g_sentVibration = 0;
        uint64_t g_vibrationSentNs = 0;
        constexpr uint32_t kRumbleDurationMs = 1000;
        constexpr uint64_t kRumbleRefreshNs = 500'000'000;

        // Passes the game's motor speeds to the gamepad when they change,
        // and keeps a running rumble going (window thread).
        void UpdateRumble(uint64_t now)
        {
            uint32_t vibration = g_vibration.load(std::memory_order_relaxed);
            if (!g_gamepad)
                return;
            bool changed = vibration != g_sentVibration;
            bool refresh = vibration != 0 && now - g_vibrationSentNs >= kRumbleRefreshNs;
            if (!changed && !refresh)
                return;
            SDL_RumbleGamepad(g_gamepad, uint16_t(vibration >> 16), uint16_t(vibration), vibration ? kRumbleDurationMs : 0);
            if (changed && g_log)
                fprintf(stderr, "[input] rumble %u %u\n", vibration >> 16, vibration & 0xFFFF);
            g_sentVibration = vibration;
            g_vibrationSentNs = now;
        }

        // A stick axis from two keys (full deflection either way).
        int16_t Axis(bool negative, bool positive)
        {
            return int16_t(positive ? kStickMax : 0) - int16_t(negative ? kStickMax : 0);
        }

        // The larger deflection of keyboard and gamepad.
        int16_t Merge(int16_t a, int16_t b) { return std::abs(int32_t(a)) >= std::abs(int32_t(b)) ? a : b; }

        // Opens the first connected gamepad if none is open.
        void OpenFirstGamepad()
        {
            if (g_gamepad)
                return;
            int count = 0;
            SDL_JoystickID* ids = SDL_GetGamepads(&count);
            if (ids && count > 0)
            {
                g_gamepad = SDL_OpenGamepad(ids[0]);
                if (g_gamepad)
                {
                    fprintf(stderr, "[input] gamepad: %s\n", SDL_GetGamepadName(g_gamepad));
                    g_sentVibration = 0;  // a new pad starts still: send any running rumble
                }
            }
            SDL_free(ids);
        }
    }

    void Initialize()
    {
        g_log = EnvFlag("H3_LOG_INPUT");
        g_startTicks = SDL_GetTicks();
        const config::ControlSettings& controls = config::Active().controls;
        ParseBindings(controls);
        g_mouseSensitivity = controls.mouseSensitivity;
        g_mouseInvertY = controls.invertMouse ? -1.0f : 1.0f;
        if (const char* sensitivity = EnvString("H3_MOUSE_SENSITIVITY"))
            g_mouseSensitivity = std::max(float(atof(sensitivity)), 0.01f);
        if (const char* script = EnvString("H3_INPUT_SCRIPT"))
            ParseScript(script);
        const char* layout = EnvString("H3_GAMEPAD_LAYOUT");
        g_layout = FindGamepadLayout(layout ? layout : controls.gamepadLayout);
        fprintf(stderr, "[input] controller layout: %s\n", kGamepadLayouts[g_layout].key);
        OpenFirstGamepad();
    }

    void HandleEvent(const SDL_Event& event)
    {
        switch (event.type)
        {
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
            if (SDL_Window* window = EventWindow(event); window && !SDL_GetWindowRelativeMouseMode(window))
            {
                SDL_SetWindowRelativeMouseMode(window, true);
                return;  // the capturing click isn't a press
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event.key.scancode == SDL_SCANCODE_F1)
                if (SDL_Window* window = EventWindow(event))
                    SDL_SetWindowRelativeMouseMode(window, false);
            break;
        case SDL_EVENT_MOUSE_MOTION:
            if (SDL_Window* window = EventWindow(event); window && SDL_GetWindowRelativeMouseMode(window))
                g_mouseMotion.push_back({ SDL_GetTicksNS(), event.motion.xrel, event.motion.yrel });
            break;
        case SDL_EVENT_MOUSE_WHEEL:
            if (SDL_Window* window = EventWindow(event); window && SDL_GetWindowRelativeMouseMode(window))
                g_mouseWheel += event.wheel.y != 0 ? 1 : 0;
            break;
        default:
            break;
        }

        if (event.type == SDL_EVENT_GAMEPAD_ADDED)
            OpenFirstGamepad();
        else if (event.type == SDL_EVENT_GAMEPAD_REMOVED && g_gamepad &&
            SDL_GetGamepadID(g_gamepad) == event.gdevice.which)
        {
            SDL_CloseGamepad(g_gamepad);
            g_gamepad = nullptr;
            OpenFirstGamepad();
        }
    }

    void Update(uint32_t frame)
    {
        GamepadState state;
        const bool* keys = SDL_GetKeyboardState(nullptr);
        uint64_t now = SDL_GetTicksNS();

        // Mouse buttons and the wheel only count while the mouse is captured
        // (the click that captures it isn't a press).
        SDL_Window* focus = SDL_GetMouseFocus();
        bool captured = focus && SDL_GetWindowRelativeMouseMode(focus);
        SDL_MouseButtonFlags mouse = captured ? SDL_GetMouseState(nullptr, nullptr) : 0;

        // Each wheel notch is a ~100 ms press of whatever "Mouse Wheel" is
        // bound to (the game needs to see it held for a frame or two), with
        // a 50 ms release between notches.
        constexpr uint64_t kWheelPressNs = 100'000'000, kWheelGapNs = 50'000'000;
        if (g_mouseWheel > 0 && now >= g_wheelPressUntilNs + kWheelGapNs)
        {
            g_mouseWheel--;
            g_wheelPressUntilNs = now + kWheelPressNs;
        }
        bool wheel = now < g_wheelPressUntilNs;

        // Whether any binding of an action is held.
        auto held = [&](Action action)
        {
            for (const Binding& binding : g_bindings[size_t(action)])
            {
                switch (binding.kind)
                {
                case Binding::Kind::Key: if (keys[binding.key]) return true; break;
                case Binding::Kind::MouseButton: if (mouse & binding.mouseMask) return true; break;
                case Binding::Kind::Wheel: if (wheel) return true; break;
                }
            }
            return false;
        };

        for (size_t action = 0; action < config::kActionCount; action++)
            if (uint16_t button = ButtonFor(Action(action)); button && held(Action(action)))
                state.buttons |= button;
        double seconds = double(SDL_GetTicks() - g_startTicks) / 1000.0;
        bool scripted[size_t(ScriptedAnalog::RightTrigger) + 1] = {};
        for (const ScriptedPress& press : g_script)
            if ((press.frames ? double(frame) : seconds) >= press.start && (press.frames ? double(frame) : seconds) < press.end)
            {
                state.buttons |= press.button;
                scripted[size_t(press.analog)] = true;
            }
        auto analog = [&](ScriptedAnalog control) { return scripted[size_t(control)]; };
        state.leftTrigger = held(Action::Grenade) || analog(ScriptedAnalog::LeftTrigger) ? kTriggerMax : 0;
        state.rightTrigger = held(Action::Fire) || analog(ScriptedAnalog::RightTrigger) ? kTriggerMax : 0;
        state.thumbLX = Axis(held(Action::MoveLeft) || analog(ScriptedAnalog::LeftLeft), held(Action::MoveRight) || analog(ScriptedAnalog::LeftRight));
        state.thumbLY = Axis(held(Action::MoveBack) || analog(ScriptedAnalog::LeftDown), held(Action::MoveForward) || analog(ScriptedAnalog::LeftUp));
        state.thumbRX = Axis(held(Action::LookLeft) || analog(ScriptedAnalog::RightLeft), held(Action::LookRight) || analog(ScriptedAnalog::RightRight));
        state.thumbRY = Axis(held(Action::LookDown) || analog(ScriptedAnalog::RightDown), held(Action::LookUp) || analog(ScriptedAnalog::RightUp));

        // Mouse movement (captured) adds to the look stick.
        std::erase_if(g_mouseMotion, [&](const MouseMotion& m) { return now - m.ticksNs > kMouseWindowNs; });
        float dx = 0, dy = 0;
        for (const MouseMotion& m : g_mouseMotion)
            dx += m.dx, dy += m.dy;
        constexpr float kWindowSeconds = float(kMouseWindowNs) / 1e9f;
        state.thumbRX = Merge(state.thumbRX, MouseAxis(dx / kWindowSeconds));
        state.thumbRY = Merge(state.thumbRY, MouseAxis(-dy * g_mouseInvertY / kWindowSeconds));

        if (g_gamepad)
        {
            struct PadButton
            {
                SDL_GamepadButton button;
                uint16_t bit;
            };
            const GamepadLayout& layout = kGamepadLayouts[g_layout];
            auto pad = [&](SDL_GamepadButton button) { return SDL_GetGamepadButton(g_gamepad, button); };
            // Both stick clicks held for a second: the next layout.
            if (pad(SDL_GAMEPAD_BUTTON_LEFT_STICK) && pad(SDL_GAMEPAD_BUTTON_RIGHT_STICK))
            {
                if (!g_cycleHeldSinceNs)
                    g_cycleHeldSinceNs = now;
                else if (!g_cycled && now - g_cycleHeldSinceNs >= kCycleHoldNs)
                {
                    CycleGamepadLayout();
                    g_cycled = true;
                }
            }
            else
            {
                g_cycleHeldSinceNs = 0;
                g_cycled = false;
            }
            const PadButton padButtons[] = {
                { SDL_GAMEPAD_BUTTON_SOUTH, layout.swapFace ? kB : kA },
                { SDL_GAMEPAD_BUTTON_EAST, layout.swapFace ? kA : kB },
                { SDL_GAMEPAD_BUTTON_WEST, layout.swapFace ? kY : kX },
                { SDL_GAMEPAD_BUTTON_NORTH, layout.swapFace ? kX : kY },
                { SDL_GAMEPAD_BUTTON_BACK, kBack },
                { SDL_GAMEPAD_BUTTON_START, kStart },
                { SDL_GAMEPAD_BUTTON_LEFT_STICK, kLeftThumb },
                { SDL_GAMEPAD_BUTTON_RIGHT_STICK, kRightThumb },
                { SDL_GAMEPAD_BUTTON_DPAD_UP, kDpadUp },
                { SDL_GAMEPAD_BUTTON_DPAD_DOWN, kDpadDown },
                { SDL_GAMEPAD_BUTTON_DPAD_LEFT, kDpadLeft },
                { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, kDpadRight },
            };
            for (const PadButton& mapping : padButtons)
                if (pad(mapping.button))
                    state.buttons |= mapping.bit;
            // SDL triggers are 0..32767; sticks are Y-down, XInput's Y-up.
            static constexpr int32_t kSdlAxisMax = 32767;
            auto trigger = [](int16_t value) { return uint8_t(std::clamp(int32_t(value), 0, kSdlAxisMax) * kTriggerMax / kSdlAxisMax); };
            auto invert = [](int16_t value) { return int16_t(std::clamp(-int32_t(value), -32768, 32767)); };
            uint8_t leftTrigger = trigger(SDL_GetGamepadAxis(g_gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER));
            uint8_t rightTrigger = trigger(SDL_GetGamepadAxis(g_gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER));
            bool leftBumper = pad(SDL_GAMEPAD_BUTTON_LEFT_SHOULDER), rightBumper = pad(SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);
            if (layout.swapShoulders)
            {
                // Bumpers pull the triggers fully; a trigger past a third
                // presses its bumper.
                constexpr uint8_t kPressed = kTriggerMax / 3;
                bool leftPulled = leftTrigger > kPressed, rightPulled = rightTrigger > kPressed;
                leftTrigger = leftBumper ? kTriggerMax : 0;
                rightTrigger = rightBumper ? kTriggerMax : 0;
                leftBumper = leftPulled;
                rightBumper = rightPulled;
            }
            if (leftBumper)
                state.buttons |= kLeftShoulder;
            if (rightBumper)
                state.buttons |= kRightShoulder;
            state.leftTrigger = std::max(state.leftTrigger, leftTrigger);
            state.rightTrigger = std::max(state.rightTrigger, rightTrigger);
            SDL_GamepadAxis moveX = SDL_GAMEPAD_AXIS_LEFTX, moveY = SDL_GAMEPAD_AXIS_LEFTY;
            SDL_GamepadAxis lookX = SDL_GAMEPAD_AXIS_RIGHTX, lookY = SDL_GAMEPAD_AXIS_RIGHTY;
            if (layout.swapSticks)
                std::swap(moveX, lookX), std::swap(moveY, lookY);
            state.thumbLX = Merge(state.thumbLX, SDL_GetGamepadAxis(g_gamepad, moveX));
            state.thumbLY = Merge(state.thumbLY, invert(SDL_GetGamepadAxis(g_gamepad, moveY)));
            state.thumbRX = Merge(state.thumbRX, SDL_GetGamepadAxis(g_gamepad, lookX));
            state.thumbRY = Merge(state.thumbRY, invert(SDL_GetGamepadAxis(g_gamepad, lookY)));
        }

#ifdef H3_IOS
        // The on-screen gamepad (ios/touch), while it's showing. A tap can
        // start and end between two of these updates, or between two of the
        // game's polls when it runs slowly: every press the overlay reports
        // is held for at least kTouchLatchNs.
        {
            constexpr uint64_t kTouchLatchNs = 50'000'000;
            static uint32_t latched = 0;
            static uint64_t latchedUntilNs = 0;
            touch::TouchRuntimeModel& model = touch::GetTouchRuntimeModel();
            if (uint32_t presses = model.TakePresses())
            {
                latched |= presses;
                latchedUntilNs = now + kTouchLatchNs;
            }
            else if (now >= latchedUntilNs)
                latched = 0;
            touch::TouchResolvedState pad = model.LoadResolvedState();
            if (model.attached() && pad.gameplay_enabled)
            {
                state.buttons |= pad.buttons | uint16_t(latched);
                state.leftTrigger = std::max({ state.leftTrigger, pad.left_trigger, (latched & (1u << 16)) ? kTriggerMax : uint8_t(0) });
                state.rightTrigger = std::max({ state.rightTrigger, pad.right_trigger, (latched & (1u << 17)) ? kTriggerMax : uint8_t(0) });
                state.thumbLX = Merge(state.thumbLX, pad.thumb_lx);
                state.thumbLY = Merge(state.thumbLY, pad.thumb_ly);
                state.thumbRX = Merge(state.thumbRX, pad.thumb_rx);
                state.thumbRY = Merge(state.thumbRY, pad.thumb_ry);
            }
        }
#endif

        UpdateRumble(now);

        std::lock_guard lock(g_mutex);
        for (ScriptedTap& tap : g_taps)
            if (!tap.started && frame >= tap.frame)
                tap.started = true;
        bool changed = state.buttons != g_state.buttons || state.leftTrigger != g_state.leftTrigger ||
            state.rightTrigger != g_state.rightTrigger || state.thumbLX != g_state.thumbLX || state.thumbLY != g_state.thumbLY ||
            state.thumbRX != g_state.thumbRX || state.thumbRY != g_state.thumbRY;
        if (changed)
        {
            state.packetNumber = g_state.packetNumber + 1;
            g_state = state;
            if (g_log)
                fprintf(stderr, "[input] buttons %04X triggers %u %u left %d %d right %d %d\n", state.buttons, state.leftTrigger,
                    state.rightTrigger, state.thumbLX, state.thumbLY, state.thumbRX, state.thumbRY);
        }
    }

    GamepadState GetState()
    {
        std::lock_guard lock(g_mutex);
        GamepadState state = g_state;
        static const uint32_t tapReads = EnvNumber("H3_SCRIPT_TAP_READS", 3);
        for (ScriptedTap& tap : g_taps)
            if (tap.started && !tap.done && tap.holdNs)
            {
                uint64_t now = SDL_GetTicksNS();
                if (tap.reads++ == 0)
                {
                    tap.firstReadNs = now;
                    g_tapPackets++;
                }
                if (now - tap.firstReadNs < tap.holdNs)
                    state.buttons |= tap.button;
                else
                {
                    tap.done = true;
                    g_tapPackets++;
                }
            }
            else if (tap.started && !tap.done)
            {
                if (tap.reads == 0)
                    g_tapPackets++;
                state.buttons |= tap.button;
                if (++tap.reads >= tapReads)
                {
                    tap.done = true;
                    g_tapPackets++;
                }
            }
        state.packetNumber += g_tapPackets;
        return state;
    }

    void SetVibration(uint16_t leftMotor, uint16_t rightMotor)
    {
        g_vibration.store(uint32_t(leftMotor) << 16 | rightMotor, std::memory_order_relaxed);
    }
}
