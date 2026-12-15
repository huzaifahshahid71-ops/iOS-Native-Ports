#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS__PS2_ADJUSTSCREEN_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS__PS2_ADJUSTSCREEN_H

#include "engine/system/actions_new.h"
#include "engine/zwindows/xmlinterface/elements/textblock.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"

class ZResetScreenOffset : public ZNavigator {
public:
    virtual void Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI);
};

typedef char check_zresetscreenoffset_size[(sizeof(void *) != 4 || (sizeof(ZResetScreenOffset) == 0x94)) ? 1 : -1];

class ZAdjustScreen : public ZTextBlock {
public:
    ZAdjustScreen();
    virtual void Update(bool bPushed);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void Cancel();

private:
    Action::ZHandle m_AdjustScreenX; // 0x80
    Action::ZHandle m_AdjustScreenY; // 0x8c
    float m_fSpeed; // 0x98
    int32 m_iBackupX; // 0x9c
    int32 m_iBackupY; // 0xa0
};

typedef char check_zadjustscreen_size[(sizeof(void *) != 4 || (sizeof(ZAdjustScreen) == 0xa4)) ? 1 : -1];

#endif
