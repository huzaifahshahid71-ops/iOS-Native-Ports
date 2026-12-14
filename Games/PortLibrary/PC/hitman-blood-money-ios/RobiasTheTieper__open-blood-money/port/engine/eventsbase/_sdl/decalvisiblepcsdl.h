#ifndef OPENBLOOD_PORT_ENGINE_EVENTSBASE_SDL_DECALVISIBLEPCSDL_H
#define OPENBLOOD_PORT_ENGINE_EVENTSBASE_SDL_DECALVISIBLEPCSDL_H

#include "openblood/engine_types.h"
#include "engine/ScriptInterfaces/v3.h"

// The PC version's MSG_DecalVisible record (0x18 bytes; the PS2's zmsg_decalvisible
// is 0x14): the PS2's id, type and position, then the frame time it was sent at, in
// seconds (PC 0x0052cab0). It holds no REF, so the scripts read it as it is
// (docs/internals/scripts/payload-layouts.md); the message cue copies its size
// (GetNativeMessageBodySize, scriptfunctionssdl.cpp).
struct SDecalVisiblePc {
    int id;
    int type;
    v3 pos;
    float fSentTime;
};

typedef char check_decal_visible_pc_size[(sizeof(SDecalVisiblePc) == 0x18) ? 1 : -1];

#endif
