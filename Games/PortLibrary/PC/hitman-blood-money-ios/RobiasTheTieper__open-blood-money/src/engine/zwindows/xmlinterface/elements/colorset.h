#include "engine/zwindows/xmlinterface/elements/guiedit.h"

#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_COLORSET_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_COLORSET_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZColorSet : public ZGUIBase {
public:
    enum EColorIndex {
        eNORMAL = 0,
        eFOCUS = 1,
        eDISABLED = 2,
        eNUM_OF_COLORS = 3
    };

    ZColorSet();
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    uint32 GetColor(EColorIndex eIndex);
    void SetColor(uint32 iColor, EColorIndex eIndex) { m_aiColors[eIndex] = iColor; }

private:
    uint32 m_aiColors[eNUM_OF_COLORS]; // 0x4c
};

typedef char check_zcolorset_size[(sizeof(void *) != 4 || (sizeof(ZColorSet) == 0x58)) ? 1 : -1];

#endif
