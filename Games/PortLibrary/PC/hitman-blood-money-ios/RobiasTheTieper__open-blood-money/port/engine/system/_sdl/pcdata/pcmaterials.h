#ifndef OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMATERIALS_H
#define OPENBLOOD_PORT_ENGINE_SYSTEM__SDL_PCDATA_PCMATERIALS_H

// PC scene materials (.MAT) (docs/internals/formats/mat.md).
//
// The PC release names a material in every mesh object (SPrimObject::
// lMaterialId) where the PS2 prims carry a texture id and draw mode bits.
// The .MAT member is the serialised ZRenderMaterialBuffer: a header of three
// table offsets, a 32-entry class table, a 2,048-entry instance table indexed
// by material id, and a tree of 16-byte property entries (a reversed FourCC,
// two words and a value type) that the instances and classes point into.
// PcParseMaterials flattens every instance into an SPcMaterial with what the
// prim converter needs: the diffuse, normal and specular texture ids (the PC
// texture ids, which the converted TEX keeps), the render state (blend mode,
// opacity, alpha test, culling, fog, z bias), the texture addressing and the
// diffuse colour.
//
// No globals, no SDL; deterministic.

#include "openblood/engine_types.h"
#include <stddef.h>

enum {
    PCMATERIAL_MAX = 2048,          // instance table entries
    PCMATERIAL_NAME = 64
};

// RenderState BMOD strings, in the order the PC renderer's binder tests them.
enum EPcBlendMode {
    PCBLEND_NONE = 0,               // BENA 0: opaque
    PCBLEND_TRANS,                  // "TRANS": alpha blend
    PCBLEND_TRANS_ON_OPAQUE,        // "TRANS_ON_OPAQUE": decals and overlays, no z write
    PCBLEND_ADD,                    // "ADD"
    PCBLEND_ADD_ON_OPAQUE,          // "ADD_ON_OPAQUE"
    PCBLEND_ADD_BEFORE_TRANS,       // "ADD_BEFORE_TRANS"
    PCBLEND_TRANSADD_ON_OPAQUE,     // "TRANSADD_ON_OPAQUE"
    PCBLEND_SHADOW,                 // "SHADOW": fake shadow quads
    PCBLEND_STATICSHADOW,           // "STATICSHADOW": subtractive static shadow meshes
    PCBLEND_OTHER                   // a string this table does not know
};

enum EPcCullMode {
    PCCULL_DONTCARE = 0,            // "DontCare"
    PCCULL_ONESIDED,                // "OneSided"
    PCCULL_TWOSIDED                 // "TwoSided"
};

// TEXT TILU/TILV addressing modes (matching PC ZRenderMaterialD3DFX 0x004943d0).
enum EPcTileMode {
    PCTILE_TILED = 0,               // "TILED": D3DTADDRESS_WRAP
    PCTILE_CLAMP = 1,               // "NONE": D3DTADDRESS_CLAMP
    PCTILE_MIRRORED = 2             // "MIRRORED": D3DTADDRESS_MIRROR
};

// Per-texture TILU/TILV slots in SPcMaterial::aTexAddr (packed u | (v << 2)).
enum EPcMaterialTexSlot {
    PCMAT_TEX_DIFFUSE = 0,
    PCMAT_TEX_NORMAL = 1,
    PCMAT_TEX_SPECULAR = 2,
    PCMAT_TEX_ILLUMINATION = 3,
    PCMAT_TEX_REFLECTION_MASK = 4,
    PCMAT_TEX_PARALLAX = 5,
    PCMAT_TEX_NORMAL_DETAIL = 6,
    PCMAT_TEX_TRANSLUCENCY = 7,
    PCMAT_TEX_REFRACTION_MASK = 8,
    PCMAT_TEX_MIRROR_MASK = 9,
    PCMAT_TEX_MIRROR_COLOR = 10,
    PCMAT_TEX_SLOT_COUNT = 11
};

