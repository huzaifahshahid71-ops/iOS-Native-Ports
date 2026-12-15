#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_DECALVISIBLE_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_DECALVISIBLE_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_decalvisible {
    int id;
    int type;
    v3 pos;
};

typedef _zmsg_decalvisible zmsg_decalvisible;

enum {
    MSG_DecalVisible = 0x80d
};

inline void SendDecalVisible(ZGEOM *pGeom, int type, v3 pos, int id) {
    zmsg_decalvisible _xmit_data;
    _xmit_data.id = id;
    _xmit_data.type = type;
    _xmit_data.pos = pos;
    pGeom->SendCommand(MSG_DecalVisible, &_xmit_data, 0);
}

#endif
