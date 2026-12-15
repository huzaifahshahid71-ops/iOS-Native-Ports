#include "hitman3/gui/menu/elements/loadsaveinterfaces.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "hitman3/gui/menu/system/hm3menuelements.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "engine/zwindows/xmlinterface/system/xmlguisystem.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysfile.h"
#include "engine/enginedata/locale.h"
#include "engine/system/_ps2/sysfileps2.h"
#include "openblood/crt.h"

// 0x003d3f30: ZProfileList::Setup (68 bytes)
void ZProfileList::Setup() {
    m_pEnumeratedProfiles = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface()->GetEnumeratedProfiles();
}

// 0x003d3f74: ZProfileList::GetText (140 bytes)
void ZProfileList::GetText(int32 iId, int32 iSubId, zstring &sText) {
    const SProfileInfo &ProfileInfo = (*m_pEnumeratedProfiles)[iId];
    if (iSubId == 0) {
        sText = ProfileInfo.sProfileName;
    } else if (!ProfileInfo.bCorrupt) {
        sText = "Hitman";
    }
}

// 0x003d4000: ZProfileList::GetColorSet (48 bytes)
const char *ZProfileList::GetColorSet(int32 iId) {
    if ((*m_pEnumeratedProfiles)[iId].bCorrupt) {
        return "ProfileCorrupt";
    }
    return 0;
}

// 0x003d4030: ZProfileList::Click (188 bytes)
void ZProfileList::Click(int32 iId) {
    const SProfileInfo &ProfileInfo = (*m_pEnumeratedProfiles)[iId];
    if (ProfileInfo.bCorrupt) {
        if (strcmp(m_sWindow.c_str(), "DeleteConfirmationMenu") != 0) {
            return;
        }
    }
    sProfileHeader *pProfileHeader = GetHM3GameData()->GetLevelLinking()->GetProfileHeader();
    pProfileHeader->SetName(ProfileInfo.sProfileName);
    pProfileHeader->lSaveID = ProfileInfo.iProfileId;
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow(m_sWindow.c_str(), true, false);
}

// 0x003d40ec: ZProfileList::GetNumOfElements (36 bytes)
int32 ZProfileList::GetNumOfElements() {
    return m_pEnumeratedProfiles->size();
}

// 0x003d4110: ZProfileList::SetWindow (24 bytes)
void ZProfileList::SetWindow(zstring sWindow) {
    m_sWindow = sWindow;
}

// 0x003d4128: ZProfileList::ContainsCorruptData (120 bytes)
bool ZProfileList::ContainsCorruptData() const {
    for (unsigned int iProfile = 0; iProfile < m_pEnumeratedProfiles->size(); iProfile++) {
        if ((*m_pEnumeratedProfiles)[iProfile].bCorrupt) {
            return true;
        }
    }
    return false;
}

// 0x003d41a0: ZGameList::GetNumOfElements (40 bytes)
int32 ZGameList::GetNumOfElements() {
    return m_pSaveInterface->GetNumOfGameInfo();
}

// 0x003d41c8: ZGameList::Setup (24 bytes)
void ZGameList::Setup() {
    m_pSaveInterface = static_cast<ZHM3MenuElements *>(g_pGameData->GetMenuElements())->GetSaveInterface();
}

// 0x003d41e0: ZGameList::GetText (452 bytes)
// Defining this class's key virtual function emits _ZTV9ZGameList and its D0/D1,
// which the reference link discarded (the class is never instantiated), and
// matching/source_tree.py rejects them as unlisted functions.
void ZGameList::GetText(int32 iId, int32 iSubId, zstring &sText) {
    const SGameInfo *pGameInfo = m_pSaveInterface->GetGameInfo(iId);
    if (pGameInfo->bEmpty) {
        if (iSubId != 0) {
            return;
        }
        sText = g_pEngineData->m_pLocaleResources->GetResourceText("AllLevels/Interface", "SaveLoad/EmptySaveSlot");
    } else {
        SSystemTime sSystemTime;
        g_pSysFile->FileTimeToSysTime(pGameInfo->iFileTime, &sSystemTime);
        char pszTime[9] = "00:00:00";
        pszTime[0] += sSystemTime.wHour / 10;
        pszTime[1] += sSystemTime.wHour % 10;
        pszTime[3] += sSystemTime.wMinute / 10;
        pszTime[4] += sSystemTime.wMinute % 10;
        pszTime[6] += sSystemTime.wSecond / 10;
        pszTime[7] += sSystemTime.wSecond % 10;
        const char *pszLevelName = g_pEngineData->m_pLocaleResources->GetResourceText(
            "AllLevels/Interface/LevelNames",
            GetHM3GameData()->GetLevelLinking()->GetCurrentLevelName());
        sText.format("%s - %s", pszLevelName, pszTime);
    }
}

// 0x003d43a4: ZLoadGameList::Click (128 bytes)
void ZLoadGameList::Click(int32 iId) {
    const SGameInfo *pGameInfo = m_pSaveInterface->GetGameInfo(iId);
    if (pGameInfo->bEmpty) {
        return;
    }
    m_pSaveInterface->SetSaveGameSlot(pGameInfo->iSaveSlot);
    g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow(m_sLoadWindowsWindow.c_str(), true, false);
}

// 0x003d4424: ZLoadGameList::SetWindow (24 bytes)
void ZLoadGameList::SetWindow(zstring sText) {
    m_sLoadWindowsWindow = sText;
}

// 0x003d443c: ZSaveGameList::Click (148 bytes)
void ZSaveGameList::Click(int32 iId) {
    const SGameInfo *pGameInfo = m_pSaveInterface->GetGameInfo(iId);
    m_pSaveInterface->SetSaveGameSlot(iId);
    if (pGameInfo->bEmpty) {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow(m_sSaveGameWindow.c_str(), true, false);
    } else {
        g_pGameData->GetMenuElements()->GetXMLGUISystem()->OpenWindow(m_sOverwriteConfirmation.c_str(), true, false);
    }
}

// 0x003d44d0: ZSaveGameList::SetWindow (180 bytes)
void ZSaveGameList::SetWindow(zstring sText) {
    const char *pszText = sText.c_str();
    const char *pszColon = strchr(pszText, ':');
    if (pszColon != 0) {
        m_sSaveGameWindow = zstring(pszText, pszColon - pszText);
        m_sOverwriteConfirmation = pszColon + 1;
    }
}

// 0x0046bcac: ZProfileList::~ZProfileList (76 bytes)
ZProfileList::~ZProfileList() {}

// 0x0046bcf8: ZProfileList::~ZProfileList (80 bytes)
// 0x0046bd48: ZLoadGameList::~ZLoadGameList (76 bytes)
ZLoadGameList::~ZLoadGameList() {}

// 0x0046bde4: ZSaveGameList::~ZSaveGameList (100 bytes)
ZSaveGameList::~ZSaveGameList() {}

// 0x0046beb0: ZProfileList::GetMaxNumOfButtons (8 bytes)
