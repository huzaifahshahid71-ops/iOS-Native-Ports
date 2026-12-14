#include "engine/zwindows/xmlinterface/elements/guivk.h"
#include "engine/zwindows/xmlinterface/elements/guiedit.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zstdlib/zmath.h"

UTC4CHAR TEXTMAP_NORMAL[80] = {
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j',
    'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't',
    'u', 'v', 'w', 'x', 'y', 'z', '@', '.', '_', '-',
    '[', ']', '$', '=', '?', '!', '#', '&', '*', '~',
    ':', ',', 0xe0, 0xe1, 0xe2, 0xe4, 0xe5, 0xe3, 0xe6, 0xe7,
    0xe8, 0xe9, 0xea, 0xeb, 0xec, 0xed, 0xee, 0xef, 0xf1, 0xf2,
    0xf3, 0xf4, 0xf6, 0xf5, 0xf8, 0xf9, 0xfa, 0xfb, 0xfc, 0xdf
};
UTC4CHAR TEXTMAP_CAPS[80] = {
    '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
    'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J',
    'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T',
    'U', 'V', 'W', 'X', 'Y', 'Z', '@', '.', '_', '-',
    '[', ']', '$', '=', '?', '!', '#', '&', '*', '~',
    ':', ',', 0xc0, 0xc1, 0xc2, 0xc4, 0xc5, 0xc3, 0xc6, 0xc7,
    0xc8, 0xc9, 0xca, 0xcb, 0xcc, 0xcd, 0xce, 0xcf, 0xd1, 0xd2,
    0xd3, 0xd4, 0xd6, 0xd5, 0xd8, 0xd9, 0xda, 0xdb, 0xdc, 0xdf
};

// 0x00213e94: ZGUIVirtualKeyboard::ZGUIVirtualKeyboard (60 bytes)
ZGUIVirtualKeyboard::ZGUIVirtualKeyboard() {
    Init();
}

// 0x00213f0c: ZGUIVirtualKeyboard::~ZGUIVirtualKeyboard (56 bytes)
ZGUIVirtualKeyboard::~ZGUIVirtualKeyboard() {}

// 0x00213fc0: ZGUIVirtualKeyboard::Init (64 bytes)
void ZGUIVirtualKeyboard::Init() {
    m_pWinGroup_Text = 0;
    m_fCursorTime = 0.0f;
    m_fBigButtonHighLight = 0.0f;
    m_fSmallButtonHighLight = 0.0f;
    m_dwTextLen = 0;
    m_bCursor = true;
    m_bCaps = false;
    m_eKeyboard = KEYBOARD_NORMAL;
    m_eMode = MODE_ALPHABET;
    m_dwPosSmallX = 0;
    m_dwPosSmallY = 0;
    m_dwPosBigX = 0;
    m_dwPosBigY = 0;
    m_pParent = 0;
}

// 0x00214000: ZGUIVirtualKeyboard::readParams (120 bytes)
void ZGUIVirtualKeyboard::readParams(const char **atts, ZMenuElements *pMenuElements) {
    m_iTextPixelLimit = 0;
    m_dwTextLimit = 16;
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sTitle, "Title", atts);
    ReadInt(m_dwTextLimit, atts, "TextLimit");
    ReadInt(m_iTextPixelLimit, atts, "PixelLimit");
}

