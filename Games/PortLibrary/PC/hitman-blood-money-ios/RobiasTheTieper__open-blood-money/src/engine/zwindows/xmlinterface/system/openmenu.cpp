#include "engine/zwindows/xmlinterface/system/openmenu.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/globals/globals.h"
#include "engine/system/debugbreak.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zrtstring.h"
#include "openblood/crt.h"

ZROUTCLASSINFO ZGROUP_ZOpenMenu_ClassInfo("ZGROUP_ZOpenMenu", sizeof(ZOpenMenu), 0, "ZOpenMenu", "ZGROUP", 1,
    ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZOpenMenu> ZOpenMenu_Producer("ZGROUP_ZOpenMenu", ZGROUP_ZOpenMenu_ClassInfo);
ZFactoryProducer<ZOpenMenu> ZOpenMenu_Producer2("ZOpenMenu", ZGROUP_ZOpenMenu_ClassInfo);

// 0x0021df8c: ZOpenMenu::ZOpenMenu (84 bytes)
ZOpenMenu::ZOpenMenu() : m_fOpenDelay(0) {
    m_szString[0] = 0;
    m_msgOpenMessage = 0;
    m_fOpenDelay = 0;
}

// 0x0021dfe0: ZOpenMenu::Init2 (36 bytes)
void ZOpenMenu::Init2() {
    if (m_msgOpenMessage != 0) {
        DeactivateFrameUpdate();
    } else {
        Initialize();
    }
}

// 0x0021e004: ZOpenMenu::Initialize (216 bytes)
void ZOpenMenu::Initialize() {
    ZMSG msgCreateViews = g_pEngineData->RegisterZMsg("CreateViews", 0, 0, 0);
    ZGEOM *pGeom = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "rMenu"));
    bool bAddBackgroundCamAnd3DCams = true;
    if (pGeom) {
        GetBaseGeom()->SendCommand(pGeom, msgCreateViews, &bAddBackgroundCamAnd3DCams);
    }
    g_pGameData->SetAudioOSDInterface(&m_SoundDef);
}

// 0x0021e0dc: ZOpenMenu::FrameUpdate (260 bytes)
void ZOpenMenu::FrameUpdate() {
    if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->IsTRCWindowOpen()) {
        return;
    }
    if (m_szString[0] == 0) {
        return;
    }
    if (m_fOpenDelay != 0) {
        if (!(m_fOpenDelay + 0.3f < static_cast<float>(g_pSysInterface->FrameTime))) {
            return;
        }
    }
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->ActivateMenu(m_szString, true);
    m_fOpenDelay = 0;
    DeactivateFrameUpdate();
}

// 0x0021e1e0: ZOpenMenu::Command (100 bytes)
int32 ZOpenMenu::Command(ZMSG Msg, void *pData) {
    if (m_msgOpenMessage == Msg) {
        m_fOpenDelay = g_pSysInterface->FrameTime;
        Initialize();
        ActivateFrameUpdate(false);
    }
    return 0;
}

// 0x0021e244: ZOpenMenu::GetMenuName (12 bytes)
void ZOpenMenu::GetMenuName(ZRTString &pszString) {
    ZDebugBreak();
}

// 0x0021e250: ZOpenMenu::SetMenuName (116 bytes)
void ZOpenMenu::SetMenuName(const ZRTString &pszString) {
    const char *pszName = pszString.GetString();
    if (pszName && strlen(pszName) < sizeof(m_szString)) {
        strcpy(m_szString, pszString.GetString());
    }
}

// 0x0021e2c4: __static_initialization_and_destruction_0 (616 bytes)

// 0x0021e52c: global constructors keyed to ZGROUP_ZOpenMenu_ClassInfo (28 bytes)

// 0x0021e548: global destructors keyed to ZGROUP_ZOpenMenu_ClassInfo (28 bytes)

// 0x0044dc60: ZOpenMenu::~ZOpenMenu (72 bytes)
ZOpenMenu::~ZOpenMenu() {}

// 0x0044dca8: ZOpenMenu::~ZOpenMenu (88 bytes)

// 0x0044dd00: ZOpenMenu::GetProperties (12 bytes)
const ZPropertyInfo &ZOpenMenu::GetProperties() const {
    return Info;
}

// 0x0044dd0c: ZOpenMenu::GetEventPriority (8 bytes)
EEventPriority ZOpenMenu::GetEventPriority() const {
    return PRIORITY_AboveNormal;
}

// 0x0044dd14: ZOpenMenu::CopyData (8 bytes)
void ZOpenMenu::CopyData(ZEventBase *pSource) {}

// 0x0044dd1c: ZFactoryProducer<ZOpenMenu>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZOpenMenu>::Create(ZROUTCLASSINFO &);

