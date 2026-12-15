#include "engine/zwindows/xmlinterface/elements/xmlslider.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/xmlinterface/elements/buttongraphic.h"
#include "engine/zwindows/zslider.h"
#include "engine/globals/globals.h"
#include "engine/zwindows/winsys.h"
#include "engine/zwindows/xmlinterface/system/resourcemanager.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"
#include "openblood/replaceable.h"

// 0x0021a4ec: ZGUISlider::ZGUISlider (80 bytes)
ZGUISlider::ZGUISlider() : m_pSlider(0) {
    m_fSliderOffsetX = 0;
    m_fSliderSize = 100.0f;
}

// 0x0021a53c: ZGUISlider::ZGUISlider (80 bytes)

// 0x0021a58c: ZGUISlider::SetValue (132 bytes)
OBM_FN void ZGUISlider::SetValue(int32 iValue) {
    SetOptionValue(iValue);
    char szText[16];
    g_pSysInterface->BeforeFormat()->SPrintF(szText, "%%%i", iValue);
    m_pSlider->SetExtraText(szText);
}

// 0x0021a610: ZGUISlider::Setup (444 bytes)
ZGUIElementLink ZGUISlider::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    ZOption::Setup(v2Pos, pResourceManager, pParent);
    int32 iNumOfSteps = (m_iUpperBound - m_iLowerBound) / m_iStep + 1;
    m_pSlider = pResourceManager->GetSlider(v2Pos, m_pColorSet, pParent, m_iIndex, m_iLowerBound, m_iUpperBound, iNumOfSteps, m_pButtonGraphic, CONTROLSTATE_NORMAL | CONTROLSTATE_FOCUS, m_eFontType, m_bShadow, m_eAlignment, m_fSliderSize, m_fSliderOffsetX);
    m_pSlider->SetText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str()));
    int32 iValue = GetOptionValue();
    m_pSlider->SetValue(iValue, true);
    SetValue(iValue);
    V2 v2Size;
    if (m_pButtonGraphic) {
        m_pButtonGraphic->GetButtonSize(v2Size);
    } else {
        GetSize(m_pSlider, v2Size);
    }
    return ZGUIElementLink(v2Size[0], v2Size[1], m_pSlider);
}

// 0x0021a7cc: ZGUISlider::ReleaseResources (48 bytes)
void ZGUISlider::ReleaseResources(ZResourceManager *pResourceManager) {
    pResourceManager->ReleaseSlider(m_pSlider);
    m_pSlider = 0;
}

// 0x0021a7fc: ZGUISlider::SetFocus (92 bytes)
bool ZGUISlider::SetFocus(bool bForce) {
    if (m_pSlider) {
        m_pSlider->GetSystem()->SetFocusedControl(m_pSlider);
        return true;
    }
    return false;
}

// 0x0021a858: ZGUISlider::readParams (132 bytes)
OBM_FN void ZGUISlider::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZOption::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadElementAlignment(m_eTextAlignment, atts, "TextAlignment");
    ReadFloat(m_fSliderSize, atts, "SliderSize");
    ReadFloat(m_fSliderOffsetX, atts, "SliderOffset");
}

