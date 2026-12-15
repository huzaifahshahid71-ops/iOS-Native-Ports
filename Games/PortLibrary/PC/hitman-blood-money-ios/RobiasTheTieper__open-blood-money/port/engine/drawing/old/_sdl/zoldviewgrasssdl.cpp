#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/drawing/renderbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

enum {
    GRASS_MASTER_TILES = 8,
    GRASS_SUBGRID = 8,
    GRASS_GRID_VERTICES = (GRASS_SUBGRID + 1) * (GRASS_SUBGRID + 1),
    GRASS_MAX_LIGHTS = 4,
    GRASS_MAX_BILLBOARDS = 8,
    GRASS_FLIPPED_BILLBOARDS = 4,
    GRASS_TILE_ID_MASK = 0xf,
    GRASS_TEST_BASE = 0x7100d,
    GRASS_ALPHA_BLEND = 0x44,
    GRASS_ALPHA_TEST_LEQUAL = 3,
    GRASS_QUAD_VERTICES = 4,
    GRASS_QUAD_INDICES = 6,
    GRASS_BATCH_QUADS = 2048
};

static const float GRASS_BYTE_SCALE = 1.0f / 255.0f;
static const float GRASS_GS_ONE = 128.0f;
static const float GRASS_GS_HALF = 64.0f;
static const float GRASS_V_TOP = 0.0078125f;
static const float GRASS_V_BOTTOM = 0.9921875f;
static const float GRASS_FADE_INVERSE = 0.0025f;
static const float GRASS_BASE_COLOR_SCALE = 1.0f;
static const uint32 GRASS_RANDOM_ONE = 0x3f800000;
static const uint32 GRASS_RANDOM_MANTISSA = 0x7fffff;

struct SGrassVertexSDL {
    float vPosition[3];
    float fSize;
    float vColor[4];
    uint32 lTile;
};

struct SGrassMasterTileSDL {
    int32 lCount[2];
    int32 lStart;
    int32 lPad;
};

struct SGrassLightsSDL {
    uint32 lNrLights;
    float vPosition[GRASS_MAX_LIGHTS][3];
    float fNear[GRASS_MAX_LIGHTS];
    float fInverseRange[GRASS_MAX_LIGHTS];
    float vColor[GRASS_MAX_LIGHTS][3];
};

struct SGrassSetupSDL {
    const SScatterHeader *pScatter;
    const SGrassMasterTileSDL *pMasterTiles;
    const uint8 *pObjects;
    const uint8 *pDistribution;
    float ObjectToRoot[12];
    float vCamera[3];
    float CameraToScreen[16];
    float RootToCamera[16];
    float ObjectToScreen[16];
    float vColorA[3];
    float vColorB[3];
    float aBillboardU[GRASS_MAX_BILLBOARDS][2];
    float fDrawDistance;
    float fHalfWidth;
    float fHeight;
    float fRandomHeight;
    float fTanX;
    float fTanY;
    float fNear;
    SGrassLightsSDL Lights;
};

struct SGrassBatchSDL {
    SDrawStateSDL State[2];
    uint32 lUniforms[2];
    uint32 lFixAlpha;
    SDL_GPUTexture *pTexture;
    uint32 lSampler;
    SDrawVertexSDL aVertices[GRASS_BATCH_QUADS * GRASS_QUAD_VERTICES];
    uint32 lNrQuads;
};

static SGrassVertexSDL s_aGrassGrid[GRASS_GRID_VERTICES];
static SGrassBatchSDL s_GrassBatch;

static uint32 GrassRandomInit(float fSeed)
{
    uint32 lBits;
    SDL_memcpy(&lBits, &fSeed, sizeof(lBits));
    return GRASS_RANDOM_ONE | (lBits & GRASS_RANDOM_MANTISSA);
}

static uint32 GrassRandomNext(uint32 lRandom)
{
    uint32 lFeedback = ((lRandom >> 4) ^ (lRandom >> 22)) & 1;
    return GRASS_RANDOM_ONE | (((lRandom << 1) ^ lFeedback) & GRASS_RANDOM_MANTISSA);
}

static float GrassRandomFloat(uint32 lRandom)
{
    float fValue;
    SDL_memcpy(&fValue, &lRandom, sizeof(fValue));
    return fValue - 1.0f;
}

