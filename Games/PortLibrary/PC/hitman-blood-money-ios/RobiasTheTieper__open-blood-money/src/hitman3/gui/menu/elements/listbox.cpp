#include "hitman3/gui/menu/elements/listbox.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/winsys.h"
#include "engine/zstdlib/zmath.h"

// 0x003cbacc: ZListBox::ZListBox (152 bytes)
ZListBox::ZListBox() {
    m_iMaxNumOfLinesToDisplay = 3;
    m_iNumOfLinesDisplayed = 0;
    m_iStartLine = 0;
    m_pParent = 0;
    m_v2Size[0] = 100.0f;
    m_v2Size[1] = 100.0f;
}

// 0x003cbb64: ZListBox::readParams (88 bytes)
void ZListBox::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadV2(m_v2Size, atts, "Size");
    ReadInt(m_iMaxNumOfLinesToDisplay, atts, "MaxNumberOfLines");
}

// 0x003cbbbc: ZListBox::Setup (292 bytes)
ZGUIElementLink ZListBox::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_iStartLine = 0;
    m_pParent = pParent;
    m_v2CurrentPos[0] = v2Pos[0];
    m_iNumOfLinesDisplayed = m_Lines.m_iSize;
    m_v2CurrentPos[1] = v2Pos[1];
    m_pResourceManager = pResourceManager;
    if (m_iMaxNumOfLinesToDisplay < m_iNumOfLinesDisplayed) {
        m_iNumOfLinesDisplayed = m_iMaxNumOfLinesToDisplay;
    }
    SetupGraphic();
    int32 iId = m_iIndex;
    m_pDummyButton = pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, iId, 0, 0,
        ZResourceManager::ELEFT, 0, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS,
        ZResourceManager::FT_MENU, 1, 0);
    return ZGUIElementLink(m_v2Size[0], m_v2Size[1], m_pDummyButton);
}

// 0x003cbce0: ZListBox::SetupGraphic (352 bytes)
void ZListBox::SetupGraphic() {
    ReleaseResources(m_pResourceManager);
    int iLineDistance = static_cast<int>(m_v2Size[1] / (m_iNumOfLinesDisplayed + 1));
    V2 v2CurrentPos;
    v2CurrentPos[0] = m_v2CurrentPos[0];
    v2CurrentPos[1] = m_v2CurrentPos[1] + iLineDistance / 2;
    for (int i = m_iStartLine; i < m_iNumOfLinesDisplayed + m_iStartLine; i++) {
        ZGUIGroup &GUIGroup = m_Lines[i];
        if (GUIGroup.IsPositioned()) {
            V2 v2ElementPos;
            GUIGroup.GetPos(v2ElementPos);
            v2add(v2CurrentPos, v2ElementPos);
        }
        GUIGroup.Setup(v2CurrentPos, m_pResourceManager, m_pParent);
        v2CurrentPos[1] += iLineDistance;
    }
}

// 0x003cbe40: ZListBox::ReleaseResources (156 bytes)
void ZListBox::ReleaseResources(ZResourceManager *pResourceManager) {
    for (ZGUIGroup *line = m_Lines.begin(); line != m_Lines.end(); ++line) {
        line->ReleaseResources(pResourceManager);
    }
}

// 0x003cbedc: ZListBox::addElement (116 bytes)
void ZListBox::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "ItemLine") == 0) {
        m_Lines.push_back(*static_cast<ZGUIGroup *>(pGUIBase));
    }
}

// 0x003cbf50: ZListBox::Click (140 bytes)
void ZListBox::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_UP && m_iStartLine > 0) {
        --m_iStartLine;
        SetupGraphic();
    }
    if (eEvent == eZW_DOWN && m_iStartLine + m_iMaxNumOfLinesToDisplay < static_cast<int>(m_Lines.m_iSize)) {
        ++m_iStartLine;
        SetupGraphic();
    }
}

// 0x003cbfdc: ZListBox::SetFocus (76 bytes)
bool ZListBox::SetFocus(bool bForce) {
    m_pDummyButton->GetSystem()->SetFocusedControl(m_pDummyButton);
    return true;
}

// 0x0046bb5c: ZListBox::Clear (8 bytes)
void ZListBox::Clear() {
    m_Lines.clear();
}

