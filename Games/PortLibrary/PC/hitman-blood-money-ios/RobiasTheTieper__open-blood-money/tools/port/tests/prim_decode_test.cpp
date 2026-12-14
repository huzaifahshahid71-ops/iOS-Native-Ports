#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include "openblood/crt.h"

SPrims *g_apPrimHandleToPointerTable[0xa000];

struct SHashLine {
    uint32 lRoot;
    uint32 lIndex;
    uint32 lHandle;
    uint32 lNrVertices;
    uint32 lNrIndices;
    uint64 lHash;
    bool bFail;
};

struct STestCounts {
    uint32 lRoots;
    uint32 lSubMeshes;
    uint32 lMatched;
    uint32 lMismatched;
    uint32 lDecodeFailures;
    uint32 lExpectedFailures;
    uint32 lUnexpectedSuccess;
};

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

static void InstallPrimBuffer(char *pBuffer) {
    const SPrimBufferHeader *pHeader = reinterpret_cast<const SPrimBufferHeader *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    for (uint32 lHandle = 0; lHandle < pHeader->lNumHandles; lHandle++) {
        if (pHandles[lHandle].lRefCount)
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pBuffer + pHandles[lHandle].lOffset);
    }
    g_apPrimHandleToPointerTable[0] = 0;
}

static uint64 HashBytes(uint64 lHash, const void *pData, uint32 lSize) {
    const uint8 *pBytes = static_cast<const uint8 *>(pData);
    for (uint32 i = 0; i != lSize; i++) {
        lHash ^= pBytes[i];
        lHash *= 0x100000001b3ULL;
    }
    return lHash;
}

static uint64 HashU8(uint64 lHash, uint8 lValue) {
    return HashBytes(lHash, &lValue, 1);
}

static uint64 HashU16(uint64 lHash, uint16 lValue) {
    uint8 aBytes[2] = { static_cast<uint8>(lValue), static_cast<uint8>(lValue >> 8) };
    return HashBytes(lHash, aBytes, 2);
}

static uint64 HashU32(uint64 lHash, uint32 lValue) {
    uint8 aBytes[4] = { static_cast<uint8>(lValue), static_cast<uint8>(lValue >> 8), static_cast<uint8>(lValue >> 16), static_cast<uint8>(lValue >> 24) };
    return HashBytes(lHash, aBytes, 4);
}

static uint64 HashF32(uint64 lHash, float fValue) {
    uint32 lBits;
    memcpy(&lBits, &fValue, sizeof(lBits));
    return HashU32(lHash, lBits);
}

static uint64 HashVertex(uint64 lHash, const SPrimDecodeVertex *pVertex) {
    for (uint32 i = 0; i != 3; i++)
        lHash = HashF32(lHash, pVertex->vPosition[i]);
    for (uint32 i = 0; i != 3; i++)
        lHash = HashF32(lHash, pVertex->vNormal[i]);
    for (uint32 i = 0; i != 2; i++)
        lHash = HashF32(lHash, pVertex->vUV[i]);
    for (uint32 i = 0; i != 4; i++)
        lHash = HashU8(lHash, pVertex->aColor[i]);
    for (uint32 i = 0; i != 4; i++)
        lHash = HashU8(lHash, pVertex->aBoneIndex[i]);
    for (uint32 i = 0; i != 4; i++)
        lHash = HashU8(lHash, pVertex->aBoneWeight[i]);
    for (uint32 i = 0; i != 3; i++)
        lHash = HashF32(lHash, pVertex->vTangent[i]);
    for (uint32 i = 0; i != 3; i++)
        lHash = HashF32(lHash, pVertex->vBiNormal[i]);
    return lHash;
}

