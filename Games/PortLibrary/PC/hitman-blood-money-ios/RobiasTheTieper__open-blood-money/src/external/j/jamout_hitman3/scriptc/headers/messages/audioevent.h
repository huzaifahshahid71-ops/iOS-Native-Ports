#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_AUDIOEVENT_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_AUDIOEVENT_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/ScriptInterfaces/audioevent.h"

struct _zmsg_audioevent {
    eAudioEvent levent;
    REF rowner;
    REF remitter;
    v3 vposition;
};

typedef _zmsg_audioevent zmsg_audioevent;

enum {
    MSG_AudioEvent = 0x804
};

inline void SendAudioEvent(ZGEOM *pGeom, eAudioEvent levent, REF rowner, REF remitter, const v3 &vposition) {
    zmsg_audioevent _xmit_data;
    _xmit_data.levent = levent;
    _xmit_data.rowner = rowner;
    _xmit_data.remitter = remitter;
    _xmit_data.vposition = vposition;
    pGeom->SendCommand(MSG_AudioEvent, &_xmit_data, 0);
}

#endif
