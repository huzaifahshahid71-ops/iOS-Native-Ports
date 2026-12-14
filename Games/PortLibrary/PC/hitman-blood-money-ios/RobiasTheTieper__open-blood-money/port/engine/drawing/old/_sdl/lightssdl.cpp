#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/_sdl/pclightingsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/enginedata/listuser.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include <SDL3/SDL_stdinc.h>

enum {
    LIGHTS_CACHE_INITIAL = 1024,
    LIGHT_CONTROL_SKIP = 0x2c00,
    LIGHT_COLOR_MASK = 0xffffff
};

static const float LIGHT_BYTE_MAX = 255.0f;
static const float LIGHT_AXIS_BIAS = 127.5f;
static const float LIGHT_AXIS_SCALE = 1.0f / 128.0f;
static const float LIGHT_FALLOFF_SCALE = 1.0f / 255.0f;
static const float LIGHT_DOT3_COLOR_SCALE = 1.0f / 255.0f;
static const float LIGHT_ENV_SCALE = 1.0f / 128.0f;
// LightsStaticVertexSplit: the smallest cosine its light colour is divided by.
// The PC's per-vertex light stream (FUN_0047ff10, FUN_0049eb00, the SSE
// lighting at 0x0047ef40): the light colour is divided by the cosine of the
// combined direction at the vertex normal, at most doubled, and 0 behind it.
static const float LIGHT_SPLIT_MAX_SCALE = 2.0f;
static const float LIGHT_LUMINANCE_RED = 76.0f;
static const float LIGHT_LUMINANCE_GREEN = 150.0f;
static const float LIGHT_LUMINANCE_BLUE = 29.0f;
static const float LIGHT_LUMINANCE_SCALE = 0.0039215686f;
static const float PRETTY_NORMAL_BIAS = 2047.5f;
static const float PRETTY_NORMAL_SCALE = 32.5f;
static const float PRETTY_NORMAL_MAX = 4095.0f;
static const float PRETTY_NORMAL_CENTER = 2048.0f;
static const float PRETTY_NORMAL_Z_SCALE = 1.0f / 64.0f;

// One light set per geom draw entry, keyed by its address. Draw entries are
// pooled, so an address is reused by another geom once the first one is freed;
// bGathered says whether Set belongs to the geom that holds the address now.
struct SGeomLightsSDL {
    const ZGeomDrawEntry *pGeomDraw;
    bool bGathered;
    SLightSetSDL Set;
};

struct SPrettyEnvironmentSDL {
    float vNormalX[4];
    float vNormalY[4];
    float vNormalZ[4];
    float vBase[4];
};

struct SPrettyCountsSDL {
    uint32 lNrOmni;
    uint32 lNrSpot;
    uint32 lNrSquare;
    uint32 lPad;
};

struct SPrettyOmniSDL {
    float vPosition[3];
    float fRangeOffset;
    float vColor[3];
    float fRangeScale;
};

struct SPrettySpotSDL {
    float vPosition[3];
    uint32 lPad0;
    float vAxis[3];
    uint32 lPad1;
    float vColor[3];
    uint32 lPad2;
    float fRangeScale;
    float fRangeOffset;
    float fConeScale;
    float fConeOffset;
};

struct SPrettySquareSDL {
    float vSide[3];
    float fRangeOffset;
    float vUp[3];
    float fRangeScale;
    float vAxis[3];
    float fHotOffset;
    float vPosition[3];
    float fHotScale;
    float vColor[3];
    uint32 lPad;
};

static SGeomLightsSDL *s_pGeomLights;
static uint32 s_lGeomLightsCapacity;
static uint32 s_lGeomLightsCount;
static uint32 s_lGeomLightsGeneration;

static float Clamp01(float fValue)
{
    return fValue < 0.0f ? 0.0f : (fValue > 1.0f ? 1.0f : fValue);
}

static float Smoothstep(float fValue)
{
    return fValue * fValue * (3.0f - 2.0f * fValue);
}

static float Luminance(const float *pColor)
{
    return (pColor[0] * LIGHT_LUMINANCE_RED + pColor[1] * LIGHT_LUMINANCE_GREEN + pColor[2] * LIGHT_LUMINANCE_BLUE) * LIGHT_LUMINANCE_SCALE;
}

static void ToObjectPoint(float *pOut, const float *pPoint, const ZMatrix *pObjectToRoot)
{
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pPoint[c] - pObjectToRoot->p0[c];
    vmtmul(pOut, Delta, pObjectToRoot->m0[0]);
}

static SGeomLightsSDL *GeomLightsSlot(const ZGeomDrawEntry *pGeomDraw)
{
    return PtrTableSlotSDL(s_pGeomLights, s_lGeomLightsCapacity, &SGeomLightsSDL::pGeomDraw, pGeomDraw);
}

void LightsCacheClear()
{
    if (s_pGeomLights)
        SDL_memset(s_pGeomLights, 0, s_lGeomLightsCapacity * sizeof(SGeomLightsSDL));
    s_lGeomLightsCount = 0;
    s_lGeomLightsGeneration = MeshCacheGeneration();
}

const SLightSetSDL *LightsForGeom(const ZGeomDrawEntry *pGeomDraw)
{
    if (!s_lGeomLightsCapacity || s_lGeomLightsGeneration != MeshCacheGeneration())
        return 0;
    SGeomLightsSDL *pSlot = GeomLightsSlot(pGeomDraw);
    return pSlot->pGeomDraw && pSlot->bGathered ? &pSlot->Set : 0;
}

void LightsForgetGeom(const ZGeomDrawEntry *pGeomDraw)
{
    if (!s_lGeomLightsCapacity || s_lGeomLightsGeneration != MeshCacheGeneration())
        return;
    SGeomLightsSDL *pSlot = GeomLightsSlot(pGeomDraw);
    if (!pSlot->pGeomDraw)
        return;
    pSlot->bGathered = false;
    SDL_zero(pSlot->Set);
}

