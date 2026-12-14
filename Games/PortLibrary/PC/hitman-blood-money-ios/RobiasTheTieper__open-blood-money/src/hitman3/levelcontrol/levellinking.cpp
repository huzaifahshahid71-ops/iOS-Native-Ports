#include "hitman3/levelcontrol/levellinking.h"
#include "engine/system/sysinterface.h"
#include "engine/enginedata/enginedatabase.h"
#include "hitman3/characters/hm3items.h"
#include "engine/zstdlib/ccom.h"
#include "engine/globals/globals.h"
#include "engine/enginedata/gamedata.h"
#include "engine/zwindows/xmlinterface/system/menuelements.h"
#include "engine/zwindows/xmlinterface/elements/option.h"
#include "engine/system/actions_new.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"

const char *ZLevelLinking::s_asActionNames[32][3] = {
    { "MoveLeft", "", "" },
    { "MoveRight", "", "" },
    { "MoveUp", "", "" },
    { "MoveDown", "", "" },
    { "Run", "", "" },
    { "ReloadWeapon", "", "" },
    { "FireWeapon", "", "" },
    { "FireWeapon2", "", "" },
    { "CrouchSneak", "", "" },
    { "UseAction", "", "" },
    { "DropItem", "ThrowItem", "" },
    { "ToggleCamera", "", "" },
    { "CameraZoomIn", "", "" },
    { "CameraZoomOut", "", "" },
    { "Holster", "", "" },
    { "InventoryMenuOpen", "InventoryMenuClose", "" },
    { "PickupFast", "", "" },
    { "PickupMenuOpen", "PickupMenuClose", "" },
    { "ActionMenuFast", "", "" },
    { "ActionMenuOpen", "ActionMenuClose", "ContainerMenuClose" },
    { "IngameMenu", "", "" },
    { "Briefing", "", "" },
    { "Map", "", "" },
    { "ZW_DOWN", "MenuDown", "StatOut" },
    { "ZW_UP", "MenuUp", "StatIn" },
    { "ZW_LEFT", "MenuLeft", "MapNext" },
    { "ZW_RIGHT", "MenuRight", "MapPrev" },
    { "ZW_SELECT", "", "" },
    { "ZW_CANCEL", "Back", "CancelExit" },
    { "Accept", "", "" },
    { "Enter", "StatContinue", "MapSelect" },
    { "DropVideo", "DropCutSequence", "" }
};
const char *ZLevelLinking::s_asLevelname[CAMPAIGN_LEVEL_COUNT][8] = {
    { "M00", "", "M00/M00_Intro", "", "", "", "1", "" },
    { "M01", "M03", "M01/M01_Premission", "1", "1", "", "1", "1" },
    { "M03", "M04", "M03/M03_Premission", "1", "1", "", "1", "1" },
    { "M04", "M05", "M04/M04_Premission", "1", "1", "", "1", "1" },
    { "M05", "M06", "M05/M05_Premission", "1", "1", "", "1", "1" },
    { "M06", "M02", "M06/M06_Premission", "1", "1", "", "1", "1" },
    { "M02", "M08", "M02/M02_Premission", "1", "1", "", "1", "1" },
    { "M08", "M09", "M08/M08_Premission", "1", "1", "", "1", "1" },
    { "M09", "M10", "M09/M09_Premission", "1", "1", "", "1", "1" },
    { "M10", "M11", "M10/M10_Premission", "1", "1", "", "1", "1" },
    { "M11", "M12", "M11/M11_Premission", "1", "1", "", "1", "1" },
    { "M12", "M13", "M12/M12_Premission", "1", "1", "", "1", "1" },
    { "M13", "", "M13/M13_Intro", "", "", "", "", "" }
};
const char *ZLevelLinking::szWeaponFileName = "premission";
const char *ZLevelLinking::szIntroMovie = "IntroMovie";

bool g_bAddDefaultWeapons = true;

template <> void std::allocator<char>::deallocate(char *, unsigned int);

// 0x003df418: ZLevelLinking::ZLevelLinking (152 bytes)
ZLevelLinking::ZLevelLinking() {
    Initialize();
}

// 0x003df4b0: ZLevelLinking::Initialize (284 bytes)
void ZLevelLinking::Initialize() {
    m_Profile.lDifficulty = 0;
    m_Profile.bTrainingCompleted = false;
    m_Profile.bNextSceneHideout = false;
    m_Profile.sProfileName[0] = 0;
    for (int32 i = 0; i < 4; ++i) {
        memset(&m_Profile.aHeaders[i], 0, sizeof(sHeader));
        m_Profile.aHeaders[i].bEnableLevelMenu = false;
        m_Profile.aHeaders[i].lCurrentLevel = -1;
        m_Profile.aHeaders[i].nextSceneNameType = LLNONE;
        m_Profile.aHeaders[i].lMoney = 0x124f8;
        for (int32 j = 0; j < CAMPAIGN_LEVEL_COUNT; ++j) {
            m_Profile.aHeaders[i].lBoughtIntels[j] = 0;
        }
    }
    for (int32 k = 0; k < 32; ++k) {
        m_Profile.aButtonConfigInfo[k].iControlid = -1;
        m_Profile.aButtonConfigInfo[k].iDevice = -1;
    }
    m_lLastItemIdx = 0;
    ReadGlobals();
    m_eBriefingDetailType = eBriefingTypeNoType;
    if (g_bAddDefaultWeapons) {
        g_bAddDefaultWeapons = false;
        AddDefaultAvailableWeapons();
    }
}

