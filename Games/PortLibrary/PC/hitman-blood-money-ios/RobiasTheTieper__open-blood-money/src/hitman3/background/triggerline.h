#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_TRIGGERLINE_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_TRIGGERLINE_H

class ZGEOM;
class ZLNKWHANDS;
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/reftab.h"
#include "engine/serializerlib/ext_zmsg.h"
#include "engine/pathfinder4/pf4interface.h"

class ZTriggerLine : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    enum eLineTest {
        OUTSIDE = 0,
        POSITIVE = 1,
        NEGATIVE = 2
    };

    struct SNearbyActors {
        ZLNKWHANDS *pActor;
        eLineTest Side;
    };

    ZTriggerLine();
    virtual ~ZTriggerLine();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    void SetPosAndDir(float *pos, float *dir);
    void SetReceiver(REF rReceiver) { m_rReceiver = rReceiver; }
    void SetTriggerMsg(ZMSG msgTrigger) { m_msgTrigger = msgTrigger; }

    static ZPropertyInfo Info;
    static ZMessageResolver m_msgRemoveTrigger;

private:
    eLineTest TriggerLineTest(ZLNKWHANDS *pActor);
    void GetNearbyActors();
    void CheckNearbyActors();
    int IsActorInList(ZLNKWHANDS *pActor);
    void AddActor(ZLNKWHANDS *pActor, eLineTest test);
    void RemoveActor(ZLNKWHANDS *pActor);

    REF m_rReceiver;
    ZMSG m_msgTrigger;
    float m_fLength;
    V3 m_vPos;
    V3 m_vDir;
    M33 m_mCheckBoxMat;
    V3 m_vCheckBoxCenter;
    V3 m_vCheckBoxSize;
    float m_fActivateTime;
    bool m_bActive;
    PF4::ZLocation m_MapLocation;
    SNearbyActors m_aNearbyActors[10];
    uint32 m_iNumberOfResults;
    uint32 m_iCurrentCheckIndex;
    uint32 m_iActorType;
    uint32 m_iHitmanType;
};

typedef char check_ztriggerline_size[(sizeof(void *) != 4 || (sizeof(ZTriggerLine) == 0x10c)) ? 1 : -1];

#endif
