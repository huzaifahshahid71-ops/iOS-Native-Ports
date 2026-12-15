#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_CHECKINSIDELEAVE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_CHECKINSIDELEAVE_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_checkinsideleave {
    REF rsender;
    REF ractor;
};

typedef _zmsg_checkinsideleave zmsg_checkinsideleave;

enum {
    MSG_CheckInsideLeave = 0x832
};

inline void SendCheckInsideLeave(ZGEOM *pGeom, REF rsender, REF ractor) {
    zmsg_checkinsideleave _xmit_data;
    _xmit_data.rsender = rsender;
    _xmit_data.ractor = ractor;
    pGeom->SendCommand(MSG_CheckInsideLeave, &_xmit_data, 0);
}

#endif
