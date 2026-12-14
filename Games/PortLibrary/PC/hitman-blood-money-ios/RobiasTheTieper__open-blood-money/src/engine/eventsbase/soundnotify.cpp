#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/soundnotify.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"

ZROUTCLASSINFO ZSNDOBJ_SoundNotify_ClassInfo("ZSNDOBJ_SoundNotify", sizeof(ZSoundNotify), 0, "SoundNotify", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundNotify> ZSoundNotify_Producer("ZSNDOBJ_SoundNotify",
    ZSNDOBJ_SoundNotify_ClassInfo);
ZFactoryProducer<ZSoundNotify> ZSoundNotify_Producer2("SoundNotify",
    ZSNDOBJ_SoundNotify_ClassInfo);

// 0x001f5848: ZSoundNotify::ZSoundNotify (56 bytes)
ZSoundNotify::ZSoundNotify() {
    m_rTargetObj = 0;
    m_msgNotify = 0;
}

// 0x001f5880: ZSoundNotify::Init (48 bytes)
void ZSoundNotify::Init() {
    m_fDuration = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fTimeLeft;
}

// 0x001f58b0: ZSoundNotify::FrameUpdate (116 bytes)
void ZSoundNotify::FrameUpdate() {
    if (static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject()->m_fLatency != 0.0f) {
        ZGEOM *pTarget = ZGEOM::RefToPtr(m_rTargetObj);
        if (pTarget) {
            pTarget->SendCommand(m_msgNotify, 0, 0);
        }
        DeactivateFrameUpdate();
    }
}

// 0x00449f9c: ZSoundNotify::~ZSoundNotify (36 bytes)
ZSoundNotify::~ZSoundNotify() {}

// 0x00449fc0: ZSoundNotify::~ZSoundNotify (64 bytes)

// 0x0044a000: ZSoundNotify::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundNotify::GetProperties() const {
    return Info;
}

// 0x0044a00c: ZFactoryProducer<ZSoundNotify>::Create (92 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundNotify>::Create(ZROUTCLASSINFO &);

