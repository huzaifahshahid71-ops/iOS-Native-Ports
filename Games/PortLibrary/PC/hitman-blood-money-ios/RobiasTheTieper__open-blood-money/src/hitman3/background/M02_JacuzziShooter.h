#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M02_JACUZZISHOOTER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_M02_JACUZZISHOOTER_H

class ZGEOM;
class ZHM3Actor;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZM02_JacuzziShooter : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZM02_JacuzziShooter();
    virtual ~ZM02_JacuzziShooter();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void PerformJacuzziShot();
    void CheckKillActor(ZHM3Actor *pActor, const float (&vCenterPos)[3]);

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgProjectileHit;
    static ZMessageResolver s_msgExplosionSplash;

private:
    float m_fTimeRemaining;
    REFTAB m_rtActorsToRagdoll;
    REFTAB m_rtWaterGeoms;
    REF m_rEffectGroup;
    REF m_rBox;
    bool m_bWaterboxRemoved;
};

typedef char check_zm02_jacuzzishooter_size[(sizeof(void *) != 4 || (sizeof(ZM02_JacuzziShooter) == 0x78)) ? 1 : -1];

#endif
