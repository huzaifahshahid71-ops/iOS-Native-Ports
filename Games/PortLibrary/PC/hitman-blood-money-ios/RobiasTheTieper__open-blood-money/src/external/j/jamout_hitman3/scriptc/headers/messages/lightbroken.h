#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_LIGHTBROKEN_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_LIGHTBROKEN_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_lightbroken {
    REF rswitch;
};

typedef _zmsg_lightbroken zmsg_lightbroken;

enum {
    MSG_LightBroken = 0x85b
};

inline void SendLightBroken(ZGEOM *pGeom, REF rswitch) {
    zmsg_lightbroken _xmit_data;
    _xmit_data.rswitch = rswitch;
    pGeom->SendCommand(MSG_LightBroken, &_xmit_data, 0);
}

#endif
