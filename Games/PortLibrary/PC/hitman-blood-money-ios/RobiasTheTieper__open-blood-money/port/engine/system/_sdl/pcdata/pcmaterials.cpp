#include "engine/system/_sdl/pcdata/pcmaterials.h"
#include "engine/system/_sdl/pcdata/pcerror.h"
#include "engine/system/_sdl/portbytes.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The .MAT layout (docs/internals/formats/mat.md):
//
//   0x0  class table offset       32 x u32 record offsets
//   0x4  instance table offset    2048 x u32 record offsets, indexed by material id
//   0x8  0
//   0xc  third table offset       2048 x u32, one per instance (use counts); not needed
//
// A class or instance record is 0x30 bytes; word 0 is the offset of its type
// name ("Standard", "StaticShadow", ...), word 1 its class index, words 3 to 5
// flags, object type and sub type, word 7 the offset of its root entry.
// Every entry is 16 bytes: the tag (a FourCC whose bytes are stored
// reversed, so the little-endian word reads as the multi-character constant),
// two words a and b, and the value type:
//   0  float: b = 1 holds the value in a, otherwise b floats at offset a
//   1  string: b bytes at offset a
//   2  int: b = 1 holds the value in a, otherwise b words at offset a
//   3  list: b entries at offset a

namespace {

#define PCMAT_TAG(a, b, c, d) ((static_cast<uint32>(a) << 24) | (static_cast<uint32>(b) << 16) | (static_cast<uint32>(c) << 8) | static_cast<uint32>(d))

enum {
    TAG_NAME = PCMAT_TAG('N', 'A', 'M', 'E'),
    TAG_INST = PCMAT_TAG('I', 'N', 'S', 'T'),
    TAG_BIND = PCMAT_TAG('B', 'I', 'N', 'D'),
    TAG_CLAS = PCMAT_TAG('C', 'L', 'A', 'S'),
    TAG_RSTA = PCMAT_TAG('R', 'S', 'T', 'A'),
    TAG_TEXT = PCMAT_TAG('T', 'E', 'X', 'T'),
    TAG_COLO = PCMAT_TAG('C', 'O', 'L', 'O'),
    TAG_BOOL = PCMAT_TAG('B', 'O', 'O', 'L'),
    TAG_FLTV = PCMAT_TAG('F', 'L', 'T', 'V'),
    TAG_ENAB = PCMAT_TAG('E', 'N', 'A', 'B'),
    TAG_BENA = PCMAT_TAG('B', 'E', 'N', 'A'),
    TAG_BMOD = PCMAT_TAG('B', 'M', 'O', 'D'),
    TAG_OPAC = PCMAT_TAG('O', 'P', 'A', 'C'),
    TAG_ATST = PCMAT_TAG('A', 'T', 'S', 'T'),
    TAG_AREF = PCMAT_TAG('A', 'R', 'E', 'F'),
    TAG_FENA = PCMAT_TAG('F', 'E', 'N', 'A'),
    TAG_CULL = PCMAT_TAG('C', 'U', 'L', 'L'),
    TAG_ZBIA = PCMAT_TAG('Z', 'B', 'I', 'A'),
    TAG_ZOFF = PCMAT_TAG('Z', 'O', 'F', 'F'),
    TAG_TXID = PCMAT_TAG('T', 'X', 'I', 'D'),
    TAG_TILU = PCMAT_TAG('T', 'I', 'L', 'U'),
    TAG_TILV = PCMAT_TAG('T', 'I', 'L', 'V'),
    TAG_VALU = PCMAT_TAG('V', 'A', 'L', 'U'),
    TAG_SCRL = PCMAT_TAG('S', 'C', 'R', 'L'),
    TAG_SPED = PCMAT_TAG('S', 'P', 'E', 'D')
};

enum {
    VALUE_FLOAT = 0,
    VALUE_STRING = 1,
    VALUE_INT = 2,
    VALUE_LIST = 3
};

struct SEntry {
    uint32 lTag;
    uint32 lA;
    uint32 lB;
    uint32 lType;
};

struct SReader {
    const uint8 *pData;
    size_t lSize;

    bool Range(uint32 lOffset, uint32 lBytes) const
    {
        return lOffset <= lSize && lBytes <= lSize - lOffset;
    }

