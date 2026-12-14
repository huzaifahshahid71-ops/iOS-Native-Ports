#include "hitman3/gui/menu/elements/loadsave.h"
#include "engine/system/sysinput.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zstdlib/zstring.h"
#include "engine/system/sysinterface.h"
#include "engine/system/actions_new.h"
#include "hitman3/gui/menu/elements/hm3navigators.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "engine/zstdlib/ccom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zwindows/interface.h"
#include "openblood/refcast.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "openblood/replaceable.h"

// 0x003d1b14: ZLoadSaveStateMachine::ZLoadSaveStateMachine (132 bytes)
ZLoadSaveStateMachine::ZLoadSaveStateMachine() : m_bPushWindowOnStack(true), m_bComplete(false) {}

// 0x003d1b98: ZLoadSaveStateMachine::Setup (364 bytes)
ZGUIElementLink ZLoadSaveStateMachine::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SysInput::instance->IsDialogAllowed(false);
    m_bComplete = false;
    m_bInitCheck = true;
    m_iFrameCount = 0;
    m_fStateElapsedTime = 0.0f;
    m_iStatus = IHM3SaveInterface::SUCCESS;
    int i;
    for (i = 0; i < ENUM_OF_STATES; i++) {
        m_aStateStatus[i].bInit = true;
        m_aStateStatus[i].bAction = true;
    }
    m_eState = ESTATUS_CHECK;
    m_aStateStatus[ESTATUS_CHECK].eNextState = EACTION;
    m_aStateStatus[ECOMPLETE].eNextState = ENUM_OF_STATES;
    m_aStateStatus[EACTION].eNextState = ECOMPLETE;
    for (i = 0; i < ENUM_OF_STATES; i++) {
        if (!m_aStateStatus[i].sMessage.empty()) {
            m_eState = static_cast<EState>(i);
            break;
        }
    }
    m_pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    return ZTextBlock::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003d1d04: ZLoadSaveStateMachine::ReleaseResources (52 bytes)
void ZLoadSaveStateMachine::ReleaseResources(ZResourceManager *pResourceManager) {
    ZTextBlock::ReleaseResources(pResourceManager);
    SysInput::instance->IsDialogAllowed(true);
}

// 0x003d1d38: ZLoadSaveStateMachine::Update (580 bytes)
void ZLoadSaveStateMachine::Update(bool bPushed) {
    if (m_bComplete)
        return;
    if (m_bInitCheck) {
        InitCheck();
        m_bInitCheck = false;
        return;
    }
    m_fStateElapsedTime += g_pSysInterface->m_fActualTimeDelta;
    if (m_aStateStatus[m_eState].bInit) {
        m_pWinGroupText->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_aStateStatus[m_eState].sMessage.c_str()));
        m_aStateStatus[m_eState].bInit = false;
        return;
    }
    if (m_aStateStatus[m_eState].bAction) {
        if (m_iFrameCount == 2) {
            DoStateAction(m_eState, true);
            m_aStateStatus[m_eState].bAction = false;
        } else {
            m_iFrameCount++;
        }
        return;
    }
    SaveDeviceUpdate();
    if (m_fStateElapsedTime > 2.0f || g_pSysInterface->GetOption("DisableMenuTimers", 0)) {
        m_bComplete = DoStateAction(m_eState, false);
        if (m_bComplete) {
            SysInput::instance->IsDialogAllowed(true);
            return;
        }
        m_fStateElapsedTime = 0.0f;
        m_iFrameCount = 0;
        do {
            m_eState = m_aStateStatus[m_eState].eNextState;
        } while (m_aStateStatus[m_eState].sMessage.empty() && m_eState != ENUM_OF_STATES);
        if (m_eState == ECOMPLETE)
            SysInput::instance->IsDialogAllowed(true);
        if (m_eState == ENUM_OF_STATES) {
            SysInput::instance->IsDialogAllowed(true);
            Complete();
        }
    }
}

