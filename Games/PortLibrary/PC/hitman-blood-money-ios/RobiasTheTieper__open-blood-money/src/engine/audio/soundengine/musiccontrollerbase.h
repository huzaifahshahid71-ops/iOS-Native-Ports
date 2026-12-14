#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_MUSICCONTROLLERBASE_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_MUSICCONTROLLERBASE_H

#include "openblood/engine_types.h"
class ZMusicControllerBase {
public:
    ZMusicControllerBase();
    virtual void SetLocation(uint32 lLocationID, bool bInside);
};

#endif
