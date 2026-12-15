// The game data's port fixes: the silenced custom weapons of a mission's statistics
// read only what the suitcase holds (the original reads an unset record), find the
// Hardballer picked up in a mission, and record the custom shotgun in its own field
// (the original writes it to the machine gun's).
// Kept out of the game source (port/overrides.json, docs/development/port/overrides.md).
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/levelcontrol/levellinking.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zstring.h"
#include "openblood/crt.h"

// The copied game code below switches on enums without every value, as the game does.
#pragma GCC diagnostic ignored "-Wswitch"

// Port copy of ZHM3GameData::GiveDefaultWeapons (src/hitman3/hitman3/hm3gamedata.cpp, 0x003d9d8c).
void ZHM3GameData::GiveDefaultWeapons()
{
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    bool bIsHideout = !striwcmp(g_pEngineData->GetSceneName(), "*Hideout*");
    int iLevelNum = pLevelLinking->GetCurrentLevelNum();
    EHM3ItemType aStandardDefaultWeapons[8];
    int iNumOfStandardDefaultWeapons;
    int i;
    if (iLevelNum == LEVEL_M13 && !bIsHideout) {
        return;
    }
    if (iLevelNum == LEVEL_M00 && !bIsHideout) {
        aStandardDefaultWeapons[0] = eHM3CC_FiberWire_01;
        aStandardDefaultWeapons[1] = eHM3Binoculars;
        aStandardDefaultWeapons[2] = eHM3ItemCoin;
        iNumOfStandardDefaultWeapons = 3;
    } else {
        aStandardDefaultWeapons[0] = eHM3CC_FiberWire_01;
        aStandardDefaultWeapons[1] = eHM3Binoculars;
        aStandardDefaultWeapons[2] = eHM3ItemCoin;
        aStandardDefaultWeapons[3] = eHM3CC_Syringe_Anastetic_01;
        aStandardDefaultWeapons[4] = eHM3CC_Syringe_Poison_01;
        aStandardDefaultWeapons[5] = eHM3RemoteBomb;
        aStandardDefaultWeapons[6] = eHM3RemoteControl;
        iNumOfStandardDefaultWeapons = 7;
    }
    for (i = 0; i < iNumOfStandardDefaultWeapons; i++) {
        sSuitcaseItem availableSuitcaseItem;
        int32 iReturn = pLevelLinking->GetAvailableItem(aStandardDefaultWeapons[i], availableSuitcaseItem);
        if (iReturn < 0) {
            continue;
        }
        pLevelLinking->PutItemInSuitcase(aStandardDefaultWeapons[i]);
    }
    SAdditionalWeapons aAdditionalWeapon[3] = {
        { eHM3PainKillers, 1 << IU_PAINKILLERS },
        { eHM3Adrenaline, 1 << IU_ADRENALINE },
        { eHM3ItemVestKevlar, (1 << IU_KEVLARVEST) | (1 << IU_FLAK_VEST) | (1 << IU_FLEXIBLE_FLAK_VEST) }
    };
    for (i = 0; i < 3; i++) {
        sSuitcaseItem availableSuitcaseItem;
        int32 iReturn = pLevelLinking->GetAvailableItem(aAdditionalWeapon[i].eItemType, availableSuitcaseItem);
        if (iReturn < 0 || (availableSuitcaseItem.lUpgradeMask & aAdditionalWeapon[i].iBitField) == 0) {
            continue;
        }
        pLevelLinking->PutItemInSuitcase(aAdditionalWeapon[i].eItemType);
    }
    char *pszBuildTag = 0;
    g_pSysInterface->GetOption("BuildTag", &pszBuildTag);
    if (pszBuildTag && strcasecmp(pszBuildTag, "Demo") == 0) {
        if (iLevelNum == LEVEL_M00) {
            sSuitcaseItem availableSuitcaseItem;
            pLevelLinking->GetAvailableItem(eHM3Binoculars, availableSuitcaseItem);
            availableSuitcaseItem.lUpgradeMask |= 1 << IU_IMPROVED_BINOCULAR_OPTICS;
            availableSuitcaseItem.lUpgradesAvailable |= 1 << IU_IMPROVED_BINOCULAR_OPTICS;
            pLevelLinking->AddAvailableItem(availableSuitcaseItem, true);
        }
    }
    if (iLevelNum == -1) {
        return;
    }
    EHM3ItemType aCustomWeapons[5] = {
        eHM3CustomHardballer, eHM3CustomSniper, eHM3CustomSMG, eHM3CustomMG, eHM3CustomSG
    };
    sStatStruct &Stats = pLevelLinking->GetProfileHeader()->aHeaders[pLevelLinking->GetDifficulty()].aStats[iLevelNum];
    for (i = 0; i < 5; i++) {
        sSuitcaseItem suitcaseItem;
        bool bPacked = pLevelLinking->GetSuitcaseItem(aCustomWeapons[i], suitcaseItem);
        if (!bPacked && aCustomWeapons[i] == eHM3CustomHardballer)
            bPacked = pLevelLinking->GetSuitcaseItem(eHM3CustomHardballerPickup, suitcaseItem);
        uint32 iSilenced = bPacked && (suitcaseItem.lUpgradeMask & ((static_cast<uint64>(1) << UT_Silencer1) | (static_cast<uint64>(1) << UT_Silencer2))) != 0;
        switch (aCustomWeapons[i]) {
        case eHM3CustomHardballer:
            Stats.lCustomHardballerSilenced = iSilenced;
            break;
        case eHM3CustomSniper:
            Stats.lCustomSniperSilenced = iSilenced;
            break;
        case eHM3CustomSMG:
            Stats.lCustomSMGSilenced = iSilenced;
            break;
        case eHM3CustomMG:
            Stats.lCustomMGSilenced = iSilenced;
            break;
        case eHM3CustomSG:
            Stats.lCustomSGSilenced = iSilenced;
            break;
        }
    }
}
