#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SCRATCHPAD_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SCRATCHPAD_H

#if !defined(OPENBLOOD_TARGET_PS2)
#include "openblood/engine_types.h"

enum {
    SCRATCHPAD_SIZE = 0x4000
};

extern unsigned char g_Scratchpad[SCRATCHPAD_SIZE];
#endif

#endif