SLightSetSDL *LightsStoreForGeom(const ZGeomDrawEntry *pGeomDraw)
{
    if (s_lGeomLightsGeneration != MeshCacheGeneration())
        LightsCacheClear();
    if (!PtrTableReserveSDL(&s_pGeomLights, &s_lGeomLightsCapacity, s_lGeomLightsCount, LIGHTS_CACHE_INITIAL, &SGeomLightsSDL::pGeomDraw))
        return 0;
    SGeomLightsSDL *pSlot = GeomLightsSlot(pGeomDraw);
    if (!pSlot->pGeomDraw) {
        pSlot->pGeomDraw = pGeomDraw;
        s_lGeomLightsCount++;
    }
    pSlot->bGathered = true;
    return &pSlot->Set;
}

static void ReadLight(SLightSDL *pOut, const SPrimLight *pLight, const ZMatrix *pLightToRoot)
{
    SDL_zerop(pOut);
    pOut->lType = pLight->lLightType;
    v3copy(pOut->vPosition, pLightToRoot->p0);
    v3copy(pOut->vAxis, pLightToRoot->m0[0]);
    v3copy(pOut->vSide, pLightToRoot->m0[2]);
    uint32 lColor = pLight->lDiffuseColor;
    for (uint32 c = 0; c != 3; c++)
        pOut->vDiffuse[c] = static_cast<float>((lColor >> (16 - c * 8)) & 0xff);
    pOut->fMultiplier = pLight->fMultiplier;
    switch (pLight->lLightType) {
    case LIGHT_POINT: {
        const SPrimLightOmniPS2 *pPoint = static_cast<const SPrimLightOmniPS2 *>(pLight);
        pOut->fRangeOffset = pPoint->fLightConst1;
        pOut->fRangeScale = -pPoint->fInverseFarMinusNear;
        for (uint32 c = 0; c != 3; c++)
            pOut->vColor[c] = pPoint->vTransferColor[c];
        break;
    }
    case LIGHT_CONE: {
        const SPrimLightSpotPS2 *pCone = static_cast<const SPrimLightSpotPS2 *>(pLight);
        pOut->fRangeOffset = pCone->fLightConst1;
        pOut->fRangeScale = -pCone->fScale;
        pOut->fCosFallOff = pCone->fCosFallOff;
        pOut->fConeScale = pCone->fLightConst2;
        pOut->lTransferColorAndFallOff = pCone->lTransferColorAndFallOff;
        break;
    }
    case LIGHT_SQUARE: {
        const SPrimLightSpotSquarePS2 *pSquare = static_cast<const SPrimLightSpotSquarePS2 *>(pLight);
        pOut->fRangeOffset = pSquare->fLightConst1;
        pOut->fRangeScale = -pSquare->fScale;
        pOut->fFallOff = pSquare->fFallOff;
        pOut->fHotSpot = pSquare->fHotSpot;
        pOut->fAspect = pSquare->fAspect;
        for (uint32 c = 0; c != 3; c++)
            pOut->vColor[c] = pSquare->vColor[c];
        break;
    }
    default:
        break;
    }
}

void LightsGather(ZOldDrawBase *pDraw, ZGeomDrawEntry *pGeomDraw, SLightSetSDL *pSet)
{
    uint32 lVersion = pSet->lVersion;
    SDL_zerop(pSet);
    pSet->lVersion = lVersion + 1;
    CListUser *pListUser = g_pEngineData->GetListUser();
    ZBaseGeom *pBaseGeom = pGeomDraw->m_pBaseGeom;
    uint32 lNrLights = 0;
    ZBaseGeom **pLights = 0;
    if (pListUser) {
        ZGeomDrawEntry *pOwner = pGeomDraw->Owner();
        uint32 lListId = pOwner ? pOwner->m_pBaseGeom->m_uListID : pBaseGeom->m_uListID;
        pLights = reinterpret_cast<ZBaseGeom **>(pListUser->UnfoldList(&lNrLights, lListId));
    }
    for (uint32 b = 0; b != lNrLights && pSet->lNrLights != LIGHTS_MAX; b++) {
        ZBaseGeom *pLightBase = pLights[b];
        if ((pLightBase->m_lControl & LIGHT_CONTROL_SKIP) || !pLightBase->m_lDrawId)
            continue;
        const SPrimLight *pLight = static_cast<const SPrimLight *>(ResolvePrim(pLightBase->GetPrimHandle()));
        if (!pLight || (LightsPcEnvironment() ? (pLight->fMultiplier == 0.0f) : (pLight->fMultiplier <= 0.0f)) || !(pLight->lDiffuseColor & LIGHT_COLOR_MASK))
            continue;
        ZLightDrawEntry *pLightDraw = static_cast<ZLightDrawEntry *>(pDraw->GetDrawEntry(pLightBase->m_lDrawId));
        ReadLight(&pSet->Lights[pSet->lNrLights++], pLight, &pLightDraw->m_RootMatrix);
    }
    LightsEnvironment(pGeomDraw, pSet);
}

void LightsEnvironment(ZGeomDrawEntry *pGeomDraw, SLightSetSDL *pSet)
{
    pSet->bEnvironment = false;
    ZLightDrawEntry *pEnvironment = pGeomDraw->Environment();
    if (!pEnvironment || !pEnvironment->m_pBaseGeom)
        return;
    if (static_cast<int32>(pEnvironment->m_pBaseGeom->GetPrimHandle()) <= 0)
        return;
    const SPrimLightEnvironmentPS2 *pEnvLight = static_cast<const SPrimLightEnvironmentPS2 *>(ResolvePrim(pEnvironment->m_pBaseGeom->GetPrimHandle()));
    if (!pEnvLight)
        return;
    pSet->bEnvironment = true;
    pSet->bDirectional = pEnvLight->bIsDirectional;
    v3copy(pSet->vEnvDirection, pEnvironment->m_RootMatrix.m0[0]);
    const bool bPcSun = pSet->bDirectional && LightsPcEnvironment();
    for (uint32 c = 0; c != 3; c++) {
        pSet->vEnvDirectionColor[c] = pEnvLight->vDirectionColor[c] * pEnvLight->fMultiplier;
        pSet->vEnvAmbientColor[c] = pEnvLight->vAmbientColor[c] * pEnvLight->fMultiplier;
        // Every user of the set blends a directional environment from the
        // back colour to the direction colour, ambient + (direct - ambient)
        // N.L, as the PS2's lighting programs do. The PC adds the whole
        // front colour on top of the back colour, back + front N.L
        // (LightsPcEnvironment): the same blend with the back colour added
        // to the direction colour.
        if (bPcSun)
            pSet->vEnvDirectionColor[c] += pSet->vEnvAmbientColor[c];
    }
}

