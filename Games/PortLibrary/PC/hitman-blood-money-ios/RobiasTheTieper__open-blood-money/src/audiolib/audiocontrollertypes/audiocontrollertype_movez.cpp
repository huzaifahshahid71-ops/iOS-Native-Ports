#include "engine/zstdlib/zmath.h"
#include "engine/audio/soundengine/sound.h"
#include "audiolib/audiocontrollertypes/audiocontrollertype_movez.h"

// 0x0023c750: ZAudioControllerType<(ZAudioControllerTypes::EType)23>::ZUpdater::Init (84 bytes)
void ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZUpdater::Init() {
    V3 vPosition;
    const ZPacked &packed = static_cast<const ZPacked &>(GetPackedController());
    vreset(vPosition);
    v3copy(vPosition, GetSoundObject().GetLocalPosition());
    vPosition[2] += packed.GetMoveZ();
    v3copy(GetSoundObject().GetLocalPosition(), vPosition);
}

// 0x004515f8: ZAudioControllerType<(ZAudioControllerTypes::EType)23>::ZUpdater::~ZUpdater (40 bytes)
ZAudioControllerType<ZAudioControllerTypes::MoveZ>::ZUpdater::~ZUpdater() {}

