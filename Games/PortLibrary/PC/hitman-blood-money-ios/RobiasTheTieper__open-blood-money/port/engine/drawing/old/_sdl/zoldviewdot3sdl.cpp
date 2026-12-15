#include "engine/drawing/old/_sdl/zoldviewsdl.h"
#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include "engine/drawing/old/_sdl/gsstatesdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/drawing/old/_sdl/rendermathsdl.h"
#include "engine/drawing/old/_sdl/shaderssdl.h"
#include "engine/drawing/old/_sdl/texturesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/drawing/old/ztexturebase.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "engine/enginedata/enginedatabase.h"
#include "engine/geomsbase/zroom.h"
#include "engine/zstdlib/zbasegeom.h"
#include "engine/zstdlib/zmath.h"

enum {
    DOT3_PRIM_TYPE = 6,
    DOT3_DRAWMODE_HIDDEN = 0x800000,
    DOT3_CACHE_INITIAL = 256,
    DOT3_COLOR_MASK_RGB = 0x7,
    DOT3_COLOR_MASK_ALPHA = 0x8,
    DOT3_WHITE = 0x80,
};

enum EDot3Pass {
    DOT3_PASS_DIFFUSE_DOTS = 0,
    DOT3_PASS_DIFFUSE_SCALED = 1,
    DOT3_PASS_DIFFUSE_PLAIN = 2,
    DOT3_PASS_SPECULAR_DOTS = 3,
    DOT3_PASS_SPECULAR = 4
};

static const float DOT3_MAX_COLOR = 2.0f;
static const float DOT3_MAX_SCALE = 1.3f;
static const float DOT3_MIN_COLOR = 0.00001f;
static const float DOT3_SPECULAR_SCALE = 1.0f / 256.0f;

struct SDot3MeshSDL {
    const SPrims *pPrim;
    bool bReady;
    SPrimDecodeVertex *pVertices;
    uint16 *pIndices;
    SPrimDecodeSubMesh *pSubMeshes;
    uint32 lNrSubMeshes;
    uint32 lNrVertices;
};

struct SDot3VertexSDL {
    uint8 aDiffuse[4];
    uint8 aSpecular[4];
    uint8 aLight[4];
    uint8 aHalf[4];
};

static SDot3MeshSDL *s_pDot3Meshes;
static uint32 s_lDot3Capacity;
static uint32 s_lDot3Count;
static uint32 s_lDot3Generation;
static SDot3VertexSDL *s_pDot3Vertices;
static uint32 s_lDot3VertexCapacity;

static uint8 Dot3Shader()
{
    static const uint8 s_lShader = ShaderIndexSDL("dot3");
    return s_lShader;
}

static void ReleaseDot3Mesh(SDot3MeshSDL *pMesh)
{
    SDL_free(pMesh->pVertices);
    SDL_free(pMesh->pIndices);
    SDL_free(pMesh->pSubMeshes);
    SDL_zerop(pMesh);
}

static void Dot3CacheReset()
{
    for (uint32 i = 0; i != s_lDot3Capacity; i++) {
        if (s_pDot3Meshes[i].pPrim)
            ReleaseDot3Mesh(&s_pDot3Meshes[i]);
    }
    s_lDot3Count = 0;
    s_lDot3Generation = MeshCacheGeneration();
}

static bool BuildDot3Mesh(SDot3MeshSDL *pMesh)
{
    const SPrimStripsPS2 *pStrips = reinterpret_cast<const SPrimStripsPS2 *>(pMesh->pPrim);
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQueryStrips(pStrips, &Sizes) || !Sizes.lNrVertices || !Sizes.lNrIndices)
        return false;
    SPrimDecodeMesh Decoded;
    if (!PrimDecodeStripsAlloc(pStrips, &Sizes, &Decoded))
        return false;
    pMesh->pVertices = Decoded.pVertices;
    pMesh->pIndices = Decoded.pIndices;
    pMesh->pSubMeshes = Decoded.pSubMeshes;
    pMesh->lNrSubMeshes = Decoded.Used.lNrSubMeshes;
    pMesh->lNrVertices = Decoded.Used.lNrVertices;
    return true;
}

