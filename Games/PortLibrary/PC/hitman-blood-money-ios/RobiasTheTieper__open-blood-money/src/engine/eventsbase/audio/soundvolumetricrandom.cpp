#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/soundvolumetricrandom.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/system/sysinterface.h"
#include "engine/zstdlib/zmath.h"
#include "hitman3/levelcontrol/musiccontroller.h"

ZROUTCLASSINFO ZSNDOBJ_SoundVolumetricRandom_ClassInfo("ZSNDOBJ_SoundVolumetricRandom", sizeof(ZSoundVolumetricRandom), 0, "SoundVolumetricRandom", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_FrameUpdate, 0);
ZFactoryProducer<ZSoundVolumetricRandom> ZSoundVolumetricRandom_Producer("ZSNDOBJ_SoundVolumetricRandom",
    ZSNDOBJ_SoundVolumetricRandom_ClassInfo);
ZFactoryProducer<ZSoundVolumetricRandom> ZSoundVolumetricRandom_Producer2("SoundVolumetricRandom",
    ZSNDOBJ_SoundVolumetricRandom_ClassInfo);

// 0x001f883c: ZSoundVolumetricRandom::Init (56 bytes)
void ZSoundVolumetricRandom::Init() {
    ZGEOM *pGeom = m_pBaseGeom;
    pGeom->GetRootTM(m_m, m_v);
    m_bSetPos = true;
}

// 0x001f8874: ZSoundVolumetricRandom::FrameUpdate (392 bytes)
void ZSoundVolumetricRandom::FrameUpdate() {
    if (!g_pSysInterface->m_pSoundDll) {
        return;
    }
    ZSoundObject *pSound = static_cast<ZSNDOBJ *>(m_pBaseGeom)->GetSoundObject();
    if (pSound && IsSoundObjectPlaying(pSound)) {
        m_bSetPos = true;
        return;
    }
    if (!m_bSetPos) {
        return;
    }
    V3 vPos;
    v3copy(vPos, m_v);
    vPos[0] = m_v[0] - m_vSize[0] / 2.0f + m_vSize[0] * g_pSysInterface->FRand(0, 0);
    vPos[1] = vPos[1] - m_vSize[1] / 2.0f + m_vSize[1] * g_pSysInterface->FRand(0, 0);
    vPos[2] = vPos[2] - m_vSize[2] / 2.0f + m_vSize[2] * g_pSysInterface->FRand(0, 0);
    m_pBaseGeom->SetRootTM(m_m, vPos);
    m_bSetPos = false;
}

// 0x0044a294: ZSoundVolumetricRandom::~ZSoundVolumetricRandom (36 bytes)
ZSoundVolumetricRandom::~ZSoundVolumetricRandom() {}

// 0x0044a2f8: ZSoundVolumetricRandom::GetProperties (12 bytes)
const ZPropertyInfo &ZSoundVolumetricRandom::GetProperties() const {
    return Info;
}

// 0x0044a304: ZFactoryProducer<ZSoundVolumetricRandom>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZSoundVolumetricRandom>::Create(ZROUTCLASSINFO &);

