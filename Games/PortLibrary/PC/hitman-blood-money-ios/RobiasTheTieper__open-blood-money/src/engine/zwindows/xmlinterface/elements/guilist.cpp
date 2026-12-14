#include "engine/zwindows/xmlinterface/elements/guilist.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/interface.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "openblood/crt.h"

// 0x00216850: ZGUIList::ZGUIList (368 bytes)
ZGUIList::ZGUIList()
    : m_iIdTop(0),
      m_iLineDistance(-1),
      m_iLastFocusId(-1),
      m_iLastButtonFocus(0),
      m_pWinBorderGraphic(0),
      m_pDataInterface(0),
      m_bUseTemplate(false),
      m_iNumOfVisibleButtons(-1),
      m_pBorderGraphic(0),
      m_pButtonBorder(0),
      m_pIconColorSet(0),
      m_bListFocus(false),
      m_bInvalidate(false),
      m_bDisabled(false),
      m_bLinkOut(false),
      m_bPlaceArrowsButtonRight(false),
      m_bUseDoubleArrowPos(false) {
    m_szInterface[0] = 0;
    m_szBorderName[0] = 0;
    for (int32 i = 0; i < MAX_VISIBLE_ROWS; i++) {
        m_paButtons[i] = 0;
    }
    m_iControlPrompt = SELECT | SCROLL;
    m_v2Size[0] = 300.0f;
    m_v2Size[1] = 300.0f;
    m_paArrowButtons[ARROW_UP] = 0;
    m_paArrowButtons[ARROW_DOWN] = 0;
    m_paBorderGraphicArrows[ARROW_UP] = 0;
    m_paBorderGraphicArrows[ARROW_DOWN] = 0;
    m_v2ArrowsPos[0] = 0.0f;
    m_v2ArrowsPos[1] = 0.0f;
}

// 0x002169c0: ZGUIList::Update (384 bytes)
void ZGUIList::Update(bool bPushed) {
    REF rValue = CComRead(g_pEngineData->GetSceneCom(), "MenuZWindows");
    ZWINDOWS *pZWindows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rValue));
    if (pZWindows) {
        ZWINGROUP *pWinGroup = pZWindows->GetFocusedControl();
        m_pDataInterface->Update();
        for (int32 i = 0; i < m_iNumOfButtonsUsed; i++) {
            if (pWinGroup == m_paButtons[i]) {
                m_iLastButtonFocus = i;
                int32 iId = i + m_iIdTop;
                if (iId != m_iLastFocusId) {
                    m_iLastFocusId = iId;
                    m_pDataInterface->FocusChanged(iId);
                }
            } else {
                int32 iSelectedItem = m_pDataInterface->GetSelectedItem();
                if (iSelectedItem != -1) {
                    if (iSelectedItem == i + m_iIdTop) {
                        m_paButtons[i]->SetState(CONTROLSTATE_PUSHED);
                    } else {
                        m_paButtons[i]->SetState(CONTROLSTATE_NORMAL);
                    }
                }
            }
        }
    }
    if (m_iNumOfButtonsUsed < m_pDataInterface->GetNumOfElements()) {
        m_iControlPrompt = SELECT | SCROLL;
    } else {
        m_iControlPrompt = SELECT;
    }
}

static inline void PlayListScrollSound() {
    g_pGameData->GetSoundDefOSD()->PlaySound(OSDSND_Scroll);
    g_pGameData->GetSoundDefOSD()->AllowSounds();
}