static const SDot3MeshSDL *Dot3MeshForDraw(const SPrims *pPrim)
{
    if (s_lDot3Generation != MeshCacheGeneration())
        Dot3CacheReset();
    if (!PtrTableReserveSDL(&s_pDot3Meshes, &s_lDot3Capacity, s_lDot3Count, DOT3_CACHE_INITIAL, &SDot3MeshSDL::pPrim))
        return 0;
    SDot3MeshSDL *pMesh = PtrTableSlotSDL(s_pDot3Meshes, s_lDot3Capacity, &SDot3MeshSDL::pPrim, pPrim);
    if (!pMesh->pPrim) {
        pMesh->pPrim = pPrim;
        s_lDot3Count++;
        pMesh->bReady = BuildDot3Mesh(pMesh);
    }
    if (!pMesh->bReady)
        DrawTraceReason("dot3: mesh failed");
    return pMesh->bReady ? pMesh : 0;
}

static SDot3VertexSDL *Dot3Scratch(uint32 lNrVertices)
{
    if (lNrVertices > s_lDot3VertexCapacity) {
        SDL_free(s_pDot3Vertices);
        s_pDot3Vertices = static_cast<SDot3VertexSDL *>(SDL_malloc(lNrVertices * 2 * sizeof(SDot3VertexSDL)));
        // A failed allocation keeps no capacity, so the next call tries again.
        s_lDot3VertexCapacity = s_pDot3Vertices ? lNrVertices * 2 : 0;
    }
    return s_pDot3Vertices;
}

static uint8 PackUnit(float fValue)
{
    float fByte = (fValue * 0.5f + 0.5f) * 255.0f + 0.5f;
    return static_cast<uint8>(fByte < 0.0f ? 0.0f : (fByte > 255.0f ? 255.0f : fByte));
}

static void InvertRigid(ZMatrix *pRootToObject, const ZMatrix *pObjectToRoot)
{
    tmat(pRootToObject->m0[0], pObjectToRoot->m0[0]);
    vmtmul(pRootToObject->p0, pObjectToRoot->p0, pObjectToRoot->m0[0]);
    vneg(pRootToObject->p0);
}

static void TransformPoint(float *pOut, const float *pPoint, const ZMatrix *pMatrix)
{
    vmmul(pOut, pPoint, pMatrix->m0[0]);
    for (uint32 c = 0; c != 3; c++)
        pOut[c] += pMatrix->p0[c];
}

static void LightVertex(const SDot3LightingSDL *pLighting, const SPrimDecodeVertex *pVertex, bool bNormalMap, float *pDirection, float *pColor)
{
    const float *pNormal = pVertex->vNormal;
    if (!pLighting->bEnvironment && !pLighting->lNrLights) {
        for (uint32 c = 0; c != 3; c++) {
            pDirection[c] = pNormal[c];
            pColor[c] = 1.0f;
        }
        RenderNormalize3(pDirection);
        return;
    }
    LightsDot3Vertex(pLighting, pVertex->vPosition, pNormal, pDirection, pColor);
    for (uint32 c = 0; c != 3; c++)
        pColor[c] = pColor[c] < DOT3_MAX_COLOR ? pColor[c] : DOT3_MAX_COLOR;
    if (!RenderNormalize3(pDirection) || !bNormalMap)
        return;
    float fFacingLight = RenderDot3(pNormal, pDirection);
    fFacingLight = fFacingLight < 0.0f ? 0.0f : (fFacingLight > 1.0f ? 1.0f : fFacingLight);
    float fScale = DOT3_MAX_SCALE;
    if (fFacingLight > 0.0f && 1.0f / fFacingLight < fScale)
        fScale = 1.0f / fFacingLight;
    float fBrightest = SDL_max(SDL_max(pColor[0], pColor[1]), SDL_max(pColor[2], DOT3_MIN_COLOR));
    if (DOT3_MAX_COLOR / fBrightest < fScale)
        fScale = DOT3_MAX_COLOR / fBrightest;
    for (uint32 c = 0; c != 3; c++)
        pColor[c] *= fScale;
}

static void TangentVector(const SPrimDecodeVertex *pVertex, const float *pVector, uint8 *pOut)
{
    float Tangent[3] = { pVertex->vTangent[0], pVertex->vTangent[1], pVertex->vTangent[2] };
    float BiNormal[3] = { pVertex->vBiNormal[0], pVertex->vBiNormal[1], pVertex->vBiNormal[2] };
    float Normal[3] = { pVertex->vNormal[0], pVertex->vNormal[1], pVertex->vNormal[2] };
    RenderNormalize3(Tangent);
    RenderNormalize3(BiNormal);
    RenderNormalize3(Normal);
    pOut[0] = PackUnit(RenderDot3(Tangent, pVector));
    pOut[1] = PackUnit(RenderDot3(BiNormal, pVector));
    pOut[2] = PackUnit(RenderDot3(Normal, pVector));
    pOut[3] = 0xff;
}

