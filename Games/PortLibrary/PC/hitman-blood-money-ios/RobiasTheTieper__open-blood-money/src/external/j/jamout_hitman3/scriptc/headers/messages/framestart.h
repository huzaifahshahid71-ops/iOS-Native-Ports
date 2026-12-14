#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FRAMESTART_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FRAMESTART_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_framestart {
    int32 fstarttime;
};

typedef _zmsg_framestart zmsg_framestart;

enum {
    MSG_FrameStart = 0x80a
};

inline void SendFrameStart(ZGEOM *pGeom, int32 fstarttime) {
    zmsg_framestart _xmit_data;
    _xmit_data.fstarttime = fstarttime;
    pGeom->SendCommand(MSG_FrameStart, &_xmit_data, 0);
}

#endif
