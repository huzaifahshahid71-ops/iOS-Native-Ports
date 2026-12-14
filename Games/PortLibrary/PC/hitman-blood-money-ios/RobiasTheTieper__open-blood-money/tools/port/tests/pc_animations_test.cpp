// Checks port/engine/system/_sdl/pcdata/pcanimations.cpp against the PS2 data.
//
// For every PC scene ANM it runs PcConvertAnimations, times it, and compares
// what the engine decodes from the converted PC member with what it decodes
// from the PS2 member of the same scene. Decoding uses the engine's own
// StreamPacker::DePackVector (src/engine/animation/streampacker.cpp, linked
// in), called the way Animation::Header::DePackState, DePackQuats, DePackPose
// and GetGround call it. Animations are paired by name (k-th occurrence with
// k-th occurrence); bones and poses by name.
//
// usage: pc_animations_test <pc corpus> <ps2 corpus> [-v]
//        pc_animations_test --merge <pc corpus> <ps2 corpus> [-v]
//          PcMergeAnimations (pc_animations, pcanimmerge.cpp) on every scene
//          pair: the strict checks that the PS2 numbering is kept, and the
//          states with the setting off against on (docs/internals/formats/anm.md,
//          "The PC animations in the PS2 game")
//   corpora as unzipped by build/pc-only/unzipall.py: <ARCHIVE>/Scenes/.../*.ANM,
//   PS2 directories named <dir>_<first 8 letters of the scene name>.
//
// Build (Windows, zig; see docs/internals/formats/anm.md, "PC version"):
//   F="-target x86_64-windows-gnu -O2 -DNON_MATCHING -fsigned-char -fno-strict-aliasing
//      -fno-delete-null-pointer-checks -ffp-contract=off -std=gnu++98 -fno-exceptions -fno-rtti
//      -nostdinc++ -Isrc -Iport"
//   zig c++ $F tools/port/tests/pc_animations_test.cpp port/engine/system/_sdl/pcdata/pcanimations.cpp
//      port/engine/system/_sdl/pcdata/pcanimmerge.cpp
//      src/engine/animation/streampacker.cpp src/engine/zstdlib/zmath.cpp -o build/pc-only/anm/pc_animations_test.exe

#include "engine/system/_sdl/pcdata/pcanimations.h"
#include "engine/animation/animation.h"
#include "engine/animation/streampacker.h"
#include "engine/zstdlib/zmath.h"
#include <dirent.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <ctype.h>
#if defined(_WIN32)
#include <windows.h>
#else
#include <time.h>
#endif

// ---------------------------------------------------------------------------
// What streampacker.cpp and zmath.cpp need from the rest of the engine. Only
// qpul (zmath.cpp) and DePackVector run; the other math functions zmath.cpp
// references are never called here.

unsigned char g_Scratchpad[SCRATCHPAD_SIZE];
class ZSysInterface;
ZSysInterface *g_pSysInterface;

static void Unused(const char *pszName) {
    fprintf(stderr, "unexpected call to %s\n", pszName);
    abort();
}
float vlen(const float *) {
    Unused("vlen");
    return 0;
}
float vlen2(const float *) {
    Unused("vlen2");
    return 0;
}
float fast_atanf(float) {
    Unused("fast_atanf");
    return 0;
}
void vscalar(float *, const float *, const V1) { Unused("vscalar"); }
void vneg(float *, const float *) { Unused("vneg"); }
float vnorm(float *) {
    Unused("vnorm");
    return 0;
}
float vnorm(float *, const float *) {
    Unused("vnorm");
    return 0;
}
void vcross(float *, const float *, const float *) { Unused("vcross"); }
void mcpy(float *, const float *) { Unused("mcpy"); }
void vmmul(float *, const float *, const float *) { Unused("vmmul"); }
void vmtmul(float *, const float *, const float *) { Unused("vmtmul"); }
void mmtmul(float *, const float *, const float *) { Unused("mmtmul"); }
void vmmul(float *, const float *) { Unused("vmmul"); }
void mmtmul(float *, const float *) { Unused("mmtmul"); }
void vmtmul(float *, const float *) { Unused("vmtmul"); }

// ---------------------------------------------------------------------------

static double Now() {
#if defined(_WIN32)
    LARGE_INTEGER t, f;
    QueryPerformanceCounter(&t);
    QueryPerformanceFrequency(&f);
    return static_cast<double>(t.QuadPart) / static_cast<double>(f.QuadPart);
#else
    timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec * 1e-9;
#endif
}

static uint8 *LoadFile(const char *pszPath, size_t *plSize) {
    FILE *pFile = fopen(pszPath, "rb");
    if (!pFile)
        return 0;
    fseek(pFile, 0, SEEK_END);
    long lSize = ftell(pFile);
    fseek(pFile, 0, SEEK_SET);
    uint8 *pData = static_cast<uint8 *>(malloc(lSize + 16));
    memset(pData + lSize, 0, 16);
    size_t lRead = fread(pData, 1, lSize, pFile);
    fclose(pFile);
    if (lRead != static_cast<size_t>(lSize)) {
        free(pData);
        return 0;
    }
    *plSize = lSize;
    return pData;
}

static bool IsDir(const char *pszPath) {
    struct stat St;
    return stat(pszPath, &St) == 0 && S_ISDIR(St.st_mode);
}

// First *.ANM below pszDir (depth first).
static bool FindAnm(const char *pszDir, char *pszOut, size_t lOut) {
    DIR *pDir = opendir(pszDir);
    if (!pDir)
        return false;
    bool bFound = false;
    while (dirent *pEnt = readdir(pDir)) {
        if (pEnt->d_name[0] == '.')
            continue;
        char szPath[1024];
        snprintf(szPath, sizeof(szPath), "%s/%s", pszDir, pEnt->d_name);
        if (IsDir(szPath)) {
            if (FindAnm(szPath, pszOut, lOut)) {
                bFound = true;
                break;
            }
            continue;
        }
        size_t n = strlen(pEnt->d_name);
        if (n > 4 && !strcasecmp(pEnt->d_name + n - 4, ".ANM")) {
            snprintf(pszOut, lOut, "%s", szPath);
            bFound = true;
            break;
        }
    }
    closedir(pDir);
    return bFound;
}

static uint32 Read32(const uint8 *p) {
    return p[0] | (p[1] << 8) | (p[2] << 16) | (static_cast<uint32>(p[3]) << 24);
}

// ---------------------------------------------------------------------------
// A parsed ANM (enough to find what the engine reads)

struct SHeader {
    int16 m_States, m_OrgStartFrame, m_Frames, m_RealFPS;
    int32 m_Mask, m_Size, m_StateOffset, m_QuatOffset, m_GroundOffset, m_MetaDataOffset, m_PoseDataOffset;
    float m_BlendFrames, m_CycleDist[3];
    int32 m_OldControl, m_SoundIndex;
    uint32 m_Name;
};
typedef char check_header[sizeof(SHeader) == 0x40 ? 1 : -1];

struct SAnm {
    const uint8 *pFile;
    size_t lSize;
    int32 alWords[13];
    const SHeader *pHeaders;    // file records (copied: the member may be unaligned)
    SHeader *pCopies;
    uint8 *pData;               // m_Data
    int32 lPos;
    const char **ppAnimNames;
    const char **ppBoneNames;
    int32 lBones;
    const char **ppPoseNames;
    int32 lPoses;
    const uint8 *pMeta;         // chunk 8 data
};

