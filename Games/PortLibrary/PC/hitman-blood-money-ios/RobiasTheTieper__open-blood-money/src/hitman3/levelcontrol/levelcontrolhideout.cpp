#include "hitman3/levelcontrol/levelcontrolhideout.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/hitman3/hm3gamedata.h"
#include "hitman3/gui/gui.h"
#include "engine/enginedata/enginedatabase.h"

ZROUTCLASSINFO ZBoxPrimitive_LevelControlHideout_ClassInfo("ZBoxPrimitive_LevelControlHideout", sizeof(ZHM3LevelControlHideout), 0, "LevelControlHideout", "ZBoxPrimitive", 1, ZEventBase::ROUTCASE_FrameUpdate | ZEventBase::ROUTCASE_Command | ZEventBase::ROUTCASE_FrameUpdateWhenPaused, 0);
ZFactoryProducer<ZHM3LevelControlHideout> ZHM3LevelControlHideout_Producer("ZBoxPrimitive_LevelControlHideout", ZBoxPrimitive_LevelControlHideout_ClassInfo);
ZFactoryProducer<ZHM3LevelControlHideout> ZHM3LevelControlHideout_Producer2("LevelControlHideout", ZBoxPrimitive_LevelControlHideout_ClassInfo);

// 0x003e267c: ZHM3LevelControlHideout::Init (128 bytes)
void ZHM3LevelControlHideout::Init() {
    ZHM3LevelControl::Init();
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    if (pLevelLinking) {
        if (!pLevelLinking->IsGameInProgress()) {
            pLevelLinking->Init(0, "SingleSceneRun", false);
        }
    }
    m_iNumberOfAmmoTypes = 0;
    GetHM3GameData()->GetGUI()->m_bMapDisabled = true;
}

// 0x003e26fc: ZHM3LevelControlHideout::Init2 (20 bytes)
void ZHM3LevelControlHideout::Init2() {
    ZHM3LevelControl::Init2();
}

// 0x003e2710: ZHM3LevelControlHideout::PostInit2 (8 bytes)
void ZHM3LevelControlHideout::PostInit2() {}

// 0x003e2718: ZHM3LevelControlHideout::MusicInit (20 bytes)
void ZHM3LevelControlHideout::MusicInit() {
    ZHM3LevelControl::MusicInit();
}

// 0x003e272c: ZHM3LevelControlHideout::End (20 bytes)
void ZHM3LevelControlHideout::End() {
    ZHM3LevelControl::End();
}

// 0x003e2740: ZHM3LevelControlHideout::CharacterKilled (20 bytes)
void ZHM3LevelControlHideout::CharacterKilled(REF rCharacter) {
    ZHM3LevelControl::CharacterKilled(rCharacter);
}

// 0x003e2754: ZHM3LevelControlHideout::Command (32 bytes)
// The hideout forwards the command to the level-control base and reports
// success to the caller.
int32 ZHM3LevelControlHideout::Command(ZMSG Msg, void *pData) {
    ZHM3LevelControl::Command(Msg, pData);
    return 0;
}

// 0x003e2774: ZHM3LevelControlHideout::FrameUpdate (20 bytes)
void ZHM3LevelControlHideout::FrameUpdate() {
    ZHM3LevelControl::FrameUpdate();
}

// 0x003e2788: ZHM3LevelControlHideout::MissionCompleted (264 bytes)
void ZHM3LevelControlHideout::MissionCompleted() {
    ZLevelLinking *pLevelLinking = GetHM3GameData()->GetLevelLinking();
    zstring sFileName = zstring("HitmanBloodmoney");
    if (pLevelLinking->IsGameInProgress() && pLevelLinking->GetNextSceneHideout(true)) {
        pLevelLinking->GetNextLevelName(true);
        sFileName = pLevelLinking->GetNextSceneName();
    }
    g_pEngineData->UnloadScene();
    g_pEngineData->LoadScene(sFileName.c_str());
}