// 0x00214078: ZGUIVirtualKeyboard::Setup (1248 bytes)
ZGUIElementLink ZGUIVirtualKeyboard::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    Init();

    m_pParent = pResourceManager->GetWingroup(pParent);
    m_pParent->SetPos(v2Pos[0], v2Pos[1], 0.0f);

    V2 v2PosBackground;
    V2 v2PosSmallButton;
    V2 v2PosBigButton;
    V2 v2PosText;
    V2 v2PosTitle;

    m_eMode = MODE_ALPHABET;
    m_dwPosSmallX = 0;
    m_dwPosSmallY = 0;
    m_dwPosBigX = 0;
    m_dwPosBigY = 0;

    v2PosBackground[0] = 0.0f;
    v2PosBackground[1] = 0.0f;
    v2PosSmallButton[0] = 69.0f;
    v2PosSmallButton[1] = 42.0f;
    v2PosBigButton[0] = 14.0f;
    v2PosBigButton[1] = 40.0f;
    v2PosText[0] = 28.0f;
    v2PosText[1] = 36.0f;
    v2PosTitle[0] = 80.0f;
    v2PosTitle[1] = 90.0f;

    m_pWinGroup_BackgroundPassword = pResourceManager->GetGraphic(v2PosBackground, m_pColorSet, m_pParent, "OnlineBackgroundKeyboardPassword", ZResourceManager::ELEFT, -1);
    m_pWinGroup_BackgroundNormal = pResourceManager->GetGraphic(v2PosBackground, m_pColorSet, m_pParent, "OnlineBackgroundKeyboardNormal", ZResourceManager::ELEFT, -1);
    m_pWinGroup_BackgroundCaps = pResourceManager->GetGraphic(v2PosBackground, m_pColorSet, m_pParent, "OnlineBackgroundKeyboardCaps", ZResourceManager::ELEFT, -1);
    m_pWinGroup_ButtonSmall = pResourceManager->GetGraphic(v2PosSmallButton, m_pColorSet, m_pParent, "OnlineKeyboardButtonSmall", ZResourceManager::ELEFT, -1);
    m_pWinGroup_ButtonBig = pResourceManager->GetGraphic(v2PosBigButton, m_pColorSet, m_pParent, "OnlineKeyboardButtonBig", ZResourceManager::ELEFT, -1);
    m_pWinGroup_ButtonBigHighLightCaps = pResourceManager->GetGraphic(v2PosBigButton, m_pColorSet, m_pParent, "OnlineKeyboardButtonBigHighLightCaps", ZResourceManager::ELEFT, -1);
    m_pWinGroup_ButtonBigHighLight = pResourceManager->GetGraphic(v2PosBigButton, m_pColorSet, m_pParent, "OnlineKeyboardButtonBigHighLight", ZResourceManager::ELEFT, -1);
    m_pWinGroup_ButtonSmallHighLight = pResourceManager->GetGraphic(v2PosBigButton, m_pColorSet, m_pParent, "OnlineKeyboardButtonSmallHighLight", ZResourceManager::ELEFT, -1);

    m_pWinGroup_Cursor = pResourceManager->GetGraphic(v2PosBigButton, m_pColorSet, m_pParent, "OnlineKeyboardCursor00", ZResourceManager::ELEFT, -1);
    m_pWinGroup_Text = pResourceManager->GetTextGroup(v2PosText, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Normal, m_eFontType, m_bShadow, m_eAlignment);
    m_pWinGroup_Title = pResourceManager->GetTextGroup(v2PosTitle, m_pColorSet, m_pParent, 1 << ZWINOBJ::TYPE_Normal, m_eFontType, m_bShadow, m_eAlignment);
    m_pWinGroup_Title->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sTitle.c_str()));

    m_pWinGroup_ButtonSmall->Hide(false);
    m_pWinGroup_ButtonBig->Hide(true);
    m_pWinGroup_BackgroundCaps->Hide(true);
    m_pWinGroup_ButtonBigHighLightCaps->Hide(true);
    m_pWinGroup_ButtonBigHighLight->Hide(true);
    m_pWinGroup_BackgroundPassword->Hide(true);
    m_pWinGroup_ButtonSmallHighLight->Hide(true);

    g_pGameData->GetMenuElements()->GetGUISystem()->AddRecieveAllInput(this);

    switch (m_eKeyboard) {
    case KEYBOARD_NORMAL:
        m_pWinGroup_BackgroundNormal->Hide(false);
        m_pWinGroup_BackgroundPassword->Hide(true);
        break;
    case KEYBOARD_PASSWORD:
        m_pWinGroup_BackgroundNormal->Hide(true);
        m_pWinGroup_BackgroundPassword->Hide(false);
        break;
    }
    m_pWinGroup_Cursor->SetPos(16.0f, 16.0f, 0.0f);
    UpdateText();
    ZGUIElementLink link(0.0f, 0.0f);
    return link;
}