static const char **NameList(const uint8 *p, int32 lSize, int32 lCount) {
    const char **pp = static_cast<const char **>(malloc(sizeof(char *) * (lCount + 1)));
    int32 lPos = 0;
    for (int32 i = 0; i < lCount; i++) {
        pp[i] = reinterpret_cast<const char *>(p + lPos);
        lPos += static_cast<int32>(strlen(pp[i])) + 1;
    }
    return pp;
}

static bool ParseAnm(const uint8 *pFile, size_t lSize, SAnm *pOut) {
    memset(pOut, 0, sizeof(*pOut));
    pOut->pFile = pFile;
    pOut->lSize = lSize;
    uint32 lChildren = Read32(pFile + 12);
    uint32 lPos = 16;
    const uint8 *pDb = 0;
    for (uint32 i = 0; i < lChildren; i++) {
        uint32 lName = Read32(pFile + lPos);
        uint32 lTotal = Read32(pFile + lPos + 4);
        uint32 lData = (lTotal & 0xc0000000u) ? lPos + Read32(pFile + lPos + 8) : lPos + 8;
        if (lName == 4)
            pDb = pFile + lData;
        if (lName == 8)
            pOut->pMeta = pFile + lData;
        lPos += lTotal & 0x3fffffffu;
    }
    if (!pDb)
        return false;
    for (int i = 0; i < 13; i++)
        pOut->alWords[i] = static_cast<int32>(Read32(pDb + 4 * i));
    int32 lCount = pOut->alWords[0];
    pOut->pCopies = static_cast<SHeader *>(malloc(sizeof(SHeader) * (lCount + 1)));
    memcpy(pOut->pCopies, pDb + 52, sizeof(SHeader) * lCount);
    pOut->pHeaders = pOut->pCopies;
    pOut->lPos = pOut->alWords[1];
    // DePackVector reads up to two bytes past a stream; give it an aligned copy with slack.
    pOut->pData = static_cast<uint8 *>(calloc(pOut->lPos + 64, 1));
    const uint8 *pStreams = pDb + 52 + 0x40 * lCount;
    memcpy(pOut->pData, pStreams, pOut->lPos);
    const uint8 *pNames = pStreams + pOut->lPos;
    pOut->lBones = pOut->alWords[5];
    pOut->ppBoneNames = NameList(pNames, pOut->alWords[2], pOut->lBones);
    pNames += pOut->alWords[2];
    pOut->ppAnimNames = NameList(pNames, pOut->alWords[3], lCount);
    pNames += pOut->alWords[3];
    pOut->lPoses = pOut->alWords[7];
    pOut->ppPoseNames = NameList(pNames, pOut->alWords[4], pOut->lPoses);
    return true;
}

static void FreeAnm(SAnm *p) {
    free(p->pCopies);
    free(p->pData);
    free(p->ppAnimNames);
    free(p->ppBoneNames);
    free(p->ppPoseNames);
}

// ---------------------------------------------------------------------------
// Statistics

struct SErr {
    double dMax, dSum;
    uint64 lCount;
    void Add(double d) {
        if (d > dMax)
            dMax = d;
        dSum += d;
        lCount++;
    }
    double Mean() const { return lCount ? dSum / lCount : 0.0; }
    void Merge(const SErr &o) {
        if (o.dMax > dMax)
            dMax = o.dMax;
        dSum += o.dSum;
        lCount += o.lCount;
    }
};

enum {
    STATE_FLOATS = 104,     // ZHumanState: Q4 m_Quats[10], float m_Floats[64]
    MAX_BONE_IDS = 1024,
    BONE_STRIDE = 12        // floats DePackVector writes for one quaternion bone channel
};

struct SStats {
    SErr QuatComp;          // per component, sign-aligned
    SErr QuatAngle;         // degrees between the rotations
    SErr Angle;             // type 0 channels (radians, around the circle)
    SErr Generic;           // type 2 channels
    SErr aFloat[64];        // per ZHumanState::m_Floats index
    SErr aQuat[10];         // per quaternion, degrees
    uint64 lStateFrames;
    uint32 lStateStreams, lStateIdentical, lStateIdsDiffer;
    uint32 lOther, lOtherExact, lOtherDiffer;     // quaternion, ground and pose streams
    uint32 lUncompressed, lUncompressedExact;
    uint32 lHeaderDiff[10];
    uint32 lMetaSame, lMetaDiff;
    uint32 lSoundDiff, lSoundNonZero;
    uint32 lPairs, lUnpaired;
};

static const char *const s_apszFields[10] = { "m_States", "m_OrgStartFrame", "m_Frames", "m_RealFPS", "m_Mask",
    "m_BlendFrames", "m_CycleDist", "m_OldControl", "m_Size", "stream presence" };

static int16 s_aStateId2Pos[74];

static void InitStateLookup() {
    // ZHumanState::SetCompressionRatio: quaternions at 4 * id, floats at 40 + (id - 10).
    for (int i = 0; i < 10; i++)
        s_aStateId2Pos[i] = static_cast<int16>(i * 4);
    for (int i = 0; i < 64; i++)
        s_aStateId2Pos[i + 10] = static_cast<int16>(i + 40);
}

// The channel types of a state stream by id (low nibble of its lps byte).
static void StreamTypes(const uint8 *pStream, int *pTypes, int lIds, uint16 *pIds, int *plCount) {
    int n = pStream[0];
    for (int i = 0; i < lIds; i++)
        pTypes[i] = -1;
    for (int c = 0; c < n; c++) {
        int lId = pStream[1 + 2 * c] | (pStream[2 + 2 * c] << 8);
        pIds[c] = static_cast<uint16>(lId);
        if (lId < lIds)
            pTypes[lId] = pStream[1 + 2 * n + c] & 0xf;
    }
    *plCount = n;
}

static uint32 StreamLength(const uint8 *p, int lSamples) {
    uint32 n = p[0];
    uint32 lHead = 1 + 3 * n;
    lHead += lHead & 1;
    uint32 lHeaders = p[lHead + 2] | (p[lHead + 3] << 8);
    uint32 lSlots = (lSamples + 7) >> 3;
    uint32 lOffsets = lHead + 6 + 2 * lHeaders;
    uint32 lKeys = lOffsets + 2 * (lSlots + 1);
    return lKeys + 2 * (p[lOffsets + 2 * lSlots] | (p[lOffsets + 2 * lSlots + 1] << 8));
}

static double AngleDiff(double a, double b) {
    double d = fabs(a - b);
    d = fmod(d, 2.0 * M_PI);
    if (d > M_PI)
        d = 2.0 * M_PI - d;
    return d;
}

