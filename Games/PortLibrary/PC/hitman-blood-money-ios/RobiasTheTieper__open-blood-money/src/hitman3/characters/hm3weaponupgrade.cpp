#include "engine/system/abs.h"
#include "engine/system/debugbreak.h"
#include "hitman3/characters/hm3weaponupgrade.h"
#include "engine/zstdlib/reftab.h"
#include "hitman3/characters/hm3items.h"
#include "engine/geomsextend/zfactoryproducer.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"

TypeID ZHM3WeaponUpgradeWeapon::m_Id = 0;
TypeID ZHM3WeaponUpgradeWeapon::m_Mask = 0;
ZFactoryProducer<ZHM3WeaponUpgradeWeapon> ZHM3WeaponUpgradeWeapon_Producer(0x100440,
    ZGEOMCLASSINFO("ZHM3WeaponUpgradeWeapon", sizeof(ZHM3WeaponUpgradeWeapon), 0, 0x100440, 0, "ZGROUP",
        ZGeomValidator<ZHM3WeaponUpgradeWeapon>::SetTypeIDAndMask, &ZHM3WeaponUpgradeWeapon::m_Id, &ZHM3WeaponUpgradeWeapon::m_Mask));
ZGEOMCLASSINFO &ZHM3WeaponUpgradeWeapon::m_OldClassInfo = ZHM3WeaponUpgradeWeapon_Producer.m_Data;
TypeID ZHM3WeaponUpgrade::m_Id = 0;
TypeID ZHM3WeaponUpgrade::m_Mask = 0;
ZFactoryProducer<ZHM3WeaponUpgrade> ZHM3WeaponUpgrade_Producer(0x200436,
    ZGEOMCLASSINFO("ZHM3WeaponUpgrade", sizeof(ZHM3WeaponUpgrade), 0, 0x200436, 0, "ZSTDOBJ",
        ZGeomValidator<ZHM3WeaponUpgrade>::SetTypeIDAndMask, &ZHM3WeaponUpgrade::m_Id, &ZHM3WeaponUpgrade::m_Mask));
ZGEOMCLASSINFO &ZHM3WeaponUpgrade::m_OldClassInfo = ZHM3WeaponUpgrade_Producer.m_Data;
TypeID ZHM3WeaponUpgradeGeom::m_Id = 0;
TypeID ZHM3WeaponUpgradeGeom::m_Mask = 0;
ZFactoryProducer<ZHM3WeaponUpgradeGeom> ZHM3WeaponUpgradeGeom_Producer(0x20044c,
    ZGEOMCLASSINFO("ZHM3WeaponUpgradeGeom", sizeof(ZHM3WeaponUpgradeGeom), 0, 0x20044c, 0, "ZSTDOBJ",
        ZGeomValidator<ZHM3WeaponUpgradeGeom>::SetTypeIDAndMask, &ZHM3WeaponUpgradeGeom::m_Id, &ZHM3WeaponUpgradeGeom::m_Mask));
