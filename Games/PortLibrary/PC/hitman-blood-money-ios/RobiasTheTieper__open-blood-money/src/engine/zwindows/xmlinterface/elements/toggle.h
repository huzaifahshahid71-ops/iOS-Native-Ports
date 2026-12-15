#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLE_H

#include "engine/zwindows/xmlinterface/elements/option.h"

class ZToggle : public ZOption {
public:
    ZToggle() : m_pZButton(0) { m_bActive = true; }
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void OptionChanged();
    void SelectUp();
    void SelectDown();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    void ToggleUp(int32 &iValue);
    void ToggleDown(int32 &iValue);
    virtual bool SetFocus(bool bForce);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void SetActive(bool bActive);
    int32 GetActiveValue() { return m_bActive ? GetOptionValue() : 0; }

protected:
    ZBUTTON *m_pZButton;
    zstring m_sText;
    bool m_bActive;
};

typedef char check_ztoggle_size[(sizeof(void *) != 4 || (sizeof(ZToggle) == 0xa4)) ? 1 : -1];

#endif
