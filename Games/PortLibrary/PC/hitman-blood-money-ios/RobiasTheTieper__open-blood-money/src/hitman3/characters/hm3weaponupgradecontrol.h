#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONUPGRADECONTROL_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONUPGRADECONTROL_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zgroup.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"
#include "hitman3/characters/hm3weaponupgrade.h"

struct REFTAB;
class ZHM3ItemWeaponCustom;

struct ZHM3WeaponUpgradeControlLayoutCheck;

class ZHM3WeaponUpgradeControl : public ZGROUP {
    friend struct ZHM3WeaponUpgradeControlLayoutCheck;

public:
    ZHM3WeaponUpgradeControl(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3WeaponUpgradeControl();
    virtual void ClassInit();
    virtual void CopyData(const ZGEOM *pZSourceGeom);
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    EWeaponTypes GetWeaponType(const char *szWeaponName);
    void GetUpgradeList(EWeaponTypes eWeaponType, REFTAB *pReftab);
    ZHM3WeaponUpgrade *GetUpgrade(EWeaponTypes eWeaponType, EUpgradeType eUpgrade);
    void ApplyUpgrades(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, REFTAB *pReftab, bool bIncludeEffect);
    bool ApplyUpgrade(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, EUpgradeType eUpgrade, bool bIncludeEffect);
    void ApplyDefaultUpgrades(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon);
    void AddVisibleBonesFromUpgrade(ZHM3ItemWeaponCustom *pWeapon, ZHM3WeaponUpgrade *pUpgrade);
    void HideVisibleBonesFromUpgrade(ZHM3ItemWeaponCustom *pWeapon, ZHM3WeaponUpgrade *pUpgrade);
    void FixCustomSMGBones(EWeaponTypes eWeaponType, ZHM3ItemWeaponCustom *pWeapon, EUpgradeType eUpgrade);

private:
    void InitWeaponReferences();

    ZHM3WeaponUpgradeWeapon *m_pWeaponUgradeGroups[eWTLast]; // 0x4c
};

typedef char check_zhm3weaponupgradecontrol_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponUpgradeControl) == 0x60)) ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZHM3WeaponUpgradeControlLayoutCheck {
    typedef char check_zhm3weaponupgradecontrol_groups_offset[((unsigned int)&(((ZHM3WeaponUpgradeControl *)0)->m_pWeaponUgradeGroups) == 0x4c) ? 1 : -1];
};
#endif

#endif
