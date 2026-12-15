#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_OPTIONSINTERFACES_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_OPTIONSINTERFACES_H

#include "openblood/engine_types.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "hitman3/gui/menu/elements/online/onlinelevelstats.h"

class ZNewButton : public ZNavigator {
public:
    ZNewButton();
    virtual void Update(bool bPushed);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
};

typedef char check_znewbutton_size[(sizeof(void *) != 4 || (sizeof(ZNewButton) == 0x94)) ? 1 : -1];

class ZDefaultButton : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

typedef char check_zdefaultbutton_size[(sizeof(void *) != 4 || (sizeof(ZDefaultButton) == 0x94)) ? 1 : -1];

class ZButtonConfigurationList : public ZListDataInterface {
public:
    ZButtonConfigurationList();
    virtual ~ZButtonConfigurationList();
    virtual void GetText(int32 iId, int32 iSubId, zstring &sText);
    virtual void Click(int32 iId);
    virtual void Setup();
    virtual int32 GetNumOfElements();
    virtual void SetWindow(zstring sWindow);
    virtual void Close();
    virtual int32 GetMaxNumOfButtons();
    virtual void Cancel();

private:
    zstring m_aszKeyName[32]; // 0x4
    zstring m_sWindow; // 0x184
    bool m_bSetupCalled; // 0x190

public:
    // Written by ZNewButton::Update and ZDefaultButton::Click to force the
    // next Setup() to rebuild the key names; m_iId is the row those callers
    // remap through ZLevelLinking::OverrideAction.
    bool m_bInvalidate; // 0x191
    int32 m_iId; // 0x194
};

typedef char check_zbuttonconfigurationlist_size[(sizeof(void *) != 4 || (sizeof(ZButtonConfigurationList) == 0x198)) ? 1 : -1];

#endif
