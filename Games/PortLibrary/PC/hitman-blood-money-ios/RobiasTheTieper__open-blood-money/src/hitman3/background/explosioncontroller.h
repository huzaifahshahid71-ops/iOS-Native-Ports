#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_EXPLOSIONCONTROLLER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_EXPLOSIONCONTROLLER_H

class ZBaseGeom;
class ZGEOM;
struct SHitInfo;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class CExplosionController : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    CExplosionController();
    virtual ~CExplosionController();
    virtual void Reset();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void ApplyDamage(COLI *pColi);
    void ProjectileHitEvent(float fDamage, COLI *pColi);
    void ExplosionCleanup();
    void UpdateExplosion();
    void ActivateEffect();

    static V3 m_vExplosionCenter;
    static ZPropertyInfo Info;
    static ZMessageResolver m_msgProjectileHit;
    static ZMessageResolver m_msgHM3ExplodeBomb;
    static ZMessageResolver m_msgExplodeBomb;
    static ZMessageResolver m_msgNotifyShotActivate;

private:
    void Explode();
    float CalcCausedDamage(SHitInfo *pHitInfo);

    float m_fMaxDamage;
    float m_fMaxDamageRange;
    float m_fMaxRange;
    REF m_rEffectGroup;
    REF m_rExplodedGeom;
    REFTAB m_rAfterEffectGeomsToActivate;
    REFTAB m_rAfterEffectGeomsToInactivate;
    float m_fHitPoints;
    ZMSG m_msgDirectActivationMessage;
    bool m_bExploded;
    bool m_bExploding;
    uint32 m_iNumberOfTargets;
    ZBaseGeom *m_pTargets[30];
    uint32 m_iTargetCheck;
};

typedef char check_cexplosioncontroller_size[(sizeof(void *) != 4 || (sizeof(CExplosionController) == 0x104)) ? 1 : -1];

#endif
