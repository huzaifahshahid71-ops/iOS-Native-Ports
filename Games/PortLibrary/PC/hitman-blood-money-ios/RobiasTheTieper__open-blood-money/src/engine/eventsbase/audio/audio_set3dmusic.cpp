#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/audio_set3dmusic.h"
#include "hitman3/levelcontrol/levelcontrolbase.h"
#include "hitman3/levelcontrol/musiccontroller.h"
#include "engine/geomsbase/zsndobj.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/enginedata/gamedata.h"

ZROUTCLASSINFO ZSNDOBJ_Audio_Set3DMusic_ClassInfo("ZSNDOBJ_Audio_Set3DMusic", sizeof(ZAudio_Set3DMusic), 0, "Audio_Set3DMusic", "ZSNDOBJ", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAudio_Set3DMusic> ZAudio_Set3DMusic_Producer("ZSNDOBJ_Audio_Set3DMusic",
    ZSNDOBJ_Audio_Set3DMusic_ClassInfo);
ZFactoryProducer<ZAudio_Set3DMusic> ZAudio_Set3DMusic_Producer2("Audio_Set3DMusic",
    ZSNDOBJ_Audio_Set3DMusic_ClassInfo);

// 0x001fabdc: ZAudio_Set3DMusic::Init (124 bytes)
void ZAudio_Set3DMusic::Init() {
    if (g_pGameData) {
        ZHM3LevelControl *pLevelControl = GetHM3GameData()->GetLevelControl();
        if (pLevelControl) {
            pLevelControl->m_pMusicController->m_3DMusic = m_pBaseGeom->GetRef();
        }
    }
    ZSNDOBJ *pSoundObj = static_cast<ZSNDOBJ *>(m_pBaseGeom);
    if (pSoundObj->GetSoundObject()) {
        pSoundObj->GetSoundObject()->SoundCon &= ~SOUNDCON_AutoDelete;
    }
}

// 0x0044a898: ZAudio_Set3DMusic::~ZAudio_Set3DMusic (36 bytes)
ZAudio_Set3DMusic::~ZAudio_Set3DMusic() {}

// 0x0044a8fc: ZAudio_Set3DMusic::GetProperties (12 bytes)
const ZPropertyInfo &ZAudio_Set3DMusic::GetProperties() const {
    return Info;
}

// 0x0044a908: ZFactoryProducer<ZAudio_Set3DMusic>::Create (100 bytes)
template ZBaseConRout *ZFactoryProducer<ZAudio_Set3DMusic>::Create(ZROUTCLASSINFO &);

