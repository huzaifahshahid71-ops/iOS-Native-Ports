#include "hitman3/gui/menu/elements/hm3toggleoption.h"
#include "engine/zwindows/zlineobj.h"
#include "engine/zwindows/zbutton.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"

// 0x003d5cd8: ZHM3ToggleOption::ZHM3ToggleOption (64 bytes)
ZHM3ToggleOption::ZHM3ToggleOption() {
    m_vecInfo.clear();
    m_vecOption.clear();
    m_bBaseSetup = false;
    m_fOptionTextOffset = 0.0f;
}

// 0x003d5d18: ZHM3ToggleOption::Setup (408 bytes)
ZGUIElementLink ZHM3ToggleOption::Setup(float *v2Pos, ZResourceManager *pResourceManager, ZWINGROUP *pParent) {
    m_bBaseSetup = true;
    ZGUIElementLink link = ZToggleTextSimple::Setup(v2Pos, pResourceManager, pParent);
    m_vecInfo.clear();
    m_bBaseSetup = false;
    for (ZBaseGeom *child = m_pZButton->m_pGroupFirst; child; child = child->Next()) {
        if (IsGeomType<ZLINEOBJ>(child->m_pExtraGeom)) {
            ZLINEOBJ *line = static_cast<ZLINEOBJ *>(child->m_pExtraGeom);
            m_vecInfo.push_back(line);
        }
    }
    V2 optionPos = { m_fOptionTextOffset, 0.0f };
    m_vecOption.clear();
    pResourceManager->AddAdditionalLineObjs(&m_vecOption, optionPos, m_pColorSet, m_pZButton, ZResourceManager::ELEFT, 9, ZResourceManager::FT_MENU, true);
    OptionChanged();
    return link;
}

// 0x003d5eb0: ZHM3ToggleOption::OptionChanged (276 bytes)
void ZHM3ToggleOption::OptionChanged() {
    if (!m_bBaseSetup) {
        ZLINEOBJ **pLine;
        const char *pszText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", m_sText.c_str());
        for (pLine = m_vecInfo.begin(); pLine != m_vecInfo.end(); ++pLine) {
            (*pLine)->SetText(pszText);
        }
        pszText = GetOptionText();
        for (pLine = m_vecOption.begin(); pLine != m_vecOption.end(); ++pLine) {
            (*pLine)->SetText(pszText);
        }
    }
}

// 0x003d5fc4: ZHM3ToggleOption::readParams (68 bytes)
void ZHM3ToggleOption::readParams(const char **atts, ZMenuElements *pMenuElements) {
    ZToggleTextSimple::readParams(atts, pMenuElements);
    ReadFloat(m_fOptionTextOffset, atts, "OptionOffset");
}

