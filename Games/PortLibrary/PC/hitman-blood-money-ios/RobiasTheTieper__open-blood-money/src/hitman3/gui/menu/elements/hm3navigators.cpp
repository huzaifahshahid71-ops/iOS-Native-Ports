#include "hitman3/gui/menu/elements/hm3navigators.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinput.h"
#include "engine/system/actions_new.h"
#include "hitman3/gui/gui.h"
#include "hitman3/gui/osdsound.h"
#include "engine/audio/soundengine/sound.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/notoriety.h"
#include "hitman3/levelcontrol/money.h"
#include "engine/zwindows/zpanel.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/gui/hm3savebase.h"
#include "hitman3/levelcontrol/rating.h"
#include "libpad.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

extern "C" void LoadExecPS2(const char *pszFileName, int argc, char **argv);
extern "C" void sceSifInitRpc(int iMode);
extern "C" void sceSifExitCmd();

// 0x003bd074: ZNavigatorGeneric::readParams (68 bytes)
void ZNavigatorGeneric::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadText(m_sID, "ID", atts);
}

// 0x003bd0b8: ZNavigatorGeneric::Click (8 bytes)
void ZNavigatorGeneric::Click(eZWUserEvents eEvent, int iSubCommand, ZXMLGUISystem *pGUI) {}

// 0x003bd0c0: ZQuitLevel::Click (136 bytes)
void ZQuitLevel::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        GetHM3GameData()->GetLevelLinking()->ClearSuitcase();
        ZLoadScene::Click(eEvent, iSubCommand, pGUI);
    }
}

// 0x003bd148: ZEnterGame::Click (180 bytes)
void ZEnterGame::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        if (strlen(pLevelLinking->GetProfileHeader()->sProfileName) == 0) {
            OpenWindow(m_sRequiresProfileMenu.c_str(), true, false);
        } else {
            ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
        }
    }
}

// 0x003bd1fc: ZEnterGame::readParams (68 bytes)
void ZEnterGame::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadText(m_sRequiresProfileMenu, "RequiresProfileMenu", atts);
}

// 0x003bd240: ZGuiVoiceIndicator::Setup (120 bytes)
ZGUIElementLink ZGuiVoiceIndicator::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_uiBarWidth = static_cast<uint16>(m_v2Size[0]);
    m_v2Size[0] = 0.0f;
    return ZXMLFrame::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003bd2b8: ZGuiVoiceIndicator::Update (12 bytes)
void ZGuiVoiceIndicator::Update(bool) {
    ZDebugBreak();
}

// 0x003bd2c4: ZGuiVoiceIndicator::ReleaseResources (36 bytes)
void ZGuiVoiceIndicator::ReleaseResources(ZResourceManager *pResourceManager) {
    m_v2Size[0] = m_uiBarWidth;
    ZXMLFrame::ReleaseResources(pResourceManager);
}

// 0x003bd2e8: ZGuiNoterietyIndicator::Setup (340 bytes)
ZGUIElementLink ZGuiNoterietyIndicator::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    CalcValue();
    if (GetHM3GameData()->GetLevelLinking()->GetNotoriety() == 0) {
        ZGUIElementLink link = ZXMLFrame::Setup(v2Pos, pResourceManager, pParent);
        if (m_pFrame) {
            m_pFrame->Hide(true);
        }
        return link;
    }
    return ZXMLFrame::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003bd43c: ZGuiNoterietyIndicator::CalcValue (272 bytes)
void ZGuiNoterietyIndicator::CalcValue() {
    float fNotoriety = static_cast<float>(GetHM3GameData()->GetLevelLinking()->GetNotoriety()) * 0.01f;
    if (fNotoriety == 0.0f) {
        if (m_pFrame) {
            m_pFrame->Hide(true);
        }
    } else {
        m_v2Size[0] = static_cast<float>(static_cast<int32>(fNotoriety * 87.0f));
        if (m_pFrame) {
            m_pFrame->Hide(false);
            m_pFrame->SetSize(static_cast<int32>(m_v2Size[0]), static_cast<int32>(m_v2Size[1]));
        }
    }
}