static void CompareState(SAnm &A, const SHeader &Ha, SAnm &B, const SHeader &Hb, SStats &S, bool bVerbose, const char *pszName) {
    const uint8 *pa = A.pData + Ha.m_StateOffset;
    const uint8 *pb = B.pData + Hb.m_StateOffset;
    int aTypes[74], bTypes[74], na, nb;
    uint16 aIds[256], bIds[256];
    StreamTypes(pa, aTypes, 74, aIds, &na);
    StreamTypes(pb, bTypes, 74, bIds, &nb);
    S.lStateStreams++;
    if (na != nb || memcmp(aIds, bIds, na * sizeof(uint16)))
        S.lStateIdsDiffer++;
    uint32 la = StreamLength(pa, Ha.m_Frames), lb = StreamLength(pb, Hb.m_Frames);
    if (la == lb && !memcmp(pa, pb, la))
        S.lStateIdentical++;
    int lFrames = Ha.m_Frames;
    double dWorst = 0;
    for (int f2 = 0; f2 <= 2 * (lFrames - 1); f2++) {
        float fFrame = 0.5f * f2;
        float aState[STATE_FLOATS], bState[STATE_FLOATS];
        for (int i = 0; i < STATE_FLOATS; i++)
            aState[i] = bState[i] = 1e30f;
        StreamPacker::DePackVector(const_cast<uint8 *>(pa), Ha.m_Frames, fFrame, s_aStateId2Pos, aState, 65535);
        StreamPacker::DePackVector(const_cast<uint8 *>(pb), Hb.m_Frames, fFrame, s_aStateId2Pos, bState, 65535);
        S.lStateFrames++;
        for (int q = 0; q < 10; q++) {
            if (aTypes[q] < 0 && bTypes[q] < 0)
                continue;
            const float *x = aState + 4 * q, *y = bState + 4 * q;
            double dPlus = 0, dMinus = 0, dDot = 0, dNa = 0, dNb = 0;
            for (int k = 0; k < 4; k++) {
                dPlus = fmax(dPlus, fabs(x[k] - y[k]));
                dMinus = fmax(dMinus, fabs(x[k] + y[k]));
                dDot += x[k] * y[k];
                dNa += x[k] * x[k];
                dNb += y[k] * y[k];
            }
            double dCos = fabs(dDot) / sqrt(dNa * dNb);
            double dDeg = dCos >= 1.0 ? 0.0 : 2.0 * acos(dCos) * 180.0 / M_PI;
            S.QuatComp.Add(fmin(dPlus, dMinus));
            S.QuatAngle.Add(dDeg);
            S.aQuat[q].Add(dDeg);
            if (dDeg > dWorst)
                dWorst = dDeg;
        }
        for (int i = 0; i < 64; i++) {
            int t = aTypes[10 + i];
            if (t < 0 && bTypes[10 + i] < 0)
                continue;
            double x = aState[40 + i], y = bState[40 + i];
            double d = t == 0 ? AngleDiff(x, y) : fabs(x - y);
            (t == 0 ? S.Angle : S.Generic).Add(d);
            S.aFloat[i].Add(d);
        }
    }
    if (bVerbose && dWorst > 1.0)
        printf("    %s: quaternion off by %.2f degrees\n", pszName, dWorst);
}

// Quaternion, ground or pose stream: decode both at every whole frame with ids
// mapped by bone (or pose) name and require identical floats.
static bool CompareVector(SAnm &A, int32 lOa, SAnm &B, int32 lOb, int lFrames, const int16 *pMapA, const int16 *pMapB,
    int lSlots, int lStride) {
    float *pa = static_cast<float *>(malloc(sizeof(float) * (lSlots * lStride + 16)));
    float *pb = static_cast<float *>(malloc(sizeof(float) * (lSlots * lStride + 16)));
    bool bSame = true;
    for (int f = 0; f < lFrames && bSame; f++) {
        for (int i = 0; i < lSlots * lStride + 16; i++)
            pa[i] = pb[i] = 1e30f;
        StreamPacker::DePackVector(A.pData + lOa, lFrames, static_cast<float>(f), const_cast<int16 *>(pMapA), pa, 65535);
        StreamPacker::DePackVector(B.pData + lOb, lFrames, static_cast<float>(f), const_cast<int16 *>(pMapB), pb, 65535);
        bSame = !memcmp(pa, pb, sizeof(float) * (lSlots * lStride + 16));
    }
    free(pa);
    free(pb);
    return bSame;
}

static int FindName(const char **pp, int n, const char *psz) {
    for (int i = 0; i < n; i++) {
        if (!strcasecmp(pp[i], psz))
            return i;
    }
    return -1;
}

static bool SameMetaKeys(const SAnm &A, int32 la, const SAnm &B, int32 lb) {
    if (la == -1 || lb == -1)
        return la == lb;
    uint32 n = Read32(A.pMeta + la);
    if (n != Read32(B.pMeta + lb))
        return false;
    return !memcmp(A.pMeta + la, B.pMeta + lb, 16 * (n + 1));
}