    uint32 Word(uint32 lOffset) const
    {
        return PortReadU32LE(pData + lOffset);
    }

    bool Entry(uint32 lOffset, SEntry *pEntry) const
    {
        if (!Range(lOffset, 16))
            return false;
        const uint8 *p = pData + lOffset;
        pEntry->lTag = PortReadU32LE(p);
        pEntry->lA = PortReadU32LE(p + 4);
        pEntry->lB = PortReadU32LE(p + 8);
        pEntry->lType = PortReadU32LE(p + 12);
        return true;
    }

    // Copies a string value (truncated, NUL-terminated).
    void String(const SEntry &Entry, char *pszOut, size_t lOut) const
    {
        pszOut[0] = 0;
        if (Entry.lType != VALUE_STRING || !Range(Entry.lA, Entry.lB))
            return;
        size_t i = 0;
        for (; i + 1 < lOut && i < Entry.lB && pData[Entry.lA + i]; i++)
            pszOut[i] = static_cast<char>(pData[Entry.lA + i]);
        pszOut[i] = 0;
    }

    bool Int(const SEntry &Entry, uint32 *plValue) const
    {
        if (Entry.lType != VALUE_INT || Entry.lB == 0)
            return false;
        if (Entry.lB == 1) {
            *plValue = Entry.lA;
            return true;
        }
        if (!Range(Entry.lA, 4))
            return false;
        *plValue = Word(Entry.lA);
        return true;
    }

    // Reads up to lMax floats; returns how many.
    uint32 Floats(const SEntry &Entry, float *pfOut, uint32 lMax) const
    {
        if (Entry.lType != VALUE_FLOAT || Entry.lB == 0)
            return 0;
        if (Entry.lB == 1) {
            memcpy(pfOut, &Entry.lA, 4);
            return 1;
        }
        uint32 lCount = Entry.lB < lMax ? Entry.lB : lMax;
        if (!Range(Entry.lA, lCount * 4))
            return 0;
        for (uint32 i = 0; i != lCount; i++)
            pfOut[i] = PortReadF32LE(pData + Entry.lA + 4 * i);
        return lCount;
    }

    // Finds a child of a list entry by tag.
    bool Child(const SEntry &List, uint32 lTag, SEntry *pChild) const
    {
        if (List.lType != VALUE_LIST || List.lB > 0x10000)
            return false;
        for (uint32 i = 0; i != List.lB; i++) {
            if (Entry(List.lA + 16 * i, pChild) && pChild->lTag == lTag)
                return true;
        }
        return false;
    }

    bool ChildInt(const SEntry &List, uint32 lTag, uint32 *plValue) const
    {
        SEntry Child_;
        return Child(List, lTag, &Child_) && Int(Child_, plValue);
    }

    bool ChildString(const SEntry &List, uint32 lTag, char *pszOut, size_t lOut) const
    {
        SEntry Child_;
        pszOut[0] = 0;
        if (!Child(List, lTag, &Child_))
            return false;
        String(Child_, pszOut, lOut);
        return true;
    }

