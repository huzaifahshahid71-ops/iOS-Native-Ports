#include "engine/zwindows/xmlinterface/windows/componentwindow.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/elements/guigroup.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/gamedata.h"
#include "engine/globals/globals.h"
#include "openblood/crt.h"

// 0x002265a4: ZComponentWindow::ZComponentWindow (160 bytes)
ZComponentWindow::ZComponentWindow(ZMenuElements *pMenuElements)
    : IWindowInterface(pMenuElements) {
    m_v2BrowserOffset[0] = 20.0f;
    m_v2BrowserOffset[1] = 0.0f;
    m_pResourceManager = 0;
    m_pSubwindowParent = 0;
    m_bSubWindowFocus = false;
    m_pParent = 0;
}

// 0x00226644: ZComponentWindow::OpenWindow (500 bytes)
void ZComponentWindow::OpenWindow(ZResourceManager *pResourceManager, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) {
    m_pParent = pParent;
    m_pSubwindowParent = pResourceManager->GetWingroup(pParent);
    IWindowInterface::OpenWindow(pResourceManager, bPushWindow, pParent, bGrapFocus);
    int i = 0;
    for (; i < 2; i++) {
        m_aGUICurrentElements[i].clear();
        for (IGUIElement **it = m_aGUIElements[i].begin(); it != m_aGUIElements[i].end(); ++it) {
            if ((*it)->Use()) {
                m_aGUICurrentElements[i].push_back(*it);
            }
        }
    }
    V2 v2Pos = { 0.0f, 0.0f };
    SetupGUIElements(v2Pos, m_eNavigation, m_aGUICurrentElements[0], pResourceManager, pParent, 0);
    V2 v2BrowserPos;
    v2copy(v2BrowserPos, m_v2BrowserOffset);
    SetupGUIElements(v2BrowserPos, m_eNavigation, m_aGUICurrentElements[1], pResourceManager, pParent, 0);
    if (bGrapFocus) {
        SetFirstFocus(m_aGUICurrentElements[1]);
    }
    m_pResourceManager = pResourceManager;
    if (m_aGUICurrentElements[1].size() != 0) {
        IGUIElement *pGUIElement = m_aGUICurrentElements[1][0];
        if (!g_pSysInterface->m_bUseGameController) {
            PushSubWindow(pGUIElement->GetWindow(), pGUIElement, false, true);
        }
    }
}

// 0x00226838: ZComponentWindow::CloseWindow (324 bytes)
void ZComponentWindow::CloseWindow(ZResourceManager *pResourceManager, bool bPopWindow) {
    IWindowInterface::CloseWindow(pResourceManager, bPopWindow);
    IGUIElement **it;
    for (it = m_aGUICurrentElements[0].begin(); it != m_aGUICurrentElements[0].end(); ++it) {
        (*it)->ReleaseResources(pResourceManager);
    }
    for (it = m_aGUICurrentElements[1].begin(); it != m_aGUICurrentElements[1].end(); ++it) {
        (*it)->ReleaseResources(pResourceManager);
    }
    m_pResourceManager = 0;
    m_bSubWindowFocus = false;
    std::vectorS<IWindowInterface *, 8> &windowStack = m_WindowStack;
    if (windowStack.m_iSize != 0) {
        windowStack[windowStack.m_iSize - 1]->CloseWindow(pResourceManager, bPopWindow);
    }
    m_WindowStack.m_iSize = 0;
    pResourceManager->ReleaseWinGroup(m_pSubwindowParent);
    m_pSubwindowParent = 0;
}

