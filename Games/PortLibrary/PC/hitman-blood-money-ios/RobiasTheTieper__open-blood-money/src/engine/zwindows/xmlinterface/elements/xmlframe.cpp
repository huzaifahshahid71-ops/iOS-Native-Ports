#include "engine/zwindows/xmlinterface/elements/xmlframe.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"

// 0x002150a4: ZXMLFrame::ZXMLFrame (80 bytes)
ZXMLFrame::ZXMLFrame() {
    m_pFrame = 0;
    m_v2Size[0] = 100.0f;
    m_v2Size[1] = 100.0f;
}

// 0x002150f4: ZXMLFrame::ZXMLFrame (80 bytes)

// 0x00215144: ZXMLFrame::Setup (200 bytes)
ZGUIElementLink ZXMLFrame::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pFrame = pResourceManager->GetFrame(v2Pos, m_pColorSet, pParent, m_v2Size, m_sFrame.c_str(), m_eAlignment);
    ZGUIElementLink link(m_v2Size[0], m_v2Size[1]);
    return link;
}

// 0x0021520c: ZXMLFrame::ReleaseResources (48 bytes)
void ZXMLFrame::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseFrame(m_pFrame);
    m_pFrame = 0;
}

// 0x0021523c: ZXMLFrame::readParams (108 bytes)
void ZXMLFrame::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sFrame, "Frame", atts);
    ReadFloat(m_v2Size[0], atts, "W");
    ReadFloat(m_v2Size[1], atts, "H");
}

// 0x0044da68: IGUIElement::Click (8 bytes)
void IGUIElement::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {}

