#include "engine/zwindows/xmlinterface/windows/standardwindow.h"
#include "engine/zwindows/xmlinterface/elements/guigroup.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"

// 0x00225f18: ZStandardWindow::ZStandardWindow (80 bytes)
ZStandardWindow::ZStandardWindow(ZMenuElements *pMenuElements)
    : IWindowInterface(pMenuElements) {
    m_vecCurrentElements.m_iSize = 0;
    m_iAlignmentId = 0;
    m_bDialogWindow = false;
    m_bTRCWindow = false;
    m_iTRCPriority = 0;
}

// 0x00225fb8: ZStandardWindow::OpenWindow (500 bytes)
void ZStandardWindow::OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) {
    IWindowInterface::OpenWindow(pResourceManager, bPushWindow, pParent, bGrapFocus);
    m_vecCurrentElements.m_iSize = 0;
    V2 v2Pos = { 0.0f, 0.0f };
    std::vectorS<IGUIElement *, 44> CurrentList;
    CurrentList.m_iSize = 0;
    ZElementExtraInfo *it = m_vecGUIElementExtraInfo.begin();
    ZGUIElementLink GUIElementLink;
    ZGUIElementLink *pElementLink = &GUIElementLink;
    while (it != m_vecGUIElementExtraInfo.end()) {
        CurrentList.m_iSize = 0;
        ENavigation eCurrentNavigation = it->GetNavigation();
        int32 iCurrentAlignmentId = it->GetNavigationId();
        do {
            if (it->m_pGUIElement->Use()) {
                CurrentList.push_back(it->m_pGUIElement);
                m_vecCurrentElements.push_back(it->m_pGUIElement);
            }
            it++;
        } while (it != m_vecGUIElementExtraInfo.end() && it->GetNavigationId() == iCurrentAlignmentId);
        GUIElementLink = SetupGUIElements(v2Pos, eCurrentNavigation, CurrentList, pResourceManager, pParent, pElementLink);
    }
    if (bGrapFocus) {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->SetFocus();
        SetFirstFocus(m_vecCurrentElements);
    }
}

// 0x002261ac: ZStandardWindow::CloseWindow (152 bytes)
void ZStandardWindow::CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow) {
    IWindowInterface::CloseWindow(pResourceManager, bPopWindow);
    for (IGUIElement **ppElement = m_vecCurrentElements.begin(); ppElement != m_vecCurrentElements.end();) {
        (*ppElement++)->ReleaseResources(pResourceManager);
    }
    m_vecCurrentElements.m_iSize = 0;
}

// 0x00226244: ZStandardWindow::Update (188 bytes)
bool ZStandardWindow::Update(int iFocusId) {
    bool bFocusFound = false;
    for (IGUIElement **ppElement = m_vecCurrentElements.begin(); ppElement != m_vecCurrentElements.end(); ppElement++) {
        (*ppElement)->Update(false);
        if ((*ppElement)->m_iIndex == (iFocusId & IGUIElement::ELEMENT_INDEX_MASK)) {
            bFocusFound = true;
        }
    }
    return bFocusFound;
}

// 0x00226300: ZStandardWindow::Cancel (24 bytes)
void ZStandardWindow::Cancel() {
    CallCancel(m_vecCurrentElements);
}

// 0x00226318: ZStandardWindow::Invalidate (128 bytes)
void ZStandardWindow::Invalidate() {
    for (IGUIElement **ppElement = m_vecCurrentElements.begin(); ppElement != m_vecCurrentElements.end();) {
        (*ppElement++)->Invalidate();
    }
}

// 0x00226398: ZStandardWindow::addElement (408 bytes)
void ZStandardWindow::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "GuiElement") == 0) {
        m_vecGUIElementExtraInfo.push_back(
            ZElementExtraInfo(static_cast<IGUIElement *>(pGUIBase), m_eNavigation, m_iAlignmentId));
    }
    if (strcmp(tagName, "Navigation") == 0) {
        ZGUIGroup *pGroup = static_cast<ZGUIGroup *>(pGUIBase);
        const std::vectorS<IGUIElement *, 16> &group = pGroup->m_Group;
        ENavigation eNavigation = pGroup->m_eNavigation;
        m_iAlignmentId++;
        for (IGUIElement *const *it = group.begin(); it != group.end(); it++) {
            m_vecGUIElementExtraInfo.push_back(ZElementExtraInfo(*it, eNavigation, m_iAlignmentId));
        }
    }
}

// 0x00226530: ZStandardWindow::readParams (116 bytes)
void ZStandardWindow::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IWindowInterface::readParams(atts, pMenuElements);
    ReadBool(m_bDialogWindow, atts, "Dialog", false);
    ReadBool(m_bTRCWindow, atts, "TRC", false);
    ReadInt(m_iTRCPriority, atts, "TRCPrioritry");
}

// 0x0044e734: ZStandardWindow::GrapFocus (24 bytes)
void ZStandardWindow::GrapFocus() {
    SetFirstFocus(m_vecCurrentElements);
}

// 0x0044e74c: ZStandardWindow::IsDialog (8 bytes)
bool ZStandardWindow::IsDialog() const {
    return m_bDialogWindow;
}

// 0x0044e754: ZStandardWindow::IsTRC (8 bytes)
bool ZStandardWindow::IsTRC() const {
    return m_bTRCWindow;
}

// 0x0044e75c: ZStandardWindow::GetTRCPriority (8 bytes)
int ZStandardWindow::GetTRCPriority() const {
    return m_iTRCPriority;
}

// 0x0044e764: ZStandardWindow::GetCurrentElements (12 bytes)
const std::vectorS<IGUIElement *, 44> *ZStandardWindow::GetCurrentElements() const {
    return &m_vecCurrentElements;
}
