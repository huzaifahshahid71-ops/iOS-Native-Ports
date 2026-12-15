#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSEFFECT_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_PHYSICSEFFECT_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/serializerlib/ext_zmsg.h"

class ZLNKOBJ;
class ZBoneExtend;

enum Strength {
    CONSTANT = 0,
    RANDOM_LINEAR = 1,
    RANDOM_SQUARED = 2
};

class ZPhysicsEffect : public CBaseEvent<ZLNKOBJ> {
    friend struct cProperties;
public:
    ZPhysicsEffect();
    virtual ~ZPhysicsEffect();
    virtual const ZPropertyInfo &GetProperties() const;
    virtual void Init();
    virtual void Init2();
    virtual void CopyData(ZEventBase *pSource);
    virtual void FrameUpdate();
    virtual int32 Command(ZMSG Msg, void *pData);
    bool Activated() const { return m_bActive; }

    static ZPropertyInfo Info;

private:
    bool Usable() const { return m_pDynamicsExtend && m_bActive; }
    bool BlowWind();

    ZBoneExtend *m_pDynamicsExtend;              // 0x30
    uint32 m_lBody;                              // 0x34
    bool m_bActive;                              // 0x38
    V3 m_WindSpeed;                              // 0x3c
    Strength m_Strength;                         // 0x48
    float m_fBlow;                               // 0x4c

public:
    static ZMessageResolver m_msgActivate;
    static ZMessageResolver m_msgDeactivate;
    static ZMessageResolver m_msgChangeWindSpeed;
    static ZMessageResolver m_msgChangeWindStrength;
    static ZMessageResolver m_msgChangeBlowProbability;
};

typedef char check_zphysicseffect_size[(sizeof(void *) != 4 || (sizeof(ZPhysicsEffect) == 0x50)) ? 1 : -1];

#endif