// 0x0022697c: ZComponentWindow::Update (416 bytes)
bool ZComponentWindow::Update(int iFocusId) {
    std::vectorS<IWindowInterface *, 8> &windowStack = m_WindowStack;
    if (windowStack.m_iSize != 0) {
        m_bSubWindowFocus = windowStack[windowStack.m_iSize - 1]->Update(iFocusId);
    }
    for (int i = 0; i < 2; i++) {
        IWindowInterface *pButtomSubWindow = GetButtomSubWindow();
        for (IGUIElement **it = m_aGUICurrentElements[i].begin(); it != m_aGUICurrentElements[i].end(); ++it) {
            bool bButtonIsPushed = false;
            if (i == 1) {
                if (!m_bSubWindowFocus) {
                    if ((*it)->m_iIndex == iFocusId) {
                        PushSubWindow((*it)->GetWindow(), *it, false, true);
                    }
                } else {
                    const char *pszSubwindow = (*it)->GetWindow();
                    if (pButtomSubWindow != 0 && pszSubwindow != 0) {
                        bButtonIsPushed = strcmp(pButtomSubWindow->GetName(), pszSubwindow) == 0;
                    }
                }
            }
            (*it)->Update(bButtonIsPushed);
        }
    }
    return true;
}

// 0x00226b1c: ZComponentWindow::PushSubWindow (364 bytes)
void ZComponentWindow::PushSubWindow(const char *pszName, IGUIElement *pCallbackElement, bool bGrapFocus, bool bResetStack) {
    if (pszName) {
        IWindowInterface *pWindow = g_pGameData->m_pMenuElements->GetWindow(pszName);
        int32 iStackSize = m_WindowStack.size();
        if (bResetStack) {
            if (iStackSize != 0) {
                if (iStackSize != 1 || m_WindowStack[0] != pWindow) {
                    m_WindowStack[iStackSize - 1]->CloseWindow(m_pResourceManager, false);
                    m_WindowStack.m_iSize = 0;
                    iStackSize = 0;
                }
            }
        }
        if (iStackSize != 0) {
            if (m_WindowStack[iStackSize - 1] == pWindow) {
                if (bGrapFocus) {
                    pWindow->GrapFocus();
                    m_bSubWindowFocus = true;
                }
                return;
            }
            m_WindowStack[iStackSize - 1]->CloseWindow(m_pResourceManager, false);
        }
        if (pCallbackElement) {
            pCallbackElement->OpenSubwindow();
        }
        m_WindowStack.push_back(pWindow);
        OpenSubWindow(pWindow, true, m_pSubwindowParent, bGrapFocus);
        if (bGrapFocus) {
            m_bSubWindowFocus = true;
        }
    }
}

// 0x00226c88: ZComponentWindow::PopSubWindow (288 bytes)
bool ZComponentWindow::PopSubWindow() {
    int32 iStackSize = m_WindowStack.m_iSize;
    if (!m_bSubWindowFocus) {
        return false;
    }
    if (iStackSize == 1) {
        IWindowInterface *pWindow = m_WindowStack[0];
        m_bSubWindowFocus = false;
        for (IGUIElement **it = m_aGUICurrentElements[1].begin(); it != m_aGUICurrentElements[1].end(); ++it) {
            if (strcmp(pWindow->GetName(), (*it)->GetWindow()) == 0) {
                (*it)->SetFocus(true);
                return true;
            }
        }
    } else {
        m_WindowStack[iStackSize - 1]->CloseWindow(m_pResourceManager, false);
        OpenSubWindow(m_WindowStack[iStackSize - 2], false, m_pSubwindowParent, true);
        if (m_WindowStack.m_iSize != 0) {
            --m_WindowStack.m_iSize;
        }
    }
    return true;
}

// 0x00226da8: ZComponentWindow::GetButtomSubWindow (24 bytes)
IWindowInterface *ZComponentWindow::GetButtomSubWindow() {
    if (m_WindowStack.m_iSize != 0) {
        return m_WindowStack.m_Data[0];
    }
    return 0;
}

// 0x00226dc0: ZComponentWindow::GetTopSubWindow (40 bytes)
IWindowInterface *ZComponentWindow::GetTopSubWindow() {
    const std::vectorS<IWindowInterface *, 8> &stack = m_WindowStack;
    if (stack.m_iSize != 0) {
        return stack[stack.m_iSize - 1];
    }
    return 0;
}