// 0x003bd54c: ZGuiNoterietyIndicator::CalcNoterietyIndicator (272 bytes)
void ZGuiNoterietyIndicator::CalcNoterietyIndicator(bool bBribeCivi, bool bBribePolice, bool bBribeNew) {
    ZLevelLinking *pLevelLink = GetHM3GameData()->GetLevelLinking();
    uint32 org = pLevelLink->GetNotoriety();
    if (bBribeCivi) {
        pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iBribeInnocent);
    }
    if (bBribePolice) {
        pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iBribePolice);
    }
    if (bBribeNew) {
        pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iNewIdentity);
    }
    ZTextBlock *pNotorietyValue = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("NotorietyValue"));
    if (pNotorietyValue) {
        pNotorietyValue->SetText();
    }
    CalcValue();
    pLevelLink->SetNotoriety(org);
}

// 0x003bd65c: UpdateIndicator (268 bytes)
void UpdateIndicator() {
    ZGuiToggleBribesCivi *pCivi = static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"));
    ZGuiToggleBribesPolice *pPolice = static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"));
    ZGuiToggleBribesIdentity *pNew = static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"));
    bool bCivi = pCivi->IsActive() && pCivi->GetOptionValue();
    bool bPolice = pPolice->IsActive() && pPolice->GetOptionValue();
    bool bNew = pNew->GetOptionValue();
    static_cast<ZGuiNoterietyIndicator *>(g_pGameData->GetMenuElements()->GetGUIElement("NoterietyIndicator"))->CalcNoterietyIndicator(bCivi, bPolice, bNew);
}

// 0x003bd768: ZGuiToggleBribesCivi::Setup (136 bytes)
ZGUIElementLink ZGuiToggleBribesCivi::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_bOwnSetup = true;
    ZGUIElementLink link = ZGUIToggle::Setup(v2Pos, pResourceManager, pParent);
    m_bFirstUpdate = true;
    m_bOwnSetup = false;
    return link;
}

// 0x003bd7f0: ZGuiToggleBribesCivi::Update (60 bytes)
void ZGuiToggleBribesCivi::Update(bool) {
    if (m_bFirstUpdate) {
        OptionChanged();
        m_bFirstUpdate = false;
    }
}

// 0x003bd82c: ZGuiToggleBribesCivi::OptionChanged (252 bytes)
void ZGuiToggleBribesCivi::OptionChanged() {
    if (m_bOwnSetup) {
        return;
    }
    ZGUIToggle::OptionChanged();
    if (GetOptionValue()) {
        static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"))->SetActive(false);
        static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"))->SetActive(false);
    } else {
        static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"))->SetActive(true);
        static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"))->SetActive(true);
    }
    UpdateIndicator();
}

// 0x003bd928: ZGuiToggleBribesCivi::FocusUpdate (316 bytes)
void ZGuiToggleBribesCivi::FocusUpdate() {
    ZTextBlock *pTitle = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoTitle"));
    ZTextBlock *pText = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoText"));
    pTitle->SetText("Another/txtBribeCiviTitle");
    pText->SetText("Another/txtBribeCiviText");
}

// 0x003bda64: ZGuiToggleBribesCivi::Click (36 bytes)
void ZGuiToggleBribesCivi::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT2) {
        SelectUp();
    }
}

// 0x003bda88: ZGuiToggleBribesCivi::SetActive (104 bytes)
void ZGuiToggleBribesCivi::SetActive(bool bActive) {
    ChangeColorSet(g_pGameData->m_pMenuElements->GetColorSet(bActive ? "CheckEnabled" : "CheckDisabled"));
    ZToggle::SetActive(bActive);
}

// 0x003bdaf0: ZGuiToggleBribesPolice::Setup (136 bytes)
ZGUIElementLink ZGuiToggleBribesPolice::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_bOwnSetup = true;
    ZGUIElementLink link = ZGUIToggle::Setup(v2Pos, pResourceManager, pParent);
    m_bFirstUpdate = true;
    m_bOwnSetup = false;
    return link;
}

