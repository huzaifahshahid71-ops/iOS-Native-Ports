#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS__PS2_SETPALNTSC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS__PS2_SETPALNTSC_H

#include "engine/zwindows/xmlinterface/elements/navigators.h"

class ZOpenRenderTestTimer : public ZOpenWindowTimer {
public:
    ZOpenRenderTestTimer();
    virtual void Execute();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    bool m_bNTSC;
};

class ZCloseTestWindowTimeout : public ZNavigator {
public:
    ZCloseTestWindowTimeout();
    virtual void Update(bool bPushed);
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    float m_fTimeout;
    float m_fElapsedTime;
    bool m_bFade;
    bool m_bCloseAll;
    bool m_bCancel;
};

typedef char check_zopenrendertesttimer_size[(sizeof(void *) != 4 || (sizeof(ZOpenRenderTestTimer) == 0xc0)) ? 1 : -1];
typedef char check_zclosetestwindowtimeout_size[(sizeof(void *) != 4 || (sizeof(ZCloseTestWindowTimeout) == 0xa0)) ? 1 : -1];

#endif