// 0x00216b40: ZGUIList::Click (588 bytes)
void ZGUIList::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent == eZW_SELECT && iSubCommand == LIST_BORDER) {
        m_pButtonBorder->GetSystem()->SetFocusedControl(m_paButtons[0]);
        return;
    }
    if (m_pButtonBorder && eEvent == eZW_SELECT2) {
        m_pButtonBorder->GetSystem()->SetFocusedControl(m_pButtonBorder);
        return;
    }
    if (eEvent == eZW_MISC1) {
        m_pDataInterface->Enable(iSubCommand + m_iIdTop);
        return;
    }
    if (iSubCommand == m_iNumOfButtonsUsed - 1
        && m_iIdTop < m_pDataInterface->GetNumOfElements() - m_iNumOfButtonsUsed
        && eEvent == eZW_DOWN
        && m_iLastButtonFocus == iSubCommand) {
        PlayListScrollSound();
        m_iIdTop++;
        SetupTextOnButtons();
        return;
    }
    if (iSubCommand == 0
        && m_iIdTop > 0
        && eEvent == eZW_UP
        && m_iLastButtonFocus == 0) {
        PlayListScrollSound();
        m_iIdTop--;
        SetupTextOnButtons();
        return;
    }
    if (iSubCommand == LIST_SCROLL_DOWN && eEvent == eZW_SELECT) {
        if (m_iIdTop < m_pDataInterface->GetNumOfElements() - m_iNumOfButtonsUsed) {
            m_iIdTop++;
            SetupTextOnButtons();
        }
        return;
    }
    if (iSubCommand == LIST_SCROLL_UP && eEvent == eZW_SELECT) {
        if (m_iIdTop > 0) {
            m_iIdTop--;
            SetupTextOnButtons();
        }
        return;
    }
    m_pDataInterface->Click(iSubCommand + m_iIdTop, eEvent);
}

inline void ZGUIGroup::GetSize(V2 &v2Size) {
    v2Size[0] = m_v2Size[0];
    v2Size[1] = m_v2Size[1];
}