// 0x003bdb78: ZGuiToggleBribesPolice::Update (60 bytes)
void ZGuiToggleBribesPolice::Update(bool) {
    if (m_bFirstUpdate) {
        OptionChanged();
        m_bFirstUpdate = false;
    }
}

// 0x003bdbb4: ZGuiToggleBribesPolice::OptionChanged (252 bytes)
void ZGuiToggleBribesPolice::OptionChanged() {
    if (m_bOwnSetup) {
        return;
    }
    ZGUIToggle::OptionChanged();
    if (GetOptionValue()) {
        static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"))->SetActive(false);
        static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"))->SetActive(false);
    } else {
        static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"))->SetActive(true);
        static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"))->SetActive(true);
    }
    UpdateIndicator();
}

// 0x003bdcb0: ZGuiToggleBribesPolice::FocusUpdate (332 bytes)
void ZGuiToggleBribesPolice::FocusUpdate() {
    ZTextBlock *pTitle = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoTitle"));
    ZTextBlock *pText = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoText"));
    pTitle->SetText("Another/txtBribePoliceTitle");
    pText->SetText("Another/txtBribePoliceText");
}

// 0x003bddfc: ZGuiToggleBribesPolice::Click (36 bytes)
void ZGuiToggleBribesPolice::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT2) {
        SelectUp();
    }
}

// 0x003bde20: ZGuiToggleBribesPolice::SetActive (104 bytes)
void ZGuiToggleBribesPolice::SetActive(bool bActive) {
    ChangeColorSet(g_pGameData->m_pMenuElements->GetColorSet(bActive ? "CheckEnabled" : "CheckDisabled"));
    ZToggle::SetActive(bActive);
}

// 0x003bde88: ZGuiToggleBribesIdentity::Setup (136 bytes)
ZGUIElementLink ZGuiToggleBribesIdentity::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_bOwnSetup = true;
    ZGUIElementLink link = ZGUIToggle::Setup(v2Pos, pResourceManager, pParent);
    m_bFirstUpdate = true;
    m_bOwnSetup = false;
    return link;
}

// 0x003bdf10: ZGuiToggleBribesIdentity::Update (60 bytes)
void ZGuiToggleBribesIdentity::Update(bool) {
    if (m_bFirstUpdate) {
        OptionChanged();
        m_bFirstUpdate = false;
    }
}

// 0x003bdf4c: ZGuiToggleBribesIdentity::FocusUpdate (332 bytes)
void ZGuiToggleBribesIdentity::FocusUpdate() {
    ZTextBlock *pTitle = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoTitle"));
    ZTextBlock *pText = static_cast<ZTextBlock *>(g_pGameData->GetMenuElements()->GetGUIElement("BribeInfoText"));
    pTitle->SetText("Another/txtBribeIdentityTitle");
    pText->SetText("Another/txtBribeIdentityText");
}

// 0x003be098: ZGuiToggleBribesIdentity::Click (36 bytes)
void ZGuiToggleBribesIdentity::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT2) {
        SelectUp();
    }
}

// 0x003be0bc: ZGuiToggleBribesIdentity::SetActive (104 bytes)
void ZGuiToggleBribesIdentity::SetActive(bool bActive) {
    ChangeColorSet(g_pGameData->m_pMenuElements->GetColorSet(bActive ? "CheckEnabled" : "CheckDisabled"));
    ZToggle::SetActive(bActive);
}

// 0x003be124: ZGuiToggleBribesIdentity::OptionChanged (252 bytes)
void ZGuiToggleBribesIdentity::OptionChanged() {
    if (m_bOwnSetup) {
        return;
    }
    ZGUIToggle::OptionChanged();
    if (GetOptionValue()) {
        static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"))->SetActive(false);
        static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"))->SetActive(false);
    } else {
        static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"))->SetActive(true);
        static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"))->SetActive(true);
    }
    UpdateIndicator();
}