// 0x00214558: ZGUIVirtualKeyboard::ReleaseResources (208 bytes)
void ZGUIVirtualKeyboard::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseGraphic(m_pWinGroup_BackgroundPassword);
    pResourceManager->ReleaseGraphic(m_pWinGroup_BackgroundNormal);
    pResourceManager->ReleaseGraphic(m_pWinGroup_BackgroundCaps);
    pResourceManager->ReleaseGraphic(m_pWinGroup_ButtonSmall);
    pResourceManager->ReleaseGraphic(m_pWinGroup_ButtonBig);
    pResourceManager->ReleaseGraphic(m_pWinGroup_ButtonBigHighLightCaps);
    pResourceManager->ReleaseGraphic(m_pWinGroup_ButtonBigHighLight);
    pResourceManager->ReleaseGraphic(m_pWinGroup_ButtonSmallHighLight);
    pResourceManager->ReleaseGraphic(m_pWinGroup_Cursor);
    pResourceManager->ReleaseTextGroup(m_pWinGroup_Text);
    pResourceManager->ReleaseTextGroup(m_pWinGroup_Title);
    pResourceManager->ReleaseWinGroup(m_pParent);
    g_pGameData->GetMenuElements()->GetGUISystem()->RemoveRecieveAllInput(this);
}

// 0x00214628: ZGUIVirtualKeyboard::UpdateText (672 bytes)
void ZGUIVirtualKeyboard::UpdateText() {
    UTC4CHAR pReverseUTC4[256];
    UTC4CHAR pShowUTC4[256];
    char pTmpUTF8[1280];
    V3 v3Pos;

    pReverseUTC4[0] = 0;
    pShowUTC4[0] = 0;
    if (m_dwTextLen != 0) {
        if (m_iTextPixelLimit != 0) {
            uint32 iLen = m_dwTextLen;
            UTC4CHAR *pDst = pReverseUTC4;
            while (iLen != 0) {
                *pDst++ = m_utc4Text[--iLen];
            }
            uint32 iCharCount = 0;
            uint32 iPixelWidth = 0;
            while (iPixelWidth < m_iTextPixelLimit) {
                pShowUTC4[iCharCount] = pReverseUTC4[iCharCount];
                pShowUTC4[iCharCount + 1] = 0;
                uint32 iBytesUsed = 0;
                for (uint32 i = 0; pShowUTC4[i] != 0; i++) {
                    iBytesUsed += UTC4ToUTF8(reinterpret_cast<unsigned char *>(pTmpUTF8) + iBytesUsed, pShowUTC4[i]);
                }
                pTmpUTF8[iBytesUsed] = 0;
                m_pWinGroup_Text->SetText(pTmpUTF8);
                ZLINEOBJ *pLineObj = GetFirstLineObj(m_pWinGroup_Text);
                iPixelWidth = pLineObj->GetCharPosition(iCharCount + 1);
                iCharCount++;
                if (m_dwTextLen == iCharCount) {
                    break;
                }
            }
            int32 i = 0;
            int32 iStart = m_dwTextLen - iCharCount;
            while (iCharCount != 0) {
                pShowUTC4[i] = m_utc4Text[iStart + i];
                i++;
                iCharCount--;
            }
            pShowUTC4[i] = 0;
        } else {
            uint32 i = 0;
            while (m_utc4Text[i] != 0 && i < m_dwTextLen) {
                pShowUTC4[i] = m_utc4Text[i];
                i++;
            }
            pShowUTC4[i] = 0;
        }
    }
    uint32 iBytesUsed = 0;
    for (uint32 i = 0; pShowUTC4[i] != 0; i++) {
        iBytesUsed += UTC4ToUTF8(reinterpret_cast<unsigned char *>(pTmpUTF8) + iBytesUsed, pShowUTC4[i]);
    }
    pTmpUTF8[iBytesUsed] = 0;
    m_pWinGroup_Text->SetText(pTmpUTF8);
    vreset(v3Pos);
    GetRightPosOfTextGroup(m_pWinGroup_Text, v3Pos, 0);
    m_pWinGroup_Cursor->SetPos(-12.0f + v3Pos[0], 16.0f, 0.0f);
}

