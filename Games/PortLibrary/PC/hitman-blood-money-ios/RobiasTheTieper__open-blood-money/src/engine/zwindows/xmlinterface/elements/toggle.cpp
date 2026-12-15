#include "engine/zwindows/xmlinterface/elements/toggle.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/gamedata.h"
#include "engine/audio/sounddefowner.h"
#include "hitman3/gui/osdsound.h"
#include "engine/enginedata/locale.h"

// 0x002197ec: ZToggle::Setup (352 bytes)
ZGUIElementLink ZToggle::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZOption::Setup(v2Pos, pResourceManager, pParent);
    m_pZButton = pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, m_iIndex, 0, 0,
        m_eAlignment, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, ZResourceManager::FT_MENU, true, false);
    OptionChanged();
    V2 v2Size;
    bool bUseGetSize = true;
    if (m_pButtonGraphic) {
        m_pButtonGraphic->GetButtonSize(v2Size);
        if (v2Size[0] != 0.0f) {
            bUseGetSize = false;
        }
    }
    if (bUseGetSize) {
        GetSize(m_pZButton, v2Size);
    }
    SetActive(m_bActive);
    return ZGUIElementLink(v2Size[0], v2Size[1], m_pZButton);
}

// 0x0021994c: ZToggle::ReleaseResources (48 bytes)
void ZToggle::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseButton(m_pZButton);
    m_pZButton = 0;
}

// 0x0021997c: ZToggle::OptionChanged (168 bytes)
void ZToggle::OptionChanged() {
    zstring sText;
    const char *pszLabel = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
    sText.format("%s: %i", pszLabel, GetOptionValue());
    m_pZButton->SetText(sText.c_str());
}

// 0x00219a24: ZToggle::SelectUp (96 bytes)
void ZToggle::SelectUp() {
    int32 iValue = GetOptionValue();
    ToggleUp(iValue);
    SetOptionValue(iValue);
    OptionChanged();
}

// 0x00219a84: ZToggle::SelectDown (96 bytes)
void ZToggle::SelectDown() {
    int32 iValue = GetOptionValue();
    ToggleDown(iValue);
    SetOptionValue(iValue);
    OptionChanged();
}

// 0x00219ae4: ZToggle::Click (156 bytes)
void ZToggle::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    switch (eEvent) {
    case eZW_RIGHT:
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Select);
    case eZW_SELECT:
        SelectUp();
        break;
    case eZW_LEFT:
    case eZW_RBUTTON:
        g_pGameData->GetAudioOSDInterface().PlaySound(OSDSND_Select);
        SelectDown();
        break;
    }
}

// 0x00219b80: ZToggle::ToggleUp (48 bytes)
void ZToggle::ToggleUp(int32 &iValue) {
    iValue += m_iStep;
    if (m_iUpperBound < iValue) {
        iValue = m_iLowerBound;
    }
}

// 0x00219bb0: ZToggle::ToggleDown (48 bytes)
void ZToggle::ToggleDown(int32 &iValue) {
    iValue -= m_iStep;
    if (iValue < m_iLowerBound) {
        iValue = m_iUpperBound;
    }
}

// 0x00219be0: ZToggle::SetFocus (96 bytes)
bool ZToggle::SetFocus(bool bForce) {
    if (!m_pZButton) {
        return false;
    }
    if (!m_bTakeFocus) {
        return false;
    }
    m_pZButton->GetSystem()->SetFocusedControl(m_pZButton);
    return true;
}

// 0x00219c40: ZToggle::readParams (68 bytes)
void ZToggle::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOption::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
}

// 0x00219c84: ZToggle::SetActive (76 bytes)
void ZToggle::SetActive(bool bActive) {
    m_bActive = bActive;
    if (bActive) {
        m_pZButton->Enable();
    } else {
        m_pZButton->Disable();
    }
}

