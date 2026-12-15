// The menu options' port behaviour for the PC version's fixes (Settings().bPcFixes,
// pc_fixes; docs/guide/enhancements.md, docs/development/pc-differences/README.md#classification).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "engine/zwindows/xmlinterface/system/defaultoptions.h"
#include "engine/audio/soundengine/useroptions.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/system/sysinput.h"
#include "engine/system/_sdl/activecontrollersdl.h"
#include "openblood/crt.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/inputportsdl.h"
#include "engine/system/_sdl/touchcontrolssdl.h"
#include "engine/zwindows/xmlinterface/system/_sdl/defaultoptionssdl.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/enginedata/gamedata.h"

// The PC Sound menu's EAX toggle (frontend.xml, Option "UseEAX"). The PC keeps
// it as option 5 of its ZDefaultOptions, before MouseSensitivity
// (docs/development/pc-differences/gui-and-input.md); the port answers it with
// the room reverb, which recreates the PC's EAX 3 room environments, and keeps
// it in obm.config.json (game.reverb) rather than in the profile's options.
static bool IsEaxOption(const char *pszOption)
{
    return pszOption && strcmp(pszOption, "UseEAX") == 0;
}

// The Sound menu's volumes (Audio_Volume_Sfx to Audio_Volume_Movie, the
// options before MouseSensitivity) are the port's audio.*_volume settings,
// one set for every profile, which the launcher's Audio tab also changes. The
// game keeps them in each profile: a profile's values are still saved with it
// but not applied when it loads.
static int32 VolumeSetting(int32 lOption)
{
    const int32 *plVolume = SettingsVolume(&Settings(), lOption);
    return plVolume ? *plVolume : AUDIO_VOLUME_MAX;
}

// The Controls menu's MouseSensitivity slider (1 to 10, 5 in the middle) and
// InvertVertical toggle are the port's look settings for the device in use:
// controls.stick_look_sensitivity and invert_look_y with a pad,
// touch_look_sensitivity and invert_touch_look_y with touch, otherwise
// mouse_sensitivity and invert_mouse_y. The launcher's Controls tab changes the
// same settings. The game's own m_fMouseSpeed and m_bInvertVertical stay at 1
// and off, so the two never stack, and a profile's values are saved with it
// but not applied when it loads. The middle of the slider is each setting's
// default: 1 for the mouse and touch, 2 for the stick.
enum ELookDeviceSDL {
    LOOK_DEVICE_MOUSE,
    LOOK_DEVICE_STICK,
    LOOK_DEVICE_TOUCH,
};

static const int SENSITIVITY_SLIDER_MIN = 1;
static const int SENSITIVITY_SLIDER_MAX = 10;
static const float SENSITIVITY_SLIDER_MIDDLE = 5.0f;

static ELookDeviceSDL LookDevice()
{
    if (TouchControlsActive())
        return LOOK_DEVICE_TOUCH;
    return InputPadActive() ? LOOK_DEVICE_STICK : LOOK_DEVICE_MOUSE;
}

// The setting at the slider's middle, and its range (settingssdl.cpp).
static float *LookSensitivity(ELookDeviceSDL eDevice, float *pfDefault, float *pfMin, float *pfMax)
{
    SSettingsSDL &S = Settings();
    if (eDevice == LOOK_DEVICE_STICK) {
        *pfDefault = 2.0f, *pfMin = 0.25f, *pfMax = 4.0f;
        return &S.fStickLookSensitivity;
    }
    if (eDevice == LOOK_DEVICE_TOUCH) {
        *pfDefault = 1.0f, *pfMin = 0.25f, *pfMax = 3.0f;
        return &S.fTouchLookSensitivity;
    }
    *pfDefault = 1.0f, *pfMin = 0.1f, *pfMax = 5.0f;
    return &S.fMouseSensitivity;
}

static bool *LookInvert(ELookDeviceSDL eDevice)
{
    SSettingsSDL &S = Settings();
    if (eDevice == LOOK_DEVICE_STICK)
        return &S.bInvertLookY;
    if (eDevice == LOOK_DEVICE_TOUCH)
        return &S.bInvertTouchLookY;
    return &S.bInvertMouseY;
}

static int SensitivitySliderValue()
{
    float fDefault, fMin, fMax;
    const float fValue = *LookSensitivity(LookDevice(), &fDefault, &fMin, &fMax);
    const int iValue = static_cast<int>(fValue / fDefault * SENSITIVITY_SLIDER_MIDDLE + 0.5f);
    return SDL_clamp(iValue, SENSITIVITY_SLIDER_MIN, SENSITIVITY_SLIDER_MAX);
}

static void SetSensitivityFromSlider(int iValue)
{
    float fDefault, fMin, fMax;
    float *pfValue = LookSensitivity(LookDevice(), &fDefault, &fMin, &fMax);
    iValue = SDL_clamp(iValue, SENSITIVITY_SLIDER_MIN, SENSITIVITY_SLIDER_MAX);
    // The slider only moves a step at a time, so an unmoved value keeps a
    // finer setting from the launcher.
    if (iValue == SensitivitySliderValue())
        return;
    *pfValue = SDL_clamp(static_cast<float>(iValue) / SENSITIVITY_SLIDER_MIDDLE * fDefault, fMin, fMax);
    SettingsSave();
}

