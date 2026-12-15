#include "engine/drawing/old/_sdl/litmeshsdl.h"
#include "engine/drawing/old/_sdl/lightssdl.h"
#include "engine/drawing/old/_sdl/meshsdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/drawing/old/_sdl/rendersdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "engine/drawing/old/zolddrawbase.h"
#include "engine/zstdlib/zbasegeom.h"

enum {
    LITMESH_CACHE_INITIAL = 1024,
    LITMESH_PRIM_TYPE_STRIPS = 0,
    LITMESH_PRIM_TYPE_WIRE = 3,
    LITMESH_PRIM_TYPE_WIRE_STRIPS = 4,
    LITMESH_DRAWMODE_UNLIT = 0x8,
    LITMESH_DRAWMODE_LIT = 0x80,
    LITMESH_GEOM_FORCE_LIGHT = 0x8000,
    LITMESH_UNLIT_COLOR = 0x7f,
    LITMESH_WHITE = 0x80
};

static const float LITMESH_NORMAL_TO_VU = 63.0f / 64.0f;

struct SLitPrimSDL {
    const SPrims *pPrim;
    bool bReady;
    bool bDirty;
    uint32 lRevision;
    SPrimDecodeVertex *pVertices;
    uint32 lNrVertices;
};

struct SLitInstanceSDL {
    const ZPrimInstDrawEntry *pInstance;
    const SPrims *pPrim;
    uint8 *pLight;
    uint32 lNrVertices;
    SDL_GPUBuffer *pVertexBuffer;
    uint32 lBufferBytes;
    uint32 lLastDrawFrame;
    uint32 lRevision;
    bool bDirty;
};

static SLitPrimSDL *s_pLitPrims;
static uint32 s_lLitPrimCapacity;
static uint32 s_lLitPrimCount;
static SLitInstanceSDL *s_pLitInstances;
static uint32 s_lLitInstanceCapacity;
static uint32 s_lLitInstanceCount;
static uint32 s_lLitGeneration;

static SLitPrimSDL *LitPrimSlot(const SPrims *pPrim)
{
    return PtrTableSlotSDL(s_pLitPrims, s_lLitPrimCapacity, &SLitPrimSDL::pPrim, pPrim);
}

static SLitInstanceSDL *LitInstanceSlot(const ZPrimInstDrawEntry *pInstance)
{
    return PtrTableSlotSDL(s_pLitInstances, s_lLitInstanceCapacity, &SLitInstanceSDL::pInstance, pInstance);
}

void LitMeshCacheClear(SDL_GPUDevice *pDevice)
{
    for (uint32 i = 0; i != s_lLitPrimCapacity; i++)
        SDL_free(s_pLitPrims[i].pVertices);
    for (uint32 i = 0; i != s_lLitInstanceCapacity; i++) {
        SLitInstanceSDL *pLit = &s_pLitInstances[i];
        if (pLit->pVertexBuffer && pDevice)
            MeshRetireBuffer(pDevice, pLit->pVertexBuffer);
        SDL_free(pLit->pLight);
    }
    if (s_pLitPrims)
        SDL_memset(s_pLitPrims, 0, s_lLitPrimCapacity * sizeof(SLitPrimSDL));
    if (s_pLitInstances)
        SDL_memset(s_pLitInstances, 0, s_lLitInstanceCapacity * sizeof(SLitInstanceSDL));
    s_lLitPrimCount = 0;
    s_lLitInstanceCount = 0;
    s_lLitGeneration = MeshCacheGeneration();
}

static void CheckGeneration()
{
    if (s_lLitGeneration != MeshCacheGeneration())
        LitMeshCacheClear(RenderDeviceSDL());
}

static bool DecodeLitPrim(SLitPrimSDL *pLitPrim)
{
    const SPrimStripsPS2 *pStrips = reinterpret_cast<const SPrimStripsPS2 *>(pLitPrim->pPrim);
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQueryStrips(pStrips, &Sizes) || !Sizes.lNrVertices || !Sizes.lNrIndices)
        return false;
    SPrimDecodeMesh Decoded;
    if (!PrimDecodeStripsAlloc(pStrips, &Sizes, &Decoded))
        return false;
    SDL_free(Decoded.pSubMeshes);
    SDL_free(Decoded.pIndices);
    pLitPrim->pVertices = Decoded.pVertices;
    pLitPrim->lNrVertices = Decoded.Used.lNrVertices;
    return true;
}

