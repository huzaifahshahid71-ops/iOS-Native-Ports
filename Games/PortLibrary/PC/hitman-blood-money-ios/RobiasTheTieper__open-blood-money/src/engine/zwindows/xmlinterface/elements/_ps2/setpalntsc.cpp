#include "engine/zwindows/xmlinterface/elements/_ps2/setpalntsc.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/zstdlib/ccom.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/zwindows/winsys.h"
#include "engine/drawing/old/_ps2/renderps2.h"
#include "engine/system/_ps2/sysinterfaceps2.h"
#include "openblood/crt.h"

// 0x0021bae8: ZOpenRenderTestTimer::ZOpenRenderTestTimer (52 bytes)
ZOpenRenderTestTimer::ZOpenRenderTestTimer() {
    m_bNTSC = false;
}

// 0x0021bb1c: ZOpenRenderTestTimer::Execute (136 bytes)
void ZOpenRenderTestTimer::Execute() {
#if defined(OPENBLOOD_TARGET_PS2)
    ZPS2Setup::Mode eMode = m_bNTSC ? ZPS2Setup::NTSC : ZPS2Setup::DTV480p;
    if (static_cast<ZSysInterfacePS2 *>(g_pSysInterface)->m_iVideoMode != eMode) {
        ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
        pRenderPS2->ToggleMode(eMode);
        g_pGameData->GetMenuElements()->GetGUISystem()->GetSystem()->InvalidateView();
    }
#endif
    ZOpenWindow::Execute();
}

// 0x0021bba4: ZOpenRenderTestTimer::readParams (72 bytes)
void ZOpenRenderTestTimer::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOpenWindowTimer::readParams(atts, pMenuElements);
    ReadBool(m_bNTSC, atts, "NTSC", false);
}

// 0x0021bbec: ZCloseTestWindowTimeout::ZCloseTestWindowTimeout (64 bytes)
ZCloseTestWindowTimeout::ZCloseTestWindowTimeout() : m_fElapsedTime(0.0f) {
    m_bFade = false;
    m_bCloseAll = false;
    m_bCancel = false;
}

// 0x0021bc2c: ZCloseTestWindowTimeout::Update (136 bytes)
void ZCloseTestWindowTimeout::Update(bool) {
    m_fElapsedTime += g_pSysInterface->m_fActualTimeDelta;
    if (m_fTimeout < m_fElapsedTime || g_pSysInterface->GetOption("DisableMenuTimers", 0)) {
        Click(eZW_SELECT, 0, g_pGameData->GetMenuElements()->GetGUISystem());
        m_fElapsedTime = 0.0f;
    }
}

// 0x0021bcb4: ZCloseTestWindowTimeout::Click (300 bytes)
void ZCloseTestWindowTimeout::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    char *pData;
    if (eEvent == eZW_SELECT) {
#if defined(OPENBLOOD_TARGET_PS2)
        ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
        if (g_pSysInterface->GetOption("PS2VideoConfigPAL", &pData)) {
            if (atol(pData) == 1)
                pRenderPS2->ToggleMode(ZPS2Setup::PAL);
            else
                pRenderPS2->ToggleMode(ZPS2Setup::NTSC);
        } else {
            pRenderPS2->ToggleMode(ZPS2Setup::NTSC);
        }
#endif
        pGUI->GetSystem()->InvalidateView();
        ZNavigator::Click(eEvent, iSubCommand, pGUI);
        if (m_bCancel)
            pGUI->Cancel();
        pGUI->CloseWindow(m_bCloseAll);
    } else {
        g_pEngineData->GetGlobalCom()->SetVal("bNoButtonSound", true, CCOM_TYPE_BOOL);
    }
}

// 0x0021bde0: ZCloseTestWindowTimeout::readParams (116 bytes)
void ZCloseTestWindowTimeout::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZNavigator::readParams(atts, pMenuElements);
    ReadFloat(m_fTimeout, atts, "Timeout");
    ReadBool(m_bCloseAll, atts, "CloseAll", false);
    ReadBool(m_bCancel, atts, "Cancel", false);
}

