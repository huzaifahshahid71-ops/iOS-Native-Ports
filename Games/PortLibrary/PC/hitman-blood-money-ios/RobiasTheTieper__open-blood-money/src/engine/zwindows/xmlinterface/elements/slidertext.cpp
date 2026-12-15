#include "engine/zwindows/xmlinterface/elements/slidertext.h"
#include "engine/zwindows/zslider.h"
#include "engine/zwindows/xmlinterface/elements/toggletextitem.h"
#include "openblood/crt.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"

// 0x00219098: ZGUISliderText::ZGUISliderText (100 bytes)
ZGUISliderText::ZGUISliderText() : m_iNumOfTextAdded(0) {}

// 0x002190fc: ZGUISliderText::SetValue (132 bytes)
void ZGUISliderText::SetValue(int32 iValue) {
    SetOptionValue(iValue);
    if (static_cast<uint32>(iValue) < NUM_OF_TEXT_STRINGS) {
        m_pSlider->SetExtraText(g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sTextValues[iValue].c_str()));
    }
}

// 0x00219180: ZGUISliderText::addElement (136 bytes)
void ZGUISliderText::addElement(const char *tagName, ZGUIBase *pGUIBase) {
    if (!strcmp(tagName, "ToggleTextItem")) {
        zstring sText(static_cast<ZToggleTextItem *>(pGUIBase)->GetText().c_str());
        m_sTextValues[m_iNumOfTextAdded++] = sText;
    }
}