bool LightsBoneSet(ZGeomDrawEntry *pGeomDraw, SLightSetSDL *pSet)
{
    // OPENBLOOD_PC_RIGID_STATIC_LIGHTS=1 keeps the static streams for rigid
    // meshes, for comparisons.
    static int s_iStatic = -1;
    if (s_iStatic < 0) {
        const char *pszValue = SDL_getenv("OPENBLOOD_PC_RIGID_STATIC_LIGHTS");
        s_iStatic = pszValue && SDL_atoi(pszValue) ? 1 : 0;
    }
    if (s_iStatic || !PcDataActive())
        return false;
    // As the bone draw's owned strips: an owner's bone lights, else the
    // geom's own when it has bones (rigid parts).
    ZGeomDrawEntry *pLightOwner = pGeomDraw->Owner();
    if (!pLightOwner || !pLightOwner->Bones())
        pLightOwner = pGeomDraw;
    if (!pLightOwner->Bones() || !pLightOwner->m_lNumAllocatedBones || !pLightOwner->m_pBoneData)
        return false;
    const SLightInfo *pLights = pLightOwner->DirectLights();
    if (pLights->aLights[0].lUpdateMarker == BONE_LIGHTS_NEED_UPDATE)
        return false;
    SDL_zerop(pSet);
    for (uint32 k = 0; k != BONE_DIRECT_LIGHT_COUNT; k++) {
        const SBoneDirectionalLight &Light = pLights->aLights[k];
        SLightSDL *pOut = &pSet->Lights[pSet->lNrLights++];
        pOut->lType = LIGHT_DIRECTIONAL;
        v3copy(pOut->vAxis, Light.vDirection);
        v3copy(pOut->vColor, Light.vColor);
    }
    v3copy(pSet->vAmbient, pLights->vAmbient);
    return true;
}

bool LightsPcEnvironment()
{
    // OPENBLOOD_PS2_ENVIRONMENT=1 keeps the PS2's blend, for comparisons.
    static int s_iPs2Environment = -1;
    if (s_iPs2Environment < 0) {
        const char *pszValue = SDL_getenv("OPENBLOOD_PS2_ENVIRONMENT");
        s_iPs2Environment = pszValue && SDL_atoi(pszValue) ? 1 : 0;
    }
    return !s_iPs2Environment && PcDataActive() && PcLightingActive();
}

static uint8 PackedAxisByte(float fValue)
{
    float fByte = (fValue + 1.0f) * LIGHT_AXIS_BIAS;
    fByte = fByte < 0.0f ? 0.0f : (fByte > LIGHT_BYTE_MAX ? LIGHT_BYTE_MAX : fByte);
    return static_cast<uint8>(fByte);
}

static void PackedAxis(float *pOut, const float *pRootAxis, const ZMatrix *pObjectToRoot)
{
    float Axis[3];
    for (uint32 c = 0; c != 3; c++)
        Axis[c] = (static_cast<float>(PackedAxisByte(pRootAxis[c])) - LIGHT_AXIS_BIAS) * LIGHT_AXIS_SCALE;
    vmtmul(pOut, Axis, pObjectToRoot->m0[0]);
    RenderNormalize3(pOut);
}

static void SquareFrustum(SStaticLightSDL *pOut, const SLightSDL *pLight)
{
    float fTanFallOff = SDL_tanf(pLight->fFallOff);
    pOut->fTanSide = fTanFallOff * SDL_sqrtf(pLight->fAspect);
    pOut->fTanUp = pOut->fTanSide / pLight->fAspect;
    pOut->fHotScale = 1.0f / (1.0f - SDL_tanf(pLight->fHotSpot) / fTanFallOff);
    RenderCross3(pOut->vUp, pOut->vAxis, pOut->vSide);
    RenderNormalize3(pOut->vUp);
}

static void StaticSquare(SStaticLightSDL *pOut, const SLightSDL *pLight, const ZMatrix *pObjectToRoot)
{
    PackedAxis(pOut->vAxis, pLight->vAxis, pObjectToRoot);
    PackedAxis(pOut->vSide, pLight->vSide, pObjectToRoot);
    SquareFrustum(pOut, pLight);
    const int32 lMin = LightsPcEnvironment() ? -255 : 0;
    for (uint32 c = 0; c != 3; c++) {
        int32 lValue = static_cast<int32>(pLight->vColor[c] * pLight->fMultiplier);
        pOut->vColor[c] = static_cast<float>(lValue < lMin ? lMin : (lValue > 255 ? 255 : lValue));
    }
}

static void StaticCone(SStaticLightSDL *pOut, const SLightSDL *pLight, const ZMatrix *pObjectToRoot)
{
    PackedAxis(pOut->vAxis, pLight->vAxis, pObjectToRoot);
    int8 lFallOff = static_cast<int8>(pLight->lTransferColorAndFallOff >> 24);
    pOut->fCosFallOff = (static_cast<float>(lFallOff) + LIGHT_AXIS_BIAS) * LIGHT_FALLOFF_SCALE;
    pOut->fConeScale = pLight->fConeScale;
    const int32 lMin = LightsPcEnvironment() ? -255 : 0;
    for (uint32 c = 0; c != 3; c++) {
        int32 lHalf = static_cast<int32>((pLight->lTransferColorAndFallOff >> (c * 8)) & 0xff);
        int32 lValue = static_cast<int32>(static_cast<float>(lHalf) * pLight->fMultiplier);
        pOut->vColor[c] = static_cast<float>(lValue < lMin ? lMin : (lValue > 255 ? 255 : lValue));
    }
}