// 0x003d1f7c: ZLoadSaveStateMachine::Complete (220 bytes)
void ZLoadSaveStateMachine::Complete() {
    if (!m_sWindow.empty()) {
        RollBackIfOnStack(m_sWindow.c_str(), m_bPushWindowOnStack, false);
        return;
    }
    if (!m_sScene.empty()) {
        if (!m_sReplayScene.empty() && GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore) {
            GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
            m_sScene = m_sReplayScene;
        }
        LoadNextScene(m_sScene.c_str());
        return;
    }
    CloseWindow(false);
}

// 0x003d2058: ZLoadSaveStateMachine::readParams (192 bytes)
void ZLoadSaveStateMachine::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadText(m_sWindow, "Window", atts);
    ReadText(m_sScene, "Scene", atts);
    ReadText(m_sReplayScene, "ReplayScene", atts);
    ReadText(m_aStateStatus[0].sMessage, "CheckMessage", atts);
    ReadText(m_aStateStatus[1].sMessage, "ActionMessage", atts);
    ReadText(m_aStateStatus[2].sMessage, "CompleteMessage", atts);
    ReadBool(m_bPushWindowOnStack, atts, "PushOnStack", false);
}

// 0x003d2118: ZLoadSaveStateMachine::Invalidate (8 bytes)
void ZLoadSaveStateMachine::Invalidate() {}

// 0x003d2120: ZEnumerateProfiles::InitCheck (148 bytes)
void ZEnumerateProfiles::InitCheck() {
    m_iStatus = m_pSaveInterface->GetStatus();
    if (m_pSaveInterface->CheckSaveDevice())
        return;
    m_iStatus = m_pSaveInterface->DoSaveDeviceCheck();
    if (HandleStatus(m_iStatus))
        return;
    Complete();
}

// 0x003d21b4: ZEnumerateProfiles::DoStateAction (96 bytes)
bool ZEnumerateProfiles::DoStateAction(EState eState, bool bInit) {
    if (eState == ESTATUS_CHECK) {
        if (bInit) {
            m_iStatus = m_pSaveInterface->DoSaveDeviceCheck();
        } else {
            return HandleStatus(m_iStatus);
        }
    }
    return false;
}

// 0x003d2214: ZEnumerateProfiles::HandleStatus (112 bytes)
bool ZEnumerateProfiles::HandleStatus(int iStatus) {
    switch (iStatus) {
    case IHM3SaveInterface::MEMCARD_UNFORMATTED:
        OpenWindow(m_sMCUnformattedMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::LOAD_ERROR:
        OpenWindow(m_sLoadErrorMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::NO_SAVE_DATA_PRESENT:
        OpenWindow(m_sNoSaveDataMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::MEMCARD_NONE:
    case IHM3SaveInterface::MEMCARD_WRONG_TYPE:
        OpenWindow(m_sMCNotAvailableMenu.c_str(), true, false);
        return true;
    }
    return false;
}

// 0x003d2284: ZEnumerateProfiles::readParams (128 bytes)
void ZEnumerateProfiles::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sMCNotAvailableMenu, "MCNotAvailableMenu", atts);
    ReadText(m_sMCUnformattedMenu, "MCUnformattedMenu", atts);
    ReadText(m_sNoSaveDataMenu, "NoSaveDataMenu", atts);
    ReadText(m_sLoadErrorMenu, "LoadErrorMenu", atts);
}

// 0x003d2304: ZSaveProfile::ZSaveProfile (60 bytes)
ZSaveProfile::ZSaveProfile() : m_bNewProfile(false) {}

// 0x003d2340: ZSaveProfile::DoStateAction (152 bytes)
bool ZSaveProfile::DoStateAction(EState eState, bool bInit) {
    if (eState == EACTION) {
        if (bInit) {
            if (m_bNewProfile) {
                m_iStatus = m_pSaveInterface->CreateNewProfile(false);
            } else {
                m_iStatus = m_pSaveInterface->SaveProfile(false);
            }
        } else if (m_iStatus == IHM3SaveInterface::SAVE_ERROR) {
            OpenWindow(m_sSaveErrorMenu.c_str(), true, false);
            return true;
        }
    }
    return false;
}

// 0x003d23d8: ZSaveProfile::readParams (92 bytes)
void ZSaveProfile::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sSaveErrorMenu, "SaveErrorMenu", atts);
    ReadBool(m_bNewProfile, atts, "NewProfile", false);
}

