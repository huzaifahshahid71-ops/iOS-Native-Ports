#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_SLIDERTEXT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_SLIDERTEXT_H

#include "engine/zwindows/xmlinterface/elements/xmlslider.h"

class ZGUISliderText : public ZGUISlider {
public:
    ZGUISliderText();
    virtual void SetValue(int32 iValue);
    virtual void addElement(const char *tagName, ZGUIBase *pGUIBase);

private:
    enum {
        NUM_OF_TEXT_STRINGS = 8
    };

    zstring m_sTextValues[NUM_OF_TEXT_STRINGS]; // 0xac
    int32 m_iNumOfTextAdded; // 0x10c
};

typedef char check_zguislidertext_size[(sizeof(void *) != 4 || (sizeof(ZGUISliderText) == 0x110)) ? 1 : -1];

#endif
