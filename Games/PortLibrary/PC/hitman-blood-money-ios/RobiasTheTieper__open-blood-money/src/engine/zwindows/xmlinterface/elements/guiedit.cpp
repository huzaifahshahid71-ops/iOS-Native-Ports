#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/enginedata/locale.h"
#include "engine/fysix/fysix_vector.h"
#include "openblood/crt.h"

UTC4CHAR ALLOWED_CHAR[ALLOWED_CHAR_COUNT] = {
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',
    'u', 'v', 'w', 'x', 'y', 'z', 0xe0, 0xe1, 0xe2, 0xe4,
    0xe5, 0xe3, 0xe6, 0xe7, 0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed,
    0xee, 0xef, 0xf1, 0xf2, 0xf3, 0xf4, 0xf6, 0xf5, 0xf8, 0xf9,
    0xfa, 0xfb, 0xfc, 0xdf, 'A', 'B', 'C', 'D', 'E', 'F',
    'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P',
    'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
    0xc0, 0xc1, 0xc2, 0xc4, 0xc5, 0xc3, 0xc6, 0xc7, 0xc8, 0xc9,
    0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd1, 0xd2, 0xd3, 0xd4,
    0xd6, 0xd5, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdf, '_', '-',
    '[', ']', '$', '=', '#', '&', '(', ')', '!'
};

// 0x00212f7c: ZGUIEdit::ZGUIEdit (120 bytes)
ZGUIEdit::ZGUIEdit() {
    m_vecLineObjs.clear();
    m_bCursor = false;
    m_dwLen = 0;
    m_pButton_Text = 0;
    m_pWinGroup_Cursor = 0;
    m_fCursorTime = 0.0f;
    m_sText[0] = 0;
    m_dwTextLimit = 32;
    m_szCursor[0] = 0;
    m_bStateActive = false;
    m_bDisableAnimateAlpha = true;
    m_iTextPixelLimit = 0;
    m_bPassword = false;
    m_bUseCharList = false;
}

// 0x0021306c: ZGUIEdit::readParams (316 bytes)
void ZGUIEdit::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_szCursor, "Cursor", atts);
    ReadInt(m_dwTextLimit, atts, "TextLimit");
    ReadInt(m_iTextPixelLimit, atts, "PixelLimit");
    zstring sPassword;
    ReadText(sPassword, "Password", atts);
    if (sPassword == zstring("True")) {
        m_bPassword = true;
    }
    ReadText(m_InfoText, "InfoText", atts);
    ReadBool(m_bDisableAnimateAlpha, atts, "DisableAnimateAlpha", false);
    ReadBool(m_bUseCharList, atts, "UseCharList", false);
}

// 0x002131a8: ZGUIEdit::Setup (640 bytes)
ZGUIElementLink ZGUIEdit::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pButton_Text = pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, m_iIndex, 0, 0, m_eAlignment, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, m_eFontType, m_bShadow, m_bDisableAnimateAlpha);
    V2 v2RightPos = { v2Pos[0], v2Pos[1] };
    if (!m_InfoText.empty()) {
        m_pButton_Text->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_InfoText.c_str()));
        V3 v3RightPos;
        GetRightPosOfTextGroup(m_pButton_Text, v3RightPos, 5);
        v2copy(v2RightPos, v3RightPos);
        V2 v2TextPos = { v3RightPos[0] - v2Pos[0], v3RightPos[1] - v2Pos[1] };
        pResourceManager->AddAdditionalLineObjs(&m_vecLineObjs, v2TextPos, m_pColorSet, m_pButton_Text, m_eAlignment, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, m_eFontType, true);
        for (uint32 i = 0; i < m_vecLineObjs.size(); i++) {
            ZLINEOBJ *pLineObj = m_vecLineObjs[i];
            pLineObj->SetAnimateAlpha(!m_bDisableAnimateAlpha);
        }
    }
    m_pWinGroup_Cursor = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, m_szCursor, ZResourceManager::ELEFT, -1);
    m_pWinGroup_Cursor->SetPos(v2RightPos);
    m_pWinGroup_Cursor->Hide(false);
    UpdateText();
    V2 v2Size = { 100.0f, 20.0f };
    if (m_pButtonGraphic) {
        m_pButtonGraphic->GetButtonSize(v2Size);
    }
    return ZGUIElementLink(v2Size[0], v2Size[1], m_pButton_Text);
}

