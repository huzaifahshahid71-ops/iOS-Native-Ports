#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_PATHFOLLOWER_SI_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_PATHFOLLOWER_SI_H

#include "openblood/engine_types.h"

enum _eScriptPathType {
    eScriptPathType_LOOPING = 0,
    eScriptPathType_PINGPONG = 1,
    eScriptPathType_RANDOM = 2,
    eScriptPathType_ONEWAY = 3,
    eScriptPathType_ERROR = 4
};

typedef _eScriptPathType eScriptPathType;

#endif
