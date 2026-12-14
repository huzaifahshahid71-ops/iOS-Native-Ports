#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_NAVIGATORS_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_NAVIGATORS_H

#include "engine/zwindows/xmlinterface/elements/navigator.h"

class ZOpenWindow : public ZNavigator {
public:
    ZOpenWindow();
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void Execute();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    bool m_bPushOnStack;
    bool m_bResetStack;
    bool m_bRollBack;
    zstring m_sWindow;
    zstring m_sRollBackPushWindow;
    bool m_bKeepRollBackWindow;
};

class ZOpenWindowTimer : public ZOpenWindow {
public:
    ZOpenWindowTimer();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual void Update(bool bPushed);
    virtual bool SetFocus(bool bForce);

private:
    float m_fElapsedTime;
    float m_fTime;
};

class ZCloseWindow : public ZNavigator {
public:
    ZCloseWindow() : m_bFade(false), m_bCloseAll(false), m_bCancel(false) {}
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    bool m_bFade;
    bool m_bCloseAll;
    bool m_bCancel;
};

class ZCloseAndDeleteTextMessage : public ZCloseWindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZCloseAndDeleteVoiceMessage : public ZCloseWindow {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

class ZOpenSubwindow : public ZNavigator {
public:
    ZOpenSubwindow() : m_bResetStack(false) { m_szWindow[0] = 0; }
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void Update(bool bPushed);
    virtual const char *GetWindow();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    char m_szWindow[64];
    bool m_bResetStack;
};

class ZQuitGame : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

typedef char check_zopenwindow_size[(sizeof(void *) != 4 || (sizeof(ZOpenWindow) == 0xb4)) ? 1 : -1];
typedef char check_zopenwindowtimer_size[(sizeof(void *) != 4 || (sizeof(ZOpenWindowTimer) == 0xbc)) ? 1 : -1];
typedef char check_zclosewindow_size[(sizeof(void *) != 4 || (sizeof(ZCloseWindow) == 0x98)) ? 1 : -1];
typedef char check_zcloseanddeletetextmessage_size[(sizeof(void *) != 4 || (sizeof(ZCloseAndDeleteTextMessage) == 0x98)) ? 1 : -1];
typedef char check_zcloseanddeletevoicemessage_size[(sizeof(void *) != 4 || (sizeof(ZCloseAndDeleteVoiceMessage) == 0x98)) ? 1 : -1];
typedef char check_zopensubwindow_size[(sizeof(void *) != 4 || (sizeof(ZOpenSubwindow) == 0xd8)) ? 1 : -1];
typedef char check_zquitgame_size[(sizeof(void *) != 4 || (sizeof(ZQuitGame) == 0x94)) ? 1 : -1];

#endif
