#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/watersdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/renderdllsdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/system/_sdl/pcdata/pcwater.h"
#include "engine/drawing/old/zdrawidlist.h"
#include "engine/system/sysinterface.h"
#include "engine/geomsbase/zstdobj.h"
#include "engine/system/_sdl/portoverride.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/watermanager.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/debug/_sdl/tracesdl.h"

enum {
    WATER_MAX_PATCHES = 256,
    WATER_MAX_SEGMENTS = 255,
    WATER_NR_WAVES = 4,
    WATER_DRAWMODE_PROJECTIVE = 0x1,
    WATER_DRAWMODE_REFRACTION = 0x2,
    WATER_MATERIAL = 0xb,
    WATER_GS_TEST = 0x50000,
    WATER_GS_ALPHA_SOURCE = 0xa,
    WATER_COLOR_MASK_RGB = 0x7,
    WATER_COLOR_MASK_RGBA = 0xf
};

static const float WATER_TWO_PI = 6.2831855f;
static const float WATER_GS_ONE = 128.0f;
static const float WATER_HALF = 0.5f;
static const float WATER_TEMP_SIZE = 512.0f;

struct SWaterWaveDescSDL {
    float vDirection[2];
    float fSpeed;
    float fLength;
    float fAmplitude;
};

struct SWaterPatchPrimSDL {
    SPrimHeaderStripWaterPatch Header;
    SWaterWaveDescSDL aWaves[WATER_NR_WAVES];
    uint32 lGroupID;
    float fFresnelMin;
    float fFresnelMax;
    float fReflectScale;
    float fRefractScale;
    uint8 aColor0[4];
    uint8 aColor1[4];
};

struct SWaterLinkSDL {
    const ZPrimInstDrawEntry *pKey;
    SWaterPatchInst *pPatch;
    // PC-data patches: the WaterSurface terms after the SPrimWaterPatch.
    const SPcWaterExtension *pPc;
};

typedef char check_water_patch_prim_size[(sizeof(SWaterPatchPrimSDL) == PCWATER_OFFSET) ? 1 : -1];

struct SWaterVertexSDL {
    float vPosition[3];
    float vNormal[3];
    float vUV[2];
    float fFresnel;
};

static SWaterLinkSDL s_aWaterLinks[WATER_MAX_PATCHES];
static uint32 s_lNrWaterLinks;
static ZWaterManager *s_pWaterLinksManager;
static SWaterVertexSDL s_aWaterGrid[(WATER_MAX_SEGMENTS + 1) * (WATER_MAX_SEGMENTS + 1)];

static void WaterLinksValidate()
{
    if (s_pWaterLinksManager == g_pWaterManager)
        return;
    s_pWaterLinksManager = g_pWaterManager;
    s_lNrWaterLinks = 0;
}

// ZEngineDataBase sizes ZWaterManager by the geoms whose root prim is a water
// patch. A PC-data patch can also sit inside a chain of meshes (the M12
// toilet, whose header holds three meshes and the water), which that count
// misses, so in PC-data mode the manager is sized by every water patch in
// every geom's chain, and replaced while it holds no patch yet when it is too
// small. The engine drops its manager the same way at the next level load.
OBM_PRIVATE_MEMBER(WaterManagerTotalPatches, ZWaterManager, int, m_iTotalPatches);
OBM_PRIVATE_MEMBER(WaterManagerNumPatches, ZWaterManager, int, m_iNumPatches);

static bool WaterTrace()
{
    return TraceLevelSDL(TRACE_WATER) != 0;
}

static int32 WaterCountPatchesInChains()
{
    int32 lCount = 0;
    if (!g_pEngineData || !g_pEngineData->m_pRoot)
        return 0;
    bool bTrace = WaterTrace();
    for (const ZBaseGeom *pBaseGeom = g_pEngineData->m_pRoot->m_pBaseGeom; pBaseGeom; g_pEngineData->m_pRoot->RecurGetNext(&pBaseGeom)) {
        if (!IsGeomType<ZSTDOBJ>(pBaseGeom))
            continue;
        uint32 lHandle = pBaseGeom->GetPrimHandle();
        for (uint32 lGuard = 0; lHandle && lGuard != 4096; lGuard++) {
            const SPrims *pChain = ResolvePrim(lHandle);
            if (!pChain)
                break;
            if (pChain->lType == WATER_PRIM_TYPE) {
                lCount++;
                if (bTrace) {
                    float m0[9];
                    float p0[3];
                    pBaseGeom->GetRootTM(m0, p0);
                    SDL_Log("water: geom %s at %.0f %.0f %.0f has a water patch%s", pBaseGeom->Name(), p0[0], p0[1], p0[2],
                        lHandle == pBaseGeom->GetPrimHandle() ? "" : " inside its chain");
                }
            }
            lHandle = pChain->lNextPrim;
        }
    }
    return lCount;
}

void WaterEnsureManager()
{
    static ZWaterManager *s_pCheckedManager;
    static uint32 s_lCheckedGeneration = 0xffffffff;
    if (g_pWaterManager == s_pCheckedManager && MeshCacheGeneration() == s_lCheckedGeneration)
        return;
    int32 lNeeded = WaterCountPatchesInChains();
    int32 lHave = g_pWaterManager ? g_pWaterManager->*OBM_PRIVATE(WaterManagerTotalPatches) : 0;
    if (lNeeded > lHave && (!g_pWaterManager || g_pWaterManager->*OBM_PRIVATE(WaterManagerNumPatches) == 0)) {
        SDL_Log("water: %d patches in the scene's chains, the water manager has %d; making room", lNeeded, lHave);
        g_pWaterManager = new ZWaterManager(lNeeded);
    }
    s_pCheckedManager = g_pWaterManager;
    s_lCheckedGeneration = MeshCacheGeneration();
}

static const SPcWaterExtension *WaterPcExtension(const SWaterPatchPrimSDL *pSource)
{
    if (!PcDataActive())
        return 0;
    const SPcWaterExtension *pPc =
        reinterpret_cast<const SPcWaterExtension *>(reinterpret_cast<const uint8 *>(pSource) + PCWATER_OFFSET);
    return pPc->lMagic == PCWATER_MAGIC ? pPc : 0;
}

