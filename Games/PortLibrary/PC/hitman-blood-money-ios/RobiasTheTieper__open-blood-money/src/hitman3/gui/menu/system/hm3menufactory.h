#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3MENUFACTORY_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_SYSTEM_HM3MENUFACTORY_H

#include "engine/zwindows/xmlinterface/system/standardmenufactory.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"

// The debug line record places ZMissionCompleted in hm3navigators.h; this
// unit is the one that emits Click, so the class is declared here for now.
class ZMissionCompleted : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZProfileList;
class ZLoadGameList;
class ZSaveGameList;
class ZButtonConfigurationList;
class ZOnlineLevelStats;
class ZLevelList;

class ZHM3MenuFactory : public IMenuFactoryInterface {
public:
    ZHM3MenuFactory();
    ~ZHM3MenuFactory();
    virtual ZListDataInterface *GetListDataInterface(const char *pszName);
    virtual ITableDataInterface *GetTableDataInterface(const char *pszName);
    virtual IWindowInterface *WindowFactory(const char *pszType, ZMenuElements *pMenuElements);
    virtual IGUIElement *GUIElementFactory(const char *pszType);

private:
    ZProfileList *m_pProfileList;
    ZLoadGameList *m_pLoadGameList;
    ZSaveGameList *m_pSaveGameList;
    ZButtonConfigurationList *m_pButtonConfigurationList;
    ZOnlineLevelStats *m_pOnlineLevelStats;
    ZLevelList *m_pLevelList;
};

typedef char check_zhm3menufactory_size[(sizeof(void *) != 4 || (sizeof(ZHM3MenuFactory) == 0x1c)) ? 1 : -1];

#endif