// 0x003be220: ZBribesNavigator::Click (564 bytes)
void ZBribesNavigator::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZGuiToggleBribesCivi *p1 = static_cast<ZGuiToggleBribesCivi *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesCivi"));
        ZGuiToggleBribesPolice *p2 = static_cast<ZGuiToggleBribesPolice *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesPolice"));
        ZGuiToggleBribesIdentity *p3 = static_cast<ZGuiToggleBribesIdentity *>(g_pGameData->GetMenuElements()->GetGUIElement("BribesIdentity"));
        ZLevelLinking *pLevelLink = GetHM3GameData()->GetLevelLinking();
        sStatStruct stats;
        pLevelLink->GetLastCompletedLevelStats(stats);
        if (p1->IsActive() && p1->GetOptionValue()) {
            pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iBribeInnocent);
            pLevelLink->IncMoney(-GetHM3GameData()->GetMoneySystem()->m_sPrices.iBribeInnocent);
            stats.lBribesBought = 1;
        }
        if (p2->IsActive() && p2->GetOptionValue()) {
            pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iBribePolice);
            pLevelLink->IncMoney(-GetHM3GameData()->GetMoneySystem()->m_sPrices.iBribePolice);
            stats.lBribesBought = 2;
        }
        if (p3->GetOptionValue()) {
            pLevelLink->IncNotoriety(GetHM3GameData()->GetNotorietySystem()->GetModifiers()->iNewIdentity);
            pLevelLink->IncMoney(-GetHM3GameData()->GetMoneySystem()->m_sPrices.iNewIdentity);
            stats.lBribesBought = 3;
        }
        stats.lTotalNotoriety = pLevelLink->GetNotoriety();
        pLevelLink->SetStatistics(stats);
        LoadNextScene("NextScene");
    }
}

// 0x003be454: ZLaunchDemo::Click (140 bytes)
void ZLaunchDemo::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->PopScene();
        }
        g_pEngineData->UnloadScene();
        scePadEnd();
        sceSifInitRpc(0);
        sceSifExitCmd();
        LoadExecPS2("cdrom0:\\URBAN\\URBAN.ELF", 0, 0);
    }
}

// 0x003be4e0: ZPostMissionTextBlock::readParams (68 bytes)
void ZPostMissionTextBlock::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadText(m_sID, "ID", atts);
}

// 0x003be524: ZPostMissionTextBlock::SetText (1256 bytes)
void ZPostMissionTextBlock::SetText() {
    zstring Text;
    Text = "UNKNOWN";
    if (m_sID == "AccountBalance") {
        if (g_pGameData && GetHM3GameData()->GetLevelLinking()) {
            ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
            Text.format("%d", pLevelLinking->GetProfileHeader()->GetHeader()->lMoney);
            zstring reversedDigits;
            zstring::reverse_iterator reverseDigit = Text.rbegin();
            for (; reverseDigit != Text.rend(); ++reverseDigit) {
                reversedDigits.push_back(*reverseDigit);
            }
            zstring reversedWithCommas;
            int32 iDigits = 0;
            char *digit = reversedDigits.begin();
            while (digit != reversedDigits.end()) {
                reversedWithCommas.push_back(*digit);
                ++digit;
                if (digit != reversedDigits.end()) {
                    ++iDigits;
                    if (iDigits == 3) {
                        iDigits = 0;
                        reversedWithCommas += ",";
                    }
                }
            }
            Text.erase(Text.begin(), Text.end());
            Text = "$";
            reverseDigit = reversedWithCommas.rbegin();
            for (; reverseDigit != reversedWithCommas.rend(); ++reverseDigit) {
                Text.push_back(*reverseDigit);
            }
        } else {
            Text = "LEVEL MISSING";
        }
    }
    if (m_sID == "YourRating") {
        sStatStruct stats;
        GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);
        Text = GetHM3GameData()->GetRatingSystem()->GetRatingName(
            static_cast<EViolenceRating>(stats.eViolence), static_cast<ENoiseRating>(stats.eNoise), static_cast<ESpecialRating>(stats.eSpecial));
    }
    m_pWinGroupText->SetText(Text.c_str());
}

// 0x003bea0c: ZLevelPerformanceNoise::readParams (68 bytes)
void ZLevelPerformanceNoise::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGraphic::readParams(atts, pMenuElements);
    ReadInt(m_iPos, atts, "Pos");
}