bool WaterPatchCreate(ZPrimInstDrawEntry *pPrimInstDrawEntry, ZGeomDrawEntry *pGeomDrawEntry, const SPrims *pPrim)
{
    if (PcDataActive())
        WaterEnsureManager();
    WaterLinksValidate();
    if (!g_pWaterManager || s_lNrWaterLinks == WATER_MAX_PATCHES)
        return false;
    const SWaterPatchPrimSDL *pSource =
        static_cast<const SWaterPatchPrimSDL *>(static_cast<const void *>(ResolvePrim(static_cast<const SPrimDrawSetup *>(pPrim)->lTempHeader)));
    if (!pSource)
        return false;
    SWaterPatchInst *pPatch = g_pWaterManager->AllocWaterPatch(pPrimInstDrawEntry);
    if (!pPatch)
        return false;
    float m0[9];
    float p0[3];
    pGeomDrawEntry->m_pBaseGeom->GetRootTM(m0, p0);
    float vXAxis[3] = { m0[6], m0[7], m0[8] };
    float vZAxis[3] = { m0[0], m0[1], m0[2] };
    float fXScale = vlen(vXAxis);
    float fZScale = vlen(vZAxis);
    const SPrimHeaderStripWaterPatch *pHeader = &pSource->Header;
    pPatch->iXsegs = SDL_min(pHeader->m_iXSegs, static_cast<int32>(WATER_MAX_SEGMENTS));
    pPatch->iZsegs = SDL_min(pHeader->m_iZSegs, static_cast<int32>(WATER_MAX_SEGMENTS));
    pPatch->fSegSizeX = pHeader->m_fXSize * fXScale / static_cast<float>(pHeader->m_iXSegs);
    pPatch->fSegSizeZ = pHeader->m_fZSize * fZScale / static_cast<float>(pHeader->m_iZSegs);
    pPatch->fXPos = p0[0] + pHeader->m_vPos[0];
    pPatch->fYPos = p0[1];
    pPatch->fZPos = p0[2] + pHeader->m_vPos[2];
    pPatch->iRipples = 0;
    pPatch->fPass0ColorR = pSource->aColor0[0] / 255.0f;
    pPatch->fPass0ColorG = pSource->aColor0[1] / 255.0f;
    pPatch->fPass0ColorB = pSource->aColor0[2] / 255.0f;
    pPatch->fPass0ColorA = pSource->aColor0[3] / 255.0f;
    pPatch->fPass1ColorR = pSource->aColor1[0] / 255.0f;
    pPatch->fPass1ColorG = pSource->aColor1[1] / 255.0f;
    pPatch->fPass1ColorB = pSource->aColor1[2] / 255.0f;
    pPatch->fPass1ColorA = pSource->aColor1[3] / 255.0f;
    pPatch->dwDrawMode = pHeader->m_lFlags;
    pPatch->fReflectScale = pSource->fReflectScale;
    pPatch->fRefractScale = pSource->fRefractScale;
    pPatch->fFresnelMin = pSource->fFresnelMin;
    for (uint32 i = 0; i != WATER_NR_WAVES; i++) {
        const SWaterWaveDescSDL *pWave = &pSource->aWaves[i];
        float fFrequency = WATER_TWO_PI / pWave->fLength;
        pPatch->pSineWaves[i].fP = fFrequency * pWave->vDirection[0];
        pPatch->pSineWaves[i].fAmplitude = pWave->fAmplitude;
        pPatch->pSineWaves[i].fQ = fFrequency * pWave->vDirection[1];
        pPatch->pSineWaves[i].fR = 0.0f;
        pPatch->pSineWavesSpeed[i] = pWave->fSpeed;
        pPatch->pSineWavesFreq[i] = fFrequency;
    }
    pPatch->pRippleChainStart = 0;
    pPatch->u32RippleChainSize = 0;
    s_aWaterLinks[s_lNrWaterLinks].pKey = pPrimInstDrawEntry;
    s_aWaterLinks[s_lNrWaterLinks].pPatch = pPatch;
    s_aWaterLinks[s_lNrWaterLinks].pPc = WaterPcExtension(pSource);
    s_lNrWaterLinks++;
    if (WaterTrace())
        SDL_Log("water: patch %s at %.0f %.0f %.0f, %d x %d segments of %.1f x %.1f, group %u, flags %x%s", pGeomDrawEntry->m_pBaseGeom->Name(),
            pPatch->fXPos, pPatch->fYPos, pPatch->fZPos, pPatch->iXsegs, pPatch->iZsegs, pPatch->fSegSizeX, pPatch->fSegSizeZ,
            pSource->lGroupID, pHeader->m_lFlags, s_aWaterLinks[s_lNrWaterLinks - 1].pPc ? ", PC surface" : "");
    if (WaterTrace())
        SDL_Log("water:   offset %.1f %.1f %.1f, scale %.3f %.3f, waves (length, amplitude, speed) %.0f %.2f %.2f, %.0f %.2f %.2f, %.0f %.2f %.2f, %.0f %.2f %.2f",
            static_cast<float>(pHeader->m_vPos[0]), static_cast<float>(pHeader->m_vPos[1]), static_cast<float>(pHeader->m_vPos[2]), fXScale, fZScale,
            pSource->aWaves[0].fLength, pSource->aWaves[0].fAmplitude, pSource->aWaves[0].fSpeed, pSource->aWaves[1].fLength, pSource->aWaves[1].fAmplitude,
            pSource->aWaves[1].fSpeed, pSource->aWaves[2].fLength, pSource->aWaves[2].fAmplitude, pSource->aWaves[2].fSpeed, pSource->aWaves[3].fLength,
            pSource->aWaves[3].fAmplitude, pSource->aWaves[3].fSpeed);
    const SPcWaterExtension *pPcTrace = s_aWaterLinks[s_lNrWaterLinks - 1].pPc;
    if (pPcTrace && WaterTrace())
        SDL_Log("water:   PC flags %x normal %x bump %.3f %.3f uv %.3f %.3f %.3f %.3f scroll %.4f %.4f specular %.2f %.2f %.2f power %.1f "
                "level %.2f Fresnel %.2f %.2f pow %.2f scales %.3f %.3f reflect %.2f %.2f %.2f %.2f refract %.2f %.2f %.2f %.2f",
            pPcTrace->lFlags, pPcTrace->lNormalMap, pPcTrace->vBumpScale[0], pPcTrace->vBumpScale[1], pPcTrace->vUVRect[0], pPcTrace->vUVRect[1],
            pPcTrace->vUVRect[2], pPcTrace->vUVRect[3], pPcTrace->vScrollSpeed[0], pPcTrace->vScrollSpeed[1], pPcTrace->vSpecularColor[0],
            pPcTrace->vSpecularColor[1], pPcTrace->vSpecularColor[2], pPcTrace->fSpecularPower, pPcTrace->fSpecularLevel, pPcTrace->fFresnelMin,
            pPcTrace->fFresnelMax, pPcTrace->fFresnelPow, pPcTrace->fReflectionScale, pPcTrace->fRefractionScale, pPcTrace->vReflectionColor[0],
            pPcTrace->vReflectionColor[1], pPcTrace->vReflectionColor[2], pPcTrace->vReflectionColor[3], pPcTrace->vRefractionColor[0],
            pPcTrace->vRefractionColor[1], pPcTrace->vRefractionColor[2], pPcTrace->vRefractionColor[3]);
    return true;
}