// 0x003d2434: ZNewProfileCheck::ZNewProfileCheck (96 bytes)
ZNewProfileCheck::ZNewProfileCheck() {}

// 0x003d2494: ZNewProfileCheck::InitCheck (172 bytes)
void ZNewProfileCheck::InitCheck() {
    m_iStatus = m_pSaveInterface->GetStatus();
    if (HandleStatus(m_iStatus))
        return;
    if (m_pSaveInterface->CheckSaveDevice())
        return;
    m_iStatus = m_pSaveInterface->CreateNewProfile(true);
    if (HandleStatus(m_iStatus))
        return;
    Complete();
}

// 0x003d2540: ZNewProfileCheck::DoStateAction (116 bytes)
bool ZNewProfileCheck::DoStateAction(EState eState, bool bInit) {
    if (eState == ESTATUS_CHECK) {
        if (bInit) {
            m_pSaveInterface->DoSaveDeviceCheck();
            m_iStatus = m_pSaveInterface->CreateNewProfile(true);
        } else {
            return HandleStatus(m_iStatus);
        }
    }
    return false;
}

// 0x003d25b4: ZNewProfileCheck::HandleStatus (120 bytes)
bool ZNewProfileCheck::HandleStatus(int iStatus) {
    switch (iStatus) {
    case IHM3SaveInterface::MEMCARD_UNFORMATTED:
        OpenWindow(m_sMCUnformmattedMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::PROFILE_EXIST:
        OpenWindow(m_sProfileExistsMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::NO_AVAILABLE_PROFILES:
        OpenWindow(m_sNoAvailableProfilesMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::MEMCARD_NONE:
        OpenWindow(m_sMCNotAvailableMenu.c_str(), true, false);
        return true;
    case IHM3SaveInterface::INSUFFICIENT_SPACE:
        OpenWindow(m_sInsufficientSpaceMenu.c_str(), true, false);
        return true;
    }
    return false;
}

// 0x003d262c: ZNewProfileCheck::SaveDeviceUpdate (84 bytes)
void ZNewProfileCheck::SaveDeviceUpdate() {
    if (m_iStatus == IHM3SaveInterface::MEMCARD_NONE)
        return;
    int iStatus = m_pSaveInterface->GetStatus();
    if (iStatus == IHM3SaveInterface::MEMCARD_NONE)
        m_iStatus = iStatus;
}

// 0x003d2680: ZNewProfileCheck::readParams (168 bytes)
void ZNewProfileCheck::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sMCUnformmattedMenu, "MCUnformattedMenu", atts);
    ReadText(m_sMCNotAvailableMenu, "MCNotAvailableMenu", atts);
    ReadText(m_sInsufficientSpaceMenu, "MCInsufficientSpaceMenu", atts);
    ReadText(m_sProfileExistsMenu, "ProfileExistsMenu", atts);
    ReadText(m_sSaveErrorMenu, "SaveErrorMenu", atts);
    ReadText(m_sNoAvailableProfilesMenu, "NoAvailableProfilesMenu", atts);
}

// 0x003d2728: ZDeleteProfile::DoStateAction (152 bytes)
bool ZDeleteProfile::DoStateAction(EState eState, bool bInit) {
    if (eState == EACTION) {
        if (bInit) {
            m_iStatus = m_pSaveInterface->DeleteProfile(false);
            GetHM3GameData()->GetLevelLinking()->Init(0, "", true);
        } else if (m_iStatus == IHM3SaveInterface::DELETE_ERROR) {
            OpenWindow(m_sDeleteErrorMenu.c_str(), true, false);
            return true;
        }
    }
    return false;
}

// 0x003d27c0: ZDeleteProfile::readParams (68 bytes)
void ZDeleteProfile::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sDeleteErrorMenu, "DeleteErrorMenu", atts);
}