// 0x003df5cc: ZLevelLinking::IsItemAllowedAvailable (56 bytes)
bool ZLevelLinking::IsItemAllowedAvailable(EHM3ItemType eItemType) {
    switch (eItemType) {
    case eHM3Gun_DesertEagle_01:
    case eHM3Gun_HKusp_01:
    case eHM3Gun_HKusp_Silenced_01:
    case eHM3Gun_NailGun_01:
    case eHM3Gun_SixShooter_01:
    case eHM3Gun_StubNosed_01:
    case eHM3Gun_Taurus_01:
    case eHM3Rifle_Airrifle_Tranquilizer_01:
    case eHM3Rifle_Enfield_01:
    case eHM3Rifle_FN2000_01:
    case eHM3Rifle_M14_01:
    case eHM3Rifle_Remington_01:
    case eHM3Rifle_SG552_01:
    case eHM3SniperRifle_Browning_01:
    case eHM3SniperRifle_Dragunov_01:
    case eHM3SniperRifle_SakoTRG_01:
    case eHM3SMG_FamaeSAF_01:
    case eHM3SMG_MP5_01:
    case eHM3SMG_MP7_01:
    case eHM3SMG_RugerMP9_01:
    case eHM3SMG_SteyrTMP_01:
        return true;
    default:
        return false;
    }
}

// 0x003df604: ZLevelLinking::BuyIntel (48 bytes)
void ZLevelLinking::BuyIntel(char lIntel) {
    sHeader *header = m_Profile.GetHeader();
    *(header->lBoughtIntels + header->lCurrentLevel) = lIntel;
}

// 0x003df634: ZLevelLinking::IsIntelBought (56 bytes)
bool ZLevelLinking::IsIntelBought(char lIntel) {
    sHeader *header = m_Profile.GetHeader();
    int32 lIntelMissing = *(header->lBoughtIntels + header->lCurrentLevel) < lIntel;
    return lIntelMissing == 0;
}

// 0x003df66c: ZLevelLinking::AddDefaultAvailableWeapons (1220 bytes)
void ZLevelLinking::AddDefaultAvailableWeapons() {
    int32 lOriginalDifficulty = m_Profile.lDifficulty;
    for (int32 lDifficulty = 0; lDifficulty < 4; ++lDifficulty) {
        SetDifficulty(lDifficulty);
        sSuitcaseItem item;
        sSuitcaseItem &rItem = item;
        item.set(eHM3CustomHardballer, 36, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CustomSG, 10, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CustomSMG, 10, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CustomMG, 10, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CustomSniper, 6, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3PainKillers, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3Binoculars, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3Lockpick, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3ItemVestKevlar, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3RemoteControl, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3Adrenaline, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3RemoteBomb, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CC_FiberWire_01, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3Suitcase, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CC_Syringe_Anastetic_01, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3CC_Syringe_Poison_01, 0, 0, 0, false);
        AddAvailableItem(rItem, true);
        item.set(eHM3ItemCoin, 10, 0, 0, false);
        AddAvailableItem(rItem, true);
    }
    SetDifficulty(lOriginalDifficulty);
}

// 0x003dfb30: ZLevelLinking::~ZLevelLinking (20 bytes)
ZLevelLinking::~ZLevelLinking() {
    WriteGlobals();
}

// 0x003dfb44: ZLevelLinking::Init (112 bytes)
void ZLevelLinking::Init(int32 lDifficulty, const char *pProfileName, bool bClear) {
    if (bClear) {
        Clear();
    }
    m_Profile.lDifficulty = lDifficulty;
    strcpy(m_Profile.sProfileName, pProfileName);
    m_Profile.SaveOptions();
    WriteGlobals();
}

// 0x003dfbb4: ZLevelLinking::SetDifficulty (24 bytes)
void ZLevelLinking::SetDifficulty(int32 lDifficulty) {
    m_Profile.lDifficulty = lDifficulty;
    WriteGlobals();
}

// 0x003dfbcc: ZLevelLinking::GetCurrentLevelNum (28 bytes)
int32 ZLevelLinking::GetCurrentLevelNum() {
    return m_Profile.GetHeader()->lCurrentLevel;
}