// 0x002148c8: ZGUIVirtualKeyboard::AddChar (80 bytes)
void ZGUIVirtualKeyboard::AddChar(UTC4CHAR utc4Char) {
    if (m_dwTextLen < m_dwTextLimit) {
        m_utc4Text[m_dwTextLen++] = utc4Char;
        m_utc4Text[m_dwTextLen] = 0;
        UpdateText();
    }
}

// 0x00214918: ZGUIVirtualKeyboard::DelChar (36 bytes)
void ZGUIVirtualKeyboard::DelChar() {
    m_dwTextLen = m_dwTextLen ? m_dwTextLen - 1 : 0;
    UpdateText();
}

// 0x0021493c: ZGUIVirtualKeyboard::GetText (196 bytes)
zstring ZGUIVirtualKeyboard::GetText() {
    char szTmp[256];
    uint32 dwPos = 0;
    for (uint32 i = 0; i < m_dwTextLen; i++) {
        dwPos += UTC4ToUTF8(reinterpret_cast<unsigned char *>(szTmp) + dwPos, m_utc4Text[i]);
    }
    szTmp[dwPos] = 0;
    return zstring(szTmp);
}

// 0x00214a00: ZGUIVirtualKeyboard::Done (8 bytes)
void ZGUIVirtualKeyboard::Done(ZXMLGUISystem *pGUI) {}

