#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LISTBOX_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_LISTBOX_H

#include "engine/zwindows/xmlinterface/elements/guigroup.h"

class ZListBox : public IGUIElement {
public:
    ZListBox();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void Clear();

private:
    void SetupGraphic();
    std::vectorS<ZGUIGroup, 16> m_Lines;
    V2 m_v2Size;
    int m_iMaxNumOfLinesToDisplay;
    int m_iNumOfLinesDisplayed;
    int m_iStartLine;
    ZWINGROUP *m_pParent;
    ZResourceManager *m_pResourceManager;
    V2 m_v2CurrentPos;
    ZBUTTON *m_pDummyButton;
};

typedef char check_zlistbox_size[(sizeof(void *) != 4 || (sizeof(ZListBox) == 0xc14)) ? 1 : -1];

#endif