// 0x00216d8c: ZGUIList::Setup (2216 bytes)
ZGUIElementLink ZGUIList::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pResourceManager = pResourceManager;
    m_pParent = pParent;
    v2copy(m_v2DefaultPos, v2Pos);
    const char *pszInterface = GetName();
    if (m_szInterface[0]) {
        pszInterface = m_szInterface;
    }
    m_pDataInterface = g_pGameData->m_pMenuElements->GetListDataInterface(pszInterface);
    m_pDataInterface->SetWindow(m_sWindow);
    m_pDataInterface->Setup();
    if (m_szBorderName[0]) {
        m_pWinBorderGraphic = pResourceManager->GetGraphic(v2Pos, m_pColorSet, pParent, m_szBorderName, ZResourceManager::ELEFT, -1);
    }
    if (!m_bInvalidate) {
        if (m_pBorderGraphic) {
            m_pButtonBorder = pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, GenerateSubId(LIST_BORDER),
                0, 0, ZResourceManager::ELEFT, m_pBorderGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
        }
        if (m_paBorderGraphicArrows[ARROW_UP]) {
            m_paArrowButtons[ARROW_UP] = m_pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, GenerateSubId(LIST_SCROLL_UP),
                0, 0, ZResourceManager::ELEFT, m_paBorderGraphicArrows[ARROW_UP], CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
        }
        if (m_paBorderGraphicArrows[ARROW_DOWN]) {
            m_paArrowButtons[ARROW_DOWN] = m_pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, GenerateSubId(LIST_SCROLL_DOWN),
                0, 0, ZResourceManager::ELEFT, m_paBorderGraphicArrows[ARROW_DOWN], CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
        }
    }
    V2 v2ElementPos = { v2Pos[0], v2Pos[1] };
    m_iNumOfButtonsUsed = m_pDataInterface->GetNumOfElements();
    int32 iMaxNumberOfButtons = m_pDataInterface->GetMaxNumOfButtons();
    if (m_iNumOfVisibleButtons != -1) {
        iMaxNumberOfButtons = m_iNumOfVisibleButtons;
    }
    if (iMaxNumberOfButtons < m_iNumOfButtonsUsed) {
        m_iNumOfButtonsUsed = iMaxNumberOfButtons;
    }
    int32 iWantedNumberOfButtons = m_iNumOfButtonsUsed;
    m_iNumOfButtonsUsed = 0;
    IWindowInterface *pTopWindow = g_pGameData->m_pMenuElements->m_pXMLGUISystem->GetTopWindow();
    if (pTopWindow->GetTopSubWindow()) {
        pTopWindow = pTopWindow->GetTopSubWindow();
    }
    ZFONT *pFont = pResourceManager->GetFont(m_eFontType);
    int32 iLineDistance = m_iLineDistance;
    if (iLineDistance == -1) {
        iLineDistance = pFont->GetMaxHeight() + pTopWindow->GetLineSpace();
    }
    V2 v2ArrowSize;
    v2ArrowSize[0] = 0.0f;
    v2ArrowSize[1] = 0.0f;
    if (m_paBorderGraphicArrows[ARROW_UP] && !m_bPlaceArrowsButtonRight) {
        m_paBorderGraphicArrows[ARROW_UP]->GetButtonSize(v2ArrowSize);
        v2ElementPos[1] += v2ArrowSize[1] + iLineDistance;
    }
    uint32 iAvailableStates = CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS;
    if (m_bDisabled) {
        iAvailableStates = CONTROLSTATE_DISABLED;
    }
    // Ignored data rows advance the line index without consuming a button.
    int32 iCurrentLine = 0;
    while (m_iNumOfButtonsUsed < iWantedNumberOfButtons) {
        if (!m_pDataInterface->IgnoreLineInGUI(iCurrentLine)) {
            int32 iSubId = GenerateSubId(m_iNumOfButtonsUsed);
            if (m_bUseTemplate) {
                V2 v2Size;
                m_ListTemplate.GetSize(v2Size);
                iLineDistance = static_cast<int32>(v2Size[1]);
                V2 v2CurrentPos;
                v2CurrentPos[0] = v2Pos[0];
                v2CurrentPos[1] = v2Pos[1] + static_cast<float>(iLineDistance / 2 + iCurrentLine * iLineDistance);
                m_paButtons[m_iNumOfButtonsUsed] = pResourceManager->GetButton(v2CurrentPos, m_pColorSet, pParent, iSubId, 0, 0, m_eAlignment, m_pButtonGraphic, 0, ZResourceManager::FT_MENU, false, false);
                m_paButtons[m_iNumOfButtonsUsed]->SetAvailibleStates(iAvailableStates);
                const std::vectorS<IGUIElement *, 16> &Group = m_ListTemplate.GetGroup();
                for (int32 j = 0; j < static_cast<int32>(Group.size()); j++) {
                    V2 v2Pos;
                    Group[j]->GetPos(v2Pos);
                    pResourceManager->AddAdditionalLineObjs(&m_VecLineObjects[m_iNumOfButtonsUsed][j], v2Pos, Group[j]->GetColorSet(), m_paButtons[m_iNumOfButtonsUsed], Group[j]->GetAlignment(), iAvailableStates, Group[j]->GetFontType(), Group[j]->UseShadow());
                }
            } else {
                m_paButtons[m_iNumOfButtonsUsed] = pResourceManager->GetButton(v2ElementPos, m_pColorSet, pParent, iSubId, &m_VecCheckedWinObjs[iCurrentLine], &m_VecUncheckedWinObjs[iCurrentLine], m_eAlignment, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
                v2ElementPos[1] += iLineDistance;
            }
            if (m_iNumOfButtonsUsed > 0) {
                LinkVertical(m_paButtons[m_iNumOfButtonsUsed - 1], m_paButtons[m_iNumOfButtonsUsed]);
            }
            if (m_bDisabled) {
                m_paButtons[m_iNumOfButtonsUsed]->SetState(CONTROLSTATE_DISABLED);
            }
            m_iNumOfButtonsUsed++;
        }
        iCurrentLine++;
    }
    if (!m_bInvalidate) {
        m_iIdTop = 0;
        m_iLastFocusId = -1;
        if (m_paArrowButtons[ARROW_DOWN] && !m_bPlaceArrowsButtonRight) {
            V3 v3DownPos = { v2Pos[0], v2ElementPos[1], 0.0f };
            m_paArrowButtons[ARROW_DOWN]->SetPos(v3DownPos);
        }
    }
    if (m_bPlaceArrowsButtonRight) {
        if (m_paArrowButtons[ARROW_UP] && m_paArrowButtons[ARROW_DOWN]) {
            V3 v3ButtonPos = { m_v2ArrowsPos[0], m_v2ArrowsPos[1], 0.0f };
            v3ButtonPos[0] += m_v2DefaultPos[0];
            v3ButtonPos[1] += m_v2DefaultPos[1];
            m_paArrowButtons[ARROW_UP]->SetPos(v3ButtonPos);
            if (m_bUseDoubleArrowPos) {
                V3 v3ButtonPos2 = { m_v2ArrowsPos2[0], m_v2ArrowsPos2[1], 0.0f };
                v3ButtonPos2[0] += m_v2DefaultPos[0];
                v3ButtonPos2[1] += m_v2DefaultPos[1];
                m_paArrowButtons[ARROW_DOWN]->SetPos(v3ButtonPos2);
            } else {
                m_paBorderGraphicArrows[ARROW_UP]->GetButtonSize(v2ArrowSize);
                v3ButtonPos[1] += v2ArrowSize[1];
                m_paArrowButtons[ARROW_DOWN]->SetPos(v3ButtonPos);
            }
        }
    }
    SetupTextOnButtons();
    V2 v2Size = { 0.0f, 0.0f };
    if (m_pWinBorderGraphic) {
        GetSize(m_pWinBorderGraphic, v2Size);
        v2Size[1] += 10.0f;
    } else if (m_pButtonBorder) {
        GetSize(m_pButtonBorder, v2Size);
        v2Size[1] += 10.0f;
    } else {
        v2Size[0] = 0.0f;
        v2Size[1] = static_cast<float>(m_iNumOfButtonsUsed * iLineDistance);
        if (m_paArrowButtons[ARROW_UP]) {
            v2Size[1] += v2ArrowSize[1] + iLineDistance;
        }
        if (m_paArrowButtons[ARROW_DOWN]) {
            v2Size[1] += v2ArrowSize[1] + iLineDistance;
        }
    }
    if (m_bLinkOut) {
        return ZGUIElementLink(v2Size[0], v2Size[1], m_paButtons[0], m_paButtons[m_iNumOfButtonsUsed - 1]);
    }
    return ZGUIElementLink(v2Size[0], v2Size[1], m_pButtonBorder);
}

