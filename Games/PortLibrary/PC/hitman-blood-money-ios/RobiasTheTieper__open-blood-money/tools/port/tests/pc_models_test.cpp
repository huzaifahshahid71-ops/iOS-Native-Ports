// Merges the PC LOD 0 character meshes into PS2 scene prims with
// PcMergeCharacterModels (pc_models, pcmodels.h), installs the result the way
// ZRenderBaseDll::InstallPrimBuffer does and checks it with the port's PS2
// strip decoder (primdecodesdl.cpp):
//
//   - every PS2 block keeps its handle; only bone strips records (LOD mask,
//     chain link), variant lists and variant arrays change;
//   - every PS2 skinned chain still decodes, and so does every variant list;
//   - LOD 1 (mask bit 1) draws the same triangles as before in every chain
//     and variant list, and LOD 0 (bit 0) at least as many;
//   - every vertex of every skinned chain is weighted to a PS2 bone, and its
//     weights add up to 255.
//
//   pc_models_test [-v] PS2.PRM PC.PRM [PS2.PRM PC.PRM ...]   (the PC .MAT is the PC .PRM's sibling)
//   pc_models_test [-v] --pc PC.PRM...    (PC-data mode: the LOD 0 and LOD 1 triangles of each skinned chain PcConvertPrims writes)
//
// Build (from the repository root):
//   zig c++ -target x86_64-windows-gnu -O2 -DNON_MATCHING -fsigned-char -fno-strict-aliasing
//       -fno-delete-null-pointer-checks -ffp-contract=off -std=gnu++98 -fno-exceptions -fno-rtti -nostdinc++
//       -Isrc -Iport -w tools/port/tests/pc_models_test.cpp port/engine/system/_sdl/pcdata/pcprims.cpp
//       port/engine/system/_sdl/pcdata/pcmaterials.cpp port/engine/system/_sdl/pcdata/pccollision.cpp
//       port/engine/system/_sdl/pcdata/pcdecals.cpp port/engine/drawing/old/_sdl/primdecodesdl.cpp
//       -o build/models/pc_models_test.exe

#include "engine/system/_sdl/pcdata/pcmodels.h"
#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

SPrims *g_apPrimHandleToPointerTable[0xa000];

namespace {

bool g_bVerbose = false;
uint32 g_lDump = 0;      // --dump ROOT

uint8 *LoadFile(const char *pszPath, size_t *plSize) {
    FILE *pFile = fopen(pszPath, "rb");
    if (!pFile)
        return 0;
    fseek(pFile, 0, SEEK_END);
    long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    uint8 *pBuffer = static_cast<uint8 *>(malloc(lSize + 16));
    if (!pBuffer || fread(pBuffer, 1, lSize, pFile) != static_cast<size_t>(lSize)) {
        fclose(pFile);
        free(pBuffer);
        return 0;
    }
    fclose(pFile);
    *plSize = static_cast<size_t>(lSize);
    return pBuffer;
}

uint32 R32(const uint8 *p) {
    uint32 v;
    memcpy(&v, p, 4);
    return v;
}

uint16 R16(const uint8 *p) {
    uint16 v;
    memcpy(&v, p, 2);
    return v;
}

struct SBuffer {
    const uint8 *pData;
    uint32 lHandles;
    const uint8 *pTable;
    uint32 Offset(uint32 h) const { return R32(pTable + 16 * h); }
    uint32 Size(uint32 h) const { return h < lHandles ? R32(pTable + 16 * h + 4) : 0; }
    uint32 Refs(uint32 h) const { return h < lHandles ? R32(pTable + 16 * h + 8) : 0; }
    const uint8 *Block(uint32 h) const { return h && h < lHandles && Refs(h) ? pData + Offset(h) : 0; }
    void Open(const uint8 *p) {
        pData = p;
        lHandles = R32(p + 4);
        pTable = p + R32(p);
    }
};

void Install(uint8 *pBuffer) {
    const SPrimBufferHeader *pHeader = reinterpret_cast<const SPrimBufferHeader *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    for (uint32 lHandle = 0; lHandle < pHeader->lNumHandles && lHandle < 0xa000; lHandle++) {
        if (pHandles[lHandle].lRefCount)
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pBuffer + pHandles[lHandle].lOffset);
    }
    g_apPrimHandleToPointerTable[0] = 0;
}

bool IsBoneStrips(const SBuffer &B, uint32 h) {
    const uint8 *r = B.Block(h);
    return r && B.Size(h) >= 0x90 && R16(r + 2) == 1 && r[1] == 7;
}

