#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZPROJECTILE_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZPROJECTILE_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/enginedata/materialdescriptiondb.h"
#include "engine/eventsbase/coli.h"
#include "engine/zstdlib/zmath.h"

class ZGEOM;
struct CProjectileActivate;
struct ZParamParticle;
class ZItemTemplateWeapon;

struct CProjectileActivate {
protected:
    REF m_rOwner;                            // 0x0
    REF m_rWeapon;                           // 0x4
    float m_fSpeed;                          // 0x8
    float m_fRange;                          // 0xc
    bool m_bExplodeOnImpact;                 // 0x10
    bool m_bCanPenetrate;                    // 0x11
    unsigned char unknown_012[0x2];
    V3 m_vTarget;                            // 0x14
    float m_fPrecision;                      // 0x20
    TEnumID m_eAmmoMaterialEnumId;           // 0x24
    ZItemTemplateWeapon *m_pWeaponTemplate;  // 0x28

public:
    CProjectileActivate(REF rOwner, REF rWeapon, float fSpeed, float fRange, bool bExplodeOnImpact, bool bCanPenetrate, const V3 &vTarget, float fPrecision, TEnumID eAmmoMaterialEnumId, ZItemTemplateWeapon *pWeaponTemplate)
        : m_rOwner(rOwner), m_rWeapon(rWeapon), m_fSpeed(fSpeed), m_fRange(fRange),
          m_bExplodeOnImpact(bExplodeOnImpact), m_bCanPenetrate(bCanPenetrate),
          m_fPrecision(fPrecision), m_eAmmoMaterialEnumId(eAmmoMaterialEnumId),
          m_pWeaponTemplate(pWeaponTemplate) {
        v3copy(m_vTarget, vTarget);
    }

    REF Owner() const { return m_rOwner; }
    REF Weapon() const { return m_rWeapon; }
    float Speed() const { return m_fSpeed; }
    float Range() const { return m_fRange; }
    bool ExplodeOnImpact() const { return m_bExplodeOnImpact; }
    bool CanPenetrate() const { return m_bCanPenetrate; }
    V3 &Target() const { return const_cast<V3 &>(m_vTarget); }
    float Precision() const { return m_fPrecision; }
    TEnumID AmmoMaterialEnumId() const { return m_eAmmoMaterialEnumId; }
    ZItemTemplateWeapon *GetWeaponTemplate() const { return m_pWeaponTemplate; }
};

enum STATUS_FLAG {
    SF_CAN_PENETRATE = 1,
    SF_DISABLED = 2,
    SF_EXPLODED = 4,
    SF_REMOVING = 8,
    SF_EXPLODE_ON_IMPACT = 32,
    SF_WARNING_MESSAGE_SENT = 64
};

class ZProjectileBase : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    static TAudioPropertyID m_MaterialProperty_SoundEnter;
    static TScenePropertyID m_MaterialProperty_DebrisEnter;
    static TScenePropertyID m_MaterialProperty_DebrisExit;
    static TScenePropertyID m_MaterialProperty_BulletHole;
    static TFloatPropertyID m_MaterialProperty_BulletHoleSize;
    static TFloatPropertyID m_MaterialProperty_BulletHoleSizeVariation;
    static TScenePropertyID m_MaterialProperty_BloodSplatter;
    static REF m_rBulletMarks;
    static REF m_rCrowd;
    static REF m_rBloodSplatters;

    ZProjectileBase();
    void Initialize();
    static ZPropertyInfo Info;
    virtual ~ZProjectileBase();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void Reset();
    int32 Command(ZMSG Msg, void *pData);
    void SetPrecision(const float fPrecisionDegree);
    void SetStatusFlag(STATUS_FLAG eFlag, bool bEnabled) {
        if (bEnabled)
            m_lStatusFlag |= eFlag;
        else
            m_lStatusFlag &= ~eFlag;
    }
    bool GetStatusFlag(STATUS_FLAG eFlag) const { return (m_lStatusFlag & eFlag) != 0; }
    virtual void SetTarget(const float *vTarget);
    virtual void SetProjectileInfo(const CProjectileActivate *pPA);
    virtual void ShotImpact(COLI *pColi);
    void CreateBulletMark(COLI *pColi, TMaterialDescID &MaterialDescID, TEnumID &MaterialAmmoTypeEnum);
