#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_INTERESTPOINT_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_INTERESTPOINT_H

class ZGEOM;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/pathfinder4/pf4interface.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "hitman3/gui/interestlevel.h"

enum eInterestType {
    FOOD = 0,
    DRINK = 1,
    TOILET = 2,
    INTERESTING = 3
};

enum eStartActivated {
    False = 0,
    True = 1
};

class ZInterestPoint : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    enum eInterestLevel {
        IL_Neutral = 0,
        IL_Interesting = 1,
        IL_Strange = 2,
        IL_Suspicious = 3
    };

    ZInterestPoint() : m_fRadius(0.0f), m_fTriggerProbability(0.0f) {}
    virtual ~ZInterestPoint();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void LoadInit();
    void UpdateMapLocation();

    static ZPropertyInfo Info;
    static ZMessageResolver s_msgDeactivate;
    static ZMessageResolver s_msgActivate;
    static uint32 s_iNumberOfInstances;

private:
    PF4::ZLocation m_MapLocation;
    bool m_bIsAttachedToActor;
    float m_fRadius;
    float m_fTriggerProbability;
    V3 m_vPos;
    REF m_rBaseThis;
    eInterestlevel m_eInterestlevel;
    eInterestType m_iType;
    uint32 m_iEveryNthFrame;
    uint32 m_iIndex;
    eStartActivated m_bRunning;
};

typedef char check_zinterestpoint_size[(sizeof(void *) != 4 || (sizeof(ZInterestPoint) == 0x74)) ? 1 : -1];

#endif
