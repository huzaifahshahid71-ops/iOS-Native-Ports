#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_TOGGLELIGHTSWITCHONENTERROOM_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_TOGGLELIGHTSWITCHONENTERROOM_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_togglelightswitchonenterroom {
    REF rswitch;
};

typedef _zmsg_togglelightswitchonenterroom zmsg_togglelightswitchonenterroom;

enum {
    MSG_ToggleLightSwitchOnEnterRoom = 0x858
};

inline void SendToggleLightSwitchOnEnterRoom(ZGEOM *pGeom, REF rswitch) {
    zmsg_togglelightswitchonenterroom _xmit_data;
    _xmit_data.rswitch = rswitch;
    pGeom->SendCommand(MSG_ToggleLightSwitchOnEnterRoom, &_xmit_data, 0);
}

#endif
