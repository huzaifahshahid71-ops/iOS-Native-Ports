// Converts PC scene prims (.PRM + .MAT) with PcConvertPrims, installs the
// result the way ZRenderBaseDll::InstallPrimBuffer does, decodes every chain
// with the port's PS2 strip decoder (primdecodesdl.cpp) and checks it against
// an independent reading of the PC objects:
//
//   - every PC object header, light, sprite array and mesh object still
//     resolves at its handle to a PS2 record of the right kind, and every
//     other kept block is byte for byte the PC block;
//   - each header's chain draws exactly the PC triangles: same count, every
//     decoded triangle matches one PC triangle vertex by vertex (positions
//     within the chunk quantisation, the PS2 winding), with its UVs, normals
//     and, for skinned meshes, the bone of the largest weight and that weight;
//   - the handle table stays under the engine's 0xa000 entries;
//   - with the scene's .PRP converted by PcConvertProperties, every decal
//     system's first m_lMaxNrMarks m_PreCalcPrims entries name distinct
//     strip prims with no draw entry, room for one mark's 96 vertices in
//     the packet layout SetPrimExtraData writes, and 32 decodable triangles.
//
//   pc_prims_test [-v] [--out DIR] FILE.PRM|DIR...    (the .MAT is the PRM's sibling)
//
// docs/internals/formats/prm.md ("PC version") has the build line.

#include "engine/system/_sdl/pcdata/pcprims.h"
#include "engine/system/_sdl/pcdata/pccollision.h"
#include "engine/system/_sdl/pcdata/pcdecals.h"
#include "engine/system/_sdl/pcdata/pcwater.h"
#include "engine/drawing/old/_sdl/primdecodesdl.h"
#include "engine/drawing/old/_sdl/shadowdecodesdl.h"
#include "engine/drawing/zprimcontrolbase.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <dirent.h>
#include <sys/time.h>
#endif

SPrims *g_apPrimHandleToPointerTable[0xa000];

