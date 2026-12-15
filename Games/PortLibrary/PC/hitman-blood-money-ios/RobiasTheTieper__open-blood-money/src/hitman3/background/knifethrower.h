#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_KNIFETHROWER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_KNIFETHROWER_H

class ZGEOM;
class ZSTDOBJ;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZKnifeThrower : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
    friend class ZHM3LevelControlM11;
public:
    ZKnifeThrower() {}
    void SetTarget(float *vTarget);
    void SetOwner(REF rOwner) { m_rOwner = rOwner; }
    void SetSpinAxis(uint8 axis) { m_iSpinAxis = axis; }
    virtual ~ZKnifeThrower();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void End();
    void CreatePanicInCrowd(float *vPos, float fRadius);
    void AddRigidBody(ZGEOM *pThis);

    static ZPropertyInfo Info;

private:
    float ArcSin(float ss);

    V3 m_vDirection;
    REF m_rOwner;
    float m_fMoveAngle;
    float m_fMoveStep;
    V3 m_vTarget;
    V3 m_vStartPos;
    uint8 m_iSpinAxis;
    ZSTDOBJ *m_pCrowd;
};

typedef char check_zknifethrower_size[(sizeof(void *) != 4 || (sizeof(ZKnifeThrower) == 0x68)) ? 1 : -1];

#endif
