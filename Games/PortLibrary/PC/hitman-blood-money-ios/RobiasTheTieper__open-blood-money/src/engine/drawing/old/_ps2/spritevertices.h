#ifndef OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_SPRITEVERTICES_H
#define OPENBLOOD_INCLUDE_ENGINE_DRAWING_OLD__PS2_SPRITEVERTICES_H

#include "openblood/engine_types.h"

struct SPackedSpriteVertex {
    uint16 x;
    uint16 y;
    uint32 z;
} __attribute__((aligned(8)));

struct SPackedSpriteVertexPair {
    union {
        SPackedSpriteVertex vertices[2];
        uint128 packed;
    };
};

typedef char check_packed_sprite_vertex_size[sizeof(SPackedSpriteVertex) == 8 ? 1 : -1];
typedef char check_packed_sprite_pair_size[sizeof(SPackedSpriteVertexPair) == 16 ? 1 : -1];

#endif
