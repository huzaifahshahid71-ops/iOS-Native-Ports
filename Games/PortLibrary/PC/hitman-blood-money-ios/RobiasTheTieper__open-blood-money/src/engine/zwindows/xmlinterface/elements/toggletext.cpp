#include "engine/zwindows/xmlinterface/elements/toggletext.h"
#include "engine/zwindows/xmlinterface/elements/toggletextitem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "openblood/crt.h"

// 0x00219cd0: ZToggleText::OptionChanged (128 bytes)
void ZToggleText::OptionChanged() {
    if (m_bFirstTimeInit) {
        m_bFirstTimeInit = false;
        ParseResourceText();
    }
    int iValue = GetOptionValue();
    if (m_vecTextPtr.size() && m_pZButton) {
        m_pZButton->SetText(m_vecTextPtr[iValue]->c_str());
    }
}

// 0x00219d50: ZToggleText::AddText (384 bytes)
void ZToggleText::AddText(char *pszText) {
    zstring *pstrTmp = new zstring;
    *pstrTmp = pszText;
    m_vecTextPtr.push_back(pstrTmp);
    if (m_vecTextPtr.size()) {
        SetUpperBound(m_vecTextPtr.size() - 1);
    }
}

// 0x00219ed0: ZToggleText::AddText (80 bytes)
void ZToggleText::AddText(char *pszText, uint32 dwLen) {
    char szText[256];
    strncpy(szText, pszText, dwLen);
    szText[dwLen] = '\0';
    AddText(szText);
}

// 0x00219f20: ZToggleText::addElement (176 bytes)
void ZToggleText::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (!strcmp(tagName, "ToggleTextItem")) {
        m_vecResourceTextPtr.push_back(
            new zstring(static_cast<ZToggleTextItem *>(pGUIBase)->GetText().c_str()));
    }
}

// 0x00219fd0: ZToggleText::readParams (212 bytes)
void ZToggleText::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadBool(m_bSingleResource, atts, "SingleResource", false);
    if (!m_bSingleResource) {
        return;
    }
    char szText[64];
    ReadText(szText, "Text", atts);
    m_vecResourceTextPtr.push_back(new zstring(szText));
}

// 0x0021a0a4: ZToggleText::ParseResourceText (352 bytes)
void ZToggleText::ParseResourceText() {
    for (zstring **iText = m_vecResourceTextPtr.begin(); iText != m_vecResourceTextPtr.end(); iText++) {
        if (m_bSingleResource) {
            char *pszSingleResourceText = const_cast<char *>(
                g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", (*iText)->c_str()));
            uint32 dwCount = 0;
            uint32 dwTokenS = 0;
            uint32 dwTokenE = 0;
            while (pszSingleResourceText[dwCount]) {
                char cChar = pszSingleResourceText[dwCount];
                if (cChar == '\r' || cChar == '\n') {
                    dwTokenE = dwCount;
                    AddText(pszSingleResourceText + dwTokenS, dwCount - dwTokenS);
                    dwTokenS = dwCount + 1;
                }
                dwCount++;
            }
            if (dwTokenE != dwCount - 1) {
                AddText(pszSingleResourceText + dwTokenS, dwCount - dwTokenS);
            }
        } else {
            AddText(const_cast<char *>(
                g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", (*iText)->c_str())));
        }
    }
}

// 0x0021a204: ZToggleTextSimple::ZToggleTextSimple (132 bytes)
// 0x0021a288: ZToggleTextSimple::ZToggleTextSimple (132 bytes)
ZToggleTextSimple::ZToggleTextSimple() {
    m_iNumOfTextAdded = 0;
}

// 0x0021a30c: ZToggleTextSimple::OptionChanged (244 bytes)
void ZToggleTextSimple::OptionChanged() {
    zstring sText;
    int32 iOptionValue = GetOptionValue();
    const char *pszLabel = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    const char *pszValue =
        g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_asTextValues[iOptionValue].c_str());
    sText.format("%s: %s", pszLabel, pszValue);
    m_pZButton->SetText(sText.c_str());
}

// 0x0021a400: ZToggleTextSimple::addElement (144 bytes)
void ZToggleTextSimple::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (!strcmp(tagName, "ToggleTextItem")) {
        m_iUpperBound = m_iNumOfTextAdded;
        zstring sText(static_cast<ZToggleTextItem *>(pGUIBase)->GetText().c_str());
        m_asTextValues[m_iNumOfTextAdded++] = sText;
    }
}

// 0x0021a490: ZToggleTextSimple::GetOptionText (92 bytes)
const char *ZToggleTextSimple::GetOptionText() {
    int iValue = GetOptionValue();
    return g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_asTextValues[iValue].c_str());
}

// 0x0044daf0: std::vector<zstring*, std::allocator<zstring*> >::_M_insert_overflow (324 bytes)

