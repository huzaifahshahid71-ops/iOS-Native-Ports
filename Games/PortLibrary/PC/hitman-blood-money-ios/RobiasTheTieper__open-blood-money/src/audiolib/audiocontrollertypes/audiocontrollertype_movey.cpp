#include "audiolib/audiocontrollertypes/audiocontrollertype_movey.h"
#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zmath.h"

// 0x0023c6fc: ZAudioControllerType<(ZAudioControllerTypes::EType)22>::ZUpdater::Init (84 bytes)
void ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZUpdater::Init() {
    V3 vPosition;
    vreset(vPosition);
    v3copy(vPosition, GetSoundObject().GetLocalPos());
    vPosition[1] += GetPacked().m_fMoveY;
    v3copy(GetSoundObject().GetLocalPos(), vPosition);
}

// 0x00451598: ZAudioControllerType<(ZAudioControllerTypes::EType)22>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::MoveY>::ZUpdater::~ZUpdater() {}

