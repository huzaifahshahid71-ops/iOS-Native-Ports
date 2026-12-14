#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_OBJECTMOVER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_OBJECTMOVER_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"

class ZObjectMover : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZObjectMover();
    virtual ~ZObjectMover();
    bool PostLoad(ISerializerStream &stream);
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    bool IncWaypointIndex();
    void ActivateEffect();

    static ZPropertyInfo Info;

private:
    REFTAB m_rtWaypoints;
    float m_fUnitPerSec;
    bool m_bActivateEffect;
    REF m_rEffectGroup;
    REF m_rItemOwner;
    ZMSG msg_Deactivate;
    ZMSG msg_Activate;
    ZMSG msg_AddItemToInventory;
    REF m_currentWaypoint;
    int m_iWaypointIndex;
    bool m_bRunning;
    bool m_bEnoughWaypoints;
    bool m_bEffectPlayed;
    V3 m_WaypointPos;
    M33 m_WaypointMatrix;
    M33 m_currentMatrix;
    V3 m_currentPosition;
    V3 m_vMoveVector;
    V3 m_vUnitVector;
    float m_fRemainingDistance;
};

typedef char check_zobjectmover_size[(sizeof(void *) != 4 || (sizeof(ZObjectMover) == 0xec)) ? 1 : -1];

#endif