// 0x00226de8: ZComponentWindow::Cancel (92 bytes)
void ZComponentWindow::Cancel() {
    CallCancel(m_aGUICurrentElements[0]);
    CallCancel(m_aGUICurrentElements[1]);
    IWindowInterface *pTopSubWindow = GetTopSubWindow();
    if (pTopSubWindow) {
        pTopSubWindow->Cancel();
    }
}

// 0x00226e44: ZComponentWindow::addElement (284 bytes)
void ZComponentWindow::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (strcmp(tagName, "Header") == 0) {
        for (IGUIElement *const *it = static_cast<ZGUIGroup *>(pGUIBase)->GetGroup().begin(); it != static_cast<ZGUIGroup *>(pGUIBase)->GetGroup().end(); ++it) {
            m_aGUIElements[0].push_back(*it);
        }
    } else if (strcmp(tagName, "Browser") == 0) {
        ZGUIGroup *pGroup = static_cast<ZGUIGroup *>(pGUIBase);
        for (IGUIElement *const *it = pGroup->GetGroup().begin(); it != pGroup->GetGroup().end(); ++it) {
            IGUIElement *pElement = *it;
            m_aGUIElements[1].push_back(pElement);
        }
    }
}

// 0x00226f60: ZComponentWindow::readParams (68 bytes)
void ZComponentWindow::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IWindowInterface::readParams(atts, pMenuElements);
    ReadV2(m_v2BrowserOffset, atts, "Browser");
}

// 0x00226fa4: ZComponentWindow::OpenSubWindow (172 bytes)
void ZComponentWindow::OpenSubWindow(IWindowInterface *pWindowInterface, bool bPushWindow, ZWINGROUP *pParent, bool bGrapFocus) {
    V2 v2TopLeft;
    pWindowInterface->GetTopLeftPos(v2TopLeft, GetWindowSize());
    float v3Pos[3];
    zmath::vset(v3Pos, v2TopLeft[0], v2TopLeft[1]);
    pParent->SetPos(v3Pos);
    pWindowInterface->OpenWindow(m_pResourceManager, bPushWindow, pParent, bGrapFocus);
}

// 0x00227050: ZComponentWindow::Invalidate (512 bytes)
void ZComponentWindow::Invalidate() {
    ZXMLGUISystem *pXMLGUISystem = g_pGameData->GetMenuElements()->GetXMLGUISystem();
    IGUIElement *pElementInFocus = pXMLGUISystem->GetElementInFocus();
    bool bFoundFocus = false;
    IGUIElement **it;
    for (it = m_aGUICurrentElements[1].begin(); it != m_aGUICurrentElements[1].end(); ++it) {
        (*it)->ReleaseResources(m_pResourceManager);
    }
    m_aGUICurrentElements[1].m_iSize = 0;
    for (it = m_aGUIElements[1].begin(); it != m_aGUIElements[1].end(); ++it) {
        if ((*it)->Use()) {
            m_aGUICurrentElements[1].push_back(*it);
            if ((*it) == pElementInFocus) {
                bFoundFocus = true;
            }
        }
    }
    V2 v2BrowserPos;
    v2copy(v2BrowserPos, m_v2BrowserOffset);
    SetupGUIElements(v2BrowserPos, m_eNavigation, m_aGUICurrentElements[1], m_pResourceManager, m_pParent, 0);
    if (bFoundFocus) {
        pXMLGUISystem->SetFocus();
        pElementInFocus->SetFocus(true);
        IWindowInterface *pWindowInterface = GetTopSubWindow();
        unsigned int iIndex = m_WindowStack.m_iSize - 1;
        m_WindowStack.m_Data[iIndex]->CloseWindow(m_pResourceManager, false);
        if (m_WindowStack.m_iSize != 0) {
            --m_WindowStack.m_iSize;
        }
        PushSubWindow(pWindowInterface->GetName(), 0, false, false);
    }
}

// 0x0044e798: ZComponentWindow::GrapFocus (24 bytes)
void ZComponentWindow::GrapFocus() {
    SetFirstFocus(m_aGUICurrentElements[1]);
}