// Applies the port's settings to the game's options: at startup, before any
// profile loads (ZSysInterfaceSDL::InitConfiguration), so the intro movies'
// subtitles follow the setting too, and when the launcher's settings close
// over the game (LauncherSettingsOpen), which change only Settings().
struct PortConfigurationOptions : CConfiguration {
    static void Apply()
    {
        m_fMouseSpeed = 1.0f;
        for (uint32 i = 0; i < 4; i++)
            m_bInvertVertical[i] = false;
        m_bSubtitles = Settings().bSubtitles;
    }
};

void DefaultOptionsApplySettings()
{
    PortConfigurationOptions::Apply();
    // The volumes reach the sound groups through the options, once the menus
    // have made them (SetOption keeps the setting as it is).
    ZMenuElements *pMenus = g_pGameData ? g_pGameData->GetMenuElements() : 0;
    IOptionsInterface *pOptions = pMenus ? pMenus->GetOptionsInterface() : 0;
    if (!pOptions)
        return;
    static const char *const s_apszVolumes[AUDIO_VOLUME_COUNT] = { "Audio_Volume_Sfx", "Audio_Volume_Dialog", "Audio_Volume_Music",
        "Audio_Volume_Ambience", "Audio_Volume_Movie" };
    for (int32 i = 0; i != AUDIO_VOLUME_COUNT; i++)
        pOptions->SetOptionValue(s_apszVolumes[i], VolumeSetting(i), 0);
}

// Port copy of 0x0022471c: ZDefaultOptions::Init (768 bytes) (src/engine/zwindows/xmlinterface/system/defaultoptions.cpp)
void ZDefaultOptions::Init()
{
    if (m_pConfiguration->GetGenericBool("ReadMainIni", true)) {
        for (int i = 0; i < MouseSensitivity; ++i) {
            char *pChar;
            if (g_pSysInterface->GetOption(m_apszDefaultOptions[i], &pChar)) {
                float fValue = static_cast<float>(atof(pChar));
                m_pConfiguration->SetGenericOption(m_apszDefaultOptions[i], fValue);
            }
        }
        m_pConfiguration->SetGenericOption("ReadMainIni", 0);
    }
    m_pAudioOptions = new IAudioUserOptions();
    for (unsigned int i = 0; i < 5; ++i) {
        // Port: the volume is the port's setting.
        float fVolume = static_cast<float>(VolumeSetting(static_cast<int32>(i)));
        m_pConfiguration->SetGenericOption(m_apszDefaultOptions[i], fVolume);
        ZGroupPacked *pGroup = m_pAudioOptions->GetOptionParameters<GroupVolume>().FindGroup(m_pAudioGroupNames[i]);
        if (pGroup) {
            ZGroupPacked::ZValues values;
            values.VolumeAttenuation = 1.0f;
            values.Pitch = 0.0f;
            values.MaxChannels = 100;
            values = pGroup->GetValues();
            values.VolumeAttenuation = static_cast<uint8>(fVolume) / 100.0f;
            pGroup->SetValues(values);
        }
    }
}

// Port copy of 0x00224a1c: ZDefaultOptions::GetOptionValue (96 bytes) (src/engine/zwindows/xmlinterface/system/defaultoptions.cpp)
int ZDefaultOptions::GetOptionValue(const char *pszOption, int iPlayerNum)
{
    // Port: UseEAX is the room reverb.
    if (IsEaxOption(pszOption))
        return Settings().lReverb == REVERB_ROOM ? 1 : 0;
    EDEFAULT_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfDefaultOptions)
        return GetOption(option, iPlayerNum);
    return 0;
}

// Port copy of 0x00224a7c: ZDefaultOptions::SetOptionValue (108 bytes) (src/engine/zwindows/xmlinterface/system/defaultoptions.cpp)
void ZDefaultOptions::SetOptionValue(const char *pszOption, int iValue, int iPlayerNum)
{
    // Port: UseEAX switches the room reverb and saves the configuration.
    if (IsEaxOption(pszOption)) {
        const int32 lReverb = iValue != 0 ? REVERB_ROOM : REVERB_OFF;
        if (Settings().lReverb != lReverb) {
            Settings().lReverb = lReverb;
            SettingsSave();
        }
        return;
    }
    EDEFAULT_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfDefaultOptions)
        SetOption(option, iValue, iPlayerNum);
}