// 0x003d2804: ZLoadProfile::DoStateAction (176 bytes)
bool ZLoadProfile::DoStateAction(EState eState, bool bInit) {
    if (eState == EACTION) {
        if (bInit) {
            m_iStatus = m_pSaveInterface->LoadProfile(false);
        } else {
            switch (m_iStatus) {
            case IHM3SaveInterface::CORRUPTED_DATA:
                if (!m_sCorruptDataMenu.empty()) {
                    OpenWindow(m_sCorruptDataMenu.c_str(), true, false);
                    return true;
                }
            case IHM3SaveInterface::LOAD_ERROR:
            case IHM3SaveInterface::MISSING_FILE:
                OpenWindow(m_sLoadErrorMenu.c_str(), true, false);
                return true;
            }
        }
    }
    return false;
}

// 0x003d28b4: ZLoadProfile::readParams (88 bytes)
void ZLoadProfile::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sLoadErrorMenu, "LoadErrorMenu", atts);
    ReadText(m_sCorruptDataMenu, "CorruptDataMenu", atts);
}

// 0x003d290c: ZLoadProfile::Complete (264 bytes)
void ZLoadProfile::Complete() {
    GetHM3GameData()->GetLevelLinking()->ReassignButtons();
    GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->LoadOptions();
    REF rMonitor = CComRead(g_pEngineData->GetSceneCom(), "rLoadProfileMonitor");
    if (rMonitor) {
        ZGEOM *pGeom = ref_cast<ZGEOM>(rMonitor);
        if (pGeom)
            pGeom->SendCommand(g_pEngineData->RegisterZMsg("ProfileLoaded", 0, 0, 0), 0, 0);
    }
    GetHM3GameData()->GetLevelLinking()->WriteGlobals();
    OpenWindow(m_sWindow.c_str(), true, false);
}

static bool s_bProfileCreated = false;

// 0x003d2a14: ZGUISaveGame::DoStateAction (248 bytes)
bool ZGUISaveGame::DoStateAction(EState eState, bool bInit) {
    if (eState == EACTION) {
        if (bInit) {
            if (g_pSysInterface->GetOption("CreateDefaultProfile", 0) && !s_bProfileCreated) {
                s_bProfileCreated = true;
                sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
                m_pSaveInterface->DoSaveDeviceCheck();
                m_pSaveInterface->CreateNewProfile(true);
                pProfileHeader->lSaveID = 2;
                m_pSaveInterface->CreateNewProfile(false);
            }
            m_iStatus = m_pSaveInterface->SaveGame(false);
        } else if (m_iStatus != IHM3SaveInterface::SUCCESS) {
            OpenWindow(m_sSaveErrorMenu.c_str(), true, false);
        }
    }
    return false;
}

// 0x003d2b0c: ZGUISaveGame::Complete (56 bytes)
void ZGUISaveGame::Complete() {
    m_pSaveInterface->IncNumOfSaves();
    ZLoadSaveStateMachine::Complete();
}

// 0x003d2b44: ZGUISaveGame::readParams (68 bytes)
void ZGUISaveGame::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sSaveErrorMenu, "SaveErrorMenu", atts);
}

// 0x003d2b88: ZSaveCheck::ZSaveCheck (88 bytes)
ZSaveCheck::ZSaveCheck() : m_bEnumerateGames(true) {}

// 0x003d2be0: ZSaveCheck::InitCheck (264 bytes)
void ZSaveCheck::InitCheck() {
    m_iStatus = m_pSaveInterface->GetStatus();
    if (m_iStatus == IHM3SaveInterface::MEMCARD_NONE) {
        OpenWindow(m_sMCNotAvailableMenu.c_str(), m_bPushWindowOnStack, false);
        return;
    }
    if (!m_pSaveInterface->ProfileOnSaveDevice()) {
        OpenWindow(m_sCreateNewProfileMenu.c_str(), true, false);
        return;
    }
    if (m_pSaveInterface->SaveDeviceChangeSinceLastSave())
        return;
    if (!m_pSaveInterface->GetProfileInfo(
            GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->sProfileName)
        && !g_pSysInterface->GetOption("CreateDefaultProfile", 0)) {
        OpenWindow(m_sCreateNewProfileMenu.c_str(), true, false);
        return;
    }
    if (m_iStatus != IHM3SaveInterface::MEMCARD_UNFORMATTED) {
        Complete();
        return;
    }
    OpenWindow(m_sCreateNewProfileMenu.c_str(), true, false);
}

