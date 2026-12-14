#include "hitman3/characters/hm3weaponupgradecontrol.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/characters/hm3items.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "openblood/crt.h"

TypeID ZHM3WeaponUpgradeControl::m_Id = 0;
TypeID ZHM3WeaponUpgradeControl::m_Mask = 0;
ZFactoryProducer<ZHM3WeaponUpgradeControl> ZHM3WeaponUpgradeControl_Producer(0x100437,
    ZGEOMCLASSINFO("ZHM3WeaponUpgradeControl", sizeof(ZHM3WeaponUpgradeControl), 0, 0x100437, 0, "ZGROUP",
        ZGeomValidator<ZHM3WeaponUpgradeControl>::SetTypeIDAndMask, &ZHM3WeaponUpgradeControl::m_Id, &ZHM3WeaponUpgradeControl::m_Mask));
ZGEOMCLASSINFO &ZHM3WeaponUpgradeControl::m_OldClassInfo = ZHM3WeaponUpgradeControl_Producer.m_Data;

// 0x00393520: ZHM3WeaponUpgradeControl::ZHM3WeaponUpgradeControl (64 bytes)
ZHM3WeaponUpgradeControl::ZHM3WeaponUpgradeControl(const char *pName, ZBaseGeom *pBaseGeom) : ZGROUP(pName, pBaseGeom) {
    if (g_pGameData) {
        GetHM3GameData()->SetWeaponUpgradeControl(this);
    }
}

// 0x00393560: ZHM3WeaponUpgradeControl::ClassInit (20 bytes)
void ZHM3WeaponUpgradeControl::ClassInit() {
    InitWeaponReferences();
}

// 0x00393574: ZHM3WeaponUpgradeControl::CopyData (20 bytes)
void ZHM3WeaponUpgradeControl::CopyData(const ZGEOM *pZSourceGeom) {
    ZGROUP::CopyData(pZSourceGeom);
}

// 0x00393588: ZHM3WeaponUpgradeControl::InitWeaponReferences (188 bytes)
void ZHM3WeaponUpgradeControl::InitWeaponReferences() {
    m_pWeaponUgradeGroups[eWTSniper] = static_cast<ZHM3WeaponUpgradeWeapon *>(FindGeom("CustomRifleSniper", 0));
    m_pWeaponUgradeGroups[eWTHandgun] = static_cast<ZHM3WeaponUpgradeWeapon *>(FindGeom("CustomGunHardballer", 0));
    m_pWeaponUgradeGroups[eWTMachineGun] = static_cast<ZHM3WeaponUpgradeWeapon *>(FindGeom("CustomRifleAssault", 0));
    m_pWeaponUgradeGroups[eWTSubMachineGun] = static_cast<ZHM3WeaponUpgradeWeapon *>(FindGeom("CustomSmg", 0));
    m_pWeaponUgradeGroups[eWTShotgun] = static_cast<ZHM3WeaponUpgradeWeapon *>(FindGeom("CustomRifleShotgun", 0));
}

// 0x00393644: ZHM3WeaponUpgradeControl::GetWeaponType (168 bytes)
EWeaponTypes ZHM3WeaponUpgradeControl::GetWeaponType(const char *szWeaponName) {
    if (strcasecmp("Custom_AssaultRifle", szWeaponName) == 0) {
        return eWTMachineGun;
    }
    if (strcasecmp("Custom_Pistol", szWeaponName) == 0) {
        return eWTHandgun;
    }
    if (strcasecmp("Custom_Pistol_PICKUP", szWeaponName) == 0) {
        return eWTHandgun;
    }
    if (strcasecmp("Custom_ShotGun", szWeaponName) == 0) {
        return eWTShotgun;
    }
    if (strcasecmp("Custom_SubMachineGun", szWeaponName) == 0) {
        return eWTSubMachineGun;
    }
    return eWTSniper;
}