struct SDecoder {
    SPrimDecodeMesh Mesh;
    SDecoder() {
        memset(&Mesh, 0, sizeof(Mesh));
        Mesh.Capacity.lNrSubMeshes = 4096;
        Mesh.Capacity.lNrVertices = 1 << 20;
        Mesh.Capacity.lNrIndices = 1 << 21;
        Mesh.Capacity.lNrKeyVertices = 1 << 16;
        Mesh.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc(Mesh.Capacity.lNrSubMeshes * sizeof(SPrimDecodeSubMesh)));
        Mesh.pVertices = static_cast<SPrimDecodeVertex *>(malloc(Mesh.Capacity.lNrVertices * sizeof(SPrimDecodeVertex)));
        Mesh.pIndices = static_cast<uint16 *>(malloc(Mesh.Capacity.lNrIndices * sizeof(uint16)));
        Mesh.pKeyVertices = static_cast<SPrimDecodeVertex *>(malloc(Mesh.Capacity.lNrKeyVertices * sizeof(SPrimDecodeVertex)));
    }
};

// Triangles of a decoded chain or record list by LOD bit; bone checks.
struct SCounts {
    uint32 aLod[2];
    uint32 lBadBones;
    uint32 lBadWeights;
    uint32 lVertices;
    bool bFailed;
};

void CountSubMeshes(const SPrimDecodeMesh &Mesh, uint32 lBones, SCounts *pCounts) {
    for (uint32 s = 0; s != Mesh.Used.lNrSubMeshes; s++) {
        const SPrimDecodeSubMesh &Sub = Mesh.pSubMeshes[s];
        if (Sub.lDrawMode & 0x800000)
            continue;
        uint32 lTris = Sub.lNrIndices / 3;
        for (uint32 k = 0; k != 2; k++) {
            if (Sub.lLODControl & (1u << k))
                pCounts->aLod[k] += lTris;
        }
        if (!(Sub.lFlags & PRIMDECODE_BONES))
            continue;
        for (uint32 v = 0; v != Sub.lNrVertices; v++) {
            const SPrimDecodeVertex &V = Mesh.pVertices[Sub.lFirstVertex + v];
            uint32 lSum = 0;
            for (uint32 i = 0; i != 4; i++) {
                lSum += V.aBoneWeight[i];
                if (V.aBoneWeight[i] && V.aBoneIndex[i] >= lBones)
                    pCounts->lBadBones++;
            }
            if (lSum < 254 || lSum > 256)
                pCounts->lBadWeights++;
            pCounts->lVertices++;
        }
    }
}

SCounts CountChain(SDecoder &D, uint32 lRoot, uint32 lBones) {
    SCounts C;
    memset(&C, 0, sizeof(C));
    if (!PrimDecode(lRoot, &D.Mesh)) {
        C.bFailed = true;
        return C;
    }
    CountSubMeshes(D.Mesh, lBones, &C);
    return C;
}

// A variant list's records decoded one by one (each names its sub-prim).
SCounts CountList(SDecoder &D, const uint8 *pList, uint32 lCount, uint32 lBones) {
    SCounts C;
    memset(&C, 0, sizeof(C));
    for (uint32 i = 0; i != lCount; i++) {
        const SPrimStripsPS2 *pRecord = reinterpret_cast<const SPrimStripsPS2 *>(pList + 0x20 * i);
        if (!PrimDecodeStrips(pRecord, R32(pList + 0x20 * i + 0x1c), &D.Mesh)) {
            C.bFailed = true;
            return C;
        }
        CountSubMeshes(D.Mesh, lBones, &C);
    }
    return C;
}

void Line(void *, const char *pszLine) {
    if (g_bVerbose)
        printf("    %s\n", pszLine);
}

struct STotals {
    uint32 lScenes, lMergedScenes, lCharacters, lCandidates, lMerged, lRejected, lErrors;
    uint32 lTrianglesPs2, lTrianglesPc, lSubPrims, lLeftOut;
};

