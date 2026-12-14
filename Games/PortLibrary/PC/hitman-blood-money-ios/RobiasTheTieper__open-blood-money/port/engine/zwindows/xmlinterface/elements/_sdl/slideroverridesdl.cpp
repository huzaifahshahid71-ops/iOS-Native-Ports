// The menu sliders' PC value text (pc_layout; hitman3/gui/_sdl/pclayoutsdl.h), kept out
// of the game source (port/overrides.json, docs/development/port/overrides.md).
//
// The PS2 formats a slider's value as "%%%i": ZSlider::SetExtraText shows text that
// starts with '%' as it is, without the '%'. The PC (ZGUISlider::SetValue, PC
// 0x005614f0) formats "%i", or "%.1f" of the value times FloatMultiplier when the
// element has DisplayAsFloat="True"; SetExtraText then looks the text up as a
// locale key, and a number is no key, so the text itself is shown
// (ResourceCollection::GetResourceText). The PC's readParams (PC 0x00561660) reads
// the two attributes after SliderOffset; ZGUISlider has no field for them, so the
// port keeps them in a table by element.
#include "engine/zwindows/xmlinterface/elements/xmlslider.h"
#include "engine/zwindows/xmlinterface/elements/xmlattributes.h"
#include "engine/zwindows/zslider.h"
#include "engine/globals/globals.h"
#include "engine/system/sysinterface.h"
#include "engine/system/_sdl/portoverride.h"
#include "hitman3/gui/_sdl/pclayoutsdl.h"

namespace {

enum {
    // Sliders with DisplayAsFloat at one time; the shipped PC menus have one (the
    // gamma slider of the PC-only RenderOptionMenu, FloatMultiplier 0.1).
    PORT_FLOAT_SLIDER_MAX = 16
};

struct SPortFloatSlider {
    const ZGUISlider *pSlider;
    float fMultiplier;
};

SPortFloatSlider s_aFloatSliders[PORT_FLOAT_SLIDER_MAX];

SPortFloatSlider *FindFloatSlider(const ZGUISlider *pSlider)
{
    for (int32 i = 0; i < PORT_FLOAT_SLIDER_MAX; i++) {
        if (s_aFloatSliders[i].pSlider == pSlider)
            return &s_aFloatSliders[i];
    }
    return 0;
}

// An element is read once, when its menu is built, so a slider whose
// DisplayAsFloat is missing drops an entry a freed slider at its address left.
void SetFloatSlider(const ZGUISlider *pSlider, bool bDisplayAsFloat, float fMultiplier)
{
    SPortFloatSlider *pEntry = FindFloatSlider(pSlider);
    if (!bDisplayAsFloat) {
        if (pEntry)
            pEntry->pSlider = 0;
        return;
    }
    if (!pEntry)
        pEntry = FindFloatSlider(0);
    if (!pEntry)
        pEntry = &s_aFloatSliders[0];
    pEntry->pSlider = pSlider;
    pEntry->fMultiplier = fMultiplier;
}

} // namespace

struct PortGUISlider : ZGUISlider {
    void PortSetValue(int32 iValue) OBM_SYMBOL(_ZN10ZGUISlider8SetValueEi);
};

// Port copy of 0x0021a58c: ZGUISlider::SetValue (132 bytes) (src/engine/zwindows/xmlinterface/elements/xmlslider.cpp)
void PortGUISlider::PortSetValue(int32 iValue)
{
    SetOptionValue(iValue);
    char szText[16];
    if (PortPcLayout()) {
        // Port: the PC's "%i", or "%.1f" of the value times FloatMultiplier.
        const SPortFloatSlider *pFloat = FindFloatSlider(this);
        if (pFloat)
            g_pSysInterface->BeforeFormat()->SPrintF(szText, "%.1f", static_cast<double>(static_cast<float>(iValue) * pFloat->fMultiplier));
        else
            g_pSysInterface->BeforeFormat()->SPrintF(szText, "%i", iValue);
    } else {
        g_pSysInterface->BeforeFormat()->SPrintF(szText, "%%%i", iValue);
    }
    m_pSlider->SetExtraText(szText);
}

// Port copy of 0x0021a858: ZGUISlider::readParams (132 bytes) (src/engine/zwindows/xmlinterface/elements/xmlslider.cpp)
void ZGUISlider::readParams(const char **atts, ZMenuElements *pMenuElements)
{
    ZOption::readParams(atts, pMenuElements);
    ReadText(m_sText, "Text", atts);
    ReadElementAlignment(m_eTextAlignment, atts, "TextAlignment");
    ReadFloat(m_fSliderSize, atts, "SliderSize");
    ReadFloat(m_fSliderOffsetX, atts, "SliderOffset");
    // Port: the PC's DisplayAsFloat (default false) and FloatMultiplier (default 1.0).
    bool bDisplayAsFloat = false;
    float fMultiplier = 1.0f;
    ReadBool(bDisplayAsFloat, atts, "DisplayAsFloat", false);
    ReadFloat(fMultiplier, atts, "FloatMultiplier");
    SetFloatSlider(this, bDisplayAsFloat, fMultiplier);
}