// 0x003936ec: ZHM3WeaponUpgradeControl::GetUpgrade (36 bytes)
ZHM3WeaponUpgrade *ZHM3WeaponUpgradeControl::GetUpgrade(EWeaponTypes eWeaponType, EUpgradeType eUpgrade) {
    return m_pWeaponUgradeGroups[eWeaponType]->GetUpgrade(eUpgrade);
}

// 0x00393710: ZHM3WeaponUpgradeControl::GetUpgradeList (184 bytes)
void ZHM3WeaponUpgradeControl::GetUpgradeList(EWeaponTypes eWeaponType, REFTAB *pReftab) {
    for (ZBaseGeom *pChild = m_pWeaponUgradeGroups[eWeaponType]->m_pGroupFirst; pChild; pChild = pChild->Next()) {
        if (IsWeaponUpgrade(pChild)) {
            pReftab->Add(reinterpret_cast<REF>(pChild->m_pExtraGeom));
        }
    }
}

// 0x003937c8: ZHM3WeaponUpgradeControl::ApplyUpgrades (184 bytes)
void ZHM3WeaponUpgradeControl::ApplyUpgrades(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, REFTAB *pReftab, bool bIncludeEffect) {
    if (pReftab) {
        RefRun run;
        pReftab->RunInitNxtRef(&run);
        REF rUpgrade = pReftab->RunNxtRef(&run);
        while (run._RunPtr) {
            if (!ApplyUpgrade(eWeaponType, pWeapon, static_cast<EUpgradeType>(rUpgrade), bIncludeEffect)) {
                pReftab->RunDelRef(&run);
            }
            rUpgrade = pReftab->RunNxtRef(&run);
        }
    }
}

// 0x00393880: ZHM3WeaponUpgradeControl::ApplyUpgrade (200 bytes)
bool ZHM3WeaponUpgradeControl::ApplyUpgrade(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, EUpgradeType eUpgrade, bool bIncludeEffect) {
    ZHM3WeaponUpgrade *pUpgrade = GetUpgrade(eWeaponType, eUpgrade);
    if (pUpgrade) {
        pUpgrade->ApplyUpgrade(pWeapon, bIncludeEffect);
        AddVisibleBonesFromUpgrade(pWeapon, pUpgrade);
        HideVisibleBonesFromUpgrade(pWeapon, pUpgrade);
        if (eWeaponType == eWTSubMachineGun) {
            FixCustomSMGBones(eWeaponType, pWeapon, eUpgrade);
        }
        return true;
    }
    return false;
}

// 0x00393948: ZHM3WeaponUpgradeControl::FixCustomSMGBones (312 bytes)
void ZHM3WeaponUpgradeControl::FixCustomSMGBones(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, EUpgradeType eUpgrade) {
    if (eUpgrade == UT_ShortBarrel) {
        if (pWeapon->IsUpgradeInList(UT_Silencer1)) {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type1");
        } else if (pWeapon->IsUpgradeInList(UT_Silencer2)) {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type2");
        }
        if (pWeapon->IsUpgradeInList(UT_LaserSight)) {
            pWeapon->RemoveVisibleBone("W_Bone_LaserSight");
        }
    } else if (eUpgrade == UT_Silencer1) {
        if (pWeapon->IsUpgradeInList(UT_ShortBarrel)) {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type1");
        } else {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type01_Short");
        }
    } else if (eUpgrade == UT_Silencer2) {
        if (pWeapon->IsUpgradeInList(UT_ShortBarrel)) {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type2");
        } else {
            pWeapon->RemoveVisibleBone("W_Bone_Silencer_Type02_Short");
        }
    } else if (eUpgrade == UT_LaserSight) {
        if (pWeapon->IsUpgradeInList(UT_ShortBarrel)) {
            pWeapon->RemoveVisibleBone("W_Bone_LaserSight");
        } else {
            pWeapon->RemoveVisibleBone("W_Bone_LaserSight01_ShortBarrel");
        }
    }
}