// 0x003bea50: ZLevelPerformanceNoise::Setup (412 bytes)
ZGUIElementLink ZLevelPerformanceNoise::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    sStatStruct stats;
    char *pszArgs;
    int32 limVal;
    GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);
    limVal = 0;
    if (g_pSysInterface->GetOption("Cheat_Noise", &pszArgs)) {
        sscanf(pszArgs, "%d", &limVal);
    } else {
        limVal = stats.lNoise / 10;
    }
    if (m_iPos >= limVal) {
        m_sGraphic = "LevelPerformance_IndicatorFrame*";
    } else {
        m_sGraphic = "LevelPerformance_IndicatorBlood*";
    }
    return ZGraphic::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003bebec: ZLevelPerformanceViolence::readParams (68 bytes)
void ZLevelPerformanceViolence::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGraphic::readParams(atts, pMenuElements);
    ReadInt(m_iPos, atts, "Pos");
}

// 0x003bec30: ZLevelPerformanceViolence::Setup (412 bytes)
ZGUIElementLink ZLevelPerformanceViolence::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    sStatStruct stats;
    char *pszArgs;
    int32 limVal;
    GetHM3GameData()->GetLevelLinking()->GetLastCompletedLevelStats(stats);
    limVal = 0;
    if (g_pSysInterface->GetOption("Cheat_Violence", &pszArgs)) {
        sscanf(pszArgs, "%d", &limVal);
    } else {
        limVal = stats.lViolence / 10;
    }
    if (m_iPos >= limVal) {
        m_sGraphic = "LevelPerformance_IndicatorFrame*";
    } else {
        m_sGraphic = "LevelPerformance_IndicatorViolence*";
    }
    return ZGraphic::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003bedcc: LoadNextScene (852 bytes)
void LoadNextScene(const char *pszSceneName) {
    g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_StartGame);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->CloseWindow(true);
    g_pEngineData->UnloadScene();
    zstring sSceneName;
    if (strcmp(pszSceneName, "CurrentScene") == 0) {
        sSceneName = g_pEngineData->GetSceneName();
    } else if (strcmp(pszSceneName, "PreviousScene") == 0) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        sProfileHeader *pProfile = pLevelLinking->GetProfileHeader();
        pProfile->GetHeader()->lCurrentLevel = pProfile->GetHeader()->lLastCompletedLevel;
        pProfile->GetHeader()->nextSceneNameType = NAME;
        pLevelLinking->WriteGlobals();
        sSceneName = pLevelLinking->LevelNumToName(pProfile->GetHeader()->lLastCompletedLevel);
        sSceneName += "/";
        sSceneName += pLevelLinking->LevelNumToName(pProfile->GetHeader()->lLastCompletedLevel);
        if (pLevelLinking->GetCurrentLevelNum() == LEVEL_M00 || pLevelLinking->GetCurrentLevelNum() == LEVEL_M13) {
            sSceneName += "_Intro";
        } else {
            sSceneName += "_main";
        }
    } else if (strcmp("NextScene", pszSceneName) != 0 && GetHM3GameData()->GetLevelLinking()->SetCurrentLevel(pszSceneName) == -1) {
        sSceneName = pszSceneName;
    } else if (GetHM3GameData()->GetLevelLinking()->GetNextSceneHideout(false)) {
        sSceneName = "HideOut/HideOut_Main";
    } else {
        sSceneName = GetHM3GameData()->GetLevelLinking()->GetNextSceneName();
    }
    g_pEngineData->LoadScene(sSceneName.c_str());
}

// 0x003bf120: ZLoadScene::Click (132 bytes)
void ZLoadScene::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (m_iActivateButton == eEvent) {
        LoadNextScene(m_sSceneName.c_str());
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->m_bUnpauseGame = false;
        if (g_pSysInterface->m_pSoundDll) {
            g_pSysInterface->m_pSoundDll->Pause(true, true);
        }
    }
}