void WaterPatchFree(ZPrimInstDrawEntry *pPrimInstDrawEntry)
{
    WaterLinksValidate();
    for (uint32 i = 0; i != s_lNrWaterLinks; i++) {
        if (s_aWaterLinks[i].pKey != pPrimInstDrawEntry)
            continue;
        if (g_pWaterManager)
            g_pWaterManager->FreeWaterPatch(pPrimInstDrawEntry);
        s_aWaterLinks[i] = s_aWaterLinks[--s_lNrWaterLinks];
        return;
    }
}

static const SWaterLinkSDL *WaterLinkFind(const ZPrimInstDrawEntry *pPrimInstDrawEntry)
{
    WaterLinksValidate();
    for (uint32 i = 0; i != s_lNrWaterLinks; i++) {
        if (s_aWaterLinks[i].pKey == pPrimInstDrawEntry)
            return &s_aWaterLinks[i];
    }
    return 0;
}

SWaterPatchInst *WaterPatchFind(const ZPrimInstDrawEntry *pPrimInstDrawEntry)
{
    const SWaterLinkSDL *pLink = WaterLinkFind(pPrimInstDrawEntry);
    return pLink ? pLink->pPatch : 0;
}

static const SPcWaterExtension *WaterPatchPc(const ZPrimInstDrawEntry *pPrimInstDrawEntry)
{
    const SWaterLinkSDL *pLink = WaterLinkFind(pPrimInstDrawEntry);
    return pLink ? pLink->pPc : 0;
}

static void WaterApplyWaves(const SWaterPatchInst *pPatch, SWaterVertexSDL *pVertex)
{
    for (uint32 k = 0; k != WATER_NR_WAVES; k++) {
        const SSineWave *pWave = &pPatch->pSineWaves[k];
        float fAngle = pWave->fP * pVertex->vPosition[0] + pWave->fQ * pVertex->vPosition[2] + pWave->fR;
        float fCos = SDL_cosf(fAngle);
        pVertex->vPosition[1] += pWave->fAmplitude * SDL_sinf(fAngle);
        pVertex->vNormal[0] -= pWave->fAmplitude * pWave->fP * fCos;
        pVertex->vNormal[2] -= pWave->fAmplitude * pWave->fQ * fCos;
    }
}

static void WaterApplyRipples(const SWaterPatchInst *pPatch, SWaterVertexSDL *pVertex)
{
    for (int32 r = 0; r != pPatch->iRipples; r++) {
        const SWaterRippleInst *pRipple = pPatch->ripples[r];
        float fDeltaX = pVertex->vPosition[0] - pRipple->fXCenter;
        float fDeltaZ = pVertex->vPosition[2] - pRipple->fZCenter;
        float fDistance = SDL_sqrtf(fDeltaX * fDeltaX + fDeltaZ * fDeltaZ);
        if (!(fDistance < pRipple->fRadius) || fDistance <= 0.0f)
            continue;
        float fAmplitude = pRipple->fAmplitude * (1.0f - fDistance * pRipple->fOneOverRadius);
        float fAngle = pRipple->fPhase + pRipple->fFrequency * fDistance;
        pVertex->vPosition[1] += fAmplitude * SDL_sinf(fAngle);
        float fSlope = fAmplitude * pRipple->fFrequency * SDL_cosf(fAngle) / fDistance;
        pVertex->vNormal[0] += fDeltaX * fSlope;
        pVertex->vNormal[2] += fDeltaZ * fSlope;
    }
}

static void WaterApplyFresnel(const SWaterPatchInst *pPatch, const float *pEye, SWaterVertexSDL *pVertex)
{
    float vView[3];
    for (uint32 c = 0; c != 3; c++)
        vView[c] = pVertex->vPosition[c] - pEye[c];
    float fLength2 = vView[0] * vView[0] + vView[1] * vView[1] + vView[2] * vView[2];
    float fInvLength = fLength2 > 0.0f ? 1.0f / SDL_sqrtf(fLength2) : 0.0f;
    const float *pNormal = pVertex->vNormal;
    float fCosine = (vView[0] * pNormal[0] + vView[1] * pNormal[1] + vView[2] * pNormal[2]) * fInvLength;
    float fGrazing = 1.0f - SDL_fabsf(fCosine);
    float fGrazing2 = fGrazing * fGrazing;
    pVertex->fFresnel = pPatch->fFresnelMin + (1.0f - pPatch->fFresnelMin) * fGrazing2 * fGrazing2;
    float fReflect = fCosine * pPatch->fReflectScale;
    pVertex->vUV[0] = pNormal[0] * fReflect - vView[0] * fInvLength * WATER_HALF + WATER_HALF;
    pVertex->vUV[1] = pNormal[1] * fReflect - vView[1] * fInvLength * WATER_HALF + WATER_HALF;
}

static void WaterBuildGrid(const SWaterPatchInst *pPatch, const float *pEye)
{
    int32 lColumns = pPatch->iXsegs + 1;
    int32 lRows = pPatch->iZsegs + 1;
    float fStepU = 1.0f / static_cast<float>(pPatch->iXsegs);
    float fStepV = 1.0f / static_cast<float>(pPatch->iZsegs);
    SWaterVertexSDL *pVertex = s_aWaterGrid;
    for (int32 z = 0; z != lRows; z++) {
        for (int32 x = 0; x != lColumns; x++, pVertex++) {
            pVertex->vPosition[0] = pPatch->fXPos + static_cast<float>(x) * pPatch->fSegSizeX;
            pVertex->vPosition[1] = pPatch->fYPos;
            pVertex->vPosition[2] = pPatch->fZPos + static_cast<float>(z) * pPatch->fSegSizeZ;
            pVertex->vNormal[0] = 0.0f;
            pVertex->vNormal[1] = 1.0f;
            pVertex->vNormal[2] = 0.0f;
            pVertex->vUV[0] = static_cast<float>(x) * fStepU;
            pVertex->vUV[1] = static_cast<float>(z) * fStepV;
            pVertex->fFresnel = 0.0f;
            WaterApplyWaves(pPatch, pVertex);
            WaterApplyRipples(pPatch, pVertex);
            if (pPatch->dwDrawMode)
                WaterApplyFresnel(pPatch, pEye, pVertex);
        }
    }
}