static void CompareFiles(SAnm &A, SAnm &B, SStats &S, bool bVerbose) {
    int32 lCa = A.alWords[0], lCb = B.alWords[0];
    // bone and pose id maps: PS2 id -> PS2 slot, PC id -> slot of the same name
    static int16 aBoneA[MAX_BONE_IDS], aBoneB[MAX_BONE_IDS], aPoseA[MAX_BONE_IDS], aPoseB[MAX_BONE_IDS];
    static int16 aGround[60];
    for (int i = 0; i < MAX_BONE_IDS; i++)
        aBoneA[i] = aBoneB[i] = aPoseA[i] = aPoseB[i] = -1;
    for (int i = 0; i < A.lBones && i < MAX_BONE_IDS; i++)
        aBoneA[i] = static_cast<int16>(i * BONE_STRIDE);
    for (int i = 0; i < B.lBones && i < MAX_BONE_IDS; i++) {
        int j = FindName(A.ppBoneNames, A.lBones, B.ppBoneNames[i]);
        aBoneB[i] = static_cast<int16>(j < 0 ? -1 : j * BONE_STRIDE);
    }
    for (int i = 0; i < A.lPoses && i < MAX_BONE_IDS; i++)
        aPoseA[i] = static_cast<int16>(i);
    for (int i = 0; i < B.lPoses && i < MAX_BONE_IDS; i++)
        aPoseB[i] = static_cast<int16>(FindName(A.ppPoseNames, A.lPoses, B.ppPoseNames[i]));
    for (int i = 0; i < 60; i++)
        aGround[i] = -1;
    aGround[Animation::Ground] = 0;

    // Pair the k-th occurrence of a name with the k-th occurrence.
    bool *pUsed = static_cast<bool *>(calloc(lCb + 1, 1));
    for (int32 i = 0; i < lCa; i++) {
        int32 k = 0;
        for (int32 j = 0; j < i; j++)
            k += !strcmp(A.ppAnimNames[j], A.ppAnimNames[i]);
        int32 lMatch = -1;
        for (int32 j = 0; j < lCb; j++) {
            if (!strcmp(B.ppAnimNames[j], A.ppAnimNames[i]) && k-- == 0) {
                lMatch = j;
                break;
            }
        }
        if (lMatch < 0) {
            S.lUnpaired++;
            continue;
        }
        pUsed[lMatch] = true;
        S.lPairs++;
        const SHeader &Ha = A.pHeaders[i], &Hb = B.pHeaders[lMatch];
        S.lHeaderDiff[0] += Ha.m_States != Hb.m_States;
        S.lHeaderDiff[1] += Ha.m_OrgStartFrame != Hb.m_OrgStartFrame;
        S.lHeaderDiff[2] += Ha.m_Frames != Hb.m_Frames;
        S.lHeaderDiff[3] += Ha.m_RealFPS != Hb.m_RealFPS;
        S.lHeaderDiff[4] += Ha.m_Mask != Hb.m_Mask;
        S.lHeaderDiff[5] += memcmp(&Ha.m_BlendFrames, &Hb.m_BlendFrames, 4) != 0;
        S.lHeaderDiff[6] += memcmp(Ha.m_CycleDist, Hb.m_CycleDist, 12) != 0;
        S.lHeaderDiff[7] += Ha.m_OldControl != Hb.m_OldControl;
        S.lHeaderDiff[8] += Ha.m_Size != Hb.m_Size;
        S.lHeaderDiff[9] += (Ha.m_StateOffset == -1) != (Hb.m_StateOffset == -1) || (Ha.m_QuatOffset == -1) != (Hb.m_QuatOffset == -1) || (Ha.m_GroundOffset == -1) != (Hb.m_GroundOffset == -1) || (Ha.m_PoseDataOffset == -1) != (Hb.m_PoseDataOffset == -1);
        if (SameMetaKeys(A, Ha.m_MetaDataOffset, B, Hb.m_MetaDataOffset))
            S.lMetaSame++;
        else
            S.lMetaDiff++;
        if (Ha.m_SoundIndex || Hb.m_SoundIndex) {
            S.lSoundNonZero++;
            S.lSoundDiff += Ha.m_SoundIndex != Hb.m_SoundIndex;
        }
        if (Ha.m_Frames != Hb.m_Frames || Ha.m_Mask != Hb.m_Mask)
            continue;
        if (Ha.m_Mask & Animation::HEADERMASK_HasUncompressed) {
            S.lUncompressed++;
            uint32 n = Read32(A.pData + Ha.m_StateOffset);
            bool bSame = n == Read32(B.pData + Hb.m_StateOffset);
            for (uint32 b = 0; bSame && b < n; b++) {
                uint32 ia = Read32(A.pData + Ha.m_StateOffset + 4 + 4 * b), ib = Read32(B.pData + Hb.m_StateOffset + 4 + 4 * b);
                bSame = ia < static_cast<uint32>(A.lBones) && ib < static_cast<uint32>(B.lBones) && !strcasecmp(A.ppBoneNames[ia], B.ppBoneNames[ib]);
            }
            bSame = bSame && !memcmp(A.pData + Ha.m_QuatOffset, B.pData + Hb.m_QuatOffset, 28 * n * Ha.m_Frames);
            S.lUncompressedExact += bSame;
            continue;
        }
        if (Ha.m_StateOffset != -1 && Hb.m_StateOffset != -1 && (Ha.m_Mask & Animation::HEADERMASK_HasState))
            CompareState(A, Ha, B, Hb, S, bVerbose, A.ppAnimNames[i]);
        if (Ha.m_QuatOffset != -1 && Hb.m_QuatOffset != -1) {
            S.lOther++;
            bool b = CompareVector(A, Ha.m_QuatOffset, B, Hb.m_QuatOffset, Ha.m_Frames, aBoneA, aBoneB, A.lBones, BONE_STRIDE);
            (b ? S.lOtherExact : S.lOtherDiffer)++;
            if (!b && bVerbose)
                printf("    %s: quaternion stream differs\n", A.ppAnimNames[i]);
        }
        if (Ha.m_GroundOffset != -1 && Hb.m_GroundOffset != -1) {
            S.lOther++;
            bool b = CompareVector(A, Ha.m_GroundOffset, B, Hb.m_GroundOffset, Ha.m_Frames, aGround, aGround, 1, BONE_STRIDE);
            (b ? S.lOtherExact : S.lOtherDiffer)++;
            if (!b && bVerbose)
                printf("    %s: ground stream differs\n", A.ppAnimNames[i]);
        }
        if (Ha.m_PoseDataOffset != -1 && Hb.m_PoseDataOffset != -1 && (Ha.m_Mask & Animation::HEADERMASK_HasPose)) {
            S.lOther++;
            bool b = CompareVector(A, Ha.m_PoseDataOffset, B, Hb.m_PoseDataOffset, Ha.m_Frames, aPoseA, aPoseB, A.lPoses, 1);
            (b ? S.lOtherExact : S.lOtherDiffer)++;
            if (!b && bVerbose)
                printf("    %s: pose stream differs\n", A.ppAnimNames[i]);
        }
    }
    if (bVerbose) {
        for (int32 j = 0; j < lCb; j++) {
            if (!pUsed[j])
                printf("    PC only: %s\n", B.ppAnimNames[j]);
        }
    }
    free(pUsed);
}

static void MergeStats(SStats &T, const SStats &S) {
    T.QuatComp.Merge(S.QuatComp);
    T.QuatAngle.Merge(S.QuatAngle);
    T.Angle.Merge(S.Angle);
    T.Generic.Merge(S.Generic);
    for (int i = 0; i < 64; i++)
        T.aFloat[i].Merge(S.aFloat[i]);
    for (int i = 0; i < 10; i++)
        T.aQuat[i].Merge(S.aQuat[i]);
    T.lStateFrames += S.lStateFrames;
    T.lStateStreams += S.lStateStreams;
    T.lStateIdentical += S.lStateIdentical;
    T.lStateIdsDiffer += S.lStateIdsDiffer;
    T.lOther += S.lOther;
    T.lOtherExact += S.lOtherExact;
    T.lOtherDiffer += S.lOtherDiffer;
    T.lUncompressed += S.lUncompressed;
    T.lUncompressedExact += S.lUncompressedExact;
    for (int i = 0; i < 10; i++)
        T.lHeaderDiff[i] += S.lHeaderDiff[i];
    T.lMetaSame += S.lMetaSame;
    T.lMetaDiff += S.lMetaDiff;
    T.lSoundDiff += S.lSoundDiff;
    T.lSoundNonZero += S.lSoundNonZero;
    T.lPairs += S.lPairs;
    T.lUnpaired += S.lUnpaired;
}

static void Ps2DirName(const char *pszPcDir, const char *pszAnm, char *pszOut, size_t lOut) {
    // <rel>_<NAME> on the PC side, <rel>_<NAME[:8]> on the PS2 side (8.3 names).
    const char *pBase = strrchr(pszAnm, '/');
    pBase = pBase ? pBase + 1 : pszAnm;
    char szBase[256];
    size_t n = 0;
    while (pBase[n] && pBase[n] != '.' && n + 1 < sizeof(szBase)) {
        szBase[n] = static_cast<char>(toupper(static_cast<unsigned char>(pBase[n])));
        n++;
    }
    szBase[n] = 0;
    size_t lDir = strlen(pszPcDir);
    if (lDir > n && !strcmp(pszPcDir + lDir - n, szBase) && pszPcDir[lDir - n - 1] == '_')
        snprintf(pszOut, lOut, "%.*s_%.8s", static_cast<int>(lDir - n - 1), pszPcDir, szBase);
    else
        snprintf(pszOut, lOut, "%.8s", szBase);
}

