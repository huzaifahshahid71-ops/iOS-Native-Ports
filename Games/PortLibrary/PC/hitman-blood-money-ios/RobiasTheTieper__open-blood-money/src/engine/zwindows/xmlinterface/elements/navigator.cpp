#include "engine/zwindows/xmlinterface/elements/navigator.h"
#include "openblood/replaceable.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/winsys.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"

// 0x00218068: ZNavigator::ZNavigator (112 bytes)
ZNavigator::ZNavigator() : m_pButton(0), m_iActivateButton(eZW_SELECT) {
    m_bReceiveAllInput = false;
    m_iMoveButton = -1;
    m_bLink = true;
    m_bTakeFocus = true;
    m_bDisable = false;
    m_iType = CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS | CONTROLSTATE_DISABLED;
}

// 0x002180d8: ZNavigator::ZNavigator (112 bytes)

// 0x00218148: ZNavigator::Setup (560 bytes)
ZGUIElementLink ZNavigator::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_pButton = pResourceManager->GetButton(v2Pos, m_pColorSet, pParent, m_iIndex, 0, 0,
        m_eAlignment, m_pButtonGraphic, m_iType, m_eFontType, true, false);
    SetText();
    V2 v2Size;
    bool bUseGetSize = true;
    if (m_pButtonGraphic) {
        m_pButtonGraphic->GetButtonSize(v2Size);
        if (v2Size[0] != 0.0f) {
            bUseGetSize = false;
        }
    }
    if (bUseGetSize) {
        GetSize(m_pButton, v2Size);
    }
    if (m_bReceiveAllInput) {
        g_pGameData->GetMenuElements()->GetGUISystem()->AddRecieveAllInput(this);
    }
    if (m_bDisable) {
        for (ZBaseGeom *pChild = m_pButton->m_pGroupFirst; pChild; pChild = pChild->Next()) {
            ZGEOM *pGeom = pChild->m_pExtraGeom;
            if (IsGeomType<ZWINOBJ>(pGeom)) {
                static_cast<ZWINOBJ *>(pGeom)->SetAnimateAlpha(false);
            }
        }
        return ZGUIElementLink(v2Size[0], v2Size[1]);
    }
    if (m_bLink) {
        return ZGUIElementLink(v2Size[0], v2Size[1], m_pButton);
    }
    return ZGUIElementLink(v2Size[0], v2Size[1]);
}

// 0x00218378: ZNavigator::ForceSetText (80 bytes)
void ZNavigator::ForceSetText(const char *pString) {
    m_sText = zstring(pString);
}

// 0x002183c8: ZNavigator::SetText (188 bytes)
void ZNavigator::SetText() {
    const char *pszText = m_sText.c_str();
    if (!m_sText.empty()) {
        if (*pszText != '%') {
            pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", pszText);
        } else {
            pszText++;
        }
    }
    zstring sText;
    g_pGameData->InsertIconsInText(sText, pszText, false);
    m_pButton->SetText(sText.c_str());
}

// 0x00218484: ZNavigator::ReleaseResources (68 bytes)
void ZNavigator::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseButton(m_pButton);
    m_pButton = 0;
    g_pGameData->GetMenuElements()->GetGUISystem()->RemoveRecieveAllInput(this);
}

// 0x002184c8: ZNavigator::SetFocus (124 bytes)
bool ZNavigator::SetFocus(bool bForce) {
    if (m_pButton && m_bLink && (m_bTakeFocus || bForce)) {
        m_pButton->GetSystem()->SetFocusedControl(m_pButton);
        return true;
    }
    return false;
}

// 0x00218544: ZNavigator::readParams (224 bytes)
OBM_FN void ZNavigator::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadBool(m_bReceiveAllInput, atts, "ReceiveAllInput", false);
    ReadActivateButton(m_iActivateButton, atts, "ActivateButton");
    ReadBool(m_bLink, atts, "Link", false);
    ReadText(m_sMoveFocus, "MoveFocus", atts);
    ReadMoveButton(m_iMoveButton, atts, "MoveButton");
    ReadBool(m_bDisable, atts, "Disable", false);
    ReadBool(m_bTakeFocus, atts, "TakeFocus", false);
}

// 0x00218624: ZNavigator::Click (80 bytes)
void ZNavigator::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (m_iMoveButton == eEvent) {
        IGUIElement *pElement = g_pGameData->GetMenuElements()->GetGUIElement(m_sMoveFocus.c_str());
        if (pElement) {
            pElement->SetFocus(true);
        }
    }
}