ZGEOMCLASSINFO &ZHM3WeaponUpgradeGeom::m_OldClassInfo = ZHM3WeaponUpgradeGeom_Producer.m_Data;
ZROUTCLASSINFO ZGEOM_WeaponUpgradeProperty_ClassInfo("ZGEOM_WeaponUpgradeProperty", sizeof(ZHM3WeaponUpgradeProperty), 0, "WeaponUpgradeProperty", "ZGEOM", 1000, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZHM3WeaponUpgradeProperty> ZHM3WeaponUpgradeProperty_Producer("ZGEOM_WeaponUpgradeProperty", ZGEOM_WeaponUpgradeProperty_ClassInfo);
ZFactoryProducer<ZHM3WeaponUpgradeProperty> ZHM3WeaponUpgradeProperty_Producer2("WeaponUpgradeProperty", ZGEOM_WeaponUpgradeProperty_ClassInfo);
ZMessageResolver ZHM3WeaponUpgrade::m_msgApplyUpgrade("ApplyWeaponUpgrade");
ZMessageResolver ZHM3WeaponUpgradeProperty::m_msgApplyUpgrade("ApplyWeaponUpgrade");

// 0x003922e8: ZHM3WeaponUpgradeWeapon::ZHM3WeaponUpgradeWeapon (52 bytes)
ZHM3WeaponUpgradeWeapon::ZHM3WeaponUpgradeWeapon(const char *pName, ZBaseGeom *pBaseGeom) : ZGROUP(pName, pBaseGeom) {
    m_pDefaultBones = 0;
}

// 0x0039231c: ZHM3WeaponUpgradeWeapon::~ZHM3WeaponUpgradeWeapon (80 bytes)
ZHM3WeaponUpgradeWeapon::~ZHM3WeaponUpgradeWeapon() {
    delete m_pDefaultBones;
}

// 0x0039236c: ZHM3WeaponUpgradeWeapon::~ZHM3WeaponUpgradeWeapon (84 bytes)

// 0x003923c0: ZHM3WeaponUpgradeWeapon::CopyData (8 bytes)
void ZHM3WeaponUpgradeWeapon::CopyData(const ZGEOM *pZSourceGeom) {}

// 0x003923c8: ZHM3WeaponUpgradeWeapon::GetUpgrade (176 bytes)
ZHM3WeaponUpgrade *ZHM3WeaponUpgradeWeapon::GetUpgrade(EUpgradeType eUpgrade) {
    ZBaseGeom *pChild = m_pGroupFirst;
    ZHM3WeaponUpgrade *pUpgrade = 0;
    while (pChild) {
        if (IsWeaponUpgrade(pChild)) {
            pUpgrade = static_cast<ZHM3WeaponUpgrade *>(pChild->m_pExtraGeom);
            if (pUpgrade->m_eType == eUpgrade) {
                return pUpgrade;
            }
        }
        pChild = pChild->Next();
    }
    return 0;
}

// 0x00392478: ZHM3WeaponUpgradeWeapon::ApplyDefaultBones (152 bytes)
void ZHM3WeaponUpgradeWeapon::ApplyDefaultBones(ZHM3ItemWeaponCustom *pWeapon) {
    if (m_pDefaultBones) {
        RefRun run;
        m_pDefaultBones->RunInitNxtRef(&run);
        REF rBone = m_pDefaultBones->RunNxtRef(&run);
        while (run._RunPtr) {
            pWeapon->AddVisibleBone(ZGEOM::RefToPtr(rBone)->Name());
            rBone = m_pDefaultBones->RunNxtRef(&run);
        }
    }
}

// 0x00392510: ZHM3WeaponUpgrade::ZHM3WeaponUpgrade (64 bytes)
ZHM3WeaponUpgrade::ZHM3WeaponUpgrade(const char *pName, ZBaseGeom *pBaseGeom) : ZSTDOBJ(pName, pBaseGeom) {
    m_pRequires = 0;
    m_pExcludes = 0;
    m_BoneIncludes = 0;
    m_BoneExcludes = 0;
}

// 0x00392550: ZHM3WeaponUpgrade::~ZHM3WeaponUpgrade (164 bytes)
ZHM3WeaponUpgrade::~ZHM3WeaponUpgrade() {
    delete m_pRequires;
    delete m_pExcludes;
    delete m_BoneIncludes;
    delete m_BoneExcludes;
}

// 0x003925f4: ZHM3WeaponUpgrade::~ZHM3WeaponUpgrade (168 bytes)

// 0x0039269c: ZHM3WeaponUpgrade::ClassInit (20 bytes)
void ZHM3WeaponUpgrade::ClassInit() {
    ZSTDOBJ::ClassInit();
}

// 0x003926b0: ZHM3WeaponUpgrade::CopyData (20 bytes)
void ZHM3WeaponUpgrade::CopyData(const ZGEOM *pZSourceGeom) {
    const ZHM3WeaponUpgrade *source = static_cast<const ZHM3WeaponUpgrade *>(pZSourceGeom);
    m_fCost = source->m_fCost;
    m_eType = source->m_eType;
}

// 0x003926c4: ZHM3WeaponUpgrade::ApplyUpgrade (556 bytes)
void ZHM3WeaponUpgrade::ApplyUpgrade(ZHM3ItemWeaponCustom *pWeapon, bool bIncludeEffect) {
    if (bIncludeEffect) {
        SendCommand(m_msgApplyUpgrade, pWeapon, 0);
    }
    ZHM3ItemWeaponCustomTemplate *pTemplate = static_cast<ZHM3ItemWeaponCustomTemplate *>(pWeapon->GetItemTemplate());
    bool bNotifyStatsAboutSilencer = false;
    ZHM3LevelControl *pLCBase = GetHM3GameData()->GetLevelControl();
    switch (m_eType) {
    case UT_Silencer1:
        pWeapon->SetSilencerType(ZHM3ItemTemplateWeapon::eSilentUpTo20);
        bNotifyStatsAboutSilencer = true;
        break;
    case UT_AmmoArmorPiercing:
    case UT_AmmoMagnum:
        pWeapon->SetCanPenetrate(true);
        break;
    case UT_AmmoLowVelocity:
        if (!pTemplate->GetSilencerType()) {
            pWeapon->SetSilencerType(ZHM3ItemTemplateWeapon::eSilentLowVelocityAmmo);
            bNotifyStatsAboutSilencer = true;
        }
        break;
    case UT_Silencer2:
        pWeapon->SetSilencerType(ZHM3ItemTemplateWeapon::eSilentOver20);
        bNotifyStatsAboutSilencer = true;
        break;
    case UT_LaserSight:
        pTemplate->m_CustomData.m_bLaserIndicator = true;
        break;
    case UT_FullAuto:
        pTemplate->SetWeaponOperation(WO_FULLAUTO);
        pWeapon->SetWeaponOperation(WO_FULLAUTO);
        break;
    case UT_ReloadBoost:
        pWeapon->m_nNumOfReloads = 0;
        break;
    case UT_ScopeType1:
        pWeapon->SetScopeType(ZHM3ItemWeaponCustomTemplate::eStandardScope);
        break;
    case UT_ScopeType2:
        pWeapon->SetScopeType(ZHM3ItemWeaponCustomTemplate::eIncreasedZoomScope);
        break;
    case UT_ScopeType3:
        pWeapon->SetScopeType(ZHM3ItemWeaponCustomTemplate::eLargeScope);
        break;
    case UT_NightVision:
        pTemplate->m_CustomData.m_bNightVision = true;
        break;
    case UT_Lightweight:
        pWeapon->SetHasLightWeightFrame(true);
    case UT_CarbonBarrel:
    case UT_ShortBarrel:
    case UT_PistolGrip:
        pWeapon->SetHasBiPod(true);
        break;
    case UT_RedDotSight:
        pTemplate->m_CustomData.m_bRedDot = true;
        break;
    }
    if (bNotifyStatsAboutSilencer && pLCBase) {
        switch (ZHM3ItemTool::GetHM3Type(pWeapon)) {
        case eHM3CustomSniper:
            ZHM3LevelControl::m_stats.lCustomSniperSilenced = 1;
            break;
        case eHM3CustomHardballer:
            ZHM3LevelControl::m_stats.lCustomHardballerSilenced = 1;
            break;
        case eHM3CustomSMG:
            ZHM3LevelControl::m_stats.lCustomSMGSilenced = 1;
            break;
        case eHM3CustomMG:
            ZHM3LevelControl::m_stats.lCustomMGSilenced = 1;
            break;
        case eHM3CustomSG:
            ZHM3LevelControl::m_stats.lCustomSGSilenced = 1;
            break;
        }
    }
}

// 0x003928f0: ZHM3WeaponUpgradeProperty::Init (8 bytes)
void ZHM3WeaponUpgradeProperty::Init() {}

// 0x003928f8: ZHM3WeaponUpgradeProperty::Init2 (8 bytes)
void ZHM3WeaponUpgradeProperty::Init2() {}

// 0x00392900: ZHM3WeaponUpgradeProperty::CopyData (28 bytes)
void ZHM3WeaponUpgradeProperty::CopyData(ZEventBase *pSource) {
    ZHM3WeaponUpgradeProperty *pSourceProperty = static_cast<ZHM3WeaponUpgradeProperty *>(pSource);
    m_eProperty = pSourceProperty->m_eProperty;
    m_ePropertyFunc = pSourceProperty->m_ePropertyFunc;
    m_fValue = pSourceProperty->m_fValue;
}

// 0x0039291c: ZHM3WeaponUpgradeProperty::Command (52 bytes)
int32 ZHM3WeaponUpgradeProperty::Command(ZMSG Msg, void *pData) {
    if (Msg == m_msgApplyUpgrade) {
        ApplyUpgrade(static_cast<ZHM3ItemWeaponCustom *>(pData));
    }
    return 0;
}

// 0x00392950: ZHM3WeaponUpgradeProperty::ApplyUpgrade (76 bytes)
void ZHM3WeaponUpgradeProperty::ApplyUpgrade(ZHM3ItemWeaponCustom *pWeapon) {
    SetValue(pWeapon, ProcessValue(pWeapon, GetValue(pWeapon)));
}

// 0x0039299c: ZHM3WeaponUpgradeProperty::GetValue (480 bytes)
float ZHM3WeaponUpgradeProperty::GetValue(ZHM3ItemWeaponCustom *pWeapon) {
    ZHM3ItemWeaponCustomTemplate *pTemplate = static_cast<ZHM3ItemWeaponCustomTemplate *>(pWeapon->GetItemTemplate());
    switch (m_eProperty) {
    case ePTNearDamage:
        return pWeapon->GetNearDamage();
    case ePTFarDamage:
        return pWeapon->GetFarDamage();
    case ePTDamageMultiplier:
        return pTemplate->GetDamageMultiplier();
    case ePTNearRange:
        return pTemplate->GetNearRange();
    case ePTFarRange:
        return pTemplate->GetFarRange();
    case ePTImpact:
        return pTemplate->GetImpact();
    case ePTRecoilX:
        return pWeapon->GetRecoilStrengthX();
    case ePTRecoilY:
        return pWeapon->GetRecoilStrengthY();
    case ePTRecoilXY: {
        float fRecoilX = pWeapon->GetRecoilStrengthX();
        float fRecoilY = pWeapon->GetRecoilStrengthY();
        return (fRecoilY + fRecoilX) * 0.5f;
    }
    case ePTPrecisionDeg:
        return pWeapon->GetPrecisionDegrees();
    case ePTMuzzleVelocity:
        return pTemplate->GetMuzzleVelocity() * 0.01f;
    case ePTProjectilesPerMagazine:
        return static_cast<float>(pWeapon->GetProjectilesPerMagazine());
    case ePTShotsPerMinute:
        return 60.0f / pTemplate->GetTimeBetweenShots();
    default:
        return 0.0f;
    }
}

// 0x00392b7c: ZHM3WeaponUpgradeProperty::ProcessValue (284 bytes)
float ZHM3WeaponUpgradeProperty::ProcessValue(ZHM3ItemWeaponCustom *pWeapon, float fValue) {
    switch (m_ePropertyFunc) {
    case ePFSetValue:
        return m_fValue;
    case ePFAddValue:
        return fValue + m_fValue;
    case ePFSubValue:
        return fValue - m_fValue;
    case ePFMultValue:
        return m_fValue * fValue;
    case ePFDivValue:
        if (fValue != 0.0f)
            return m_fValue / fValue;
        return 0.0f;
    case ePFMaxValue:
        if (m_fValue < fValue)
            return m_fValue;
        return fValue;
    case ePFMinValue:
        if (m_fValue > fValue)
            return m_fValue;
        return fValue;
    case ePFIncAbsValue:
        if (fValue >= 0.0f)
            return fValue + ZAbs(m_fValue);
        return -(ZAbs(fValue) + ZAbs(m_fValue));
    case ePFDecAbsValue: {
        float fResult;
        if (fValue >= 0.0f) {
            fResult = fValue - ZAbs(m_fValue);
            fResult = fResult < 0.0f ? 0.0f : fResult;
        } else {
            float fAbsValue = ZAbs(fValue);
            fResult = ZAbs(m_fValue) - fAbsValue;
            fResult = fResult > 0.0f ? 0.0f : fResult;
        }
        return fResult;
    }
    default:
        ZDebugBreak();
        return fValue;
    }
}

// 0x00392c98: ZHM3WeaponUpgradeProperty::SetValue (544 bytes)
void ZHM3WeaponUpgradeProperty::SetValue(ZHM3ItemWeaponCustom *pWeapon, float fValue) {
    ZHM3ItemWeaponCustomTemplate *pTemplate = static_cast<ZHM3ItemWeaponCustomTemplate *>(pWeapon->GetItemTemplate());
    switch (m_eProperty) {
    case ePTNearDamage:
        pWeapon->SetNearDamage(fValue);
        break;
    case ePTFarDamage:
        pWeapon->SetFarDamage(fValue);
        break;
    case ePTDamageMultiplier:
        pTemplate->SetDamageMultiplier(fValue);
        break;
    case ePTNearRange:
        pTemplate->SetNearRange(fValue);
        break;
    case ePTFarRange:
        pTemplate->SetFarRange(fValue);
        break;
    case ePTImpact:
        pTemplate->SetImpact(fValue);
        break;
    case ePTRecoilX:
        pWeapon->SetRecoilStrengthX(fValue);
        break;
    case ePTRecoilY:
        pWeapon->SetRecoilStrengthY(fValue);
        break;
    case ePTRecoilXY:
        pWeapon->SetRecoilStrengthX(fValue);
        pWeapon->SetRecoilStrengthY(fValue);
        break;
    case ePTPrecisionDeg:
        pWeapon->SetPrecisionDegrees(fValue);
        break;
    case ePTMuzzleVelocity:
        pTemplate->SetMuzzleVelocity(fValue * 100.0f);
        break;
    case ePTProjectilesPerMagazine:
        pWeapon->SetProjectilesPerMagazine(static_cast<int32>(fValue));
        pWeapon->SetProjectilesInMagazine(pWeapon->GetProjectilesPerMagazine());
        break;
    case ePTShotsPerMinute:
        pTemplate->SetTimeBetweenShots(60.0f / fValue);
        break;
    }
}

// 0x00392eb8: __static_initialization_and_destruction_0 (1584 bytes)

// 0x003934e8: global constructors keyed to ZHM3WeaponUpgradeWeapon::m_Id (28 bytes)

// 0x00393504: global destructors keyed to ZHM3WeaponUpgradeWeapon::m_Id (28 bytes)

// 0x00466e84: ZHM3WeaponUpgradeProperty::~ZHM3WeaponUpgradeProperty (36 bytes)

// 0x00466ea8: ZHM3WeaponUpgradeProperty::~ZHM3WeaponUpgradeProperty (64 bytes)

// 0x00466ee8: ZHM3WeaponUpgradeWeapon::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponUpgradeWeapon::GetProperties() const {
    return Info;
}