static void GrassColorBytes(float *pColor, uint32 lColor)
{
    pColor[0] = static_cast<float>(lColor & 0xff) * GRASS_BYTE_SCALE;
    pColor[1] = static_cast<float>((lColor >> 8) & 0xff) * GRASS_BYTE_SCALE;
    pColor[2] = static_cast<float>((lColor >> 16) & 0xff) * GRASS_BYTE_SCALE;
}

static void GrassToObject(float *pOut, const float *pRoot, const float *pObjectToRoot)
{
    float vDelta[3] = { pRoot[0] - pObjectToRoot[9], pRoot[1] - pObjectToRoot[10], pRoot[2] - pObjectToRoot[11] };
    for (uint32 a = 0; a != 3; a++) {
        const float *pAxis = &pObjectToRoot[(2 - a) * 3];
        pOut[a] = vDelta[0] * pAxis[0] + vDelta[1] * pAxis[1] + vDelta[2] * pAxis[2];
    }
}

static void GrassLights(SGrassLightsSDL *pLights, ZCameraViewEntrySDL *pCamera, const float *pObjectToRoot)
{
    SDL_zerop(pLights);
    const ScatterLight_t *pScatter = &pCamera->m_ScatterLight;
    for (int32 i = 0; i < pScatter->lNumLights && i < GRASS_MAX_LIGHTS; i++) {
        ZBaseGeom *pLight = pScatter->apLight[i];
        SPrimLightOmni PrimLight;
        if (!pLight || !g_pRenderDll->m_pPrimControl->GetOmniLightData(pLight->GetPrimHandle(), &PrimLight))
            continue;
        float vRoot[3] = { 0.0f, 0.0f, 0.0f };
        pLight->GetRootPoint(vRoot);
        uint32 l = pLights->lNrLights++;
        GrassToObject(pLights->vPosition[l], vRoot, pObjectToRoot);
        pLights->fNear[l] = PrimLight.fNearRange;
        pLights->fInverseRange[l] = PrimLight.fInverseFarMinusNear;
        float fScale = PrimLight.fMultiplier * GRASS_BYTE_SCALE;
        pLights->vColor[l][0] = fScale * static_cast<float>((PrimLight.lDiffuseColor >> 16) & 0xff);
        pLights->vColor[l][1] = fScale * static_cast<float>((PrimLight.lDiffuseColor >> 8) & 0xff);
        pLights->vColor[l][2] = fScale * static_cast<float>(PrimLight.lDiffuseColor & 0xff);
    }
}

static float GrassClamp01(float fValue)
{
    return fValue < 0.0f ? 0.0f : (fValue > 1.0f ? 1.0f : fValue);
}

static void GrassVertexColor(const SGrassSetupSDL *pSetup, SGrassVertexSDL *pVertex, const uint8 *pRGBA)
{
    float vColor[3];
    for (uint32 c = 0; c != 3; c++)
        vColor[c] = static_cast<float>(pRGBA[c]) * GRASS_BYTE_SCALE * GRASS_BASE_COLOR_SCALE;
    const SGrassLightsSDL *pLights = &pSetup->Lights;
    for (uint32 l = 0; l != pLights->lNrLights; l++) {
        float vDelta[3];
        for (uint32 c = 0; c != 3; c++)
            vDelta[c] = pLights->vPosition[l][c] - pVertex->vPosition[c];
        float fDistance = SDL_sqrtf(vDelta[0] * vDelta[0] + vDelta[1] * vDelta[1] + vDelta[2] * vDelta[2]);
        float fLight = 1.0f - GrassClamp01((fDistance - pLights->fNear[l]) * pLights->fInverseRange[l]);
        for (uint32 c = 0; c != 3; c++)
            vColor[c] += pLights->vColor[l][c] * fLight;
    }
    float vView[3];
    for (uint32 c = 0; c != 3; c++)
        vView[c] = pVertex->vPosition[c] - pSetup->vCamera[c];
    float fDistance = SDL_sqrtf(vView[0] * vView[0] + vView[1] * vView[1] + vView[2] * vView[2]);
    float fFade = GrassClamp01((fDistance - pSetup->fDrawDistance) * GRASS_FADE_INVERSE);
    for (uint32 c = 0; c != 3; c++) {
        float fValue = vColor[c] * GRASS_GS_ONE;
        pVertex->vColor[c] = fValue < GRASS_GS_ONE ? fValue : GRASS_GS_ONE;
    }
    pVertex->vColor[3] = (1.0f - fFade) * GRASS_GS_HALF;
}

