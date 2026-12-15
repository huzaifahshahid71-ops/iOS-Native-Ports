#ifndef OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_PICKLOCKREQUEST_H
#define OPENBLOOD_INCLUDE_HITMAN3_CHARACTERS_PICKLOCKREQUEST_H

#include "openblood/engine_types.h"

struct SPickLockRequest {
    REF rPicker;
    bool bPickLock;
    V3 vLockPos;
    bool bResult;
};

typedef char check_spicklockrequest_size[(sizeof(void *) != 4 || (sizeof(SPickLockRequest) == 0x18)) ? 1 : -1];

#endif