void LightsStaticSetup(const SLightSetSDL *pSet, const ZMatrix *pObjectToRoot, SStaticLightingSDL *pOut)
{
    SDL_zerop(pOut);
    pOut->bDirectional = pSet->bDirectional;
    vmtmul(pOut->vEnvDirection, pSet->vEnvDirection, pObjectToRoot->m0[0]);
    v3copy(pOut->vEnvDirectionColor, pSet->vEnvDirectionColor);
    v3copy(pOut->vEnvAmbientColor, pSet->vEnvAmbientColor);
    v3copy(pOut->vAmbient, pSet->vAmbient);
    for (uint32 i = 0; i != pSet->lNrLights; i++) {
        const SLightSDL *pLight = &pSet->Lights[i];
        if (pLight->lType == LIGHT_DIRECTIONAL) {
            SStaticLightSDL *pStatic = &pOut->Lights[pOut->lNrLights++];
            pStatic->lType = LIGHT_DIRECTIONAL;
            vmtmul(pStatic->vAxis, pLight->vAxis, pObjectToRoot->m0[0]);
            RenderNormalize3(pStatic->vAxis);
            v3copy(pStatic->vColor, pLight->vColor);
            continue;
        }
        if (pLight->lType != LIGHT_POINT && pLight->lType != LIGHT_CONE && pLight->lType != LIGHT_SQUARE)
            continue;
        SStaticLightSDL *pStatic = &pOut->Lights[pOut->lNrLights++];
        pStatic->lType = pLight->lType;
        ToObjectPoint(pStatic->vPosition, pLight->vPosition, pObjectToRoot);
        pStatic->fRangeOffset = pLight->fRangeOffset;
        pStatic->fRangeScale = pLight->fRangeScale;
        if (pLight->lType == LIGHT_CONE) {
            StaticCone(pStatic, pLight, pObjectToRoot);
        } else if (pLight->lType == LIGHT_SQUARE) {
            StaticSquare(pStatic, pLight, pObjectToRoot);
        } else {
            for (uint32 c = 0; c != 3; c++)
                pStatic->vColor[c] = pLight->vColor[c] * pLight->fMultiplier;
        }
    }
}

static float LightFactor(const SStaticLightSDL *pLight, const float *pPosition, const float *pNormal, float *pToLight)
{
    if (pLight->lType == LIGHT_DIRECTIONAL) {
        v3copy(pToLight, pLight->vAxis);
        float fFacing = RenderDot3(pNormal, pToLight);
        return fFacing > 0.0f ? fFacing : 0.0f;
    }
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pLight->vPosition[c] - pPosition[c];
    float fDistance = SDL_sqrtf(RenderDot3(Delta, Delta));
    if (!(fDistance > 0.0f))
        return 0.0f;
    for (uint32 c = 0; c != 3; c++)
        pToLight[c] = Delta[c] / fDistance;
    float fFactor = Clamp01(pLight->fRangeOffset + pLight->fRangeScale * fDistance);
    float fFacing = RenderDot3(pNormal, pToLight);
    fFactor *= fFacing > 0.0f ? fFacing : 0.0f;
    if (pLight->lType == LIGHT_CONE)
        fFactor *= Smoothstep(Clamp01((-RenderDot3(pLight->vAxis, pToLight) - pLight->fCosFallOff) * pLight->fConeScale));
    if (pLight->lType == LIGHT_SQUARE) {
        float fDepth = -RenderDot3(pLight->vAxis, pToLight);
        if (!(fDepth > 0.0f))
            return 0.0f;
        float fSide = SDL_fabsf(RenderDot3(pLight->vSide, pToLight) / fDepth) / pLight->fTanSide;
        float fUp = SDL_fabsf(RenderDot3(pLight->vUp, pToLight) / fDepth) / pLight->fTanUp;
        fFactor *= Smoothstep(Clamp01((1.0f - fSide) * pLight->fHotScale)) * Smoothstep(Clamp01((1.0f - fUp) * pLight->fHotScale));
    }
    return fFactor;
}