// 0x003dfbe8: ZLevelLinking::SetCurrentLevel (44 bytes)
int32 ZLevelLinking::SetCurrentLevel(const char *pLevelName) {
    return SetCurrentLevel(LevelNameToNum(pLevelName));
}

// 0x003dfc14: ZLevelLinking::SetCurrentLevel (100 bytes)
int32 ZLevelLinking::SetCurrentLevel(int32 lNum) {
    if (static_cast<uint32>(lNum) < CAMPAIGN_LEVEL_COUNT) {
        m_Profile.GetHeader()->lCurrentLevel = lNum;
        sHeader *header = m_Profile.GetHeader();
        header->nextSceneNameType = LLNONE;
        header->lLastCompletedLevel = -1;
        WriteGlobals();
        return 0;
    }
    return -1;
}

// 0x003dfc78: ZLevelLinking::LevelNumToName (40 bytes)
const char *ZLevelLinking::LevelNumToName(int32 lNum) {
    if (static_cast<uint32>(lNum) < CAMPAIGN_LEVEL_COUNT) {
        return s_asLevelname[lNum][NAME];
    }
    return 0;
}

// 0x003dfca0: ZLevelLinking::LevelNameToNum (140 bytes)
int32 ZLevelLinking::LevelNameToNum(const char *sName) {
#if !defined(OPENBLOOD_TARGET_PS2)
    if (!sName) {
        return -1;
    }
#endif
#if defined(OPENBLOOD_TARGET_PS2)
    for (int32 lNum = 0; s_asLevelname[lNum][NAME] != 0 && lNum < CAMPAIGN_LEVEL_COUNT; ++lNum) {
#else
    // The table has no empty terminator on the disc, and the original reads the
    // row before it tests the bound, so it touches s_asLevelname[13] natively.
    for (int32 lNum = 0; lNum < CAMPAIGN_LEVEL_COUNT && s_asLevelname[lNum][NAME] != 0; ++lNum) {
#endif
        if (strcasecmp(sName, s_asLevelname[lNum][NAME]) == 0) {
            return lNum;
        }
    }
    return -1;
}

// 0x003dfd2c: ZLevelLinking::LevelNameToStatNum (172 bytes)
int32 ZLevelLinking::LevelNameToStatNum(const char *sName) {
#if !defined(OPENBLOOD_TARGET_PS2)
    // LevelNumToStatNum passes LevelNumToName's null for an unknown level.
    if (!sName) {
        return -1;
    }
#endif
    int32 lNum = 0;
    int32 lStatNum = 0;
#if defined(OPENBLOOD_TARGET_PS2)
    for (; s_asLevelname[lNum][NAME] != 0; ++lNum) {
#else
    // Every row of the level table names a level, so the original's unterminated
    // loop walks past s_asLevelname and reads whatever .data follows it.
    for (; lNum < CAMPAIGN_LEVEL_COUNT && s_asLevelname[lNum][NAME] != 0; ++lNum) {
#endif
        if (strcasecmp(sName, s_asLevelname[lNum][NAME]) == 0) {
            return lStatNum;
        }
        if (IsStatGiving(lNum)) {
            ++lStatNum;
        }
    }
    return -1;
}

// 0x003dfdd8: ZLevelLinking::LevelNumToStatNum (44 bytes)
int32 ZLevelLinking::LevelNumToStatNum(int32 lNum) {
    return LevelNameToStatNum(LevelNumToName(lNum));
}

// 0x003dfe04: ZLevelLinking::GetNextLevelName (188 bytes)
const char *ZLevelLinking::GetNextLevelName(bool bSetAsCurrent) {
    sHeader *header = m_Profile.GetHeader();
    if (header->lLastCompletedLevel < 0) {
        if (bSetAsCurrent) {
            header->lCurrentLevel = LEVEL_M01;
        }
        return LevelNumToName(LEVEL_M01);
    }
    int32 lNextLevel = header->lLastCompletedLevel + 1;
    if (lNextLevel >= CAMPAIGN_LEVEL_COUNT) {
        return 0;
    }
    if (bSetAsCurrent) {
        header->lCurrentLevel = lNextLevel;
    }
    WriteGlobals();
    return LevelNumToName(m_Profile.GetHeader()->lLastCompletedLevel + 1);
}

// 0x003dfec0: ZLevelLinking::GetCurrentLevelName (44 bytes)
const char *ZLevelLinking::GetCurrentLevelName() {
    return LevelNumToName(GetCurrentLevelNum());
}

// 0x003dfeec: ZLevelLinking::GetNextSceneName (940 bytes)
zstring ZLevelLinking::GetNextSceneName() {
    sHeader *pHeader = m_Profile.GetHeader();
    zstring sName;
    IncNextSceneType();
    switch (pHeader->nextSceneNameType) {
    case M00_SAVE_AND_CONTINUE:
        sName = "saveandcontinue";
        m_Profile.GetHeader()->nextSceneNameType = INTROMOVIE;
        WriteGlobals();
        break;
    case INTROMOVIE:
        sName = szIntroMovie;
        pHeader->nextSceneNameType = LLNONE;
        break;
    case INTERVIEW:
        if (pHeader->lLastCompletedLevel == LEVEL_M13) {
            pHeader->lLastCompletedLevel = LEVEL_M01;
            sName = "HitmanBloodmoney";
            break;
        }
        sName = s_asLevelname[pHeader->lCurrentLevel][pHeader->nextSceneNameType];
        pHeader->nextSceneNameType = BRIEFING;
        WriteGlobals();
        break;
    case LOAD:
        sName = s_asLevelname[pHeader->lCurrentLevel][pHeader->nextSceneNameType];
        break;
    case WEAPONS:
        sName = szWeaponFileName;
        break;
    case NAME:
        sName.format("%s/%s_MAIN", s_asLevelname[pHeader->lCurrentLevel][pHeader->nextSceneNameType], s_asLevelname[pHeader->lCurrentLevel][pHeader->nextSceneNameType]);
        break;
    case BRIEFING:
        sName.format("%s/%s_briefing", GetCurrentLevelName(), GetCurrentLevelName());
        break;
    case NEWSPAPERSTATS:
        sName.format("%s/%s_News", LevelNumToName(m_Profile.GetHeader()->lLastCompletedLevel), LevelNumToName(m_Profile.GetHeader()->lLastCompletedLevel));
        break;
    case MISSION_DEBRIEFING:
        sName.format("%s/%s_postmission", LevelNumToName(m_Profile.GetHeader()->lLastCompletedLevel), LevelNumToName(m_Profile.GetHeader()->lLastCompletedLevel));
        break;
    default:
        sName.clean();
        break;
    }
    return sName;
}

// 0x003e0298: ZLevelLinking::IncNextSceneType (876 bytes)
void ZLevelLinking::IncNextSceneType() {
    int8 lLoop = 2;
    bool bLooped = false;
    while (lLoop != 0) {
        switch (m_Profile.GetHeader()->nextSceneNameType) {
        case INTROMOVIE:
            if (g_pSysInterface->GetOption("NoBriefing", 0)) {
                m_Profile.GetHeader()->nextSceneNameType = NAME;
            }
            break;
        case LLNONE:
            if (g_pSysInterface->GetOption("NoBriefing", 0)) {
                m_Profile.GetHeader()->nextSceneNameType = NAME;
                break;
            }
            m_Profile.GetHeader()->nextSceneNameType = INTERVIEW;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][INTERVIEW], "") != 0) {
                break;
            }
        case INTERVIEW:
            if (g_pSysInterface->GetOption("NoBriefing", 0)) {
                m_Profile.GetHeader()->nextSceneNameType = NAME;
                break;
            }
            m_Profile.GetHeader()->nextSceneNameType = BRIEFING;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][BRIEFING], "") != 0) {
                break;
            }
        case BRIEFING:
            if (g_pSysInterface->GetOption("NoBriefing", 0)) {
                m_Profile.GetHeader()->nextSceneNameType = NAME;
                break;
            }
            m_Profile.GetHeader()->nextSceneNameType = LOAD;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][LOAD], "") != 0) {
                break;
            }
        case LOAD:
            m_Profile.GetHeader()->nextSceneNameType = NAME;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][NAME], "") != 0) {
                break;
            }
        case NAME:
            m_Profile.GetHeader()->nextSceneNameType = MISSION_DEBRIEFING;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lLastCompletedLevel][MISSION_DEBRIEFING], "") != 0) {
                break;
            }
        case MISSION_DEBRIEFING:
            m_Profile.GetHeader()->nextSceneNameType = NEWSPAPERSTATS;
            if (strcasecmp(s_asLevelname[m_Profile.GetHeader()->lLastCompletedLevel][NEWSPAPERSTATS], "") != 0) {
                break;
            }
        case NEWSPAPERSTATS:
            m_Profile.GetHeader()->nextSceneNameType = INTERVIEW;
            strcasecmp(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][INTERVIEW], "");
            break;
        case UNLOCKS:
        case WEAPONS:
        default:
            bLooped = true;
            break;
        case M00_SAVE_AND_CONTINUE:
            break;
        }
        if (bLooped) {
            --lLoop;
        } else {
            lLoop = 0;
        }
    }
    WriteGlobals();
}

