#ifndef OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_GQCOFFERTASK_H
#define OPENBLOOD_INCLUDE_EXTERNAL_J_JAMOUT_HITMAN3_SCRIPTC_HEADERS_MESSAGES_GQCOFFERTASK_H

// Offers a guard quarter task to an actor; the payload is the task record the
// controller picked for it.

#include "hitman3/characters/guardquartercontroller.h"

struct _zmsg_gqcoffertask {
    sGQCTask task;
};

typedef _zmsg_gqcoffertask zmsg_gqcoffertask;

#endif
