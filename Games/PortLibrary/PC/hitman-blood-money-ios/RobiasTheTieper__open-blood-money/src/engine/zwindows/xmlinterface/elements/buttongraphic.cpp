#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphicpart.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"

// 0x002152a8: ZButtonGraphic::ZButtonGraphic (88 bytes)
ZButtonGraphic::ZButtonGraphic() {
    m_iNumOfGraphicElements = 0;
    m_v2TextOffset[0] = 0;
    m_v2TextOffset[1] = 0;
    m_eTextAlignment = ZResourceManager::ELEFT;
    m_v2Size[0] = 0;
    m_v2Size[1] = 0;
    m_eCheckStatus = ZResourceManager::NONE;
    m_bGraphicsOnly = false;
}

// 0x00215300: ZButtonGraphic::GetTextOffSet (20 bytes)
void ZButtonGraphic::GetTextOffSet(float *v2TextOffset) {
    v2TextOffset[0] = m_v2TextOffset[0];
    v2TextOffset[1] = m_v2TextOffset[1];
}

// 0x00215314: ZButtonGraphic::GetButtonSize (20 bytes)
void ZButtonGraphic::GetButtonSize(float *v2Size) {
    v2Size[0] = m_v2Size[0];
    v2Size[1] = m_v2Size[1];
}

// 0x00215328: ZButtonGraphic::readParams (156 bytes)
void ZButtonGraphic::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    ReadBool(m_bGraphicsOnly, atts, "GraphicsOnly", false);
    ReadElementAlignment(m_eTextAlignment, atts, "TextAlignment");
    ReadV2(m_v2TextOffset, atts, "TextOffset");
    ReadFloat(m_v2Size[0], atts, "W");
    ReadFloat(m_v2Size[1], atts, "H");
}

// 0x002153c4: ZButtonGraphic::endElement (132 bytes)
void ZButtonGraphic::endElement(const char *name) {
    if (strcmp("GraphicElement", name) == 0) {
        m_iNumOfGraphicElements++;
    } else if (strcmp("Unchecked", name) == 0) {
        m_eCheckStatus = ZResourceManager::NONE;
    } else if (strcmp("Checked", name) == 0) {
        m_eCheckStatus = ZResourceManager::NONE;
    }
}

// 0x00215448: ZButtonGraphic::addElement (100 bytes)
void ZButtonGraphic::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GraphicElement") == 0) {
        ZButtonGraphicPart *pPart = static_cast<ZButtonGraphicPart *>(pGUIBase);
        if (m_iNumOfGraphicElements < MAX_NUM_OF_GRAPHIC_ELEMENTS) {
            m_apGraphicPart[m_iNumOfGraphicElements++] = pPart;
        }
    }
}