static uint8 WaterColorByte(float fValue)
{
    float fScaled = fValue * WATER_GS_ONE;
    return static_cast<uint8>(fScaled < 0.0f ? 0.0f : (fScaled > 255.0f ? 255.0f : fScaled));
}

static void WaterIndices(uint32 *pIndices, int32 lColumns, int32 lRows)
{
    for (int32 z = 0; z + 1 < lRows; z++) {
        for (int32 x = 0; x + 1 < lColumns; x++) {
            uint32 a = static_cast<uint32>(z * lColumns + x);
            uint32 b = a + 1;
            uint32 c = a + static_cast<uint32>(lColumns);
            uint32 d = c + 1;
            *pIndices++ = a;
            *pIndices++ = c;
            *pIndices++ = b;
            *pIndices++ = b;
            *pIndices++ = c;
            *pIndices++ = d;
        }
    }
}

static uint8 WaterShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("water");
    return s_lShader;
}

static void RunWaterCopyTo(SGpuSDL *pGpu, SDL_GPUTexture *pTarget, SDL_GPUCommandBuffer *pCommands)
{
    SDL_GPUTextureLocation Source;
    SDL_zero(Source);
    Source.texture = pGpu->pColorTarget;
    SDL_GPUTextureLocation Destination;
    SDL_zero(Destination);
    Destination.texture = pTarget;
    SDL_GPUCopyPass *pCopy = SDL_BeginGPUCopyPass(pCommands);
    SDL_CopyGPUTextureToTexture(pCopy, &Source, &Destination, GpuView().lWidth, GpuView().lHeight, 1, false);
    SDL_EndGPUCopyPass(pCopy);
}

static void RunWaterCopy(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    SGpuSDL *pGpu = static_cast<SGpuSDL *>(pData);
    RunWaterCopyTo(pGpu, pGpu->pCopyTarget, pCommands);
}

static void RunWaterReflectCopy(void *pData, SDL_GPUCommandBuffer *pCommands)
{
    SGpuSDL *pGpu = static_cast<SGpuSDL *>(pData);
    if (pGpu->pReflectTarget)
        RunWaterCopyTo(pGpu, pGpu->pReflectTarget, pCommands);
}

void WaterCopyFrame(SDrawListSDL *pList, bool bReflection)
{
    if (bReflection && !GpuReflectTarget(pList->pGpu))
        return;
    DrawListAddPass(pList, bReflection ? RunWaterReflectCopy : RunWaterCopy, pList->pGpu, 0, false);
}

static void WaterReflectState(SGsStateSDL *pGs, bool bTextured, uint32 lFrameMask)
{
    SDL_zerop(pGs);
    pGs->lTest = WATER_GS_TEST;
    pGs->lAlpha = WATER_GS_ALPHA_SOURCE;
    pGs->bDepthWrite = true;
    pGs->bFog = true;
    pGs->bTextured = bTextured;
    pGs->lFogColor = GsRoomFogColor();
    pGs->lFrameMask = lFrameMask;
}

static void WaterRefractState(SDrawStateSDL *pState)
{
    DrawStateOpaque(pState);
    pState->bBlend = 1;
    pState->lBlendA = GS_BLEND_DEST;
    pState->lBlendB = GS_BLEND_SOURCE;
    pState->lBlendC = GS_BLEND_SOURCE_ALPHA;
    pState->lBlendD = GS_BLEND_SOURCE;
    pState->bDepthWrite = 0;
    pState->lColorMask = WATER_COLOR_MASK_RGBA;
    pState->lShader = WaterShader();
}

