#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZGEOMSPAWN_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZGEOMSPAWN_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"

namespace RTP { struct ZPropertyInfo; }
enum GEOMDEST {
    GD_PARENT = 0,
    GD_OWNER = 1,
    GD_ROOT = 2
};

class ZGeomSpawn : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZGeomSpawn();
    virtual ~ZGeomSpawn();
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    virtual bool CheckDeactivate();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void End();
private:
    REF m_rSpawn; // 0x30
    GEOMDEST m_lDestination; // 0x34
    ZMSG m_msgActivate; // 0x38
    float m_fDelay; // 0x3c
    float m_fDeactivateTime; // 0x40
    bool m_bCheckVisible; // 0x44
    V3 m_vRandomDirection; // 0x48
    V3 m_vRandomPosition; // 0x54
    TIMETYPE m_fNextTime; // 0x60
    TIMETYPE m_fStartTime; // 0x64
    bool m_bActive; // 0x68
    bool m_bVisible; // 0x69
    bool m_bRandomDirection; // 0x6a
    bool m_bRandomPosition; // 0x6b
    bool m_bDelete; // 0x6c
    bool m_bDeleteEmptyParent; // 0x6d
    unsigned char unknown_06e[0x2];
};

#endif
