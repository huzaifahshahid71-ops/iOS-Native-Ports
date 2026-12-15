#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONUPGRADE_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_HM3WEAPONUPGRADE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/geomsbase/zgeomvalidator.h"
#include "engine/geomsbase/zgroup.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/camera/basecamera.h"
#include "hitman3/levelcontrol/weaponupgradeutils.h"

namespace RTP { struct ZPropertyInfo; }
struct REFTAB;

enum EUpgradeTier {
    UPGRADE_TIER1 = 0,
    UPGRADE_TIER2 = 1,
    UPGRADE_TIER3 = 2,
    UPGRADE_TIER4 = 3,
    UPGRADE_TIER5 = 4
};

enum EPropertyType {
    ePTNearDamage = 0,
    ePTFarDamage = 1,
    ePTDamageMultiplier = 2,
    ePTNearRange = 3,
    ePTFarRange = 4,
    ePTImpact = 5,
    ePTRecoilX = 6,
    ePTRecoilY = 7,
    ePTRecoilXY = 8,
    ePTPrecisionDeg = 9,
    ePTMuzzleVelocity = 10,
    ePTProjectilesPerMagazine = 11,
    ePTShotsPerMinute = 12
};

enum EPropertyFunc {
    ePFSetValue = 0,
    ePFAddValue = 1,
    ePFSubValue = 2,
    ePFMultValue = 3,
    ePFDivValue = 4,
    ePFMaxValue = 5,
    ePFMinValue = 6,
    ePFIncAbsValue = 7,
    ePFDecAbsValue = 8
};

class ZHM3ItemWeaponCustom;

struct ZHM3WeaponUpgradeWeaponLayoutCheck;
struct ZHM3WeaponUpgradeLayoutCheck;
struct ZHM3WeaponUpgradeGeomLayoutCheck;

class ZHM3WeaponUpgrade;

class ZHM3WeaponUpgradeWeapon : public ZGROUP {
    friend struct cProperties;
    friend struct ZHM3WeaponUpgradeWeaponLayoutCheck;
public:
    ZHM3WeaponUpgradeWeapon(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3WeaponUpgradeWeapon();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void CopyData(const ZGEOM *pZSourceGeom);
    ZHM3WeaponUpgrade *GetUpgrade(EUpgradeType eUpgrade);
    void ApplyDefaultBones(ZHM3ItemWeaponCustom *pWeapon);
private:
    REFTAB *m_pDefaultBones;    // 0x4c
};

class ZHM3WeaponUpgrade : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZHM3WeaponUpgradeLayoutCheck;
    friend class ZHM3WeaponUpgradeControl;
    friend class ZHM3WeaponUpgradeWeapon;
    friend class ZWeaponUpgradeUtils;
public:
    ZHM3WeaponUpgrade(const char *pName, ZBaseGeom *pBaseGeom);
    virtual ~ZHM3WeaponUpgrade();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void ClassInit();
    void CopyData(const ZGEOM *pZSourceGeom);
    static ZMessageResolver m_msgApplyUpgrade;
    void ApplyUpgrade(ZHM3ItemWeaponCustom *pWeapon, bool bIncludeEffect);
    EUpgradeType GetUpgradeType() const { return m_eType; }
    EUpgradeTier GetTier() const { return m_eTier; }
private:
    float m_fCost;              // 0x10
    EUpgradeType m_eType;       // 0x14
    REFTAB *m_pRequires;        // 0x18
    REFTAB *m_pExcludes;        // 0x1c
    REFTAB *m_BoneIncludes;     // 0x20
    REFTAB *m_BoneExcludes;     // 0x24
    EUpgradeTier m_eTier;       // 0x28
};

inline bool IsWeaponUpgrade(ZBaseGeom *pChild) {
    return IsGeomType<ZHM3WeaponUpgrade>(pChild);
}

class ZHM3WeaponUpgradeGeom : public ZSTDOBJ {
    friend struct cProperties;
    friend struct ZHM3WeaponUpgradeGeomLayoutCheck;
public:
    ZHM3WeaponUpgradeGeom(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {}
    virtual ~ZHM3WeaponUpgradeGeom();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
private:
    EUpgradeType m_eType;       // 0x10
};

class ZHM3WeaponUpgradeProperty : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    virtual const ZPropertyInfo &GetProperties() const;
    virtual EEventPriority GetEventPriority() const;
    virtual void Init();
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    virtual int32 Command(ZMSG Msg, void *pData);
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgApplyUpgrade;
    void ApplyUpgrade(ZHM3ItemWeaponCustom *pWeapon);
    float GetValue(ZHM3ItemWeaponCustom *pWeapon);
    float ProcessValue(ZHM3ItemWeaponCustom *pWeapon, float fValue);
    void SetValue(ZHM3ItemWeaponCustom *pWeapon, float fValue);
private:
    EPropertyType m_eProperty;          // 0x30
    EPropertyFunc m_ePropertyFunc;      // 0x34
    float m_fValue;                     // 0x38
};

typedef char check_zhm3weaponupgradeweapon_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponUpgradeWeapon) == 0x50)) ? 1 : -1];
typedef char check_zhm3weaponupgrade_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponUpgrade) == 0x2c)) ? 1 : -1];
typedef char check_zhm3weaponupgradegeom_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponUpgradeGeom) == 0x14)) ? 1 : -1];
typedef char check_zhm3weaponupgradeproperty_size[(sizeof(void *) != 4 || (sizeof(ZHM3WeaponUpgradeProperty) == 0x3c)) ? 1 : -1];

#endif