void ZOldViewSDL::DrawWaterPatch(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
    SWaterPatchInst *pPatch = pPrimInstDraw ? WaterPatchFind(pPrimInstDraw) : 0;
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    ZCameraViewEntrySDL *pCamera = pGeomViewEntry ? static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry) : 0;
    if (!pPatch || !pCamera || pPatch->iXsegs <= 0 || pPatch->iZsegs <= 0)
        return;
    SDrawListSDL *pList = DrawList();
    WaterBuildGrid(pPatch, pCamera->m_CameraToRoot.p0);
    int32 lColumns = pPatch->iXsegs + 1;
    int32 lRows = pPatch->iZsegs + 1;
    uint32 lNrVertices = static_cast<uint32>(lColumns * lRows);
    uint32 lNrIndices = static_cast<uint32>(pPatch->iXsegs * pPatch->iZsegs * 6);
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    SDL_memcpy(Vertex.ObjectToClip, pCamera->m_RootToClip, sizeof(Vertex.ObjectToClip));
    Vertex.FogDepth[0] = pCamera->m_fFogScale;
    Vertex.FogDepth[1] = pCamera->m_fFogAdd;
    Vertex.FogDepth[3] = 1.0f;
    ZTextureDrawEntry *pTextureDrawEntry = pPrimInstDraw->TextureDrawEntry();
    bool bLinear = true;
    SDL_GPUTexture *pTexture = pTextureDrawEntry ? TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear) : 0;
    SGsStateSDL Gs;
    WaterReflectState(&Gs, pTexture != 0, m_lRGBAMask);
    SDrawStateSDL State;
    SFragmentUniformsSDL Fragment;
    uint32 lFixAlpha;
    GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    uint32 *pIndices = 0;
    SDrawVertexSDL *pOut = DrawListAddIndexed(pList, &State, pTexture, GsSampler(&Gs, bLinear), lUniforms, lFixAlpha, lNrVertices, lNrIndices, &pIndices);
    if (!pOut)
        return;
    uint8 Color0[4] = { WaterColorByte(pPatch->fPass0ColorR), WaterColorByte(pPatch->fPass0ColorG), WaterColorByte(pPatch->fPass0ColorB),
        WaterColorByte(pPatch->fPass0ColorA) };
    for (uint32 i = 0; i != lNrVertices; i++) {
        const SWaterVertexSDL *pGrid = &s_aWaterGrid[i];
        pOut[i].Position[0] = pGrid->vPosition[0];
        pOut[i].Position[1] = pGrid->vPosition[1];
        pOut[i].Position[2] = pGrid->vPosition[2];
        pOut[i].Position[3] = 1.0f;
        pOut[i].UV[0] = pGrid->vUV[0];
        pOut[i].UV[1] = pGrid->vUV[1];
        SDL_memcpy(pOut[i].Color, Color0, sizeof(Color0));
    }
    WaterIndices(pIndices, lColumns, lRows);
    if (!(pPatch->dwDrawMode & WATER_DRAWMODE_REFRACTION))
        return;
    SDrawStateSDL RefractState;
    WaterRefractState(&RefractState);
    SFragmentUniformsSDL RefractFragment = Fragment;
    // PSWater turns SV_Position, in target pixels, into a UV of the frame copy.
    RefractFragment.Modulate[0] = 1.0f / static_cast<float>(GpuView().lWidth);
    RefractFragment.Modulate[1] = 1.0f / static_cast<float>(GpuView().lHeight);
    RefractFragment.Modulate[2] = WATER_TEMP_SIZE / GpuView().fWidth;
    RefractFragment.Modulate[3] = 2.0f * WATER_TEMP_SIZE / GPU_TARGET_HEIGHT;
    uint32 lRefractUniforms = DrawListAddUniforms(pList, &Vertex, &RefractFragment);
    pOut = DrawListAddIndexed(pList, &RefractState, pList->pGpu->pCopyTarget, DRAW_SAMPLER_LINEAR_CLAMP, lRefractUniforms, 0, lNrVertices, lNrIndices,
        &pIndices);
    if (!pOut)
        return;
    uint8 Color1[3] = { WaterColorByte(pPatch->fPass1ColorR), WaterColorByte(pPatch->fPass1ColorG), WaterColorByte(pPatch->fPass1ColorB) };
    for (uint32 i = 0; i != lNrVertices; i++) {
        const SWaterVertexSDL *pGrid = &s_aWaterGrid[i];
        pOut[i].Position[0] = pGrid->vPosition[0];
        pOut[i].Position[1] = pGrid->vPosition[1];
        pOut[i].Position[2] = pGrid->vPosition[2];
        pOut[i].Position[3] = 1.0f;
        pOut[i].UV[0] = pGrid->vNormal[0] * pPatch->fRefractScale;
        pOut[i].UV[1] = pGrid->vNormal[2] * pPatch->fRefractScale;
        SDL_memcpy(pOut[i].Color, Color1, sizeof(Color1));
        pOut[i].Color[3] = WaterColorByte(pGrid->fFresnel);
    }
    WaterIndices(pIndices, lColumns, lRows);
}

// ---------------------------------------------------------------------------
// PC-data water (docs/development/port/pc-data.md, "Water")
//
// The PC release draws a water patch with WaterSurface.fx: the refraction of
// the frame behind (masked to the water's own pixels), a planar reflection
// render target and a bump normal from the material's normal map, mixed by a
// Fresnel term, plus a specular highlight. The converter gives such a patch
// the PS2 engine's own true-reflection setup (lTextureId 0xffff, the
// projective flag), so ZOldViewBase gathers a mirror group with the reflected
// view, and the PC terms in an SPcWaterExtension. The PS2 disc has no such
// patch: every disc patch is textured and draws with DrawWaterPatch above.

enum {
    WATER_MAX_GROUPS = 16,
    WATER_COLOR_MASK_ALPHA = 0x8,
    WATER_SLOPE_ONE = 127
};

struct SWaterGroupSDL {
    ZOldDrawIdListMirrorGroup *pGroup;
    const ZSortEntry *pEntries;
    uint32 lNrEntries;
    uint32 lFrame;
};

static SWaterGroupSDL s_aWaterGroups[WATER_MAX_GROUPS];

// The fragment uniforms of PSWaterPc (water.hlsl), in SFragmentUniformsSDL's
// place.
struct SWaterPcUniformsSDL {
    float EyeFlags[4];
    float FogColor[4];
    float ScreenScale[4];
    float BumpFresnel[4];
    float FresnelScales[4];
    float LightPower[4];
    float ReflectionColor[4];
    float RefractionColor[4];
    float SpecularColor[4];
    float WaterDebug[4];
};

typedef char check_water_pc_uniforms_size[(sizeof(SWaterPcUniformsSDL) <= sizeof(SFragmentUniformsSDL)) ? 1 : -1];

static uint32 WaterFrame()
{
    return g_pSysInterface ? g_pSysInterface->m_lFrameCount : 0;
}

void WaterRecordMirrorGroup(ZOldDrawIdListMirrorGroup *pGroup, const ZSortEntry *pEntries, uint32 lNrEntries)
{
    uint32 lGroup = pGroup->GetGroupId();
    if (!lGroup || lGroup >= WATER_MAX_GROUPS)
        return;
    SWaterGroupSDL *pSlot = &s_aWaterGroups[lGroup];
    pSlot->pGroup = pGroup;
    pSlot->pEntries = pEntries;
    pSlot->lNrEntries = lNrEntries;
    pSlot->lFrame = WaterFrame();
}

static uint8 WaterPcShader()
{
    static const uint8 s_lShader = ShaderIndexSDL("waterpc");
    return s_lShader;
}

static uint8 WaterGroupOf(const ZSortEntry *pEntry)
{
    ZGeomViewEntry *pGeomViewEntry = pEntry->m_pPrimInstViewEntry ? pEntry->m_pPrimInstViewEntry->m_pGeomViewEntry : 0;
    return pGeomViewEntry && pGeomViewEntry->DrawEntry() ? pGeomViewEntry->DrawEntry()->m_lMirrorGroup : 0;
}

static uint8 WaterSlopeByte(float fSlope)
{
    float fScaled = fSlope * static_cast<float>(WATER_SLOPE_ONE) + 128.0f;
    return static_cast<uint8>(fScaled < 0.0f ? 0.0f : (fScaled > 255.0f ? 255.0f : fScaled));
}

static void WaterGridVertices(SDrawVertexSDL *pOut, uint32 lNrVertices)
{
    for (uint32 i = 0; i != lNrVertices; i++) {
        const SWaterVertexSDL *pGrid = &s_aWaterGrid[i];
        pOut[i].Position[0] = pGrid->vPosition[0];
        pOut[i].Position[1] = pGrid->vPosition[1];
        pOut[i].Position[2] = pGrid->vPosition[2];
        pOut[i].Position[3] = 1.0f;
        pOut[i].UV[0] = 0.0f;
        pOut[i].UV[1] = 0.0f;
        pOut[i].Color[0] = 0;
        pOut[i].Color[1] = 0;
        pOut[i].Color[2] = 0;
        pOut[i].Color[3] = 0xff;
    }
}

