#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SOUNDNOTIFY_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_SOUNDNOTIFY_H

#include "engine/geomsbase/cbaseevent.h"

class ZSNDOBJ;

class ZSoundNotify : public CBaseEvent<ZSNDOBJ> {
    friend struct cProperties;
public:
    ZSoundNotify();
    static ZPropertyInfo Info;
    virtual ~ZSoundNotify();
    const ZPropertyInfo &GetProperties() const;
    void Init();
    void FrameUpdate();
private:
    REF m_rTargetObj; // 0x30
    ZMSG m_msgNotify; // 0x34
    unsigned char unknown_036[0x2];
    float m_fDuration; // 0x38
};

typedef char check_zsoundnotify_size[(sizeof(void *) != 4 || (sizeof(ZSoundNotify) == 0x3c)) ? 1 : -1];

#endif