protected:
    bool m_bOwnerIsPlayer; // 0x30
    unsigned char unknown_031[0x3];
    REF m_rWeaponOwner; // 0x34
    REF m_rWeapon; // 0x38
    TEnumID m_eAmmoMaterialEnumId; // 0x3c
    ZItemTemplateWeapon *m_pWeaponTemplate; // 0x40
    uint32 m_lStatusFlag; // 0x44
    ZMSG m_msgActivate; // 0x48
    ZMSG m_msgCanPenetrate; // 0x4a
    ZMSG m_msgProjectileHit; // 0x4c
    ZMSG m_msgHitObject; // 0x4e
    ZMSG m_msgWarningMessage; // 0x50
    unsigned char unknown_052[0x2];
    COLI *m_pColi; // 0x54
};

typedef char check_zprojectilebase_size[(sizeof(void *) != 4 || (sizeof(ZProjectileBase) == 0x58)) ? 1 : -1];

class ZProjectile : public ZProjectileBase {
    friend struct cProperties;
public:
    ZProjectile();
    virtual ~ZProjectile();
    static ZPropertyInfo Info;
    static float m_fWarningStartRadius;
    static float m_fWarningAngle;
    const ZPropertyInfo &GetProperties() const;
    void Reset();
    void FrameUpdate();
    void SetbCanPenetrate(const bool &v);
    void GetbCanPenetrate(bool &v);
    void SetProjectileInfo(const CProjectileActivate *pPA);
    void ShotImpact(COLI *pColi);
    void PlayerBulletMissController(const float fDistanceToTravel);
    ZGEOM *GetDoorGeom(ZGEOM *pHitGeom);
    float CheckHit(float fDistanceToTravel);
    void SendUnderFireWarning(float fStartRadius, float fConeAngle);
private:
    REF m_rFlyBySound; // 0x58
    float m_fMetersPerSecond; // 0x5c
    float m_fTravelDistance; // 0x60
    float m_fMaxTravelDistance; // 0x64
    REF m_rLastRefHit; // 0x68
    float m_fRemFrameTime; // 0x6c
    V3 m_vOrigin; // 0x70
    int m_nHitCount; // 0x7c
    ZMSG m_msgUnderFire; // 0x80
    unsigned char unknown_082[0x2];
};

typedef char check_zprojectile_size[(sizeof(void *) != 4 || (sizeof(ZProjectile) == 0x84)) ? 1 : -1];

class ZProjectileBallistic : public ZProjectileBase {
    friend struct cProperties;
    friend struct ZProjectileBallisticChecks;
public:
    ZProjectileBallistic();
    static ZPropertyInfo Info;
    virtual ~ZProjectileBallistic();
    void PostSave(ISerializerStream &stream);
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void CopyData(ZEventBase *pSource);
    void Reset();
    void FrameUpdate();
    void SetTarget(const float *vTarget);
    void Explode(const float (&vSpeed)[3]);
private:
    COLI m_LastHitColi; // 0x58
    float m_fTimer; // 0xc0
    bool m_bDeactivate; // 0xc4
    unsigned char unknown_0c5[0x3];
    float m_fActivationTime; // 0xc8
    float m_fLastHitTime; // 0xcc
    V3 m_vColiNormal; // 0xd0
    ZParamParticle *m_pParticle;
protected:
    void SendWarning();
};

typedef char check_zprojectileballistic_size[(sizeof(void *) != 4 || (sizeof(ZProjectileBallistic) == 0xe0)) ? 1 : -1];

struct SBallisticImpactData {
    V3 vPos;      // 0x0
    V3 vSpeed;    // 0xc
    V3 vNormal;   // 0x18
    REF rOwner;   // 0x24
    REF rHitGeom; // 0x28
};

#if defined(OPENBLOOD_TARGET_PS2)
struct ZProjectileBallisticChecks {
    typedef char check_m_pParticle_offset[((char *)&((ZProjectileBallistic *)0)->m_pParticle - (char *)0) == 0xdc ? 1 : -1];
};
#endif

extern float g_fImpactMirrorFactor;
extern float g_fImpactRandomFactor;

#endif