// 0x003d2ce8: ZSaveCheck::DoStateAction (216 bytes)
bool ZSaveCheck::DoStateAction(EState eState, bool bInit) {
    if (eState != ESTATUS_CHECK)
        return false;
    if (bInit) {
        m_iStatus = m_pSaveInterface->DoSaveDeviceCheck();
        if (m_iStatus != IHM3SaveInterface::NO_SAVE_DATA_PRESENT && m_iStatus != IHM3SaveInterface::MEMCARD_NONE) {
            m_iStatus = m_pSaveInterface->CreateNewProfile(true);
            if (m_iStatus == IHM3SaveInterface::PROFILE_EXIST && m_bEnumerateGames)
                m_pSaveInterface->EnumerateGames(false);
        }
        return false;
    }
    switch (m_iStatus) {
    case IHM3SaveInterface::MEMCARD_NONE:
        OpenWindow(m_sMCNotAvailableMenu.c_str(), true, false);
        break;
    case IHM3SaveInterface::PROFILE_EXIST:
        OpenWindow(m_sOverwriteSaveDataMenu.c_str(), true, false);
        break;
    default:
        OpenWindow(m_sWriteSaveDataMenu.c_str(), true, false);
        break;
    }
    return true;
}

// 0x003d2dc0: ZSaveCheck::readParams (152 bytes)
void ZSaveCheck::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sMCNotAvailableMenu, "MCNotAvailableMenu", atts);
    ReadText(m_sWriteSaveDataMenu, "WriteSaveDataMenu", atts);
    ReadText(m_sOverwriteSaveDataMenu, "OverwriteSaveDataMenu", atts);
    ReadText(m_sCreateNewProfileMenu, "CreateNewProfileMenu", atts);
    ReadBool(m_bEnumerateGames, atts, "EnumerateSaveGames", false);
}

// 0x003d2e58: ZGUILoadGame::DoStateAction (92 bytes)
bool ZGUILoadGame::DoStateAction(EState eState, bool bInit) {
    switch (eState) {
    case ESTATUS_CHECK:
        m_pSaveInterface->LoadGame(true);
        break;
    case EACTION:
        m_pSaveInterface->LoadGame(false);
        break;
    default:
        return false;
    }
    return false;
}

// 0x003d2eb4: ZLoadGameCheck::InitCheck (180 bytes)
void ZLoadGameCheck::InitCheck() {
    if (g_pSysInterface->GetOption("DisableSaveGameFilter", 0))
        return;
    m_pSaveInterface->GetStatus();
    if (m_pSaveInterface->CheckSaveDevice())
        return;
    m_iStatus = m_pSaveInterface->DoSaveDeviceCheck();
    if (HandleStatus(m_iStatus))
        return;
    Complete();
}

// 0x003d2f68: ZLoadGameCheck::DoStateAction (140 bytes)
bool ZLoadGameCheck::DoStateAction(EState eState, bool bInit) {
    if (eState == ESTATUS_CHECK) {
        if (bInit) {
            m_iStatus = m_pSaveInterface->DoSaveDeviceCheck();
        } else {
            bool bHandled = HandleStatus(m_iStatus);
            if (!bHandled) {
                m_pSaveInterface->EnumerateGames(false);
            }
            return bHandled;
        }
    }
    return false;
}

