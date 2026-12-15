#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_CAMERACONTROLS_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_CAMERACONTROLS_H

#include "openblood/engine_types.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZBackgroundCameraClear : public IGUIElement {
public:
    ZBackgroundCameraClear();
    virtual bool Use();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    bool m_bUseAlways; // 0x65
    bool m_bClear; // 0x66
    bool m_bRestore; // 0x67
    bool m_bPreviousSetting; // 0x68
};

typedef char check_zbgcameraclear_size[(sizeof(void *) != 4 || (sizeof(ZBackgroundCameraClear) == 0x6c)) ? 1 : -1];

#endif