// 0x003e0604: ZLevelLinking::GetNextSceneHideout (56 bytes)
bool ZLevelLinking::GetNextSceneHideout(bool bClear) {
    bool bHideout = m_Profile.bNextSceneHideout;
    if (bClear) {
        m_Profile.bNextSceneHideout = false;
    }
    WriteGlobals();
    return bHideout;
}

// 0x003e063c: ZLevelLinking::CompleteCurrentLevel (536 bytes)
void ZLevelLinking::CompleteCurrentLevel() {
    int32 lMask = 1;
    m_Profile.GetHeader()->lCompletedLevelsFlags |= lMask << m_Profile.GetHeader()->lCurrentLevel;
    if (s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][UNLOCKS]) {
        for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; ++i) {
            if (stristr(s_asLevelname[m_Profile.GetHeader()->lCurrentLevel][UNLOCKS], s_asLevelname[i][NAME])) {
                m_Profile.GetHeader()->lUnlockedLevelsFlags |= lMask << i;
            }
        }
    }
    m_Profile.GetHeader()->lLastCompletedLevel = m_Profile.GetHeader()->lCurrentLevel;
    char *pszBuildTag = 0;
    bool bDemo = g_pSysInterface->GetOption("BuildTag", &pszBuildTag) && pszBuildTag && strcasecmp(pszBuildTag, "Demo") == 0;
    if (m_Profile.GetHeader()->lCurrentLevel == LEVEL_M00 && !bDemo) {
        m_Profile.bTrainingCompleted = true;
        m_Profile.bNextSceneHideout = true;
    }
    if (IsStatGiving(m_Profile.GetHeader()->lCurrentLevel)) {
        m_Profile.GetHeader()->nextSceneNameType = NAME;
    } else {
        m_Profile.GetHeader()->nextSceneNameType = NEWSPAPERSTATS;
    }
    if (m_Profile.GetHeader()->lCurrentLevel != LEVEL_M13) {
        ++m_Profile.GetHeader()->lCurrentLevel;
    } else {
        m_Profile.GetHeader()->lCurrentLevel = LEVEL_M01;
    }
    WriteGlobals();
}

