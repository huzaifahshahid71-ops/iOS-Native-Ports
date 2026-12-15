#include "engine/audio/soundengine/sound.h"
#include "engine/zstdlib/zmath.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_movex.h"

// 0x0023c6a8: ZAudioControllerType<(ZAudioControllerTypes::EType)21>::ZUpdater::Init (84 bytes)
void ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZUpdater::Init() {
    V3 vPosition;
    vreset(vPosition);
    v3copy(vPosition, GetSoundObject().m_vLocalPos);
    vPosition[0] += GetPacked().GetMoveX();
    v3copy(GetSoundObject().m_vLocalPos, vPosition);
}

// 0x00451538: ZAudioControllerType<(ZAudioControllerTypes::EType)21>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::MoveX>::ZUpdater::~ZUpdater() {}
