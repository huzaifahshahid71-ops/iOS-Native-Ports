#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_LOCATIONCONTROLLER_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_LOCATIONCONTROLLER_H

#include "engine/zstdlib/reftab.h"
#include "audiolib/audiotypes/audiotype.h"

class ZROOM;
struct SLocationEntry;
typedef ZAudioType<ZAudioTypes::Location>::ZPacked SLocation;

class ZLocationController {
public:
    ZLocationController();
    void Update(ZROOM *pRoom, float *vListener);
protected:
    REFTAB32 m_rtSources;
    REF m_rCurrentRoom;
    SLocationEntry *m_pCurrentLocation;
    SLocationEntry *m_pPreviousLocation;
    SLocation *m_pAdjacentLocations[8];
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char ZLocationController_size_check[sizeof(ZLocationController) == 0xd8 ? 1 : -1];
#endif

#endif