namespace {

bool g_bVerbose = false;

double Now() {
#if defined(_WIN32)
    LARGE_INTEGER f, c;
    QueryPerformanceFrequency(&f);
    QueryPerformanceCounter(&c);
    return static_cast<double>(c.QuadPart) / static_cast<double>(f.QuadPart);
#else
    struct timeval tv;
    gettimeofday(&tv, 0);
    return tv.tv_sec + tv.tv_usec * 1e-6;
#endif
}

uint8 *LoadFile(const char *pPath, size_t *pSize) {
    FILE *pFile = fopen(pPath, "rb");
    if (!pFile)
        return 0;
    fseek(pFile, 0, SEEK_END);
    long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    uint8 *pBuffer = static_cast<uint8 *>(malloc(lSize + 16));
    if (fread(pBuffer, 1, lSize, pFile) != static_cast<size_t>(lSize)) {
        fclose(pFile);
        free(pBuffer);
        return 0;
    }
    fclose(pFile);
    *pSize = static_cast<size_t>(lSize);
    return pBuffer;
}

inline uint32 R32(const uint8 *p) {
    uint32 v;
    memcpy(&v, p, 4);
    return v;
}

inline uint16 R16(const uint8 *p) {
    uint16 v;
    memcpy(&v, p, 2);
    return v;
}

inline float RF(const uint8 *p) {
    float v;
    memcpy(&v, p, 4);
    return v;
}

struct SPc {
    const uint8 *pData;
    size_t lSize;
    uint32 lNum;
    const uint8 *pTable;
    uint32 Off(uint32 h) const { return R32(pTable + 16 * h); }
    uint32 Size(uint32 h) const { return h < lNum ? R32(pTable + 16 * h + 4) : 0; }
    uint32 Refs(uint32 h) const { return h < lNum ? R32(pTable + 16 * h + 8) : 0; }
    const uint8 *Get(uint32 h, uint32 lMin) const {
        if (h == 0 || h >= lNum || !Refs(h) || Size(h) < lMin)
            return 0;
        return pData + Off(h);
    }
    uint16 Type(uint32 h) const {
        const uint8 *p = Get(h, 4);
        return p ? R16(p + 2) : 0xffff;
    }
};

struct SPcVertex {
    float p[3];
    float n[3];
    float t[3];         // tangent and binormal (0x28-byte vertices)
    float b[3];
    float uv[2];
    int32 lBone;        // bone of the largest weight (weighted), else -1
    float fWeight;
};

struct STri {
    float p[3][3];
    float uv[3][2];
    float n[3][3];
    float t[3][3];
    float b[3][3];
    int32 lBone[3];
    float fWeight[3];
    float fTol;
    uint32 lObject;     // PC object handle (the converted sub-prim's handle)
    bool bMatched;
};

struct SCounts {
    uint32 lFiles;
    uint32 lFailedFiles;
    uint32 lHeaders;
    uint32 lHeadersExact;
    uint32 lHeadersCountMismatch;
    uint32 lDecodeFailures;
    uint64 lPcTriangles;
    uint64 lDecodedTriangles;
    uint64 lMatchedTriangles;
    uint64 lUnmatchedTriangles;
    uint64 lUVErrors;
    uint64 lNormalErrors;
    uint64 lDot3SubMeshes;
    uint64 lTangentChecks;
    uint64 lTangentErrors;
    uint64 lBoneErrors;
    uint64 lWeightErrors;
    double fMaxPosError;
    double fMaxUVError;
    uint32 lBadHandles;
    uint32 lChangedBlocks;
    uint32 lMaxHandles;
    double fMaxSeconds;
    double fTotalSeconds;
    uint64 lBytesIn;
    uint64 lBytesOut;
    uint32 lSkippedObjects;
    uint32 lShadowMeshes;
    uint64 lShadowPcTriangles;
    uint64 lShadowMatched;
    uint64 lShadowIntensityErrors;
    uint32 lShadowDecodeFailures;
    uint32 lOctFiles;
    uint32 lOctFailures;
    uint32 lColiTrees;
    uint64 lColiWindows;
    uint64 lColiTriangles;
    uint64 lColiPcTriangles;
    uint64 lColiMatched;
    uint64 lColiWindingSame;
    uint64 lColiBoundErrors;
    uint64 lColiNodeErrors;
    uint64 lColiBadEntries;
    uint32 lColiRootsOk;
    uint32 lColiRootsBad;
    uint32 lColiRootsNoTree;
    uint64 lOctBytesIn;
    uint64 lOctBytesOut;
    double fOctMaxSeconds;
    uint32 lPrpFiles;
    uint32 lPrpFailures;
    uint32 lDecalSystems;
    uint32 lDecalMarks;
    uint32 lDecalBad;
    uint32 lWaterPc;
    uint32 lScatterPc;
    uint32 lScatterConverted;
    uint32 lScatterBad;
    uint32 lScatterVertices;
    float fScatterMaxError;
    uint32 lWaterHidden;
    uint32 lWaterConverted;
    uint32 lWaterBad;
};

SCounts g_Counts;

void UnpackNormal(uint32 w, float *n) {
    n[0] = ((w >> 16) & 0xff) / 127.5f - 1.0f;
    n[1] = ((w >> 8) & 0xff) / 127.5f - 1.0f;
    n[2] = (w & 0xff) / 127.5f - 1.0f;
    float l = sqrtf(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if (l > 1e-6f)
        for (int k = 0; k != 3; k++)
            n[k] /= l;
}

// Reads one PC mesh object's triangles (key 0) independently of the converter.
// Returns false for objects the converter leaves out (shadows, other types).
bool ReadPcObject(const SPc &Pc, uint32 h, STri **ppTris, uint32 *plTris, float *pfExtent, bool *pbShadow) {
    *pbShadow = false;
    const uint8 *p = Pc.Get(h, 0x30);
    if (!p || R16(p + 2) != 8)
        return false;
    uint32 lSub = p[0x0c];
    if (lSub > 3)
        return false;
    uint32 lKeys = lSub == 1 ? R32(p + 0x2c) : 1;
    const uint8 *pList = Pc.Get(R32(p + 0x28), 4);
    if (!pList)
        return false;
    const uint8 *pMesh = Pc.Get(R32(pList), 16);
    if (!pMesh)
        return false;
    uint32 lVc = R32(pMesh), lVb = R32(pMesh + 4), lIb = R32(pMesh + 12);
    uint32 lVbSize = Pc.Size(lVb);
    uint32 lStride = 0;
    if (lSub == 3)
        lStride = 0x34;
    else if (Pc.Size(h) >= 0x80 && ((lVc * 0x10 + 15) & ~15u) == lVbSize) {
        lStride = 0x10;     // static shadow: position, colour (alpha = intensity)
        *pbShadow = true;
    } else if (((lVc * lKeys * 0x28 + 15) & ~15u) == lVbSize)
        lStride = 0x28;
    else if (((lVc * lKeys * 0x24 + 15) & ~15u) == lVbSize)
        lStride = 0x24;
    else if (lVbSize >= lVc * lKeys * 0x28)
        lStride = 0x28;
    else
        lStride = 0x24;
    const uint8 *pV = Pc.Get(lVb, lVc * lStride);
    const uint8 *pI = Pc.Get(lIb, 4);
    if (!pV || !pI)
        return false;
    // Weighted: palette slots -> bones.
    int32 aSlotBone[64];
    uint32 lSlots = 0;
    if (lSub == 3) {
        uint32 lPairs = R32(p + 0x38);
        const uint8 *pPal = Pc.Get(R32(p + 0x3c), lPairs * 8);
        if (!pPal)
            return false;
        for (uint32 i = 0; i != lPairs; i++) {
            uint32 n = R32(pPal + 8 * i) / 12, f = R32(pPal + 8 * i + 4) / 12;
            for (uint32 k = 0; k != n && lSlots < 64; k++)
                aSlotBone[lSlots++] = static_cast<int32>(f + k);
        }
    }
    SPcVertex *pVerts = static_cast<SPcVertex *>(calloc(lVc, sizeof(SPcVertex)));
    float vMin[3] = { 1e30f, 1e30f, 1e30f }, vMax[3] = { -1e30f, -1e30f, -1e30f };
    for (uint32 i = 0; i != lVc; i++) {
        const uint8 *q = pV + i * lStride;
        SPcVertex &V = pVerts[i];
        for (int k = 0; k != 3; k++) {
            V.p[k] = RF(q + 4 * k);
            if (V.p[k] < vMin[k])
                vMin[k] = V.p[k];
            if (V.p[k] > vMax[k])
                vMax[k] = V.p[k];
        }
        V.lBone = -1;
        if (lStride == 0x10) {
            V.fWeight = static_cast<float>(R32(q + 12) >> 24);     // the intensity, for the shadow check
        } else if (lStride == 0x24) {
            for (int k = 0; k != 3; k++)
                V.n[k] = RF(q + 12 + 4 * k);
            V.uv[0] = RF(q + 28);
            V.uv[1] = RF(q + 32);
        } else if (lStride == 0x28) {
            UnpackNormal(R32(q + 12), V.n);
            V.uv[0] = RF(q + 20);
            V.uv[1] = RF(q + 24);
            UnpackNormal(R32(q + 28), V.t);
            UnpackNormal(R32(q + 32), V.b);
        } else {
            float w[4] = { RF(q + 12), RF(q + 16), RF(q + 20), 0 };
            w[3] = 1.0f - w[0] - w[1] - w[2];
            // Weights of the same slot add up; the bone of the largest total.
            float aSum[4];
            for (int k = 0; k != 4; k++) {
                aSum[k] = 0;
                for (int j = 0; j != 4; j++)
                    if (q[24 + j] == q[24 + k] && w[j] > 0.5f / 255.0f)
                        aSum[k] += w[j];
            }
            int best = 0;
            for (int k = 1; k != 4; k++)
                if (aSum[k] > aSum[best] + 1e-4f)
                    best = k;
            uint32 lSlot = q[24 + best] / 3;
            V.lBone = lSlot < lSlots ? aSlotBone[lSlot] : -1;
            V.fWeight = aSum[best];
            UnpackNormal(R32(q + 28), V.n);
            V.uv[0] = RF(q + 36);
            V.uv[1] = RF(q + 40);
        }
    }
    // Key-framed objects: the chunk scales cover every key.
    for (uint32 i = lVc; i < lVc * lKeys && Pc.Size(lVb) >= lVc * lKeys * lStride; i++) {
        for (int k = 0; k != 3; k++) {
            float f = RF(pV + i * lStride + 4 * k);
            if (f < vMin[k])
                vMin[k] = f;
            if (f > vMax[k])
                vMax[k] = f;
        }
    }
    float fExtent = 0;
    for (int k = 0; k != 3; k++)
        if (vMax[k] - vMin[k] > fExtent)
            fExtent = vMax[k] - vMin[k];
    *pfExtent = fExtent;
    float fAbsMax = 0;
    for (int k = 0; k != 3; k++) {
        if (fabsf(vMin[k]) > fAbsMax)
            fAbsMax = fabsf(vMin[k]);
        if (fabsf(vMax[k]) > fAbsMax)
            fAbsMax = fabsf(vMax[k]);
    }
    uint32 lCount = R16(pI + 2);
    STri *pTris = static_cast<STri *>(calloc(lCount / 3 + 1, sizeof(STri)));
    uint32 n = 0;
    for (uint32 i = 0; i + 2 < lCount; i += 3) {
        uint32 a = R16(pI + 4 + 2 * i), b = R16(pI + 6 + 2 * i), c = R16(pI + 8 + 2 * i);
        if (a >= lVc || b >= lVc || c >= lVc || a == b || b == c || a == c)
            continue;
        uint32 aIdx[3] = { a, c, b };   // the PS2 winding
        STri &T = pTris[n++];
        for (int k = 0; k != 3; k++) {
            const SPcVertex &V = pVerts[aIdx[k]];
            memcpy(T.p[k], V.p, 12);
            memcpy(T.uv[k], V.uv, 8);
            memcpy(T.n[k], V.n, 12);
            memcpy(T.t[k], V.t, 12);
            memcpy(T.b[k], V.b, 12);
            T.lBone[k] = V.lBone;
            T.fWeight[k] = V.fWeight;
        }
        // Half a quantisation step of the object's grid, or the float
        // precision of the coordinates (an int32 above 2^24 times the scale
        // loses bits). The grid is 1/64 unit times a power of two: for strips
        // the one that carries the object's largest delta between two
        // vertices in 16 bits (pcprims.cpp ObjectVertexScale), a step below
        // twice the extent over 32,767; for a shadow mesh the one that
        // carries its widest batch's offsets from the batch centre
        // (ShadowMeshScale), a step below the extent over 32,767. Half the
        // grid's diagonal (0.0135) is the least.
        T.fTol = *pbShadow ? fExtent / 40000.0f : fExtent / 32000.0f;
        if (T.fTol < 0.014f)
            T.fTol = 0.014f;
        if (T.fTol < fAbsMax * 6e-7f)
            T.fTol = fAbsMax * 6e-7f;
        T.bMatched = false;
    }
    free(pVerts);
    *ppTris = pTris;
    *plTris = n;
    return true;
}

struct SGrid {
    uint32 *pHeads;
    uint32 *pNext;
    uint32 lMask;
    float fCell;

    static uint32 Hash(int32 x, int32 y, int32 z) {
        uint32 h = static_cast<uint32>(x) * 73856093u ^ static_cast<uint32>(y) * 19349663u ^ static_cast<uint32>(z) * 83492791u;
        return h;
    }
};

void Centroid(const float p[3][3], float *c) {
    for (int k = 0; k != 3; k++)
        c[k] = (p[0][k] + p[1][k] + p[2][k]) / 3.0f;
}

// A growable array of plain structs (the test links no C++ runtime).
template <class T> struct TArrayTest {
    T *p;
    uint32 n;
    uint32 lCap;
    TArrayTest() : p(0), n(0), lCap(0) {}
    void Push(const T &v) {
        if (n == lCap) {
            lCap = lCap * 2 + 64;
            p = static_cast<T *>(realloc(p, lCap * sizeof(T)));
        }
        p[n++] = v;
    }
};

// A decoded shadow triangle and the PC triangle it was paired with.
struct SShadowTri {
    float p[3][3];
    uint8 aIntensity[3];
    int32 lPc;
    int32 lRot;
};

// How far a decoded shadow triangle lies from a PC one in the rotation r,
// or a negative number when a coordinate is beyond the PC triangle's tolerance.
double ShadowFit(const SShadowTri &D, const STri &T, int r) {
    double e = 0;
    for (int k = 0; k != 3; k++)
        for (int c = 0; c != 3; c++) {
            double d = fabs(D.p[k][c] - T.p[(k + r) % 3][c]);
            if (d > T.fTol)
                return -1.0;
            e += d;
        }
    return e;
}

// An augmenting path from decoded triangle d (Kuhn's matching): a PC
// triangle within tolerance that is free, or whose decoded triangle can move
// to another one.
bool ShadowAugment(SShadowTri *pDecoded, const STri *pTris, uint32 lTris, int32 *pTaker, uint8 *pVisited, int32 d, uint32 lDepth) {
    if (lDepth > 64)
        return false;
    SShadowTri &D = pDecoded[d];
    for (uint32 i = 0; i != lTris; i++) {
        if (pVisited[i])
            continue;
        int r = 0;
        while (r != 3 && ShadowFit(D, pTris[i], r) < 0)
            r++;
        if (r == 3)
            continue;
        pVisited[i] = 1;
        if (pTaker[i] < 0 || ShadowAugment(pDecoded, pTris, lTris, pTaker, pVisited, pTaker[i], lDepth + 1)) {
            pTaker[i] = d;
            D.lPc = static_cast<int32>(i);
            D.lRot = r;
            return true;
        }
    }
    return false;
}

// The shadow meshes of a chain, decoded with shadowdecodesdl, against the PC
// shadow triangles: every PC triangle must be drawn once, vertex by vertex.
// Each decoded triangle takes the closest PC triangle left (best fit: sliver
// and near-duplicate triangles share near-coincident vertices); for one left
// without any, an augmenting path moves earlier pairs within tolerance
// (ShadowAugment), so a cluster of near-duplicates taken in the wrong order
// does not count as missing.
void CheckShadows(uint32 h, STri *pTris, uint32 lTris, const char *pszFile) {
    g_Counts.lShadowPcTriangles += lTris;
    TArrayTest<SShadowTri> Decoded;
    for (uint32 lPrim = h, lGuard = 0; lPrim && lGuard < 4096; lGuard++) {
        const SPrims *pPrim = g_apPrimHandleToPointerTable[lPrim];
        if (!pPrim)
            break;
        const SPrimShadowMesh *pShadow = ShadowDecodeRecord(lPrim);
        if (pShadow) {
            g_Counts.lShadowMeshes++;
            SShadowDecodeSizes Sizes;
            SShadowDecodeMesh Mesh;
            memset(&Mesh, 0, sizeof(Mesh));
            if (!ShadowDecodeQuery(pShadow, &Sizes)) {
                g_Counts.lShadowDecodeFailures++;
                printf("%s: header %u: shadow %u does not decode\n", pszFile, h, lPrim);
            } else {
                Mesh.Capacity = Sizes;
                Mesh.pVertices = static_cast<SShadowDecodeVertex *>(malloc((Sizes.lNrVertices + 1) * sizeof(SShadowDecodeVertex)));
                Mesh.pIndices = static_cast<uint16 *>(malloc((Sizes.lNrIndices + 1) * sizeof(uint16)));
                if (!ShadowDecode(pShadow, &Mesh)) {
                    g_Counts.lShadowDecodeFailures++;
                } else {
                    for (uint32 t = 0; t + 2 < Mesh.Used.lNrIndices; t += 3) {
                        SShadowTri D;
                        for (int k = 0; k != 3; k++) {
                            const SShadowDecodeVertex &V = Mesh.pVertices[Mesh.pIndices[t + k]];
                            memcpy(D.p[k], V.vPosition, 12);
                            D.aIntensity[k] = V.lIntensity;
                        }
                        D.lPc = -1;
                        D.lRot = 0;
                        Decoded.Push(D);
                    }
                }
                free(Mesh.pVertices);
                free(Mesh.pIndices);
            }
        }
        lPrim = pPrim->lNextPrim;
    }
    int32 *pTaker = static_cast<int32 *>(malloc((lTris + 1) * sizeof(int32)));
    for (uint32 i = 0; i != lTris; i++)
        pTaker[i] = -1;
    for (uint32 d = 0; d != Decoded.n; d++) {
        SShadowTri &D = Decoded.p[d];
        double fBest = 0;
        for (uint32 i = 0; i != lTris; i++) {
            if (pTaker[i] >= 0)
                continue;
            for (int r = 0; r != 3; r++) {
                double e = ShadowFit(D, pTris[i], r);
                if (e >= 0 && (D.lPc < 0 || e < fBest)) {
                    D.lPc = static_cast<int32>(i);
                    D.lRot = r;
                    fBest = e;
                }
            }
        }
        if (D.lPc >= 0)
            pTaker[D.lPc] = static_cast<int32>(d);
    }
    uint8 *pVisited = static_cast<uint8 *>(malloc(lTris + 1));
    for (uint32 d = 0; d != Decoded.n; d++) {
        if (Decoded.p[d].lPc >= 0)
            continue;
        memset(pVisited, 0, lTris + 1);
        ShadowAugment(Decoded.p, pTris, lTris, pTaker, pVisited, static_cast<int32>(d), 0);
    }
    free(pVisited);
    uint32 lMatched = 0;
    for (uint32 d = 0; d != Decoded.n; d++) {
        const SShadowTri &D = Decoded.p[d];
        if (D.lPc < 0)
            continue;
        pTris[D.lPc].bMatched = true;
        lMatched++;
        for (int k = 0; k != 3; k++)
            if (D.aIntensity[k] != static_cast<uint8>(pTris[D.lPc].fWeight[(k + D.lRot) % 3]))
                g_Counts.lShadowIntensityErrors++;
    }
    free(pTaker);
    free(Decoded.p);
    g_Counts.lShadowMatched += lMatched;
    if (lMatched != lTris && g_bVerbose)
        printf("%s: header %u: %u PC shadow triangles, %u matched\n", pszFile, h, lTris, lMatched);
}

void CheckHeader(const SPc &Pc, uint32 h, const char *pszFile) {
    const uint8 *pHeader = Pc.Get(h, 0x3c);
    uint32 lNum = R32(pHeader + 0x14);
    const uint8 *pTable = Pc.Get(R32(pHeader + 0x18), lNum * 4);
    if (!pTable)
        return;
    // PC triangles of every convertible object.
    STri *pAll = 0;
    uint32 lAll = 0, lCap = 0;
    STri *pShadow = 0;
    uint32 lShadow = 0, lShadowCap = 0;
    float fExtent = 0;
    uint32 lFirstObject = 0;
    for (uint32 i = 0; i != lNum; i++) {
        STri *pTris = 0;
        uint32 lTris = 0;
        float fObjExtent = 0;
        uint32 lObject = R32(pTable + 4 * i);
        bool bShadow = false;
        if (!ReadPcObject(Pc, lObject, &pTris, &lTris, &fObjExtent, &bShadow)) {
            g_Counts.lSkippedObjects++;
            continue;
        }
        if (bShadow) {
            for (uint32 t = 0; t != lTris; t++)
                pTris[t].lObject = lObject;
            if (lShadow + lTris > lShadowCap) {
                lShadowCap = (lShadow + lTris) * 2 + 16;
                pShadow = static_cast<STri *>(realloc(pShadow, lShadowCap * sizeof(STri)));
            }
            memcpy(pShadow + lShadow, pTris, lTris * sizeof(STri));
            lShadow += lTris;
            free(pTris);
            continue;
        }
        if (!lFirstObject)
            lFirstObject = lObject;
        for (uint32 t = 0; t != lTris; t++)
            pTris[t].lObject = lObject;
        if (fObjExtent > fExtent)
            fExtent = fObjExtent;
        if (lAll + lTris > lCap) {
            lCap = (lAll + lTris) * 2 + 16;
            pAll = static_cast<STri *>(realloc(pAll, lCap * sizeof(STri)));
        }
        memcpy(pAll + lAll, pTris, lTris * sizeof(STri));
        lAll += lTris;
        free(pTris);
    }
    g_Counts.lHeaders++;
    g_Counts.lPcTriangles += lAll;
    // Decode the converted chain.
    SPrimDecodeSizes Sizes;
    if (!PrimDecodeQuery(h, &Sizes)) {
        g_Counts.lDecodeFailures++;
        printf("%s: header %u: decode query failed\n", pszFile, h);
        free(pAll);
        return;
    }
    SPrimDecodeMesh Mesh;
    memset(&Mesh, 0, sizeof(Mesh));
    Mesh.Capacity = Sizes;
    Mesh.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc((Sizes.lNrSubMeshes + 1) * sizeof(SPrimDecodeSubMesh)));
    Mesh.pVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrVertices + 1) * sizeof(SPrimDecodeVertex)));
    Mesh.pIndices = static_cast<uint16 *>(malloc((Sizes.lNrIndices + 1) * sizeof(uint16)));
    Mesh.pKeyVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrKeyVertices + 1) * sizeof(SPrimDecodeVertex)));
    if (!PrimDecode(h, &Mesh)) {
        g_Counts.lDecodeFailures++;
        printf("%s: header %u: decode failed\n", pszFile, h);
    }
    uint32 lDecoded = Mesh.Used.lNrIndices / 3;
    if (getenv("PC_PRIMS_DUMP") && static_cast<uint32>(atoi(getenv("PC_PRIMS_DUMP"))) == h) {
        for (uint32 i = 0; i != lAll && i < 4; i++)
            printf("pc tri %u: (%.2f %.2f %.2f) (%.2f %.2f %.2f) (%.2f %.2f %.2f) obj %u tol %.4f\n", i, pAll[i].p[0][0], pAll[i].p[0][1],
                pAll[i].p[0][2], pAll[i].p[1][0], pAll[i].p[1][1], pAll[i].p[1][2], pAll[i].p[2][0], pAll[i].p[2][1], pAll[i].p[2][2],
                pAll[i].lObject, pAll[i].fTol);
        for (uint32 s = 0; s != Mesh.Used.lNrSubMeshes; s++) {
            const SPrimDecodeSubMesh &Sub = Mesh.pSubMeshes[s];
            printf("sub %u: prim %u verts %u indices %u flags %x\n", s, Sub.lPrim, Sub.lNrVertices, Sub.lNrIndices, Sub.lFlags);
            for (uint32 t = 0; t + 2 < Sub.lNrIndices && t < 12; t += 3) {
                const SPrimDecodeVertex *pV = Mesh.pVertices + Sub.lFirstVertex;
                const SPrimDecodeVertex *a = pV + Mesh.pIndices[Sub.lFirstIndex + t], *b = pV + Mesh.pIndices[Sub.lFirstIndex + t + 1],
                                        *c = pV + Mesh.pIndices[Sub.lFirstIndex + t + 2];
                printf("  tri (%.2f %.2f %.2f) (%.2f %.2f %.2f) (%.2f %.2f %.2f)\n", a->vPosition[0], a->vPosition[1], a->vPosition[2],
                    b->vPosition[0], b->vPosition[1], b->vPosition[2], c->vPosition[0], c->vPosition[1], c->vPosition[2]);
            }
        }
    }
    g_Counts.lDecodedTriangles += lDecoded;
    // Spatial hash of PC triangle centroids.
    float fTol = 2e-3f;
    for (uint32 i = 0; i != lAll; i++)
        if (pAll[i].fTol > fTol)
            fTol = pAll[i].fTol;
    float fCell = fTol * 8.0f;
    uint32 lSlots = 64;
    while (lSlots < lAll * 2)
        lSlots *= 2;
    uint32 *pHeads = static_cast<uint32 *>(malloc(lSlots * 4));
    uint32 *pNext = static_cast<uint32 *>(malloc((lAll + 1) * 4));
    memset(pHeads, 0xff, lSlots * 4);
    for (uint32 i = 0; i != lAll; i++) {
        float c[3];
        Centroid(pAll[i].p, c);
        uint32 s = SGrid::Hash(static_cast<int32>(floorf(c[0] / fCell)), static_cast<int32>(floorf(c[1] / fCell)),
                       static_cast<int32>(floorf(c[2] / fCell)))
            & (lSlots - 1);
        pNext[i] = pHeads[s];
        pHeads[s] = i;
    }
    uint32 lMatched = 0;
    for (uint32 s = 0; s != Mesh.Used.lNrSubMeshes; s++) {
        const SPrimDecodeSubMesh &Sub = Mesh.pSubMeshes[s];
        // The root holds the first object's first sub-prim; the others sit at
        // their object's handle (a split object's extra sub-prims at new ones).
        uint32 lObject = Sub.lPrim == h ? lFirstObject : Sub.lPrim;
        bool bKnown = false;
        for (uint32 i = 0; i != lNum && !bKnown; i++)
            bKnown = R32(pTable + 4 * i) == lObject;
        // A sub-prim at a new handle (an object a second header also lists)
        // shares its streams with the record at the object's handle.
        const uint8 *pSubRecord = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[Sub.lPrim]);
        for (uint32 i = 0; i != lNum && !bKnown && pSubRecord; i++) {
            uint32 o = R32(pTable + 4 * i);
            const uint8 *pRecord = o < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[o]) : 0;
            if (pRecord && R32(pRecord + 0x20) && R32(pRecord + 0x20) == R32(pSubRecord + 0x20)) {
                lObject = o;
                bKnown = true;
            }
        }
        const bool bRestrict = bKnown;
        const SPrimDecodeVertex *pV = Mesh.pVertices + Sub.lFirstVertex;
        for (uint32 t = 0; t + 2 < Sub.lNrIndices; t += 3) {
            const SPrimDecodeVertex *aV[3] = { pV + Mesh.pIndices[Sub.lFirstIndex + t], pV + Mesh.pIndices[Sub.lFirstIndex + t + 1],
                pV + Mesh.pIndices[Sub.lFirstIndex + t + 2] };
            float d[3][3];
            for (int k = 0; k != 3; k++)
                memcpy(d[k], aV[k]->vPosition, 12);
            float c[3];
            Centroid(d, c);
            int32 cx = static_cast<int32>(floorf(c[0] / fCell)), cy = static_cast<int32>(floorf(c[1] / fCell)),
                  cz = static_cast<int32>(floorf(c[2] / fCell));
            int32 lFound = -1, lRot = 0;
            double fErr = 0, fBestScore = 0;
            for (int dx = -1; dx <= 1; dx++)
                for (int dy = -1; dy <= 1; dy++)
                    for (int dz = -1; dz <= 1; dz++) {
                        uint32 slot = SGrid::Hash(cx + dx, cy + dy, cz + dz) & (lSlots - 1);
                        for (uint32 i = pHeads[slot]; i != 0xffffffffu; i = pNext[i]) {
                            if (pAll[i].bMatched || (bKnown && pAll[i].lObject != lObject))
                                continue;
                            for (int r = 0; r != 3; r++) {
                                double e = 0, eu = 0;
                                bool bOk = true;
                                for (int k = 0; k != 3 && bOk; k++) {
                                    for (int a = 0; a != 3; a++) {
                                        double de = fabs(d[k][a] - pAll[i].p[(k + r) % 3][a]);
                                        if (de > pAll[i].fTol) {
                                            bOk = false;
                                            break;
                                        }
                                        if (de > e)
                                            e = de;
                                    }
                                    for (int a = 0; a != 2; a++)
                                        eu += fabs(aV[k]->vUV[a] - pAll[i].uv[(k + r) % 3][a]);
                                }
                                if (bOk && (lFound < 0 || e + eu < fBestScore)) {
                                    lFound = static_cast<int32>(i);
                                    lRot = r;
                                    fErr = e;
                                    fBestScore = e + eu;
                                }
                            }
                        }
                    }
            if (lFound < 0 && bKnown) {
                // Merged objects: B's triangles are drawn by A's sub-prim.
                bKnown = false;
                t -= 3;
                continue;
            }
            if (lFound < 0) {
                g_Counts.lUnmatchedTriangles++;
                bKnown = bRestrict;
                continue;
            }
            bKnown = bRestrict;
            STri &T = pAll[lFound];
            T.bMatched = true;
            lMatched++;
            if (fErr > g_Counts.fMaxPosError)
                g_Counts.fMaxPosError = fErr;
            if (g_bVerbose && fErr > 0.05)
                printf("%s: header %u sub-prim %u: position error %.4f at (%.2f %.2f %.2f), tolerance %.4f\n", pszFile, h, Sub.lPrim,
                    fErr, d[0][0], d[0][1], d[0][2], T.fTol);
            bool bHidden = (Sub.lFlags & PRIMDECODE_HIDDEN) != 0;
            for (int k = 0; k != 3; k++) {
                int pk = (k + lRot) % 3;
                if (!bHidden && (Sub.lFlags & PRIMDECODE_UVS)) {
                    double eu = fmax(fabs(aV[k]->vUV[0] - T.uv[pk][0]), fabs(aV[k]->vUV[1] - T.uv[pk][1]));
                    if (eu > g_Counts.fMaxUVError)
                        g_Counts.fMaxUVError = eu;
                    if (eu > Sub.fUVScale + 1e-4)
                        g_Counts.lUVErrors++;
                    double en = 0;
                    for (int a = 0; a != 3; a++)
                        en = fmax(en, fabs(aV[k]->vNormal[a] - T.n[pk][a]));
                    if (en > 0.06)
                        g_Counts.lNormalErrors++;
                    if (Sub.lFlags & PRIMDECODE_TANGENTS) {
                        // Dot3: the tangent frame is the PC's at 1/127 (counted off past 0.06, as normals).
                        double et = 0;
                        for (int a = 0; a != 3; a++) {
                            et = fmax(et, fabs(aV[k]->vTangent[a] - T.t[pk][a]));
                            et = fmax(et, fabs(aV[k]->vBiNormal[a] - T.b[pk][a]));
                        }
                        g_Counts.lTangentChecks++;
                        if (et > 0.06)
                            g_Counts.lTangentErrors++;
                    }
                }
                if ((Sub.lFlags & PRIMDECODE_BONES) && T.lBone[pk] >= 0) {
                    int best = 0;
                    for (int b = 1; b != 4; b++)
                        if (aV[k]->aBoneWeight[b] > aV[k]->aBoneWeight[best])
                            best = b;
                    // Ties: any listed bone with the top weight is fine.
                    bool bBone = false;
                    for (int b = 0; b != 4; b++)
                        if (aV[k]->aBoneWeight[b] == aV[k]->aBoneWeight[best] && aV[k]->aBoneIndex[b] == T.lBone[pk])
                            bBone = true;
                    if (!bBone) {
                        g_Counts.lBoneErrors++;
                        if (g_bVerbose && g_Counts.lBoneErrors < 20)
                            printf("%s: header %u sub-prim %u: PC bone %d (weight %.3f), decoded bones %u %u %u %u weights %u %u %u %u\n",
                                pszFile, h, Sub.lPrim, T.lBone[pk], T.fWeight[pk], aV[k]->aBoneIndex[0], aV[k]->aBoneIndex[1],
                                aV[k]->aBoneIndex[2], aV[k]->aBoneIndex[3], aV[k]->aBoneWeight[0], aV[k]->aBoneWeight[1],
                                aV[k]->aBoneWeight[2], aV[k]->aBoneWeight[3]);
                    } else if (fabs(aV[k]->aBoneWeight[best] / 255.0 - T.fWeight[pk]) > 3.0 / 255.0)
                        g_Counts.lWeightErrors++;
                }
            }
        }
    }
    g_Counts.lMatchedTriangles += lMatched;
    CheckShadows(h, pShadow, lShadow, pszFile);
    free(pShadow);
    if (lDecoded == lAll && lMatched == lAll)
        g_Counts.lHeadersExact++;
    else {
        if (lDecoded != lAll)
            g_Counts.lHeadersCountMismatch++;
        if (g_bVerbose)
            printf("%s: header %u: pc %u triangles, decoded %u, matched %u\n", pszFile, h, lAll, lDecoded, lMatched);
    }
    free(pHeads);
    free(pNext);
    free(pAll);
    free(Mesh.pSubMeshes);
    free(Mesh.pVertices);
    free(Mesh.pIndices);
    free(Mesh.pKeyVertices);
}