// 0x00217634: ZGUIList::ReleaseResources (236 bytes)
void ZGUIList::ReleaseResources(ZResourceManager *pResourceManager) {
    for (int32 i = 0; i < MAX_VISIBLE_ROWS; i++) {
        pResourceManager->ReleaseButton(m_paButtons[i]);
        m_paButtons[i] = 0;
        for (int32 j = 0; j < NUM_OF_COLUMNS; j++) {
            m_VecLineObjects[i][j].clear();
        }
    }
    pResourceManager->ReleaseGraphic(m_pWinBorderGraphic);
    m_pDataInterface->Close();
    if (!m_bInvalidate) {
        pResourceManager->ReleaseButton(m_paArrowButtons[ARROW_UP]);
        pResourceManager->ReleaseButton(m_paArrowButtons[ARROW_DOWN]);
        pResourceManager->ReleaseButton(m_pButtonBorder);
        m_pButtonBorder = 0;
        m_paArrowButtons[ARROW_UP] = 0;
        m_paArrowButtons[ARROW_DOWN] = 0;
    }
}

// 0x00217720: ZGUIList::SetFocus (340 bytes)
bool ZGUIList::SetFocus(bool bForce) {
    if (m_bDisabled) {
        return false;
    }
    if (m_pButtonBorder && !m_bListFocus) {
        m_pButtonBorder->GetSystem()->SetFocusedControl(m_pButtonBorder);
        return true;
    }
    int32 iFocus = m_pDataInterface->GetFocus();
    m_iLastFocusId = iFocus;
    if (iFocus < m_iIdTop || iFocus >= m_iIdTop + m_iNumOfButtonsUsed) {
        m_iIdTop = iFocus;
        if (m_pDataInterface->GetNumOfElements() - m_iNumOfButtonsUsed < m_iIdTop) {
            m_iIdTop = m_pDataInterface->GetNumOfElements() - m_iNumOfButtonsUsed;
        }
        SetupTextOnButtons();
    }
    m_iLastButtonFocus = m_iLastFocusId - m_iIdTop;
    if (m_paButtons[m_iLastButtonFocus]) {
        m_paButtons[m_iLastButtonFocus]->GetSystem()->SetFocusedControl(m_paButtons[m_iLastButtonFocus]);
        return true;
    }
    return false;
}