static uint64 HashSubMesh(const SPrimDecodeMesh *pMesh, const SPrimDecodeSubMesh *pSub) {
    uint64 lHash = 0xcbf29ce484222325ULL;
    lHash = HashU32(lHash, pSub->lPrim);
    lHash = HashU32(lHash, pSub->lMeshPrim);
    lHash = HashU16(lHash, pSub->lType);
    lHash = HashU8(lHash, pSub->lDrawDestination);
    lHash = HashU8(lHash, pSub->lPackType);
    lHash = HashU16(lHash, pSub->lTextureId);
    lHash = HashU16(lHash, pSub->lVariantId);
    lHash = HashU8(lHash, pSub->lLODControl);
    lHash = HashU8(lHash, pSub->lBias);
    lHash = HashU8(lHash, pSub->lRigidBoneId);
    lHash = HashU8(lHash, pSub->lZOffset);
    lHash = HashU8(lHash, pSub->lAlphaCutoff);
    lHash = HashU8(lHash, pSub->lNrChunks);
    lHash = HashU16(lHash, pSub->lNormalMapId);
    lHash = HashU16(lHash, pSub->lSpecularMapId);
    lHash = HashU32(lHash, pSub->lDrawMode);
    lHash = HashU32(lHash, pSub->lDiffuseColor);
    lHash = HashU32(lHash, pSub->lSpecularColor);
    lHash = HashU32(lHash, pSub->lTempHeader);
    lHash = HashU32(lHash, pSub->lColiBits);
    lHash = HashF32(lHash, pSub->fUVScale);
    lHash = HashF32(lHash, pSub->fDisableDot3AtDistSq);
    lHash = HashF32(lHash, pSub->fDisableSpecularAtDistSq);
    lHash = HashU32(lHash, pSub->lFlags);
    lHash = HashU32(lHash, pSub->lNrVertices);
    lHash = HashU32(lHash, pSub->lNrIndices);
    lHash = HashU16(lHash, pSub->lNrKeys);
    lHash = HashU16(lHash, pSub->lFrameStart);
    lHash = HashU16(lHash, pSub->lFrameEnd);
    lHash = HashU16(lHash, pSub->lFrameStep);
    for (uint32 v = 0; v != pSub->lNrVertices; v++)
        lHash = HashVertex(lHash, &pMesh->pVertices[pSub->lFirstVertex + v]);
    for (uint32 i = 0; i != pSub->lNrIndices; i++)
        lHash = HashU16(lHash, pMesh->pIndices[pSub->lFirstIndex + i]);
    for (uint32 v = 0; v != pSub->lNrKeys * pSub->lNrVertices; v++)
        lHash = HashVertex(lHash, &pMesh->pKeyVertices[pSub->lFirstKeyVertex + v]);
    return lHash;
}

static bool ReadHashLine(FILE *pFile, SHashLine *pLine) {
    char szLine[256];
    if (!fgets(szLine, sizeof(szLine), pFile))
        return false;
    memset(pLine, 0, sizeof(*pLine));
    char szHash[32];
    if (sscanf(szLine, "%u fail %u", &pLine->lRoot, &pLine->lHandle) == 2) {
        pLine->bFail = true;
        return true;
    }
    if (sscanf(szLine, "%u %u %u %u %u %31s", &pLine->lRoot, &pLine->lIndex, &pLine->lHandle, &pLine->lNrVertices, &pLine->lNrIndices, szHash) != 6)
        return false;
    pLine->lHash = strtoull(szHash, 0, 16);
    return true;
}

static void AllocateMesh(SPrimDecodeMesh *pMesh, const SPrimDecodeSizes *pSizes) {
    memset(pMesh, 0, sizeof(*pMesh));
    pMesh->Capacity = *pSizes;
    pMesh->pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc((pSizes->lNrSubMeshes + 1) * sizeof(SPrimDecodeSubMesh)));
    pMesh->pVertices = static_cast<SPrimDecodeVertex *>(malloc((pSizes->lNrVertices + 1) * sizeof(SPrimDecodeVertex)));
    pMesh->pIndices = static_cast<uint16 *>(malloc((pSizes->lNrIndices + 1) * sizeof(uint16)));
    pMesh->pKeyVertices = static_cast<SPrimDecodeVertex *>(malloc((pSizes->lNrKeyVertices + 1) * sizeof(SPrimDecodeVertex)));
}

