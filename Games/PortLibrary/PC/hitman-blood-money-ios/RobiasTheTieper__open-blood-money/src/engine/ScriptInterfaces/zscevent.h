#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ZSCEVENT_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_ZSCEVENT_H

#include "openblood/engine_types.h"

struct _ZSC_EVENT {
    ZMSG zmsg;
    void *pData;
};

typedef _ZSC_EVENT ZSC_EVENT;

typedef char check_zsc_event_size[(sizeof(void *) != 4 || (sizeof(ZSC_EVENT) == 0x8)) ? 1 : -1];

#endif
