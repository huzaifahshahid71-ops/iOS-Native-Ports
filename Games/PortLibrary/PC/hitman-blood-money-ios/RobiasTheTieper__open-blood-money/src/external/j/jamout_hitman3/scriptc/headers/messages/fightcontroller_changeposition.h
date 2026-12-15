#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FIGHTCONTROLLER_CHANGEPOSITION_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_FIGHTCONTROLLER_CHANGEPOSITION_H

// Asks a fight controller actor to move to a new position; the payload is
// the world position the script interface computed.

#include "engine/ScriptInterfaces/v3.h"

struct _zmsg_fightcontroller_changeposition {
    v3 pos;
};

typedef _zmsg_fightcontroller_changeposition zmsg_fightcontroller_changeposition;

#endif