// 0x00213428: ZGUIEdit::ReleaseResources (72 bytes)
void ZGUIEdit::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseGraphic(m_pWinGroup_Cursor);
    pResourceManager->ReleaseButton(m_pButton_Text);
    m_vecLineObjs.clear();
}

// 0x00213470: ZGUIEdit::UpdateText (736 bytes)
void ZGUIEdit::UpdateText() {
    zstring text = m_sText;
    char reversed[sizeof(m_sText)];
    char displayText[sizeof(m_sText)];
    int32 iLen;
    reversed[0] = 0;
    iLen = text.size();
    displayText[0] = 0;
    if (iLen != 0) {
        if (m_iTextPixelLimit != 0) {
            int32 i = 0;
            int32 iCount = m_iTextPixelLimit;
            int32 firstVisible;
            while (iLen != 0) {
                iLen--;
                reversed[i] = text[iLen];
                i++;
            }
            i = 0;
            if (iCount > 0) {
                do {
                    char probe[sizeof(m_sText)];
                    ZLINEOBJ *pLineObj;
                    probe[i] = reversed[i];
                    probe[i + 1] = 0;
                    if (m_vecLineObjs.size() != 0) {
                        pLineObj = m_vecLineObjs[0];
                    } else {
                        char szBuffer[sizeof(m_sText)];
                        zstring::CStrToUTF8(szBuffer, m_sText, sizeof(szBuffer));
                        m_pButton_Text->SetText(szBuffer);
                        pLineObj = GetFirstLineObj(m_pButton_Text);
                    }
                    iLen = pLineObj->GetCharPosition(i + 1);
                    i++;
                } while (text.size() != i && iLen < m_iTextPixelLimit);
            }
            firstVisible = text.size() - i;
            iCount = 0;
            while (i != 0) {
                displayText[iCount] = text[firstVisible + iCount];
                iCount++;
                i--;
            }
            displayText[iCount] = 0;
        } else {
            strcpy(displayText, m_sText);
        }
    }
    if (m_bPassword) {
        for (int32 i = 0; displayText[i] != 0; i++) {
            displayText[i] = '*';
        }
    }
    // The original renders the full input even after clipping and masking displayText.
    char szBuffer[sizeof(m_sText)];
    zstring::CStrToUTF8(szBuffer, m_sText, sizeof(szBuffer));
    if (m_vecLineObjs.size() != 0) {
        for (int i = 0; i < m_vecLineObjs.size(); i++) {
            m_vecLineObjs[i]->SetText(szBuffer);
        }
    } else {
        m_pButton_Text->SetText(szBuffer);
    }
    V3 cursorPos;
    vset(cursorPos, 0.0f, 0.0f, 0.0f);
    GetRightPosOfTextGroup(m_pButton_Text, cursorPos, 0);
    m_pWinGroup_Cursor->SetPos(cursorPos[0] + -11.0f, cursorPos[1] + -20.0f, 0.0f);
}

// 0x00213750: ZGUIEdit::GetText (84 bytes)
zstring ZGUIEdit::GetText() {
    zstring sText(m_sText);
    return sText;
}

