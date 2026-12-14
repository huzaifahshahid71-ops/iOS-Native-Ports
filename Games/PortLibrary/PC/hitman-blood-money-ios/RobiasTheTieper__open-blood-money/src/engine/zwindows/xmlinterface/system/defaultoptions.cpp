#include "engine/zwindows/xmlinterface/system/defaultoptions.h"
#include "engine/audio/soundengine/useroptions.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/system/sysinput.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

const char *ZDefaultOptions::m_pAudioGroupNames[5] = {
    "SFX_User",
    "Dialog_User",
    "Music_User",
    "Ambient_User",
    "Movie"
};

// 0x00224594: ZDefaultOptions::ZDefaultOptions (332 bytes)
ZDefaultOptions::ZDefaultOptions() : m_pAudioOptions(0) {
    for (int i = 0; i < NumOfDefaultOptions; ++i) {
        m_apszDefaultOptions[i] = 0;
    }
    m_apszDefaultOptions[MouseSensitivity] = "MouseSensitivity";
    m_apszDefaultOptions[InvertVertical] = "InvertVertical";
    m_apszDefaultOptions[InvertHorizontal] = "InvertHorizontal";
    m_apszDefaultOptions[Subtitles] = "Subtitles";
    m_apszDefaultOptions[ShowBlood] = "ShowBlood";
    m_apszDefaultOptions[Vibration] = "Vibration";
    m_apszDefaultOptions[Audio_Volume_Sfx] = "Audio_Volume_Sfx";
    m_apszDefaultOptions[Audio_Volume_Dialog] = "Audio_Volume_Dialog";
    m_apszDefaultOptions[Audio_Volume_Music] = "Audio_Volume_Music";
    m_apszDefaultOptions[Audio_Volume_Ambience] = "Audio_Volume_Ambience";
    m_apszDefaultOptions[Audio_Volume_Movie] = "Audio_Volume_Movie";
    m_pConfiguration = g_pSysInterface->GetConfiguration();
    if (m_pConfiguration->GetGenericOption("WantBlood")) {
        g_pSysInterface->m_bWantBlood = m_pConfiguration->GetGenericBool("WantBlood", true);
    }
    m_bLoadingOptions = false;
    m_bFeedback = true;
}

// 0x002246e0: ZDefaultOptions::~ZDefaultOptions (60 bytes)
ZDefaultOptions::~ZDefaultOptions() {
    delete m_pAudioOptions;
}

// 0x0022471c: ZDefaultOptions::Init (768 bytes)
OBM_FN void ZDefaultOptions::Init() {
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
        float fVolume = m_pConfiguration->GetGenericFloat(m_apszDefaultOptions[i], 100.0f);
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

// 0x00224a1c: ZDefaultOptions::GetOptionValue (96 bytes)
OBM_FN int ZDefaultOptions::GetOptionValue(const char *pszOption, int iPlayerNum) {
    EDEFAULT_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfDefaultOptions)
        return GetOption(option, iPlayerNum);
    return 0;
}

// 0x00224a7c: ZDefaultOptions::SetOptionValue (108 bytes)
OBM_FN void ZDefaultOptions::SetOptionValue(const char *pszOption, int iValue, int iPlayerNum) {
    EDEFAULT_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfDefaultOptions)
        SetOption(option, iValue, iPlayerNum);
}

// 0x00224ae8: ZDefaultOptions::GetEnum (112 bytes)
ZDefaultOptions::EDEFAULT_OPTIONS ZDefaultOptions::GetEnum(const char *pszName) {
    for (int option = 0; option < NumOfDefaultOptions; ++option) {
        if (m_apszDefaultOptions[option] && strcmp(pszName, m_apszDefaultOptions[option]) == 0)
            return static_cast<EDEFAULT_OPTIONS>(option);
    }
    return NumOfDefaultOptions;
}

// 0x00224b58: ZDefaultOptions::SetOption (760 bytes)
OBM_FN void ZDefaultOptions::SetOption(EDEFAULT_OPTIONS eOption, int iValue, int iPlayerNum) {
    if (eOption == MouseSensitivity) {
        float fValue = static_cast<float>(iValue);
        fValue /= 5.0f;
        m_pConfiguration->SetMouseSpeed(fValue);
        return;
    }
    if (eOption == InvertVertical) {
        m_pConfiguration->SetInvertVertical(iValue != 0, iPlayerNum);
        return;
    }
    if (eOption == InvertHorizontal) {
        m_pConfiguration->SetInvertHorizontal(iPlayerNum, iPlayerNum);
        return;
    }
    if (eOption == Subtitles) {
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
            SysInput::instance
                ->GetNthDevicePtr(SysInput::eGAMECONTROL_TYPE, SysInput::instance->m_iActiveController)
                ->StartHaptic(HE_BUMP_LARGE, 0.0f, 1.0f, true);
        }
        return;
    }
    if (static_cast<unsigned int>(eOption) < MouseSensitivity) {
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

// 0x00224e50: ZDefaultOptions::GetOption (276 bytes)
OBM_FN int ZDefaultOptions::GetOption(EDEFAULT_OPTIONS eOption, int iPlayerNum) {
    if (eOption == MouseSensitivity) {
        return static_cast<int>(CConfiguration::m_fMouseSpeed * 5.0f + 0.5f);
    }
    if (eOption == InvertVertical) {
        return CConfiguration::m_bInvertVertical[iPlayerNum] ? 1 : 0;
    }
    if (eOption == InvertHorizontal) {
        return CConfiguration::m_bInvertHorizontal[iPlayerNum] ? 1 : 0;
    }
    if (eOption == Subtitles) {
        return CConfiguration::m_bSubtitles ? 1 : 0;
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

// 0x00224f64: ZDefaultOptions::SaveOptions (104 bytes)
void ZDefaultOptions::SaveOptions(int *paiOptions, int iSize, int iPlayerNum) {
    for (int option = 0; option < NumOfDefaultOptions; ++option)
        paiOptions[option] = GetOption(static_cast<EDEFAULT_OPTIONS>(option), iPlayerNum);
}

// 0x00224fcc: ZDefaultOptions::LoadOptions (116 bytes)
void ZDefaultOptions::LoadOptions(const int *paiOptions, int iSize, int iPlayerNum) {
    m_bLoadingOptions = true;
    for (int option = 0; option < NumOfDefaultOptions; ++option) {
        SetOption(static_cast<EDEFAULT_OPTIONS>(option), paiOptions[option], iPlayerNum);
    }
    m_bLoadingOptions = false;
}

// 0x0044e4dc: IAudioUserOptions::GetOptionParameters<(EAudioOptions)0> (8 bytes)
template <EAudioOptions Option>
TAudioOptionParameters<Option> &IAudioUserOptions::GetOptionParameters() {
    return *static_cast<TAudioOptionParameters<Option> *>(m_OptionParameters[Option]);
}

template TAudioOptionParameters<GroupVolume> &IAudioUserOptions::GetOptionParameters<GroupVolume>();

// 0x0044e4e4: ZDefaultOptions::GetSize (8 bytes)
int ZDefaultOptions::GetSize() {
    return NumOfDefaultOptions;
}

// 0x0044e4ec: ZDefaultOptions::SetFeedback (12 bytes)
void ZDefaultOptions::SetFeedback(bool bActive) {
    m_bFeedback = bActive;
}