void Install(uint8 *pBuffer) {
    const SPrimBufferHeader *pHeader = reinterpret_cast<const SPrimBufferHeader *>(pBuffer);
    const SHandleTableEntry *pHandles = reinterpret_cast<const SHandleTableEntry *>(pBuffer + pHeader->lHandleTableOffset);
    memset(g_apPrimHandleToPointerTable, 0, sizeof(g_apPrimHandleToPointerTable));
    for (uint32 lHandle = 0; lHandle < pHeader->lNumHandles; lHandle++) {
        if (pHandles[lHandle].lRefCount)
            g_apPrimHandleToPointerTable[lHandle] = reinterpret_cast<SPrims *>(pBuffer + pHandles[lHandle].lOffset);
    }
    g_apPrimHandleToPointerTable[0] = 0;
}

// ---------------------------------------------------------------------------
// Collision trees

struct SOctLayout {
    uint32 lRecords;
    uint32 aOffset[65536];
    uint32 lTableStart;
    uint32 lEntries;
};

bool ParseOct(const uint8 *pOct, size_t lSize, SOctLayout *pL) {
    uint32 o = 16;
    for (;;) {
        if (o + 4 > lSize)
            return false;
        if (R32(pOct + o) == 0xffffffffu)
            break;
        bool bColi = false;
        if (R32(pOct + o) && o + 0x20 <= lSize)
            for (uint32 i = 0x14; i != 0x20; i++)
                bColi |= pOct[o + i] != 0;
        if (bColi)
            break;
        for (uint32 k = 0; k != 5; k++) {
            uint32 lSz = R32(pOct + o);
            o += lSz ? 0x20 + ((lSz + 15) & ~15u) : 0x10;
            if (o > lSize)
                return false;
        }
    }
    pL->lRecords = 0;
    while (o + 4 <= lSize && R32(pOct + o) != 0xffffffffu) {
        if (pL->lRecords == 65536 || R32(pOct + o) < 0x34 || R32(pOct + o) > lSize - o)
            return false;
        pL->aOffset[pL->lRecords++] = o;
        o += R32(pOct + o);
    }
    if (o + 4 > lSize)
        return false;
    pL->lTableStart = o + 4;
    pL->lEntries = static_cast<uint32>((lSize - o - 4) / 8);
    return true;
}

