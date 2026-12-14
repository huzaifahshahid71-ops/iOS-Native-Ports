#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_UPDATESCRIPTPRIORITY_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_UPDATESCRIPTPRIORITY_H

#include "openblood/engine_types.h"
#include "engine/geomsbase/zgeom.h"

void ScriptSendCommand(ZGEOM *pGeom, ZMSG msg, void *pData);

enum {
    MSG_UpdateScriptPriority = 0x91e
};

inline void SendUpdateScriptPriority(ZGEOM *pGeom) {
    ScriptSendCommand(pGeom, MSG_UpdateScriptPriority, 0);
}

#endif
