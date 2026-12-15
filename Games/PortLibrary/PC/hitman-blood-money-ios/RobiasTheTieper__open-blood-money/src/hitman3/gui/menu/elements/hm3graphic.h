#ifndef OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3GRAPHIC_H
#define OPENBLOOD_INCLUDE_HITMAN3_GUI_MENU_ELEMENTS_HM3GRAPHIC_H

#include "engine/zwindows/xmlinterface/elements/graphic.h"

class ZGraphicTier : public ZGraphic {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    zstring m_GraphicTier[5];
};

class ZFadeGraphic : public ZGraphic {
protected:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

public:
    ZFadeGraphic();
    virtual void Update(bool bPushed);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);

private:
    float m_fFadeUpTime;
    float m_fOnScreenTime;
    float m_fFadeDownTime;
    float m_fElapsedTime;
};

typedef char check_zgraphictier_size[(sizeof(void *) != 4 || (sizeof(ZGraphicTier) == 0xc0)) ? 1 : -1];
typedef char check_zfadegraphic_size[(sizeof(void *) != 4 || (sizeof(ZFadeGraphic) == 0x94)) ? 1 : -1];

#endif