// 0x00466ef4: ZHM3WeaponUpgradeWeapon::GetObjectId (12 bytes)
TypeID ZHM3WeaponUpgradeWeapon::GetObjectId() const {
    return m_Id;
}

// 0x00466f00: ZHM3WeaponUpgradeWeapon::GetObjectIdAndMask (28 bytes)
void ZHM3WeaponUpgradeWeapon::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466f1c: ZHM3WeaponUpgradeWeapon::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3WeaponUpgradeWeapon::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466f28: ZHM3WeaponUpgrade::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponUpgrade::GetProperties() const {
    return Info;
}

// 0x00466f34: ZHM3WeaponUpgrade::GetObjectId (12 bytes)
TypeID ZHM3WeaponUpgrade::GetObjectId() const {
    return m_Id;
}

// 0x00466f40: ZHM3WeaponUpgrade::GetObjectIdAndMask (28 bytes)
void ZHM3WeaponUpgrade::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x00466f5c: ZHM3WeaponUpgrade::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3WeaponUpgrade::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x00466f68: ZHM3WeaponUpgradeProperty::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponUpgradeProperty::GetProperties() const {
    return Info;
}

// 0x00466f74: ZHM3WeaponUpgradeProperty::GetEventPriority (8 bytes)
EEventPriority ZHM3WeaponUpgradeProperty::GetEventPriority() const {
    return PRIORITY_SuperHigh;
}