// The water surfaces of one mirror group (or, with group 0, every PC patch)
// as plain geometry for a mirror step or the refraction mask.
void ZOldViewSDL::DrawWaterSurfaces(const ZSortEntry *pWater, uint32 lNrWater, uint8 lGroup, uint32 lStep, uint32 lFogColor)
{
    SDrawListSDL *pList = DrawList();
    for (uint32 i = 0; i != lNrWater; i++) {
        const ZSortEntry *pEntry = &pWater[i];
        if (lGroup && WaterGroupOf(pEntry) != lGroup)
            continue;
        ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
        ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
        SWaterPatchInst *pPatch = pPrimInstDraw ? WaterPatchFind(pPrimInstDraw) : 0;
        ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
        ZCameraViewEntrySDL *pCamera = pGeomViewEntry ? static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry) : 0;
        if (!pPatch || !pCamera || pPatch->iXsegs <= 0 || pPatch->iZsegs <= 0 || !WaterPatchPc(pPrimInstDraw))
            continue;
        WaterBuildGrid(pPatch, pCamera->m_CameraToRoot.p0);
        int32 lColumns = pPatch->iXsegs + 1;
        int32 lRows = pPatch->iZsegs + 1;
        uint32 lNrVertices = static_cast<uint32>(lColumns * lRows);
        uint32 lNrIndices = static_cast<uint32>(pPatch->iXsegs * pPatch->iZsegs * 6);
        SDrawUniformsSDL Vertex;
        DrawUniformsDefault(&Vertex);
        SDL_memcpy(Vertex.ObjectToClip, pCamera->m_RootToClip, sizeof(Vertex.ObjectToClip));
        SFragmentUniformsSDL Fragment;
        SDL_zero(Fragment);
        SDrawStateSDL State;
        if (lStep == MIRROR_STEP_MASK) {
            MirrorSurfaceState(&State, lStep);
            Vertex.FogDepth[0] = 0.0f;
            Vertex.FogDepth[1] = 1.0f;
            RenderUnpackRGB(Fragment.FogColor, lFogColor);
            Fragment.FogColor[3] = 1.0f;
        } else if (lStep == MIRROR_STEP_CLEAR_DEPTH) {
            MirrorSurfaceState(&State, lStep);
            for (uint32 r = 0; r != 4; r++)
                Vertex.ObjectToClip[r * 4 + 2] = 0.0f;
        } else if (lStep == MIRROR_STEP_RESTORE) {
            MirrorSurfaceState(&State, lStep);
        } else {
            // The refraction mask: alpha 1 where the water is visible.
            DrawStateOpaque(&State);
            State.bDepthWrite = 0;
            State.lColorMask = WATER_COLOR_MASK_ALPHA;
        }
        uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
        uint32 *pIndices = 0;
        SDrawVertexSDL *pOut = DrawListAddIndexed(pList, &State, 0, DRAW_SAMPLER_POINT_CLAMP, lUniforms, 0, lNrVertices, lNrIndices, &pIndices);
        if (!pOut)
            return;
        WaterGridVertices(pOut, lNrVertices);
        WaterIndices(pIndices, lColumns, lRows);
    }
}

static void WaterPcLightDirection(ZGeomDrawEntry *pGeomDraw, const SWaterPatchInst *pPatch, float *pDirection)
{
    pDirection[0] = 0.0f;
    pDirection[1] = 1.0f;
    pDirection[2] = 0.0f;
    if (!pGeomDraw)
        return;
    SLightSetSDL Environment;
    SDL_zero(Environment);
    const SLightSetSDL *pSet = LightsForGeom(pGeomDraw);
    if (!pSet) {
        LightsEnvironment(pGeomDraw, &Environment);
        pSet = &Environment;
    }
    ZMatrix Identity;
    SDL_zero(Identity);
    Identity.m0[0][0] = 1.0f;
    Identity.m0[1][1] = 1.0f;
    Identity.m0[2][2] = 1.0f;
    SDot3LightingSDL Lighting;
    LightsDot3Setup(pSet, &Identity, &Lighting);
    float vCentre[3] = { pPatch->fXPos + pPatch->fSegSizeX * static_cast<float>(pPatch->iXsegs) * WATER_HALF, pPatch->fYPos,
        pPatch->fZPos + pPatch->fSegSizeZ * static_cast<float>(pPatch->iZsegs) * WATER_HALF };
    float vUp[3] = { 0.0f, 1.0f, 0.0f };
    float vDirection[3] = { 0.0f, 0.0f, 0.0f };
    float vColor[3] = { 0.0f, 0.0f, 0.0f };
    LightsDot3Vertex(&Lighting, vCentre, vUp, vDirection, vColor);
    float fLength = SDL_sqrtf(vDirection[0] * vDirection[0] + vDirection[1] * vDirection[1] + vDirection[2] * vDirection[2]);
    if (fLength > 1e-6f) {
        for (uint32 c = 0; c != 3; c++)
            pDirection[c] = vDirection[c] / fLength;
    }
}