static void GrassBuildGrid(const SGrassSetupSDL *pSetup, const float *pHeader, uint32 lColumns, uint32 lRows, const SScatterTileVertex *pTiles)
{
    const SScatterHeader *pScatter = pSetup->pScatter;
    float vRowStart[3] = { pHeader[0], pHeader[1], pHeader[2] };
    for (uint32 z = 0; z != lRows; z++) {
        float vPosition[3] = { vRowStart[0], vRowStart[1], vRowStart[2] };
        for (uint32 x = 0; x != lColumns; x++) {
            const SScatterTileVertex *pTile = &pTiles[z * lColumns + x];
            SGrassVertexSDL *pVertex = &s_aGrassGrid[z * lColumns + x];
            for (uint32 c = 0; c != 3; c++)
                vPosition[c] += static_cast<float>(pTile->aDeltaPos[c]) * pScatter->vScale[c] + pScatter->vBaseline[c];
            if (x == 0)
                SDL_memcpy(vRowStart, vPosition, sizeof(vRowStart));
            SDL_memcpy(pVertex->vPosition, vPosition, sizeof(vPosition));
            pVertex->fSize = static_cast<float>(pTile->rgba[3]) * GRASS_BYTE_SCALE;
            pVertex->lTile = pTile->nID & GRASS_TILE_ID_MASK;
            GrassVertexColor(pSetup, pVertex, pTile->rgba);
        }
    }
}

static bool GrassTileVisible(const SGrassSetupSDL *pSetup, const SGrassVertexSDL *pBelow, const SGrassVertexSDL *pRight)
{
    float vCenter[3];
    float vHalf[3];
    for (uint32 c = 0; c != 3; c++) {
        vCenter[c] = (pBelow->vPosition[c] + pRight->vPosition[c]) * 0.5f;
        vHalf[c] = pBelow->vPosition[c] - vCenter[c];
    }
    float fRadius = 2.0f * SDL_sqrtf(vHalf[0] * vHalf[0] + vHalf[1] * vHalf[1] + vHalf[2] * vHalf[2]) + pSetup->fHeight + pSetup->fRandomHeight;
    float vRoot[3];
    for (uint32 c = 0; c != 3; c++)
        vRoot[c] = pSetup->ObjectToRoot[9 + c] + vCenter[0] * pSetup->ObjectToRoot[6 + c] + vCenter[1] * pSetup->ObjectToRoot[3 + c] + vCenter[2] * pSetup->ObjectToRoot[c];
    const float *R = pSetup->RootToCamera;
    float vView[3];
    for (uint32 c = 0; c != 3; c++)
        vView[c] = vRoot[0] * R[c] + vRoot[1] * R[4 + c] + vRoot[2] * R[8 + c] + R[12 + c];
    if (vView[2] + fRadius < pSetup->fNear)
        return false;
    if (SDL_fabsf(vView[0]) > vView[2] * pSetup->fTanX + fRadius * (1.0f + pSetup->fTanX))
        return false;
    return SDL_fabsf(vView[1]) <= vView[2] * pSetup->fTanY + fRadius * (1.0f + pSetup->fTanY);
}