// 0x003e0854: ZLevelLinking::UncompleteLevel (52 bytes)
void ZLevelLinking::UncompleteLevel(int32 iLevelNum) {
    m_Profile.GetHeader()->lCompletedLevelsFlags &= ~(1 << iLevelNum);
}

// 0x003e0888: ZLevelLinking::IsCompleted (56 bytes)
bool ZLevelLinking::IsCompleted(int32 lNum) {
    if (lNum == 0) {
        return m_Profile.bTrainingCompleted;
    }
    int32 lMask = 1 << lNum;
    return lMask & m_Profile.GetHeader()->lCompletedLevelsFlags;
}

// 0x003e08c0: ZLevelLinking::IsCompleted (48 bytes)
bool ZLevelLinking::IsCompleted(const char *sName) {
    return IsCompleted(LevelNameToNum(sName));
}

// 0x003e08f0: ZLevelLinking::IsStatGiving (96 bytes)
bool ZLevelLinking::IsStatGiving(int32 lNum) {
    char *pszBuildTag = 0;
    if (lNum == 0 && g_pSysInterface->GetOption("BuildTag", &pszBuildTag) && pszBuildTag && strcasecmp(pszBuildTag, "Demo") != 0) {
        return false;
    }
    return true;
}

// 0x003e0950: ZLevelLinking::GetFirstSuitcaseItem (184 bytes)
bool ZLevelLinking::GetFirstSuitcaseItem(sSuitcaseItem &suitcaseItem, bool bClear, bool bIncludeAvailable) {
    if (bClear) {
        m_lLastItemIdx = 0;
    }
    if (m_lLastItemIdx == m_Profile.GetHeader()->lNumAvailableItems) {
        return false;
    }
    for (int32 lIndex = m_lLastItemIdx; lIndex < m_Profile.GetHeader()->lNumAvailableItems; ++lIndex) {
        if (m_Profile.GetHeader()->aAvailableItems[lIndex].bInSuitcase || bIncludeAvailable) {
            suitcaseItem = m_Profile.GetHeader()->aAvailableItems[lIndex];
            m_lLastItemIdx = ++lIndex;
            return true;
        }
    }
    return false;
}

// 0x003e0a08: ZLevelLinking::GetNextSuitcaseItem (32 bytes)
bool ZLevelLinking::GetNextSuitcaseItem(sSuitcaseItem &suitcaseItem, bool bIncludeAvailable) {
    return GetFirstSuitcaseItem(suitcaseItem, false, bIncludeAvailable);
}

// 0x003e0a28: ZLevelLinking::PutItemInSuitcase (140 bytes)
bool ZLevelLinking::PutItemInSuitcase(EHM3ItemType itemType) {
    sSuitcaseItem suitcaseItem;
    int32 lIndex = GetAvailableItem(itemType, suitcaseItem);
    if (lIndex < 0) {
        return false;
    }
    if (!suitcaseItem.bInSuitcase) {
        ++m_Profile.GetHeader()->lNumSuitcaseItems;
    }
    m_Profile.GetHeader()->aAvailableItems[lIndex].bInSuitcase = true;
    WriteGlobals();
    return true;
}