static void LightVertices(const SDot3MeshSDL *pMesh, const SDot3LightingSDL *pLighting, const float *pEye, bool bNormalMap, SDot3VertexSDL *pOut)
{
    for (uint32 v = 0; v != pMesh->lNrVertices; v++) {
        const SPrimDecodeVertex *pVertex = &pMesh->pVertices[v];
        float Direction[3];
        float Color[3];
        LightVertex(pLighting, pVertex, bNormalMap, Direction, Color);
        for (uint32 c = 0; c != 3; c++) {
            pOut[v].aDiffuse[c] = RenderColorByte(pVertex->aColor[c] * Color[c]);
            pOut[v].aSpecular[c] = RenderColorByte(DOT3_WHITE * Color[c]);
        }
        pOut[v].aDiffuse[3] = pVertex->aColor[3];
        pOut[v].aSpecular[3] = DOT3_WHITE;
        float Half[3];
        for (uint32 c = 0; c != 3; c++)
            Half[c] = pEye[c] - pVertex->vPosition[c];
        RenderNormalize3(Half);
        for (uint32 c = 0; c != 3; c++)
            Half[c] += Direction[c];
        RenderNormalize3(Half);
        TangentVector(pVertex, Direction, pOut[v].aLight);
        TangentVector(pVertex, Half, pOut[v].aHalf);
    }
}

static const uint8 *PassColor(const SDot3VertexSDL *pVertex, uint32 lPass)
{
    switch (lPass) {
    case DOT3_PASS_DIFFUSE_DOTS:
        return pVertex->aLight;
    case DOT3_PASS_SPECULAR_DOTS:
        return pVertex->aHalf;
    case DOT3_PASS_SPECULAR:
        return pVertex->aSpecular;
    default:
        return pVertex->aDiffuse;
    }
}

static void PassState(uint32 lPass, SDrawStateSDL *pState)
{
    pState->bDepthWrite = 0;
    pState->bBlend = 0;
    pState->lColorMask = DOT3_COLOR_MASK_RGB;
    pState->lDepthTest = DRAW_DEPTH_GEQUAL;
    switch (lPass) {
    case DOT3_PASS_DIFFUSE_DOTS:
        pState->bDepthWrite = 1;
        pState->lColorMask = DOT3_COLOR_MASK_ALPHA;
        pState->lShader = Dot3Shader();
        break;
    case DOT3_PASS_SPECULAR_DOTS:
        pState->lColorMask = DOT3_COLOR_MASK_ALPHA;
        pState->lShader = Dot3Shader();
        break;
    case DOT3_PASS_DIFFUSE_SCALED:
        pState->bBlend = 1;
        pState->lBlendA = GS_BLEND_SOURCE;
        pState->lBlendB = GS_BLEND_ZERO;
        pState->lBlendC = GS_BLEND_DEST_ALPHA;
        pState->lBlendD = GS_BLEND_ZERO;
        break;
    case DOT3_PASS_SPECULAR:
        pState->bBlend = 1;
        pState->lBlendA = GS_BLEND_SOURCE;
        pState->lBlendB = GS_BLEND_ZERO;
        pState->lBlendC = GS_BLEND_DEST_ALPHA;
        pState->lBlendD = GS_BLEND_DEST;
        break;
    default:
        pState->bDepthWrite = 1;
        break;
    }
}

static SDL_GPUTexture *TextureById(SDrawListSDL *pList, uint32 lTextureId, uint32 *pSampler)
{
    ZTextureBase *pTexture = lTextureId ? g_pRenderDll->GetTexture(lTextureId) : 0;
    bool bLinear = true;
    SDL_GPUTexture *pGpuTexture = pTexture ? TextureForDraw(pList, pTexture, &bLinear) : 0;
    *pSampler = bLinear ? DRAW_SAMPLER_LINEAR_REPEAT : DRAW_SAMPLER_POINT_REPEAT;
    return pGpuTexture;
}

