#ifndef OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_AUDIOEVENTS_H
#define OPENBLOOD_INCLUDE_ENGINE_AUDIO_SOUNDENGINE_AUDIOEVENTS_H

// The engine events are struct events over the common receiver template; only
// the events this unit registers on are declared.
#include "openblood/engine_types.h"
#include "common/basic/zstructevent.h"

template <class T, class P>
class ZStructEventCall;

namespace Audio {
namespace Events {

extern TStructEvent<StructEvent::empty, Container, std::allocator> Event_FrameUpdate;

}
}

#endif
