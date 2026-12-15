#include "hitman3/gui/menu/elements/textcredits.h"
#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiotypes/audiotype_wave.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "engine/zwindows/interface.h"
#include "engine/enginedata/locale.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/replaceable.h"

// 0x003c49c0: ZTextCredits::ZTextCredits (180 bytes)
// The member-initialiser order follows the reference's store order, which is
// not the declaration order.
ZTextCredits::ZTextCredits()
    : m_bEndCreditsM13(false), m_bStartCreditsM13(false), m_bReceiveAllInput(true), m_iLineDistance(1), m_iMaxNumOfLinesToUse(13), m_bFrontEndCredits(false), m_iStartLine(0), m_iLineSpace(-5000), m_pszText(0), m_fWidth(400.0f), m_fFadeDownTime(0.0f) {
    m_eAlignment = ZResourceManager::ECENTER;
    for (int i = 0; i < 13; ++i) {
        m_pTextGroups[i] = 0;
    }
    m_bCreditEndSend = false;
}

// 0x003c4a74: ZTextCredits::GetAlphaValue (40 bytes)
int32 ZTextCredits::GetAlphaValue(int iValue, float fScale) {
    int iGrey = static_cast<int>(iValue * fScale);
    return (iGrey << 16) + (iGrey << 8) + iGrey;
}

// 0x003c4a9c: ZTextCredits::Update (1556 bytes)
OBM_FN void ZTextCredits::Update(bool bPushed) {
    float fTime;
    float fLineNumber;
    int iLineNumber;
    float fPart;
    float fPartM1;
    if (m_iLineDistance == 0) {
        return;
    }
    m_fTime += g_pSysInterface->m_fActualTimeDelta / g_pSysInterface->Get_TimeMultiplier();
    fTime = bPushed ? 0.0f : m_fTime;
    if (m_fTime < 0.0f && !m_bScrollForward) {
        m_bScrollForward = true;
        m_fTime = -4.0f;
    }
    fTime = m_fTime;
    if (fTime < 0.0f) {
        fTime = 0.0f;
    }
    m_fFadeUp += g_pSysInterface->m_fActualTimeDelta / g_pSysInterface->Get_TimeMultiplier() * 0.5f;
    if (m_fFadeUp > 1.0f) {
        m_fFadeUp = 1.0f;
    }
    fLineNumber = fTime + fTime;
    iLineNumber = static_cast<int>(fLineNumber);
    fPart = fLineNumber - static_cast<float>(iLineNumber);
    fPartM1 = 1.0f - fPart;
    if (m_bStartCreditsM13 && !m_bCreditEndSend && m_pNotifyTarget != 0
        && static_cast<float>(m_iNumberOfLines) - static_cast<float>(m_iNumOfLinesInUse) * 4.75f < static_cast<float>(iLineNumber)) {
        m_bCreditEndSend = true;
        m_pNotifyTarget->SendCommand(g_pEngineData->RegisterZMsg("CreditsEnd", 0, 0, 0), 0, 0);
    }
    for (int i = 0; i < m_iNumOfLinesInUse; ++i) {
        int iLine = i + iLineNumber;
        bool bPastEnd = iLine > m_iNumberOfLines;
        iLine %= m_iNumberOfLines;
        zstring zsText = zstring(m_apLine[iLine], m_aiLineLength[iLine]);
        if (bPastEnd) {
            m_pTextGroups[i]->SetText("");
        } else if (!zsText.empty() && i + iLineNumber < m_iNumberOfLines) {
            float fFadeValue = 1.0f;
            if (i == 0) {
                fFadeValue = fPartM1;
            } else if (i == m_iNumOfLinesInUse - 1) {
                fFadeValue = fPart;
            }
            fFadeValue *= m_fFadeUp;
            bool bIsName = zsText[0] != '*';
            if (!bIsName) {
                zsText = zsText.substr(1);
            }
            m_pTextGroups[i]->SetAlpha(GetAlphaValue(bIsName ? 0xF6 : 0xB0, fFadeValue));
            m_pTextGroups[i]->SetText(zsText.c_str());
        } else {
            m_pTextGroups[i]->SetText("");
        }
        V3 vSize;
        m_pTextGroups[i]->GetSize(vSize);
        int iPosX = static_cast<int>(m_v2TextStartPos[0] - vSize[0]);
        int iPosY = static_cast<int>(m_v2TextStartPos[1] + (static_cast<float>(i) + fPartM1) * static_cast<float>(m_iLineDistance));
        m_pTextGroups[i]->SetPos(static_cast<float>(iPosX), static_cast<float>(iPosY), 0.0f);
    }
    if (m_bEndCreditsM13 || m_bFrontEndCredits) {
        if (m_iNumberOfLines + 1 < iLineNumber) {
            uint8 Alpha;
            if (m_fFadeDownTime < 0.0f) {
                return;
            }
            if (m_fFadeDownTime == 0.0f) {
                SetAnimateAlphaRecur(g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetCurrentWindowParent(), false);
            }
            Alpha = static_cast<uint8>((1.0f - m_fFadeDownTime * 0.5f) * 255.0f);
            FadeRecur(g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetCurrentWindowParent(), Alpha);
            if (2.0f < m_fFadeDownTime) {
                if (m_bEndCreditsM13) {
                    GetHM3GameData()->GetLevelControl()->MissionCompleted();
                }
                if (m_bFrontEndCredits) {
                    CloseWindow(false);
                }
                m_fFadeDownTime = -1.0f;
            } else {
                m_fFadeDownTime += g_pSysInterface->ActualFrameTimeDelta();
            }
        }
    }
}