// 0x003e0ab4: ZLevelLinking::RemoveItemFromSuitcase (136 bytes)
bool ZLevelLinking::RemoveItemFromSuitcase(EHM3ItemType itemType) {
    sSuitcaseItem suitcaseItem;
    int32 lIndex = GetAvailableItem(itemType, suitcaseItem);
    if (lIndex < 0) {
        return false;
    }
    if (suitcaseItem.bInSuitcase) {
        --m_Profile.GetHeader()->lNumSuitcaseItems;
    }
    m_Profile.GetHeader()->aAvailableItems[lIndex].bInSuitcase = false;
    WriteGlobals();
    return true;
}

// 0x003e0b3c: ZLevelLinking::GetSuitcaseItem (160 bytes)
bool ZLevelLinking::GetSuitcaseItem(EHM3ItemType itemType, sSuitcaseItem &suitcaseItem) {
    for (int32 lIndex = 0; lIndex < m_Profile.GetHeader()->lNumAvailableItems; ++lIndex) {
        if (m_Profile.GetHeader()->aAvailableItems[lIndex].ItemType == itemType) {
            if (m_Profile.GetHeader()->aAvailableItems[lIndex].bInSuitcase) {
                suitcaseItem = m_Profile.GetHeader()->aAvailableItems[lIndex];
                return true;
            }
            return false;
        }
    }
    return false;
}

// 0x003e0bdc: ZLevelLinking::ClearSuitcase (100 bytes)
void ZLevelLinking::ClearSuitcase() {
    sSuitcaseItem suitcaseItem;
    if (GetFirstSuitcaseItem(suitcaseItem, true, false)) {
        RemoveItemFromSuitcase(suitcaseItem.ItemType);
        while (GetNextSuitcaseItem(suitcaseItem, false)) {
            RemoveItemFromSuitcase(suitcaseItem.ItemType);
        }
    }
}

// 0x003e0c40: ZLevelLinking::GetAvailableItem (100 bytes)
bool ZLevelLinking::GetAvailableItem(int32 lItemNo, sSuitcaseItem &suitcaseItem) {
    if (lItemNo < 0 || lItemNo >= m_Profile.GetHeader()->lNumAvailableItems) {
        return false;
    }
    suitcaseItem = m_Profile.GetHeader()->aAvailableItems[lItemNo];
    return true;
}

// 0x003e0ca4: ZLevelLinking::GetAvailableItem (136 bytes)
int32 ZLevelLinking::GetAvailableItem(EHM3ItemType itemType, sSuitcaseItem &suitcaseItem) {
    for (int32 lIndex = 0; lIndex < m_Profile.GetHeader()->lNumAvailableItems; ++lIndex) {
        if (m_Profile.GetHeader()->aAvailableItems[lIndex].ItemType == itemType) {
            suitcaseItem = m_Profile.GetHeader()->aAvailableItems[lIndex];
            return lIndex;
        }
    }
    return -1;
}

// 0x003e0d2c: ZLevelLinking::GetNextAvailableItem (32 bytes)
bool ZLevelLinking::GetNextAvailableItem(sSuitcaseItem &suitcaseItem) {
    return GetFirstSuitcaseItem(suitcaseItem, false, true);
}

// 0x003e0d4c: ZLevelLinking::AddAvailableItem (360 bytes)
bool ZLevelLinking::AddAvailableItem(sSuitcaseItem suitcaseItem, bool bTouchAvailableUpgrades) {
    sHeader *pHeader = m_Profile.GetHeader();
    if (pHeader->lNumAvailableItems == 64) {
        return false;
    }
    bool bItemExists = false;
    int32 lIndex = 0;
    for (; lIndex < pHeader->lNumAvailableItems; ++lIndex) {
        if (pHeader->aAvailableItems[lIndex].ItemType == suitcaseItem.ItemType) {
            pHeader->aAvailableItems[lIndex].lNumAmmo = suitcaseItem.lNumAmmo;
            if (suitcaseItem.lUpgradeMask != 0xffffffff) {
                pHeader->aAvailableItems[lIndex].lUpgradeMask = suitcaseItem.lUpgradeMask;
            }
            if (bTouchAvailableUpgrades) {
                pHeader->aAvailableItems[lIndex].lUpgradesAvailable = suitcaseItem.lUpgradesAvailable;
            }
            if (pHeader->aAvailableItems[lIndex].bInSuitcase && !suitcaseItem.bInSuitcase) {
                --pHeader->lNumSuitcaseItems;
            }
            bItemExists = true;
            if (!pHeader->aAvailableItems[lIndex].bInSuitcase && suitcaseItem.bInSuitcase) {
                ++pHeader->lNumSuitcaseItems;
            }
            break;
        }
    }
    if (!bItemExists) {
        pHeader->aAvailableItems[lIndex] = suitcaseItem;
        ++pHeader->lNumAvailableItems;
        if (suitcaseItem.bInSuitcase) {
            ++pHeader->lNumSuitcaseItems;
        }
    }
    WriteGlobals();
    return true;
}