// One PC patch with PSWaterPc: sampler 0 the frame copy (refraction, its alpha
// the water mask), 1 the reflection (0: the group had no reflected view, so the
// reflection is the camera's background colour, WaterReflectionClearColor),
// 2 the normal map.
void ZOldViewSDL::DrawWaterPatchPc(const ZSortEntry *pEntry, SDL_GPUTexture *pReflection)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
    SWaterPatchInst *pPatch = pPrimInstDraw ? WaterPatchFind(pPrimInstDraw) : 0;
    const SPcWaterExtension *pPc = pPrimInstDraw ? WaterPatchPc(pPrimInstDraw) : 0;
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    ZCameraViewEntrySDL *pCamera = pGeomViewEntry ? static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry) : 0;
    if (!pPatch || !pPc || !pCamera || pPatch->iXsegs <= 0 || pPatch->iZsegs <= 0)
        return;
    SDrawListSDL *pList = DrawList();
    const float *pEye = pCamera->m_CameraToRoot.p0;
    WaterBuildGrid(pPatch, pEye);
    int32 lColumns = pPatch->iXsegs + 1;
    int32 lRows = pPatch->iZsegs + 1;
    uint32 lNrVertices = static_cast<uint32>(lColumns * lRows);
    uint32 lNrIndices = static_cast<uint32>(pPatch->iXsegs * pPatch->iZsegs * 6);
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    SDL_memcpy(Vertex.ObjectToClip, pCamera->m_RootToClip, sizeof(Vertex.ObjectToClip));
    Vertex.FogDepth[0] = pCamera->m_fFogScale;
    Vertex.FogDepth[1] = pCamera->m_fFogAdd;
    Vertex.FogDepth[3] = 1.0f;
    // gm_vScrollPosition: the scroll speed times the frame time, wrapped as
    // ZTextureBase::GetOffsetX wraps texture scrolling.
    float fSeconds = static_cast<float>(g_pSysInterface->FrameTime.secs) * (1.0f / 1024.0f);
    for (uint32 c = 0; c != 2; c++) {
        float fScroll = pPc->lFlags & PCWATER_SCROLL ? pPc->vScrollSpeed[c] * fSeconds : 0.0f;
        Vertex.ColorScale[c] = fScroll - SDL_floorf(fScroll);
    }
    SGsStateSDL Gs;
    WaterReflectState(&Gs, false, m_lRGBAMask);
    SDrawStateSDL State;
    SFragmentUniformsSDL Fragment;
    uint32 lFixAlpha;
    GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
    State.bBlend = 0;
    State.bDepthWrite = 1;
    State.lShader = WaterPcShader();
    SWaterPcUniformsSDL Water;
    SDL_zero(Water);
    bool bBump = (pPc->lFlags & PCWATER_BUMP) != 0;
    uint32 lNormalSampler = DRAW_SAMPLER_LINEAR_REPEAT;
    SDL_GPUTexture *pNormalMap = 0;
    if (bBump) {
        ZTextureBase *pTexture = g_pRenderDll->GetTexture(pPc->lNormalMap);
        bool bLinear = true;
        pNormalMap = pTexture ? TextureForDraw(pList, pTexture, &bLinear) : 0;
        bBump = pNormalMap != 0;
    }
    for (uint32 c = 0; c != 3; c++)
        Water.EyeFlags[c] = pEye[c];
    Water.EyeFlags[3] = bBump ? 1.0f : 0.0f;
    for (uint32 c = 0; c != 3; c++)
        Water.FogColor[c] = Fragment.FogColor[c];
    Water.FogColor[3] = pPc->lFlags & PCWATER_FOG ? Fragment.FogColor[3] : 0.0f;
    Water.ScreenScale[0] = 1.0f / static_cast<float>(GpuView().lWidth);
    Water.ScreenScale[1] = 1.0f / static_cast<float>(GpuView().lHeight);
    Water.BumpFresnel[0] = pPc->vBumpScale[0];
    Water.BumpFresnel[1] = pPc->vBumpScale[1];
    Water.BumpFresnel[2] = pPc->fFresnelPow;
    Water.BumpFresnel[3] = pPc->fSpecularLevel;
    Water.FresnelScales[0] = pPc->fFresnelMin;
    Water.FresnelScales[1] = pPc->fFresnelMax;
    Water.FresnelScales[2] = pPc->fReflectionScale;
    Water.FresnelScales[3] = pPc->fRefractionScale;
    WaterPcLightDirection(pGeomViewEntry->DrawEntry(), pPatch, Water.LightPower);
    Water.LightPower[3] = pPc->fSpecularPower;
    // VSWaterPc's per-vertex eye and light (water.hlsl): Material[0] and [1].
    for (uint32 c = 0; c != 3; c++) {
        Vertex.Material[0][c] = pEye[c];
        Vertex.Material[1][c] = Water.LightPower[c];
    }
    Vertex.Material[0][3] = pPatch->fYPos;
    Vertex.Material[1][3] = 0.0f;
    bool bReflection = (pPc->lFlags & PCWATER_REFLECTION) != 0;
    // Without a reflected view the reflection target holds only its clear
    // colour, the camera's background colour.
    uint32 lClear = WaterReflectionClearColor(pCamera);
    float vClear[3];
    RenderUnpackRGB(vClear, lClear);
    for (uint32 c = 0; c != 3; c++) {
        Water.ReflectionColor[c] = pPc->vReflectionColor[c] * (pReflection ? 1.0f : vClear[c]);
        Water.RefractionColor[c] = pPc->vRefractionColor[c];
        Water.SpecularColor[c] = pPc->vSpecularColor[c];
    }
    Water.ReflectionColor[3] = bReflection ? 1.0f : 0.0f;
    Water.RefractionColor[3] = pPc->lFlags & PCWATER_REFRACTION ? 1.0f : 0.0f;
    Water.SpecularColor[3] = pPc->lFlags & PCWATER_SPECULAR ? 1.0f : 0.0f;
    // OPENBLOOD_WATER_DEBUG=1 to 4 shows one term of PSWaterPc: the refraction,
    // the reflection with the specular, the Fresnel term, the fog factor and
    // the eye cosine (water.hlsl).
    static int32 s_lWaterDebug = -1;
    if (s_lWaterDebug < 0)
        s_lWaterDebug = SDL_getenv("OPENBLOOD_WATER_DEBUG") ? SDL_atoi(SDL_getenv("OPENBLOOD_WATER_DEBUG")) : 0;
    Water.WaterDebug[0] = static_cast<float>(s_lWaterDebug);
    SFragmentUniformsSDL WaterFragment;
    SDL_zero(WaterFragment);
    SDL_memcpy(&WaterFragment, &Water, sizeof(Water));
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &WaterFragment);
    uint32 *pIndices = 0;
    SDrawVertexSDL *pOut =
        DrawListAddIndexed(pList, &State, pList->pGpu->pCopyTarget, DRAW_SAMPLER_LINEAR_CLAMP, lUniforms, 0, lNrVertices, lNrIndices, &pIndices);
    if (!pOut)
        return;
    SDL_GPUTexture *apExtra[2] = { pReflection, pNormalMap };
    uint32 aSamplers[2] = { DRAW_SAMPLER_LINEAR_CLAMP, lNormalSampler };
    DrawListSetExtraTextures(pList, 2, apExtra, aSamplers);
    float fStepU = pPc->vUVRect[2] / static_cast<float>(pPatch->iXsegs);
    float fStepV = pPc->vUVRect[3] / static_cast<float>(pPatch->iZsegs);
    for (int32 z = 0; z != lRows; z++) {
        for (int32 x = 0; x != lColumns; x++) {
            uint32 i = static_cast<uint32>(z * lColumns + x);
            const SWaterVertexSDL *pGrid = &s_aWaterGrid[i];
            pOut[i].Position[0] = pGrid->vPosition[0];
            pOut[i].Position[1] = pGrid->vPosition[1];
            pOut[i].Position[2] = pGrid->vPosition[2];
            pOut[i].Position[3] = 1.0f;
            pOut[i].UV[0] = pPc->vUVRect[0] + static_cast<float>(x) * fStepU;
            pOut[i].UV[1] = pPc->vUVRect[1] + static_cast<float>(z) * fStepV;
            pOut[i].Color[0] = WaterSlopeByte(pGrid->vNormal[0]);
            pOut[i].Color[1] = WaterSlopeByte(pGrid->vNormal[2]);
            pOut[i].Color[2] = 0;
            pOut[i].Color[3] = 0xff;
        }
    }
    WaterIndices(pIndices, lColumns, lRows);
}

