#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3TOGGLEOPTION_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3TOGGLEOPTION_H

#include "engine/zwindows/xmlinterface/elements/toggletext.h"

class ZHM3ToggleOption : public ZToggleTextSimple {
public:
    ZHM3ToggleOption();
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void OptionChanged();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

private:
    VecLineObjs m_vecInfo;
    VecLineObjs m_vecOption;
    bool m_bBaseSetup;
    float m_fOptionTextOffset;
};

typedef char check_zhm3toggleoption_size[(sizeof(void *) != 4 || (sizeof(ZHM3ToggleOption) == 0x158)) ? 1 : -1];

#endif