bool TestScene(const char *pszPs2, const char *pszPc, STotals *pTotals) {
    size_t lPs2Size = 0, lPcSize = 0, lMatSize = 0;
    uint8 *pPs2 = LoadFile(pszPs2, &lPs2Size);
    uint8 *pPc = LoadFile(pszPc, &lPcSize);
    char szMat[1024];
    snprintf(szMat, sizeof(szMat), "%s", pszPc);
    char *pszDot = strrchr(szMat, '.');
    if (pszDot)
        strcpy(pszDot, strcmp(pszDot, ".prm") == 0 ? ".mat" : ".MAT");
    uint8 *pMat = LoadFile(szMat, &lMatSize);
    if (!pPs2 || !pPc || !pMat) {
        printf("%s: cannot read the members\n", pszPs2);
        free(pPs2);
        free(pPc);
        free(pMat);
        return false;
    }
    pTotals->lScenes++;
    SPcModelsReport Report;
    uint8 *pOut = 0;
    size_t lOut = 0;
    if (g_bVerbose)
        printf("%s\n", pszPs2);
    bool bMerged = PcMergeCharacterModels(pPs2, lPs2Size, pPc, lPcSize, pMat, lMatSize, &pOut, &lOut, &Report, Line, 0);
    pTotals->lCharacters += Report.lCharacters;
    pTotals->lCandidates += Report.lCandidates;
    bool bOk = true;
    if (!bMerged) {
        printf("%s: not merged (%s); %u characters, %u candidates\n", pszPs2, Report.szError, Report.lCharacters, Report.lCandidates);
        free(pPs2);
        free(pPc);
        free(pMat);
        return true;
    }
    pTotals->lMergedScenes++;
    pTotals->lMerged += Report.lMerged;
    pTotals->lRejected += Report.lRejected;
    pTotals->lTrianglesPs2 += Report.lTrianglesPs2;
    pTotals->lTrianglesPc += Report.lTrianglesPc;
    pTotals->lSubPrims += Report.lSubPrimsAdded;
    pTotals->lLeftOut += Report.lObjectsLeftOut;
    SBuffer In, Out;
    In.Open(pPs2);
    Out.Open(pOut);
    // Kept blocks.
    uint32 lChanged = 0, lBadChanges = 0;
    for (uint32 h = 1; h != In.lHandles; h++) {
        const uint8 *a = In.Block(h), *b = Out.Block(h);
        if (!a && !b)
            continue;
        if (!a || !b || (In.Size(h) == Out.Size(h) && !memcmp(a, b, In.Size(h))))
            continue;
        lChanged++;
        bool bRecord = In.Size(h) == 0x90 && R16(a + 2) == 1;
        bool bList = In.Size(h) % 0x20 == 0 && Out.Size(h) > In.Size(h);
        bool bArray = In.Size(h) == Out.Size(h) && !bRecord;
        if (bRecord) {
            uint8 x[0x90], y[0x90];
            memcpy(x, a, 0x90);
            memcpy(y, b, 0x90);
            x[0x0c] = y[0x0c] = 0;
            memset(x + 8, 0, 4);
            memset(y + 8, 0, 4);
            if (memcmp(x, y, 0x90))
                lBadChanges++;
        } else if (!bList && !bArray) {
            lBadChanges++;
        }
        if (In.Refs(h) != Out.Refs(h) && !bRecord)
            ;   // new sub-prims add references to shared bone blocks and temp headers
    }
    // --dump ROOT: the merged variant lists of one character.
    for (uint32 h = g_lDump; h && h < Out.lHandles && Out.Block(h); h = 0) {
        const uint8 *pRoot = Out.Block(h);
        const uint8 *pArray = pRoot[0x4c] ? Out.Block(R32(pRoot + 0x78)) : 0;
        for (uint32 v = 0; pArray && v != pRoot[0x4c]; v++) {
            uint32 n = R32(pArray + 8 * v);
            const uint8 *pList = n ? Out.Block(R32(pArray + 8 * v + 4)) : 0;
            for (uint32 i = 0; pList && i != n; i++) {
                const uint8 *r = pList + 0x20 * i;
                const uint8 *s = Out.Block(R32(r + 0x1c));
                printf("    dump %u variant %u record %u: prim %u mask %02x texture %u (sub-prim %u, slot %04x)%s\n", h, v, i, R32(r + 0x1c), r[0x0c],
                    R16(r + 4), s ? R16(s + 4) : 0, s ? R16(s + 0x0e) : 0, R32(r + 0x1c) >= In.lHandles ? " new" : "");
            }
        }
    }
    // Chains and variant lists.
    Install(pOut);
    SDecoder D;
    uint32 lChains = 0, lFailed = 0, lLod1Changed = 0, lLod0Lower = 0, lBadBones = 0, lBadWeights = 0, lVertices = 0;
    // Roots of the input: bone strips no record links to.
    uint8 *pLinked = static_cast<uint8 *>(calloc(In.lHandles, 1));
    for (uint32 h = 1; h != In.lHandles; h++) {
        const uint8 *r = In.Block(h);
        if (r && In.Size(h) >= 0x48) {
            uint16 t = R16(r + 2);
            if (t == 0 || t == 1 || t == 3 || t == 4 || t == 6) {
                uint32 n = R32(r + 8);
                if (n < In.lHandles)
                    pLinked[n] = 1;
            }
        }
    }
    for (uint32 h = 1; h != In.lHandles; h++) {
        if (pLinked[h] || !IsBoneStrips(In, h))
            continue;
        lChains++;
        uint32 lBones = R16(In.Block(h) + 0x48);
        Install(pPs2);
        SCounts Before = CountChain(D, h, lBones);
        Install(pOut);
        SCounts After = CountChain(D, h, lBones);
        if (After.bFailed && !Before.bFailed) {
            lFailed++;
            printf("    character %u: the chain does not decode (before: %s)\n", h, Before.bFailed ? "neither" : "it did");
        }
        if (Before.aLod[1] != After.aLod[1])
            lLod1Changed++;
        if (After.aLod[0] < Before.aLod[0])
            lLod0Lower++;
        lBadBones += After.lBadBones;
        lBadWeights += After.lBadWeights;
        lVertices += After.lVertices;
        const uint8 *pRoot = Out.Block(h);
        uint32 lNumVariants = pRoot[0x4c];
        const uint8 *pArrayIn = lNumVariants ? In.Block(R32(In.Block(h) + 0x78)) : 0;
        const uint8 *pArrayOut = lNumVariants ? Out.Block(R32(pRoot + 0x78)) : 0;
        for (uint32 v = 0; pArrayIn && pArrayOut && v != lNumVariants; v++) {
            uint32 nIn = R32(pArrayIn + 8 * v), nOut = R32(pArrayOut + 8 * v);
            if (!nIn)
                continue;
            Install(pPs2);
            SCounts VB = CountList(D, In.Block(R32(pArrayIn + 8 * v + 4)), nIn, lBones);
            Install(pOut);
            SCounts VA = CountList(D, Out.Block(R32(pArrayOut + 8 * v + 4)), nOut, lBones);
            if (VA.bFailed && !VB.bFailed) {
                lFailed++;
                printf("    character %u variant %u: the list does not decode (before: %s)\n", h, v, VB.bFailed ? "neither" : "it did");
            }
            if (VB.aLod[1] != VA.aLod[1])
                lLod1Changed++;
            if (VA.aLod[0] < VB.aLod[0])
                lLod0Lower++;
            lBadBones += VA.lBadBones;
            lBadWeights += VA.lBadWeights;
            if (g_bVerbose && nOut != nIn)
                printf("    character %u variant %u: %u -> %u records, LOD 0 %u -> %u, LOD 1 %u -> %u triangles\n", h, v, nIn, nOut, VB.aLod[0],
                    VA.aLod[0], VB.aLod[1], VA.aLod[1]);
        }
        if (g_bVerbose && Before.aLod[0] != After.aLod[0])
            printf("    character %u chain: LOD 0 %u -> %u, LOD 1 %u -> %u triangles\n", h, Before.aLod[0], After.aLod[0], Before.aLod[1],
                After.aLod[1]);
    }
    free(pLinked);
    bOk = !lBadChanges && !lFailed && !lLod1Changed && !lLod0Lower && !lBadBones && !lBadWeights;
    printf("%s: %u characters, %u candidates, %u merged, %u stay PS2; LOD 0 %u -> %u triangles; %u sub-prims; handles %u -> %u; "
           "%u blocks changed (%u unexpected); %u chains, %u decode failures, %u LOD 1 changes, %u LOD 0 losses, %u/%u bad bones, %u bad weights%s\n",
        pszPs2, Report.lCharacters, Report.lCandidates, Report.lMerged, Report.lRejected, Report.lTrianglesPs2, Report.lTrianglesPc,
        Report.lSubPrimsAdded, Report.lHandlesIn, Report.lHandlesOut, lChanged, lBadChanges, lChains, lFailed, lLod1Changed, lLod0Lower, lBadBones,
        lVertices, lBadWeights, bOk ? "" : "  FAILED");
    if (!bOk)
        pTotals->lErrors++;
    free(pOut);
    free(pPs2);
    free(pPc);
    free(pMat);
    return bOk;
}