// 0x003d2ff4: ZLoadGameCheck::HandleStatus (292 bytes)
bool ZLoadGameCheck::HandleStatus(int iStatus) {
    if (iStatus == IHM3SaveInterface::MEMCARD_NONE) {
        OpenWindow(m_sMCNotAvailableMenu.c_str(), true, false);
        return true;
    }
    if (iStatus == IHM3SaveInterface::MEMCARD_UNFORMATTED) {
        OpenWindow(m_sMCUnformattedMenu.c_str(), true, false);
        return true;
    }
    if (iStatus == IHM3SaveInterface::NO_SAVE_DATA_PRESENT) {
        OpenWindow(m_sNoSaveDataPresetMenu.c_str(), true, false);
        return true;
    }
    const char *pszProfileName = GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->sProfileName;
    const ENUMERATED_PROFILES *pProfiles = m_pSaveInterface->GetEnumeratedProfiles();
    for (unsigned int i = 0; i < pProfiles->size(); i++) {
        const SProfileInfo &profile = (*pProfiles)[i];
        if (!strcmp(profile.sProfileName.c_str(), pszProfileName)) {
            if (profile.bCorrupt) {
                OpenWindow(m_sDataCorruptMenu.c_str(), true, false);
                return true;
            }
            return false;
        }
    }
    OpenWindow(m_sNoProfileMenu.c_str(), true, false);
    return true;
}

// 0x003d3118: ZLoadGameCheck::readParams (148 bytes)
void ZLoadGameCheck::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sMCNotAvailableMenu, "MCNotAvailableMenu", atts);
    ReadText(m_sNoProfileMenu, "NoProfileMenu", atts);
    ReadText(m_sMCUnformattedMenu, "MCUnformattedMenu", atts);
    ReadText(m_sDataCorruptMenu, "DataCorruptMenu", atts);
    ReadText(m_sNoSaveDataPresetMenu, "NoSaveDataPresetMenu", atts);
}

// 0x003d31ac: ZFormatMC::ZFormatMC (68 bytes)
ZFormatMC::ZFormatMC() : m_bSuccess(false) {}

// 0x003d31f0: ZFormatMC::DoStateAction (156 bytes)
bool ZFormatMC::DoStateAction(EState eState, bool bInit) {
    if (eState == EACTION) {
        if (bInit) {
            m_bSuccess = m_pSaveInterface->Format(true) == IHM3SaveInterface::SUCCESS && m_pSaveInterface->Format(false) == IHM3SaveInterface::SUCCESS;
        } else {
            if (m_bSuccess)
                OpenWindow(m_sFormatSuccessMenu.c_str(), false, false);
            else
                OpenWindow(m_sFormatFailureMenu.c_str(), false, false);
            return true;
        }
    }
    return false;
}

// 0x003d328c: ZFormatMC::readParams (88 bytes)
void ZFormatMC::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadSaveStateMachine::readParams(atts, pMenuElements);
    ReadText(m_sFormatSuccessMenu, "FormatSuccessMenu", atts);
    ReadText(m_sFormatFailureMenu, "FormatFailureMenu", atts);
}

// 0x003d32e4: RemoveSpaceFromBack (136 bytes)
void RemoveSpaceFromBack(zstring &sString) {
    const char *pszString = sString.c_str();
    const char *pszLastChar = 0;
    UTC4CHAR uCurrentChar;
    while ((uCurrentChar = GetNextUTC4Char(pszString)) != 0) {
        if (uCurrentChar != ' ')
            pszLastChar = pszString;
    }
    int iNumOfChars = pszLastChar - sString.c_str();
    zstring sTemp(sString.c_str(), iNumOfChars);
    sString = sTemp;
}

// 0x003d336c: ZEnterProfileName::Click (212 bytes)
void ZEnterProfileName::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT && m_bGotReturn) {
        Done();
        if (strlen(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->sProfileName) == 0) {
            OpenWindow(m_sEmptyProfileNameMenu.c_str(), true, false);
            Action::instance->DisableInputTimer(0.3f);
        } else {
            OpenWindow(m_sCreateProfileMenu.c_str(), true, false);
        }
    } else {
        ZGUIEdit::Click(eEvent, iSubCommand, pGUI);
    }
    m_bGotReturn = eEvent == eReturn;
}

// 0x003d3440: ZEnterProfileName::ZEnterProfileName (68 bytes)
ZEnterProfileName::ZEnterProfileName() : m_bGotReturn(false) {}

// 0x003d3484: ZEnterProfileName::Update (44 bytes)
void ZEnterProfileName::Update(bool bPushed) {
    ZGUIEdit::Update(bPushed);
    m_bGotReturn = false;
}