// ZCollisionPS2::GetVerticesFromId: lCount vertices of a window.
bool DecodeWindow(uint32 lLo, uint32 lHi, float *pOut, uint32 *plCount) {
    const uint8 *pRec = reinterpret_cast<const uint8 *>(lHi < 0xa000 ? g_apPrimHandleToPointerTable[lHi] : 0);
    if (!pRec || (R16(pRec + 2) != 0 && R16(pRec + 2) != 6))
        return false;
    uint32 lCount = lLo & 0xffff, lChunk = (lLo >> 24) & 0x7f, lFirst = (lLo >> 16) & 0xff;
    if (lCount < 3 || lCount > 16 || lChunk >= pRec[0x43])
        return false;
    const uint8 *pChunks = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(pRec + 0x3c)]);
    const uint8 *pPacket = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(pRec + 0x20)]);
    if (!pChunks || !pPacket)
        return false;
    for (uint32 c = 0; c != lChunk; c++)
        pPacket += pChunks[0x1c * c] * 16;
    const uint8 *pChunk = pChunks + 0x1c * lChunk;
    if (lFirst + lCount > pChunk[3])
        return false;
    float fScale = RF(pChunk + 8);
    bool b8 = R32(pPacket + 0x1c) == ((static_cast<uint32>(pChunk[3]) << 16) | (pChunk[3] + 3u) | 0x6e008000u);
    int32 aRun[3] = { static_cast<int32>(R32(pPacket)), static_cast<int32>(R32(pPacket + 4)), static_cast<int32>(R32(pPacket + 8)) };
    for (uint32 e = 0; e != lFirst + lCount; e++) {
        for (uint32 a = 0; a != 3; a++) {
            int32 d = b8 ? static_cast<int8>(pPacket[32 + 4 * e + a]) : static_cast<int16>(R16(pPacket + 32 + 8 * e + 2 * a));
            aRun[a] += d;
            if (e >= lFirst)
                pOut[3 * (e - lFirst) + a] = static_cast<float>(aRun[a]) * fScale;
        }
    }
    *plCount = lCount;
    return true;
}

void CheckCollision(const SPc &Pc, const uint8 *pOct, size_t lOct, const uint8 *pNew, size_t lNew, const char *pszFile) {
    static SOctLayout Old, New;
    if (!ParseOct(pOct, lOct, &Old) || !ParseOct(pNew, lNew, &New) || Old.lRecords != New.lRecords) {
        printf("%s: collision layout differs\n", pszFile);
        g_Counts.lOctFailures++;
        return;
    }
    // Roots: the converted root of a PC header names the rebuilt record of the PC header's tree.
    for (uint32 h = 1; h < Pc.lNum; h++) {
        const uint8 *pHeader = Pc.Get(h, 0x40);
        if (!pHeader || R16(pHeader + 2) != 7 || Pc.Size(h) != 0x40 || !R32(pHeader + 0x1c))
            continue;
        uint32 lOldColi = R32(pHeader + 0x1c);
        int32 r = -1;
        for (uint32 i = 0; i != Old.lRecords && r < 0; i++)
            if (Old.aOffset[i] + 5 == lOldColi)
                r = static_cast<int32>(i);
        const uint8 *pRoot = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[h]);
        uint16 lType = pRoot ? R16(pRoot + 2) : 0xffff;
        if (lType != 0 && lType != 1 && lType != 6)
            continue;
        if (r < 0) {
            g_Counts.lColiRootsNoTree++;
            continue;
        }
        if (R32(pRoot + 0x30) == New.aOffset[r] + 5)
            g_Counts.lColiRootsOk++;
        else {
            g_Counts.lColiRootsBad++;
            if (g_bVerbose)
                printf("%s: root %u lColiId %#x, expected %#x\n", pszFile, h, R32(pRoot + 0x30), New.aOffset[r] + 5);
        }
    }
    for (uint32 r = 0; r != Old.lRecords; r++) {
        g_Counts.lColiTrees++;
        // PC side: the objects the PC tree covers, all their triangles.
        const uint8 *pOldTree = pOct + Old.aOffset[r] + 0x20;
        uint32 lOldSize = R32(pOct + Old.aOffset[r]) - 0x20;
        uint32 lOldObjOffset = R32(pOldTree);
        uint32 lOldObjects = (lOldSize - lOldObjOffset) / 16;
        uint32 aObjects[512];
        uint32 lNrObjects = 0;
        for (uint32 i = 0; i != lOldObjects; i++) {
            uint32 lEntry = R32(pOldTree + lOldObjOffset + 16 * i) / 8;
            if (lEntry >= Old.lEntries)
                continue;
            uint32 o = R32(pOct + Old.lTableStart + 8 * lEntry + 4);
            bool bSeen = false;
            for (uint32 k = 0; k != lNrObjects && !bSeen; k++)
                bSeen = aObjects[k] == o;
            if (!bSeen && lNrObjects < 512)
                aObjects[lNrObjects++] = o;
        }
        STri *pAll = 0;
        uint32 lAll = 0, lCap = 0;
        for (uint32 k = 0; k != lNrObjects; k++) {
            STri *pTris = 0;
            uint32 lTris = 0;
            float fExtent = 0;
            bool bShadow = false;
            if (!ReadPcObject(Pc, aObjects[k], &pTris, &lTris, &fExtent, &bShadow) || bShadow) {
                free(pTris);
                continue;
            }
            for (uint32 t = 0; t != lTris; t++)
                pTris[t].lObject = aObjects[k];
            if (lAll + lTris > lCap) {
                lCap = (lAll + lTris) * 2 + 16;
                pAll = static_cast<STri *>(realloc(pAll, lCap * sizeof(STri)));
            }
            memcpy(pAll + lAll, pTris, lTris * sizeof(STri));
            lAll += lTris;
            free(pTris);
        }
        g_Counts.lColiPcTriangles += lAll;
        float fTol = 2e-3f;
        for (uint32 i = 0; i != lAll; i++)
            if (pAll[i].fTol > fTol)
                fTol = pAll[i].fTol;
        float fCell = fTol * 8.0f;
        uint32 lSlots = 64;
        while (lSlots < lAll * 2)
            lSlots *= 2;
        uint32 *pHeads = static_cast<uint32 *>(malloc(lSlots * 4));
        uint32 *pNext = static_cast<uint32 *>(malloc((lAll + 1) * 4));
        memset(pHeads, 0xff, lSlots * 4);
        for (uint32 i = 0; i != lAll; i++) {
            float c[3];
            Centroid(pAll[i].p, c);
            uint32 sl = SGrid::Hash(static_cast<int32>(floorf(c[0] / fCell)), static_cast<int32>(floorf(c[1] / fCell)),
                            static_cast<int32>(floorf(c[2] / fCell)))
                & (lSlots - 1);
            pNext[i] = pHeads[sl];
            pHeads[sl] = i;
        }
        // Converted side: walk the tree as the engine does.
        const uint8 *pTree = pNew + New.aOffset[r] + 0x20;
        float aOrigin[3] = { RF(pTree + 4), RF(pTree + 8), RF(pTree + 12) };
        float fScale = RF(pTree + 16);
        uint32 lObjOffset = R32(pTree);
        struct SVisit {
            uint32 lNode, lDepth, aCentre[3];
        } aStack[512];
        uint32 lStack = 0;
        SVisit Root = { 0, 0, { 0x8000, 0x8000, 0x8000 } };
        aStack[lStack++] = Root;
        while (lStack) {
            SVisit V = aStack[--lStack];
            const uint8 *pNode = pTree + 0x14 + 6 * V.lNode;
            uint32 lInfo = R16(pNode), lFirstChild = R16(pNode + 2), lFirstObject = R16(pNode + 4);
            uint32 lCount = (lInfo >> 3) & 0xfff;
            uint32 lEdge = 0x10000u >> V.lDepth;
            for (uint32 i = 0; i != lCount; i++) {
                const uint8 *pObj = pTree + lObjOffset + 16 * (lFirstObject + i);
                uint32 lId = R32(pObj);
                uint16 aMin[3] = { R16(pObj + 4), R16(pObj + 6), R16(pObj + 8) };
                uint16 aMax[3] = { R16(pObj + 10), R16(pObj + 12), R16(pObj + 14) };
                if (V.lDepth)
                    for (uint32 a = 0; a != 3; a++)
                        if (static_cast<int32>(aMin[a]) < static_cast<int32>(V.aCentre[a] - lEdge) || aMax[a] > V.aCentre[a] + lEdge)
                            g_Counts.lColiNodeErrors++;
                if (lId % 8 || lId / 8 >= New.lEntries) {
                    g_Counts.lColiBadEntries++;
                    continue;
                }
                uint32 lLo = R32(pNew + New.lTableStart + lId), lHi = R32(pNew + New.lTableStart + lId + 4);
                float aV[16 * 3];
                uint32 lVerts = 0;
                if (!DecodeWindow(lLo, lHi, aV, &lVerts)) {
                    g_Counts.lColiBadEntries++;
                    continue;
                }
                g_Counts.lColiWindows++;
                // The PC object this window's sub-prim draws: its converted record shares the streams.
                uint32 lWindowObject = 0;
                const uint8 *pSubRec = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[lHi]);
                for (uint32 k = 0; k != lNrObjects && !lWindowObject; k++) {
                    const uint8 *pObjRec = aObjects[k] < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[aObjects[k]]) : 0;
                    if (pObjRec && pSubRec && (aObjects[k] == lHi || R32(pObjRec + 0x20) == R32(pSubRec + 0x20)))
                        lWindowObject = aObjects[k];
                }
                for (uint32 v = 0; v != lVerts; v++)
                    for (uint32 a = 0; a != 3; a++) {
                        double q = (static_cast<double>(aV[3 * v + a]) - aOrigin[a]) * fScale + 32768.0;
                        int64 lq = static_cast<int64>(q);
                        if (lq < 0)
                            lq = 0;
                        if (lq > 0xffff)
                            lq = 0xffff;
                        if (lq < aMin[a] || lq > aMax[a])
                            g_Counts.lColiBoundErrors++;
                    }
                // Triangles in CalcSubStripLineCollision's order and winding.
                bool bDirection = (lLo >> 31) != 0;
                for (uint32 t = 0; t + 2 < lVerts; t++) {
                    const float *a0 = aV + 3 * t;
                    const float *a1 = bDirection ? aV + 3 * (t + 2) : aV + 3 * (t + 1);
                    const float *a2 = bDirection ? aV + 3 * (t + 1) : aV + 3 * (t + 2);
                    bDirection = !bDirection;
                    g_Counts.lColiTriangles++;
                    float d[3][3];
                    memcpy(d[0], a0, 12);
                    memcpy(d[1], a1, 12);
                    memcpy(d[2], a2, 12);
                    float c[3];
                    Centroid(d, c);
                    int32 cx = static_cast<int32>(floorf(c[0] / fCell)), cy = static_cast<int32>(floorf(c[1] / fCell)),
                          cz = static_cast<int32>(floorf(c[2] / fCell));
                    int32 lFound = -1;
                    bool bSame = false;
                    double fBest = 0;
                    for (int dx = -1; dx <= 1; dx++)
                        for (int dy = -1; dy <= 1; dy++)
                            for (int dz = -1; dz <= 1; dz++) {
                                uint32 sl = SGrid::Hash(cx + dx, cy + dy, cz + dz) & (lSlots - 1);
                                for (uint32 i = pHeads[sl]; i != 0xffffffffu; i = pNext[i]) {
                                    if (pAll[i].bMatched || (lWindowObject && pAll[i].lObject != lWindowObject))
                                        continue;
                                    // STri holds the strip decoder's winding (PC i0, i2, i1); the collision
                                    // winding should be the PC one: compare with both.
                                    for (int w = 0; w != 2; w++)
                                        for (int rr = 0; rr != 3; rr++) {
                                            double e = 0;
                                            bool bOk = true;
                                            for (int k = 0; k != 3 && bOk; k++) {
                                                int pk = w ? (3 - k + rr) % 3 : (k + rr) % 3;
                                                for (int a = 0; a != 3; a++) {
                                                    double de = fabs(d[k][a] - pAll[i].p[pk][a]);
                                                    if (de > pAll[i].fTol) {
                                                        bOk = false;
                                                        break;
                                                    }
                                                    e += de;
                                                }
                                            }
                                            if (bOk && (lFound < 0 || e < fBest)) {
                                                lFound = static_cast<int32>(i);
                                                bSame = w == 1;
                                                fBest = e;
                                            }
                                        }
                                }
                            }
                    if (lFound >= 0) {
                        pAll[lFound].bMatched = true;
                        g_Counts.lColiMatched++;
                        if (bSame)
                            g_Counts.lColiWindingSame++;
                    }
                }
            }
            if (lFirstChild) {
                for (uint32 ch = lFirstChild;; ch++) {
                    const uint8 *pChild = pTree + 0x14 + 6 * ch;
                    uint32 lOct = R16(pChild) & 7;
                    uint32 lHalf = 0x8000u >> (V.lDepth + 1);
                    SVisit C = { ch, V.lDepth + 1, { 0, 0, 0 } };
                    for (uint32 a = 0; a != 3; a++)
                        C.aCentre[a] = (lOct >> a & 1) ? V.aCentre[a] + lHalf : V.aCentre[a] - lHalf;
                    if (lStack < 512)
                        aStack[lStack++] = C;
                    if (R16(pChild) & 0x8000)
                        break;
                }
            }
        }
        if (g_bVerbose) {
            uint32 lUnmatched = 0;
            for (uint32 i = 0; i != lAll; i++)
                if (!pAll[i].bMatched) {
                    if (!lUnmatched)
                        printf("%s: collision tree %u: PC triangle (%.3f %.3f %.3f) (%.3f %.3f %.3f) (%.3f %.3f %.3f) of object %u not matched\n",
                            pszFile, r, pAll[i].p[0][0], pAll[i].p[0][1], pAll[i].p[0][2], pAll[i].p[1][0], pAll[i].p[1][1],
                            pAll[i].p[1][2], pAll[i].p[2][0], pAll[i].p[2][1], pAll[i].p[2][2], aObjects[0]);
                    lUnmatched++;
                }
            if (lUnmatched)
                printf("%s: collision tree %u: %u of %u PC triangles unmatched\n", pszFile, r, lUnmatched, lAll);
        }
        free(pHeads);
        free(pNext);
        free(pAll);
    }
}