// 0x003bf1a4: ZLoadScene::readParams (68 bytes)
void ZLoadScene::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadText(m_sSceneName, "Scene", atts);
}

// 0x003bf1e8: ZLoadScene::Use (20 bytes)
bool ZLoadScene::Use() {
    return !m_sSceneName.empty();
}

// 0x003bf1fc: ZLoadSceneReplay::Click (176 bytes)
void ZLoadSceneReplay::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iActivateButton == eEvent) {
        if (!m_sReplayScene.empty()) {
            ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
            if (pLevelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore) {
                pLevelLinking->ClearSuitcase();
                m_sSceneName = m_sReplayScene;
            }
        }
    }
    ZLoadScene::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bf2ac: ZLoadSceneReplay::readParams (68 bytes)
void ZLoadSceneReplay::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadScene::readParams(atts, pMenuElements);
    ReadText(m_sReplayScene, "ReplayScene", atts);
}

// 0x003bf2f0: ZLoadSceneUncomplete::Click (240 bytes)
void ZLoadSceneUncomplete::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iActivateButton == eEvent) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        sHeader *pHeader = pLevelLinking->GetProfileHeader()->GetHeader();
        if (!pHeader->m_bCurrentLevelCompletedBefore) {
            pLevelLinking->UncompleteLevel(pHeader->lLastCompletedLevel);
            sStatStruct stats;
            pLevelLinking->GetLastCompletedLevelStats(stats);
            pLevelLinking->IncMoney(-stats.lMoney);
        }
        ZHM3MenuElements *pMenuElements = static_cast<ZHM3MenuElements *>(GetHM3GameData()->GetMenuElements());
        pMenuElements->GetSaveInterface()->KeepSave();
    }
    ZLoadScene::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bf3e0: ZStartMission::Click (404 bytes)
void ZStartMission::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iActivateButton == eEvent) {
        static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->RenewKeepSave();
        GetHM3GameData()->GiveDefaultWeapons();
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        sSuitcaseItem SuitcaseItem;
        if (pLevelLinking->GetSuitcaseItem(eHM3CustomHardballer, SuitcaseItem)) {
            if (SuitcaseItem.lUpgradeMask & (static_cast<uint64>(1) << UT_DualAction)) {
                pLevelLinking->RemoveItemFromSuitcase(eHM3CustomHardballer);
                SuitcaseItem.set(eHM3CustomHardballerPickup, 36, SuitcaseItem.lUpgradeMask, SuitcaseItem.lUpgradesAvailable, true);
                pLevelLinking->AddAvailableItem(SuitcaseItem, true);
            }
        }
        int iWeaponHashWordCount;
        uint32 aWeaponHashWords[WEAPON_HASH_WORD_CAPACITY];
        GetHM3GameData()->GetSuitcaseWeaponPrims(iWeaponHashWordCount, aWeaponHashWords);
        g_pEngineData->GetGlobalCom()->SetVal("WeaponHashes", reinterpret_cast<const char *>(aWeaponHashWords), iWeaponHashWordCount * sizeof(uint32), CCOM_TYPE_CHAR);
        g_pEngineData->GetGlobalCom()->SetVal("WeaponHashesCount", iWeaponHashWordCount, CCOM_TYPE_INT32);
    }
    ZLoadScene::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bf574: ZSetDifficultyLevel::ZSetDifficultyLevel (56 bytes)
ZSetDifficultyLevel::ZSetDifficultyLevel() : m_iDifficultyLevel(0) {}

// 0x003bf5ac: ZSetDifficultyLevel::Click (220 bytes)
void ZSetDifficultyLevel::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
        levelLinking->SetDifficulty(m_iDifficultyLevel);
        if (!levelLinking->GetProfileHeader()->bTrainingCompleted) {
            levelLinking->SetCurrentLevel("M00");
            LoadNextScene("NextScene");
        } else {
            ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
        }
    }
}

// 0x003bf688: ZSetDifficultyLevel::readParams (88 bytes)
void ZSetDifficultyLevel::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadInt(m_iDifficultyLevel, atts, "DifficultyLevel");
    ReadText(m_sDifficultyInfoWindow, "DifficultyInfoWindow", atts);
}