// 0x003d34b0: ZEnterProfileName::readParams (88 bytes)
void ZEnterProfileName::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIEdit::readParams(atts, pMenuElements);
    ReadText(m_sCreateProfileMenu, "CreateProfileMenu", atts);
    ReadText(m_sEmptyProfileNameMenu, "EmptyProfileNameMenu", atts);
}

// 0x003d3508: ZEnterProfileName::Done (232 bytes)
void ZEnterProfileName::Done() {
    if (GetText().size() != 0) {
        zstring sName = GetText();
        char szProfileName[256];
        RemoveSpaceFromBack(sName);
        zstring::CStrToUTF8(szProfileName, sName.c_str(), sizeof(szProfileName));
        GetHM3GameData()->GetLevelLinking()->Init(0, szProfileName, true);
    }
}

// 0x003d35f0: ZEnterProfileNameConsole::ZEnterProfileNameConsole (72 bytes)
ZEnterProfileNameConsole::ZEnterProfileNameConsole() : m_bPushOnStack(true) {}

// 0x003d3638: ZEnterProfileNameConsole::Done (308 bytes)
void ZEnterProfileNameConsole::Done(ZXMLGUISystem *pGUI) {
    if (GetText().size() != 0) {
        zstring sName = GetText();
        RemoveSpaceFromBack(sName);
        GetHM3GameData()->GetLevelLinking()->Init(0, sName.c_str(), true);
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->ResetProfileOnSaveDevice();
        pGUI->OpenWindow(m_sNextMenu.c_str(), m_bPushOnStack, false);
    } else {
        pGUI->OpenWindow(m_sEmptyProfileNameMenu.c_str(), m_bPushOnStack, false);
    }
}

// 0x003d376c: ZEnterProfileNameConsole::readParams (112 bytes)
void ZEnterProfileNameConsole::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIVirtualKeyboard::readParams(atts, pMenuElements);
    ReadText(m_sNextMenu, "NextMenu", atts);
    ReadText(m_sEmptyProfileNameMenu, "EmptyProfileNameMenu", atts);
    ReadBool(m_bPushOnStack, atts, "PushOnStack", false);
}

// 0x003d37dc: ZCreateProfile::Click (264 bytes)
void ZCreateProfile::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        if (strlen(GetHM3GameData()->GetLevelLinking()->GetProfileHeader()->sProfileName) == 0) {
            OpenWindow(m_sEmptyProfileNameMenu.c_str(), true, false);
            return;
        }
        ZLevelLinking *pLinking = GetHM3GameData()->GetLevelLinking();
        zstring sName = pLinking->GetProfileHeader()->sProfileName;
        RemoveSpaceFromBack(sName);
        char szProfileName[256];
        zstring::CStrToUTF8(szProfileName, sName.c_str(), sizeof(szProfileName));
        pLinking->Init(0, szProfileName, true);
        OpenWindow(m_sWindow.c_str(), true, false);
    }
}

// 0x003d38e4: ZCreateProfile::readParams (88 bytes)
void ZCreateProfile::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadText(m_sWindow, "Window", atts);
    ReadText(m_sEmptyProfileNameMenu, "EmptyProfileNameMenu", atts);
}

// 0x003d393c: ZBootCheck::ZBootCheck (80 bytes)
ZBootCheck::ZBootCheck() : m_iStatus(-1) {}

// 0x003d398c: ZBootCheck::readParams (108 bytes)
void ZBootCheck::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadText(m_sNoMCMessage, "NoMCMessage", atts);
    ReadText(m_sInsufficientSpaceMessage, "InsufficientSpaceMessage", atts);
    ReadText(m_sNextWindow, "NextWindow", atts);
}

