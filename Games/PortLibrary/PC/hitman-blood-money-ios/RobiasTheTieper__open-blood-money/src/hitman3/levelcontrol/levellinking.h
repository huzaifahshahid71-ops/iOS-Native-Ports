#ifndef OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELLINKING_H
#define OPENBLOOD_INCLUDE_HITMAN3_LEVELCONTROL_LEVELLINKING_H

#include "openblood/engine_types.h"
#include "hitman3/characters/hm3itemtype.h"
#include "common/zstl/zstlstring.h"
#include "openblood/crt.h"

class ZItem;
class CGlobalCom;

enum EBriefingDetailType {
    eBriefingTypeNoType = 0,
    eBriefingTypeTarget = 1,
    eBriefingTypeRetrieve = 2,
    eBriefingTypeEscape = 3,
    eBriefingTypeDispose = 4,
    eBriefingTypeProtect = 5,
    eBriefingTypeOptional = 6
};

enum ELevelNameType {
    NAME = 0,
    UNLOCKS = 1,
    INTERVIEW = 2,
    BRIEFING = 3,
    WEAPONS = 4,
    LOAD = 5,
    NEWSPAPERSTATS = 6,
    MISSION_DEBRIEFING = 7,
    INTROMOVIE = 8,
    LLNONE = 9,
    M00_SAVE_AND_CONTINUE = 10
};

enum ECampaignLevelIndex {
    LEVEL_M00 = 0,
    LEVEL_M01 = 1,
    LEVEL_M03 = 2,
    LEVEL_M04 = 3,
    LEVEL_M05 = 4,
    LEVEL_M06 = 5,
    LEVEL_M02 = 6,
    LEVEL_M08 = 7,
    LEVEL_M09 = 8,
    LEVEL_M10 = 9,
    LEVEL_M11 = 10,
    LEVEL_M12 = 11,
    LEVEL_M13 = 12,
    CAMPAIGN_LEVEL_COUNT = 13
};

struct sStatStruct {
    sStatStruct() { memset(this, 0, sizeof(sStatStruct)); }
    uint32 lRatingScore;                // 0x000
    uint32 eNoise;                      // 0x004, ENoiseRating
    uint32 eViolence;                   // 0x008, EViolenceRating
    uint32 eSpecial;                    // 0x00c, ESpecialRating
    uint32 lNoise;                      // 0x010
    uint32 lViolence;                   // 0x014
    uint32 lCurrentLevel;               // 0x018
    uint32 lShotsFired;                 // 0x01c
    uint32 lShotsHit;                   // 0x020
    uint32 lShotsMissed;                // 0x024
    uint32 lHeadShots;                  // 0x028
    uint32 lCleanKills;                 // 0x02c
    uint32 lTargetCleanKills;           // 0x030
    uint32 lAccidentKills;              // 0x034
    uint32 lAlarms;                     // 0x038
    uint32 lWitnesses;                  // 0x03c
    uint32 lEnemiesKilled;              // 0x040
    uint32 lEnemiesSedated;             // 0x044
    uint32 lEnemiesWounded;             // 0x048
    uint32 lEnemiesPushedToDeath;       // 0x04c
    uint32 lPoliceMenKilled;            // 0x050
    uint32 lPoliceMenWounded;           // 0x054
    uint32 lInnocentsKilled;            // 0x058
    uint32 lInnocentsWounded;           // 0x05c
    uint32 lVIPsKilled;                 // 0x060
    uint32 lVIPsWounded;                // 0x064
    uint32 lTargetsSniped;              // 0x068
    uint32 lTargetsKilled;              // 0x06c
    uint32 lTargetsWounded;             // 0x070
    uint32 lFiberwireKills;             // 0x074
    uint32 lCloseCombatKills;           // 0x078
    EHM3ItemType ePreferredWeapon;      // 0x07c
    uint32 lPreferredWeaponKills;       // 0x080
    uint32 lNoisyShots;                 // 0x084
    uint32 lNumSaves;                   // 0x088
    uint32 lBodiesHidden;               // 0x08c
    uint32 lDisguisesUsed;              // 0x090
    uint32 lImpersonations;             // 0x094
    uint32 lAgencyPickups;              // 0x098
    uint32 lTime;                       // 0x09c
    uint32 lMoney;                      // 0x0a0
    uint32 lSuitLeftOnLevel;            // 0x0a4
    EHM3ItemType alTargetKilledWith[6]; // 0x0a8
    uint32 lMainTargetNumber;           // 0x0c0
    uint32 lTargetsPoisoned;            // 0x0c4
    uint32 lFriskFailed;                // 0x0c8
    uint32 bGhostFailed;                // 0x0cc
    uint32 lBodiesFound;                // 0x0d0
    uint32 lTargetBodiesFound;          // 0x0d4
    uint32 lSedatedBodiesFound;         // 0x0d8
    uint32 lCoverBlown;                 // 0x0dc
    uint32 lBloodTrailsFound;           // 0x0e0
    uint32 lNotoriety;                  // 0x0e4
    uint32 lTotalNotoriety;             // 0x0e8
    uint32 lCaughtOnTape;               // 0x0ec
    uint32 lBribesBought;               // 0x0f0
    uint32 lCustomWeaponsLeftOnLevel;   // 0x0f4
    uint32 lCustomSniperSilenced;       // 0x0f8
    uint32 lCustomHardballerSilenced;   // 0x0fc
    uint32 lCustomSGSilenced;           // 0x100
    uint32 lCustomMGSilenced;           // 0x104
    uint32 lCustomSMGSilenced;          // 0x108
};

