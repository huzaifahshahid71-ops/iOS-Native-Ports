#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_WINDOWS_BRIEFINGSTANDALONE_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_WINDOWS_BRIEFINGSTANDALONE_H

#include "engine/zwindows/xmlinterface/windows/standardwindow.h"

class ZBriefingStandalone : public ZStandardWindow {
public:
    ZBriefingStandalone(ZMenuElements *pMenuElements);
    virtual void OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus);
    virtual void CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow);

private:
    bool m_bSoundPlayed;
};

#endif
