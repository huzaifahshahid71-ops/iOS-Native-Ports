/*
 * SDL2/SDL.h for the iOS build: the slice of the SDL2 API that ps3recomp's
 * cellPad.c (game controllers) and cellAudio.c (queued audio) use, mapped onto
 * SDL3. Desktop builds keep the real SDL2 (or sdl2-compat); sdl2-compat loads
 * SDL3 with dlopen, which an iOS app cannot do, hence this header.
 *
 * Only what those two files call is here. The SDL2 semantics that differ in
 * SDL3 and are preserved:
 *   - return values: SDL2 returns 0 / -1 where SDL3 returns true / false;
 *   - device indices: SDL2 addresses unopened joysticks by index, SDL3 by
 *     instance id; SDL_NumJoysticks() refreshes the index -> id list, as in
 *     SDL2 (and cellPad.c already calls it before every index loop);
 *   - SDL_GameControllerType keeps SDL2's numbering (rsx_button_icons.c and
 *     ps3_pad_icons.h store "1 + type" and pick glyph families by number);
 *   - audio: one SDL_AudioStream bound to the default (or named) playback
 *     device per SDL2 device id; QueueAudio / GetQueuedAudioSize work on it.
 */
#ifndef PS3RECOMP_IOS_SDL2_SHIM_H
#define PS3RECOMP_IOS_SDL2_SHIM_H

/* SDL_oldnames.h would otherwise poison SDL2 names (SDL_bool, SDL_TRUE, ...)
 * or, with SDL_ENABLE_OLD_NAMES, map them with SDL3 signatures; this header
 * provides the SDL2 ones itself. */
#define SDL_DISABLE_OLD_NAMES 1
#include <SDL3/SDL.h>
#include <stdbool.h>
#include <string.h>

typedef bool SDL_bool;
#define SDL_TRUE  true
#define SDL_FALSE false

/* ---- init ------------------------------------------------------------------ */
#define SDL_INIT_GAMECONTROLLER SDL_INIT_GAMEPAD
/* A function-like macro is not re-expanded inside its own body, so the inner
 * call is SDL3's. */
#define SDL_InitSubSystem(flags) (SDL_InitSubSystem(flags) ? 0 : -1)

/* ---- joystick / game controller ---------------------------------------------- */
typedef SDL_Gamepad       SDL_GameController;
typedef SDL_GUID          SDL_JoystickGUID;
typedef SDL_GamepadButton SDL_GameControllerButton;
typedef SDL_GamepadAxis   SDL_GameControllerAxis;

#define SDL_CONTROLLER_AXIS_LEFTX        SDL_GAMEPAD_AXIS_LEFTX
#define SDL_CONTROLLER_AXIS_LEFTY        SDL_GAMEPAD_AXIS_LEFTY
#define SDL_CONTROLLER_AXIS_RIGHTX       SDL_GAMEPAD_AXIS_RIGHTX
#define SDL_CONTROLLER_AXIS_RIGHTY       SDL_GAMEPAD_AXIS_RIGHTY
#define SDL_CONTROLLER_AXIS_TRIGGERLEFT  SDL_GAMEPAD_AXIS_LEFT_TRIGGER
#define SDL_CONTROLLER_AXIS_TRIGGERRIGHT SDL_GAMEPAD_AXIS_RIGHT_TRIGGER
/* SDL2's button values 0..20 and SDL3's are the same positions (A/south ..
 * touchpad); SDL2 stops at 21. */
#define SDL_CONTROLLER_BUTTON_MAX 21

/* SDL2's SDL_GameControllerType values. */
enum {
    SDL_CONTROLLER_TYPE_UNKNOWN = 0,
    SDL_CONTROLLER_TYPE_XBOX360,
    SDL_CONTROLLER_TYPE_XBOXONE,
    SDL_CONTROLLER_TYPE_PS3,
    SDL_CONTROLLER_TYPE_PS4,
    SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO,
    SDL_CONTROLLER_TYPE_VIRTUAL,
    SDL_CONTROLLER_TYPE_PS5,
    SDL_CONTROLLER_TYPE_AMAZON_LUNA,
    SDL_CONTROLLER_TYPE_GOOGLE_STADIA,
    SDL_CONTROLLER_TYPE_NVIDIA_SHIELD,
    SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT,
    SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT,
    SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR
};
typedef int SDL_GameControllerType;

