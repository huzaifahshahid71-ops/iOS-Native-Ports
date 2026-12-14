#include "hitman3/gui/menu/elements/hm3graphic.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/money.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"

// 0x003c0274: ZGraphicTier::Setup (204 bytes)
ZGUIElementLink ZGraphicTier::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    int iTier = GetHM3GameData()->GetMoneySystem()->GetCurrentTier();
    m_sGraphic = m_GraphicTier[iTier];
    return ZGraphic::Setup(v2Pos, pResourceManager, pParent);
}

// 0x003c0340: ZGraphicTier::readParams (148 bytes)
void ZGraphicTier::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGraphic::readParams(atts, pMenuElements);
    ReadText(m_GraphicTier[0], "Tier1", atts);
    ReadText(m_GraphicTier[1], "Tier2", atts);
    ReadText(m_GraphicTier[2], "Tier3", atts);
    ReadText(m_GraphicTier[3], "Tier4", atts);
    ReadText(m_GraphicTier[4], "Tier5", atts);
}

// 0x003c03d4: ZFadeGraphic::ZFadeGraphic (88 bytes)
ZFadeGraphic::ZFadeGraphic()
    : m_fFadeUpTime(3.0f), m_fOnScreenTime(2.0f), m_fFadeDownTime(3.0f), m_fElapsedTime(0.0f) {
}

// 0x003c042c: ZFadeGraphic::Setup (188 bytes)
ZGUIElementLink ZFadeGraphic::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZGUIElementLink link = ZGraphic::Setup(v2Pos, pResourceManager, pParent);
    Fade(GetGraphicGroup(), 0);
    m_fElapsedTime = 0.0f;
    return link;
}

// 0x003c04e8: ZFadeGraphic::Update (272 bytes)
void ZFadeGraphic::Update(bool bPushed) {
    uint8 iAlpha = 254;
    if (m_fElapsedTime < m_fFadeUpTime) {
        iAlpha = static_cast<uint8>(m_fElapsedTime / m_fFadeUpTime * 254.0f);
    } else {
        if (m_fOnScreenTime < 0.0f) {
            return;
        }
        float fFadeEnd = m_fFadeUpTime + m_fOnScreenTime;
        if (fFadeEnd < m_fElapsedTime) {
            if (m_fElapsedTime < fFadeEnd + m_fFadeDownTime) {
                iAlpha = static_cast<uint8>((1.0f - (m_fElapsedTime - fFadeEnd) / m_fFadeDownTime) * 254.0f);
            }
        }
        if (m_fFadeUpTime + m_fOnScreenTime + m_fFadeDownTime < m_fElapsedTime) {
            iAlpha = 0;
        }
    }
    Fade(GetGraphicGroup(), iAlpha);
    m_fElapsedTime += g_pSysInterface->m_fActualTimeDelta;
}

// 0x003c05f8: ZFadeGraphic::readParams (108 bytes)
void ZFadeGraphic::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZGraphic::readParams(atts, pMenuElements);
    ReadFloat(m_fFadeUpTime, atts, "FadeUpTime");
    ReadFloat(m_fOnScreenTime, atts, "OnScreenTime");
    ReadFloat(m_fFadeDownTime, atts, "FadeDownTime");
}
