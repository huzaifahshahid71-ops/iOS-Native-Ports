#ifndef OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZPARAMANIM_H
#define OPENBLOOD_INCLUDE_ENGINE_EVENTSBASE_ZPARAMANIM_H

#include "engine/geomsbase/cbaseevent.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zrunparamanim.h"

class ZGEOM;

class ZParamAnim : public CBaseEvent<ZGEOM> {
    friend struct cProperties;
public:
    // Phase of the random frame-time offset. A sibling ParamAnim with the same
    // parent group draws from the same random seed, which is what
    // eSiblingSharedRandom selects.
    enum EPhase {
        eNeutral = 0,
        eRandom = 1,
        eSiblingSharedRandom = 2
    };

    ZParamAnim();
    virtual ~ZParamAnim();
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    bool PostLoad(ISerializerStream &stream);
    void Init();
    void PostInit();
    void RegisterMessages();
    void CopyData(ZEventBase *pSource);
    void FrameUpdate();
    int32 Command(ZMSG Msg, void *pData);
    float PhasedFrameTime();
    void LoadSave(ISerializerStream &stream, const bool isSaving);
    EEventPriority GetEventPriority() const;
private:
    bool m_bDelete; // 0x30
    unsigned char unknown_031[0x3];
    TIMETYPE m_dPauseTime;
    TIMETYPE m_dStartTime;
    float m_fStartFrameTime; // 0x3c
    float m_fEndFrameTime; // 0x40
    ZRunParamAnim m_RunParamAnim;
    ZMSG m_msgPause; // 0x108
    ZMSG m_msgUnPause; // 0x10a
    ZMSG m_msgActivate; // 0x10c
    bool m_bRunOffScreen; // 0x10e
    bool m_bLoop; // 0x10f
    float m_fFPS;
    EPhase m_Phase; // 0x114
};

typedef char check_zparamanim_size[(sizeof(void *) != 4 || (sizeof(ZParamAnim) == 0x118)) ? 1 : -1];

#endif