void LitMeshChanged(const SPrims *pPrim)
{
    if (!pPrim || !s_lLitPrimCapacity)
        return;
    SLitPrimSDL *pEntry = LitPrimSlot(pPrim);
    if (pEntry->pPrim)
        pEntry->bDirty = true;
}

static const SLitPrimSDL *LitPrimForPrim(const SPrims *pPrim)
{
    if (!PtrTableReserveSDL(&s_pLitPrims, &s_lLitPrimCapacity, s_lLitPrimCount, LITMESH_CACHE_INITIAL, &SLitPrimSDL::pPrim))
        return 0;
    SLitPrimSDL *pLitPrim = LitPrimSlot(pPrim);
    if (!pLitPrim->pPrim) {
        pLitPrim->pPrim = pPrim;
        s_lLitPrimCount++;
        pLitPrim->bDirty = true;
    }
    if (pLitPrim->bDirty) {
        SDL_free(pLitPrim->pVertices);
        pLitPrim->pVertices = 0;
        pLitPrim->lRevision++;
        pLitPrim->bDirty = false;
        pLitPrim->bReady = DecodeLitPrim(pLitPrim);
    }
    return pLitPrim->bReady ? pLitPrim : 0;
}

bool LitMeshLightEnabled(const SPrims *pPrim)
{
    if (!pPrim || pPrim->lType != LITMESH_PRIM_TYPE_STRIPS)
        return false;
    const SPrimDrawSetup *pSetup = static_cast<const SPrimDrawSetup *>(pPrim);
    return !(pSetup->lDrawMode & LITMESH_DRAWMODE_UNLIT) && (pSetup->lDrawMode & LITMESH_DRAWMODE_LIT);
}

bool LitMeshPrim(const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw)
{
    if (!pPrim || (pPrim->lType != LITMESH_PRIM_TYPE_STRIPS && pPrim->lType != LITMESH_PRIM_TYPE_WIRE && pPrim->lType != LITMESH_PRIM_TYPE_WIRE_STRIPS))
        return false;
    return LitMeshLightEnabled(pPrim) || (pGeomDraw && pGeomDraw->m_pBaseGeom && (pGeomDraw->m_pBaseGeom->m_lControl & LITMESH_GEOM_FORCE_LIGHT));
}

uint32 LitMeshStaticLight(const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw)
{
    return LitMeshPrim(pPrim, pGeomDraw) ? LITMESH_UNLIT_COLOR : LITMESH_WHITE;
}

static SLitInstanceSDL *LitInstanceFor(const ZPrimInstDrawEntry *pInstance, const SPrims *pPrim, const SLitPrimSDL *pLitPrim)
{
    if (!PtrTableReserveSDL(&s_pLitInstances, &s_lLitInstanceCapacity, s_lLitInstanceCount, LITMESH_CACHE_INITIAL, &SLitInstanceSDL::pInstance))
        return 0;
    SLitInstanceSDL *pLit = LitInstanceSlot(pInstance);
    if (!pLit->pInstance) {
        pLit->pInstance = pInstance;
        s_lLitInstanceCount++;
    }
    if (pLit->pPrim != pPrim || pLit->lNrVertices != pLitPrim->lNrVertices) {
        SDL_free(pLit->pLight);
        pLit->pPrim = pPrim;
        pLit->lNrVertices = pLitPrim->lNrVertices;
        pLit->pLight = static_cast<uint8 *>(SDL_malloc(pLit->lNrVertices * 4));
        SDL_memset(pLit->pLight, LITMESH_UNLIT_COLOR, pLit->lNrVertices * 4);
        pLit->bDirty = true;
    }
    return pLit;
}