// 0x003c50b0: ZTextCredits::readParams (224 bytes)
void ZTextCredits::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadFloat(m_fWidth, atts, "Width");
    ReadInt(m_iMaxNumOfLinesToUse, atts, "LineCount");
    ReadInt(m_iLineSpace, atts, "LineSpace");
    ReadBool(m_bReceiveAllInput, atts, "ReceiveAllInput", false);
    ReadBool(m_bEndCreditsM13, atts, "EndCreditsM13", false);
    ReadBool(m_bStartCreditsM13, atts, "StartCreditsM13", false);
    ReadBool(m_bFrontEndCredits, atts, "FrontEndCredits", false);
}

// 0x003c5190: ZTextCredits::Setup (1120 bytes)
ZGUIElementLink ZTextCredits::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGEOM *pTitleMusic = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic"));
    if (pTitleMusic) {
        ZSoundObject *pTitleMusicSound = static_cast<ZSNDOBJ *>(pTitleMusic)->GetSoundObject();
        if (pTitleMusicSound) {
            pTitleMusicSound->ChangeCon(0, SOUNDCON_AutoDelete);
            pTitleMusicSound->SetFadeTo(3.0f, 0.0f, 0.0f);
            g_pEngineData->GetSceneCom()->SetVal("TitleMusic_PausedTime",
                static_cast<float>(g_pSysInterface->RealTime() - pTitleMusicSound->GetCreateTime() - pTitleMusicSound->GetLatency()) + 3.0f,
                CCOM_TYPE_FLOAT);
        }
    }
    ZGEOM *pCreditsMusic = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CreditsMusic"));
    if (pCreditsMusic) {
        pCreditsMusic->MakeActive();
        ZSoundObject *pCreditsMusicSound = static_cast<ZSNDOBJ *>(pCreditsMusic)->GetSoundObject();
        if (pCreditsMusicSound) {
            pCreditsMusicSound->Start();
            pCreditsMusicSound->SetVolumeAttenuation(0.0f, 0);
            pCreditsMusicSound->ChangeCon(0, SOUNDCON_Paused);
            pCreditsMusicSound->SetFadeIn(1.0f, 2.0f, 1.0f);
        }
    }
    if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->IsWindowPush()) {
        m_fTime = -4.0f;
        m_fFadeUp = 0.0f;
    }
    if (m_bReceiveAllInput) {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->AddRecieveAllInput(this);
    }
    m_pFont = pResourceManager->GetFont(m_eFontType);
    IWindowInterface *pTopWindow = g_pGameData->GetMenuElements()->GetXMLGUISystem()->GetTopWindow();
    if (pTopWindow->GetTopSubWindow() != 0) {
        pTopWindow = pTopWindow->GetTopSubWindow();
    }
    ZFONT *pFont = pResourceManager->GetFont(m_eFontType);
    if (m_iLineSpace == -5000) {
        m_iLineDistance = pFont->GetMaxHeight() + pTopWindow->GetLineSpace();
    } else {
        m_iLineDistance = m_iLineSpace;
    }
    V2 v2TextPos;
    v2TextPos[0] = v2Pos[0] - m_fWidth * 0.5f;
    v2TextPos[1] = v2Pos[1];
    v2copy(m_v2TextStartPos, v2Pos);
    for (int i = 0; i < 13; ++i) {
        m_pTextGroups[i] = pResourceManager->GetTextGroup(v2TextPos, m_pColorSet, pParent, 1 << ZWINOBJ::TYPE_Normal, m_eFontType, true, ZResourceManager::ELEFT);
        v2TextPos[1] += static_cast<float>(m_iLineDistance);
        SetLineWidth(m_pTextGroups[i], static_cast<int>(m_fWidth));
    }
    m_pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    SetText(m_pszText);
    SetupLookupTable();
    m_fFadeDownTime = 0.0f;
    return ZGUIElementLink(m_fWidth, v2TextPos[1] - v2Pos[1]);
}