void ZOldViewSDL::DrawDot3Pass(const ZSortEntry *pEntry, const SDot3MeshSDL *pMesh, const SDot3VertexSDL *pLit, uint32 lPass, SDL_GPUTexture *pTexture, uint32 lSampler)
{
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    const SPrimStripsDot3PS2 *pPrim = static_cast<const SPrimStripsDot3PS2 *>(pMesh->pPrim);
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry);
    bool bDots = lPass == DOT3_PASS_DIFFUSE_DOTS || lPass == DOT3_PASS_SPECULAR_DOTS;
    // The dot3 depth bias (Dot3BiasScale in zoldviewsdl.cpp): just nearer than
    // a bias 0 strip, so a dot3 surface over a coplanar strips surface wins as
    // on the PS2, without hiding posters hung in front of normal-mapped walls.
    SDrawUniformsSDL Vertex;
    StripsUniforms(pPrimInst->m_pGeomViewEntry, pCamera, pPrim, bDots ? 0 : pPrimInst->DrawEntry()->TextureDrawEntry(), &Vertex, true);
    SGsStateSDL Gs;
    GsCalcMaterialState(&Gs, GsRoomFogColor(), pPrim->lDrawMode, pPrim->lType, pPrim->lTextureId, 0, true);
    SFragmentUniformsSDL Fragment;
    SDrawStateSDL State;
    uint32 lFixAlpha;
    GsToDrawState(&Gs, &State, &Fragment, &lFixAlpha);
    State.lAlphaFail = DRAW_ALPHA_FAIL_NONE;
    PassState(lPass, &State);
    // VU_dot3render runs backface_culling over every batch (strip_adc_distrib,
    // unconditionally) before it kicks the passes. A floor slab reused upside
    // down as the ceiling of the room below is therefore invisible from above;
    // drawn, it fought the floor and showed through dark, lit from beneath.
    State.lCull = DRAW_CULL_BACK;
    SDL_zero(Fragment.AlphaTest);
    if (bDots) {
        Fragment.AlphaTest[0] = lPass == DOT3_PASS_SPECULAR_DOTS ? 1.0f : 0.0f;
        Fragment.AlphaTest[1] = pTexture ? 0.0f : 1.0f;
    } else {
        Fragment.Modulate[0] = pTexture ? 1.0f : 0.0f;
    }
    if (lPass == DOT3_PASS_SPECULAR) {
        for (uint32 c = 0; c != 3; c++)
            Vertex.ColorScale[c] = static_cast<float>((pPrim->lSpecularColor >> (c * 8)) & 0xff) * DOT3_SPECULAR_SCALE;
        Vertex.ColorScale[3] = 1.0f;
        Fragment.FogColor[0] = 0.0f;
        Fragment.FogColor[1] = 0.0f;
        Fragment.FogColor[2] = 0.0f;
    }
    SDrawListSDL *pList = DrawList();
    uint32 lUniforms = DrawListAddUniforms(pList, &Vertex, &Fragment);
    for (uint32 i = 0; i != pMesh->lNrSubMeshes; i++) {
        const SPrimDecodeSubMesh *pSubMesh = &pMesh->pSubMeshes[i];
        if (pSubMesh->lFlags & PRIMDECODE_HIDDEN || !pSubMesh->lNrIndices)
            continue;
        SDrawVertexSDL *pOut = DrawListAddVertices(pList, &State, pTexture, lSampler, lUniforms, lFixAlpha, pSubMesh->lNrIndices);
        if (!pOut)
            return;
        const uint16 *pIndices = &pMesh->pIndices[pSubMesh->lFirstIndex];
        for (uint32 n = 0; n != pSubMesh->lNrIndices; n++) {
            uint32 lVertex = pSubMesh->lFirstVertex + pIndices[n];
            const SPrimDecodeVertex *pVertex = &pMesh->pVertices[lVertex];
            pOut[n].Position[0] = pVertex->vPosition[0];
            pOut[n].Position[1] = pVertex->vPosition[1];
            pOut[n].Position[2] = pVertex->vPosition[2];
            pOut[n].Position[3] = 1.0f;
            pOut[n].UV[0] = pVertex->vUV[0];
            pOut[n].UV[1] = pVertex->vUV[1];
            SDL_memcpy(pOut[n].Color, PassColor(&pLit[lVertex], lPass), 4);
        }
    }
}