// 0x00393a80: ZHM3WeaponUpgradeControl::AddVisibleBonesFromUpgrade (152 bytes)
void ZHM3WeaponUpgradeControl::AddVisibleBonesFromUpgrade(ZHM3ItemWeaponCustom *pWeapon, ZHM3WeaponUpgrade *pUpgrade) {
    if (pUpgrade->m_BoneIncludes) {
        RefRun run;
        pUpgrade->m_BoneIncludes->RunInitNxtRef(&run);
        REF rBone = pUpgrade->m_BoneIncludes->RunNxtRef(&run);
        while (run._RunPtr) {
            pWeapon->AddVisibleBone(ZGEOM::RefToPtr(rBone)->Name());
            rBone = pUpgrade->m_BoneIncludes->RunNxtRef(&run);
        }
    }
}

// 0x00393b18: ZHM3WeaponUpgradeControl::HideVisibleBonesFromUpgrade (152 bytes)
void ZHM3WeaponUpgradeControl::HideVisibleBonesFromUpgrade(ZHM3ItemWeaponCustom *pWeapon, ZHM3WeaponUpgrade *pUpgrade) {
    if (pUpgrade->m_BoneExcludes) {
        RefRun run;
        pUpgrade->m_BoneExcludes->RunInitNxtRef(&run);
        REF rBone = pUpgrade->m_BoneExcludes->RunNxtRef(&run);
        while (run._RunPtr) {
            pWeapon->RemoveVisibleBone(ZGEOM::RefToPtr(rBone)->Name());
            rBone = pUpgrade->m_BoneExcludes->RunNxtRef(&run);
        }
    }
}

// 0x00393bb0: ZHM3WeaponUpgradeControl::ApplyDefaultUpgrades (36 bytes)
void ZHM3WeaponUpgradeControl::ApplyDefaultUpgrades(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon) {
    m_pWeaponUgradeGroups[eWeaponType]->ApplyDefaultBones(pWeapon);
}

// 0x00393bd4: __static_initialization_and_destruction_0 (340 bytes)

// 0x00393d28: global constructors keyed to ZHM3WeaponUpgradeControl::m_Id (28 bytes)

// 0x00393d44: global destructors keyed to ZHM3WeaponUpgradeControl::m_Id (28 bytes)

// 0x00467230: ZHM3WeaponUpgradeControl::~ZHM3WeaponUpgradeControl (36 bytes)
ZHM3WeaponUpgradeControl::~ZHM3WeaponUpgradeControl() {
}

// 0x00467254: ZHM3WeaponUpgradeControl::~ZHM3WeaponUpgradeControl (52 bytes)

// 0x00467288: ZHM3WeaponUpgradeControl::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponUpgradeControl::GetProperties() const {
    return Info;
}

// 0x00467294: ZHM3WeaponUpgradeControl::GetObjectId (12 bytes)
TypeID ZHM3WeaponUpgradeControl::GetObjectId() const {
    return m_Id;
}

// 0x004672a0: ZHM3WeaponUpgradeControl::GetObjectIdAndMask (28 bytes)
void ZHM3WeaponUpgradeControl::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004672bc: ZHM3WeaponUpgradeControl::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3WeaponUpgradeControl::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004672c8: ZGeomValidator<ZHM3WeaponUpgradeControl>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3WeaponUpgradeControl>::SetTypeIDAndMask(TypeID, TypeID);

// 0x004672dc: ZFactoryProducer<ZHM3WeaponUpgradeControl>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3WeaponUpgradeControl>::Create(ZGEOMCLASSINFO &);

// 0x00467324: znew_placement<ZHM3WeaponUpgradeControl, char const*, ZBaseGeom*> (48 bytes)
template ZHM3WeaponUpgradeControl *znew_placement<ZHM3WeaponUpgradeControl, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);
