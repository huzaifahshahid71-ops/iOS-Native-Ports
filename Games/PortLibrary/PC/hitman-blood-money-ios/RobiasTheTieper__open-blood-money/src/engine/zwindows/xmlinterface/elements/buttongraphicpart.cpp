#include "engine/zwindows/xmlinterface/elements/buttongraphicpart.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"

// 0x002154ac: ZButtonGraphicPart::ZButtonGraphicPart (92 bytes)
ZButtonGraphicPart::ZButtonGraphicPart() {
    m_iType = 0;
    m_bAnimateAlpha = false;
    m_bFrame = false;
    m_iPriority = 8;
    m_v2Pos[0] = 0;
    m_v2Pos[1] = 0;
    m_eCheckStatus = ZResourceManager::NONE;
    m_v2Size[0] = 0;
    m_v2Size[1] = 0;
}

// 0x00215508: ZButtonGraphicPart::readParams (180 bytes)
void ZButtonGraphicPart::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    ReadBool(m_bAnimateAlpha, atts, "AnimateAlpha", false);
    ReadInt(m_iPriority, atts, "Priority");
    ReadStatus(m_eCheckStatus, atts, "Status");
    ReadBool(m_bFrame, atts, "Frame", false);
    ReadFloat(m_v2Size[0], atts, "W");
    ReadFloat(m_v2Size[1], atts, "H");
}

// 0x002155bc: ZButtonGraphicPart::ReadStatus (136 bytes)
void ZButtonGraphicPart::ReadStatus(ZResourceManager::ECheckStatus &eCheckStatus, const char **atts, const char *pszAttributeName) {
    eCheckStatus = ZResourceManager::NONE;
    const char *pszStatus = GetAttr(atts, pszAttributeName, false);
    if (pszStatus) {
        if (strcmp("Unchecked", pszStatus) == 0) {
            m_eCheckStatus = ZResourceManager::EUNCHECKED;
        } else if (strcmp("Checked", pszStatus) == 0) {
            m_eCheckStatus = ZResourceManager::ECHECKED;
        }
    }
}

// 0x00215644: ZButtonGraphicPart::addElement (84 bytes)
void ZButtonGraphicPart::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "Type") == 0) {
        m_iType |= static_cast<ZButtonGraphicPartType *>(pGUIBase)->GetType();
    }
}

// 0x00215698: ZButtonGraphicPartType::ZButtonGraphicPartType (52 bytes)
ZButtonGraphicPartType::ZButtonGraphicPartType() : m_iType(0) {}

// 0x002156cc: ZButtonGraphicPartType::readParams (60 bytes)
void ZButtonGraphicPartType::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGUIBase::readParams(atts, pMenuElements);
    ReadType(m_iType, atts);
}