// 0x003e0eb4: ZLevelLinking::RemoveAvailableItem (184 bytes)
void ZLevelLinking::RemoveAvailableItem(EHM3ItemType itemType) {
    sHeader *header = m_Profile.GetHeader();
    for (int32 lIndex = 0; lIndex < header->lNumAvailableItems; ++lIndex) {
        if (header->aAvailableItems[lIndex].ItemType == itemType) {
            for (int32 lMove = lIndex; lMove < header->lNumAvailableItems - 1; ++lMove) {
                header->aAvailableItems[lMove] = header->aAvailableItems[lMove + 1];
            }
            --header->lNumAvailableItems;
            return;
        }
    }
}

// 0x003e0f6c: ZLevelLinking::AddAvailableItem (120 bytes)
bool ZLevelLinking::AddAvailableItem(ZItem *pItem, bool bDontTouchAvailableUpgrades) {
    sSuitcaseItem suitcaseItem;
    suitcaseItem.set(ZHM3ItemTool::GetHM3Type(pItem), 0, 0xffffffff, 0, false);
    sSuitcaseItem &rItem = suitcaseItem;
    return AddAvailableItem(rItem, bDontTouchAvailableUpgrades);
}

// 0x003e0fe4: ZLevelLinking::IsProfileValid (12 bytes)
bool ZLevelLinking::IsProfileValid() {
    return m_Profile.sProfileName[0] != 0;
}

// 0x003e0ff0: ZLevelLinking::ReassignButtons (8 bytes)
OBM_FN void ZLevelLinking::ReassignButtons() {}

// 0x003e0ff8: ZLevelLinking::OverrideAction (300 bytes)
void ZLevelLinking::OverrideAction(int iActionNameIdx, int iDevice, int iControlid) {
    Action::ZHandle ah_Tmp1(s_asActionNames[iActionNameIdx][0]);
    ah_Tmp1.Override(&iDevice, &iControlid);
    m_Profile.aButtonConfigInfo[iActionNameIdx].iControlid = iControlid;
    m_Profile.aButtonConfigInfo[iActionNameIdx].iDevice = iDevice;
    int8 j = 1;
    for (; j < 3; ++j) {
        if (strlen(s_asActionNames[iActionNameIdx][j]) == 0) {
            break;
        }
        if (j == 1) {
            Action::ZHandle ah_Tmp2(s_asActionNames[iActionNameIdx][j]);
            ah_Tmp2.Override(&iDevice, &iControlid);
        } else {
            Action::ZHandle ah_Tmp3(s_asActionNames[iActionNameIdx][j]);
            ah_Tmp3.Override(&iDevice, &iControlid);
        }
    }
}

// 0x003e1124: ZLevelLinking::Clear (200 bytes)
void ZLevelLinking::Clear() {
    m_Profile.sProfileName[0] = 0;
    m_Profile.bTrainingCompleted = false;
    m_Profile.bNextSceneHideout = false;
    for (int i = 0; i < 4; ++i) {
        memset(&m_Profile.aHeaders[i], 0, sizeof(sHeader));
        m_Profile.aHeaders[i].lNumStats = 0;
        m_Profile.aHeaders[i].lNumSuitcaseItems = 0;
        m_Profile.aHeaders[i].lNumAvailableItems = 0;
        m_Profile.aHeaders[i].lCompletedLevelsFlags = 0;
        m_Profile.aHeaders[i].lUnlockedLevelsFlags = 2;
        m_Profile.aHeaders[i].lLastCompletedLevel = LEVEL_M00;
        m_Profile.aHeaders[i].lCurrentLevel = LEVEL_M00;
        m_Profile.aHeaders[i].nextSceneNameType = LLNONE;
        m_Profile.aHeaders[i].lMoney = 75000;
        SetDifficulty(i);
        AddDefaultAvailableWeapons();
    }
    SetDifficulty(1);
}

// 0x003e11ec: ZLevelLinking::GetStatistics (240 bytes)
bool ZLevelLinking::GetStatistics(const char *pLevelName, sStatStruct &stats) {
    if (!IsStatGiving(LevelNameToNum(pLevelName)) || !IsCompleted(pLevelName)) {
        return false;
    }
    sHeader *header = m_Profile.GetHeader();
    stats = header->aStats[LevelNameToStatNum(pLevelName)];
    return true;
}

// 0x003e12dc: ZLevelLinking::GetStatistics (64 bytes)
bool ZLevelLinking::GetStatistics(int32 lLevelNum, sStatStruct &stats) {
    return GetStatistics(LevelNumToName(lLevelNum), stats);
}