// 0x00217874: ZGUIList::readParams (520 bytes)
void ZGUIList::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_szBorderName, "Border", atts);
    ReadText(m_sWindow, "Window", atts);
    ReadText(m_szInterface, "Interface", atts);
    ReadInt(m_iLineDistance, atts, "LineDistance");
    ReadInt(m_iNumOfVisibleButtons, atts, "NumVisibleButtons");
    ReadV2(m_v2Size, atts, "Size");
    ReadBool(m_bListFocus, atts, "ListFocus", false);
    ReadBool(m_bDisabled, atts, "Disabled", false);
    ReadBool(m_bLinkOut, atts, "LinkOut", false);
    ReadBool(m_bPlaceArrowsButtonRight, atts, "PlaceArrowsButtonRight", false);
    ReadV2(m_v2ArrowsPos, atts, "ArrowsPos");
    ReadV2(m_v2ArrowsPos2, atts, "ArrowsPos2");
    ReadBool(m_bUseDoubleArrowPos, atts, "UseDoubleArrowPos", false);
    const char *pszValue = GetAttr(atts, "ButtonGraphicBorder", false);
    if (pszValue) {
        m_pBorderGraphic = pMenuElements->GetButtonGraphic(pszValue);
    }
    pszValue = GetAttr(atts, "IconColorSet", false);
    if (!pszValue) {
        pszValue = "Default";
    }
    m_pIconColorSet = pMenuElements->GetColorSet(pszValue);
    pszValue = GetAttr(atts, "ButtonGraphicUp", false);
    if (pszValue) {
        m_paBorderGraphicArrows[ARROW_UP] = pMenuElements->GetButtonGraphic(pszValue);
    }
    pszValue = GetAttr(atts, "ButtonGraphicDown", false);
    if (pszValue) {
        m_paBorderGraphicArrows[ARROW_DOWN] = pMenuElements->GetButtonGraphic(pszValue);
    }
}

