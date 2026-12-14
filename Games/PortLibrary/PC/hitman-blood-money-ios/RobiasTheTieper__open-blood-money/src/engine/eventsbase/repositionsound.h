#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_REPOSITIONSOUND_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_REPOSITIONSOUND_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/zstdlib/reftab.h"

class ZSNDOBJ;

class ZSoundReposition : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    ZSoundReposition();
    static ZPropertyInfo Info;
    virtual ~ZSoundReposition();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
    virtual void GetNextPos(V3 &ThePos);
private:
    ZSNDOBJ *m_pSoundObject;
    V3 m_vSoundPos; // 0x34
    V3 m_vSoundEndPos; // 0x40
    float m_Stay_Min; // 0x4c
    float m_Stay_Max; // 0x50
    float m_Time_Current; // 0x54
    float m_Time_Check; // 0x58
    REFTAB32 m_lPlaces; // 0x5c
    uint32 m_iPlacesCount; // 0x108
    uint32 m_iNumber; // 0x10c
};

typedef char check_zsoundreposition_size[(sizeof(void *) != 4 || (sizeof(ZSoundReposition) == 0x110)) ? 1 : -1];

#endif
