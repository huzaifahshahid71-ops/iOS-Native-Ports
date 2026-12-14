#ifndef OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CLOTHTRACKER_H
#define OPENBLOOD_INCLUDE_HITMAN3_BACKGROUND_CLOTHTRACKER_H

class ZGEOM;
class ZHM3ActorProperties;
#include "openblood/engine_types.h"
#include "engine/geomsbase/baseevent.h"
#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zarray.h"

struct SClothInfo {
    REF rHitmanAs;
    float fDisguiseQuality;
    bool bDisuiseBlown;
};

struct SInspector {
    REF rSeerActor;
    float fQuality;
    ZHM3ActorProperties *rt_pActorProperty;
    char iClothIdx;
    union {
        char mask;
        struct {
            bool bInvestigating : 1;
            bool bKnownCloth : 1;
            bool bNotorietyBlowCover : 1;
        };
    };
};

class ZClothTracker : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    ZClothTracker();
    virtual ~ZClothTracker();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void Init2();
    void End();
    int32 Command(ZMSG Msg, void *pData);
    void FrameUpdate();
    void CopyData(ZEventBase *pSource);
    void Start_InvestigateHitman(REF rActor);
    void End_InvestigateHitman(REF rActor);
    void ActorBlowingHitmansCover(REF rActor);

    static ZPropertyInfo Info;

private:
    void CalculateNotorietyModifiers();
    void AddCloth(REF rHitmanAs);
    int GetClothInfoIndex(REF rHitmanAs);
    int GetInspectorIndex(REF rHitmanAs, REF rActor);
    bool AddInspector(REF rActor, REF rHitmanAs);

    ZArray<SClothInfo> m_Clothes;
    ZArray<SInspector> m_Inspectors;
    float m_fInspectTime;
    float m_fDiffSpeedMult;
    float m_fDiffForgetMult;
    float m_fDiffSeeThroughDisguiseDistance;
    uint32 m_iNotoriety;
    float m_fNotorietySpeedMult;
    float m_fNotorietyDistMult;
    int m_iCurrInspectCloth;
};

typedef char check_zclothtracker_size[(sizeof(void *) != 4 || (sizeof(ZClothTracker) == 0x88)) ? 1 : -1];

extern int g_lShowDisguise;

#endif
