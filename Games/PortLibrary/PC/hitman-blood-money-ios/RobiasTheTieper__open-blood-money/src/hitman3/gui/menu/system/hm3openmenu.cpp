#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/zstdlib/ccom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/gui/menu/system/hm3openmenu.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGROUP_ZHM3OpenMenu_ClassInfo("ZGROUP_ZHM3OpenMenu", sizeof(ZHM3OpenMenu), 0, "ZHM3OpenMenu", "ZGROUP", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3OpenMenu> ZHM3OpenMenu_Producer("ZGROUP_ZHM3OpenMenu", ZGROUP_ZHM3OpenMenu_ClassInfo);
ZFactoryProducer<ZHM3OpenMenu> ZHM3OpenMenu_Producer2("ZHM3OpenMenu", ZGROUP_ZHM3OpenMenu_ClassInfo);

// 0x003d7e3c: ZHM3OpenMenu::ZHM3OpenMenu (80 bytes)
ZHM3OpenMenu::ZHM3OpenMenu() {
    m_szString[0] = 0;
    m_msgOpenMessage = 0;
    m_bOpenReceived = false;
    m_bWaitForTRCWindowClose = false;
}

// 0x003d7e8c: ZHM3OpenMenu::Init2 (8 bytes)
void ZHM3OpenMenu::Init2() {}

// 0x003d7e94: ZHM3OpenMenu::FrameUpdate (628 bytes)
void ZHM3OpenMenu::FrameUpdate() {
    if (m_bWaitForTRCWindowClose) {
        ActivateMenu(m_sWindowAfterTRC.c_str(), false);
    } else if (m_szString[0] != 0) {
        bool bGetGlobalVal = CComRead(g_pEngineData->GetGlobalCom(), "bLoadGameFailed");
        if (bGetGlobalVal) {
            Initialize();
            g_pEngineData->GetGlobalCom()->SetVal("bLoadGameFailed", false, CCOM_TYPE_BOOL);
            ActivateMenu("LoadGameFailedMenu", false);
        } else {
            bool bFromAttractMode = CComRead(g_pEngineData->GetGlobalCom(), "FromAttractMode");
            if (bFromAttractMode) {
                g_pEngineData->GetGlobalCom()->SetVal("FromAttractMode", false, CCOM_TYPE_BOOL);
                Initialize();
                ActivateMenu("PressStartMenu", false);
            } else if (GetHM3GameData()->GetLevelLinking()->IsProfileValid()) {
                Initialize();
                GetHM3GameData()->GetLevelLinking()->GetNextSceneHideout(true);
                ActivateMenu("MainMenu", true);
            } else {
                // The cast selects CComRead::operator bool; the bitwise form keeps the
                // update branch-free, as the original stores the combined flag once.
                m_bOpenReceived = m_bOpenReceived | static_cast<bool>(CComRead(g_pEngineData->GetGlobalCom(), "bHM3OpenMenuOpenMessageReceived"));
                if (!m_bOpenReceived && m_msgOpenMessage != 0) {
                    DeactivateFrameUpdate();
                    if (m_rStartMovie) {
                        ZMSG msgCutSequenceStart = g_pEngineData->RegisterZMsg("CutSequence_Start", 0, 0, 0);
                        ZGEOM *pMovie = ZGEOM::RefToPtr(m_rStartMovie);
                        if (pMovie) {
                            pMovie->SendCommand(msgCutSequenceStart, 0, 0);
                        }
                    }
                    return;
                }
                Initialize();
                ActivateMenu(m_szString, false);
            }
        }
    }
    if (!m_bWaitForTRCWindowClose)
        DeactivateFrameUpdate();
}

// 0x003d8108: ZHM3OpenMenu::Command (112 bytes)
int32 ZHM3OpenMenu::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgOpenMessage) {
        m_bOpenReceived = true;
        g_pEngineData->GetGlobalCom()->SetVal("bHM3OpenMenuOpenMessageReceived", true, CCOM_TYPE_BOOL);
        ActivateFrameUpdate(false);
    }
    return 0;
}

// 0x003d8178: ZHM3OpenMenu::Initialize (216 bytes)
void ZHM3OpenMenu::Initialize() {
    ZMSG msgCreateViews = g_pEngineData->RegisterZMsg("CreateViews", 0, 0, 0);
    REF rMenu = CComRead(g_pEngineData->GetSceneCom(), "rMenu");
    ZGEOM *pMenu = ZGEOM::RefToPtr(rMenu);
    bool bCreateViews = true;
    if (pMenu) {
        m_pBaseGeom->SendCommand(pMenu, msgCreateViews, &bCreateViews);
    }
    g_pGameData->SetAudioOSDInterface(&m_SoundDef);
}

// 0x003d8250: ZHM3OpenMenu::GetMenuName (12 bytes)
void ZHM3OpenMenu::GetMenuName(ZRTString &) {
    ZDebugBreak();
}

// 0x003d825c: ZHM3OpenMenu::SetMenuName (116 bytes)
void ZHM3OpenMenu::SetMenuName(const ZRTString &pszString) {
    if (pszString && strlen(pszString) < sizeof(m_szString)) {
        strcpy(m_szString, pszString);
    }
}

// 0x003d82d0: ZHM3OpenMenu::ActivateMenu (384 bytes)
void ZHM3OpenMenu::ActivateMenu(const char *pszWindowName, bool bCheckForLevelList) {
    ZXMLGUISystem *pGUI = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    if (pGUI->IsTRCWindowOpen()) {
        m_sWindowAfterTRC = pszWindowName;
        m_bWaitForTRCWindowClose = true;
        return;
    }
    if (bCheckForLevelList && CComRead(g_pEngineData->GetGlobalCom(), "bOpenLevelList")) {
        g_pEngineData->GetGlobalCom()->SetVal("bOpenLevelList", false, CCOM_TYPE_BOOL);
        pGUI->ActivateMenu(pszWindowName, true);
        pGUI->OpenWindow("DifficultySelectMenu", true, false);
        pGUI->OpenWindow("SelectMissionMenu", true, false);
        return;
    }
    pGUI->ActivateMenu(pszWindowName, true);
    m_bWaitForTRCWindowClose = false;
}

// 0x003d8450: __static_initialization_and_destruction_0 (616 bytes)

// 0x003d86b8: global constructors keyed to ZGROUP_ZHM3OpenMenu_ClassInfo (28 bytes)

// 0x003d86d4: global destructors keyed to ZGROUP_ZHM3OpenMenu_ClassInfo (28 bytes)

// 0x0046c0b8: ZHM3OpenMenu::~ZHM3OpenMenu (96 bytes)
ZHM3OpenMenu::~ZHM3OpenMenu() {}

// 0x0046c188: ZHM3OpenMenu::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3OpenMenu::GetProperties() const {
    return Info;
}

// 0x0046c194: ZHM3OpenMenu::GetEventPriority (8 bytes)
EEventPriority ZHM3OpenMenu::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0046c19c: ZHM3OpenMenu::CopyData (8 bytes)
void ZHM3OpenMenu::CopyData(ZEventBase *pSource) {}

// 0x0046c1a4: ZFactoryProducer<ZHM3OpenMenu>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3OpenMenu>::Create(ZROUTCLASSINFO &);
