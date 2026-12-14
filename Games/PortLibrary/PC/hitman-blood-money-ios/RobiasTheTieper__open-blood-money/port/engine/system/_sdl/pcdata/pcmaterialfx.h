#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMATERIALFX_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMATERIALFX_H

// The PC Standard material terms a converted dot3 sub-prim carries
// (docs/internals/formats/mat.md, "Standard materials";
// docs/development/port/pc-data.md, "Surfaces").
//
// The PC draws a Standard material with Standard20.fx: an "Ambient" pass that
// lights the bump normal per pixel from the vertex's light direction and
// colour, with the material's own specular power, level and colour; a
// "Reflection" pass that adds a cube map in the bump-perturbed reflection
// direction; an "Illuminate" pass that adds the self-illuminated texture; and
// a parallax offset of the texture coordinates. The PS2 dot3 record
// (SPrimStripsDot3PS2, 0x60 bytes) has room for the normal map, the specular
// mask and a specular colour only, so with pc_shading PcConvertPrims appends
// this block to the record, right after its 0x60 bytes, and also writes
// Standard materials that reflect or self-illuminate without a normal map, and
// blended bump-mapped ones, as dot3 records. A skinned object (bone strips,
// SPrimBoneStripsPS2, 0x90 bytes) with a bump-mapped Standard or SkinCloth
// material carries it after its 0x90 bytes, with the SkinCloth class's rim
// light and translucency terms. The classes the PS2 records cannot express at
// all (Glow with its alpha fade, reflection or scrolling, Glass, GlassSurface,
// Mirror, Anisotropic, and the blend modes the PS2 blend equation lacks) stay
// plain strips (SPrimStripsPS2, 0x48 bytes; the converter writes 0x50) and
// carry the block from offset 0x48, with lTechnique naming the effect file.
// The port's PC material draw
// (port/engine/drawing/old/_sdl/zoldviewpcmaterialsdl.cpp) reads it; no PS2
// code looks past the 0x60 or 0x90 bytes.
//
// Every field is 32 bits or smaller, so the layout is the same on every host.

#include "openblood/engine_types.h"

enum {
    PCMATFX_MAGIC = 0x58464d50,             // "PMFX"
    PCMATFX_OFFSET = 0x60,                  // sizeof(SPrimStripsDot3PS2)
    PCMATFX_BONE_OFFSET = 0x90,             // sizeof(SPrimBoneStripsPS2)
    PCMATFX_STRIPS_OFFSET = 0x48            // sizeof(SPrimStripsPS2); converted strips records are 0x50 bytes
};

// The effect file a record is drawn with (pcmaterial.hlsl's Technique).
enum EPcMatFxTechnique {
    PCMATFX_TECH_STANDARD = 0,              // Standard20.fx, Skin20.fx, Cloth20.fx
    PCMATFX_TECH_GLOW = 1,                  // Glow20.fx: unlit, vertex colour times texture, alpha fade
    PCMATFX_TECH_GLASS = 2,                 // Glass.fx: lit diffuse over the refracted frame
    PCMATFX_TECH_GLASS_SURFACE = 3,         // GlassSurface.fx: specular plus the refracted frame
    PCMATFX_TECH_MIRROR = 4,                // Mirror.fx: the planar reflection
    PCMATFX_TECH_ANISOTROPIC = 5            // Anisotropic20.fx
};

// The PC blend factors (ZRenderMaterialD3DFX, PC 0x494820) the PS2 blend
// equation cannot express; the others map to PS2 draw-mode bits.
enum EPcMatFxBlend {
    PCMATFX_BLEND_DRAWMODE = 0,             // the record's draw-mode bits
    PCMATFX_BLEND_PREMULTIPLIED = 1,        // TRANSADD_ON_OPAQUE: One, InvSrcAlpha
    PCMATFX_BLEND_INVERSE_COLOR = 2         // SHADOW: Zero, InvSrcColor
};

enum EPcMatFxFlags {
    PCMATFX_BUMP = 0x1,                     // BumpEnabled and a normal map
    PCMATFX_SPECULAR = 0x2,                 // SpecularEnabled
    PCMATFX_REFLECTION = 0x4,               // ReflectionEnabled and a cube map
    PCMATFX_ILLUMINATION = 0x8,             // IlluminationEnabled
    PCMATFX_PARALLAX = 0x10,                // ParallaxEnabled and a height map
    PCMATFX_BUMP_DETAIL = 0x20,             // BumpDetailEnabled and a detail normal map
    PCMATFX_BLEND = 0x40,                   // the material blends (RenderState BENA)
    PCMATFX_WOBBLE = 0x80,                  // WobbleEnabled (no shipped material sets it)
    PCMATFX_FOG = 0x100,                    // RenderState FENA
    PCMATFX_TWO_SIDED = 0x200,              // RenderState CULL "TwoSided" (the others cull back faces)
    PCMATFX_RIM_LIGHT = 0x400,              // SkinCloth RimLightingEnabled
    PCMATFX_SUB_SURFACE = 0x800,            // SkinCloth SubSurfaceEnabled
    PCMATFX_ALPHA_FADE = 0x1000,            // AlphaFadeEnabled (Glow)
    PCMATFX_SCROLL = 0x2000,                // ScrollEnabled with a SCRL speed
    PCMATFX_REFRACTION2D = 0x4000,          // Refraction2DEnabled (Glass, GlassSurface)
    PCMATFX_REFLECTION2D = 0x8000,          // Reflection2DEnabled (GlassSurface)
    PCMATFX_MIRROR = 0x10000,               // Mirror MirrorEnabled
    PCMATFX_MIRROR_MASK = 0x20000           // Mirror MirrorMaskEnabled
};

