#include "hitman3/gui/menu/system/hm3options.h"
#include "engine/system/cconfiguration.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/camera/hm3cameraeventcameraclass.h"
#include "openblood/crt.h"

// 0x003d86f0: ZHM3Options::ZHM3Options (120 bytes)
ZHM3Options::ZHM3Options() {
    for (int i = 0; i < NumOfHM3Options; ++i) {
        m_apszHM3Options[i] = 0;
    }
    m_apszHM3Options[AutoAim] = "AutoAim";
    m_apszHM3Options[PipCam] = "PipCam";
    m_apszHM3Options[AutoCrouchWhenTighteningFiberWire] = "AutoCrouchWhenTighteningFiberWire";
}

// 0x003d8768: ZHM3Options::GetOptionValue (108 bytes)
int ZHM3Options::GetOptionValue(const char *pszOption, int iPlayerNum) {
    EHM3_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfHM3Options)
        return GetOption(option, iPlayerNum);
    return ZDefaultOptions::GetOptionValue(pszOption, iPlayerNum);
}

// 0x003d87d4: ZHM3Options::SetOptionValue (132 bytes)
void ZHM3Options::SetOptionValue(const char *pszOption, int iValue, int iPlayerNum) {
    EHM3_OPTIONS option = GetEnum(pszOption);
    if (option != NumOfHM3Options)
        SetOption(option, iValue, iPlayerNum);
    else
        ZDefaultOptions::SetOptionValue(pszOption, iValue, iPlayerNum);
}

// 0x003d8858: ZHM3Options::GetEnum (112 bytes)
ZHM3Options::EHM3_OPTIONS ZHM3Options::GetEnum(const char *pszName) {
    for (int option = 0; option < NumOfHM3Options; ++option) {
        if (m_apszHM3Options[option] && strcmp(m_apszHM3Options[option], pszName) == 0)
            return static_cast<EHM3_OPTIONS>(option);
    }
    return NumOfHM3Options;
}

// 0x003d88c8: ZHM3Options::SetOption (232 bytes)
void ZHM3Options::SetOption(EHM3_OPTIONS eOption, int iValue, int iPlayerNum) {
    if (eOption == AutoAim) {
        if (GetHM3GameData()->GetHitman())
            GetHM3GameData()->GetHitman()->SetAutoAimEnabled(iValue != 0);
        m_pConfiguration->SetGenericOption(GetName(eOption), iValue != 0);
    } else if (eOption == AutoCrouchWhenTighteningFiberWire) {
        if (GetHM3GameData()->GetHitman())
            GetHM3GameData()->GetHitman()->m_bAutoCrouchWhenTighteningFiberWire = iValue != 0;
        m_pConfiguration->SetGenericOption(GetName(eOption), iValue != 0);
    } else if (eOption == PipCam) {
        ZHM3CameraEventCameraClass *camera = GetHM3GameData()->GetEventCamera();
        bool enabled = iValue == 1;
        if (!camera)
            m_pConfiguration->SetGenericOption("PipCamEnabled", enabled);
        else
            camera->Enable(enabled);
    }
}

// 0x003d89b0: ZHM3Options::GetOption (208 bytes)
int ZHM3Options::GetOption(EHM3_OPTIONS eOption, int iPlayerNum) {
    if (eOption == AutoCrouchWhenTighteningFiberWire) {
        if (GetHM3GameData()->GetHitman())
            return GetHM3GameData()->GetHitman()->m_bAutoCrouchWhenTighteningFiberWire != 0;
        return m_pConfiguration->GetGenericBool(GetName(eOption), true) != 0;
    } else if (eOption == AutoAim) {
        if (GetHM3GameData()->GetHitman())
            return GetHM3GameData()->GetHitman()->m_bAutoAimEnabled != 0;
        return m_pConfiguration->GetGenericBool(GetName(eOption), true) != 0;
    } else if (eOption == PipCam) {
        if (!GetHM3GameData()->GetEventCamera())
            return m_pConfiguration->GetGenericBool("PipCamEnabled", true);
        return GetHM3GameData()->GetEventCamera()->IsEnabled() != 0;
    }
    return 0;
}

// 0x003d8a80: ZHM3Options::GetName (16 bytes)
const char *ZHM3Options::GetName(EHM3_OPTIONS eOption) {
    return m_apszHM3Options[eOption];
}

// 0x003d8a90: ZHM3Options::SaveOptions (144 bytes)
void ZHM3Options::SaveOptions(int *paiOptions, int iSize, int iPlayerNum) {
    for (int option = 0; option < NumOfHM3Options; ++option)
        paiOptions[option] = GetOption(static_cast<EHM3_OPTIONS>(option), iPlayerNum);
    ZDefaultOptions::SaveOptions(paiOptions + NumOfHM3Options, iSize - NumOfHM3Options, iPlayerNum);
}

// 0x003d8b20: ZHM3Options::LoadOptions (144 bytes)
void ZHM3Options::LoadOptions(const int *paiOptions, int iSize, int iPlayerNum) {
    for (int option = 0; option < NumOfHM3Options; ++option)
        SetOption(static_cast<EHM3_OPTIONS>(option), paiOptions[option], iPlayerNum);
    ZDefaultOptions::LoadOptions(paiOptions + NumOfHM3Options, iSize - NumOfHM3Options, iPlayerNum);
}

// 0x003d8bb0: ZHM3Options::GetSize (8 bytes)
int ZHM3Options::GetSize() {
    return NumOfHM3Options + NumOfDefaultOptions;
}