// 0x003c55f0: ZTextCredits::ReleaseResources (528 bytes)
OBM_FN void ZTextCredits::ReleaseResources(ZResourceManager *pResourceManager) {
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->RemoveRecieveAllInput(this);
    for (int i = 0; i < 13; ++i) {
        pResourceManager->ReleaseTextGroup(m_pTextGroups[i]);
        m_pTextGroups[i] = 0;
    }
    ZGEOM *pCreditsMusic = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "CreditsMusic"));
    if (pCreditsMusic) {
        ZSoundObject *pObject = static_cast<ZSNDOBJ *>(pCreditsMusic)->GetSoundObject();
        if (pObject) {
            pObject->SoundCon &= ~SOUNDCON_AutoDelete;
            pObject->SetFadeOut(3.0f, 0.0f, 0.0f);
        }
    }
    ZGEOM *pTitleMusic = ZGEOM::RefToPtr(CComRead(g_pEngineData->GetSceneCom(), "TitleMusic"));
    if (pTitleMusic) {
        ZSoundObject *pObject = static_cast<ZSNDOBJ *>(pTitleMusic)->GetSoundObject();
        if (pObject) {
            float titleMusicPausedTime = CComRead(g_pEngineData->GetSceneCom(), "TitleMusic_PausedTime");
            pObject->Start();
            pObject->SetVolumeAttenuation(0.0f, 0);
            const SWave *pWave = pObject->GetWave();
            float fDuration = 0.0f;
            if (pWave) {
                fDuration = pWave->m_fDuration;
            }
            if (0.0f < fDuration) {
                pObject->m_fStartOffset = fast_mod(titleMusicPausedTime, fDuration);
            } else {
                pObject->m_fStartOffset = 0.0f;
            }
            pObject->m_fTimeLeft -= titleMusicPausedTime;
            pObject->SoundCon &= ~SOUNDCON_Paused;
            pObject->SetFadeIn(3.0f, 0.0f, 1.0f);
        }
    }
}

// 0x003c5800: ZTextCredits::SetupLookupTable (128 bytes)
void ZTextCredits::SetupLookupTable() {
    const char *pszText = m_pszText;
    int iCounter = 0;
    while (*pszText != 0) {
        const char *pszLineStart = pszText;
        while (*pszText != '\n' && *pszText != 0) {
            pszText++;
        }
        m_apLine[iCounter] = pszLineStart;
        m_aiLineLength[iCounter] = pszText - pszLineStart;
        iCounter++;
        if (*pszText == '\n') {
            pszText++;
        }
    }
    m_iNumberOfLines = iCounter;
}

// 0x003c5880: ZTextCredits::GetTotalNumOfLines (80 bytes)
int ZTextCredits::GetTotalNumOfLines() {
    int iNumOfLines = 0;
    FormatText(m_sFormattedText, m_pszText, iNumOfLines, m_pFont, static_cast<int>(m_fWidth));
    m_pszText = m_sFormattedText.c_str();
    return iNumOfLines;
}

// 0x003c58d0: ZTextCredits::SetText (60 bytes)
void ZTextCredits::SetText(const char *pszText) {
    m_pszText = pszText;
    m_iTotalNumOfLinesOfText = GetTotalNumOfLines();
    if (m_iTotalNumOfLinesOfText < m_iMaxNumOfLinesToUse) {
        m_iNumOfLinesInUse = m_iTotalNumOfLinesOfText;
    } else {
        m_iNumOfLinesInUse = m_iMaxNumOfLinesToUse;
    }
}

// 0x003c590c: ZTextCredits::Click (32 bytes)
void ZTextCredits::Click(eZWUserEvents eEvent, int32, ZXMLGUISystem *) {
    if (eEvent == eZW_DOWN || eEvent == eZW_UP) {
        m_bScrollForward = eEvent == eZW_DOWN;
    }
}

