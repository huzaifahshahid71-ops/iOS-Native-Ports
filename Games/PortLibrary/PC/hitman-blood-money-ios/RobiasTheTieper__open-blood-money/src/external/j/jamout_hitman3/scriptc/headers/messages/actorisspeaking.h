#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_ACTORISSPEAKING_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_ACTORISSPEAKING_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

enum {
    MSG_ActorIsSpeaking = 0x86e
};

inline void SendActorIsSpeaking(ZGEOM *pGeom) {
    pGeom->SendCommand(static_cast<ZMSG>(MSG_ActorIsSpeaking), 0, 0);
}

#endif