// 0x003bf6e0: ZOpenUpgradeScreen::Click (220 bytes)
void ZOpenUpgradeScreen::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iActivateButton == eEvent) {
        if (m_eItemType != eHM3NoType) {
            GetHM3GameData()->GetWeaponUpgradeUtils()->Clear(m_eItemType);
            ZHM3MenuElements *pMenuElements = static_cast<ZHM3MenuElements *>(GetHM3GameData()->GetMenuElements());
            SCurrentDetailedWeapon CurrentDetailedWeapon = SCurrentDetailedWeapon(pMenuElements->GetCurrentDetailedWeapon());
            CurrentDetailedWeapon.iCurrentDetailedWeapon = m_eItemType;
            CurrentDetailedWeapon.iSingleUpgrade = 0;
            CurrentDetailedWeapon.bReset = false;
            pMenuElements->SetCurrentDetailedWeapon(CurrentDetailedWeapon);
        }
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bf7bc: ZOpenUpgradeScreen::readParams (88 bytes)
void ZOpenUpgradeScreen::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    const char *pszUpgradeType = GetAttr(atts, "UpgradeType", false);
    if (pszUpgradeType) {
        m_eItemType = ZHM3ItemTool::GetHM3Type(pszUpgradeType);
    }
}

// 0x003bf814: ZOpenUpgradeScreen::SetText (180 bytes)
void ZOpenUpgradeScreen::SetText() {
    zstring sName("AllLevels/Items/");
    sName += ZHM3ItemTool::GetHM3ItemName(m_eItemType);
    const char *pszText = g_pEngineData->m_pLocaleResources->GetResourceText(sName.c_str(), "Longname");
    m_pButton->SetText(pszText);
}

// 0x003bf8c8: ZSelectController::Click (164 bytes)
void ZSelectController::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iActivateButton == eEvent) {
        SysInput::instance->SetActiveController(g_pGameData->GetMenuElements()->GetActivatedBy(eEvent));
        pGUI->CloseWindow(false);
        ZGui *pGui = GetHM3GameData()->GetGUI();
        Action::instance->DisableInputTimer(0.5f);
        if (pGui) {
            pGui->SkipNextIngameMenu();
        }
    }
}

// 0x003bf96c: ZDemoStartTraining::Click (140 bytes)
void ZDemoStartTraining::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        SysInput::instance->SetActiveController(g_pGameData->GetMenuElements()->GetActivatedBy(eEvent));
        GetHM3GameData()->GetLevelLinking()->Init(1, "Hitman", true);
        LoadNextScene("NextScene");
    }
}

// 0x003bf9f8: ZSaveLoadDisable::Setup (324 bytes)
ZGUIElementLink ZSaveLoadDisable::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink guiElementLink = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    const char *pszSceneName = g_pEngineData->GetSceneName();
    bool bDisable;
    if (pszSceneName && stristr(pszSceneName, "HideOut")) {
        bDisable = true;
    } else {
        bDisable = GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName()
            && strcmp(GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName(), "M13") == 0;
    }
    if (bDisable) {
        m_pButton->Disable();
    }
    return guiElementLink;
}

// 0x003bfb3c: ZLimitSaves::ZLimitSaves (60 bytes)
ZLimitSaves::ZLimitSaves() {
    m_bLoadDisable = false;
}

// 0x003bfb78: ZLimitSaves::Click (300 bytes)
void ZLimitSaves::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent != m_iActivateButton) {
        return;
    }
    int iNumOfSaveGamesAllowed = GetHM3GameData()->GetLevelLinking()->GetNumOfSaveGamesAllowed();
    IHM3SaveInterface *pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
    if (m_bLoadDisable) {
        if (GetHM3GameData()->GetLevelLinking()->GetDifficulty() == ePROFESSIONAL) {
            OpenWindow(m_sLimitSaveDialog.c_str(), true, false);
            return;
        }
    } else if (iNumOfSaveGamesAllowed != -1 && pSaveInterface->GetNumOfSaves() >= iNumOfSaveGamesAllowed) {
        OpenWindow(m_sLimitSaveDialog.c_str(), true, false);
        return;
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bfca4: ZLimitSaves::readParams (92 bytes)
void ZLimitSaves::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadText(m_sLimitSaveDialog, "LimitSaveDialog", atts);
    ReadBool(m_bLoadDisable, atts, "LoadDisable", false);
}

