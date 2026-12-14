#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "hitman3/gui/menu/elements/textslider.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"

// 0x003c41a8: ZTextSlider::ZTextSlider (148 bytes)
ZTextSlider::ZTextSlider()
    : m_iMaxNumOfLinesToUse(MAX_NUM_OF_LINES), m_iStartLine(0), m_iLineSpace(-5000), m_bReceiveAllInput(true), m_fWidth(400.0f), m_pszText(0) {
    for (int i = 0; i < MAX_NUM_OF_LINES; ++i) {
        m_pTextGroups[i] = 0;
    }
}

// 0x003c423c: ZTextSlider::ZTextSlider (148 bytes)

// 0x003c42d0: ZTextSlider::readParams (152 bytes)
void ZTextSlider::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadFloat(m_fWidth, atts, "Width");
    ReadInt(m_iMaxNumOfLinesToUse, atts, "LineCount");
    ReadInt(m_iLineSpace, atts, "LineSpace");
    ReadBool(m_bReceiveAllInput, atts, "ReceiveAllInput", false);
}

// 0x003c4368: ZTextSlider::Setup (632 bytes)
ZGUIElementLink ZTextSlider::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    if (m_bReceiveAllInput) {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->AddRecieveAllInput(this);
    }
    m_pFont = pResourceManager->GetFont(m_eFontType);
    IWindowInterface *pTopWindow = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow();
    if (pTopWindow->GetTopSubWindow() != 0) {
        pTopWindow = pTopWindow->GetTopSubWindow();
    }
    int32 iLineDistance = m_iLineSpace;
    ZFONT *pFont = pResourceManager->GetFont(m_eFontType);
    if (iLineDistance == -5000) {
        iLineDistance = pFont->GetMaxHeight() + pTopWindow->GetLineSpace();
    }
    V2 v2TextPos;
    v2copy(v2TextPos, v2Pos);
    if (m_eAlignment == ZResourceManager::ECENTER) {
        v2TextPos[0] = v2Pos[0] - m_fWidth * 0.5f;
    }
    for (int i = 0; i < MAX_NUM_OF_LINES; ++i) {
        m_pTextGroups[i] = pResourceManager->GetTextGroup(v2TextPos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Normal, m_eFontType, true, ZResourceManager::ELEFT);
        v2TextPos[1] += static_cast<float>(iLineDistance);
        SetLineWidth(m_pTextGroups[i], static_cast<int>(m_fWidth));
    }
    m_pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    SetText(m_pszText);
    return ZGUIElementLink(m_fWidth, v2TextPos[1] - v2Pos[1]);
}

// 0x003c45e0: ZTextSlider::ReleaseResources (108 bytes)
void ZTextSlider::ReleaseResources(ZResourceManager *pResourceManager) {
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->RemoveRecieveAllInput(this);
    for (int i = 0; i < 13; ++i) {
        pResourceManager->ReleaseTextGroup(m_pTextGroups[i]);
        m_pTextGroups[i] = 0;
    }
}

// 0x003c464c: ZTextSlider::UpdateText (228 bytes)
void ZTextSlider::UpdateText() {
    for (int i = 0; i < m_iNumOfLinesInUse; ++i) {
        zstring Text = GetTextLine(i + m_iStartLine);
        if (!Text.empty()) {
            m_pTextGroups[i]->SetText(Text.c_str());
        } else {
            m_pTextGroups[i]->SetText("");
        }
    }
}

// 0x003c4730: ZTextSlider::GetTextLine (196 bytes)
zstring ZTextSlider::GetTextLine(int iLineNum) {
    const char *pszText = m_pszText;
    while (iLineNum != 0) {
        while (*pszText != '\n' && *pszText != 0) {
            ++pszText;
        }
        if (*pszText == 0) {
            return zstring();
        }
        ++pszText;
        --iLineNum;
    }
    int iLineLength = 0;
    while (pszText[iLineLength] != 0 && pszText[iLineLength] != '\n') {
        ++iLineLength;
    }
    return zstring(pszText, iLineLength);
}

// 0x003c47f4: ZTextSlider::GetTotalNumOfLines (80 bytes)
int ZTextSlider::GetTotalNumOfLines() {
    int iNumOfLines = 0;
    FormatText(m_sFormattedText, m_pszText, iNumOfLines, m_pFont, static_cast<int>(m_fWidth));
    m_pszText = m_sFormattedText.c_str();
    return iNumOfLines;
}

// 0x003c4844: ZTextSlider::Click (96 bytes)
void ZTextSlider::Click(eZWUserEvents eEvent, int32, ZXMLGUISystem *) {
    if (eEvent == eZW_UP) {
        ScrollUp(false);
    }
    if (eEvent == eZW_DOWN) {
        ScrollDown(false);
    }
}

// 0x003c48a4: ZTextSlider::ScrollDown (120 bytes)
bool ZTextSlider::ScrollDown(bool bPage) {
    bool bAtEnd = false;
    if (bPage) {
        m_iStartLine += m_iNumOfLinesInUse;
    } else {
        m_iStartLine += 1;
    }
    int iLastStartLine = m_iTotalNumOfLinesOfText - m_iNumOfLinesInUse;
    if (m_iStartLine >= iLastStartLine) {
        if (!bPage) {
            m_iStartLine = iLastStartLine;
        }
        bAtEnd = true;
    }
    UpdateText();
    return bAtEnd;
}

// 0x003c491c: ZTextSlider::ScrollUp (100 bytes)
bool ZTextSlider::ScrollUp(bool bPage) {
    bool bAtStart = false;
    if (bPage) {
        m_iStartLine -= m_iNumOfLinesInUse;
    } else {
        m_iStartLine -= 1;
    }
    if (m_iStartLine <= 0) {
        m_iStartLine = 0;
        bAtStart = true;
    }
    UpdateText();
    return bAtStart;
}

// 0x003c4980: ZTextSlider::SetText (64 bytes)
void ZTextSlider::SetText(const char *pszText) {
    m_pszText = pszText;
    m_iTotalNumOfLinesOfText = GetTotalNumOfLines();
    if (m_iTotalNumOfLinesOfText < m_iMaxNumOfLinesToUse) {
        m_iNumOfLinesInUse = m_iTotalNumOfLinesOfText;
    } else {
        m_iNumOfLinesInUse = m_iMaxNumOfLinesToUse;
    }
    UpdateText();
}