static void GrassFlush(SDrawListSDL *pList)
{
    SGrassBatchSDL *pBatch = &s_GrassBatch;
    if (!pBatch->lNrQuads)
        return;
    uint32 lNrVertices = pBatch->lNrQuads * GRASS_QUAD_VERTICES;
    // The PS2 draws the texels that fail its alpha test too, without depth
    // (TEST AFAIL FB_ONLY). The PC discards them (ScatterBillboard.fx's alpha
    // test), so from a PC installation only the first pass is drawn.
    uint32 lNrPasses = PcDataActive() ? 1 : 2;
    for (uint32 p = 0; p != lNrPasses; p++) {
        uint32 *pIndices = 0;
        SDrawVertexSDL *pOut = DrawListAddIndexed(pList, &pBatch->State[p], pBatch->pTexture, pBatch->lSampler, pBatch->lUniforms[p], pBatch->lFixAlpha,
            lNrVertices, pBatch->lNrQuads * GRASS_QUAD_INDICES, &pIndices);
        if (!pOut)
            break;
        SDL_memcpy(pOut, pBatch->aVertices, lNrVertices * sizeof(SDrawVertexSDL));
        for (uint32 q = 0; q != pBatch->lNrQuads; q++) {
            uint32 lBase = q * GRASS_QUAD_VERTICES;
            *pIndices++ = lBase;
            *pIndices++ = lBase + 1;
            *pIndices++ = lBase + 2;
            *pIndices++ = lBase + 1;
            *pIndices++ = lBase + 3;
            *pIndices++ = lBase + 2;
        }
    }
    pBatch->lNrQuads = 0;
}

static void GrassSetVertex(SDrawVertexSDL *pVertex, float fX, float fY, const float *pCenter, float fU, float fV, const uint8 *pColor)
{
    float fW = pCenter[3];
    pVertex->Position[0] = fX;
    pVertex->Position[1] = fY;
    pVertex->Position[2] = pCenter[2] > 0.0f ? pCenter[2] : 0.0f;
    pVertex->Position[3] = fW;
    pVertex->UV[0] = fU;
    pVertex->UV[1] = fV;
    SDL_memcpy(pVertex->Color, pColor, 4);
}

static void GrassEmit(SDrawListSDL *pList, const SGrassSetupSDL *pSetup, const SGrassVertexSDL *pCorner0, const SGrassVertexSDL *pCorner1,
    const SGrassVertexSDL *pCorner2, const uint8 *pObject, uint8 lDistribution, uint32 *pRandom)
{
    float fA = static_cast<float>(pObject[0]) * GRASS_BYTE_SCALE;
    float fB = static_cast<float>(pObject[1]) * GRASS_BYTE_SCALE;
    float fC = 1.0f - (fA + fB);
    float vPosition[3];
    for (uint32 c = 0; c != 3; c++)
        vPosition[c] = pCorner0->vPosition[c] * fA + pCorner1->vPosition[c] * fB + pCorner2->vPosition[c] * fC;
    float fSize = pCorner0->fSize * fA + pCorner1->fSize * fB + pCorner2->fSize * fC;
    *pRandom = GrassRandomNext(*pRandom);
    float fRandom = GrassRandomFloat(*pRandom);
    float fRandomHeight = static_cast<float>(pObject[2]) * GRASS_BYTE_SCALE;
    fRandomHeight = fRandomHeight < 1.0f ? fRandomHeight : 1.0f;
    const float *M = pSetup->ObjectToScreen;
    float vCenter[4];
    for (uint32 i = 0; i != 4; i++)
        vCenter[i] = vPosition[0] * M[i] + vPosition[1] * M[4 + i] + vPosition[2] * M[8 + i] + M[12 + i];
    if (!(vCenter[3] > 0.0f))
        return;
    float fHalfWidth = pSetup->fHalfWidth * fSize;
    float fHeight = (pSetup->fHeight + fRandomHeight * pSetup->fRandomHeight) * fSize;
    uint8 Color[4];
    for (uint32 c = 0; c != 4; c++) {
        float fValue = pCorner0->vColor[c] * fA + pCorner1->vColor[c] * fB + pCorner2->vColor[c] * fC;
        if (c != 3)
            fValue *= pSetup->vColorA[c] * fRandom + pSetup->vColorB[c] * (1.0f - fRandom);
        Color[c] = static_cast<uint8>(fValue < 0.0f ? 0.0f : (fValue > 255.0f ? 255.0f : fValue));
    }
    uint32 lBillboard = lDistribution < GRASS_MAX_BILLBOARDS ? lDistribution : 0;
    float fU0 = pSetup->aBillboardU[lBillboard][0];
    float fU1 = pSetup->aBillboardU[lBillboard][1];
    SGrassBatchSDL *pBatch = &s_GrassBatch;
    if (pBatch->lNrQuads == GRASS_BATCH_QUADS)
        GrassFlush(pList);
    SDrawVertexSDL *pQuad = &pBatch->aVertices[pBatch->lNrQuads++ * GRASS_QUAD_VERTICES];
    GrassSetVertex(&pQuad[0], vCenter[0] - fHalfWidth, vCenter[1] - fHeight, vCenter, fU0, GRASS_V_TOP, Color);
    GrassSetVertex(&pQuad[1], vCenter[0] + fHalfWidth, vCenter[1] - fHeight, vCenter, fU1, GRASS_V_TOP, Color);
    GrassSetVertex(&pQuad[2], vCenter[0] - fHalfWidth, vCenter[1], vCenter, fU0, GRASS_V_BOTTOM, Color);
    GrassSetVertex(&pQuad[3], vCenter[0] + fHalfWidth, vCenter[1], vCenter, fU1, GRASS_V_BOTTOM, Color);
}