// 0x00466f7c: ZGeomValidator<ZHM3WeaponUpgradeWeapon>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3WeaponUpgradeWeapon>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466f90: ZGeomValidator<ZHM3WeaponUpgrade>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3WeaponUpgrade>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466fa4: ZGeomValidator<ZHM3WeaponUpgradeGeom>::SetTypeIDAndMask (20 bytes)
template void ZGeomValidator<ZHM3WeaponUpgradeGeom>::SetTypeIDAndMask(TypeID, TypeID);

// 0x00466fb8: ZFactoryProducer<ZHM3WeaponUpgradeWeapon>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3WeaponUpgradeWeapon>::Create(ZGEOMCLASSINFO &);

// 0x00467000: ZFactoryProducer<ZHM3WeaponUpgrade>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3WeaponUpgrade>::Create(ZGEOMCLASSINFO &);

// 0x00467048: ZFactoryProducer<ZHM3WeaponUpgradeGeom>::Create (72 bytes)
template ZGEOM *ZFactoryProducer<ZHM3WeaponUpgradeGeom>::Create(ZGEOMCLASSINFO &);

// 0x00467090: ZFactoryProducer<ZHM3WeaponUpgradeProperty>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZHM3WeaponUpgradeProperty>::Create(ZROUTCLASSINFO &);

