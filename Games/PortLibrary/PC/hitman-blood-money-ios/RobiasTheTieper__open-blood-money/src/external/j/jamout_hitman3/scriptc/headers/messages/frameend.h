#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FRAMEEND_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FRAMEEND_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_frameend {
    int32 fendtime;
};

typedef _zmsg_frameend zmsg_frameend;

enum {
    MSG_FrameEnd = 0x80b
};

inline void SendFrameEnd(ZGEOM *pGeom, int32 fendtime) {
    zmsg_frameend _xmit_data;
    _xmit_data.fendtime = fendtime;
    pGeom->SendCommand(MSG_FrameEnd, &_xmit_data, 0);
}

#endif