static void GrassTriangle(SDrawListSDL *pList, const SGrassSetupSDL *pSetup, const SGrassVertexSDL *pCorner0, const SGrassVertexSDL *pCorner1,
    const SGrassVertexSDL *pCorner2, int32 lFirst, int32 lCount, uint32 *pRandom)
{
    int32 lNrObjects = static_cast<int32>(pSetup->pScatter->lObjsInMaster);
    for (int32 i = 0; i < lCount; i++) {
        int32 lObject = lFirst + i;
        if (lObject < 0 || lObject >= lNrObjects)
            break;
        GrassEmit(pList, pSetup, pCorner0, pCorner1, pCorner2, &pSetup->pObjects[lObject * 3], pSetup->pDistribution[lObject], pRandom);
    }
}

static void GrassSubGrid(SDrawListSDL *pList, const SGrassSetupSDL *pSetup, const float *pHeader, uint32 lTilesX, uint32 lTilesZ,
    const SScatterTileVertex *pTiles)
{
    uint32 lColumns = lTilesX + 1;
    uint32 lRows = lTilesZ + 1;
    GrassBuildGrid(pSetup, pHeader, lColumns, lRows, pTiles);
    for (uint32 z = 0; z != lTilesZ; z++) {
        for (uint32 x = 0; x != lTilesX; x++) {
            const SGrassVertexSDL *pTopLeft = &s_aGrassGrid[z * lColumns + x];
            const SGrassVertexSDL *pBelow = &s_aGrassGrid[(z + 1) * lColumns + x];
            const SGrassVertexSDL *pRight = &s_aGrassGrid[z * lColumns + x + 1];
            const SGrassVertexSDL *pBelowRight = &s_aGrassGrid[(z + 1) * lColumns + x + 1];
            if (pTopLeft->lTile >= GRASS_MASTER_TILES)
                continue;
            if (pTopLeft->vColor[3] + pBelow->vColor[3] + pRight->vColor[3] == 0.0f)
                continue;
            if (!GrassTileVisible(pSetup, pBelow, pRight))
                continue;
            const SGrassMasterTileSDL *pMaster = &pSetup->pMasterTiles[pTopLeft->lTile];
            uint32 lRandom = GrassRandomInit(pTopLeft->vPosition[0]);
            GrassTriangle(pList, pSetup, pTopLeft, pBelow, pRight, pMaster->lStart, pMaster->lCount[0], &lRandom);
            GrassTriangle(pList, pSetup, pBelow, pBelowRight, pRight, pMaster->lStart + pMaster->lCount[0], pMaster->lCount[1], &lRandom);
        }
    }
}

