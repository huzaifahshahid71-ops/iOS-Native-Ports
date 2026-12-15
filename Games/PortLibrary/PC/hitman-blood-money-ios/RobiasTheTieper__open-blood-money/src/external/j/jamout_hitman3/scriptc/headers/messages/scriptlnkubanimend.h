#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SCRIPTLNKUBANIMEND_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_SCRIPTLNKUBANIMEND_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

struct _zmsg_scriptlnkubanimend {
    int32 id;
};

typedef _zmsg_scriptlnkubanimend zmsg_scriptlnkubanimend;

enum {
    MSG_ScriptLnkUBAnimEnd = 0x845
};

inline void SendScriptLnkUBAnimEnd(ZGEOM *pGeom, int32 id) {
    zmsg_scriptlnkubanimend _xmit_data;
    _xmit_data.id = id;
    pGeom->SendCommand(MSG_ScriptLnkUBAnimEnd, &_xmit_data, 0);
}

#endif