// PC-data mode: the PC member converted by PcConvertPrims; for each skinned
// chain, the triangles its records draw at LOD 0 and LOD 1, as above.
bool TestPcData(const char *pszPc) {
    size_t lPcSize = 0, lMatSize = 0;
    uint8 *pPc = LoadFile(pszPc, &lPcSize);
    char szMat[1024];
    snprintf(szMat, sizeof(szMat), "%s", pszPc);
    char *pszDot = strrchr(szMat, '.');
    if (pszDot)
        strcpy(pszDot, strcmp(pszDot, ".prm") == 0 ? ".mat" : ".MAT");
    uint8 *pMat = LoadFile(szMat, &lMatSize);
    uint8 *pOut = 0;
    size_t lOut = 0;
    SPcPrimsReport Report;
    if (!pPc || !pMat || !PcConvertPrims(pPc, lPcSize, pMat, lMatSize, 0, 0, &pOut, &lOut, &Report)) {
        printf("%s: not converted\n", pszPc);
        free(pPc);
        free(pMat);
        return false;
    }
    SBuffer Out;
    Out.Open(pOut);
    Install(pOut);
    SDecoder D;
    uint32 lChains = 0, lFiner = 0, lLod0 = 0, lLod1 = 0, lBad = 0;
    uint8 *pLinked = static_cast<uint8 *>(calloc(Out.lHandles, 1));
    for (uint32 h = 1; h != Out.lHandles; h++) {
        const uint8 *r = Out.Block(h);
        if (r && Out.Size(h) >= 0x50 && (R16(r + 2) == 1 || R16(r + 2) == 0 || R16(r + 2) == 6) && R32(r + 8) < Out.lHandles)
            pLinked[R32(r + 8)] = 1;
    }
    for (uint32 h = 1; h != Out.lHandles; h++) {
        if (pLinked[h] || !IsBoneStrips(Out, h))
            continue;
        uint32 lBones = R16(Out.Block(h) + 0x48);
        const uint8 *pRoot = Out.Block(h);
        uint32 lNumVariants = pRoot[0x4c];
        const uint8 *pArray = lNumVariants ? Out.Block(R32(pRoot + 0x78)) : 0;
        // The largest variant, or the chain.
        SCounts Best;
        memset(&Best, 0, sizeof(Best));
        if (pArray) {
            for (uint32 v = 0; v != lNumVariants; v++) {
                if (!R32(pArray + 8 * v))
                    continue;
                SCounts C = CountList(D, Out.Block(R32(pArray + 8 * v + 4)), R32(pArray + 8 * v), lBones);
                lBad += C.lBadBones + C.lBadWeights;
                if (C.aLod[0] > Best.aLod[0])
                    Best = C;
            }
        } else {
            Best = CountChain(D, h, lBones);
            lBad += Best.lBadBones + Best.lBadWeights;
        }
        lChains++;
        if (Best.aLod[0] > Best.aLod[1]) {
            lFiner++;
            lLod0 += Best.aLod[0];
            lLod1 += Best.aLod[1];
        }
        if (g_bVerbose)
            printf("    chain %u (%u bones, %u variants): LOD 0 %u, LOD 1 %u triangles\n", h, lBones, lNumVariants, Best.aLod[0], Best.aLod[1]);
    }
    printf("%s (PC data): %u skinned chains, %u with a finer LOD 0: %u -> %u triangles; %u bad bones or weights\n", pszPc, lChains, lFiner, lLod1,
        lLod0, lBad);
    free(pLinked);
    free(pOut);
    free(pPc);
    free(pMat);
    return lBad == 0;
}

} // namespace

