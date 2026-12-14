#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_MESHSDL_H
#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_MESHSDL_H

#include "engine/drawing/old/_sdl/drawlistsdl.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"

struct SPrims;

enum {
    MESH_UPLOADS_INITIAL = 1024
};

enum EMeshStateSDL {
    MESH_STATE_EMPTY = 0,
    MESH_STATE_READY = 1,
    MESH_STATE_FAILED = 2
};

struct SMeshSDL {
    const SPrims *pPrim;
    uint8 lState;
    uint32 lLastDrawFrame;
    uint32 lVertexBytes;
    uint32 lIndexBytes;
    SDL_GPUBuffer *pVertexBuffer;
    SDL_GPUBuffer *pIndexBuffer;
    SPrimDecodeSubMesh *pSubMeshes;
    uint32 lNrSubMeshes;
};

struct SBufferUploadSDL {
    SDL_GPUBuffer *pBuffer;
    uint32 lOffset;
    uint32 lSize;
    bool bCycle;
};

struct SRetiredMeshBufferSDL;
struct SBufferUploadsSDL {
    SRetiredMeshBufferSDL *pRetired;
    SBufferUploadSDL *pPending;
    uint32 lNrPending;
    uint32 lCapacity;
    uint8 *pStaging;
    uint32 lStagingUsed;
    uint32 lStagingCapacity;
    SDL_GPUTransferBuffer *pTransfer;
    uint32 lTransferCapacity;
};

const SMeshSDL *MeshForDraw(SDrawListSDL *pList, const SPrims *pPrim);
bool MeshQueueUpload(SDrawListSDL *pList, SDL_GPUBufferUsageFlags Usage, const void *pData, uint32 lSize, SDL_GPUBuffer **ppBuffer);
bool MeshQueueUpdate(SDrawListSDL *pList, SDL_GPUBuffer *pBuffer, const void *pData, uint32 lSize, bool bCycle);
bool MeshUploadData(SDrawListSDL *pList, SDL_GPUBufferUsageFlags Usage, const void *pData, uint32 lSize,
    SDL_GPUBuffer **ppBuffer, uint32 *plCapacity, bool bDrawnThisFrame);
void MeshChanged(const SPrims *pPrim);
void MeshReleaseRetired(SDL_GPUDevice *pDevice, SBufferUploadsSDL *pUploads);
// A cache's buffer goes when the draw list no longer needs it: a draw recorded
// earlier in the frame may still bind it, or an upload queued for the frame
// still write it, and SDL destroyed a buffer released before then while they
// still used it (the crashes at a mission's start in the Vulkan backend's
// VULKAN_INTERNAL_RemoveMemoryUsedRegion). MeshRetireBuffer adds it to the
// retired list MeshRetireInto names, which DrawListReset releases once no
// upload is pending; without one it is released at once.
void MeshRetireInto(SBufferUploadsSDL *pUploads);
void MeshRetireBuffer(SDL_GPUDevice *pDevice, SDL_GPUBuffer *pBuffer);
void MeshCacheClear(SDL_GPUDevice *pDevice);
uint32 MeshCacheGeneration();
uint32 MeshCacheCount();
void MeshPreparePending(SDrawListSDL *pList);
void MeshUploadPending(SDrawListSDL *pList, SDL_GPUCopyPass *pCopy);
void MeshUploadsFree(SDL_GPUDevice *pDevice, SBufferUploadsSDL *pUploads);

#endif