static void GrassStates(SGrassBatchSDL *pBatch, SDrawListSDL *pList, const SScatterHeader *pScatter, ZCameraViewEntrySDL *pCamera, uint32 lFrameMask,
    bool bLinear)
{
    SGsStateSDL Gs;
    SDL_zero(Gs);
    Gs.lTest = GRASS_TEST_BASE | (static_cast<uint64>(pScatter->lAlphaRef) << 4);
    Gs.lAlpha = GRASS_ALPHA_BLEND;
    Gs.bBlend = true;
    Gs.bDepthWrite = true;
    Gs.bFog = true;
    Gs.bTextured = pBatch->pTexture != 0;
    Gs.bClampU = (pScatter->lDrawMode & 0x4000) != 0;
    Gs.bClampV = (pScatter->lDrawMode & 0x8000) != 0;
    Gs.lFogColor = GsRoomFogColor();
    Gs.lFrameMask = lFrameMask;
    SDrawUniformsSDL Vertex;
    DrawUniformsDefault(&Vertex);
    GsScreenToClip(Vertex.ObjectToClip);
    Vertex.FogDepth[0] = pCamera->m_fFogScale;
    Vertex.FogDepth[1] = pCamera->m_fFogAdd;
    SFragmentUniformsSDL Fragment;
    GsToDrawState(&Gs, &pBatch->State[0], &Fragment, &pBatch->lFixAlpha);
    pBatch->State[0].lAlphaFail = DRAW_ALPHA_FAIL_NONE;
    pBatch->lUniforms[0] = DrawListAddUniforms(pList, &Vertex, &Fragment);
    pBatch->State[1] = pBatch->State[0];
    pBatch->State[1].bDepthWrite = 0;
    Fragment.AlphaTest[0] = static_cast<float>(GRASS_ALPHA_TEST_LEQUAL);
    pBatch->lUniforms[1] = DrawListAddUniforms(pList, &Vertex, &Fragment);
    pBatch->lSampler = GsSampler(&Gs, bLinear);
}