// 0x002137a4: ZGUIEdit::Click (500 bytes)
void ZGUIEdit::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == static_cast<int32>(eBack) && m_dwLen != 0) {
        m_dwLen--;
        m_sText[m_dwLen] = 0;
        UpdateText();
        return;
    }
    if (m_dwLen < m_dwTextLimit) {
        int32 iKey = eEvent & 0xff;
        if ((iKey >= ' ' && iKey <= 'z') || m_bUseCharList) {
            if (m_bUseCharList) {
                bool bFound = false;
                for (int i = 0; i < ALLOWED_CHAR_COUNT && !bFound; i++) {
                    bFound = ALLOWED_CHAR[i] == iKey;
                }
                if (!bFound) {
                    return;
                }
            }
            char c = iKey;
            if (m_dwLen == 0 && c == ' ') {
                UpdateText();
                return;
            }
            if (m_bPassword) {
                if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')
                        || c == '-' || c == '_' || c == '&' || c == '@' || c == '#' || c == '$'
                        || c == '!' || c == '?' || c == ':' || c == '.' || c == '~' || c == '*'
                        || c == '=' || c == '[' || c == ']' || c == ',' || c == '\\' || c == ';'
                        || c == '\'' || c == '"' || c == '%' || c == '/' || c == '(' || c == ')'
                        || c == '+')) {
                    UpdateText();
                    return;
                }
            }
            m_sText[m_dwLen++] = c;
            m_sText[m_dwLen] = 0;
        }
    }
    UpdateText();
}

// 0x00213998: ZGUIEdit::SetFocus (76 bytes)
bool ZGUIEdit::SetFocus(bool bForce) {
    m_pButton_Text->GetSystem()->SetFocusedControl(m_pButton_Text);
    return true;
}

// 0x002139e4: ZGUIEdit::Update (244 bytes)
void ZGUIEdit::Update(bool bPushed) {
    if (g_pGameData->GetMenuElements()->GetGUISystem()->GetElementInFocus() == this) {
        m_fCursorTime -= g_pSysInterface->m_fActualTimeDelta;
        if (m_fCursorTime <= 0.0f) {
            m_bCursor = (m_bCursor == false);
            m_pWinGroup_Cursor->Hide(m_bCursor);
            m_fCursorTime = m_bCursor ? 0.1f : 0.3f;
        }
        m_bStateActive = true;
    } else {
        m_pWinGroup_Cursor->Hide(true);
        if (m_bStateActive) {
            Done();
        }
        m_bStateActive = false;
    }
}

// 0x0044d9cc: ZGUIBase::addElement (8 bytes)
void ZGUIBase::addElement(const char *tagName, ZGUIBase *pGUIBase) {}

// 0x0044d9d4: ZGUIElementLink::ZGUIElementLink (68 bytes)
ZGUIElementLink::ZGUIElementLink(float fSizeX, float fSizeY, ZCONTROL *pFocusIn) {
    m_fSizeX = fSizeX;
    m_fSizeY = fSizeY;
    for (int i = 0; i < NUM_OF_FOCUS_IN; i++) {
        m_apFocusIn[i] = pFocusIn;
    }
    if (pFocusIn) {
        m_bUseLinks = true;
    } else {
        m_bUseLinks = false;
    }
}

// 0x0044da18: IGUIElement::OpenSubwindow (8 bytes)
void IGUIElement::OpenSubwindow() {}

// 0x0044da20: IGUIElement::SetValue (8 bytes)
void IGUIElement::SetValue(int32 iValue) {}

// 0x0044da28: IGUIElement::Use (8 bytes)
bool IGUIElement::Use() { return true; }

// 0x0044da30: IGUIElement::FocusUpdate (8 bytes)
void IGUIElement::FocusUpdate() {}

// 0x0044da38: IGUIElement::Cancel (8 bytes)
void IGUIElement::Cancel() {}

// 0x0044da40: IGUIElement::Invalidate (8 bytes)
void IGUIElement::Invalidate() {}

// 0x0044da48: IGUIElement::GetWindow (8 bytes)
const char *IGUIElement::GetWindow() { return 0; }

// 0x0044da50: ZGUIEdit::Done (8 bytes)
void ZGUIEdit::Done() {}