int main(int argc, char **argv) {
    int i = 1;
    if (i < argc && strcmp(argv[i], "-v") == 0) {
        g_bVerbose = true;
        i++;
    }
    if (i + 1 < argc && strcmp(argv[i], "--dump") == 0) {
        g_lDump = static_cast<uint32>(atoi(argv[i + 1]));
        i += 2;
    }
    if (i < argc && strcmp(argv[i], "--pc") == 0) {
        bool bPcOk = true;
        for (i++; i < argc; i++)
            bPcOk &= TestPcData(argv[i]);
        return bPcOk ? 0 : 1;
    }
    STotals T;
    memset(&T, 0, sizeof(T));
    bool bOk = true;
    for (; i + 1 < argc; i += 2)
        bOk &= TestScene(argv[i], argv[i + 1], &T);
    printf("total: %u scenes (%u merged), %u characters, %u candidates, %u merged, %u stay PS2, LOD 0 %u -> %u triangles (%.2fx), %u sub-prims, %u "
           "PC-only layers left out, %u scenes failed\n",
        T.lScenes, T.lMergedScenes, T.lCharacters, T.lCandidates, T.lMerged, T.lRejected, T.lTrianglesPs2, T.lTrianglesPc,
        T.lTrianglesPs2 ? static_cast<double>(T.lTrianglesPc) / T.lTrianglesPs2 : 0.0, T.lSubPrims, T.lLeftOut, T.lErrors);
    return bOk ? 0 : 1;
}