static void FreeMesh(SPrimDecodeMesh *pMesh) {
    free(pMesh->pSubMeshes);
    free(pMesh->pVertices);
    free(pMesh->pIndices);
    free(pMesh->pKeyVertices);
}

static void CheckRoot(uint32 lRoot, const SHashLine *pLines, uint32 lNrLines, STestCounts *pCounts) {
    pCounts->lRoots++;
    SPrimDecodeSizes Sizes;
    bool bOk = PrimDecodeQuery(lRoot, &Sizes);
    if (pLines[0].bFail) {
        pCounts->lExpectedFailures++;
        if (bOk) {
            pCounts->lUnexpectedSuccess++;
            printf("root %u: python failed at %u, C++ decoded\n", lRoot, pLines[0].lHandle);
        }
        return;
    }
    if (!bOk) {
        pCounts->lDecodeFailures++;
        printf("root %u: C++ size query failed\n", lRoot);
        return;
    }
    SPrimDecodeMesh Mesh;
    AllocateMesh(&Mesh, &Sizes);
    if (!PrimDecode(lRoot, &Mesh)) {
        pCounts->lDecodeFailures++;
        printf("root %u: C++ decode failed\n", lRoot);
        FreeMesh(&Mesh);
        return;
    }
    if (Mesh.Used.lNrSubMeshes != lNrLines)
        printf("root %u: %u submeshes, python %u\n", lRoot, Mesh.Used.lNrSubMeshes, lNrLines);
    for (uint32 i = 0; i != lNrLines; i++) {
        pCounts->lSubMeshes++;
        if (i >= Mesh.Used.lNrSubMeshes) {
            pCounts->lMismatched++;
            continue;
        }
        const SPrimDecodeSubMesh *pSub = &Mesh.pSubMeshes[i];
        uint64 lHash = HashSubMesh(&Mesh, pSub);
        if (lHash == pLines[i].lHash && pSub->lPrim == pLines[i].lHandle) {
            pCounts->lMatched++;
            continue;
        }
        pCounts->lMismatched++;
        printf("root %u sub %u handle %u: C++ %u vertices %u indices %016llx, python %u %u %016llx\n", lRoot, i, pSub->lPrim, pSub->lNrVertices, pSub->lNrIndices, static_cast<unsigned long long>(lHash), pLines[i].lNrVertices, pLines[i].lNrIndices, static_cast<unsigned long long>(pLines[i].lHash));
    }
    FreeMesh(&Mesh);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("usage: prim_decode_test <file.PRM> <python hashes>\n");
        return 2;
    }
    uint32 lSize = 0;
    char *pBuffer = LoadFile(argv[1], &lSize);
    FILE *pHashes = fopen(argv[2], "r");
    if (!pBuffer || !pHashes) {
        printf("cannot open inputs\n");
        return 2;
    }
    InstallPrimBuffer(pBuffer);
    STestCounts Counts;
    memset(&Counts, 0, sizeof(Counts));
    static SHashLine aLines[4096];
    uint32 lNrLines = 0;
    SHashLine Line;
    bool bMore = ReadHashLine(pHashes, &Line);
    while (bMore) {
        aLines[0] = Line;
        lNrLines = 1;
        while ((bMore = ReadHashLine(pHashes, &Line)) && Line.lRoot == aLines[0].lRoot && lNrLines != 4096)
            aLines[lNrLines++] = Line;
        CheckRoot(aLines[0].lRoot, aLines, lNrLines, &Counts);
    }
    fclose(pHashes);
    free(pBuffer);
    printf("%s: roots %u, submeshes %u, matched %u, mismatched %u, C++ failures %u, python failures %u (C++ decoded %u of them)\n", argv[1], Counts.lRoots, Counts.lSubMeshes, Counts.lMatched, Counts.lMismatched, Counts.lDecodeFailures, Counts.lExpectedFailures, Counts.lUnexpectedSuccess);
    return Counts.lMismatched || Counts.lDecodeFailures ? 1 : 0;
}
