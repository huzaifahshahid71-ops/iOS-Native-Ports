#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_COMPONENTWINDOW_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_WINDOWS_COMPONENTWINDOW_H

#include "engine/zwindows/xmlinterface/windows/windowinterface.h"

class ZComponentWindow : public IWindowInterface {
public:
    ZComponentWindow(ZMenuElements *pMenuElements);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);
    virtual void OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus);
    virtual void CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow);
    virtual void PushSubWindow(const char *pszName, IGUIElement *pCallbackElement, bool bGrapFocus, bool bResetStack);
    virtual bool PopSubWindow();
    virtual bool Update(int iFocusId);
    virtual IWindowInterface *GetTopSubWindow();
    virtual IWindowInterface *GetButtomSubWindow();
    virtual void Cancel();
    virtual void Invalidate();
    virtual void GrapFocus();

    void OpenSubWindow(IWindowInterface *pWindowInterface, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus);

private:
    std::vectorS<IWindowInterface *, 8> m_WindowStack;
    std::vectorS<IGUIElement *, 44> m_aGUIElements[2];
    std::vectorS<IGUIElement *, 44> m_aGUICurrentElements[2];
    V2 m_v2BrowserOffset;
    ZResourceManager *m_pResourceManager;
    ZWINGROUP *m_pSubwindowParent;
    bool m_bSubWindowFocus;
    ZWINGROUP *m_pParent;
};

typedef char check_zcomponentwindow_size[(sizeof(void *) != 4 || (sizeof(ZComponentWindow) == 0x39c)) ? 1 : -1];

#endif
