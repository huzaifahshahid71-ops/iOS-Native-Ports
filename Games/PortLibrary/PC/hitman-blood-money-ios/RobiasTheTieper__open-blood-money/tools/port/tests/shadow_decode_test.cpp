#include "engine/drawing/old/_sdl/shadowdecodesdl.h"
#include "engine/drawing/_ps2/zprimcontrolps2.h"
#include "openblood/crt.h"

SPrims *g_apPrimHandleToPointerTable[0xa000];

static const uint32 SHADOW_RECORD_SIZE = 0x60;

static char *LoadFile(const char *pPath, uint32 *pSize) {
    FILE *pFile = fopen(pPath, "rb");
    if (!pFile)
        return 0;
    fseek(pFile, 0, SEEK_END);
    long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    char *pBuffer = static_cast<char *>(malloc(lSize + 16));
    if (fread(pBuffer, 1, lSize, pFile) != static_cast<size_t>(lSize)) {
        fclose(pFile);
        free(pBuffer);
        return 0;
    }
    fclose(pFile);
    *pSize = static_cast<uint32>(lSize);
    return pBuffer;
}

static uint64 HashBytes(uint64 lHash, const void *pData, uint32 lSize) {
    const uint8 *pBytes = static_cast<const uint8 *>(pData);
    for (uint32 i = 0; i != lSize; i++) {
        lHash ^= pBytes[i];
        lHash *= 0x100000001b3ULL;
    }
    return lHash;
}

static uint64 HashMesh(const SShadowDecodeMesh *pMesh) {
    uint64 lHash = 0xcbf29ce484222325ULL;
    for (uint32 v = 0; v != pMesh->Used.lNrVertices; v++) {
        lHash = HashBytes(lHash, pMesh->pVertices[v].vPosition, sizeof(pMesh->pVertices[v].vPosition));
        lHash = HashBytes(lHash, &pMesh->pVertices[v].lIntensity, 1);
    }
    for (uint32 i = 0; i != pMesh->Used.lNrIndices; i++) {
        uint8 aBytes[2] = { static_cast<uint8>(pMesh->pIndices[i]), static_cast<uint8>(pMesh->pIndices[i] >> 8) };
        lHash = HashBytes(lHash, aBytes, 2);
    }
    return lHash;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s FILE.PRM\n", argv[0]);
        return 2;
    }
    uint32 lSize = 0;
    char *pBuffer = LoadFile(argv[1], &lSize);
    if (!pBuffer)
        return 2;
    const SPrimBufferHeader *pHeader = reinterpret_cast<const SPrimBufferHeader *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    for (uint32 lHandle = 1; lHandle < pHeader->lNumHandles; lHandle++) {
        if (pHandles[lHandle].lRefCount)
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pBuffer + pHandles[lHandle].lOffset);
    }
    uint32 lMeshes = 0;
    uint32 lFailures = 0;
    for (uint32 lHandle = 1; lHandle < pHeader->lNumHandles; lHandle++) {
        if (!pHandles[lHandle].lRefCount || pHandles[lHandle].lSize != SHADOW_RECORD_SIZE)
            continue;
        const SPrimShadowMesh *pShadow = ShadowDecodeRecord(lHandle);
        if (!pShadow)
            continue;
        lMeshes++;
        SShadowDecodeSizes Sizes;
        SShadowDecodeMesh Mesh;
        memset(&Mesh, 0, sizeof(Mesh));
        bool bDecoded = ShadowDecodeQuery(pShadow, &Sizes);
        if (bDecoded) {
            Mesh.pVertices = static_cast<SShadowDecodeVertex *>(malloc(Sizes.lNrVertices * sizeof(SShadowDecodeVertex)));
            Mesh.pIndices = static_cast<uint16 *>(malloc((Sizes.lNrIndices + 1) * sizeof(uint16)));
            Mesh.Capacity = Sizes;
            bDecoded = ShadowDecode(pShadow, &Mesh);
        }
        bool bCount = bDecoded && Mesh.Used.lNrIndices == pShadow->lNumTriangles * 3;
        if (!bCount)
            lFailures++;
        printf("%u %u %u %016llx%s\n", lHandle, Mesh.Used.lNrVertices, Mesh.Used.lNrIndices,
            static_cast<unsigned long long>(bDecoded ? HashMesh(&Mesh) : 0), bCount ? "" : " FAIL");
        free(Mesh.pVertices);
        free(Mesh.pIndices);
    }
    fprintf(stderr, "%s: %u shadow meshes, %u failures\n", argv[1], lMeshes, lFailures);
    free(pBuffer);
    return lFailures ? 1 : 0;
}
