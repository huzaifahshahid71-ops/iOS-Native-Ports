#include "engine/zwindows/xmlinterface/elements/toggletextitem.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"

// 0x0021b71c: ZToggleTextItem::readParams (68 bytes)
void ZToggleTextItem::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
}

