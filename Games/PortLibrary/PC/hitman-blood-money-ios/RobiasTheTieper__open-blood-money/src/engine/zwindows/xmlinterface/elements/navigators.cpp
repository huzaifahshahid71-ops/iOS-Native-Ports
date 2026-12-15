#include "engine/zwindows/xmlinterface/elements/navigators.h"
#include "engine/system/sysinterface.h"
#include "engine/zwindows/zbutton.h"
#include "engine/system/debugbreak.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/xmlinterface/windows/windowinterface.h"
#include "openblood/replaceable.h"

// 0x00218674: ZOpenWindow::ZOpenWindow (84 bytes)
ZOpenWindow::ZOpenWindow() : m_bPushOnStack(true), m_bResetStack(false), m_bRollBack(false) {
    m_bKeepRollBackWindow = false;
}

// 0x002186c8: ZOpenWindow::ZOpenWindow (84 bytes)

// 0x0021871c: ZOpenWindow::Click (76 bytes)
OBM_FN void ZOpenWindow::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        Execute();
    }
}

// 0x00218768: ZOpenWindow::Execute (120 bytes)
void ZOpenWindow::Execute() {
    ZXMLGUISystem *pGUI = g_pGameData->GetMenuElements()->GetGUISystem();
    if (m_bRollBack) {
        if (!m_sRollBackPushWindow.empty()) {
            pGUI->RollBack(m_sWindow.c_str(), m_sRollBackPushWindow.c_str(), m_bKeepRollBackWindow);
        } else {
            pGUI->RollBack(m_sWindow.c_str(), 0, false);
        }
    } else {
        pGUI->OpenWindow(m_sWindow.c_str(), m_bPushOnStack, m_bResetStack);
    }
}

// 0x002187e0: ZOpenWindow::readParams (184 bytes)
void ZOpenWindow::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadBool(m_bPushOnStack, atts, "PushOnStack", false);
    ReadBool(m_bResetStack, atts, "ResetStack", false);
    ReadBool(m_bRollBack, atts, "RollBack", false);
    ReadText(m_sWindow, "Window", atts);
    ReadText(m_sRollBackPushWindow, "PushWindow", atts);
    ReadBool(m_bKeepRollBackWindow, atts, "KeepRollbackWindow", false);
}

// 0x00218898: ZOpenWindowTimer::ZOpenWindowTimer (64 bytes)
ZOpenWindowTimer::ZOpenWindowTimer() {
    m_fTime = 5.0f;
}

// 0x00218918: ZOpenWindowTimer::Setup (128 bytes)
ZGUIElementLink ZOpenWindowTimer::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_fElapsedTime = 0.0f;
    return ZGUIElementLink(m_fElapsedTime, m_fElapsedTime);
}

// 0x00218998: ZOpenWindowTimer::readParams (68 bytes)
void ZOpenWindowTimer::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindow::readParams(atts, pMenuElements);
    ReadFloat(m_fTime, atts, "Time");
}

// 0x002189dc: ZOpenWindowTimer::Update (132 bytes)
void ZOpenWindowTimer::Update(bool bPushed) {
    m_fElapsedTime += g_pSysInterface->m_fActualTimeDelta;
    if (m_fTime < m_fElapsedTime || g_pSysInterface->GetOption("DisableMenuTimers", 0)) {
        Click(eZW_SELECT, 0, g_pGameData->GetMenuElements()->GetGUISystem());
    }
}

// 0x00218a60: ZOpenWindowTimer::SetFocus (8 bytes)
bool ZOpenWindowTimer::SetFocus(bool bForce) { return false; }

// 0x00218a68: ZCloseWindow::Click (120 bytes)
void ZCloseWindow::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        if (m_bCancel) {
            pGUI->Cancel();
        }
        pGUI->CloseWindow(m_bCloseAll);
    }
}

// 0x00218ae0: ZCloseWindow::readParams (96 bytes)
void ZCloseWindow::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadBool(m_bCloseAll, atts, "CloseAll", false);
    ReadBool(m_bCancel, atts, "Cancel", false);
}

// 0x00218b40: ZCloseAndDeleteTextMessage::Click (124 bytes)
void ZCloseAndDeleteTextMessage::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        if (m_bCancel) {
            pGUI->Cancel();
        }
        ZDebugBreak();
        pGUI->CloseWindow(m_bCloseAll);
    }
}

// 0x00218bbc: ZCloseAndDeleteVoiceMessage::Click (124 bytes)
void ZCloseAndDeleteVoiceMessage::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        if (m_bCancel) {
            pGUI->Cancel();
        }
        ZDebugBreak();
        pGUI->CloseWindow(m_bCloseAll);
    }
}

// 0x00218c38: ZOpenSubwindow::Click (140 bytes)
void ZOpenSubwindow::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        IWindowInterface *pWindow = pGUI->GetTopWindow();
        if (pWindow) {
            pWindow->PushSubWindow(GetWindow(), this, true, m_bResetStack);
        }
    }
}

// 0x00218cc4: ZOpenSubwindow::Update (108 bytes)
void ZOpenSubwindow::Update(bool bPushed) {
    if (bPushed) {
        m_pButton->SetState(CONTROLSTATE_PUSHED);
    } else if (m_pButton->GetState() == CONTROLSTATE_PUSHED) {
        m_pButton->SetState(CONTROLSTATE_NORMAL);
    }
}

// 0x00218d30: ZOpenSubwindow::GetWindow (12 bytes)
const char *ZOpenSubwindow::GetWindow() {
    return m_szWindow;
}

// 0x00218d3c: ZOpenSubwindow::readParams (92 bytes)
void ZOpenSubwindow::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadBool(m_bResetStack, atts, "ResetStack", false);
    ReadText(m_szWindow, "Window", atts);
}

// 0x00218d98: ZQuitGame::Click (72 bytes)
void ZQuitGame::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    ZNavigator::Click(eEvent, iSubCommand, pGUI);
    if (eEvent == m_iActivateButton) {
        g_pSysInterface->m_bQuit = true;
    }
}

