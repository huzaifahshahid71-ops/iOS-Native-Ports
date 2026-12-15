#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_MOVINGSOUND_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_MOVINGSOUND_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/reftab.h"

class ZSNDOBJ;

class ZSoundMove : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    static ZPropertyInfo Info;
    virtual ~ZSoundMove();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
    virtual void GetNextPos(V3 &ThePos);
    virtual void CalculateNewDirection();
private:
    ZGEOM *m_lpZGeom_TheSound; // 0x30 ZSNDOBJ
    V3 m_vSoundPos; // 0x34
    V3 m_vSoundEndPos; // 0x40
    V3 m_vSoundDir; // 0x4c
    float m_fSoundSpeed; // 0x58
    float PreviousTime; // 0x5c
    REFTAB32 m_lPlaces; // 0x60
    uint32 m_iPlacesCount; // 0x10c
    uint32 m_iNumber; // 0x110
};

typedef char check_zsoundmove_size[(sizeof(void *) != 4 || (sizeof(ZSoundMove) == 0x114)) ? 1 : -1];

#endif