// 0x003e2890: ZHM3LevelControlHideout::InsertAddAmmoType (80 bytes)
void ZHM3LevelControlHideout::InsertAddAmmoType(EHM3ItemType eAmmoType) {
    for (int i = 0; i < m_iNumberOfAmmoTypes; i++) {
        if (m_eAvailableAmmoType[i] == eAmmoType) {
            return;
        }
    }
    if (m_iNumberOfAmmoTypes < 15) {
        m_eAvailableAmmoType[m_iNumberOfAmmoTypes] = eAmmoType;
    }
    m_iNumberOfAmmoTypes++;
}

// 0x003e28e0: ZHM3LevelControlHideout::IsAmmoTypeAvailable (60 bytes)
bool ZHM3LevelControlHideout::IsAmmoTypeAvailable(EHM3ItemType eAmmoType) {
    for (int i = 0; i < m_iNumberOfAmmoTypes; i++) {
        if (m_eAvailableAmmoType[i] == eAmmoType) {
            return true;
        }
    }
    return false;
}

// 0x003e291c: ZHM3LevelControlHideout::CheckItem (492 bytes)
bool ZHM3LevelControlHideout::CheckItem(REF rItem) {
    bool bFound = false;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    ZLevelLinking *pLL = GetHM3GameData()->GetLevelLinking();
    if (pLL && pItem && IsGeomType<ZHM3ItemWeapon>(pItem)) {
        sSuitcaseItem TempItem;
        int iAvailableItems = pLL->GetProfileHeader()->GetHeader()->lNumAvailableItems;
        for (int i = 0; i < iAvailableItems; i++) {
            if (pLL->GetAvailableItem(i, TempItem) && static_cast<ZHM3ItemWeapon *>(pItem)->GetHM3ItemType() == TempItem.ItemType) {
                ZItemTemplateWeapon *pWeaponTemplate = static_cast<ZHM3ItemWeapon *>(pItem)->GetWeaponTemplate();
                ZItemTemplateAmmo *pAmmoTemplate = pWeaponTemplate->GetAmmoTemplate(0);
                // The original records the template match in bFound, adds the
                // ammo type for it and then marks the item as found anyway.
                bFound = IsGeomType<ZHM3ItemTemplateAmmo>(pAmmoTemplate);
                if (bFound) {
                    InsertAddAmmoType(static_cast<ZHM3ItemTemplateAmmo *>(pAmmoTemplate)->GetHM3ItemType());
                }
                bFound = true;
                break;
            }
        }
    } else if (pLL && pItem && IsGeomType<ZHM3ItemAmmo>(pItem)) {
        bFound = IsAmmoTypeAvailable(static_cast<ZHM3ItemAmmo *>(pItem)->GetHM3ItemType()) != 0;
    }
    pItem->Hide(!bFound);
    return bFound;
}

// 0x003e2b08: ZHM3LevelControlHideout::CheckCustomWeaponState (352 bytes)
bool ZHM3LevelControlHideout::CheckCustomWeaponState(REF rItem) {
    ZWeaponUpgradeUtils weaponUpgrades;
    ZLevelLinking *pLL = GetHM3GameData()->GetLevelLinking();
    EUpgradeType upgradeType = UT_Dummy;
    ZItem *pItem = static_cast<ZItem *>(ZGEOM::RefToPtr(rItem));
    if (pLL && pItem && IsGeomType<ZHM3ItemWeaponCustom>(pItem)) {
        sSuitcaseItem suitcaseItem;
        if (pLL->GetAvailableItem(ZHM3ItemTool::GetHM3Type(pItem), suitcaseItem) != -1) {
            if (ZHM3ItemTool::GetHM3Type(pItem) == eHM3CustomHardballer) {
                if (suitcaseItem.lUpgradeMask && (suitcaseItem.lUpgradeMask & (1 << UT_DualAction))) {
                    ReplaceCustomPistolWithDualShit(static_cast<ZHM3ItemWeapon *>(pItem), suitcaseItem);
                    return true;
                }
            }
            bool bFirst = true;
            if (suitcaseItem.lUpgradeMask) {
                while (weaponUpgrades.GetNextEnabledUpgrade(suitcaseItem.ItemType, upgradeType, bFirst)) {
                    static_cast<ZHM3ItemWeaponCustom *>(pItem)->AddUpgrade(upgradeType);
                    bFirst = false;
                }
            }
            static_cast<ZHM3ItemWeaponCustom *>(pItem)->ApplyUpgrades(true);
            return true;
        }
        static_cast<ZHM3ItemWeaponCustom *>(pItem)->ClearUpgrades();
    }
    return false;
}

