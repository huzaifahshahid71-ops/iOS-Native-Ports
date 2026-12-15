#include "engine/geomsextend/zfactoryproducer.h"
#include "engine/eventsbase/audio/audio_definitions.h"
#include "engine/enginedata/gamedata.h"

ZROUTCLASSINFO ZGEOM_Audio_Definitions_ClassInfo("ZGEOM_Audio_Definitions", sizeof(ZAudio_Definitions), 0, "Audio_Definitions", "ZGEOM", 0, ZEventBase::ROUTCASE_Command, 0);
ZFactoryProducer<ZAudio_Definitions> ZAudio_Definitions_Producer("ZGEOM_Audio_Definitions",
    ZGEOM_Audio_Definitions_ClassInfo);
ZFactoryProducer<ZAudio_Definitions> ZAudio_Definitions_Producer2("Audio_Definitions",
    ZGEOM_Audio_Definitions_ClassInfo);

// 0x001fa8f8: ZAudio_Definitions::Init (68 bytes)
void ZAudio_Definitions::Init() {
    if (!g_pGameData->GetSoundDefEffects()) {
        g_pGameData->SetSoundDefEffects(&m_SoundDef_Effects);
    }
    if (!g_pGameData->GetSoundDefOSD()) {
        g_pGameData->SetAudioOSDInterface(&m_SoundDef_OSD);
    }
}

// 0x0044a764: ZAudio_Definitions::~ZAudio_Definitions (80 bytes)
ZAudio_Definitions::~ZAudio_Definitions() {}

// 0x0044a7b4: ZAudio_Definitions::~ZAudio_Definitions (96 bytes)

// 0x0044a814: ZAudio_Definitions::GetProperties (12 bytes)
const ZPropertyInfo &ZAudio_Definitions::GetProperties() const {
    return Info;
}

// 0x0044a820: ZFactoryProducer<ZAudio_Definitions>::Create (120 bytes)
template ZBaseConRout *ZFactoryProducer<ZAudio_Definitions>::Create(ZROUTCLASSINFO &);