uint32 ZOldViewSDL::DrawWaterPc(const ZSortEntry *pDrawEntries, uint32 lNrWater)
{
    SDrawListSDL *pList = DrawList();
    ZCameraViewEntrySDL *pCamera = 0;
    for (uint32 i = 0; i != lNrWater && !pCamera; i++) {
        ZGeomViewEntry *pGeomViewEntry = pDrawEntries[i].m_pPrimInstViewEntry ? pDrawEntries[i].m_pPrimInstViewEntry->m_pGeomViewEntry : 0;
        pCamera = pGeomViewEntry ? static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry) : 0;
    }
    // The frame behind the water, then the RefractionMask technique: the
    // copy's alpha is 1 where a PC patch is visible and 0 elsewhere. The clear
    // needs a vertex alpha of 0: the fill's default 0x80 is 1.0 in GS units,
    // which left the whole copy at alpha 1, so every distorted sample was
    // taken, the bridge and railings over M02's sea included.
    WaterCopyFrame(pList, false);
    DrawListAddPass(pList, 0, 0, pList->pGpu->pCopyTarget, false);
    DrawListSetColorMaskOverride(pList, WATER_COLOR_MASK_ALPHA);
    DrawListFillRect(pList, 0.0f, 0.0f, static_cast<float>(GPU_TARGET_WIDTH), static_cast<float>(GPU_TARGET_HEIGHT), 0, true, false, 0);
    DrawListSetColorMaskOverride(pList, 0);
    DrawWaterSurfaces(pDrawEntries, lNrWater, 0, MIRROR_STEP_RESTORE + 1, 0);
    DrawListAddPass(pList, 0, 0, 0, false);
    // Each mirror group's reflected view, then its patches.
    uint32 lFrame = WaterFrame();
    bool abDrawn[WATER_MAX_GROUPS];
    SDL_zeroa(abDrawn);
    for (uint32 i = 0; i != lNrWater; i++) {
        uint8 lGroup = WaterGroupOf(&pDrawEntries[i]);
        // A group past the recorded ones has no reflected view; its patches
        // still draw (they were skipped).
        if (lGroup >= WATER_MAX_GROUPS) {
            DrawWaterPatchPc(&pDrawEntries[i], 0);
            continue;
        }
        if (abDrawn[lGroup])
            continue;
        abDrawn[lGroup] = true;
        SDL_GPUTexture *pReflection = 0;
        const SPcWaterExtension *pGroupPc = 0;
        for (uint32 j = i; j != lNrWater && !pGroupPc; j++) {
            if (WaterGroupOf(&pDrawEntries[j]) == lGroup && pDrawEntries[j].m_pPrimInstViewEntry)
                pGroupPc = WaterPatchPc(pDrawEntries[j].m_pPrimInstViewEntry->DrawEntry());
        }
        const SWaterGroupSDL *pSlot = &s_aWaterGroups[lGroup];
        if (lGroup && pCamera && pSlot->pGroup && pSlot->lFrame == lFrame && pSlot->pGroup->GetGroupId() == lGroup &&
            DrawWaterMirrorGroup(pSlot->pGroup, pCamera, pDrawEntries, lNrWater, pSlot->pEntries, pSlot->lNrEntries, pGroupPc))
            pReflection = pList->pGpu->pReflectTarget;
        if (WaterTrace() && lFrame % 100 == 0)
            SDL_Log("water: frame %u group %u: sub-list %s (%u entries), reflection %s", lFrame, lGroup,
                lGroup && pSlot->lFrame == lFrame ? "recorded" : "none", lGroup && pSlot->lFrame == lFrame ? pSlot->lNrEntries : 0,
                pReflection ? "drawn" : "none");
        for (uint32 j = i; j != lNrWater; j++) {
            if (WaterGroupOf(&pDrawEntries[j]) == lGroup)
                DrawWaterPatchPc(&pDrawEntries[j], pReflection);
        }
    }
    return lNrWater;
}

uint32 WaterPcRunLength(const ZSortEntry *pEntries, uint32 lNrEntries)
{
    if (!PcDataActive())
        return 0;
    uint32 lNrWater = 0;
    while (lNrWater != lNrEntries && pEntries[lNrWater].MaterialType() == WATER_MATERIAL)
        lNrWater++;
    for (uint32 i = 0; i != lNrWater; i++) {
        ZPrimInstDrawEntry *pPrimInstDraw = pEntries[i].m_pPrimInstViewEntry ? pEntries[i].m_pPrimInstViewEntry->DrawEntry() : 0;
        if (pPrimInstDraw && WaterPatchPc(pPrimInstDraw))
            return lNrWater;
    }
    return 0;
}

uint32 ZOldViewSDL::DrawWater(const ZSortEntry *pDrawEntries, uint32 lNrEntries)
{
    uint32 lNrPcWater = WaterPcRunLength(pDrawEntries, lNrEntries);
    if (lNrPcWater)
        return DrawWaterPc(pDrawEntries, lNrPcWater);
    uint32 lNrWater = 0;
    while (lNrWater != lNrEntries && pDrawEntries[lNrWater].MaterialType() == WATER_MATERIAL)
        lNrWater++;
    SDrawListSDL *pList = DrawList();
    DrawListAddPass(pList, RunWaterCopy, pList->pGpu, 0, false);
    for (uint32 i = 0; i != lNrWater; i++)
        DrawWaterPatch(&pDrawEntries[i]);
    return lNrWater;
}