// --fuzz FILE N: N damaged copies of FILE (bytes changed, words set to
// extremes, truncations), each placed so that it ends against an inaccessible
// page on Windows: a read past the member crashes. Every copy must be accepted
// or rejected without a crash.
static int Fuzz(const char *pszPath, int lRuns) {
    size_t lSize = 0;
    uint8 *pOrig = LoadFile(pszPath, &lSize);
    if (!pOrig) {
        printf("cannot read %s\n", pszPath);
        return 2;
    }
    uint32 lSeed = 12345;
    int lAccepted = 0, lRejected = 0;
    for (int r = 0; r < lRuns; r++) {
        lSeed = lSeed * 1103515245u + 12345u;
        size_t lLen = lSize;
        int lMode = (lSeed >> 16) % 4;
        if (lMode == 0)
            lLen = 1 + ((lSeed >> 8) % lSize);
#if defined(_WIN32)
        size_t lPage = 4096, lSpan = (lLen + lPage - 1) / lPage * lPage;
        uint8 *pBlock = static_cast<uint8 *>(VirtualAlloc(0, lSpan + lPage, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        DWORD lOld;
        VirtualProtect(pBlock + lSpan, lPage, PAGE_NOACCESS, &lOld);
        uint8 *p = pBlock + lSpan - lLen;
#else
        uint8 *p = static_cast<uint8 *>(malloc(lLen));
#endif
        memcpy(p, pOrig, lLen);
        int lEdits = lMode == 0 ? 0 : 1 + (lSeed >> 4) % 8;
        for (int e = 0; e < lEdits; e++) {
            lSeed = lSeed * 1103515245u + 12345u;
            // Mostly the first megabyte: chunk headers, manager words, headers and early streams.
            size_t lAt = (lSeed >> 3) % (lLen < 0x100000 ? lLen : 0x100000);
            if (lMode == 1)
                p[lAt] = static_cast<uint8>(lSeed >> 24);
            else if (lMode == 2 && lAt + 4 <= lLen)
                memset(p + lAt, (lSeed >> 20) & 1 ? 0xff : 0x7f, 4);
            else
                p[lAt] ^= static_cast<uint8>(1u << ((lSeed >> 13) & 7));
        }
        SPcAnimationsReport Report;
        if (PcCheckAnimations(p, lLen, &Report))
            lAccepted++;
        else
            lRejected++;
#if defined(_WIN32)
        VirtualFree(pBlock, 0, MEM_RELEASE);
#else
        free(p);
#endif
    }
    printf("fuzz: %d runs, %d accepted, %d rejected, no crash\n", lRuns, lAccepted, lRejected);
    free(pOrig);
    return 0;
}

// ---------------------------------------------------------------------------
// --merge: PcMergeAnimations (pc_animations) against both members

struct SChunkRef {
    const uint8 *pData;
    uint32 lSize;
};

static int RootChildren(const uint8 *pFile, uint32 lName, SChunkRef *pOut, int lMax) {
    uint32 lChildren = Read32(pFile + 12);
    uint32 lPos = 16;
    int n = 0;
    for (uint32 i = 0; i < lChildren; i++) {
        uint32 lTotal = Read32(pFile + lPos + 4);
        uint32 lSize = lTotal & 0x3fffffffu;
        uint32 lData = (lTotal & 0xc0000000u) ? Read32(pFile + lPos + 8) : 8;
        if (Read32(pFile + lPos) == lName && n < lMax) {
            pOut[n].pData = pFile + lPos + lData;
            pOut[n].lSize = lSize - lData;
            n++;
        }
        lPos += lSize;
    }
    return n;
}

// Chunk 7: the id of a template name, or -1.
static int32 TemplateIdOf(const SChunkRef &T, const char *pszName) {
    uint32 n = Read32(T.pData);
    const char *pNames = reinterpret_cast<const char *>(T.pData + 4 + 8 * n);
    for (uint32 i = 0; i < n; i++) {
        if (!strcmp(pNames + Read32(T.pData + 4 + 8 * i), pszName))
            return static_cast<int32>(Read32(T.pData + 8 + 8 * i));
    }
    return -1;
}

static bool TemplatesSorted(const SChunkRef &T) {
    uint32 n = Read32(T.pData);
    const char *pNames = reinterpret_cast<const char *>(T.pData + 4 + 8 * n);
    for (uint32 i = 1; i < n; i++) {
        if (strcmp(pNames + Read32(T.pData + 4 + 8 * (i - 1)), pNames + Read32(T.pData + 4 + 8 * i)) >= 0)
            return false;
    }
    return true;
}

// A chunk 6 buffer: the list of a template id as "flags:animation name ..."
// (empty when the template has none).
static void VariationList(const SChunkRef &C, const SAnm &A, int32 lTemplate, char *pszOut, size_t lOut) {
    pszOut[0] = 0;
    if (lTemplate < 0)
        return;
    uint32 lName = (static_cast<uint32>(strlen(reinterpret_cast<const char *>(C.pData))) + 1 + 3) & ~3u;
    const uint8 *pBuf = C.pData + lName;
    uint32 lLists = Read32(pBuf), lPos = 4;
    for (uint32 l = 0; l < lLists; l++) {
        while (Read32(pBuf + lPos))
            lPos += 8;
        lPos += 8;
    }
    uint32 lTemplates = Read32(pBuf + lPos + 4);
    if (static_cast<uint32>(lTemplate) >= lTemplates)
        return;
    int32 lOffset = static_cast<int32>(Read32(pBuf + lPos + 8 + 4 * lTemplate));
    if (lOffset < 0)
        return;
    size_t lUsed = 0;
    for (uint32 k = 0;; k++) {
        uint32 lFlags = Read32(pBuf + lOffset + 8 * k), lAnim = Read32(pBuf + lOffset + 8 * k + 4);
        lUsed += snprintf(pszOut + lUsed, lOut - lUsed, "%x:%s ", lFlags, lAnim < static_cast<uint32>(A.alWords[0]) ? A.ppAnimNames[lAnim] : "?");
        if (!lFlags || lUsed >= lOut)
            break;
    }
}

struct SMergeTotals {
    uint32 lFiles, lMerged, lFailures;
    uint32 lIndexErrors, lTemplateErrors, lListErrors;
    uint32 lStatesReplaced, lStatesKept, lAdded, lSkipped, lTemplatesAdded, lListsAdded, lSoundsMapped, lSoundsDropped;
    uint64 lPs2Bytes, lPcBytes, lMergedBytes;
    double dMs, dWorstMs;
};

// The strict checks: PS2 indices, names, headers (bar the stream offsets and
// m_Size of a replaced state), templates and lists unchanged; the merged
// state streams the PC's bytes; the new templates' lists the PC's by name.
static void CheckMerged(const uint8 *pPs2, SAnm &A, const uint8 *pPc, SAnm &C, const uint8 *pOut, SAnm &M, SMergeTotals &T, bool bVerbose,
    const char *pszScene) {
    int32 lPs2 = A.alWords[0];
    uint32 lErrors = 0;
    for (int32 j = 0; j < lPs2; j++) {
        const SHeader &Ha = A.pHeaders[j], &Hm = M.pHeaders[j];
        bool bSame = !strcmp(A.ppAnimNames[j], M.ppAnimNames[j]) && Ha.m_States == Hm.m_States && Ha.m_OrgStartFrame == Hm.m_OrgStartFrame && Ha.m_Frames == Hm.m_Frames && Ha.m_RealFPS == Hm.m_RealFPS && Ha.m_Mask == Hm.m_Mask && Ha.m_MetaDataOffset == Hm.m_MetaDataOffset && !memcmp(&Ha.m_BlendFrames, &Hm.m_BlendFrames, 16) && Ha.m_OldControl == Hm.m_OldControl && Ha.m_SoundIndex == Hm.m_SoundIndex && (Ha.m_StateOffset == -1) == (Hm.m_StateOffset == -1) && (Ha.m_QuatOffset == -1) == (Hm.m_QuatOffset == -1) && (Ha.m_GroundOffset == -1) == (Hm.m_GroundOffset == -1) && (Ha.m_PoseDataOffset == -1) == (Hm.m_PoseDataOffset == -1) && SameMetaKeys(A, Ha.m_MetaDataOffset, M, Hm.m_MetaDataOffset);
        // Quaternion, ground and pose streams: the PS2 bytes.
        const int32 aA[3] = { Ha.m_QuatOffset, Ha.m_GroundOffset, Ha.m_PoseDataOffset };
        const int32 aM[3] = { Hm.m_QuatOffset, Hm.m_GroundOffset, Hm.m_PoseDataOffset };
        for (int k = 0; k < 3 && bSame; k++) {
            if (aA[k] == -1)
                continue;
            uint32 l = StreamLength(A.pData + aA[k], Ha.m_Frames);
            bSame = l == StreamLength(M.pData + aM[k], Hm.m_Frames) && !memcmp(A.pData + aA[k], M.pData + aM[k], l);
        }
        // The state stream: the PC twin's bytes, or the PS2's.
        if (bSame && Ha.m_StateOffset != -1) {
            uint32 l = StreamLength(M.pData + Hm.m_StateOffset, Hm.m_Frames);
            bool bPs2 = l == StreamLength(A.pData + Ha.m_StateOffset, Ha.m_Frames) && !memcmp(A.pData + Ha.m_StateOffset, M.pData + Hm.m_StateOffset, l);
            bool bPc = false;
            int32 k = 0;
            for (int32 x = 0; x < j; x++)
                k += !strcmp(A.ppAnimNames[x], A.ppAnimNames[j]);
            for (int32 i = 0; i < C.alWords[0] && !bPc; i++) {
                if (strcmp(C.ppAnimNames[i], A.ppAnimNames[j]) || k-- != 0)
                    continue;
                const SHeader &Hc = C.pHeaders[i];
                bPc = Hc.m_StateOffset != -1 && l == StreamLength(C.pData + Hc.m_StateOffset, Hc.m_Frames) && !memcmp(C.pData + Hc.m_StateOffset, M.pData + Hm.m_StateOffset, l);
                break;
            }
            bSame = bPc || bPs2;
        }
        if (!bSame) {
            if (bVerbose || lErrors < 5)
                printf("    %s: animation %d (%s) changed\n", pszScene, j, A.ppAnimNames[j]);
            lErrors++;
        }
    }
    // Appended animations: PC names, PC streams' bytes but for the ids.
    for (int32 j = lPs2; j < M.alWords[0]; j++) {
        int32 i = FindName(C.ppAnimNames, C.alWords[0], M.ppAnimNames[j]);
        bool bOk = i >= 0 && FindName(A.ppAnimNames, lPs2, M.ppAnimNames[j]) < 0;
        if (bOk) {
            const SHeader &Hc = C.pHeaders[i], &Hm = M.pHeaders[j];
            bOk = Hc.m_Frames == Hm.m_Frames && Hc.m_Mask == Hm.m_Mask && SameMetaKeys(C, Hc.m_MetaDataOffset, M, Hm.m_MetaDataOffset) && (Hc.m_StateOffset == -1 || !memcmp(C.pData + Hc.m_StateOffset, M.pData + Hm.m_StateOffset, StreamLength(C.pData + Hc.m_StateOffset, Hc.m_Frames)));
        }
        if (!bOk) {
            printf("    %s: appended animation %d (%s) is not the PC's\n", pszScene, j, M.ppAnimNames[j]);
            lErrors++;
        } else if (bVerbose) {
            printf("    %s: appended %d %s\n", pszScene, j, M.ppAnimNames[j]);
        }
    }
    T.lIndexErrors += lErrors;

    SChunkRef Ta, Tc, Tm;
    if (RootChildren(pPs2, 7, &Ta, 1) && RootChildren(pPc, 7, &Tc, 1) && RootChildren(pOut, 7, &Tm, 1)) {
        if (!TemplatesSorted(Tm)) {
            printf("    %s: merged templates are not sorted\n", pszScene);
            T.lTemplateErrors++;
        }
        uint32 na = Read32(Ta.pData), nc = Read32(Tc.pData);
        const char *pNamesA = reinterpret_cast<const char *>(Ta.pData + 4 + 8 * na);
        const char *pNamesC = reinterpret_cast<const char *>(Tc.pData + 4 + 8 * nc);
        static SChunkRef aBa[512], aBc[512], aBm[512];
        int lBa = RootChildren(pPs2, 6, aBa, 512), lBc = RootChildren(pPc, 6, aBc, 512), lBm = RootChildren(pOut, 6, aBm, 512);
        if (lBa != lBm) {
            printf("    %s: %d variation buffers, %d merged\n", pszScene, lBa, lBm);
            T.lListErrors++;
        }
        static char szA[8192], szB[8192];
        // Every PS2 template: same id, same list in every buffer.
        for (uint32 t = 0; t < na; t++) {
            const char *pszName = pNamesA + Read32(Ta.pData + 4 + 8 * t);
            int32 lId = static_cast<int32>(Read32(Ta.pData + 8 + 8 * t));
            if (TemplateIdOf(Tm, pszName) != lId) {
                printf("    %s: template %s moved\n", pszScene, pszName);
                T.lTemplateErrors++;
            }
            for (int b = 0; b < lBa && b < lBm; b++) {
                VariationList(aBa[b], A, lId, szA, sizeof(szA));
                VariationList(aBm[b], M, lId, szB, sizeof(szB));
                if (strcmp(szA, szB)) {
                    if (T.lListErrors < 5)
                        printf("    %s: %s list of %s changed\n", pszScene, reinterpret_cast<const char *>(aBa[b].pData), pszName);
                    T.lListErrors++;
                }
            }
        }
        // Every PC template: its list in each buffer names the same animations
        // as the PC's (PC templates are a superset).
        for (uint32 t = 0; t < nc; t++) {
            const char *pszName = pNamesC + Read32(Tc.pData + 4 + 8 * t);
            int32 lPcId = static_cast<int32>(Read32(Tc.pData + 8 + 8 * t));
            int32 lId = TemplateIdOf(Tm, pszName);
            if (lId < 0) {
                printf("    %s: PC template %s missing\n", pszScene, pszName);
                T.lTemplateErrors++;
                continue;
            }
            for (int b = 0; b < lBm; b++) {
                int c = -1;
                for (int x = 0; x < lBc && c < 0; x++) {
                    if (!strcmp(reinterpret_cast<const char *>(aBc[x].pData), reinterpret_cast<const char *>(aBm[b].pData)))
                        c = x;
                }
                if (c < 0)
                    continue;
                VariationList(aBc[c], C, lPcId, szA, sizeof(szA));
                VariationList(aBm[b], M, lId, szB, sizeof(szB));
                if (strcmp(szA, szB)) {
                    if (T.lListErrors < 5)
                        printf("    %s: %s list of %s is not the PC's: %s / %s\n", pszScene, reinterpret_cast<const char *>(aBm[b].pData),
                            pszName, szA, szB);
                    T.lListErrors++;
                }
            }
            if (bVerbose && TemplateIdOf(Ta, pszName) < 0)
                printf("    %s: template %s added as id %d (PC %d)\n", pszScene, pszName, lId, lPcId);
        }
    }
}

static int MergeMain(const char *pszPcCorpus, const char *pszPs2Corpus, bool bVerbose) {
    DIR *pDir = opendir(pszPcCorpus);
    if (!pDir) {
        printf("cannot open %s\n", pszPcCorpus);
        return 2;
    }
    char aszDirs[256][128];
    int lDirs = 0;
    while (dirent *pEnt = readdir(pDir)) {
        if (pEnt->d_name[0] != '.' && lDirs < 256)
            snprintf(aszDirs[lDirs++], sizeof(aszDirs[0]), "%s", pEnt->d_name);
    }
    closedir(pDir);
    qsort(aszDirs, lDirs, sizeof(aszDirs[0]), reinterpret_cast<int (*)(const void *, const void *)>(strcmp));
    SMergeTotals T;
    memset(&T, 0, sizeof(T));
    SStats OffOn, PcOn;
    memset(&OffOn, 0, sizeof(OffOn));
    memset(&PcOn, 0, sizeof(PcOn));
    printf("%-26s %9s %9s %9s %7s %5s %5s %5s %3s %3s  %s\n", "archive", "PS2 bytes", "PC bytes", "merged", "ms", "anims", "state", "kept",
        "add", "tpl", "off/on: max quat deg / angle rad / generic");
    for (int d = 0; d < lDirs; d++) {
        char szPc[1024], szPcDir[1024];
        snprintf(szPcDir, sizeof(szPcDir), "%s/%s", pszPcCorpus, aszDirs[d]);
        if (!FindAnm(szPcDir, szPc, sizeof(szPc)))
            continue;
        char szPs2Dir[256], szPs2Path[1024], szPs2[1024];
        Ps2DirName(aszDirs[d], szPc, szPs2Dir, sizeof(szPs2Dir));
        snprintf(szPs2Path, sizeof(szPs2Path), "%s/%s", pszPs2Corpus, szPs2Dir);
        size_t lPcSize = 0, lPs2Size = 0;
        uint8 *pPc = LoadFile(szPc, &lPcSize);
        uint8 *pPs2 = FindAnm(szPs2Path, szPs2, sizeof(szPs2)) ? LoadFile(szPs2, &lPs2Size) : 0;
        if (!pPc || !pPs2) {
            free(pPc);
            free(pPs2);
            continue;
        }
        T.lFiles++;
        uint8 *pOut = 0;
        size_t lOut = 0;
        SPcAnimMergeReport R;
        double t0 = Now();
        bool bOk = PcMergeAnimations(pPs2, lPs2Size, pPc, lPcSize, &pOut, &lOut, &R);
        double dMs = (Now() - t0) * 1000.0;
        T.dMs += dMs;
        if (dMs > T.dWorstMs)
            T.dWorstMs = dMs;
        if (!bOk) {
            printf("%-26s FAILED: %s\n", aszDirs[d], R.szError);
            T.lFailures++;
            free(pPc);
            free(pPs2);
            continue;
        }
        T.lMerged++;
        T.lPs2Bytes += lPs2Size;
        T.lPcBytes += lPcSize;
        T.lMergedBytes += lOut;
        T.lStatesReplaced += R.lStatesReplaced;
        T.lStatesKept += R.lStatesKept;
        T.lAdded += R.lAdded;
        T.lSkipped += R.lSkipped;
        T.lTemplatesAdded += R.lTemplatesAdded;
        T.lListsAdded += R.lListsAdded;
        T.lSoundsMapped += R.lSoundsMapped;
        T.lSoundsDropped += R.lSoundsDropped;
        SAnm A, C, M;
        SStats S1, S2;
        memset(&S1, 0, sizeof(S1));
        memset(&S2, 0, sizeof(S2));
        if (ParseAnm(pPs2, lPs2Size, &A) && ParseAnm(pPc, lPcSize, &C) && ParseAnm(pOut, lOut, &M)) {
            CheckMerged(pPs2, A, pPc, C, pOut, M, T, bVerbose, aszDirs[d]);
            CompareFiles(A, M, S1, false);
            CompareFiles(C, M, S2, false);
            FreeAnm(&A);
            FreeAnm(&C);
            FreeAnm(&M);
        }
        printf("%-26s %9u %9u %9u %7.2f %5u %5u %5u %3u %3u  %.3f / %.4f / %.4f\n", aszDirs[d], static_cast<uint32>(lPs2Size),
            static_cast<uint32>(lPcSize), static_cast<uint32>(lOut), dMs, R.lPs2Animations + R.lAdded, R.lStatesReplaced, R.lStatesKept,
            R.lAdded, R.lTemplatesAdded, S1.QuatAngle.dMax, S1.Angle.dMax, S1.Generic.dMax);
        MergeStats(OffOn, S1);
        MergeStats(PcOn, S2);
        free(pOut);
        free(pPc);
        free(pPs2);
    }
    printf("\n%u scenes, %u merged, %u failures; %.1f ms in all, worst %.2f ms\n", T.lFiles, T.lMerged, T.lFailures, T.dMs, T.dWorstMs);
    printf("bytes: PS2 %llu, PC %llu, merged %llu\n", static_cast<unsigned long long>(T.lPs2Bytes), static_cast<unsigned long long>(T.lPcBytes),
        static_cast<unsigned long long>(T.lMergedBytes));
    printf("state streams from the PC: %u, kept PS2: %u; animations appended %u, left out %u; templates added %u, lists added %u; "
           "appended sounds mapped %u, dropped %u\n",
        T.lStatesReplaced, T.lStatesKept, T.lAdded, T.lSkipped, T.lTemplatesAdded, T.lListsAdded, T.lSoundsMapped, T.lSoundsDropped);
    printf("strict checks: %u animation, %u template, %u list errors\n", T.lIndexErrors, T.lTemplateErrors, T.lListErrors);
    printf("\nsetting off (PS2) against on (merged), as the engine decodes them:\n");
    printf("  animations paired %u, merged without a PS2 twin %u\n", OffOn.lPairs, OffOn.lUnpaired);
    printf("  quaternion/ground/pose streams: %u compared, %u identical, %u differ\n", OffOn.lOther, OffOn.lOtherExact, OffOn.lOtherDiffer);
    printf("  state streams %u (%u byte-identical), %llu frames\n", OffOn.lStateStreams, OffOn.lStateIdentical,
        static_cast<unsigned long long>(OffOn.lStateFrames));
    printf("  quaternions: rotation max %.4f deg mean %.4f deg\n", OffOn.QuatAngle.dMax, OffOn.QuatAngle.Mean());
    printf("  angles (type 0): max %.6f rad mean %.6f rad\n", OffOn.Angle.dMax, OffOn.Angle.Mean());
    printf("  type 2 floats: max %.6f mean %.6f\n", OffOn.Generic.dMax, OffOn.Generic.Mean());
    printf("  per quaternion (deg max/mean):");
    for (int q = 0; q < 10; q++)
        printf(" %d:%.3f/%.4f", q, OffOn.aQuat[q].dMax, OffOn.aQuat[q].Mean());
    printf("\nPC against merged: %u pairs, %u PC animations not in the merge; state streams %u (%u byte-identical), max quat %.4f deg, "
           "angle %.6f, generic %.6f; other streams %u identical of %u; m_SoundIndex %u of %u differ\n",
        PcOn.lPairs, PcOn.lUnpaired, PcOn.lStateStreams, PcOn.lStateIdentical, PcOn.QuatAngle.dMax, PcOn.Angle.dMax, PcOn.Generic.dMax,
        PcOn.lOtherExact, PcOn.lOther, PcOn.lSoundDiff, PcOn.lSoundNonZero);
    bool bFailed = T.lFailures || T.lIndexErrors || T.lTemplateErrors || T.lListErrors || OffOn.lOtherDiffer;
    return bFailed ? 1 : 0;
}

int main(int argc, char **argv) {
    if (argc >= 4 && !strcmp(argv[1], "--fuzz"))
        return Fuzz(argv[2], atoi(argv[3]));
    if (argc >= 4 && !strcmp(argv[1], "--merge")) {
        InitStateLookup();
        return MergeMain(argv[2], argv[3], argc > 4 && !strcmp(argv[4], "-v"));
    }
    if (argc < 3) {
        printf("usage: pc_animations_test <pc corpus> <ps2 corpus> [-v]\n"
               "       pc_animations_test --fuzz FILE.ANM RUNS\n");
        return 2;
    }
    bool bVerbose = argc > 3 && !strcmp(argv[3], "-v");
    InitStateLookup();
    DIR *pDir = opendir(argv[1]);
    if (!pDir) {
        printf("cannot open %s\n", argv[1]);
        return 2;
    }
    char aszDirs[256][128];
    int lDirs = 0;
    while (dirent *pEnt = readdir(pDir)) {
        if (pEnt->d_name[0] != '.' && lDirs < 256)
            snprintf(aszDirs[lDirs++], sizeof(aszDirs[0]), "%s", pEnt->d_name);
    }
    closedir(pDir);
    qsort(aszDirs, lDirs, sizeof(aszDirs[0]), reinterpret_cast<int (*)(const void *, const void *)>(strcmp));

    SStats Total;
    memset(&Total, 0, sizeof(Total));
    int lFiles = 0, lConverted = 0, lFailures = 0, lPs2Checked = 0, lCompared = 0;
    double dTotalMs = 0, dWorstMs = 0;
    uint64 lInBytes = 0, lOutBytes = 0;
    printf("%-26s %9s %9s %7s %5s %5s  %s\n", "archive", "PC bytes", "out bytes", "ms", "anims", "pairs", "state: max quat deg / angle rad / generic");
    for (int d = 0; d < lDirs; d++) {
        char szPc[1024], szPcDir[1024];
        snprintf(szPcDir, sizeof(szPcDir), "%s/%s", argv[1], aszDirs[d]);
        if (!FindAnm(szPcDir, szPc, sizeof(szPc)))
            continue;
        lFiles++;
        size_t lSize = 0;
        uint8 *pPc = LoadFile(szPc, &lSize);
        if (!pPc) {
            printf("%s: cannot read\n", szPc);
            lFailures++;
            continue;
        }
        uint8 *pOut = 0;
        size_t lOut = 0;
        SPcAnimationsReport Report;
        double t0 = Now();
        bool bOk = PcConvertAnimations(pPc, lSize, 0, 0, &pOut, &lOut, &Report);
        double dMs = (Now() - t0) * 1000.0;
        dTotalMs += dMs;
        if (dMs > dWorstMs)
            dWorstMs = dMs;
        if (!bOk) {
            printf("%-26s FAILED: %s\n", aszDirs[d], Report.szError);
            lFailures++;
            free(pPc);
            continue;
        }
        lConverted++;
        lInBytes += lSize;
        lOutBytes += lOut;
        if (lOut != lSize || memcmp(pOut, pPc, lSize)) {
            printf("%-26s output differs from the PC member\n", aszDirs[d]);
            lFailures++;
        }
        char szPs2Dir[256], szPs2Path[1024], szPs2[1024];
        Ps2DirName(aszDirs[d], szPc, szPs2Dir, sizeof(szPs2Dir));
        snprintf(szPs2Path, sizeof(szPs2Path), "%s/%s", argv[2], szPs2Dir);
        size_t lPs2Size = 0;
        uint8 *pPs2 = FindAnm(szPs2Path, szPs2, sizeof(szPs2)) ? LoadFile(szPs2, &lPs2Size) : 0;
        SStats S;
        memset(&S, 0, sizeof(S));
        if (pPs2) {
            SPcAnimationsReport Ps2Report;
            if (PcCheckAnimations(pPs2, lPs2Size, &Ps2Report))
                lPs2Checked++;
            else
                printf("%-26s PS2 member rejected: %s\n", aszDirs[d], Ps2Report.szError);
            SAnm A, B;
            if (ParseAnm(pPs2, lPs2Size, &A) && ParseAnm(pOut, lOut, &B)) {
                CompareFiles(A, B, S, bVerbose);
                lCompared++;
                FreeAnm(&A);
                FreeAnm(&B);
            }
        } else {
            printf("%-26s no PS2 twin (%s)\n", aszDirs[d], szPs2Path);
        }
        printf("%-26s %9u %9u %7.2f %5u %5u  %.3f / %.4f / %.4f  (%u/%u state ch. 14-bit)\n", aszDirs[d], static_cast<uint32>(lSize),
            static_cast<uint32>(lOut), dMs, Report.lAnimations, S.lPairs, S.QuatAngle.dMax, S.Angle.dMax, S.Generic.dMax,
            Report.lStateChannels14, Report.lStateChannels);
        MergeStats(Total, S);
        free(pPs2);
        free(pOut);
        free(pPc);
    }

    printf("\n%d PC ANM members, %d converted, %d failures; %d PS2 twins pass the same checks; %d compared\n", lFiles, lConverted,
        lFailures, lPs2Checked, lCompared);
    printf("conversion: %.1f ms in all, worst %.2f ms; %llu bytes in, %llu out\n", dTotalMs, dWorstMs,
        static_cast<unsigned long long>(lInBytes), static_cast<unsigned long long>(lOutBytes));
    printf("animations paired by name: %u (PS2 without PC twin: %u)\n", Total.lPairs, Total.lUnpaired);
    printf("header fields that differ:");
    for (int i = 0; i < 10; i++)
        printf(" %s %u%s", s_apszFields[i], Total.lHeaderDiff[i], i < 9 ? "," : "\n");
    printf("meta keys: %u identical, %u differ; m_SoundIndex: %u of %u non-zero differ\n", Total.lMetaSame, Total.lMetaDiff,
        Total.lSoundDiff, Total.lSoundNonZero);
    printf("quaternion/ground/pose streams: %u compared, %u decode identically, %u differ; uncompressed %u of %u identical\n",
        Total.lOther, Total.lOtherExact, Total.lOtherDiffer, Total.lUncompressedExact, Total.lUncompressed);
    printf("state streams: %u compared (%u byte-identical, %u with different channel ids), %llu frames (whole and half)\n",
        Total.lStateStreams, Total.lStateIdentical, Total.lStateIdsDiffer, static_cast<unsigned long long>(Total.lStateFrames));
    printf("  quaternions: component max %.6f mean %.6f; rotation max %.4f deg mean %.4f deg\n", Total.QuatComp.dMax,
        Total.QuatComp.Mean(), Total.QuatAngle.dMax, Total.QuatAngle.Mean());
    printf("  angle channels (type 0): max %.6f rad mean %.6f rad\n", Total.Angle.dMax, Total.Angle.Mean());
    printf("  generic channels (type 2): max %.6f mean %.6f\n", Total.Generic.dMax, Total.Generic.Mean());
    printf("  per quaternion (deg max/mean):");
    for (int q = 0; q < 10; q++)
        printf(" %d:%.3f/%.4f", q, Total.aQuat[q].dMax, Total.aQuat[q].Mean());
    printf("\n  per float (max/mean):\n");
    for (int i = 0; i < 64; i++) {
        if (Total.aFloat[i].lCount)
            printf("    m_Floats[%2d] %.6f / %.6f%s", i, Total.aFloat[i].dMax, Total.aFloat[i].Mean(), (i % 4 == 3) ? "\n" : "");
    }
    printf("\n");
    return lFailures ? 1 : 0;
}