// The class family (the CLAS NAME of the instance's class).
enum EPcMaterialClass {
    PCMATCLASS_UNKNOWN = 0,
    PCMATCLASS_STANDARD,
    PCMATCLASS_GLOW,
    PCMATCLASS_SKINCLOTH,
    PCMATCLASS_GLASS,
    PCMATCLASS_MIRROR,
    PCMATCLASS_BAD,                 // the "Old" class, named "Bad": collision and editor helpers
    PCMATCLASS_SPRITES,
    PCMATCLASS_STATICSHADOW,
    PCMATCLASS_STATICSHADOW_TEXTURE,
    PCMATCLASS_WATERSURFACE,
    PCMATCLASS_SCATTER,
    PCMATCLASS_GLASS_SURFACE,       // "GlassSurface" (GlassSurface.fx): windows and liquids, refraction and specular
    PCMATCLASS_ANISOTROPIC,         // "Anisotropic" (Anisotropic20.fx): one M05 floor tile
    PCMATCLASS_STATICSHADOW_TEXTURE_ADDITIVE // "StaticShadowTextureAdditive": projected light (windows)
};

struct SPcMaterial {
    bool bPresent;                  // the instance table has this id
    uint8 lClass;                   // EPcMaterialClass
    uint8 lObjectType;              // OTYP: 8 mesh, 2 sprites (the PRIMTYPE of what uses it)
    uint8 lSubType;                 // STYP: 0 standard, 1 tweened, 2 rigid, 3 weighted (sprites: SPRITETYPE)
    uint32 lFlags;                  // instance word 3; not interpreted
    uint32 lMaterialDescription;    // instance word 6 (+0x18): collision/footstep surface material id (PC 0x4bba00)
    char szName[PCMATERIAL_NAME];   // INST NAME, e.g. "All_Level/GasFlask_Al_01" (truncated)

    // RenderState (RSTA)
    uint8 lBlend;                   // EPcBlendMode
    uint8 lCull;                    // EPcCullMode
    bool bAlphaTest;                // ATST
    uint8 lAlphaRef;                // AREF, 0..255
    bool bFog;                      // FENA
    uint8 lZBias;                   // ZBIA, 0..7
    float fOpacity;                 // OPAC (1 when not blending)
    float fZOffset;                 // ZOFF

    // Textures (TEXT): 0 when absent or disabled. Ids are PC texture ids.
    uint16 lDiffuseMap;             // mapDiffuse
    uint16 lNormalMap;              // mapNormal (BumpEnabled)
    uint16 lSpecularMap;            // mapSpecularMask (SpecularEnabled)
    uint16 lIlluminationMap;        // mapIllumination (IlluminationEnabled)
    uint16 lEnvironmentMap;         // mapEnvironment (ReflectionEnabled)
    bool bClampU;                   // mapDiffuse TILU is not "TILED"
    bool bClampV;                   // mapDiffuse TILV is not "TILED"
    uint8 aTexAddr[PCMAT_TEX_SLOT_COUNT]; // per-binding packed (tileU | (tileV << 2)) using EPcTileMode

    bool bBump;                     // BOOL BumpEnabled
    bool bSpecular;                 // BOOL SpecularEnabled
    bool bIllumination;             // BOOL IlluminationEnabled
    bool bReflection;               // BOOL ReflectionEnabled
    bool bWobble;                   // BOOL WobbleEnabled
    bool bScroll;                   // BOOL ScrollEnabled
    bool bAlphaFade;                // BOOL AlphaFadeEnabled
    bool bHasDiffuseColor;          // COLO v4DiffuseColor enabled
    float vDiffuseColor[4];         // RGBA, 1.0 = full
    float vSpecularColor[4];        // COLO v4SpecularColor (1 when absent)
    float vBumpScale[2];            // FLTV v4BumpScale x, y (1 when absent)
    float fSpecularPower;           // FLTV v4SpecularPower x (0 when absent)
    float fSpecularLevel;           // FLTV vSpecularLevel (1 when absent)
    bool bScrollSpeed;              // SCRL enabled with a SPED
    float vScrollSpeed[2];          // SCRL SPED x, y: texture units per second