enum EItemUpgrades {
    IU_PAINKILLERS = 0,
    IU_IMPROVED_BINOCULAR_OPTICS = 1,
    IU_IMPROVED_LOCKPICK = 2,
    IU_KEVLARVEST = 3,
    IU_ENHANCED_BOMB_REMOTE = 4,
    IU_ADRENALINE = 5,
    IU_EXTRA_BOMB = 6,
    IU_FLAK_VEST = 7,
    IU_CRATT_SCHULTZ_LOCKPICK = 8,
    IU_FOIL_PADDED_SUIT_CASE = 9,
    IU_FLEXIBLE_FLAK_VEST = 10
};

struct sSuitcaseItem {
    EHM3ItemType ItemType;     // 0x00
    int32 lNumAmmo;            // 0x04
    uint64 lUpgradeMask;       // 0x08
    uint64 lUpgradesAvailable; // 0x10
    bool bInSuitcase;          // 0x18

    void set(EHM3ItemType itemType, int lAmmo, unsigned long upgradeMask, unsigned long upgradesAvailable, bool inSuitcase) {
        ItemType = itemType;
        lNumAmmo = lAmmo;
        lUpgradeMask = upgradeMask;
        lUpgradesAvailable = upgradesAvailable;
        bInSuitcase = inSuitcase;
    }
};

struct sHeader {
    int64 lTime;                                // 0x0000
    int32 lCompletedLevelsFlags;                // 0x0008
    int32 lUnlockedLevelsFlags;                 // 0x000c
    int8 lBoughtIntels[CAMPAIGN_LEVEL_COUNT];   // 0x0010
    bool bIngameSave;                           // 0x001d
    bool bEnableLevelMenu;                      // 0x001e
    int32 lLastCompletedLevel;                  // 0x0020
    int32 lCurrentLevel;                        // 0x0024
    int32 lNumStats;                            // 0x0028
    int32 lNumSuitcaseItems;                    // 0x002c
    int32 lNumAvailableItems;                   // 0x0030
    uint32 lMoney;                              // 0x0034
    uint32 lNotoriety;                          // 0x0038
    ELevelNameType nextSceneNameType;           // 0x003c
    sStatStruct aStats[CAMPAIGN_LEVEL_COUNT];   // 0x0040
    sSuitcaseItem aAvailableItems[64];          // 0x0de0
    bool m_bCurrentLevelCompletedBefore;        // 0x15e0
    sStatStruct m_lastCompletedLevelStats;      // 0x15e4
};

struct sButtonConfigInfo {
    int iDevice;    // 0x0
    int iControlid; // 0x4
};

struct sProfileHeader {
    char sProfileName[64];                      // 0x0000
    sHeader aHeaders[4];                        // 0x0040
    int32 lSaveID;                              // 0x5c00
    int32 lDifficulty;                          // 0x5c04
    bool bTrainingCompleted;                    // 0x5c08
    bool bNextSceneHideout;                     // 0x5c09
    char sLatestSavegame[128];                  // 0x5c0a
    sButtonConfigInfo aButtonConfigInfo[32];    // 0x5c8c
    int m_aiOptions[32];                        // 0x5d8c

    sHeader *GetHeader() { return &aHeaders[lDifficulty]; }
    void SetName(const zstring &sName);
    void SaveOptions();
    void LoadOptions();
};

class ZLevelLinking {
public:
    ZLevelLinking();
    ~ZLevelLinking();
    void Initialize();
    static const char *s_asLevelname[CAMPAIGN_LEVEL_COUNT][8];
    static const char *s_asActionNames[32][3];
    static const char *szWeaponFileName;
    static const char *szIntroMovie;

