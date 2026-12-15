#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLETEXTITEM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_XMLINTERFACE_ELEMENTS_TOGGLETEXTITEM_H

#include "engine/zwindows/xmlinterface/elements/guiedit.h"

class ZToggleTextItem : public ZGUIBase {
public:
    virtual void readParams(const char **atts, ZMenuElements *pMenuElements);
    const zstring &GetText() const { return m_sText; }

private:
    zstring m_sText; // 0x4c
};

typedef char check_ztoggletextitem_size[(sizeof(void *) != 4 || (sizeof(ZToggleTextItem) == 0x58)) ? 1 : -1];

#endif