// 0x004670f4: znew_placement<ZHM3WeaponUpgradeWeapon, char const*, ZBaseGeom*> (48 bytes)
template ZHM3WeaponUpgradeWeapon *znew_placement<ZHM3WeaponUpgradeWeapon, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00467124: znew_placement<ZHM3WeaponUpgrade, char const*, ZBaseGeom*> (48 bytes)
template ZHM3WeaponUpgrade *znew_placement<ZHM3WeaponUpgrade, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00467154: znew_placement<ZHM3WeaponUpgradeGeom, char const*, ZBaseGeom*> (68 bytes)
template ZHM3WeaponUpgradeGeom *znew_placement<ZHM3WeaponUpgradeGeom, const char *, ZBaseGeom *>(void *, const char *, ZBaseGeom *);

// 0x00467198: ZHM3WeaponUpgradeGeom::GetProperties (12 bytes)
const ZPropertyInfo &ZHM3WeaponUpgradeGeom::GetProperties() const {
    return Info;
}

// 0x004671a4: ZHM3WeaponUpgradeGeom::GetObjectId (12 bytes)
TypeID ZHM3WeaponUpgradeGeom::GetObjectId() const {
    return m_Id;
}

// 0x004671b0: ZHM3WeaponUpgradeGeom::GetObjectIdAndMask (28 bytes)
void ZHM3WeaponUpgradeGeom::GetObjectIdAndMask(TypeID &id, TypeID &mask) const {
    id = m_Id;
    mask = m_Mask;
}

// 0x004671cc: ZHM3WeaponUpgradeGeom::GetOldClassInfo (12 bytes)
ZGEOMCLASSINFO *ZHM3WeaponUpgradeGeom::GetOldClassInfo() const {
    return &m_OldClassInfo;
}

// 0x004671d8: ZHM3WeaponUpgradeGeom::~ZHM3WeaponUpgradeGeom (36 bytes)
ZHM3WeaponUpgradeGeom::~ZHM3WeaponUpgradeGeom() {}

// 0x004671fc: ZHM3WeaponUpgradeGeom::~ZHM3WeaponUpgradeGeom (52 bytes)