#define SDL_JOYAXISMOTION          SDL_EVENT_JOYSTICK_AXIS_MOTION
#define SDL_JOYDEVICEADDED         SDL_EVENT_JOYSTICK_ADDED
#define SDL_JOYDEVICEREMOVED       SDL_EVENT_JOYSTICK_REMOVED
#define SDL_CONTROLLERDEVICEADDED  SDL_EVENT_GAMEPAD_ADDED
#define SDL_CONTROLLERDEVICEREMOVED SDL_EVENT_GAMEPAD_REMOVED

/* Index -> instance id, refreshed by SDL_NumJoysticks(). */
#define SDL2SHIM_MAX_JOY 16
static SDL_JoystickID s_sdl2shim_joy[SDL2SHIM_MAX_JOY];
static int            s_sdl2shim_njoy;

static inline int SDL_NumJoysticks(void)
{
    int n = 0;
    SDL_JoystickID* ids = SDL_GetJoysticks(&n);
    s_sdl2shim_njoy = 0;
    for (int i = 0; ids && i < n && i < SDL2SHIM_MAX_JOY; i++)
        s_sdl2shim_joy[s_sdl2shim_njoy++] = ids[i];
    SDL_free(ids);
    return s_sdl2shim_njoy;
}
static inline SDL_JoystickID sdl2shim_id(int index)
{
    return (index >= 0 && index < s_sdl2shim_njoy) ? s_sdl2shim_joy[index] : 0;
}
static inline SDL_bool SDL_IsGameController(int index)
{
    const SDL_JoystickID id = sdl2shim_id(index);
    return id && SDL_IsGamepad(id);
}
static inline const char* SDL_JoystickNameForIndex(int index)
{
    const SDL_JoystickID id = sdl2shim_id(index);
    return id ? SDL_GetJoystickNameForID(id) : NULL;
}
static inline SDL_JoystickID SDL_JoystickGetDeviceInstanceID(int index) { return sdl2shim_id(index); }
static inline SDL_JoystickGUID SDL_JoystickGetDeviceGUID(int index)
{
    const SDL_JoystickID id = sdl2shim_id(index);
    if (id) return SDL_GetJoystickGUIDForID(id);
    SDL_JoystickGUID z; memset(&z, 0, sizeof z); return z;
}
static inline SDL_GameController* SDL_GameControllerOpen(int index)
{
    const SDL_JoystickID id = sdl2shim_id(index);
    return id ? SDL_OpenGamepad(id) : NULL;
}
static inline void SDL_GameControllerClose(SDL_GameController* gc) { SDL_CloseGamepad(gc); }
static inline const char* SDL_GameControllerName(SDL_GameController* gc) { return SDL_GetGamepadName(gc); }
static inline SDL_bool SDL_GameControllerGetAttached(SDL_GameController* gc) { return SDL_GamepadConnected(gc); }
static inline void SDL_GameControllerUpdate(void) { SDL_UpdateGamepads(); }
static inline Sint16 SDL_GameControllerGetAxis(SDL_GameController* gc, SDL_GamepadAxis a) { return SDL_GetGamepadAxis(gc, a); }
static inline Uint8 SDL_GameControllerGetButton(SDL_GameController* gc, SDL_GamepadButton b) { return SDL_GetGamepadButton(gc, b) ? 1 : 0; }
static inline SDL_GameControllerType SDL_GameControllerGetType(SDL_GameController* gc)
{
    switch (SDL_GetGamepadType(gc)) {
    case SDL_GAMEPAD_TYPE_XBOX360:                       return SDL_CONTROLLER_TYPE_XBOX360;
    case SDL_GAMEPAD_TYPE_XBOXONE:                       return SDL_CONTROLLER_TYPE_XBOXONE;
    case SDL_GAMEPAD_TYPE_PS3:                           return SDL_CONTROLLER_TYPE_PS3;
    case SDL_GAMEPAD_TYPE_PS4:                           return SDL_CONTROLLER_TYPE_PS4;
    case SDL_GAMEPAD_TYPE_PS5:                           return SDL_CONTROLLER_TYPE_PS5;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_PRO:           return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_PRO;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_LEFT:   return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_LEFT;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT:  return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_RIGHT;
    case SDL_GAMEPAD_TYPE_NINTENDO_SWITCH_JOYCON_PAIR:   return SDL_CONTROLLER_TYPE_NINTENDO_SWITCH_JOYCON_PAIR;
    case SDL_GAMEPAD_TYPE_STANDARD:                      return SDL_CONTROLLER_TYPE_XBOXONE;  /* MFi: A/B/X/Y glyphs */
    default:                                             return SDL_CONTROLLER_TYPE_UNKNOWN;
    }
}
static inline int SDL_GameControllerRumble(SDL_GameController* gc, Uint16 lo, Uint16 hi, Uint32 ms)
{
    return SDL_RumbleGamepad(gc, lo, hi, ms) ? 0 : -1;
}
static inline SDL_bool SDL_GameControllerHasRumble(SDL_GameController* gc)
{
    return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gc), SDL_PROP_GAMEPAD_CAP_RUMBLE_BOOLEAN, false);
}
static inline SDL_bool SDL_GameControllerHasLED(SDL_GameController* gc)
{
    return SDL_GetBooleanProperty(SDL_GetGamepadProperties(gc), SDL_PROP_GAMEPAD_CAP_RGB_LED_BOOLEAN, false);
}
static inline int SDL_GameControllerSetLED(SDL_GameController* gc, Uint8 r, Uint8 g, Uint8 b)
{
    return SDL_SetGamepadLED(gc, r, g, b) ? 0 : -1;
}
static inline void SDL_GameControllerSetPlayerIndex(SDL_GameController* gc, int p) { (void)SDL_SetGamepadPlayerIndex(gc, p); }
static inline SDL_bool SDL_GameControllerHasSensor(SDL_GameController* gc, SDL_SensorType t) { return SDL_GamepadHasSensor(gc, t); }
static inline int SDL_GameControllerSetSensorEnabled(SDL_GameController* gc, SDL_SensorType t, SDL_bool on)
{
    return SDL_SetGamepadSensorEnabled(gc, t, on) ? 0 : -1;
}
static inline int SDL_GameControllerGetSensorData(SDL_GameController* gc, SDL_SensorType t, float* d, int n)
{
    return SDL_GetGamepadSensorData(gc, t, d, n) ? 0 : -1;
}
static inline int SDL_GameControllerSendEffect(SDL_GameController* gc, const void* d, int size)
{
    return SDL_SendGamepadEffect(gc, d, size) ? 0 : -1;
}