// 0x00214a08: ZGUIVirtualKeyboard::Click (1424 bytes)
void ZGUIVirtualKeyboard::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT) {
        switch (m_eMode) {
        case MODE_ALPHABET:
            m_fSmallButtonHighLight = 0.2f;
            m_pWinGroup_ButtonSmallHighLight->Hide(false);
            AddChar(m_bCaps ? TEXTMAP_CAPS[m_dwPosSmallY * 10 + m_dwPosSmallX] : TEXTMAP_NORMAL[m_dwPosSmallY * 10 + m_dwPosSmallX]);
            break;
        case MODE_CONTROL:
            if (m_dwPosBigY != 0) {
                m_fBigButtonHighLight = 0.2f;
                m_pWinGroup_ButtonBigHighLight->Hide(false);
            }
            if (m_dwPosBigY == 0) {
                m_bCaps = (m_bCaps == false);
            }
            if (m_dwPosBigY == 1) {
                if (m_dwTextLen != 0) {
                    AddChar(' ');
                }
            }
            if (m_dwPosBigY == 2) {
                DelChar();
            }
            if (m_dwPosBigY == 3) {
                Done(pGUI);
            }
            break;
        }
    }

    switch (m_eMode) {
    case MODE_ALPHABET:
        if (eEvent == eZW_DOWN) {
            m_dwPosSmallY = m_dwPosSmallY < 7 ? m_dwPosSmallY + 1 : 0;
        }
        if (eEvent == eZW_UP) {
            m_dwPosSmallY = m_dwPosSmallY != 0 ? m_dwPosSmallY - 1 : 7;
        }
        if (eEvent == eZW_RIGHT) {
            m_dwPosSmallX = m_dwPosSmallX < 9 ? m_dwPosSmallX + 1 : 0;
            if (m_dwPosSmallX == 0) {
                m_eMode = MODE_CONTROL;
                m_dwPosBigY = m_dwPosSmallY >> 1;
            }
        }
        if (eEvent == eZW_LEFT) {
            m_dwPosSmallX = m_dwPosSmallX != 0 ? m_dwPosSmallX - 1 : 9;
            if (m_dwPosSmallX == 9) {
                m_eMode = MODE_CONTROL;
                m_dwPosBigY = m_dwPosSmallY >> 1;
            }
        }
        break;
    case MODE_CONTROL:
        if (eEvent == eZW_DOWN) {
            m_dwPosBigY = m_dwPosBigY < 3 ? m_dwPosBigY + 1 : 0;
        }
        if (eEvent == eZW_UP) {
            m_dwPosBigY = m_dwPosBigY != 0 ? m_dwPosBigY - 1 : 3;
        }
        if (eEvent == eZW_RIGHT) {
            m_eMode = MODE_ALPHABET;
            m_dwPosSmallX = 0;
            uint32 i = m_dwPosBigY * 2;
            m_dwPosSmallY = i == m_dwPosSmallY || i + 1 == m_dwPosSmallY ? m_dwPosSmallY : i;
        }
        if (eEvent == eZW_LEFT) {
            m_eMode = MODE_ALPHABET;
            m_dwPosSmallX = 9;
            uint32 i = m_dwPosBigY * 2;
            m_dwPosSmallY = i == m_dwPosSmallY || i + 1 == m_dwPosSmallY ? m_dwPosSmallY : i;
        }
        break;
    }

    switch (m_eMode) {
    case MODE_ALPHABET:
        m_pWinGroup_ButtonSmall->Hide(false);
        m_pWinGroup_ButtonBig->Hide(true);
        m_pWinGroup_ButtonSmallHighLight->SetPos(69 + m_dwPosSmallX * 27, 42 + m_dwPosSmallY * 27, 0.0f);
        m_pWinGroup_ButtonSmall->SetPos(69 + m_dwPosSmallX * 27, 42 + m_dwPosSmallY * 27, 0.0f);
        break;
    case MODE_CONTROL:
        m_pWinGroup_ButtonSmall->Hide(true);
        m_pWinGroup_ButtonBig->Hide(false);
        m_pWinGroup_ButtonBig->SetPos(14.0f, 40 + m_dwPosBigY * 54, 0.0f);
        m_pWinGroup_ButtonBigHighLight->SetPos(14.0f, 40 + m_dwPosBigY * 54, 0.0f);
        break;
    }

    if (m_bCaps) {
        m_pWinGroup_BackgroundNormal->Hide(true);
        m_pWinGroup_BackgroundCaps->Hide(false);
        m_pWinGroup_ButtonBigHighLightCaps->Hide(false);
    } else {
        m_pWinGroup_BackgroundNormal->Hide(false);
        m_pWinGroup_BackgroundCaps->Hide(true);
        m_pWinGroup_ButtonBigHighLightCaps->Hide(true);
    }
}

// 0x00214f98: ZGUIVirtualKeyboard::Update (268 bytes)
void ZGUIVirtualKeyboard::Update(bool bPushed) {
    if (m_fSmallButtonHighLight > 0.0f) {
        m_fSmallButtonHighLight -= g_pSysInterface->m_fActualTimeDelta;
        if (m_fSmallButtonHighLight <= 0.0f) {
            m_pWinGroup_ButtonSmallHighLight->Hide(true);
        }
    }
    if (m_fBigButtonHighLight > 0.0f) {
        m_fBigButtonHighLight -= g_pSysInterface->m_fActualTimeDelta;
        if (m_fBigButtonHighLight <= 0.0f) {
            m_pWinGroup_ButtonBigHighLight->Hide(true);
        }
    }
    m_fCursorTime -= g_pSysInterface->m_fActualTimeDelta;
    if (m_fCursorTime <= 0.0f) {
        m_bCursor = (m_bCursor == false);
        m_pWinGroup_Cursor->Hide(m_bCursor);
        m_fCursorTime = m_bCursor ? 0.1f : 0.3f;
    }
}

// 0x0044da60: IGUIElement::SetFocus (8 bytes)
bool IGUIElement::SetFocus(bool bForce) { return false; }

