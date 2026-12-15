#include "engine/drawing/old/_sdl/skinmeshsdl.h"
#include "engine/drawing/old/_sdl/drawtracesdl.h"
#include "engine/drawing/old/_sdl/ptrtablesdl.h"
#include "engine/mods/_sdl/modglb.h"
#include <SDL3/SDL_stdinc.h>

enum ESkinMeshStateSDL {
    SKINMESH_STATE_READY = 1,
    SKINMESH_STATE_FAILED = 2
};

static const uint32 SKINMESH_CACHE_INITIAL = 1024;

static SSkinMeshSDL *s_pSkinMeshes;
static uint32 s_lSkinMeshCapacity;
static uint32 s_lSkinMeshCount;

void SkinMeshCacheClear()
{
    for (uint32 i = 0; i != s_lSkinMeshCapacity; i++) {
        SDL_free(s_pSkinMeshes[i].pVertices);
        SDL_free(s_pSkinMeshes[i].pIndices);
        SDL_zero(s_pSkinMeshes[i]);
    }
    s_lSkinMeshCount = 0;
}

static bool BuildSkinMesh(SSkinMeshSDL *pMesh)
{
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQueryStrips(pMesh->pPrim, &Sizes) || Sizes.lNrSubMeshes != 1 || !Sizes.lNrVertices || !Sizes.lNrIndices) {
        DrawTraceReason(Sizes.lNrSubMeshes != 1 ? "skin mesh: not one submesh" : "skin mesh: query failed or empty");
        return false;
    }
    SPrimDecodeMesh Decoded;
    if (!PrimDecodeStripsAlloc(pMesh->pPrim, &Sizes, &Decoded)) {
        DrawTraceReason("skin mesh: decode failed");
        return false;
    }
    pMesh->SubMesh = Decoded.pSubMeshes[0];
    SDL_free(Decoded.pSubMeshes);
    SPrimDecodeMesh Custom;
    if (ModModelsTryOverrideSkin(0, pMesh->pPrim, &pMesh->SubMesh, &Custom) && Custom.Used.lNrSubMeshes > 0) {
        SDL_free(Decoded.pVertices);
        SDL_free(Decoded.pIndices);
        pMesh->SubMesh = Custom.pSubMeshes[0];
        SDL_free(Custom.pSubMeshes);
        SDL_free(Custom.pKeyVertices);
        pMesh->pVertices = Custom.pVertices;
        pMesh->pIndices = Custom.pIndices;
        return true;
    }
    pMesh->pVertices = Decoded.pVertices;
    pMesh->pIndices = Decoded.pIndices;
    return true;
}

const SSkinMeshSDL *SkinMeshForDraw(const SPrimStripsPS2 *pPrim)
{
    if (!pPrim)
        return 0;
    if (!PtrTableReserveSDL(&s_pSkinMeshes, &s_lSkinMeshCapacity, s_lSkinMeshCount, SKINMESH_CACHE_INITIAL, &SSkinMeshSDL::pPrim))
        return 0;
    SSkinMeshSDL *pMesh = PtrTableSlotSDL(s_pSkinMeshes, s_lSkinMeshCapacity, &SSkinMeshSDL::pPrim, pPrim);
    if (!pMesh->pPrim) {
        pMesh->pPrim = pPrim;
        s_lSkinMeshCount++;
        pMesh->lState = BuildSkinMesh(pMesh) ? SKINMESH_STATE_READY : SKINMESH_STATE_FAILED;
    }
    if (pMesh->lState != SKINMESH_STATE_READY)
        DrawTraceReason("skin mesh: failed");
    return pMesh->lState == SKINMESH_STATE_READY ? pMesh : 0;
}
