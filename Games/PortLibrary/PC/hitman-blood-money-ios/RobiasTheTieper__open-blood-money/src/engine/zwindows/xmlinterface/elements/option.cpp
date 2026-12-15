#include "engine/zwindows/xmlinterface/elements/option.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"

// 0x00218de0: ZOption::ZOption (112 bytes)
ZOption::ZOption() : m_iLowerBound(0), m_iUpperBound(0), m_iStep(1), m_bTakeFocus(true), m_iOption(0) {
    m_pOptionInterface = g_pGameData->GetMenuElements()->GetOptionsInterface();
}

// 0x00218e50: ZOption::GetOptionValue (68 bytes)
int32 ZOption::GetOptionValue() {
    if (!m_sOption.empty()) {
        return m_pOptionInterface->GetOptionValue(m_sOption.c_str(), 0);
    }
    return m_iOption;
}

// 0x00218e94: ZOption::SetOptionValue (76 bytes)
void ZOption::SetOptionValue(int32 iValue) {
    if (!m_sOption.empty()) {
        m_pOptionInterface->SetOptionValue(m_sOption.c_str(), iValue, 0);
    } else {
        m_iOption = iValue;
    }
}

// 0x00218ee0: ZOption::Setup (196 bytes)
ZGUIElementLink ZOption::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    if (g_pGameData->GetMenuElements()->GetXMLGUISystem()->IsWindowPush()) {
        m_iBackup = GetOptionValue();
    }
    return IGUIElement::Setup(v2Pos, pResourceManager, pParent);
}

// 0x00218fa4: ZOption::Cancel (92 bytes)
void ZOption::Cancel() {
    m_pOptionInterface->SetFeedback(false);
    SetOptionValue(m_iBackup);
    m_pOptionInterface->SetFeedback(true);
}

// 0x00219000: ZOption::readParams (152 bytes)
void ZOption::readParams(const char **atts, ZMenuElements *pMenuElements) {
    IGUIElement::readParams(atts, pMenuElements);
    ReadInt(m_iLowerBound, atts, "LowerBound");
    ReadInt(m_iUpperBound, atts, "UpperBound");
    ReadInt(m_iStep, atts, "Step");
    ReadText(m_sOption, "Option", atts);
    ReadBool(m_bTakeFocus, atts, "TakeFocus", false);
}