struct SPcMaterialExtension {
    uint32 lMagic;                          // PCMATFX_MAGIC
    uint32 lFlags;                          // EPcMatFxFlags
    uint16 lNormalMap;                      // PC texture ids (0: none)
    uint16 lSpecularMap;
    uint16 lEnvironmentMap;                 // the cube map's id (face 0; SPcTextureBlock::lCubeFaces lists the faces)
    uint16 lReflectionMask;
    uint16 lReflectionFallOff;
    uint16 lIlluminationMap;
    uint16 lParallaxMap;
    uint16 lNormalDetailMap;
    float vBumpScale[2];                    // v4BumpScale x, y
    float vBumpDetailScale[2];              // v4BumpDetailScale x, y
    float vBumpDetailTile[2];               // vBumpDetailTileFactor x, y
    float vSpecularColor[4];                // v4SpecularColor
    float fSpecularPower;                   // v4SpecularPower x
    float fSpecularLevel;                   // vSpecularLevel
    float vReflectionColor[4];              // v4ReflectionColor
    float fReflectionLevel;                 // vReflectionLevel
    float vIlluminationColor[4];            // v4IlluminationColor
    float fParallaxScale;                   // vParallaxScale
    float fParallaxBias;                    // vParallaxBias
    float fOpacity;                         // RenderState OPAC
    float vWobble[5];                       // fWobbleWaveLength, fWobbleUSpeed, fWobbleVSpeed, fWobblePosAmplitude, fWobbleNorAmplitude
    // SkinCloth (Skin20.fx and Cloth20.fx "Lighting" pass)
    uint16 lTranslucencyMap;                // mapTranslucency
    uint8 lTechnique;                       // EPcMatFxTechnique
    uint8 lBlend;                           // EPcMatFxBlend
    float vRimLightColor[4];                // v4RimLightColor
    float fRimLightPower;                   // fRimLightPower
    float fRimLightStrength;                // fRimLightStrength
    float vSubSurfaceColor[4];              // v4SubSurfaceColor
    float fSubSurfaceTransparency;          // fSubSurfaceTransparency
    // Glow: Common.fx CalculateAlphaFade, and the texture scroll (all classes).
    float vAlphaFadeDist[4];                // gm_vAlphaFadeDistScaleOffset: scale 1, scale 2, offset 1, offset 2
    float vAlphaFadeAngle[4];               // gm_vAlphaFadeAngleScaleOffset: scale, offset, alpha 1, alpha 2
    float vScrollSpeed[2];                  // SCRL SPED x, y: texture units per second
    // Glass, GlassSurface, Mirror and Anisotropic.
    uint16 lRefraction2DMask;               // gm_mapRefraction2DMask
    uint16 lReflection2DMask;               // gm_mapReflection2DMask
    uint16 lMirrorMask;                     // mapMirrorMask
    uint16 lMirrorColor;                    // mapMirrorColor
    uint16 lAnisoMap;                       // anisoMap
    uint16 lPad2;
    float fRefraction2DScale;               // gm_vRefraction2DScale x
    float vRefraction2DColor[4];            // gm_vRefraction2DColor
    float fReflection2DScale;               // gm_vReflection2DScale x
    float vReflection2DColor[4];            // gm_vReflection2DColor
    float vFresnel[3];                      // gm_vFresnelMin, gm_vFresnelMax, gm_vFresnelPow
    float vMirrorBumpScale[2];              // gm_vMirrorBumpScale x, y
    float vAnisoColor[4];                   // v4AnisoColor
    // Packed per-sampler TILU/TILV addressing (4 bits each: u | (v << 2) using EPcTileMode):
    // bits 0..3 diffuse, 4..7 normal, 8..11 specular, 12..15 reflection mask,
    // 16..19 slot 6 (illum/translucency/refractMask/mirrorMask),
    // 20..23 slot 7 (parallax/mirrorColor), 24..27 normal detail.
    uint32 lTexAddress;
};

typedef char check_pcmaterialextension_size[(sizeof(SPcMaterialExtension) == 0x140) ? 1 : -1];

#endif
