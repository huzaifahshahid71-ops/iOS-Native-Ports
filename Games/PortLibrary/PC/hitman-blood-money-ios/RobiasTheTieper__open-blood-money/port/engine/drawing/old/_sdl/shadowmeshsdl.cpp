#include "engine/drawing/old/_sdl/shadowmeshsdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"

static void ConvertShadowVertex(SDrawVertexSDL *pOut, const SShadowDecodeVertex *pIn)
{
    pOut->Position[0] = pIn->vPosition[0];
    pOut->Position[1] = pIn->vPosition[1];
    pOut->Position[2] = pIn->vPosition[2];
    pOut->Position[3] = pIn->vProjection[2];
    pOut->UV[0] = pIn->vProjection[0];
    pOut->UV[1] = pIn->vProjection[1];
    for (uint32 c = 0; c != 4; c++)
        pOut->Color[c] = pIn->lIntensity;
}

bool ShadowMeshBuild(SDrawListSDL *pList, SMeshSDL *pMesh)
{
    const SPrimShadowMesh *pShadow = static_cast<const SPrimShadowMesh *>(static_cast<const void *>(pMesh->pPrim));
    SShadowDecodeSizes Sizes;
    if (!ShadowDecodeQuery(pShadow, &Sizes) || !Sizes.lNrIndices)
        return false;
    SShadowDecodeMesh Decoded;
    SDL_zero(Decoded);
    Decoded.pVertices = static_cast<SShadowDecodeVertex *>(SDL_malloc(Sizes.lNrVertices * sizeof(SShadowDecodeVertex)));
    Decoded.pIndices = static_cast<uint16 *>(SDL_malloc(Sizes.lNrIndices * sizeof(uint16)));
    Decoded.Capacity = Sizes;
    SDrawVertexSDL *pVertices = 0;
    bool bUploaded = false;
    if (ShadowDecode(pShadow, &Decoded)) {
        pVertices = static_cast<SDrawVertexSDL *>(SDL_malloc(Decoded.Used.lNrVertices * sizeof(SDrawVertexSDL)));
        for (uint32 i = 0; i != Decoded.Used.lNrVertices; i++)
            ConvertShadowVertex(&pVertices[i], &Decoded.pVertices[i]);
        bUploaded = MeshQueueUpload(pList, SDL_GPU_BUFFERUSAGE_VERTEX, pVertices, Decoded.Used.lNrVertices * sizeof(SDrawVertexSDL), &pMesh->pVertexBuffer) &&
            MeshQueueUpload(pList, SDL_GPU_BUFFERUSAGE_INDEX, Decoded.pIndices, Decoded.Used.lNrIndices * sizeof(uint16), &pMesh->pIndexBuffer);
    }
    if (bUploaded) {
        pMesh->pSubMeshes = static_cast<SPrimDecodeSubMesh *>(SDL_calloc(1, sizeof(SPrimDecodeSubMesh)));
        pMesh->pSubMeshes->lType = SHADOWDECODE_PRIM_TYPE;
        pMesh->pSubMeshes->lNrVertices = Decoded.Used.lNrVertices;
        pMesh->pSubMeshes->lNrIndices = Decoded.Used.lNrIndices;
        pMesh->lNrSubMeshes = 1;
    }
    SDL_free(pVertices);
    SDL_free(Decoded.pVertices);
    SDL_free(Decoded.pIndices);
    return bUploaded;
}