void ZOldViewSDL::DrawNormalMapped(const ZSortEntry *pEntry)
{
    // PC-data mode with pc_shading: the PC Standard material (zoldviewpcmaterialsdl.cpp).
    if (DrawPcMaterial(pEntry))
        return;
    ZPrimInstViewEntry *pPrimInst = pEntry->m_pPrimInstViewEntry;
    ZPrimInstDrawEntry *pPrimInstDraw = pPrimInst ? pPrimInst->DrawEntry() : 0;
    if (!pPrimInstDraw || !pPrimInstDraw->m_pPrimDrawEntry || !pPrimInst->m_pGeomViewEntry || !pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry)
        return;
    const SPrims *pPrimBase = pPrimInstDraw->m_pPrimDrawEntry->m_pPrim;
    if (!pPrimBase || pPrimBase->lType != DOT3_PRIM_TYPE)
        return;
    const SPrimStripsDot3PS2 *pPrim = static_cast<const SPrimStripsDot3PS2 *>(static_cast<const void *>(pPrimBase));
    if (pPrim->lDrawMode & DOT3_DRAWMODE_HIDDEN)
        return;
    const SDot3MeshSDL *pMesh = Dot3MeshForDraw(pPrimBase);
    ZGeomDrawEntry *pGeomDraw = pPrimInst->m_pGeomViewEntry->DrawEntry();
    if (!pMesh || !pGeomDraw)
        return;
    ZCameraViewEntrySDL *pCamera = static_cast<ZCameraViewEntrySDL *>(pPrimInst->m_pGeomViewEntry->m_pCameraViewEntry);
    const float *pEyeRoot = pCamera->m_CameraToRoot.p0;
    float Delta[3];
    for (uint32 c = 0; c != 3; c++)
        Delta[c] = pEyeRoot[c] - pGeomDraw->m_RootMatrix.p0[c];
    float fDistanceSq = RenderDot3(Delta, Delta);
    SDrawListSDL *pList = DrawList();
    uint32 lNormalSampler;
    uint32 lSpecularSampler;
    SDL_GPUTexture *pNormalMap = pPrim->fDisableDot3AtDistSq < fDistanceSq ? 0 : TextureById(pList, pPrim->lNormalMapId, &lNormalSampler);
    SDL_GPUTexture *pSpecularMap = pPrim->fDisableSpecularAtDistSq < fDistanceSq ? 0 : TextureById(pList, pPrim->lSpecularMapId, &lSpecularSampler);
    ZMatrix *pObjectToRoot = pGeomDraw->m_pOverrideMatrix ? pGeomDraw->m_pOverrideMatrix : &pGeomDraw->m_RootMatrix;
    ZMatrix RootToObject;
    InvertRigid(&RootToObject, pObjectToRoot);
    SLightSetSDL Environment;
    SDL_zero(Environment);
    const SLightSetSDL *pSet = LightsForGeom(pGeomDraw);
    if (!pSet) {
        LightsEnvironment(pGeomDraw, &Environment);
        pSet = &Environment;
    }
    SDot3LightingSDL Lighting;
    LightsDot3Setup(pSet, pObjectToRoot, &Lighting);
    float Eye[3];
    TransformPoint(Eye, pEyeRoot, &RootToObject);
    SDot3VertexSDL *pLit = Dot3Scratch(pMesh->lNrVertices);
    if (!pLit)
        return;
    LightVertices(pMesh, &Lighting, Eye, pNormalMap != 0, pLit);
    ZTextureDrawEntry *pTextureDrawEntry = pPrimInstDraw->TextureDrawEntry();
    bool bLinear = true;
    SDL_GPUTexture *pDiffuse = pTextureDrawEntry && pTextureDrawEntry->m_pTexture ? TextureForDraw(pList, pTextureDrawEntry->m_pTexture, &bLinear) : 0;
    uint32 lDiffuseSampler = bLinear ? DRAW_SAMPLER_LINEAR_REPEAT : DRAW_SAMPLER_POINT_REPEAT;
    if (pNormalMap) {
        DrawDot3Pass(pEntry, pMesh, pLit, DOT3_PASS_DIFFUSE_DOTS, pNormalMap, lNormalSampler);
        DrawDot3Pass(pEntry, pMesh, pLit, DOT3_PASS_DIFFUSE_SCALED, pDiffuse, lDiffuseSampler);
    } else {
        DrawDot3Pass(pEntry, pMesh, pLit, DOT3_PASS_DIFFUSE_PLAIN, pDiffuse, lDiffuseSampler);
    }
    if (pSpecularMap) {
        DrawDot3Pass(pEntry, pMesh, pLit, DOT3_PASS_SPECULAR_DOTS, pNormalMap, pNormalMap ? lNormalSampler : DRAW_SAMPLER_LINEAR_REPEAT);
        DrawDot3Pass(pEntry, pMesh, pLit, DOT3_PASS_SPECULAR, pSpecularMap, lSpecularSampler);
    }
}