void LightsStaticVertex(const SStaticLightingSDL *pLighting, const float *pPosition, const float *pNormal, uint8 *pColor)
{
    float fFacing = RenderDot3(pLighting->vEnvDirection, pNormal);
    float Color[3];
    for (uint32 c = 0; c != 3; c++) {
        float fDirect = pLighting->vEnvDirectionColor[c];
        float fAmbient = pLighting->vEnvAmbientColor[c];
        if (pLighting->bDirectional)
            Color[c] = fAmbient + (fDirect - fAmbient) * (fFacing < 0.0f ? -fFacing : 0.0f);
        else
            Color[c] = (fDirect + fAmbient) * 0.5f + (fAmbient - fDirect) * 0.5f * fFacing;
    }
    if (!pLighting->bDirectional && LightsPcEnvironment()) {
        // The PC streams a hemisphere environment (light type 3) as a light
        // along V = normalize(N + (-A - N) s), s = max(N.-A, 0), whose colour
        // it weights by V.N (FUN_0047ef40, the type-3 case at PC 0x47f69b: the colour stream
        // gets colour x V.N, the direction stream V x luminance; the final
        // loop divides the colour by D.N, which the shader's saturate(D.N)
        // undoes). A surface without a normal map is lit by that, so a lawn
        // under a high sun gets the colour times V.N (0.84 at M04's start)
        // where the PS2's lighting programs take the whole colour.
        float N[3], A[3];
        for (uint32 c = 0; c != 3; c++) {
            N[c] = pNormal[c];
            A[c] = pLighting->vEnvDirection[c];
        }
        RenderNormalize3(N);
        RenderNormalize3(A);
        float fSun = -RenderDot3(A, N);
        fSun = fSun > 0.0f ? fSun : 0.0f;
        float Bent[3];
        for (uint32 c = 0; c != 3; c++)
            Bent[c] = N[c] + (-A[c] - N[c]) * fSun;
        float fLength = SDL_sqrtf(RenderDot3(Bent, Bent));
        float fWeight = fLength > 0.0f ? RenderDot3(Bent, N) / fLength : 1.0f;
        fWeight = fWeight > 0.0f ? fWeight : 0.0f;
        for (uint32 c = 0; c != 3; c++)
            Color[c] *= fWeight;
    }
    for (uint32 c = 0; c != 3; c++)
        Color[c] += pLighting->vAmbient[c];
    for (uint32 i = 0; i != pLighting->lNrLights; i++) {
        const SStaticLightSDL *pLight = &pLighting->Lights[i];
        float ToLight[3];
        float fFactor = LightFactor(pLight, pPosition, pNormal, ToLight);
        for (uint32 c = 0; c != 3; c++)
            Color[c] += pLight->vColor[c] * fFactor;
    }
    for (uint32 c = 0; c != 3; c++) {
        float fValue = Color[c] < LIGHT_BYTE_MAX ? Color[c] : LIGHT_BYTE_MAX;
        pColor[c] = static_cast<uint8>(fValue > 0.0f ? static_cast<int32>(fValue) : 0);
    }
}

// The PC weighs the directions by (r + g + b) / 3.
static float PcLuminance(const float *pColor)
{
    return (pColor[0] + pColor[1] + pColor[2]) * (1.0f / 3.0f);
}

void LightsStaticVertexSplit(const SStaticLightingSDL *pLighting, const float *pPosition, const float *pNormal, float *pAmbient,
    float *pDirection, float *pColor)
{
    float fFacing = RenderDot3(pLighting->vEnvDirection, pNormal);
    float fSun = fFacing < 0.0f ? -fFacing : 0.0f;
    float Sun[3];
    for (uint32 c = 0; c != 3; c++)
        pDirection[c] = 0.0f;
    if (pLighting->bDirectional) {
        // A directional environment is the ambient plus a sun from
        // -vEnvDirection: the sun is a light, so the bump shades it. The
        // split keeps the lit strips' sum so that converted surfaces match
        // their plain neighbours; with LightsPcEnvironment both are the PC's
        // back + front N.L (LightsEnvironment adds the back colour to the
        // direction colour), without it the PS2's blend.
        for (uint32 c = 0; c != 3; c++) {
            float fDirect = pLighting->vEnvDirectionColor[c];
            float fAmbient = pLighting->vEnvAmbientColor[c];
            float fBrighter = fDirect > fAmbient ? fDirect - fAmbient : 0.0f;
            pAmbient[c] = fAmbient + (fDirect - fAmbient - fBrighter) * fSun;
            Sun[c] = fBrighter;
            pColor[c] = Sun[c] * fSun;
        }
        if (fSun > 0.0f) {
            float fWeight = PcLuminance(Sun) * fSun;
            for (uint32 c = 0; c != 3; c++)
                pDirection[c] = -pLighting->vEnvDirection[c] * fWeight;
        }
    } else {
        // The hemisphere environment (light type 3), as the PC streams it: its
        // colour back + (front - back) (0.5 + 0.5 N.-A) is a light along
        // V = normalize(N + (-A - N) s), s = max(N.-A, 0), not an ambient,
        // so the bump shades it.
        float Bent[3];
        for (uint32 c = 0; c != 3; c++) {
            float fDirect = pLighting->vEnvDirectionColor[c];
            float fAmbient = pLighting->vEnvAmbientColor[c];
            pAmbient[c] = 0.0f;
            pColor[c] = (fDirect + fAmbient) * 0.5f + (fAmbient - fDirect) * 0.5f * fFacing;
            Bent[c] = pNormal[c] + (-pLighting->vEnvDirection[c] - pNormal[c]) * fSun;
        }
        RenderNormalize3(Bent);
        float fWeight = PcLuminance(pColor);
        for (uint32 c = 0; c != 3; c++)
            pDirection[c] = Bent[c] * fWeight;
        // The PC adds the colour times V.N to its colour stream (FUN_0047ef40),
        // so with the division by D.N below and the shader's saturate(D.N) a
        // surface lit by the hemisphere alone gets colour x V.N.
        if (LightsPcEnvironment()) {
            float fNormalLength = SDL_sqrtf(RenderDot3(pNormal, pNormal));
            float fCos = fNormalLength > 0.0f ? RenderDot3(Bent, pNormal) / fNormalLength : 1.0f;
            fCos = fCos > 0.0f ? fCos : 0.0f;
            for (uint32 c = 0; c != 3; c++)
                pColor[c] *= fCos;
        }
    }
    for (uint32 c = 0; c != 3; c++)
        pAmbient[c] += pLighting->vAmbient[c];
    for (uint32 i = 0; i != pLighting->lNrLights; i++) {
        const SStaticLightSDL *pLight = &pLighting->Lights[i];
        float ToLight[3];
        float fFactor = LightFactor(pLight, pPosition, pNormal, ToLight);
        if (!(fFactor > 0.0f))
            continue;
        float fWeight = PcLuminance(pLight->vColor) * fFactor;
        if (fWeight < 0.0f) {
            // PC dark light (negative multiplier, e.g. M09 Spot_Shadow):
            // subtracts light without pulling the dominant light direction.
            for (uint32 c = 0; c != 3; c++) {
                float fDelta = pLight->vColor[c] * fFactor;
                pColor[c] += fDelta;
                if (pColor[c] < 0.0f) {
                    pAmbient[c] += pColor[c];
                    pColor[c] = 0.0f;
                }
            }
            continue;
        }
        for (uint32 c = 0; c != 3; c++) {
            pColor[c] += pLight->vColor[c] * fFactor;
            pDirection[c] += ToLight[c] * fWeight;
        }
    }
    float fLength = SDL_sqrtf(RenderDot3(pDirection, pDirection));
    if (!(fLength > 0.0f)) {
        // No light: the PC writes a zero direction; the normal keeps N.L
        // defined and the colour is 0 anyway.
        v3copy(pDirection, pNormal);
        RenderNormalize3(pDirection);
        return;
    }
    for (uint32 c = 0; c != 3; c++)
        pDirection[c] /= fLength;
    float fNormalLength = SDL_sqrtf(RenderDot3(pNormal, pNormal));
    float fCos = fNormalLength > 0.0f ? RenderDot3(pNormal, pDirection) / fNormalLength : 1.0f;
    float fScale = fCos > 0.0f ? 1.0f / fCos : 0.0f;
    if (fScale > LIGHT_SPLIT_MAX_SCALE)
        fScale = LIGHT_SPLIT_MAX_SCALE;
    for (uint32 c = 0; c != 3; c++)
        pColor[c] *= fScale;
}