void LitMeshUpdate(const ZPrimInstDrawEntry *pInstance, const SPrims *pPrim, const ZGeomDrawEntry *pGeomDraw, const SLightSetSDL *pSet)
{
    CheckGeneration();
    const SLitPrimSDL *pLitPrim = LitPrimForPrim(pPrim);
    if (!pLitPrim)
        return;
    SLitInstanceSDL *pLit = LitInstanceFor(pInstance, pPrim, pLitPrim);
    if (!pLit)
        return;
    SStaticLightingSDL Lighting;
    LightsStaticSetup(pSet, &pGeomDraw->m_RootMatrix, &Lighting);
    for (uint32 v = 0; v != pLit->lNrVertices; v++) {
        const SPrimDecodeVertex *pVertex = &pLitPrim->pVertices[v];
        float Normal[3];
        for (uint32 c = 0; c != 3; c++)
            Normal[c] = pVertex->vNormal[c] * LITMESH_NORMAL_TO_VU;
        LightsStaticVertex(&Lighting, pVertex->vPosition, Normal, &pLit->pLight[v * 4]);
    }
    pLit->bDirty = true;
}

void LitMeshForgetInstance(const ZPrimInstDrawEntry *pInstance)
{
    CheckGeneration();
    if (!s_lLitInstanceCapacity)
        return;
    SLitInstanceSDL *pLit = LitInstanceSlot(pInstance);
    if (!pLit->pInstance)
        return;
    // The draw list may still reference this buffer. Keep it in the pool
    // slot for MeshUploadData to reuse or retire when the slot is reassigned.
    SDL_free(pLit->pLight);
    pLit->pPrim = 0;
    pLit->pLight = 0;
    pLit->lNrVertices = 0;
    pLit->bDirty = false;
}

static uint8 LitChannel(uint8 lLight, uint8 lColor)
{
    uint32 lValue = static_cast<uint32>(lLight) * lColor / LITMESH_WHITE;
    return static_cast<uint8>(lValue > 255 ? 255 : lValue);
}

SDL_GPUBuffer *LitMeshVertexBuffer(SDrawListSDL *pList, const ZPrimInstDrawEntry *pInstance, const SPrims *pPrim)
{
    CheckGeneration();
    if (!s_lLitInstanceCapacity)
        return 0;
    SLitInstanceSDL *pLit = LitInstanceSlot(pInstance);
    if (!pLit->pInstance || pLit->pPrim != pPrim)
        return 0;
    const SLitPrimSDL *pLitPrim = LitPrimForPrim(pPrim);
    if (!pLitPrim || pLitPrim->lNrVertices != pLit->lNrVertices)
        return 0;
    const bool bDrawnThisFrame = pLit->lLastDrawFrame == pList->pGpu->lFrame;
    pLit->lLastDrawFrame = pList->pGpu->lFrame;
    if (!pLit->bDirty && pLit->lRevision == pLitPrim->lRevision)
        return pLit->pVertexBuffer;
    pLit->bDirty = true;
    pLit->lRevision = pLitPrim->lRevision;
    SDrawVertexSDL *pVertices = static_cast<SDrawVertexSDL *>(SDL_malloc(pLit->lNrVertices * sizeof(SDrawVertexSDL)));
    for (uint32 v = 0; v != pLit->lNrVertices; v++) {
        const SPrimDecodeVertex *pIn = &pLitPrim->pVertices[v];
        SDrawVertexSDL *pOut = &pVertices[v];
        pOut->Position[0] = pIn->vPosition[0];
        pOut->Position[1] = pIn->vPosition[1];
        pOut->Position[2] = pIn->vPosition[2];
        pOut->Position[3] = 1.0f;
        pOut->UV[0] = pIn->vUV[0];
        pOut->UV[1] = pIn->vUV[1];
        for (uint32 c = 0; c != 3; c++)
            pOut->Color[c] = LitChannel(pLit->pLight[v * 4 + c], pIn->aColor[c]);
        pOut->Color[3] = pIn->aColor[3];
    }
    const uint32 lBytes = pLit->lNrVertices * sizeof(SDrawVertexSDL);
    pLit->bDirty = !MeshUploadData(pList, SDL_GPU_BUFFERUSAGE_VERTEX, pVertices, lBytes,
        &pLit->pVertexBuffer, &pLit->lBufferBytes, bDrawnThisFrame);
    SDL_free(pVertices);
    return pLit->bDirty ? 0 : pLit->pVertexBuffer;
}