void ZOldViewSDL::DrawGrass(const ZSortEntry *pEntry)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst->DrawEntry();
    ZGeomViewEntry *pGeomViewEntry = pPrimInst->m_pGeomViewEntry;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry || !pGeomViewEntry || !pGeomViewEntry->DrawEntry())
        return;
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pGeomViewEntry->m_pCameraViewEntry);
    const SScatterHeader *pScatter = static_cast<const SScatterHeader *>(static_cast<const SPrims *>(pPrimInstDraw->m_pPrimDrawEntry->m_pPrim));
    if (!pCamera || (pScatter->lDrawMode & 0x800000))
        return;
    const uint8 *pMaster = static_cast<const uint8 *>(static_cast<const void *>(ResolvePrim(pScatter->lMasterPrim)));
    const uint8 *pDistribution = static_cast<const uint8 *>(static_cast<const void *>(ResolvePrim(pScatter->lDistributionPrim)));
    if (!pMaster || !pDistribution)
        return;
    SDrawListSDL *pList = DrawList();
    SGrassSetupSDL Setup;
    SDL_zero(Setup);
    Setup.pScatter = pScatter;
    Setup.fDrawDistance = pScatter->fDrawDist * pCamera->m_fDrawDistanceScale;
    Setup.pMasterTiles = static_cast<const SGrassMasterTileSDL *>(static_cast<const void *>(pMaster));
    Setup.pObjects = pMaster + GRASS_MASTER_TILES * sizeof(SGrassMasterTileSDL);
    Setup.pDistribution = pDistribution;
    ZGeomDrawEntry *pGeomDraw = pGeomViewEntry->DrawEntry();
    const ZMatrix *pRoot = &pGeomDraw->m_RootMatrix;
    static const bool s_bTraceScatter = SDL_getenv("OPENBLOOD_TRACE_SCATTER") != 0;
    if (s_bTraceScatter) {
        static const ZGeomDrawEntry *s_apTraced[64];
        static uint32 s_lNrTraced;
        bool bTraced = false;
        for (uint32 i = 0; i != s_lNrTraced; i++)
            bTraced = bTraced || s_apTraced[i] == pGeomDraw;
        if (!bTraced && s_lNrTraced != 64) {
            s_apTraced[s_lNrTraced++] = pGeomDraw;
            SDL_Log("scatter: %s at %.0f %.0f %.0f, %u x %u tiles, %u objects, texture %u, draw distance %.0f, colours %06x %06x, alpha reference %u, %d lights",
                pGeomDraw->m_pBaseGeom ? pGeomDraw->m_pBaseGeom->Name() : "?", pRoot->p0[0], pRoot->p0[1], pRoot->p0[2], pScatter->lTileX,
                pScatter->lTileZ, pScatter->lObjsInMaster, pScatter->lTextureId, pScatter->fDrawDist, pScatter->lColorA, pScatter->lColorB,
                pScatter->lAlphaRef, pCamera->m_ScatterLight.lNumLights);
        }
    }
    SDL_memcpy(Setup.ObjectToRoot, pRoot->m0[0], 9 * sizeof(float));
    SDL_memcpy(&Setup.ObjectToRoot[9], pRoot->p0, 3 * sizeof(float));
    GrassToObject(Setup.vCamera, pCamera->m_CameraToRoot.p0, Setup.ObjectToRoot);
    float ObjectToRoot44[16];
    mload44(ObjectToRoot44, pRoot);
    mmmul44(Setup.ObjectToScreen, ObjectToRoot44, pCamera->m_RootToScreen);
    SDL_memcpy(Setup.RootToCamera, pCamera->m_RootToCamera44, sizeof(Setup.RootToCamera));
    float fFocalX = pCamera->m_CameraToScreen[0];
    float fFocalY = -pCamera->m_CameraToScreen[5];
    Setup.fHalfWidth = pScatter->fWidth * fFocalX * 0.5f;
    Setup.fHeight = pScatter->fHeight * fFocalY;
    Setup.fRandomHeight = pScatter->fRandomHeight * fFocalY;
    // The scatter's own screen culling follows the picture's width (wider in
    // widescreen).
    Setup.fTanX = fFocalX != 0.0f ? (GpuView().fWidth * 0.5f) / SDL_fabsf(fFocalX) : 1.0f;
    Setup.fTanY = fFocalY != 0.0f ? (GPU_TARGET_HEIGHT * 0.5f) / SDL_fabsf(fFocalY) : 1.0f;
    Setup.fNear = 0.0f;
    GrassColorBytes(Setup.vColorA, pScatter->lColorA);
    GrassColorBytes(Setup.vColorB, pScatter->lColorB);
    uint32 lTypes = pScatter->lBillboardTypes ? pScatter->lBillboardTypes : 1;
    float fStep = 1.0f / static_cast<float>(lTypes);
    for (uint32 t = 0; t != GRASS_FLIPPED_BILLBOARDS; t++) {
        Setup.aBillboardU[t][0] = static_cast<float>(t) * fStep;
        Setup.aBillboardU[t][1] = static_cast<float>(t + 1) * fStep;
        Setup.aBillboardU[t + GRASS_FLIPPED_BILLBOARDS][0] = Setup.aBillboardU[t][1];
        Setup.aBillboardU[t + GRASS_FLIPPED_BILLBOARDS][1] = Setup.aBillboardU[t][0];
    }
    GrassLights(&Setup.Lights, pCamera, Setup.ObjectToRoot);
    SGrassBatchSDL *pBatch = &s_GrassBatch;
    pBatch->lNrQuads = 0;
    ZTextureDrawEntry *pTextureDrawEntry = pPrimInstDraw->TextureDrawEntry();
    bool bLinear = true;
    pBatch->pTexture = pTextureDrawEntry ? TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear) : 0;
    GrassStates(pBatch, pList, pScatter, pCamera, m_lRGBAMask, bLinear);
    int32 lSubGridX = (pScatter->lTileX + 7) >> 3;
    int32 lSubGridZ = (pScatter->lTileZ + 7) >> 3;
    const SScatterTileVertex *pTiles = static_cast<const SScatterTileVertex *>(static_cast<const void *>(pScatter + 1));
    for (int32 lSubZ = 0; lSubZ < lSubGridZ; lSubZ++) {
        int32 lStopZ = SDL_min(static_cast<int32>(pScatter->lTileZ) - lSubZ * GRASS_SUBGRID, static_cast<int32>(GRASS_SUBGRID));
        for (int32 lSubX = 0; lSubX < lSubGridX; lSubX++) {
            int32 lStopX = SDL_min(static_cast<int32>(pScatter->lTileX) - lSubX * GRASS_SUBGRID, static_cast<int32>(GRASS_SUBGRID));
            float Header[3];
            SDL_memcpy(Header, pTiles, sizeof(Header));
            pTiles += 2;
            uint32 lNrVertices = static_cast<uint32>((lStopX + 1) * (lStopZ + 1));
            uint32 lVertexQuads = (lNrVertices * sizeof(SScatterTileVertex) + 15) / 16;
            GrassSubGrid(pList, &Setup, Header, static_cast<uint32>(lStopX), static_cast<uint32>(lStopZ), pTiles);
            pTiles += lVertexQuads * 2;
        }
    }
    GrassFlush(pList);
}