// 0x00217a7c: ZGUIList::SetupTextOnButtons (944 bytes)
void ZGUIList::SetupTextOnButtons() {
    int32 iNumOfSubIds;
    int32 i;
    int32 j;
    if (m_bUseTemplate) {
        iNumOfSubIds = m_ListTemplate.GetGroup().size();
        for (i = 0; i < m_iNumOfButtonsUsed; i++) {
            const char *pszColorSet = m_pDataInterface->GetColorSet(i + m_iIdTop);
            if (pszColorSet) {
                ZColorSet *pColorSet = g_pGameData->GetMenuElements()->GetColorSet(pszColorSet);
                if (pColorSet) {
                    ChangeColorSet(m_paButtons[i], pColorSet);
                }
            }
            m_pResourceManager->ReleaseButtonGraphic(m_paButtons[i]);
            if (m_pButtonGraphic) {
                m_pResourceManager->AddButtonGraphic(m_paButtons[i], m_pButtonGraphic, m_pIconColorSet, ZResourceManager::ELEFT, 0, 0);
            }
            const char *pszButtonGraphic;
            for (j = 0; (pszButtonGraphic = m_pDataInterface->GetButtonGraphicMultiple(i + m_iIdTop, j)) != 0; j++) {
                ZButtonGraphic *pButtonGraphic = g_pGameData->GetMenuElements()->GetButtonGraphic(pszButtonGraphic);
                if (pButtonGraphic) {
                    m_pResourceManager->AddButtonGraphic(m_paButtons[i], pButtonGraphic, m_pIconColorSet, ZResourceManager::ELEFT, 0, 0);
                }
            }
            for (j = 0; j < iNumOfSubIds; j++) {
                zstring sText;
                m_pDataInterface->GetText(i + m_iIdTop, j, sText);
                for (ZLINEOBJ **it = m_VecLineObjects[i][j].begin(); it != m_VecLineObjects[i][j].end(); it++) {
                    (*it)->SetText(sText.c_str());
                }
            }
        }
    } else if (m_iNumOfButtonsUsed > 0) {
        i = 0;
        do {
            zstring sText;
            m_pDataInterface->GetText(i + m_iIdTop, 0, sText);
            m_paButtons[i]->SetText(sText.c_str());
            bool bChecked = m_pDataInterface->GetEnabled(i + m_iIdTop);
            SetChecked(bChecked, &m_VecCheckedWinObjs[i], &m_VecUncheckedWinObjs[i]);
            const char *pszColorSet = m_pDataInterface->GetColorSet(i + m_iIdTop);
            ZColorSet *pColorSet = m_pColorSet;
            if (pszColorSet) {
                pColorSet = g_pGameData->GetMenuElements()->GetColorSet(pszColorSet);
            }
            ChangeColorSet(m_paButtons[i], pColorSet);
            i++;
        } while (i < m_iNumOfButtonsUsed);
    }
    if (m_paArrowButtons[ARROW_UP]) {
        m_paArrowButtons[ARROW_UP]->Hide(m_iIdTop == 0);
    }
    if (m_paArrowButtons[ARROW_DOWN]) {
        m_paArrowButtons[ARROW_DOWN]->Hide(m_iIdTop + m_iNumOfButtonsUsed == m_pDataInterface->GetNumOfElements());
    }
}

// 0x00217e2c: ZGUIList::Cancel (40 bytes)
void ZGUIList::Cancel() {
    m_pDataInterface->Cancel();
}

// 0x00217e54: ZGUIList::Invalidate (420 bytes)
void ZGUIList::Invalidate() {
    REF rValue = CComRead(g_pEngineData->GetSceneCom(), "MenuZWindows");
    ZWINDOWS *pZWindows = static_cast<ZWINDOWS *>(ZGEOM::RefToPtr(rValue));
    ZWINGROUP *pWinGroup = pZWindows->GetFocusedControl();
    int32 iButtonId = m_iLastFocusId;
    int32 i;
    for (i = 0; i < m_iNumOfButtonsUsed; i++) {
        if (pWinGroup == m_paButtons[i]) {
            break;
        }
    }
    m_bInvalidate = true;
    ReleaseResources(m_pResourceManager);
    Setup(m_v2DefaultPos, m_pResourceManager, m_pParent);
    m_bInvalidate = false;
    if (m_iIdTop + m_iNumOfButtonsUsed > m_pDataInterface->GetNumOfElements()) {
        m_iIdTop = 0;
        i = 0;
    }
    SetupTextOnButtons();
    if (m_iNumOfButtonsUsed == 0) {
        return;
    }
    if (m_bDisabled) {
        return;
    }
    if (i >= m_iNumOfButtonsUsed) {
        i = m_iNumOfButtonsUsed - 1;
        m_iLastFocusId = iButtonId;
        m_iLastButtonFocus = i;
    }
    g_pGameData->GetMenuElements()->GetGUISystem()->SetFocus();
    pZWindows->SetFocusedControl(m_paButtons[i]);
}

// 0x00217ff8: ZGUIList::addElement (112 bytes)
void ZGUIList::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "ItemLine") == 0 && !m_bUseTemplate) {
        m_bUseTemplate = true;
        m_ListTemplate = *static_cast<ZGUIGroup *>(pGUIBase);
    }
}

