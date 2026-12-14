#include "hitman3/gui/menu/elements/optionsinterfaces.h"
#include "engine/system/actions_new.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/system/sysinput.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/replaceable.h"

// 0x003d536c: ZButtonConfigurationList::ZButtonConfigurationList (104 bytes)
ZButtonConfigurationList::ZButtonConfigurationList() {
    m_bSetupCalled = false;
}

// 0x003d53d4: ZButtonConfigurationList::Setup (332 bytes)
OBM_FN void ZButtonConfigurationList::Setup() {
    if (!m_bInvalidate && m_bSetupCalled)
        return;

    m_bInvalidate = false;
    m_bSetupCalled = true;

    char i;
    for (i = 0; i < 32; i++) {
        m_aszKeyName[i] = Action::instance->GetSystemKeyName(ZLevelLinking::s_asActionNames[i][0], true);
        if (m_aszKeyName[i].empty())
            m_aszKeyName[i] = Action::instance->GetKeyName(ZLevelLinking::s_asActionNames[i][0]);
    }
}

// 0x003d5520: ZButtonConfigurationList::Cancel (8 bytes)
void ZButtonConfigurationList::Cancel() {}

// 0x003d5528: ZButtonConfigurationList::GetText (180 bytes)
void ZButtonConfigurationList::GetText(int32 iId, int32 iSubId, zstring &sText) {
    if (iSubId == 0)
        sText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/KeyConfiguration", ZLevelLinking::s_asActionNames[iId][0]);
    else
        sText = m_aszKeyName[iId];
}

// 0x003d55dc: ZButtonConfigurationList::Click (112 bytes)
void ZButtonConfigurationList::Click(int32 iId) {
    Action::instance->DisableInputTimer(0.3f);
    m_iId = iId;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow(m_sWindow.c_str(), true, false);
}

// 0x003d564c: ZButtonConfigurationList::GetNumOfElements (8 bytes)
int32 ZButtonConfigurationList::GetNumOfElements() { return 32; }

// 0x003d5654: ZButtonConfigurationList::SetWindow (24 bytes)
void ZButtonConfigurationList::SetWindow(zstring sWindow) {
    m_sWindow = sWindow;
}

// 0x003d566c: ZButtonConfigurationList::Close (8 bytes)
void ZButtonConfigurationList::Close() {}

// 0x003d5674: ZNewButton::ZNewButton (48 bytes)
ZNewButton::ZNewButton() {}

// 0x003d56a4: ZNewButton::Update (168 bytes)
OBM_FN void ZNewButton::Update(bool bPushed) {
    int32 iDevice;
    int32 iControlId;

    if (!SysInput::instance->CheckForKeyPress(iDevice, iControlId))
        return;

    SysInput::instance->ResetTables(true);

    ZButtonConfigurationList *pList = static_cast<ZButtonConfigurationList *>(
        g_pGameData->GetMenuElements()->GetListDataInterface("ButtonConfigurationList"));
    GetHM3GameData()->GetLevelLinking()->OverrideAction(pList->m_iId, iDevice, iControlId);
    pList->m_bInvalidate = true;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->PopWindow();
}

// 0x003d574c: ZNewButton::Setup (188 bytes)
ZGUIElementLink ZNewButton::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    SysInput::instance->ResetTables(true);
    return ZNavigator::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003d5808: ZDefaultButton::Click (124 bytes)
OBM_FN void ZDefaultButton::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent != eZW_SELECT)
        return;

    Action::instance->RevertToDefault();

    ZButtonConfigurationList *pList = static_cast<ZButtonConfigurationList *>(
        g_pGameData->GetMenuElements()->GetListDataInterface("ButtonConfigurationList"));
    pList->m_bInvalidate = true;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow()->Invalidate();
}

// 0x0046bec8: ZButtonConfigurationList::~ZButtonConfigurationList (140 bytes)
ZButtonConfigurationList::~ZButtonConfigurationList() {}

// 0x0046bfe4: ZButtonConfigurationList::GetMaxNumOfButtons (8 bytes)
int32 ZButtonConfigurationList::GetMaxNumOfButtons() {
    return 13;
}