/* ---- audio ------------------------------------------------------------------- */
#define AUDIO_F32SYS SDL_AUDIO_F32

typedef void (*SDL2Shim_AudioCallback)(void* userdata, Uint8* stream, int len);
typedef struct SDL2Shim_AudioSpec {
    int                    freq;
    SDL_AudioFormat        format;
    Uint8                  channels;
    Uint8                  silence;
    Uint16                 samples;
    Uint16                 padding;
    Uint32                 size;
    SDL2Shim_AudioCallback callback;
    void*                  userdata;
} SDL2Shim_AudioSpec;

#define SDL2SHIM_MAX_AUDIO 4
static SDL_AudioStream* s_sdl2shim_stream[SDL2SHIM_MAX_AUDIO];

static inline SDL_AudioStream* sdl2shim_stream(Uint32 dev)
{
    return (dev >= 1 && dev <= SDL2SHIM_MAX_AUDIO) ? s_sdl2shim_stream[dev - 1] : NULL;
}
static inline int SDL_GetNumAudioDevices(int iscapture)
{
    if (iscapture) return 0;
    int n = 0;
    SDL_AudioDeviceID* ids = SDL_GetAudioPlaybackDevices(&n);
    SDL_free(ids);
    return n;
}
/* SDL2 keeps the name valid until the next device-list refresh; SDL3's name
 * belongs to SDL as long as the device exists, which is at least as long. */