    bool ChildFloats(const SEntry &List, uint32 lTag, float *pfOut, uint32 lMax) const
    {
        SEntry Child_;
        return Child(List, lTag, &Child_) && Floats(Child_, pfOut, lMax) != 0;
    }
};

uint8 BlendMode(const char *psz)
{
    static const struct {
        const char *psz;
        uint8 lMode;
    } s_aModes[] = {
        { "TRANS", PCBLEND_TRANS },
        { "TRANS_ON_OPAQUE", PCBLEND_TRANS_ON_OPAQUE },
        { "ADD", PCBLEND_ADD },
        { "ADD_ON_OPAQUE", PCBLEND_ADD_ON_OPAQUE },
        { "ADD_BEFORE_TRANS", PCBLEND_ADD_BEFORE_TRANS },
        { "TRANSADD_ON_OPAQUE", PCBLEND_TRANSADD_ON_OPAQUE },
        { "SHADOW", PCBLEND_SHADOW },
        { "STATICSHADOW", PCBLEND_STATICSHADOW },
    };
    for (uint32 i = 0; i != sizeof(s_aModes) / sizeof(s_aModes[0]); i++) {
        if (!strcmp(psz, s_aModes[i].psz))
            return s_aModes[i].lMode;
    }
    return PCBLEND_OTHER;
}

uint8 ClassFamily(const char *pszType, const char *pszClassName)
{
    if (!strcmp(pszType, "Sprites"))
        return PCMATCLASS_SPRITES;
    if (!strcmp(pszType, "StaticShadow")) {
        if (!strcmp(pszClassName, "StaticShadowTextureShadow"))
            return PCMATCLASS_STATICSHADOW_TEXTURE;
        if (!strcmp(pszClassName, "StaticShadowTextureAdditive"))
            return PCMATCLASS_STATICSHADOW_TEXTURE_ADDITIVE;
        return PCMATCLASS_STATICSHADOW;
    }
    if (!strcmp(pszType, "WaterSurface"))
        return PCMATCLASS_WATERSURFACE;
    if (!strcmp(pszType, "ScatterMaterial"))
        return PCMATCLASS_SCATTER;
    if (!strcmp(pszType, "Old"))
        return PCMATCLASS_BAD;
    if (!strcmp(pszClassName, "Glow"))
        return PCMATCLASS_GLOW;
    if (!strcmp(pszClassName, "SkinCloth"))
        return PCMATCLASS_SKINCLOTH;
    if (!strcmp(pszClassName, "Glass"))
        return PCMATCLASS_GLASS;
    if (!strcmp(pszClassName, "Mirror"))
        return PCMATCLASS_MIRROR;
    if (!strcmp(pszClassName, "GlassSurface"))
        return PCMATCLASS_GLASS_SURFACE;
    if (!strcmp(pszClassName, "Anisotropic"))
        return PCMATCLASS_ANISOTROPIC;
    if (!strcmp(pszType, "Standard"))
        return PCMATCLASS_STANDARD;
    return PCMATCLASS_UNKNOWN;
}

uint8 TileMode(const char *psz)
{
    if (!strcmp(psz, "MIRRORED"))
        return PCTILE_MIRRORED;
    if (!strcmp(psz, "TILED"))
        return PCTILE_TILED;
    return PCTILE_CLAMP;
}

uint8 ReadTexAddress(const SReader &R, const SEntry &Text)
{
    uint8 lU = PCTILE_TILED;
    uint8 lV = PCTILE_TILED;
    char szTile[16];
    if (R.ChildString(Text, TAG_TILU, szTile, sizeof(szTile)))
        lU = TileMode(szTile);
    if (R.ChildString(Text, TAG_TILV, szTile, sizeof(szTile)))
        lV = TileMode(szTile);
    return static_cast<uint8>(lU | (lV << 2));
}

// Reads a TEXT binding: the texture id when it is enabled and is a plain id
// (bit 31 marks a reference the PC renderer resolves through another table).
uint16 TextureId(const SReader &R, const SEntry &Text)
{
    uint32 lEnabled = 0;
    uint32 lId = 0;
    if (!R.ChildInt(Text, TAG_ENAB, &lEnabled) || !lEnabled)
        return 0;
    if (!R.ChildInt(Text, TAG_TXID, &lId) || (lId & 0x80000000) || lId >= PCMATERIAL_MAX)
        return 0;
    return static_cast<uint16>(lId);
}

void ParseBinding(const SReader &R, const SEntry &Bind, SPcMaterial *pMat)
{
    char szName[64];
    R.ChildString(Bind, TAG_NAME, szName, sizeof(szName));
    uint32 lEnabled = 0;
    R.ChildInt(Bind, TAG_ENAB, &lEnabled);
    switch (Bind.lTag) {
    case TAG_RSTA: {
        uint32 lValue = 0;
        if (R.ChildInt(Bind, TAG_BENA, &lValue) && lValue) {
            char szMode[32];
            R.ChildString(Bind, TAG_BMOD, szMode, sizeof(szMode));
            pMat->lBlend = BlendMode(szMode);
            float fOpacity = 1.0f;
            if (R.ChildFloats(Bind, TAG_OPAC, &fOpacity, 1))
                pMat->fOpacity = fOpacity;
        }
        if (R.ChildInt(Bind, TAG_ATST, &lValue))
            pMat->bAlphaTest = lValue != 0;
        if (R.ChildInt(Bind, TAG_AREF, &lValue))
            pMat->lAlphaRef = static_cast<uint8>(lValue > 255 ? 255 : lValue);
        if (R.ChildInt(Bind, TAG_FENA, &lValue))
            pMat->bFog = lValue != 0;
        if (R.ChildInt(Bind, TAG_ZBIA, &lValue))
            pMat->lZBias = static_cast<uint8>(lValue > 255 ? 255 : lValue);
        R.ChildFloats(Bind, TAG_ZOFF, &pMat->fZOffset, 1);
        char szCull[32];
        R.ChildString(Bind, TAG_CULL, szCull, sizeof(szCull));
        if (!strcmp(szCull, "OneSided"))
            pMat->lCull = PCCULL_ONESIDED;
        else if (!strcmp(szCull, "TwoSided"))
            pMat->lCull = PCCULL_TWOSIDED;
        break;
    }
    case TAG_TEXT: {
        uint16 lId = TextureId(R, Bind);
        uint8 lAddr = lId ? ReadTexAddress(R, Bind) : 0;
        if (!strcmp(szName, "mapDiffuse")) {
            pMat->lDiffuseMap = lId;
            if (lId) {
                pMat->aTexAddr[PCMAT_TEX_DIFFUSE] = lAddr;
                pMat->bClampU = (lAddr & 3) != PCTILE_TILED;
                pMat->bClampV = ((lAddr >> 2) & 3) != PCTILE_TILED;
            }
        } else if (!strcmp(szName, "mapNormal")) {
            pMat->lNormalMap = lId;
            pMat->aTexAddr[PCMAT_TEX_NORMAL] = lAddr;
        } else if (!strcmp(szName, "mapSpecularMask")) {
            pMat->lSpecularMap = lId;
            pMat->aTexAddr[PCMAT_TEX_SPECULAR] = lAddr;
        } else if (!strcmp(szName, "mapIllumination")) {
            pMat->lIlluminationMap = lId;
            pMat->aTexAddr[PCMAT_TEX_ILLUMINATION] = lAddr;
        } else if (!strcmp(szName, "mapEnvironment")) {
            pMat->lEnvironmentMap = lId;
            uint32 lRef = 0;
            if (lEnabled && R.ChildInt(Bind, TAG_TXID, &lRef) && (lRef & 0x80000000))
                pMat->lEnvironmentRef = lRef;
        } else if (!strcmp(szName, "mapReflectionMask")) {
            pMat->lReflectionMask = lId;
            pMat->aTexAddr[PCMAT_TEX_REFLECTION_MASK] = lAddr;
        } else if (!strcmp(szName, "mapReflectionFallOff")) {
            pMat->lReflectionFallOff = lId;
        } else if (!strcmp(szName, "mapParallax")) {
            pMat->lParallaxMap = lId;
            pMat->aTexAddr[PCMAT_TEX_PARALLAX] = lAddr;
        } else if (!strcmp(szName, "mapNormalDetail")) {
            pMat->lNormalDetailMap = lId;
            pMat->aTexAddr[PCMAT_TEX_NORMAL_DETAIL] = lAddr;
        } else if (!strcmp(szName, "mapTranslucency")) {
            pMat->lTranslucencyMap = lId;
            pMat->aTexAddr[PCMAT_TEX_TRANSLUCENCY] = lAddr;
        } else if (!strcmp(szName, "gm_mapRefraction2DMask")) {
            pMat->lRefraction2DMask = lId;
            pMat->aTexAddr[PCMAT_TEX_REFRACTION_MASK] = lAddr;
        } else if (!strcmp(szName, "gm_mapReflection2DMask")) {
            pMat->lReflection2DMask = lId;
        } else if (!strcmp(szName, "mapMirrorMask")) {
            pMat->lMirrorMask = lId;
            pMat->aTexAddr[PCMAT_TEX_MIRROR_MASK] = lAddr;
        } else if (!strcmp(szName, "mapMirrorColor")) {
            pMat->lMirrorColor = lId;
            pMat->aTexAddr[PCMAT_TEX_MIRROR_COLOR] = lAddr;
        } else if (!strcmp(szName, "anisoMap")) {
            pMat->lAnisoMap = lId;
        }
        break;
    }
    case TAG_COLO: {
        if (!lEnabled)
            break;
        float vColor[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
        if (!R.ChildFloats(Bind, TAG_VALU, vColor, 4))
            break;
        if (!strcmp(szName, "v4DiffuseColor")) {
            memcpy(pMat->vDiffuseColor, vColor, sizeof(vColor));
            pMat->bHasDiffuseColor = true;
        } else if (!strcmp(szName, "v4SpecularColor")) {
            memcpy(pMat->vSpecularColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "gm_vReflection2DColor")) {
            memcpy(pMat->vReflection2DColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "gm_vRefraction2DColor")) {
            memcpy(pMat->vRefraction2DColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "v4ReflectionColor")) {
            memcpy(pMat->vReflectionColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "v4IlluminationColor")) {
            memcpy(pMat->vIlluminationColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "v4RimLightColor")) {
            memcpy(pMat->vRimLightColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "v4SubSurfaceColor")) {
            memcpy(pMat->vSubSurfaceColor, vColor, sizeof(vColor));
        } else if (!strcmp(szName, "v4AnisoColor")) {
            memcpy(pMat->vAnisoColor, vColor, sizeof(vColor));
        }
        break;
    }
    case TAG_FLTV: {
        float vValue[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if (!lEnabled || !R.ChildFloats(Bind, TAG_VALU, vValue, 4))
            break;
        if (!strcmp(szName, "gm_vReflection2DScale"))
            pMat->fReflection2DScale = vValue[0];
        else if (!strcmp(szName, "gm_vRefraction2DScale"))
            pMat->fRefraction2DScale = vValue[0];
        else if (!strcmp(szName, "gm_vFresnelMin"))
            pMat->fFresnelMin = vValue[0];
        else if (!strcmp(szName, "gm_vFresnelMax"))
            pMat->fFresnelMax = vValue[0];
        else if (!strcmp(szName, "gm_vFresnelPow"))
            pMat->fFresnelPow = vValue[0];
        else if (!strcmp(szName, "v4BumpScale")) {
            pMat->vBumpScale[0] = vValue[0];
            pMat->vBumpScale[1] = vValue[1];
        } else if (!strcmp(szName, "v4SpecularPower"))
            pMat->fSpecularPower = vValue[0];
        else if (!strcmp(szName, "vSpecularLevel"))
            pMat->fSpecularLevel = vValue[0];
        else if (!strcmp(szName, "ScatterWidth"))
            pMat->fScatterWidth = vValue[0];
        else if (!strcmp(szName, "ScatterHeight"))
            pMat->fScatterHeight = vValue[0];
        else if (!strcmp(szName, "ScatterRandomHeight"))
            pMat->fScatterRandomHeight = vValue[0];
        else if (!strcmp(szName, "vReflectionLevel"))
            pMat->fReflectionLevel = vValue[0];
        else if (!strcmp(szName, "vParallaxScale"))
            pMat->fParallaxScale = vValue[0];
        else if (!strcmp(szName, "vParallaxBias"))
            pMat->fParallaxBias = vValue[0];
        else if (!strcmp(szName, "v4BumpDetailScale")) {
            pMat->vBumpDetailScale[0] = vValue[0];
            pMat->vBumpDetailScale[1] = vValue[1];
        } else if (!strcmp(szName, "vBumpDetailTileFactor")) {
            pMat->vBumpDetailTile[0] = vValue[0];
            pMat->vBumpDetailTile[1] = vValue[1];
        } else if (!strcmp(szName, "fRimLightPower"))
            pMat->fRimLightPower = vValue[0];
        else if (!strcmp(szName, "fRimLightStrength"))
            pMat->fRimLightStrength = vValue[0];
        else if (!strcmp(szName, "fSubSurfaceTransparency"))
            pMat->fSubSurfaceTransparency = vValue[0];
        else if (!strcmp(szName, "fWobbleWaveLength"))
            pMat->vWobble[0] = vValue[0];
        else if (!strcmp(szName, "fWobbleUSpeed"))
            pMat->vWobble[1] = vValue[0];
        else if (!strcmp(szName, "fWobbleVSpeed"))
            pMat->vWobble[2] = vValue[0];
        else if (!strcmp(szName, "fWobblePosAmplitude"))
            pMat->vWobble[3] = vValue[0];
        else if (!strcmp(szName, "fWobbleNorAmplitude"))
            pMat->vWobble[4] = vValue[0];
        else if (!strcmp(szName, "gm_vAlphaFadeDistScaleOffset"))
            memcpy(pMat->vAlphaFadeDist, vValue, sizeof(vValue));
        else if (!strcmp(szName, "gm_vAlphaFadeAngleScaleOffset"))
            memcpy(pMat->vAlphaFadeAngle, vValue, sizeof(vValue));
        else if (!strcmp(szName, "gm_vMirrorBumpScale")) {
            pMat->vMirrorBumpScale[0] = vValue[0];
            pMat->vMirrorBumpScale[1] = vValue[1];
        }
        break;
    }
    case TAG_SCRL: {
        float vSpeed[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if (lEnabled && R.ChildFloats(Bind, TAG_SPED, vSpeed, 4)) {
            pMat->bScrollSpeed = true;
            pMat->vScrollSpeed[0] = vSpeed[0];
            pMat->vScrollSpeed[1] = vSpeed[1];
        }
        break;
    }
    case TAG_BOOL: {
        uint32 lValue = 0;
        if (!lEnabled || !R.ChildInt(Bind, TAG_VALU, &lValue))
            break;
        bool bValue = lValue != 0;
        if (!strcmp(szName, "BumpEnabled"))
            pMat->bBump = bValue;
        else if (!strcmp(szName, "SpecularEnabled"))
            pMat->bSpecular = bValue;
        else if (!strcmp(szName, "IlluminationEnabled"))
            pMat->bIllumination = bValue;
        else if (!strcmp(szName, "ReflectionEnabled"))
            pMat->bReflection = bValue;
        else if (!strcmp(szName, "WobbleEnabled"))
            pMat->bWobble = bValue;
        else if (!strcmp(szName, "ScrollEnabled"))
            pMat->bScroll = bValue;
        else if (!strcmp(szName, "AlphaFadeEnabled"))
            pMat->bAlphaFade = bValue;
        else if (!strcmp(szName, "Reflection2DEnabled"))
            pMat->bReflection2D = bValue;
        else if (!strcmp(szName, "Refraction2DEnabled"))
            pMat->bRefraction2D = bValue;
        else if (!strcmp(szName, "ParallaxEnabled"))
            pMat->bParallax = bValue;
        else if (!strcmp(szName, "BumpDetailEnabled"))
            pMat->bBumpDetail = bValue;
        else if (!strcmp(szName, "RimLightingEnabled"))
            pMat->bRimLight = bValue;
        else if (!strcmp(szName, "SubSurfaceEnabled"))
            pMat->bSubSurface = bValue;
        else if (!strcmp(szName, "MirrorEnabled"))
            pMat->bMirror = bValue;
        else if (!strcmp(szName, "MirrorMaskEnabled"))
            pMat->bMirrorMask = bValue;
        break;
    }
    default:
        break;
    }
}

} // namespace

bool PcParseMaterials(const uint8 *pData, size_t lSize, SPcMaterials *pMaterials, char *pszError, size_t lErrorSize)
{
    memset(pMaterials, 0, sizeof(*pMaterials));
    SReader R = { pData, lSize };
    if (!pData || lSize < 16) {
        PcCopyError(pszError, lErrorSize, "material member too small");
        return false;
    }
    uint32 lClassTable = R.Word(0);
    uint32 lInstanceTable = R.Word(4);
    uint32 lThirdTable = R.Word(12);
    if (lClassTable > lInstanceTable || lInstanceTable > lThirdTable || !R.Range(lClassTable, lInstanceTable - lClassTable) ||
        !R.Range(lInstanceTable, lThirdTable - lInstanceTable)) {
        PcCopyError(pszError, lErrorSize, "material tables out of range");
        return false;
    }
    uint32 lNrClasses = (lInstanceTable - lClassTable) / 4;
    uint32 lNrInstances = (lThirdTable - lInstanceTable) / 4;
    if (lNrInstances > PCMATERIAL_MAX)
        lNrInstances = PCMATERIAL_MAX;
    pMaterials->aMaterials = static_cast<SPcMaterial *>(calloc(PCMATERIAL_MAX, sizeof(SPcMaterial)));
    if (!pMaterials->aMaterials) {
        PcCopyError(pszError, lErrorSize, "out of memory");
        return false;
    }
    pMaterials->lCount = PCMATERIAL_MAX;
    for (uint32 lId = 0; lId != lNrInstances; lId++) {
        uint32 lRecord = R.Word(lInstanceTable + 4 * lId);
        if (!lRecord)
            continue;
        if (!R.Range(lRecord, 0x30)) {
            PcCopyError(pszError, lErrorSize, "material instance record out of range");
            PcFreeMaterials(pMaterials);
            return false;
        }
        SPcMaterial *pMat = &pMaterials->aMaterials[lId];
        pMat->bPresent = true;
        pMat->fOpacity = 1.0f;
        pMat->lAlphaRef = 0xfe;
        pMat->bFog = true;
        for (uint32 i = 0; i != 4; i++) {
            pMat->vDiffuseColor[i] = 1.0f;
            pMat->vSpecularColor[i] = 1.0f;
        }
        pMat->vBumpScale[0] = 1.0f;
        pMat->vBumpScale[1] = 1.0f;
        pMat->fSpecularLevel = 1.0f;
        pMat->fFresnelPow = 1.0f;
        pMat->fReflectionLevel = 1.0f;
        pMat->vMirrorBumpScale[0] = 1.0f;
        pMat->vMirrorBumpScale[1] = 1.0f;
        for (uint32 i = 0; i != 4; i++) {
            pMat->vReflectionColor[i] = 1.0f;
            pMat->vIlluminationColor[i] = 1.0f;
        }
        char szType[32];
        SEntry TypeName = { 0, R.Word(lRecord), 32, VALUE_STRING };
        R.String(TypeName, szType, sizeof(szType));
        uint32 lClassIndex = R.Word(lRecord + 4);
        pMat->lFlags = R.Word(lRecord + 12);
        pMat->lObjectType = static_cast<uint8>(R.Word(lRecord + 16));
        pMat->lSubType = static_cast<uint8>(R.Word(lRecord + 20));
        uint32 lMaterialDesc = R.Word(lRecord + 24);
        pMat->lMaterialDescription = lMaterialDesc ? lMaterialDesc : 1;
        char szClassName[32] = "";
        if (lClassIndex < lNrClasses) {
            uint32 lClassRecord = R.Word(lClassTable + 4 * lClassIndex);
            SEntry Clas;
            if (lClassRecord && R.Range(lClassRecord, 0x30) && R.Entry(R.Word(lClassRecord + 28), &Clas) && Clas.lTag == TAG_CLAS)
                R.ChildString(Clas, TAG_NAME, szClassName, sizeof(szClassName));
        }
        pMat->lClass = ClassFamily(szType, szClassName);
        SEntry Inst;
        if (!R.Entry(R.Word(lRecord + 28), &Inst) || Inst.lTag != TAG_INST || Inst.lType != VALUE_LIST)
            continue;
        R.ChildString(Inst, TAG_NAME, pMat->szName, sizeof(pMat->szName));
        SEntry Bind;
        if (!R.Child(Inst, TAG_BIND, &Bind) || Bind.lType != VALUE_LIST || Bind.lB > 0x10000)
            continue;
        for (uint32 i = 0; i != Bind.lB; i++) {
            SEntry Binding;
            if (R.Entry(Bind.lA + 16 * i, &Binding) && Binding.lType == VALUE_LIST)
                ParseBinding(R, Binding, pMat);
        }
        pMaterials->lPresent++;
    }
    return true;
}

void PcFreeMaterials(SPcMaterials *pMaterials)
{
    free(pMaterials->aMaterials);
    memset(pMaterials, 0, sizeof(*pMaterials));
}

const SPcMaterial *PcFindMaterial(const SPcMaterials *pMaterials, uint32 lMaterialId)
{
    if (!pMaterials || lMaterialId >= pMaterials->lCount || !pMaterials->aMaterials[lMaterialId].bPresent)
        return 0;
    return &pMaterials->aMaterials[lMaterialId];
}
