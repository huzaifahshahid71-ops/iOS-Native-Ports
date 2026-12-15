#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZTEXTUREANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZTEXTUREANIM_H

#include "engine/geomsbase/cbaseevent.h"

class ZSTDOBJ;

class ZTextureAnim : public CBaseEvent<ZSTDOBJ> {
    friend struct cProperties;
public:
    ZTextureAnim();
    static ZPropertyInfo Info;
    virtual ~ZTextureAnim();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
private:
    float m_fFPS; // 0x30
    float m_fFrameNr; // 0x34
};

typedef char check_ztextureanim_size[(sizeof(void *) != 4 || (sizeof(ZTextureAnim) == 0x38)) ? 1 : -1];

#endif