void LightsDot3Setup(const SLightSetSDL *pSet, const ZMatrix *pObjectToRoot, SDot3LightingSDL *pOut)
{
    SDL_zerop(pOut);
    pOut->bEnvironment = pSet->bEnvironment;
    pOut->bDirectional = pSet->bDirectional;
    vmtmul(pOut->vEnvDirection, pSet->vEnvDirection, pObjectToRoot->m0[0]);
    vneg(pOut->vEnvDirection);
    for (uint32 c = 0; c != 3; c++) {
        pOut->vEnvColor1[c] = pSet->vEnvAmbientColor[c] * LIGHT_ENV_SCALE;
        pOut->vEnvColor2[c] = pSet->vEnvDirectionColor[c] * LIGHT_ENV_SCALE;
    }
    for (uint32 i = 0; i != pSet->lNrLights; i++) {
        const SLightSDL *pLight = &pSet->Lights[i];
        if (pLight->lType != LIGHT_POINT && pLight->lType != LIGHT_CONE && pLight->lType != LIGHT_SQUARE)
            continue;
        SDot3Light *pDot3 = &pOut->Lights[pOut->lNrLights];
        ToObjectPoint(pDot3->position, pLight->vPosition, pObjectToRoot);
        pDot3->rangeOffset = pLight->fRangeOffset;
        pDot3->rangeScale = pLight->fRangeScale;
        float fScale = pLight->fMultiplier * LIGHT_DOT3_COLOR_SCALE;
        for (uint32 c = 0; c != 3; c++)
            pDot3->color[c] = pLight->vDiffuse[c] * fScale;
        pDot3->luminance = Luminance(pDot3->color);
        pDot3->shape = DOT3_OMNI;
        if (pLight->lType == LIGHT_CONE) {
            pDot3->shape = DOT3_CIRCULAR_SPOT;
            vmtmul(pDot3->axis, pLight->vAxis, pObjectToRoot->m0[0]);
            RenderNormalize3(pDot3->axis);
            pDot3->coneScale = pLight->fConeScale;
            pDot3->coneOffset = -pLight->fCosFallOff * pLight->fConeScale;
        }
        if (pLight->lType == LIGHT_SQUARE) {
            pDot3->shape = DOT3_SQUARE_SPOT;
            SStaticLightSDL Frustum;
            vmtmul(Frustum.vAxis, pLight->vAxis, pObjectToRoot->m0[0]);
            vmtmul(Frustum.vSide, pLight->vSide, pObjectToRoot->m0[0]);
            RenderNormalize3(Frustum.vAxis);
            RenderNormalize3(Frustum.vSide);
            SquareFrustum(&Frustum, pLight);
            for (uint32 c = 0; c != 3; c++) {
                uint32 lRow = (2 - c) * 3;
                pDot3->projection[lRow] = Frustum.vSide[c] * (Frustum.fHotScale / Frustum.fTanSide);
                pDot3->projection[lRow + 1] = Frustum.vUp[c] * (Frustum.fHotScale / Frustum.fTanUp);
                pDot3->projection[lRow + 2] = Frustum.vAxis[c];
            }
            pDot3->coneOffset = -Frustum.fHotScale;
        }
        pOut->lNrLights++;
    }
}

void LightsDot3Vertex(const SDot3LightingSDL *pLighting, const float *pPosition, const float *pNormal, float *pDirection, float *pColor)
{
    SetDot3Environment(pLighting->bDirectional, pLighting->vEnvDirection, pLighting->vEnvColor1, pLighting->vEnvColor2, pNormal, pDirection, pColor);
    for (uint32 i = 0; i < pLighting->lNrLights; i++)
        AddDot3Light(pLighting->Lights[i], pPosition, pNormal, pDirection, pColor);
}