static inline const char* sdl2shim_GetAudioDeviceName(int index, int iscapture)
{
    if (iscapture) return NULL;
    int n = 0;
    const char* name = NULL;
    SDL_AudioDeviceID* ids = SDL_GetAudioPlaybackDevices(&n);
    if (ids && index >= 0 && index < n) name = SDL_GetAudioDeviceName(ids[index]);
    SDL_free(ids);
    return name;
}
static inline Uint32 sdl2shim_OpenAudioDevice(const char* device, int iscapture,
                                         const SDL2Shim_AudioSpec* want,
                                         SDL2Shim_AudioSpec* have, int allowed_changes)
{
    (void)allowed_changes;
    if (iscapture || !want || want->callback) return 0;   /* queued playback only */
    SDL_AudioDeviceID devid = SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK;
    if (device) {
        int n = 0;
        SDL_AudioDeviceID* ids = SDL_GetAudioPlaybackDevices(&n);
        devid = 0;
        for (int i = 0; ids && i < n; i++) {
            const char* nm = SDL_GetAudioDeviceName(ids[i]);
            if (nm && !strcmp(nm, device)) { devid = ids[i]; break; }
        }
        SDL_free(ids);
        if (!devid) { SDL_SetError("no audio device named \"%s\"", device); return 0; }
    }
    int slot = -1;
    for (int i = 0; i < SDL2SHIM_MAX_AUDIO; i++) if (!s_sdl2shim_stream[i]) { slot = i; break; }
    if (slot < 0) { SDL_SetError("too many audio devices"); return 0; }

    SDL_AudioSpec spec;
    spec.format   = want->format;
    spec.channels = want->channels;
    spec.freq     = want->freq;
    if (want->samples) {
        char frames[16];
        SDL_snprintf(frames, sizeof frames, "%u", (unsigned)want->samples);
        SDL_SetHint(SDL_HINT_AUDIO_DEVICE_SAMPLE_FRAMES, frames);
    }
    SDL_AudioStream* s = SDL_OpenAudioDeviceStream(devid, &spec, NULL, NULL);
    if (!s) return 0;
    s_sdl2shim_stream[slot] = s;
    if (have) {
        *have = *want;
        have->size = (Uint32)want->samples * want->channels * (Uint32)SDL_AUDIO_BYTESIZE(want->format);
    }
    return (Uint32)slot + 1;   /* starts paused, as in SDL2 */
}
static inline void sdl2shim_PauseAudioDevice(Uint32 dev, int pause_on)
{
    SDL_AudioStream* s = sdl2shim_stream(dev);
    if (!s) return;
    if (pause_on) (void)SDL_PauseAudioStreamDevice(s);
    else          (void)SDL_ResumeAudioStreamDevice(s);
}
static inline void sdl2shim_CloseAudioDevice(Uint32 dev)
{
    SDL_AudioStream* s = sdl2shim_stream(dev);
    if (!s) return;
    SDL_DestroyAudioStream(s);
    s_sdl2shim_stream[dev - 1] = NULL;
}
static inline int SDL_QueueAudio(Uint32 dev, const void* data, Uint32 len)
{
    SDL_AudioStream* s = sdl2shim_stream(dev);
    return (s && SDL_PutAudioStreamData(s, data, (int)len)) ? 0 : -1;
}
static inline Uint32 SDL_GetQueuedAudioSize(Uint32 dev)
{
    SDL_AudioStream* s = sdl2shim_stream(dev);
    const int q = s ? SDL_GetAudioStreamQueued(s) : 0;
    return q > 0 ? (Uint32)q : 0u;
}

/* From here on SDL_AudioSpec names the SDL2 layout (cellAudio.c sets
 * .samples and .callback). The shim's own code above uses SDL3's. */
#define SDL_AudioSpec SDL2Shim_AudioSpec
typedef Uint32 SDL2Shim_AudioDeviceID;
#define SDL_AudioDeviceID SDL2Shim_AudioDeviceID

/* SDL3 has functions with these names and other signatures; cellAudio.c
 * calls the SDL2 ones. Defined last so the shim's bodies above reach SDL3's. */
#define SDL_GetAudioDeviceName sdl2shim_GetAudioDeviceName
#define SDL_OpenAudioDevice    sdl2shim_OpenAudioDevice
#define SDL_PauseAudioDevice   sdl2shim_PauseAudioDevice
#define SDL_CloseAudioDevice   sdl2shim_CloseAudioDevice

#endif /* PS3RECOMP_IOS_SDL2_SHIM_H */