// 0x003e131c: ZLevelLinking::SetStatistics (352 bytes)
void ZLevelLinking::SetStatistics(sStatStruct stats) {
    m_pCom = g_pEngineData->GetGlobalCom();
    sStatStruct previousStats;
    sHeader *header = m_Profile.GetHeader();
    if (header->lCurrentLevel == LEVEL_M00) {
        m_Profile.bTrainingCompleted = true;
    }
    if (!GetStatistics(stats.lCurrentLevel, previousStats)) {
        ++header->lNumStats;
    }
    header->aStats[LevelNumToStatNum(stats.lCurrentLevel)] = stats;
    WriteGlobals();
}

// 0x003e147c: ZLevelLinking::ReadGlobals (164 bytes)
void ZLevelLinking::ReadGlobals() {
    MYSTR sTemp;
    char tmp[65535];
    m_pCom = g_pEngineData->GetGlobalCom();
    int32 lBlockSize = m_pCom->GetVal("dataProfile", tmp);
    if (lBlockSize != 0) {
        memcpy(&m_Profile, tmp, lBlockSize);
    }
}

// 0x003e1520: ZLevelLinking::WriteGlobals (84 bytes)
void ZLevelLinking::WriteGlobals() {
    m_pCom = g_pEngineData->GetGlobalCom();
    m_pCom->SetVal("dataProfile", reinterpret_cast<const char *>(&m_Profile), sizeof(sProfileHeader), CCOM_TYPE_CHAR);
}

// 0x003e1574: ZLevelLinking::GetHitmanTotalMoney (68 bytes)
uint32 ZLevelLinking::GetHitmanTotalMoney() {
    uint32 lTotal = 0;
    for (int32 i = 0; i < CAMPAIGN_LEVEL_COUNT; ++i) {
        lTotal += m_Profile.GetHeader()->aStats[i].lMoney;
    }
    return lTotal;
}

// 0x003e15b8: ZLevelLinking::IsGameInProgress (88 bytes)
bool ZLevelLinking::IsGameInProgress() {
    if (strcasecmp(m_Profile.sProfileName, "SingleSceneRun") == 0) {
        return false;
    }
    return m_Profile.GetHeader()->lCurrentLevel != -1;
}

// 0x003e1610: ZLevelLinking::IncMoney (48 bytes)
void ZLevelLinking::IncMoney(int32 iMoney) {
    sHeader *header = m_Profile.GetHeader();
    int32 money = header->lMoney + iMoney;
    if (money < 0) {
        money = 0;
    }
    header->lMoney = money;
}

// 0x003e1640: ZLevelLinking::IncNotoriety (64 bytes)
void ZLevelLinking::IncNotoriety(int32 iNotoriety) {
    sHeader *header = m_Profile.GetHeader();
    int32 notoriety = header->lNotoriety + iNotoriety;
    if (notoriety < 0) {
        header->lNotoriety = 0;
    } else if (notoriety > 100) {
        header->lNotoriety = 100;
    } else {
        header->lNotoriety = notoriety;
    }
}

// 0x003e1680: ZLevelLinking::IncNumOfSaves (84 bytes)
void ZLevelLinking::IncNumOfSaves() {
    int32 lDifficulty = GetDifficulty();
    m_Profile.aHeaders[lDifficulty].aStats[GetCurrentLevelNum()].lNumSaves++;
}

// 0x003e16d4: ZLevelLinking::GetNumOfSaveGamesAllowed (68 bytes)
int ZLevelLinking::GetNumOfSaveGamesAllowed() {
    int32 lDifficulty = m_Profile.lDifficulty;
    int aSaveGamesAllowed[4] = { -1, 7, 3, 0 };
    return aSaveGamesAllowed[lDifficulty];
}

// 0x003e1718: sProfileHeader::SetName (68 bytes)
void sProfileHeader::SetName(const zstring &sName) {
    int32 lLength = sName.size();
    strncpy(sProfileName, sName.c_str(), ZMAX(lLength, 63));
    sProfileName[63] = 0;
}

// 0x003e175c: sProfileHeader::SaveOptions (88 bytes)
void sProfileHeader::SaveOptions() {
    IOptionsInterface *pOptions = g_pGameData->GetMenuElements()->GetOptionsInterface();
    pOptions->SaveOptions(m_aiOptions, 32, 0);
}

// 0x003e17b4: sProfileHeader::LoadOptions (88 bytes)
void sProfileHeader::LoadOptions() {
    IOptionsInterface *pOptions = g_pGameData->GetMenuElements()->GetOptionsInterface();
    pOptions->LoadOptions(m_aiOptions, 32, 0);
}

// 0x003e180c: ZLevelLinking::SetLastCompletedLevelStats (100 bytes)
void ZLevelLinking::SetLastCompletedLevelStats(const sStatStruct &stats) {
    m_Profile.GetHeader()->m_lastCompletedLevelStats = stats;
}

// 0x003e1870: ZLevelLinking::GetLastCompletedLevelStats (100 bytes)
void ZLevelLinking::GetLastCompletedLevelStats(sStatStruct &stats) {
    stats = m_Profile.GetHeader()->m_lastCompletedLevelStats;
}