// Scatter fields: every PC header holding one scatter object (type 9, 0x80
// bytes) is a PS2 SScatterHeader at the header's handle, followed by its tile
// grid in 8 x 8 sub-grids; decoding the byte deltas as the port's grass draw
// does (zoldviewgrasssdl.cpp) rebuilds every PC vertex position within half a
// quantisation step per axis, with the PC tile id, colour and size, and the
// master tiles and distribution are the PC ones.
void CheckScatter(const SPc &Pc, const char *pszFile) {
    for (uint32 h = 1; h < Pc.lNum; h++) {
        if (Pc.Type(h) != 7 || Pc.Size(h) != 0x40 || !Pc.Get(h, 0x40))
            continue;
        const uint8 *pHeader = Pc.Get(h, 0x40);
        const uint8 *pTable = Pc.Get(R32(pHeader + 0x18), 4);
        if (R32(pHeader + 0x14) != 1 || !pTable)
            continue;
        uint32 o = R32(pTable);
        const uint8 *p = Pc.Get(o, 0x80);
        if (!p || Pc.Type(o) != 9 || Pc.Size(o) != 0x80)
            continue;
        g_Counts.lScatterPc++;
        uint32 lTileX = p[0x28], lTileZ = p[0x29], lColumns = lTileX + 1;
        const uint8 *pVertices = Pc.Get(o + 1, 20 * lColumns * (lTileZ + 1));
        const uint8 *r = h < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[h]) : 0;
        const char *pszWhy = 0;
        if (!r || R16(r + 2) != 9)
            pszWhy = "is not a scatter record";
        else if (!pVertices)
            pszWhy = "has no PC vertex block";
        else if (memcmp(r + 0x38, p + 0x28, 4) || memcmp(r + 0x78, p + 0x40, 24) || R32(r + 0x5c) != R32(p + 0x38))
            pszWhy = "has a record that differs from the PC object";
        else {
            const uint8 *pMaster = R32(r + 0x48) < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(r + 0x48)]) : 0;
            const uint8 *pMasterPc = Pc.Get(R32(p + 0x2c), 0x80);
            if (!pMaster || !pMasterPc || memcmp(pMaster, pMasterPc, 0x80))
                pszWhy = "has different master tiles";
        }
        float vBaseline[3], vScale[3];
        const uint8 *pTiles = r ? r + 0xa0 : 0;
        for (uint32 c = 0; !pszWhy && c != 3; c++) {
            memcpy(&vBaseline[c], r + 0x60 + 4 * c, 4);
            memcpy(&vScale[c], r + 0x6c + 4 * c, 4);
        }
        for (uint32 lSubZ = 0; !pszWhy && lSubZ * 8 < lTileZ; lSubZ++) {
            uint32 lStopZ = lTileZ - lSubZ * 8 < 8 ? lTileZ - lSubZ * 8 : 8;
            for (uint32 lSubX = 0; !pszWhy && lSubX * 8 < lTileX; lSubX++) {
                uint32 lStopX = lTileX - lSubX * 8 < 8 ? lTileX - lSubX * 8 : 8;
                float vRowStart[3];
                memcpy(vRowStart, pTiles, 12);
                if (R32(pTiles + 12) != ((lStopZ << 4) | lStopX))
                    pszWhy = "has a sub-grid header with the wrong counts";
                pTiles += 16;
                uint32 lNr = (lStopX + 1) * (lStopZ + 1);
                for (uint32 z = 0; z <= lStopZ; z++) {
                    float vPos[3] = { vRowStart[0], vRowStart[1], vRowStart[2] };
                    for (uint32 x = 0; x <= lStopX; x++) {
                        const uint8 *t = pTiles + 8 * (z * (lStopX + 1) + x);
                        const uint8 *v = pVertices + 20 * ((lSubZ * 8 + z) * lColumns + lSubX * 8 + x);
                        for (uint32 c = 0; c != 3; c++) {
                            vPos[c] += static_cast<float>(t[c]) * vScale[c] + vBaseline[c];
                            float fPc;
                            memcpy(&fPc, v + 8 + 4 * c, 4);
                            float fError = fabsf(vPos[c] - fPc);
                            if (fError > g_Counts.fScatterMaxError)
                                g_Counts.fScatterMaxError = fError;
                            if (fError > vScale[c] * 0.5f + 0.01f + fabsf(fPc) * 1e-6f)
                                pszWhy = "has a vertex off its PC position";
                        }
                        if (x == 0)
                            memcpy(vRowStart, vPos, 12);
                        if (t[3] != v[0] || t[4] != v[2] || t[5] != v[3] || t[6] != v[4] || t[7] != v[1])
                            pszWhy = "has a vertex with another id, colour or size";
                        g_Counts.lScatterVertices++;
                    }
                }
                pTiles += (lNr * 8 + 15) / 16 * 16;
            }
        }
        if (pszWhy) {
            printf("%s: header %u scatter %u %s\n", pszFile, h, o, pszWhy);
            g_Counts.lScatterBad++;
        } else {
            g_Counts.lScatterConverted++;
        }
    }
}

// Water patches: every visible PC water object (type 11, 0xb0 bytes) of a
// header is a type 11 record at its handle, in the header's chain (the root
// when the header holds nothing else), whose SPrimWaterPatch repeats the PC
// grid, size, position, waves and group, followed by the PC water extension
// (pcwater.h) with the object's UV rectangle; a patch with the reflection
// pass has texture 0xffff and the projective flag (a mirror group), the
// others no texture.
void CheckWater(const SPc &Pc, const char *pszFile) {
    for (uint32 h = 1; h < Pc.lNum; h++) {
        if (Pc.Type(h) != 7 || Pc.Size(h) != 0x40 || !Pc.Get(h, 0x40))
            continue;
        const uint8 *pHeader = Pc.Get(h, 0x40);
        uint32 lCount = R32(pHeader + 0x14);
        const uint8 *pTable = Pc.Get(R32(pHeader + 0x18), 4 * lCount);
        if (!pTable)
            continue;
        for (uint32 i = 0; i != lCount; i++) {
            uint32 o = R32(pTable + 4 * i);
            const uint8 *p = Pc.Get(o, 0xb0);
            if (!p || Pc.Type(o) != 11 || Pc.Size(o) != 0xb0)
                continue;
            g_Counts.lWaterPc++;
            if (R32(p + 0x1c) & 0x800000) {
                g_Counts.lWaterHidden++;
                continue;
            }
            const char *pszWhy = 0;
            const uint8 *r = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[o]);
            const uint8 *t = r && R32(r + 0x18) < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(r + 0x18)]) : 0;
            bool bInChain = false;
            for (uint32 c = h, n = 0; c && c < 0xa000 && g_apPrimHandleToPointerTable[c] && n != 4096; n++) {
                const uint8 *q = reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[c]);
                if (R16(q + 2) == 11 && R32(q + 0x18) == (r ? R32(r + 0x18) : 0))
                    bInChain = true;
                c = R32(q + 8);
            }
            if (!r || R16(r + 2) != 11 || r[0x43] != 0)
                pszWhy = "is not a water record";
            else if (!t)
                pszWhy = "has no patch";
            else if (memcmp(t + 0x38, p + 0x28, 8) || memcmp(t + 0x40, p + 0x30, 8) || memcmp(t + 0x48, p + 0x38, 12) || memcmp(t + 0x58, p + 0x48, 0x50) || R32(t + 0xa8) != R32(p + 0x98))
                pszWhy = "has a patch that differs from the PC object";
            else if (!bInChain)
                pszWhy = "is not in its header's chain";
            else if (R32(t + PCWATER_OFFSET) != PCWATER_MAGIC || memcmp(t + PCWATER_OFFSET + 0x14, p + 0x9c, 16))
                pszWhy = "has no PC water extension with the object's UV rectangle";
            else if (R16(r + 4) != ((R32(t + PCWATER_OFFSET + 4) & PCWATER_REFLECTION) ? 0xffff : 0) || ((R32(t + 0x54) & 1) != 0) != ((R32(t + PCWATER_OFFSET + 4) & PCWATER_REFLECTION) != 0))
                pszWhy = "has a texture or projective flag that disagrees with its reflection pass";
            else if (lCount == 1 && R16(reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[h]) + 2) != 11)
                pszWhy = "is not the root of a water-only header";
            if (pszWhy) {
                printf("%s: header %u water %u %s\n", pszFile, h, o, pszWhy);
                g_Counts.lWaterBad++;
            } else {
                g_Counts.lWaterConverted++;
            }
        }
    }
}

