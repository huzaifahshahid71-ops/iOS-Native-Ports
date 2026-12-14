#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_PS2_PACKEDSTRIP_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_PS2_PACKEDSTRIP_H

#include "openblood/engine_types.h"

template <typename Component> struct SPackedStripComponents {
    Component x;
    Component y;
    Component z;
    Component w;
};

typedef SPackedStripComponents<int8> SPackedStripDelta8;
typedef SPackedStripComponents<int16> SPackedStripDelta16;

struct SPackedStreamHeader {
    SPackedStripComponents<int32> initial;
    uint32 lPad[3];
    int32 lUnpackCode;
};

typedef char check_spackedstreamheader_size[(sizeof(SPackedStreamHeader) == 0x20) ? 1 : -1];
typedef char check_packed_strip_delta8_size[(sizeof(SPackedStripDelta8) == 4) ? 1 : -1];
typedef char check_packed_strip_delta16_size[(sizeof(SPackedStripDelta16) == 8) ? 1 : -1];

static const uint32 VIFCODE_UNPACK_V4_8 = 0x6e000000;
static const uint32 VIFCODE_UNPACK_V4_16 = 0x6d000000;
static const uint32 VIFCODE_UNPACK_FLG = 0x8000;

#endif
