#include "engine/zwindows/xmlinterface/elements/_ps2/adjustscreen.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/drawing/old/_ps2/renderps2.h"

static const char *ADJUST_SCREEN =
    "ADJUST_SCREEN_1={"
    "AdjustScreenX=ana(gc,leftx);"
    "AdjustScreenY=ana(gc,lefty);"
    "};";
static Action::ZStaticBinds ZWINDOWSKEYSBinds(ADJUST_SCREEN);

// 0x0021be54: ZAdjustScreen::ZAdjustScreen (96 bytes)
ZAdjustScreen::ZAdjustScreen() : m_AdjustScreenX("AdjustScreenX"), m_AdjustScreenY("AdjustScreenY"), m_fSpeed(3.0f) {}

// 0x0021beb4: ZAdjustScreen::Update (208 bytes)
void ZAdjustScreen::Update(bool bPushed) {
#if defined(OPENBLOOD_TARGET_PS2)
    ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    int32 iDx, iDy;
    pRenderPS2->GetDisplayOffset(iDx, iDy);
    iDx = static_cast<int32>(iDx + m_AdjustScreenX.Analog() * m_fSpeed * 3.0f);
    iDy = static_cast<int32>(iDy + m_AdjustScreenY.Analog() * m_fSpeed);
    pRenderPS2->SetDisplayOffset(iDx, iDy);
#endif
}

// 0x0021bf84: ZAdjustScreen::readParams (68 bytes)
void ZAdjustScreen::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZTextBlock::readParams(atts, pMenuElements);
    ReadFloat(m_fSpeed, atts, "Speed");
}

// 0x0021bfc8: ZAdjustScreen::Setup (196 bytes)
ZGUIElementLink ZAdjustScreen::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
#if defined(OPENBLOOD_TARGET_PS2)
    ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    pRenderPS2->GetDisplayOffset(m_iBackupX, m_iBackupY);
#endif
    return ZTextBlock::Setup(v2Pos, pResourceManager, pParent);
}

// 0x0021c08c: ZAdjustScreen::Cancel (56 bytes)
void ZAdjustScreen::Cancel() {
#if defined(OPENBLOOD_TARGET_PS2)
    ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    pRenderPS2->SetDisplayOffset(m_iBackupX, m_iBackupY);
#endif
}

// 0x0021c0c4: ZResetScreenOffset::Click (64 bytes)
void ZResetScreenOffset::Click(eZWUserEvents eEvent, int32 iSubCommand, ZXMLGUISystem *pGUI) {
    if (eEvent != m_iActivateButton) {
        return;
    }
#if defined(OPENBLOOD_TARGET_PS2)
    ZRenderPS2 *pRenderPS2 = static_cast<ZRenderPS2 *>(g_pSysInterface->WindowFirst);
    pRenderPS2->SetDisplayOffset(0, 0);
#endif
}

// 0x0021c104: __static_initialization_and_destruction_0 (64 bytes)

// 0x0021c144: global constructors keyed to ZAdjustScreen::ZAdjustScreen() (28 bytes)