// 0x003d39f8: ZBootCheck::Update (284 bytes)
OBM_FN void ZBootCheck::Update(bool bPushed) {
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (!pSaveInterface)
        return;
    int iStatus = pSaveInterface->BootCheck();
    if (!iStatus) {
        OpenWindow(m_sNextWindow.c_str(), false, false);
        return;
    }
    if (iStatus == m_iStatus)
        return;
    m_iStatus = iStatus;
    zstring *psMessage;
    switch (iStatus) {
    case IHM3SaveInterface::MEMCARD_NONE:
    case IHM3SaveInterface::MEMCARD_WRONG_TYPE:
        psMessage = &m_sNoMCMessage;
        break;
    case IHM3SaveInterface::INSUFFICIENT_SPACE:
        psMessage = &m_sInsufficientSpaceMessage;
        break;
    }
    zstring sMessage;
    sMessage.format(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", psMessage->c_str()), pSaveInterface->GetSaveGameSize());
    m_pWinGroupText->SetText(sMessage.c_str());
}

// 0x003d3b14: ZBootCheck2::DoStateAction (188 bytes)
OBM_FN bool ZBootCheck2::DoStateAction(EState eState, bool bInit) {
    if (eState == ESTATUS_CHECK) {
        if (bInit) {
            m_iStatus = m_pSaveInterface->BootCheck();
        } else {
            switch (m_iStatus) {
            case IHM3SaveInterface::SUCCESS:
                OpenWindow("TVSettings", true, false);
                break;
            case IHM3SaveInterface::MEMCARD_UNFORMATTED:
                OpenWindow("UnformattedMCMenu", true, false);
                break;
            case IHM3SaveInterface::MEMCARD_NONE:
            case IHM3SaveInterface::MEMCARD_WRONG_TYPE:
                OpenWindow("NoMemoryCardMenu", true, false);
                break;
            case IHM3SaveInterface::INSUFFICIENT_SPACE:
                OpenWindow("InsufficiantSpaceMenu", true, false);
                break;
            }
            return true;
        }
    }
    return false;
}

// 0x003d3bd0: ZOnMCChange::ZOnMCChange (56 bytes)
ZOnMCChange::ZOnMCChange() : m_bOnRemoval(false) {}

// 0x003d3c08: ZOnMCChange::Setup (120 bytes)
ZGUIElementLink ZOnMCChange::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    return IGUIElement::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003d3c80: ZOnMCChange::Update (196 bytes)
void ZOnMCChange::Update(bool bPushed) {
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (!pSaveInterface)
        return;
    bool bOpenWindow;
    if (m_bOnRemoval) {
        bOpenWindow = pSaveInterface->GetStatus() == IHM3SaveInterface::MEMCARD_NONE;
    } else {
        bOpenWindow = pSaveInterface->GetStatus() != IHM3SaveInterface::MEMCARD_NONE;
    }
    if (!bOpenWindow)
        return;
    Execute();
    SysInput::instance->ResetTables(true);
    Action::instance->DisableInputTimer(0.3f);
}

// 0x003d3d44: ZOnMCChange::readParams (92 bytes)
void ZOnMCChange::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadBool(m_bOnRemoval, atts, "OnRemoval", false);
    ReadText(m_sRecheckMenu, "RecheckMenu", atts);
}

// 0x003d3da0: ZOnMCChange::Invalidate (152 bytes)
void ZOnMCChange::Invalidate() {
    if (m_sRecheckMenu.empty())
        return;
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (pSaveInterface->GetStatus() == IHM3SaveInterface::MEMCARD_NONE)
        return;
    if (!pSaveInterface->CheckSaveDevice())
        return;
    OpenWindow(m_sRecheckMenu.c_str(), true, false);
}

// 0x003d3e38: ZResetMCChange::Click (124 bytes)
void ZResetMCChange::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->ResetSaveDeviceChangeSinceLastSave();
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003d3eb4: ZForceDeviceCheck::Click (124 bytes)
void ZForceDeviceCheck::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->ForceCheckSaveDevice();
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x0046bbd8: ZEnterProfileNameConsole::~ZEnterProfileNameConsole (96 bytes)
ZEnterProfileNameConsole::~ZEnterProfileNameConsole() {}

// 0x0046bc38: ZEnterProfileNameConsole::~ZEnterProfileNameConsole (100 bytes)

// 0x0046bc9c: ZLoadSaveStateMachine::InitCheck (8 bytes)
void ZLoadSaveStateMachine::InitCheck() {}

// 0x0046bca4: ZLoadSaveStateMachine::SaveDeviceUpdate (8 bytes)
void ZLoadSaveStateMachine::SaveDeviceUpdate() {}

