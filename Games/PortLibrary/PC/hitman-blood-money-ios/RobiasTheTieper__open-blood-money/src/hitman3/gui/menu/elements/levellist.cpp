#include "hitman3/gui/menu/elements/levellist.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/locale.h"

// 0x003d5884: ZLevelList::Setup (136 bytes)
void ZLevelList::Setup() {
    // List completed missions, the next unlocked mission and the Hideout at row zero.
    m_iNumOfElements = 0;
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    while (m_iNumOfElements < CAMPAIGN_LEVEL_COUNT && pLevelLinking->IsCompleted(m_iNumOfElements)) {
        m_iNumOfElements++;
    }
    if (m_iNumOfElements < CAMPAIGN_LEVEL_COUNT) {
        m_iNumOfElements++;
    }
    m_iNumOfElements++;
}

// 0x003d590c: ZLevelList::GetText (152 bytes)
void ZLevelList::GetText(int32 iId, int32 iSubId, zstring &sText) {
    const char *pszLocaleKey;
    if (iId == 0) {
        pszLocaleKey = "Hideout";
    } else {
        iId--;
        pszLocaleKey = GetHM3GameData()->GetLevelLinking()->LevelNumToName(iId);
    }
    sText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface/LevelNames", pszLocaleKey);
}

// 0x003d59a4: ZLevelList::Click (284 bytes)
void ZLevelList::Click(int32 iId) {
    g_pEngineData->GetGlobalCom()->SetVal("bOpenLevelList", true, CCOM_TYPE_BOOL);
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (iId == 0) {
        pLevelLinking->GetNextSceneHideout(true);
        g_pEngineData->LoadScene("HideOut/HideOut_Main");
        return;
    }
    iId--;
    pLevelLinking->SetCurrentLevel(iId);
    pLevelLinking->GetNextSceneHideout(true);
    zstring sSceneName = pLevelLinking->GetNextSceneName();
    g_pEngineData->LoadScene(sSceneName.c_str());
}

// 0x0046bfec: ZLevelList::~ZLevelList (16 bytes)
ZLevelList::~ZLevelList() {}