// 0x003bfd00: ZCheckForNonConcealableWeapons::Click (208 bytes)
void ZCheckForNonConcealableWeapons::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
        pLevelLinking->GetSuitcaseItemReset();
        sSuitcaseItem item;
        while (pLevelLinking->GetNextSuitcaseItem(item, false)) {
            if (ZHM3ItemTool::GetItemCategory(item.ItemType) == NONCONCEALABLE && item.ItemType != eHM3CustomSniper) {
                OpenWindow(m_sWindow.c_str(), true, false);
                return;
            }
        }
    }
    ZStartMission::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bfdd0: ZCheckForNonConcealableWeapons::readParams (68 bytes)
void ZCheckForNonConcealableWeapons::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZLoadScene::readParams(atts, pMenuElements);
    ReadText(m_sWindow, "Window", atts);
}

// 0x003bfe14: ZSignOutProfile::Click (144 bytes)
void ZSignOutProfile::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
        levelLinking->Init(0, "", true);
        GetHM3GameData()->GetLevelLinking()->WriteGlobals();
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bfea4: ZLevelCompletedBeforeLoadNextScene::Click (160 bytes)
void ZLevelCompletedBeforeLoadNextScene::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        ZLevelLinking *levelLinking = GetHM3GameData()->GetLevelLinking();
        if (levelLinking->GetProfileHeader()->GetHeader()->m_bCurrentLevelCompletedBefore || levelLinking->GetDifficulty() == 0) {
            LoadNextScene("NextScene");
        }
    }
    ZOpenWindow::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bff44: ZResetActiveController::Click (124 bytes)
void ZResetActiveController::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        SysInput::instance->SetActiveController(-1);
    }
    ZSignOutProfile::Click(eEvent, iSubCommand, pGUI);
}

// 0x003bffc0: ZCompleteMission::Setup (188 bytes)
ZGUIElementLink ZCompleteMission::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink link = ZNavigator::Setup(v2Pos, pResourceManager, pParent);
    m_fElapsedTime = 0.0f;
    Fade(m_pButton, 0);
    return link;
}

// 0x003c007c: ZCompleteMission::ZCompleteMission (56 bytes)
ZCompleteMission::ZCompleteMission() {
    m_fFadeUpTime = 0.0f;
    m_fElapsedTime = 0.0f;
}

// 0x003c00b4: ZCompleteMission::Click (60 bytes)
void ZCompleteMission::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == m_iActivateButton) {
        GetHM3GameData()->GetLevelControl()->MissionCompleted();
    }
}

// 0x003c00f0: ZCompleteMission::Update (120 bytes)
void ZCompleteMission::Update(bool) {
    if (m_fElapsedTime < m_fFadeUpTime) {
        Fade(m_pButton, static_cast<unsigned char>(m_fElapsedTime / m_fFadeUpTime * 254.0f));
        m_fElapsedTime += g_pSysInterface->m_fActualTimeDelta;
    }
}

// 0x003c0168: ZCompleteMission::readParams (68 bytes)
void ZCompleteMission::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadFloat(m_fFadeUpTime, atts, "FadeUpTime");
}

// 0x003c01ac: ZPressStart::Setup (100 bytes)
OBM_FN ZGUIElementLink ZPressStart::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    return ZNavigator::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003c0210: ZContinueToNextMission::Click (100 bytes)
void ZContinueToNextMission::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        g_pEngineData->LoadScene(GetHM3GameData()->GetLevelLinking()->GetNextSceneName().c_str());
    }
}

// 0x0046b73c: ZSetDifficultyLevel::GetWindow (8 bytes)
const char *ZSetDifficultyLevel::GetWindow() {
    return m_sDifficultyInfoWindow.c_str();
}