void LightsPrettyBuffer(ZOldDrawBase *pDraw, ZGeomDrawEntry *pGeomDraw, ZBaseGeom **pLights, uint32 lNrLights, const float *vAmbientColor,
    const float *vDirectionColor, const float *vDirection)
{
    if (lNrLights > LIGHTS_PRETTY_MAX)
        lNrLights = LIGHTS_PRETTY_MAX;
    uint8 *pBuffer = reinterpret_cast<uint8 *>(pGeomDraw->HQLights());
    const ZMatrix *pRoot = &pGeomDraw->m_RootMatrix;
    SPrettyEnvironmentSDL *pEnvironment = reinterpret_cast<SPrettyEnvironmentSDL *>(pBuffer);
    float vEnviAdd[3];
    float vEnviSub[3];
    for (uint32 c = 0; c != 3; c++) {
        vEnviAdd[c] = (vDirectionColor[2 - c] + vAmbientColor[2 - c]) * 0.5f;
        vEnviSub[c] = (vDirectionColor[2 - c] - vAmbientColor[2 - c]) * 0.5f;
    }
    float v0[3];
    vmtmul(v0, vDirection, pRoot->m0[0]);
    for (uint32 c = 0; c != 3; c++) {
        float fX = vEnviSub[c] * v0[0];
        float fY = vEnviSub[c] * v0[1];
        pEnvironment->vNormalX[c] = fX + fX;
        pEnvironment->vNormalY[c] = fY + fY;
        pEnvironment->vNormalZ[c] = vEnviSub[c] * v0[2];
        pEnvironment->vBase[c] = vEnviAdd[c] - (fX + fY);
    }
    SPrettyCountsSDL *pCounts = reinterpret_cast<SPrettyCountsSDL *>(pBuffer + sizeof(SPrettyEnvironmentSDL));
    SDL_zerop(pCounts);
    uint8 *pWrite = pBuffer + sizeof(SPrettyEnvironmentSDL) + sizeof(SPrettyCountsSDL);
    for (uint32 b = 0; b < lNrLights; b++) {
        ZBaseGeom *pLightBase = pLights[b];
        if (!pLightBase || !pLightBase->m_lDrawId)
            continue;
        const SPrimLightOmniPS2 *pLight = static_cast<const SPrimLightOmniPS2 *>(static_cast<const void *>(ResolvePrim(pLightBase->GetPrimHandle())));
        if (pLight->lLightType != LIGHT_POINT)
            continue;
        const ZLightDrawEntry *pLightDraw = static_cast<const ZLightDrawEntry *>(pDraw->GetDrawEntry(pLightBase->m_lDrawId));
        SPrettyOmniSDL *pOmni = reinterpret_cast<SPrettyOmniSDL *>(pWrite);
        ToObjectPoint(pOmni->vPosition, pLightDraw->m_RootMatrix.p0, pRoot);
        pOmni->fRangeOffset = pLight->fLightConst1;
        for (uint32 c = 0; c != 3; c++)
            pOmni->vColor[c] = pLight->vTransferColor[2 - c] * pLight->fMultiplier;
        pOmni->fRangeScale = -pLight->fInverseFarMinusNear;
        pWrite += sizeof(SPrettyOmniSDL);
        pCounts->lNrOmni++;
        pLights[b--] = pLights[--lNrLights];
    }
    for (uint32 b = 0; b < lNrLights; b++) {
        ZBaseGeom *pLightBase = pLights[b];
        if (!pLightBase || !pLightBase->m_lDrawId)
            continue;
        const SPrimLightSpotPS2 *pLight = static_cast<const SPrimLightSpotPS2 *>(static_cast<const void *>(ResolvePrim(pLightBase->GetPrimHandle())));
        if (pLight->lLightType != LIGHT_CONE)
            continue;
        const ZLightDrawEntry *pLightDraw = static_cast<const ZLightDrawEntry *>(pDraw->GetDrawEntry(pLightBase->m_lDrawId));
        SPrettySpotSDL *pSpot = reinterpret_cast<SPrettySpotSDL *>(pWrite);
        SDL_zerop(pSpot);
        ToObjectPoint(pSpot->vPosition, pLightDraw->m_RootMatrix.p0, pRoot);
        vmtmul(pSpot->vAxis, pLightDraw->m_RootMatrix.m0[0], pRoot->m0[0]);
        uint32 lColor = pLight->lTransferColorAndFallOff & LIGHT_COLOR_MASK;
        for (uint32 c = 0; c != 3; c++)
            pSpot->vColor[c] = static_cast<float>((lColor >> (16 - c * 8)) & 0xff) * pLight->fMultiplier;
        float fRange = pLight->fCosFallOff - pLight->fCosHotSpot;
        pSpot->fRangeScale = -pLight->fScale;
        pSpot->fRangeOffset = pLight->fLightConst1;
        pSpot->fConeScale = -1.0f / fRange;
        pSpot->fConeOffset = pLight->fCosFallOff / fRange;
        pWrite += sizeof(SPrettySpotSDL);
        pCounts->lNrSpot++;
        pLights[b--] = pLights[--lNrLights];
    }
    for (uint32 b = 0; b < lNrLights; b++) {
        ZBaseGeom *pLightBase = pLights[b];
        if (!pLightBase || !pLightBase->m_lDrawId)
            continue;
        const SPrimLightSpotSquarePS2 *pLight = static_cast<const SPrimLightSpotSquarePS2 *>(static_cast<const void *>(ResolvePrim(pLightBase->GetPrimHandle())));
        if (pLight->lLightType != LIGHT_SQUARE)
            continue;
        const ZLightDrawEntry *pLightDraw = static_cast<const ZLightDrawEntry *>(pDraw->GetDrawEntry(pLightBase->m_lDrawId));
        SPrettySquareSDL *pSquare = reinterpret_cast<SPrettySquareSDL *>(pWrite);
        SDL_zerop(pSquare);
        ToObjectPoint(pSquare->vPosition, pLightDraw->m_RootMatrix.p0, pRoot);
        vmtmul(pSquare->vSide, pLightDraw->m_RootMatrix.m0[2], pRoot->m0[0]);
        vmtmul(pSquare->vUp, pLightDraw->m_RootMatrix.m0[1], pRoot->m0[0]);
        vmtmul(pSquare->vAxis, pLightDraw->m_RootMatrix.m0[0], pRoot->m0[0]);
        float fTanFall = SDL_tanf(pLight->fFallOff);
        float fTanNewFallOff = fTanFall * SDL_sqrtf(pLight->fAspect);
        float fScaleX = 1.0f / fTanNewFallOff;
        float fScaleY = fScaleX * pLight->fAspect;
        float fHot = SDL_tanf(pLight->fHotSpot) / fTanFall;
        float fOuter = 1.0f - fHot;
        float *apAxes[3] = { pSquare->vSide, pSquare->vUp, pSquare->vAxis };
        for (uint32 a = 0; a != 3; a++) {
            apAxes[a][0] *= fScaleX;
            apAxes[a][1] *= fScaleY;
        }
        pSquare->fRangeOffset = pLight->fLightConst1;
        pSquare->fRangeScale = -pLight->fScale;
        pSquare->fHotOffset = -fHot / fOuter;
        pSquare->fHotScale = 1.0f / fOuter;
        for (uint32 c = 0; c != 3; c++)
            pSquare->vColor[c] = pLight->vColor[2 - c] * pLight->fMultiplier;
        pWrite += sizeof(SPrettySquareSDL);
        pCounts->lNrSquare++;
    }
}