// The decal systems of the converted .PRP against the installed buffer.
void CheckDecals(const char *pszFile, const uint8 *pPrp, size_t lPrp, uint32 lNumHandles) {
    SPcDecalSystems Systems;
    char szError[128];
    if (!PcFindDecalSystems(pPrp, lPrp, &Systems, szError, sizeof(szError))) {
        printf("%s: converted properties unreadable: %s\n", pszFile, szError);
        g_Counts.lDecalBad++;
        return;
    }
    static uint8 s_aSeen[0xa000];
    memset(s_aSeen, 0, sizeof(s_aSeen));
    for (uint32 s = 0; s != Systems.lCount; s++) {
        const SPcDecalSystem &S = Systems.aSystems[s];
        int32 lMax = static_cast<int32>(R32(pPrp + S.lMaxNrMarksOffset));
        g_Counts.lDecalSystems++;
        if (lMax <= 0 || (lMax & (lMax - 1)) || static_cast<uint32>(lMax) > S.lArraySize) {
            printf("%s: decal system %u: m_lMaxNrMarks %d for %u entries\n", pszFile, s, lMax, S.lArraySize);
            g_Counts.lDecalBad++;
            continue;
        }
        for (uint32 k = 0; k != static_cast<uint32>(lMax); k++) {
            uint32 h = R32(pPrp + S.lArrayOffset + 5 * k + 1);
            const char *pszWhy = 0;
            const uint8 *p = h && h < lNumHandles && h < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[h]) : 0;
            g_Counts.lDecalMarks++;
            if (!p)
                pszWhy = "names no block";
            else if (s_aSeen[h])
                pszWhy = "is named twice";
            else if (R16(p + 2) != PRIMTYPE_STRIPS)
                pszWhy = "is not a strips prim";
            else if (R16(p + 6) != 0)
                pszWhy = "has a draw entry";
            if (!pszWhy) {
                s_aSeen[h] = 1;
                const uint8 *pChunks = R32(p + 0x3c) < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(p + 0x3c)]) : 0;
                const uint8 *pVerts = R32(p + 0x20) < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(p + 0x20)]) : 0;
                const uint8 *pUVs = R32(p + 0x38) < 0xa000 ? reinterpret_cast<const uint8 *>(g_apPrimHandleToPointerTable[R32(p + 0x38)]) : 0;
                uint32 lElems = 0;
                if (!pChunks || !pVerts || !pUVs || !p[0x43])
                    pszWhy = "lacks chunks, vertices or UVs";
                for (uint32 c = 0; !pszWhy && c != p[0x43]; c++) {
                    const uint8 *pChunk = pChunks + 0x1c * c;
                    uint32 lChunkElems = pChunk[3];
                    // SetPrimExtraData's test for a 16-bit packet; an 8-bit
                    // one would take a different pointer step.
                    if (R32(pVerts + 28) != ((lChunkElems << 16) | (lChunkElems + 3) | 0x6d008000u) || R32(pUVs + 28) != ((lChunkElems << 16) | (lChunkElems + 4) | 0x6d008000u))
                        pszWhy = "has packets SetPrimExtraData does not expect";
                    else if (R32(pChunk + 4) >= 0xa000 || !g_apPrimHandleToPointerTable[R32(pChunk + 4)])
                        pszWhy = "has a chunk without lengths";
                    lElems += lChunkElems;
                    pVerts += 16 * pChunk[0];
                    pUVs += 16 * pChunk[1];
                }
                if (!pszWhy && lElems < 96)
                    pszWhy = "has no room for 32 triangles";
            }
            if (!pszWhy) {
                SPrimDecodeSizes Sizes;
                SPrimDecodeMesh Mesh;
                memset(&Mesh, 0, sizeof(Mesh));
                if (!PrimDecodeQuery(h, &Sizes) || Sizes.lNrSubMeshes != 1) {
                    pszWhy = "does not decode";
                } else {
                    Mesh.Capacity = Sizes;
                    Mesh.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc((Sizes.lNrSubMeshes + 1) * sizeof(SPrimDecodeSubMesh)));
                    Mesh.pVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrVertices + 1) * sizeof(SPrimDecodeVertex)));
                    Mesh.pIndices = static_cast<uint16 *>(malloc((Sizes.lNrIndices + 1) * sizeof(uint16)));
                    Mesh.pKeyVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrKeyVertices + 1) * sizeof(SPrimDecodeVertex)));
                    if (!PrimDecode(h, &Mesh) || Mesh.Used.lNrIndices != 96)
                        pszWhy = "does not decode to 32 triangles";
                    free(Mesh.pSubMeshes);
                    free(Mesh.pVertices);
                    free(Mesh.pIndices);
                    free(Mesh.pKeyVertices);
                }
            }
            if (pszWhy) {
                if (g_Counts.lDecalBad < 20 || g_bVerbose)
                    printf("%s: decal system %u mark %u: handle %u %s\n", pszFile, s, k, h, pszWhy);
                g_Counts.lDecalBad++;
            }
        }
    }
}

