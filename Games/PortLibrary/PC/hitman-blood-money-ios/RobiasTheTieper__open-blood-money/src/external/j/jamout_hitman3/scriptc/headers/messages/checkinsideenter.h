#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_CHECKINSIDEENTER_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_CHECKINSIDEENTER_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_checkinsideenter {
    REF rsender;
    REF ractor;
};

typedef _zmsg_checkinsideenter zmsg_checkinsideenter;

enum {
    MSG_CheckInsideEnter = 0x831
};

inline void SendCheckInsideEnter(ZGEOM *pGeom, REF rsender, REF ractor) {
    zmsg_checkinsideenter _xmit_data;
    _xmit_data.rsender = rsender;
    _xmit_data.ractor = ractor;
    pGeom->SendCommand(MSG_CheckInsideEnter, &_xmit_data, 0);
}

#endif
