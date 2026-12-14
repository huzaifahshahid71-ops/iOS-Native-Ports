#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSTATICSHADOW_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCSTATICSHADOW_H

// The PC colour and kind a converted static shadow mesh carries
// (docs/development/port/pc-data.md, "Scenery shadows").
//
// A PC static shadow object (material classes StaticShadow,
// StaticShadowTextureShadow and StaticShadowTextureAdditive; StaticShadow.fx,
// StaticShadowTextureShadow.fx, StaticShadowTextureAdditive.fx) either
// darkens what lies under it by its vertex alpha times one minus its colour
// (vStaticShadowColor, the D3DCOLOR at object word 0x78), times the projected
// texture for the textured class, or, with an ADD blend, adds its colour.
// The PS2 record (SPrimShadowMesh) holds a colour of a few units per channel
// that the frame is blended towards, which PcConvertPrims writes as about a
// 21st of the PC colour; the PC colour itself does not fit, so PcConvertPrims
// appends this block right after the 0x60 bytes of SPrimShadowMesh. The
// port's static shadow pass (zoldviewshadowssdl.cpp) reads it with
// pc_lighting; the PS2 code never looks past SPrimShadowMesh.
//
// Every field is 32 bits, so the layout is the same on every host.

#include "openblood/engine_types.h"

enum {
    PCSTATICSHADOW_MAGIC = 0x53534350,      // "PCSS"
    PCSTATICSHADOW_OFFSET = 0x60            // sizeof(SPrimShadowMesh)
};

enum EPcStaticShadowKind {
    PCSTATICSHADOW_SUBTRACTIVE = 0,         // BMOD STATICSHADOW: the ShadowSub layer, the shadow buffer
    PCSTATICSHADOW_ADDITIVE = 1,            // BMOD ADD, ADD_ON_OPAQUE, ADD_BEFORE_TRANS: light added to the picture
    PCSTATICSHADOW_OTHER = 2                // another blend: drawn the PS2's way
};

struct SPcStaticShadowExtension {
    uint32 lMagic;                          // PCSTATICSHADOW_MAGIC
    uint32 lColor;                          // the PC object's word 0x78: D3DCOLOR 0xAARRGGBB
    uint32 lKind;                           // EPcStaticShadowKind
};

#endif