    // Standard and SkinCloth effect terms (mat.md "Standard materials"; the
    // port draws them in PC-data mode with pc_shading, pcmaterialfx.h).
    uint16 lReflectionMask;         // mapReflectionMask (0: none; the PC then samples its default texture)
    uint16 lReflectionFallOff;      // mapReflectionFallOff, looked up at 1 - eye.z (tangent space)
    uint16 lParallaxMap;            // mapParallax (ParallaxEnabled)
    uint16 lNormalDetailMap;        // mapNormalDetail (BumpDetailEnabled)
    uint16 lTranslucencyMap;        // mapTranslucency (SubSurfaceEnabled)
    bool bParallax;                 // BOOL ParallaxEnabled
    bool bBumpDetail;               // BOOL BumpDetailEnabled
    bool bRimLight;                 // BOOL RimLightingEnabled
    bool bSubSurface;               // BOOL SubSurfaceEnabled
    float vReflectionColor[4];      // COLO v4ReflectionColor (1 when absent)
    float fReflectionLevel;         // FLTV vReflectionLevel (1 when absent)
    float vIlluminationColor[4];    // COLO v4IlluminationColor (1 when absent)
    float fParallaxScale;           // FLTV vParallaxScale
    float fParallaxBias;            // FLTV vParallaxBias
    float vBumpDetailScale[2];      // FLTV v4BumpDetailScale x, y
    float vBumpDetailTile[2];       // FLTV vBumpDetailTileFactor x, y
    float vRimLightColor[4];        // COLO v4RimLightColor
    float fRimLightPower;           // FLTV fRimLightPower x
    float fRimLightStrength;        // FLTV fRimLightStrength x
    float vSubSurfaceColor[4];      // COLO v4SubSurfaceColor
    float fSubSurfaceTransparency;  // FLTV fSubSurfaceTransparency x
    float vWobble[5];               // FLTV fWobbleWaveLength, fWobbleUSpeed, fWobbleVSpeed, fWobblePosAmplitude, fWobbleNorAmplitude
    uint32 lEnvironmentRef;         // mapEnvironment TXID with bit 31 (an engine texture, (id & 0x7fffffff) + 0x22); 0 when none

    // Glow (and Standard) AlphaFadeEnabled: Common.fx CalculateAlphaFade.
    float vAlphaFadeDist[4];        // FLTV gm_vAlphaFadeDistScaleOffset: scale 1, scale 2, offset 1, offset 2
    float vAlphaFadeAngle[4];       // FLTV gm_vAlphaFadeAngleScaleOffset: scale, offset, alpha 1, alpha 2

    // Glass, GlassSurface and Mirror (Glass.fx, GlassSurface.fx, Mirror.fx).
    uint16 lRefraction2DMask;       // gm_mapRefraction2DMask
    uint16 lReflection2DMask;       // gm_mapReflection2DMask
    bool bMirror;                   // BOOL MirrorEnabled
    bool bMirrorMask;               // BOOL MirrorMaskEnabled
    uint16 lMirrorMask;             // mapMirrorMask
    uint16 lMirrorColor;            // mapMirrorColor
    float vMirrorBumpScale[2];      // FLTV gm_vMirrorBumpScale x, y (1 when absent)

    // Anisotropic (Anisotropic20.fx).
    uint16 lAnisoMap;               // anisoMap: looked up at (N.L, N.H)
    float vAnisoColor[4];           // COLO v4AnisoColor

    // WaterSurface parameters (0 when absent): the 2D reflection and
    // refraction passes and the Fresnel range.
    bool bReflection2D;             // BOOL Reflection2DEnabled
    bool bRefraction2D;             // BOOL Refraction2DEnabled
    float fReflection2DScale;       // FLTV gm_vReflection2DScale, x
    float vReflection2DColor[4];    // COLO gm_vReflection2DColor
    float fRefraction2DScale;       // FLTV gm_vRefraction2DScale, x
    float vRefraction2DColor[4];    // COLO gm_vRefraction2DColor
    float fFresnelMin;              // FLTV gm_vFresnelMin, x
    float fFresnelMax;              // FLTV gm_vFresnelMax, x
    float fFresnelPow;              // FLTV gm_vFresnelPow (1 when absent)

    // ScatterMaterial parameters: the billboard size of a scatter field.
    float fScatterWidth;            // FLTV ScatterWidth
    float fScatterHeight;           // FLTV ScatterHeight
    float fScatterRandomHeight;     // FLTV ScatterRandomHeight
};

struct SPcMaterials {
    uint32 lCount;                  // entries in aMaterials (PCMATERIAL_MAX when parsed)
    uint32 lPresent;                // instances found
    SPcMaterial *aMaterials;        // malloc'd, indexed by material id
};

// Parses a PC .MAT member. Returns false (and a reason in pszError, which may
// be 0) when the member is malformed. Free the result with PcFreeMaterials.
bool PcParseMaterials(const uint8 *pData, size_t lSize, SPcMaterials *pMaterials, char *pszError, size_t lErrorSize);
void PcFreeMaterials(SPcMaterials *pMaterials);

// The material of an id, or 0 when the id is out of range or not present.
const SPcMaterial *PcFindMaterial(const SPcMaterials *pMaterials, uint32 lMaterialId);

#endif
