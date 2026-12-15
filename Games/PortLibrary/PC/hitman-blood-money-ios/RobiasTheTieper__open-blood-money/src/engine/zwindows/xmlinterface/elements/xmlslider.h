#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLSLIDER_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_XMLSLIDER_H

#include "engine/zwindows/xmlinterface/elements/option.h"

class ZSlider;

class ZGUISlider : public ZOption {
public:
    ZGUISlider();
    virtual void SetValue(int32 iValue);
    virtual ZGUIElementLink Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent);
    virtual void ReleaseResources(ZResourceManager *pResourceManager);
    virtual bool SetFocus(bool bForce);
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);

protected:
    ZSlider *m_pSlider; // 0x90

private:
    zstring m_sText; // 0x94
    ZResourceManager::EAlignment m_eTextAlignment; // 0xa0
    float m_fSliderSize; // 0xa4
    float m_fSliderOffsetX; // 0xa8
};

typedef char check_zguislider_size[(sizeof(void *) != 4 || (sizeof(ZGUISlider) == 0xac)) ? 1 : -1];

#endif