void TestFile(const char *pszPrm, const char *pszOutDir) {
    char szMat[1024];
    strncpy(szMat, pszPrm, sizeof(szMat) - 1);
    szMat[sizeof(szMat) - 1] = 0;
    size_t l = strlen(szMat);
    if (l > 4)
        strcpy(szMat + l - 3, "MAT");
    size_t lPrm = 0, lMat = 0;
    uint8 *pPrm = LoadFile(pszPrm, &lPrm);
    uint8 *pMat = LoadFile(szMat, &lMat);
    char szOct[1024];
    strcpy(szOct, szMat);
    strcpy(szOct + strlen(szOct) - 3, "OCT");
    size_t lOct = 0;
    uint8 *pOct = LoadFile(szOct, &lOct);
    char szPrp[1024];
    strcpy(szPrp, szMat);
    strcpy(szPrp + strlen(szPrp) - 3, "PRP");
    size_t lPrp = 0;
    uint8 *pPrp = LoadFile(szPrp, &lPrp);
    const char *pszName = strrchr(pszPrm, '/');
    const char *pszName2 = strrchr(pszPrm, '\\');
    if (pszName2 > pszName)
        pszName = pszName2;
    pszName = pszName ? pszName + 1 : pszPrm;
    g_Counts.lFiles++;
    if (!pPrm || !pMat) {
        printf("%s: cannot read the PRM or its MAT\n", pszName);
        g_Counts.lFailedFiles++;
        free(pPrm);
        free(pMat);
        free(pOct);
        free(pPrp);
        return;
    }
    SPcPrimsReport Report;
    uint8 *pOut = 0;
    size_t lOut = 0;
    double t0 = Now();
    bool bOk = PcConvertPrims(pPrm, lPrm, pMat, lMat, pOct, lOct, pPrp, lPrp, &pOut, &lOut, &Report);
    double fSeconds = Now() - t0;
    g_Counts.fTotalSeconds += fSeconds;
    if (fSeconds > g_Counts.fMaxSeconds)
        g_Counts.fMaxSeconds = fSeconds;
    if (!bOk) {
        printf("%s: conversion failed: %s\n", pszName, Report.szError);
        g_Counts.lFailedFiles++;
        free(pPrm);
        free(pMat);
        free(pOct);
        free(pPrp);
        return;
    }
    g_Counts.lBytesIn += lPrm;
    g_Counts.lBytesOut += lOut;
    if (Report.lHandlesOut > g_Counts.lMaxHandles)
        g_Counts.lMaxHandles = Report.lHandlesOut;
    if (pszOutDir) {
        char szOut[1024];
        // Several archives hold a Loader_Sequence.PRM: name the output after
        // the archive directory too (corpus-pc/<ARCHIVE>/...).
        char szArchive[256] = "";
        const char *pszCorpus = strstr(pszPrm, "corpus-pc");
        if (pszCorpus) {
            const char *pszStart = pszCorpus + 10;
            size_t i = 0;
            while (pszStart[i] && pszStart[i] != '/' && pszStart[i] != '\\' && i + 1 < sizeof(szArchive)) {
                szArchive[i] = pszStart[i];
                i++;
            }
            szArchive[i] = 0;
        }
        if (szArchive[0])
            snprintf(szOut, sizeof(szOut), "%s/%s__%s", pszOutDir, szArchive, pszName);
        else
            snprintf(szOut, sizeof(szOut), "%s/%s", pszOutDir, pszName);
        FILE *f = fopen(szOut, "wb");
        if (f) {
            fwrite(pOut, 1, lOut, f);
            fclose(f);
        }
        if (pOct) {
            uint8 *pNewOct = 0;
            size_t lNewOct = 0;
            if (PcConvertCollision(pOct, lOct, pPrm, lPrm, pMat, lMat, pPrp, lPrp, &pNewOct, &lNewOct, 0)) {
                strcpy(szOut + strlen(szOut) - 3, "OCT");
                f = fopen(szOut, "wb");
                if (f) {
                    fwrite(pNewOct, 1, lNewOct, f);
                    fclose(f);
                }
            }
            free(pNewOct);
        }
    }
    Install(pOut);
    uint8 *pNewPrp = 0;
    size_t lNewPrp = 0;
    uint32 lDecalMarks = 0, lDecalSystems = 0;
    if (pPrp) {
        g_Counts.lPrpFiles++;
        SPcPropertiesReport PrpReport;
        if (!PcConvertProperties(pPrp, lPrp, pPrm, lPrm, &pNewPrp, &lNewPrp, &PrpReport)) {
            printf("%s: properties conversion failed: %s\n", pszName, PrpReport.szError);
            g_Counts.lPrpFailures++;
        } else {
            lDecalMarks = PrpReport.lDecalMarks;
            lDecalSystems = PrpReport.lDecalSystems;
            CheckDecals(pszName, pNewPrp, lNewPrp, reinterpret_cast<const SPrimBufferHeader *>(pOut)->lNumHandles);
            if (pszOutDir) {
                char szOut[1024];
                snprintf(szOut, sizeof(szOut), "%s/%s", pszOutDir, pszName);
                const char *pszCorpus = strstr(pszPrm, "corpus-pc");
                if (pszCorpus) {
                    char szArchive[256];
                    size_t i = 0;
                    for (const char *q = pszCorpus + 10; *q && *q != '/' && *q != '\\' && i + 1 < sizeof(szArchive); q++)
                        szArchive[i++] = *q;
                    szArchive[i] = 0;
                    snprintf(szOut, sizeof(szOut), "%s/%s__%s", pszOutDir, szArchive, pszName);
                }
                strcpy(szOut + strlen(szOut) - 3, "PRP");
                FILE *f = fopen(szOut, "wb");
                if (f) {
                    fwrite(pNewPrp, 1, lNewPrp, f);
                    fclose(f);
                }
            }
        }
    }
    SPc Pc = { pPrm, lPrm, R32(pPrm + 4), pPrm + R32(pPrm) };
    const SPrimBufferHeader *pOutHeader = reinterpret_cast<const SPrimBufferHeader *>(pOut);
    const SHandleTableEntry *pOutTable = reinterpret_cast<const SHandleTableEntry *>(pOut + pOutHeader->lHandleTableOffset);
    uint32 lBad = 0, lChanged = 0;
    for (uint32 h = 1; h < Pc.lNum; h++) {
        if (!Pc.Refs(h))
            continue;
        uint16 lType = Pc.Type(h);
        const uint8 *pSrc = Pc.Get(h, 0);
        const SPrims *pNew = h < pOutHeader->lNumHandles ? g_apPrimHandleToPointerTable[h] : 0;
        uint32 lSize = Pc.Size(h);
        bool bPrim = (lType == 7 && lSize == 0x40) || (lType == 8 && lSize >= 0x40) || (lType == 12 && pSrc[0] == 0 && pSrc[1] == 0 && (lSize == 0x30 || lSize == 0x40 || lSize == 0x50));
        if (bPrim) {
            uint16 lNewType = pNew ? pNew->lType : 0xffff;
            bool bGood = (lType == 12) ? lNewType == 12 : (lNewType == 0 || lNewType == 1 || lNewType == 6 || lNewType == 9 || lNewType == 10 || lNewType == 11);
            if (!bGood) {
                lBad++;
                if (g_bVerbose)
                    printf("%s: handle %u (PC type %u) became type %u\n", pszName, h, lType, lNewType);
            }
            continue;
        }
        if (!pNew)
            continue;   // a freed PC internal
        if (lType == 2 && lSize == 0x20)
            continue;   // sprite arrays get a draw destination
        if (pOutTable[h].lSize != lSize || memcmp(pNew, pSrc, lSize)) {
            // A reused internal: only allowed when the PC block was a mesh internal.
            continue;
        }
    }
    g_Counts.lBadHandles += lBad;
    g_Counts.lChangedBlocks += lChanged;
    uint64 lMatchedBefore = g_Counts.lMatchedTriangles, lPcBefore = g_Counts.lPcTriangles;
    uint32 lHeadersBefore = g_Counts.lHeaders, lExactBefore = g_Counts.lHeadersExact;
    for (uint32 h = 1; h < Pc.lNum; h++) {
        if (Pc.Type(h) == 7 && Pc.Size(h) == 0x40 && Pc.Get(R32(Pc.Get(h, 0x40) + 0x18), 4))
            CheckHeader(Pc, h, pszName);
    }
    CheckWater(Pc, pszName);
    CheckScatter(Pc, pszName);
    if (pOct) {
        g_Counts.lOctFiles++;
        SPcCollisionReport ColiReport;
        uint8 *pNewOct = 0;
        size_t lNewOct = 0;
        double t1 = Now();
        if (!PcConvertCollision(pOct, lOct, pPrm, lPrm, pMat, lMat, pPrp, lPrp, &pNewOct, &lNewOct, &ColiReport)) {
            printf("%s: collision conversion failed: %s\n", pszName, ColiReport.szError);
            g_Counts.lOctFailures++;
        } else {
            double fOct = Now() - t1;
            if (fOct > g_Counts.fOctMaxSeconds)
                g_Counts.fOctMaxSeconds = fOct;
            g_Counts.lOctBytesIn += lOct;
            g_Counts.lOctBytesOut += lNewOct;
            CheckCollision(Pc, pOct, lOct, pNewOct, lNewOct, pszName);
            printf("%-28s collision %6.1f ms  trees %u  PC entries %u  objects %u (missing %u)  sub-prims %u  windows %u  "
                   "triangles %u  node max %u  tree max %u  bytes %u -> %u\n",
                pszName, fOct * 1000.0, ColiReport.lTrees, ColiReport.lPcEntries, ColiReport.lPcObjects, ColiReport.lObjectsMissing,
                ColiReport.lSubPrims, ColiReport.lWindows, ColiReport.lTriangles, ColiReport.lMaxNodeObjects, ColiReport.lMaxTreeObjects,
                static_cast<uint32>(lOct), static_cast<uint32>(lNewOct));
        }
        free(pNewOct);
    }
    printf("%-28s %6.1f ms  handles %5u -> %5u (reused %u, freed %u)  bytes %9u -> %9u  headers %5u exact %5u  objects %5u "
           "(static %u tween %u rigid %u skin %u; left out shadow %u scatter %u water %u failed %u)  subprims %5u chunks %6u "
           "triangles %7u/%7u matched %7llu/%7llu  lights %u sprites %u variants %u inside %u missing-mat %u  lengths %u (+%u shared) colours %u "
           "decals %u/%u dot3 %u scatter %u%s\n",
        pszName, fSeconds * 1000.0, Report.lHandlesIn, Report.lHandlesOut, Report.lHandlesReused, Report.lHandlesFreed,
        static_cast<uint32>(lPrm), static_cast<uint32>(lOut), g_Counts.lHeaders - lHeadersBefore, g_Counts.lHeadersExact - lExactBefore,
        Report.lObjects, Report.lObjectsStatic, Report.lObjectsTweened, Report.lObjectsRigid, Report.lObjectsWeighted, Report.lObjectsShadow,
        Report.lObjectsScatter, Report.lObjectsWater, Report.lObjectsFailed, Report.lSubPrims, Report.lChunks, Report.lTriangles,
        Report.lTrianglesIn, static_cast<unsigned long long>(g_Counts.lMatchedTriangles - lMatchedBefore),
        static_cast<unsigned long long>(g_Counts.lPcTriangles - lPcBefore), Report.lLights, Report.lSprites, Report.lVariantArrays,
        Report.lInsideBounds, Report.lMaterialsMissing, Report.lLengthBlocks, Report.lLengthsShared, Report.lColorStreams,
        lDecalMarks, lDecalSystems, Report.lDot3SubPrims, Report.lScatterConverted, lBad ? "  BAD HANDLES" : "");
    free(pOut);
    free(pPrm);
    free(pMat);
    free(pOct);
    free(pPrp);
    free(pNewPrp);
}

bool EndsWithPrm(const char *p) {
    size_t l = strlen(p);
    return l > 4 && (!strcmp(p + l - 4, ".PRM") || !strcmp(p + l - 4, ".prm"));
}

void Walk(const char *pszDir, const char *pszOutDir) {
#if defined(_WIN32)
    char szPattern[1024];
    snprintf(szPattern, sizeof(szPattern), "%s\\*", pszDir);
    WIN32_FIND_DATAA Data;
    HANDLE hFind = FindFirstFileA(szPattern, &Data);
    if (hFind == INVALID_HANDLE_VALUE)
        return;
    // Sorted traversal: collect names first.
    char (*pNames)[260] = static_cast<char (*)[260]>(malloc(4096 * 260));
    bool *pDirs = static_cast<bool *>(malloc(4096));
    uint32 n = 0;
    do {
        if (!strcmp(Data.cFileName, ".") || !strcmp(Data.cFileName, ".."))
            continue;
        if (n < 4096) {
            strncpy(pNames[n], Data.cFileName, 259);
            pNames[n][259] = 0;
            pDirs[n] = (Data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
            n++;
        }
    } while (FindNextFileA(hFind, &Data));
    FindClose(hFind);
    for (uint32 i = 1; i < n; i++)
        for (uint32 j = i; j > 0 && strcmp(pNames[j], pNames[j - 1]) < 0; j--) {
            char t[260];
            memcpy(t, pNames[j], 260);
            memcpy(pNames[j], pNames[j - 1], 260);
            memcpy(pNames[j - 1], t, 260);
            bool b = pDirs[j];
            pDirs[j] = pDirs[j - 1];
            pDirs[j - 1] = b;
        }
    for (uint32 i = 0; i != n; i++) {
        char szPath[1024];
        snprintf(szPath, sizeof(szPath), "%s\\%s", pszDir, pNames[i]);
        if (pDirs[i])
            Walk(szPath, pszOutDir);
        else if (EndsWithPrm(pNames[i]))
            TestFile(szPath, pszOutDir);
    }
    free(pNames);
    free(pDirs);
#else
    DIR *pDir = opendir(pszDir);
    if (!pDir)
        return;
    struct dirent *e;
    while ((e = readdir(pDir))) {
        if (e->d_name[0] == '.')
            continue;
        char szPath[1024];
        snprintf(szPath, sizeof(szPath), "%s/%s", pszDir, e->d_name);
        if (e->d_type == DT_DIR)
            Walk(szPath, pszOutDir);
        else if (EndsWithPrm(e->d_name))
            TestFile(szPath, pszOutDir);
    }
    closedir(pDir);
#endif
}

} // namespace