// Port copy of 0x00224b58: ZDefaultOptions::SetOption (760 bytes) (src/engine/zwindows/xmlinterface/system/defaultoptions.cpp)
void ZDefaultOptions::SetOption(EDEFAULT_OPTIONS eOption, int iValue, int iPlayerNum)
{
    if (eOption == MouseSensitivity) {
        // Port: the slider is the device's look sensitivity setting; the
        // game's speed stays at 1.
        if (!m_bLoadingOptions)
            SetSensitivityFromSlider(iValue);
        m_pConfiguration->SetMouseSpeed(1.0f);
        return;
    }
    if (eOption == InvertVertical) {
        // Port: the toggle is the device's invert setting; the game's stays
        // off.
        if (!m_bLoadingOptions) {
            bool *pbInvert = LookInvert(LookDevice());
            if (*pbInvert != (iValue != 0)) {
                *pbInvert = iValue != 0;
                SettingsSave();
            }
        }
        m_pConfiguration->SetInvertVertical(false, iPlayerNum);
        return;
    }
    if (eOption == InvertHorizontal) {
        // Port: the PS2 passes the player number as the value
        // (defaultoptions.cpp line 111), so loading a profile's options clears
        // player 0's InvertHorizontal. The PC version (0x00569d40) passes the
        // value.
        if (Settings().bPcFixes)
            m_pConfiguration->SetInvertHorizontal(iValue != 0, iPlayerNum);
        else
            m_pConfiguration->SetInvertHorizontal(iPlayerNum, iPlayerNum);
        return;
    }
    if (eOption == Subtitles) {
        // Port: the option is the audio.subtitles setting, one for every
        // profile.
        if (m_bLoadingOptions) {
            iValue = Settings().bSubtitles;
        } else if (Settings().bSubtitles != (iValue != 0)) {
            Settings().bSubtitles = iValue != 0;
            SettingsSave();
        }
        CConfiguration::m_bSubtitles = iValue != 0;
        return;
    }
    if (eOption == ShowBlood) {
        g_pSysInterface->m_bWantBlood = iValue != 0;
        m_pConfiguration->SetGenericOption("WantBlood", g_pSysInterface->m_bWantBlood);
        return;
    }
    if (eOption == Vibration) {
        int iOldValue = 0;
        if (!m_bLoadingOptions && m_bFeedback)
            iOldValue = GetOption(eOption, iPlayerNum);
        m_pConfiguration->SetGenericOption("VibrationMode", iValue != 0);
        if (!m_bLoadingOptions && m_bFeedback && iValue != 0 && iOldValue == 0) {
            PortActiveController()->StartHaptic(HE_BUMP_LARGE, 0.0f, 1.0f, true);
        }
        return;
    }
    if (static_cast<unsigned int>(eOption) < MouseSensitivity) {
        // Port: a profile's volume gives way to the setting, and the menu's
        // change is saved as the setting.
        int32 *plVolume = SettingsVolume(&Settings(), static_cast<int32>(eOption));
        if (m_bLoadingOptions) {
            iValue = VolumeSetting(static_cast<int32>(eOption));
        } else if (plVolume) {
            iValue = SDL_clamp(iValue, 0, static_cast<int>(AUDIO_VOLUME_MAX));
            if (*plVolume != iValue) {
                *plVolume = iValue;
                SettingsSave();
            }
        }
        float fValue = static_cast<float>(iValue);
        m_pConfiguration->SetGenericOption(m_apszDefaultOptions[eOption], fValue);
        ZGroupPacked *pGroup = m_pAudioOptions->GetOptionParameters<GroupVolume>().FindGroup(m_pAudioGroupNames[eOption]);
        if (pGroup) {
            ZGroupPacked::ZValues values;
            values.VolumeAttenuation = 1.0f;
            values.Pitch = 0.0f;
            values.MaxChannels = 100;
            values = pGroup->GetValues();
            values.VolumeAttenuation = static_cast<uint8>(fValue) / 100.0f;
            pGroup->SetValues(values);
        }
    }
}

// Port copy of 0x00224e50: ZDefaultOptions::GetOption (276 bytes) (src/engine/zwindows/xmlinterface/system/defaultoptions.cpp)
int ZDefaultOptions::GetOption(EDEFAULT_OPTIONS eOption, int iPlayerNum)
{
    // Port: the look options and subtitles are the port's settings.
    if (eOption == MouseSensitivity) {
        return SensitivitySliderValue();
    }
    if (eOption == InvertVertical) {
        return *LookInvert(LookDevice()) ? 1 : 0;
    }
    if (eOption == InvertHorizontal) {
        return CConfiguration::m_bInvertHorizontal[iPlayerNum] ? 1 : 0;
    }
    if (eOption == Subtitles) {
        return Settings().bSubtitles ? 1 : 0;
    }
    if (eOption == ShowBlood) {
        return g_pSysInterface->m_bWantBlood ? 1 : 0;
    }
    if (eOption == Vibration) {
        return m_pConfiguration->GetGenericInt("VibrationMode", 0);
    }
    if (static_cast<unsigned int>(eOption) < MouseSensitivity) {
        return static_cast<int>(m_pConfiguration->GetGenericFloat(m_apszDefaultOptions[eOption], 0.0f));
    }
    return 0;
}