    void Init(int32 lDifficulty, const char *pProfileName, bool bClear);
    void SetDifficulty(int32 lDifficulty);
    bool IsProfileValid();
    void ReassignButtons();
    void OverrideAction(int iActionNameIdx, int iDevice, int iControlid);
    int32 SetCurrentLevel(int32 lNum);
    int32 SetCurrentLevel(const char *pLevelName);
    int32 GetCurrentLevelNum();
    bool GetStatistics(int32 lLevelNum, sStatStruct &stats);
    bool GetStatistics(const char *pLevelName, sStatStruct &stats);
    void SetStatistics(sStatStruct stats);
    void SetLastCompletedLevelStats(const sStatStruct &stats);
    void GetLastCompletedLevelStats(sStatStruct &stats);
    void AddDefaultAvailableWeapons();
    bool IsGameInProgress();
    const char *GetNextLevelName(bool bSetAsCurrent);
    const char *GetCurrentLevelName();
    bool GetNextSceneHideout(bool bClear);
    zstring GetNextSceneName();
    void IncNextSceneType();
    const char *LevelNumToName(int32 lNum);
    int32 LevelNameToNum(const char *sName);
    int32 LevelNameToStatNum(const char *sName);
    int32 LevelNumToStatNum(int32 lNum);
    void CompleteCurrentLevel();
    void UncompleteLevel(int32 iLevelNum);
    bool IsCompleted(const char *sName);
    bool IsCompleted(int32 lNum);
    bool IsStatGiving(int32 lNum);
    void GetSuitcaseItemReset() { m_lLastItemIdx = 0; }
    bool GetFirstSuitcaseItem(sSuitcaseItem &suitcaseItem, bool bClear, bool bIncludeAvailable);
    bool GetNextSuitcaseItem(sSuitcaseItem &suitcaseItem, bool bIncludeAvailable);
    bool GetSuitcaseItem(EHM3ItemType itemType, sSuitcaseItem &suitcaseItem);
    bool PutItemInSuitcase(EHM3ItemType itemType);
    bool RemoveItemFromSuitcase(EHM3ItemType itemType);
    void ClearSuitcase();
    int32 GetAvailableItem(EHM3ItemType itemType, sSuitcaseItem &suitcaseItem);
    bool GetAvailableItem(int32 lItemNo, sSuitcaseItem &suitcaseItem);
    bool GetNextAvailableItem(sSuitcaseItem &suitcaseItem);
    bool AddAvailableItem(ZItem *pItem, bool bDontTouchAvailableUpgrades);
    bool AddAvailableItem(sSuitcaseItem suitcaseItem, bool bTouchAvailableUpgrades);
    void RemoveAvailableItem(EHM3ItemType itemType);
    bool IsItemAllowedAvailable(EHM3ItemType eItemType);
    void BuyIntel(char lIntel);
    bool IsIntelBought(char lIntel);
    void IncMoney(int32 iMoney);
    uint32 GetHitmanMoney() { return m_Profile.GetHeader()->lMoney; }
    uint32 GetHitmanTotalMoney();
    void IncNotoriety(int32 iNotoriety);
    uint32 GetNotoriety() { return m_Profile.GetHeader()->lNotoriety; }
    void SetNotoriety(uint32 lNotoriety) { m_Profile.GetHeader()->lNotoriety = lNotoriety; }
    void IncNumOfSaves();
    int GetNumOfSaveGamesAllowed();
    void WriteGlobals();
    int32 GetDifficulty() { return m_Profile.lDifficulty; }
    sProfileHeader *GetProfileHeader() { return &m_Profile; }
    // Read directly by the briefing menu elements that build the objective text.
    EBriefingDetailType m_eBriefingDetailType; // 0x0000
private:
    void ReadGlobals();
    void Clear();
    CGlobalCom *m_pCom;                        // 0x0004
    sProfileHeader m_Profile;                  // 0x0008
    int32 m_lLastItemIdx;                      // 0x5e18
};

typedef char check_sstatstruct_size[(sizeof(void *) != 4 || (sizeof(sStatStruct) == 0x10c)) ? 1 : -1];
typedef char check_ssuitcaseitem_size[(sizeof(void *) != 4 || (sizeof(sSuitcaseItem) == 0x20)) ? 1 : -1];
typedef char check_ssuitcaseitem_align[(sizeof(void *) != 4 || (__alignof__(sSuitcaseItem) == 8)) ? 1 : -1];
typedef char check_sheader_size[(sizeof(void *) != 4 || (sizeof(sHeader) == 0x16f0)) ? 1 : -1];
typedef char check_sprofileheader_size[(sizeof(void *) != 4 || (sizeof(sProfileHeader) == 0x5e10)) ? 1 : -1];
typedef char check_zlevellinking_size[(sizeof(void *) != 4 || (sizeof(ZLevelLinking) == 0x5e20)) ? 1 : -1];

#endif