// --fuzz FILE.PRM N: N conversions of the PRM and its MAT with random bytes
// changed; the converter must reject or convert each without crashing, and
// whatever it accepts must install and decode (the decoders may fail on a
// sub-prim, they must not crash).
int Fuzz(const char *pszPrm, uint32 lRounds) {
    char szMat[1024];
    strncpy(szMat, pszPrm, sizeof(szMat) - 1);
    szMat[sizeof(szMat) - 1] = 0;
    size_t l = strlen(szMat);
    strcpy(szMat + l - 3, "MAT");
    size_t lPrm = 0, lMat = 0;
    uint8 *pPrm = LoadFile(pszPrm, &lPrm);
    uint8 *pMat = LoadFile(szMat, &lMat);
    if (!pPrm || !pMat) {
        printf("cannot read %s or its MAT\n", pszPrm);
        return 2;
    }
    uint8 *pPrmCopy = static_cast<uint8 *>(malloc(lPrm));
    uint8 *pMatCopy = static_cast<uint8 *>(malloc(lMat));
    uint32 lSeed = 12345, lAccepted = 0, lRejected = 0;
    for (uint32 r = 0; r != lRounds; r++) {
        memcpy(pPrmCopy, pPrm, lPrm);
        memcpy(pMatCopy, pMat, lMat);
        uint32 lChanges = 1 + (r % 64);
        for (uint32 c = 0; c != lChanges; c++) {
            lSeed = lSeed * 1103515245u + 12345u;
            bool bMat = (lSeed >> 8) % 4 == 0;
            lSeed = lSeed * 1103515245u + 12345u;
            size_t lAt = (lSeed >> 4) % (bMat ? lMat : lPrm);
            lSeed = lSeed * 1103515245u + 12345u;
            (bMat ? pMatCopy : pPrmCopy)[lAt] = static_cast<uint8>(lSeed >> 16);
        }
        uint8 *pOut = 0;
        size_t lOut = 0;
        SPcPrimsReport Report;
        if (getenv("PC_PRIMS_FUZZ_TRACE")) {
            fprintf(stderr, "round %u convert\n", r);
            fflush(stderr);
        }
        if (!PcConvertPrims(pPrmCopy, lPrm, pMatCopy, lMat, 0, 0, 0, 0, &pOut, &lOut, &Report)) {
            lRejected++;
            continue;
        }
        lAccepted++;
        if (getenv("PC_PRIMS_FUZZ_TRACE")) {
            fprintf(stderr, "round %u decode\n", r);
            fflush(stderr);
        }
        Install(pOut);
        // Decode the chains at the (unmutated) PC object headers' handles.
        const SPrimBufferHeader *pHeader = reinterpret_cast<const SPrimBufferHeader *>(pOut);
        SPc Pc = { pPrm, lPrm, R32(pPrm + 4), pPrm + R32(pPrm) };
        for (uint32 h = 1; h < pHeader->lNumHandles && h < Pc.lNum; h++) {
            const SPrims *pPrim = g_apPrimHandleToPointerTable[h];
            if (!pPrim || (pPrim->lType != 0 && pPrim->lType != 1) || Pc.Type(h) != 7)
                continue;
            SPrimDecodeSizes Sizes;
            if (!PrimDecodeQuery(h, &Sizes) || Sizes.lNrVertices > 4000000 || Sizes.lNrIndices > 12000000)
                continue;
            SPrimDecodeMesh Mesh;
            memset(&Mesh, 0, sizeof(Mesh));
            Mesh.Capacity = Sizes;
            Mesh.pSubMeshes = static_cast<SPrimDecodeSubMesh *>(malloc((Sizes.lNrSubMeshes + 1) * sizeof(SPrimDecodeSubMesh)));
            Mesh.pVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrVertices + 1) * sizeof(SPrimDecodeVertex)));
            Mesh.pIndices = static_cast<uint16 *>(malloc((Sizes.lNrIndices + 1) * sizeof(uint16)));
            Mesh.pKeyVertices = static_cast<SPrimDecodeVertex *>(malloc((Sizes.lNrKeyVertices + 1) * sizeof(SPrimDecodeVertex)));
            PrimDecode(h, &Mesh);
            free(Mesh.pSubMeshes);
            free(Mesh.pVertices);
            free(Mesh.pIndices);
            free(Mesh.pKeyVertices);
        }
        free(pOut);
    }
    printf("fuzz: %u rounds, %u converted, %u rejected, no crash\n", lRounds, lAccepted, lRejected);
    // The collision member: OCT bytes changed, the prims as they are.
    char szOct[1024];
    strcpy(szOct, szMat);
    strcpy(szOct + strlen(szOct) - 3, "OCT");
    size_t lOct = 0;
    uint8 *pOct = LoadFile(szOct, &lOct);
    if (pOct) {
        uint8 *pOctCopy = static_cast<uint8 *>(malloc(lOct));
        uint32 lOctAccepted = 0, lOctRejected = 0, lOctRounds = lRounds / 4 + 1;
        for (uint32 r = 0; r != lOctRounds; r++) {
            memcpy(pOctCopy, pOct, lOct);
            uint32 lChanges = 1 + (r % 32);
            for (uint32 c = 0; c != lChanges; c++) {
                lSeed = lSeed * 1103515245u + 12345u;
                size_t lAt = (lSeed >> 4) % lOct;
                lSeed = lSeed * 1103515245u + 12345u;
                pOctCopy[lAt] = static_cast<uint8>(lSeed >> 16);
            }
            uint8 *pOut = 0;
            size_t lOut = 0;
            if (PcConvertCollision(pOctCopy, lOct, pPrm, lPrm, pMat, lMat, 0, 0, &pOut, &lOut, 0))
                lOctAccepted++;
            else
                lOctRejected++;
            free(pOut);
        }
        printf("fuzz: %u collision rounds, %u converted, %u rejected, no crash\n", lOctRounds, lOctAccepted, lOctRejected);
        free(pOctCopy);
        free(pOct);
    }
    // The properties member: PRP bytes changed; the decal finder and the
    // PRM converter must agree on accepting it and on the decal count.
    char szPrp[1024];
    strcpy(szPrp, szMat);
    strcpy(szPrp + strlen(szPrp) - 3, "PRP");
    size_t lPrp = 0;
    uint8 *pPrp = LoadFile(szPrp, &lPrp);
    if (pPrp) {
        uint8 *pPrpCopy = static_cast<uint8 *>(malloc(lPrp));
        uint32 lPrpAccepted = 0, lPrpRejected = 0, lPrpDisagree = 0, lPrpRounds = lRounds / 4 + 1;
        for (uint32 r = 0; r != lPrpRounds; r++) {
            memcpy(pPrpCopy, pPrp, lPrp);
            uint32 lChanges = 1 + (r % 32);
            for (uint32 c = 0; c != lChanges; c++) {
                lSeed = lSeed * 1103515245u + 12345u;
                size_t lAt = (lSeed >> 4) % lPrp;
                lSeed = lSeed * 1103515245u + 12345u;
                pPrpCopy[lAt] = static_cast<uint8>(lSeed >> 16);
            }
            uint8 *pOut = 0, *pPrims = 0;
            size_t lOut = 0, lPrims = 0;
            SPcPropertiesReport PrpReport;
            SPcPrimsReport Report;
            bool bProperties = PcConvertProperties(pPrpCopy, lPrp, pPrm, lPrm, &pOut, &lOut, &PrpReport);
            bool bPrims = PcConvertPrims(pPrm, lPrm, pMat, lMat, 0, 0, pPrpCopy, lPrp, &pPrims, &lPrims, &Report);
            // Both see the same systems: the PRM's handle count grows by
            // PC_DECAL_PRIM_HANDLES per mark.
            uint32 lPlain = 0;
            if (bPrims && bProperties && PrpReport.lDecalMarks) {
                uint8 *pPlain = 0;
                size_t lPlainSize = 0;
                SPcPrimsReport PlainReport;
                if (PcConvertPrims(pPrm, lPrm, pMat, lMat, 0, 0, &pPlain, &lPlainSize, &PlainReport))
                    lPlain = PlainReport.lHandlesOut;
                free(pPlain);
            }
            if (bProperties != bPrims || (bPrims && PrpReport.lDecalMarks && Report.lHandlesOut != lPlain + PrpReport.lDecalMarks * PC_DECAL_PRIM_HANDLES))
                lPrpDisagree++;
            if (bProperties)
                lPrpAccepted++;
            else
                lPrpRejected++;
            free(pOut);
            free(pPrims);
        }
        printf("fuzz: %u properties rounds, %u converted, %u rejected, %u disagreements, no crash\n", lPrpRounds, lPrpAccepted,
            lPrpRejected, lPrpDisagree);
        free(pPrpCopy);
        free(pPrp);
    }
    free(pPrmCopy);
    free(pMatCopy);
    free(pPrm);
    free(pMat);
    return 0;
}

int main(int argc, char **argv) {
    if (argc == 4 && !strcmp(argv[1], "--fuzz"))
        return Fuzz(argv[2], static_cast<uint32>(atoi(argv[3])));
    const char *pszOutDir = 0;
    int i = 1;
    for (; i < argc && argv[i][0] == '-'; i++) {
        if (!strcmp(argv[i], "-v"))
            g_bVerbose = true;
        else if (!strcmp(argv[i], "--out") && i + 1 < argc)
            pszOutDir = argv[++i];
        else if (!strcmp(argv[i], "--pc-shading"))
            PcPrimsSetPcShading(true);
    }
    if (i >= argc) {
        printf("usage: pc_prims_test [-v] [--pc-shading] [--out DIR] FILE.PRM|DIR...\n");
        return 2;
    }
    memset(&g_Counts, 0, sizeof(g_Counts));
    for (; i < argc; i++) {
        if (EndsWithPrm(argv[i]))
            TestFile(argv[i], pszOutDir);
        else
            Walk(argv[i], pszOutDir);
    }
    const SCounts &C = g_Counts;
    printf("\n%u files, %u failed; %u headers, %u exact, %u with a different triangle count, %u decode failures\n", C.lFiles,
        C.lFailedFiles, C.lHeaders, C.lHeadersExact, C.lHeadersCountMismatch, C.lDecodeFailures);
    printf("triangles: PC %llu, decoded %llu, matched %llu, unmatched %llu; max position error %.5f, max uv error %.5f\n",
        static_cast<unsigned long long>(C.lPcTriangles), static_cast<unsigned long long>(C.lDecodedTriangles),
        static_cast<unsigned long long>(C.lMatchedTriangles), static_cast<unsigned long long>(C.lUnmatchedTriangles), C.fMaxPosError,
        C.fMaxUVError);
    printf("dot3: %llu vertex tangent frames checked, %llu off\n", static_cast<unsigned long long>(C.lTangentChecks),
        static_cast<unsigned long long>(C.lTangentErrors));
    printf("vertex checks: uv errors %llu, normal errors %llu, bone errors %llu, weight errors %llu\n",
        static_cast<unsigned long long>(C.lUVErrors), static_cast<unsigned long long>(C.lNormalErrors),
        static_cast<unsigned long long>(C.lBoneErrors), static_cast<unsigned long long>(C.lWeightErrors));
    printf("handles: %u bad, largest table %u of 40960; objects left out %u; time %.2f s total, %.1f ms worst; bytes %llu -> %llu\n",
        C.lBadHandles, C.lMaxHandles, C.lSkippedObjects, C.fTotalSeconds, C.fMaxSeconds * 1000.0,
        static_cast<unsigned long long>(C.lBytesIn), static_cast<unsigned long long>(C.lBytesOut));
    printf("shadows: %u meshes, PC triangles %llu, matched %llu, intensity errors %llu, decode failures %u\n", C.lShadowMeshes,
        static_cast<unsigned long long>(C.lShadowPcTriangles), static_cast<unsigned long long>(C.lShadowMatched),
        static_cast<unsigned long long>(C.lShadowIntensityErrors), C.lShadowDecodeFailures);
    // Shadow meshes have sliver triangles whose vertices coincide within the
    // tolerance; best-fit matching leaves a handful (7 of 1,177,282 on the
    // Steam data) paired with a neighbour, so a few in a million may stay unmatched.
    printf("collision: %u OCTs (%u failed), %u trees, %llu windows, %llu triangles; PC triangles covered %llu, matched %llu "
           "(PC winding %llu); bound errors %llu, node errors %llu, bad entries %llu; roots ok %u, wrong %u, no tree %u; "
           "bytes %llu -> %llu, worst %.1f ms\n",
        C.lOctFiles, C.lOctFailures, C.lColiTrees, static_cast<unsigned long long>(C.lColiWindows),
        static_cast<unsigned long long>(C.lColiTriangles), static_cast<unsigned long long>(C.lColiPcTriangles),
        static_cast<unsigned long long>(C.lColiMatched), static_cast<unsigned long long>(C.lColiWindingSame),
        static_cast<unsigned long long>(C.lColiBoundErrors), static_cast<unsigned long long>(C.lColiNodeErrors),
        static_cast<unsigned long long>(C.lColiBadEntries), C.lColiRootsOk, C.lColiRootsBad, C.lColiRootsNoTree,
        static_cast<unsigned long long>(C.lOctBytesIn), static_cast<unsigned long long>(C.lOctBytesOut), C.fOctMaxSeconds * 1000.0);
    bool bColiOk = C.lOctFailures == 0 && C.lColiBoundErrors == 0 && C.lColiNodeErrors == 0 && C.lColiBadEntries == 0 && C.lColiRootsBad == 0 && C.lColiMatched == C.lColiTriangles && C.lColiMatched == C.lColiPcTriangles;
    bool bShadowsOk = C.lShadowDecodeFailures == 0 && (C.lShadowPcTriangles - C.lShadowMatched) * 100000 <= C.lShadowPcTriangles;
    printf("decals: %u PRPs (%u failed), %u systems, %u marks, %u bad\n", C.lPrpFiles, C.lPrpFailures, C.lDecalSystems, C.lDecalMarks,
        C.lDecalBad);
    printf("water: %u PC patches, %u hidden (left out), %u converted, %u bad\n", C.lWaterPc, C.lWaterHidden, C.lWaterConverted, C.lWaterBad);
    printf("scatter: %u PC fields, %u converted, %u bad; %u tile vertices, max position error %.3f\n", C.lScatterPc, C.lScatterConverted,
        C.lScatterBad, C.lScatterVertices, C.fScatterMaxError);
    bool bDecalsOk = C.lPrpFailures == 0 && C.lDecalBad == 0 && C.lWaterBad == 0 && C.lScatterBad == 0;
    bool bPass = bColiOk && bShadowsOk && bDecalsOk && C.lFailedFiles == 0 && C.lDecodeFailures == 0 && C.lBadHandles == 0 && C.lUnmatchedTriangles == 0 && C.lMatchedTriangles == C.lPcTriangles;
    printf("%s\n", bPass ? "PASS" : "FAIL");
    return bPass ? 0 : 1;
}