// 0x003e2c68: ZHM3LevelControlHideout::ReplaceCustomPistolWithDualShit (536 bytes)
void ZHM3LevelControlHideout::ReplaceCustomPistolWithDualShit(ZHM3ItemWeapon *pOrigweapon, sSuitcaseItem &suitcaseitem) {
    bool bFirst = true;
    ZWeaponUpgradeUtils weaponUpgrades;
    ZHitman3 *pHM = GetHM3GameData()->GetHitman();
    EUpgradeType upgradeType = UT_Dummy;
    pHM->AddItemToInventory(eHM3CustomHardballerPickup, false);
    ZItem *pPickupItem = pHM->GetItemInInventory(eHM3CustomHardballerPickup);
    if (!pPickupItem) {
        return;
    }
    pPickupItem->SetItemOwner(0, 0, true, true);
    pPickupItem->SetState(IS_NORMAL, 0);
    ZHM3ItemTemplateWeapon *pMaster = pHM->DualWeaponsGetMasterWeaponTemplate(
        static_cast<ZHM3ItemTemplateWeapon *>(pPickupItem->GetItemTemplate()));
    ZHM3ItemWeapon *pRight;
    ZHM3ItemWeapon *pLeft;
    pHM->DualWeaponsCreateWeapons(pMaster, &pRight, &pLeft);
    if (suitcaseitem.lUpgradeMask) {
        while (weaponUpgrades.GetNextEnabledUpgrade(eHM3CustomHardballer, upgradeType, bFirst)) {
            static_cast<ZHM3ItemWeaponCustom *>(pPickupItem)->AddUpgrade(upgradeType);
            static_cast<ZHM3ItemWeaponCustom *>(pRight)->AddUpgrade(upgradeType);
            static_cast<ZHM3ItemWeaponCustom *>(pLeft)->AddUpgrade(upgradeType);
            bFirst = false;
        }
    }
    M33 m0;
    V3 v0;
    static_cast<ZHM3ItemWeaponCustom *>(pPickupItem)->ApplyUpgrades(false);
    static_cast<ZHM3ItemWeaponCustom *>(pRight)->ApplyUpgrades(true);
    static_cast<ZHM3ItemWeaponCustom *>(pLeft)->ApplyUpgrades(false);
    static_cast<ZItemWeapon *>(pPickupItem)->SetProjectilesInMagazine(pRight->GetProjectilesPerMagazine() * 2);
    pHM->DualWeaponsDestroyWeapons(pMaster, false);
    pOrigweapon->GetMainItemRootTM(m0, v0);
    v0[1] -= 15.0f;
    pPickupItem->SetRootTM(m0, v0);
    pOrigweapon->SetState(IS_HIDE, 0);
}

// 0x003e2e80: __static_initialization_and_destruction_0 (616 bytes)

// 0x003e30e8: global constructors keyed to ZBoxPrimitive_LevelControlHideout_ClassInfo (28 bytes)

// 0x003e3104: global destructors keyed to ZBoxPrimitive_LevelControlHideout_ClassInfo (28 bytes)

// 0x004762bc: ZHM3LevelControlHideout::~ZHM3LevelControlHideout (144 bytes)
ZHM3LevelControlHideout::~ZHM3LevelControlHideout() {}

// 0x0047634c: ZHM3LevelControlHideout::~ZHM3LevelControlHideout (160 bytes)

// 0x004763ec: ZHM3LevelControlHideout::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3LevelControlHideout::GetProperties() const {
    return Info;
}

// 0x004763f8: ZFactoryProducer<ZHM3LevelControlHideout>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3LevelControlHideout>::Create(ZROUTCLASSINFO &);
