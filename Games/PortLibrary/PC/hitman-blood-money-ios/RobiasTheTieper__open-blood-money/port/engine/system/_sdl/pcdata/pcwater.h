#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCWATER_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCWATER_H

// The PC water surface parameters a converted water patch carries
// (docs/development/port/pc-data.md, "Water").
//
// A PC water patch is drawn by the WaterSurface material (WaterSurface.fx,
// technique AmbientHQ_VS20_PS20): a bump normal from four scrolled samples of
// the material's normal map, a planar reflection and the refraction of the
// frame behind, mixed by a Fresnel term, plus a specular highlight. The PS2
// record (SPrimWaterPatch) has no field for the normal map, the bump scale,
// the specular terms, the Fresnel power, the scrolling or the UV rectangle,
// so PcConvertPrims appends this block to the patch's temp header, right
// after the 0xc4 bytes of SPrimWaterPatch. The port's water draw
// (zoldviewwatersdl.cpp) reads it in PC-data mode only; the PS2 code never
// looks past SPrimWaterPatch.
//
// Every field is 32 bits or smaller, so the layout is the same on every host.

#include "openblood/engine_types.h"

enum {
    PCWATER_MAGIC = 0x53574350,             // "PCWS"
    PCWATER_OFFSET = 0xc4                   // sizeof(SPrimWaterPatch)
};

enum EPcWaterFlags {
    PCWATER_BUMP = 0x1,                     // BumpEnabled and a normal map
    PCWATER_SPECULAR = 0x2,                 // SpecularEnabled
    PCWATER_REFLECTION = 0x4,               // Reflection2DEnabled: the planar reflection
    PCWATER_REFRACTION = 0x8,               // Refraction2DEnabled: the frame behind
    PCWATER_SCROLL = 0x10,                  // ScrollEnabled: the normal map scrolls (SCRL SPED)
    PCWATER_FOG = 0x20                      // RenderState FENA
};

struct SPcWaterExtension {
    uint32 lMagic;                          // PCWATER_MAGIC
    uint32 lFlags;                          // EPcWaterFlags
    uint32 lNormalMap;                      // PC texture id of mapNormal (0: none)
    float vBumpScale[2];                    // v4BumpScale x, y
    float vUVRect[4];                       // the object's UV rectangle: u0, v0, u size, v size over the grid
    float vScrollSpeed[2];                  // SCRL SPED x, y (texture units per second)
    float vSpecularColor[4];                // v4SpecularColor
    float fSpecularPower;                   // v4SpecularPower x
    float fSpecularLevel;                   // vSpecularLevel
    float fFresnelMin;                      // gm_vFresnelMin x
    float fFresnelMax;                      // gm_vFresnelMax x
    float fFresnelPow;                      // gm_vFresnelPow
    float fReflectionScale;                 // gm_vReflection2DScale x
    float fRefractionScale;                 // gm_vRefraction2DScale x
    float vReflectionColor[4];              // gm_vReflection2DColor
    float vRefractionColor[4];              // gm_vRefraction2DColor
    uint32 lMirrorFogColor;                 // PROPERTY_REFLECTION2D fog colour (0xAARRGGBB)
    float fMirrorFogNear;                   // fraction of ZCAMERA::Far
    float fMirrorFogFar;                    // fraction of ZCAMERA::Far (0: none)
};

#endif