static float PrettyNormal(float fNormal)
{
    float fPacked = PRETTY_NORMAL_BIAS + PRETTY_NORMAL_SCALE * fNormal;
    fPacked = fPacked > PRETTY_NORMAL_MAX ? PRETTY_NORMAL_MAX : fPacked;
    fPacked = fPacked < 0.0f ? 0.0f : fPacked;
    return (static_cast<float>(static_cast<int32>(fPacked)) - PRETTY_NORMAL_CENTER) / PRETTY_NORMAL_CENTER;
}

static float PrettyFactor(const float *pLightPosition, float fRangeOffset, float fRangeScale, const float *pPosition, const float *pNormal, float *pToLight)
{
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pLightPosition[c] - pPosition[c];
    float fDistance = SDL_sqrtf(RenderDot3(Delta, Delta));
    if (!(fDistance > 0.0f))
        return 0.0f;
    for (uint32 c = 0; c != 3; c++)
        pToLight[c] = Delta[c] / fDistance;
    float fFacing = RenderDot3(pNormal, pToLight);
    return Clamp01(fRangeOffset + fRangeScale * fDistance) * (fFacing > 0.0f ? fFacing : 0.0f);
}

void LightsPrettyVertex(const uint32 *pBuffer, const float *pPosition, const float *pNormal63, float *pColor)
{
    const uint8 *pRead = reinterpret_cast<const uint8 *>(pBuffer);
    const SPrettyEnvironmentSDL *pEnvironment = reinterpret_cast<const SPrettyEnvironmentSDL *>(pRead);
    const SPrettyCountsSDL *pCounts = reinterpret_cast<const SPrettyCountsSDL *>(pRead + sizeof(SPrettyEnvironmentSDL));
    pRead += sizeof(SPrettyEnvironmentSDL) + sizeof(SPrettyCountsSDL);
    float Normal[3] = { PrettyNormal(pNormal63[0]), PrettyNormal(pNormal63[1]), pNormal63[2] * PRETTY_NORMAL_Z_SCALE };
    float Bgr[3];
    for (uint32 c = 0; c != 3; c++)
        Bgr[c] = pEnvironment->vBase[c] + pEnvironment->vNormalX[c] * (Normal[0] + 1.0f) * 0.5f + pEnvironment->vNormalY[c] * (Normal[1] + 1.0f) * 0.5f +
            pEnvironment->vNormalZ[c] * Normal[2];
    for (uint32 i = 0; i != pCounts->lNrOmni; i++) {
        const SPrettyOmniSDL *pOmni = reinterpret_cast<const SPrettyOmniSDL *>(pRead);
        float ToLight[3];
        float fFactor = PrettyFactor(pOmni->vPosition, pOmni->fRangeOffset, pOmni->fRangeScale, pPosition, Normal, ToLight);
        for (uint32 c = 0; c != 3; c++)
            Bgr[c] += pOmni->vColor[c] * fFactor;
        pRead += sizeof(SPrettyOmniSDL);
    }
    for (uint32 i = 0; i != pCounts->lNrSpot; i++) {
        const SPrettySpotSDL *pSpot = reinterpret_cast<const SPrettySpotSDL *>(pRead);
        float ToLight[3];
        float fFactor = PrettyFactor(pSpot->vPosition, pSpot->fRangeOffset, pSpot->fRangeScale, pPosition, Normal, ToLight);
        fFactor *= Smoothstep(Clamp01(-RenderDot3(pSpot->vAxis, ToLight) * pSpot->fConeScale + pSpot->fConeOffset));
        for (uint32 c = 0; c != 3; c++)
            Bgr[c] += pSpot->vColor[c] * fFactor;
        pRead += sizeof(SPrettySpotSDL);
    }
    for (uint32 i = 0; i != pCounts->lNrSquare; i++) {
        const SPrettySquareSDL *pSquare = reinterpret_cast<const SPrettySquareSDL *>(pRead);
        float ToLight[3];
        float fFactor = PrettyFactor(pSquare->vPosition, pSquare->fRangeOffset, pSquare->fRangeScale, pPosition, Normal, ToLight);
        float Delta[3];
        for (uint32 c = 0; c != 3; c++)
            Delta[c] = pPosition[c] - pSquare->vPosition[c];
        float Projected[3];
        for (uint32 c = 0; c != 3; c++)
            Projected[c] = pSquare->vSide[c] * Delta[0] + pSquare->vUp[c] * Delta[1] + pSquare->vAxis[c] * Delta[2];
        float fSquare = 0.0f;
        if (Projected[2] > 0.0f) {
            float fSide = Clamp01((1.0f - SDL_fabsf(Projected[0] / Projected[2])) * pSquare->fHotScale);
            float fUp = Clamp01((1.0f - SDL_fabsf(Projected[1] / Projected[2])) * pSquare->fHotScale);
            fSquare = Smoothstep(fSide * fUp);
        }
        for (uint32 c = 0; c != 3; c++)
            Bgr[c] += pSquare->vColor[c] * fFactor * fSquare;
        pRead += sizeof(SPrettySquareSDL);
    }
    for (uint32 c = 0; c != 3; c++)
        pColor[c] = Bgr[2 - c];
}
