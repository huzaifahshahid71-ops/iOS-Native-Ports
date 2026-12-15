#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZVERTANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZVERTANIM_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/eventsbase/zparamanim.h"

class ZSTDOBJ;

class ZVertAnim : public CBaseEvent<ZSTDOBJ> {
    friend struct cProperties;
public:
    enum EPhase {
        eNeutral_ = 0,
        eRandom_ = 1,
        eSiblingSharedRandom_ = 2
    };

    ZVertAnim();
    static ZPropertyInfo Info;
    virtual ~ZVertAnim();
    const ZPropertyInfo &GetProperties() const;
    EEventPriority GetEventPriority() const;
    void Init();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
private:
    ZMSG m_msgActivate; // 0x30
    unsigned char unknown_032[0x2];
    float m_fFrameNr; // 0x34
    uint32 m_lFrameStart; // 0x38
    uint32 m_lFrameEnd; // 0x3c
    TIMETYPE m_fStartTime; // 0x40
    float m_fFPS; // 0x44
    bool m_bRunOffScreen; // 0x48
    bool m_bForceUpdate; // 0x49
    bool m_bDelete; // 0x4a
    bool m_bDeleteEmptyParent; // 0x4b
    bool m_bDeactivate; // 0x4c
    bool m_bLoop; // 0x4d
    bool m_bAutoStart; // 0x4e
    unsigned char unknown_04f[0x1];
    EPhase m_Phase; // 0x50
};

typedef char check_zvertanim_size[(sizeof(void *) != 4 || (sizeof(ZVertAnim) == 0x54)) ? 1 : -1];

#endif
