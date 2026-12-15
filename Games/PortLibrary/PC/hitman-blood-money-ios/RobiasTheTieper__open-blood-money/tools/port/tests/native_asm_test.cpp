#include "engine/zstdlib/zmath.h"
#include "engine/drawing/zbonemodifybase.h"
#include "engine/fysix/cloth.h"
#include "engine/geomsbase/zparticlebox.h"
#include "engine/geomsbase/_ps2/zparticlebox_asmps2.h"
#include "engine/geomsbase/zparticle.h"
#include "engine/collision/octreecompiled.h"
#include "engine/collision/treecommon.h"
#include "openblood/crt.h"
#include "engine/drawing/old/_ps2/BoneMatFixPS2.h"
#include "engine/drawing/old/_ps2/BoneParentMatPS2.h"
#include "engine/drawing/old/_ps2/calclightdot3.h"
#include "engine/drawing/old/_ps2/zolddrawps2.h"

class ZSysInterface;
ZSysInterface *g_pSysInterface;
SPrims *g_apPrimHandleToPointerTable[0xa000];

void vabs(float *vres, const float *v0);
void vaddscalar(float *vDest, const float *vDirection, float fScalar);
void Animation_vmmul(float *vres, const float *v0, const float *m0);
extern "C" void Shadow_Calc(float *pVerts, const float *pMtx, const float *pPos);
extern "C" void Animation_Transform(ZBone *pBone, const ZBone *pParentBone);
extern "C" void Animation_vnorm(float *vector, bool flip);
extern "C" void CosSin2_Asm(float *afResult, float v0, float v1);
extern "C" void CosSin4_Asm(float *afResult, float v0, float v1, float v2, float v3);
extern "C" void UnpackVerticesFromStrip8Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale);
extern "C" void UnpackVerticesFromStrip16Asm(const char *pPackedVertices, float *pDest, uint32 lNrDeltas, uint32 lNrEntries, float fScale);
extern "C" void Cloth_ApplyGravity(float *pPositions, float *pInvMass, float *gravityVect, uint32 uOffs, float fCoeff);
extern "C" void Cloth_ApplyWind(SApplyWind *pArgs, uint32 lNrTriangles, const float *windVect);
extern "C" void Cloth_UpdatePrims(float *pPositions, uint16 *pTriangles, uint32 lNrTriangles, uint32 lNrParticles, uint16 *pCopyList, uint32 lCopyListLen);
extern "C" bool RainRoomVisi(const float *pClipPlanes, const float *p0, const float *m0, const float *s0, uint32 lNrClipPlanes, float fRadius);
extern "C" void ZBoneModifyBase_CalcCenSize(const ZBone *pBones, const SBoneDefinition *pBoneDefinitions, float *pCenSize, uint32 lNumBones);
extern "C" void ZBoneModifyBase_CalcShadowProjectPlane(const SBoneShadowProjectArgs *pArgs);
extern "C" void OctreeCompiled_CheckCube(SRecurseInfoCompiled *pInfo, CheckCubeAsm *pCube);
extern "C" bool CheckLineOct(SRecurseInfoCompiled *pInfo, const float *pA, const float *pB, const int *pBox);
extern "C" const SSpriteArrayElementParticle *ParticleCalc(const SSpriteArrayElementParticle *pSprites, void *pDest, uint32 lNrSprites, uint64 lExtraUnpack);

static int g_iChecks = 0;
static int g_iFailures = 0;

static void Check(bool bCondition, const char *pName) {
    g_iChecks++;
    if (!bCondition) {
        g_iFailures++;
        printf("FAIL %s\n", pName);
    }
}

static void CheckNear(double fValue, double fExpected, double fTolerance, const char *pName) {
    g_iChecks++;
    if (!(fabs(fValue - fExpected) <= fTolerance)) {
        g_iFailures++;
        printf("FAIL %s: %.9g, expected %.9g\n", pName, fValue, fExpected);
    }
}

static void CheckVector(const float *v, const double *vExpected, int iCount, double fTolerance, const char *pName) {
    for (int i = 0; i < iCount; i++) {
        CheckNear(v[i], vExpected[i], fTolerance, pName);
    }
}

static const float s_mA[9] = { 0.5f, -1.25f, 2.0f, 3.5f, 0.75f, -0.5f, 1.5f, 2.25f, -3.0f };
static const float s_mB[9] = { -2.0f, 0.25f, 1.0f, 0.5f, 1.75f, -1.5f, 3.0f, -0.75f, 2.5f };
static const float s_vA[3] = { 1.5f, -2.0f, 0.75f };
static const float s_vB[3] = { -0.5f, 3.0f, 2.25f };

static void ReferenceRowTimesMatrix(double *vres, const float *v, const float *m) {
    for (int j = 0; j < 3; j++) {
        vres[j] = 0.0;
        for (int i = 0; i < 3; i++) {
            vres[j] += static_cast<double>(v[i]) * m[3 * (2 - i) + j];
        }
    }
}

static void ReferenceRowTimesTranspose(double *vres, const float *v, const float *m) {
    for (int r = 0; r < 3; r++) {
        vres[r] = 0.0;
        for (int j = 0; j < 3; j++) {
            vres[r] += static_cast<double>(v[j]) * m[3 * (2 - r) + j];
        }
    }
}

static void SetIdentity(float *m) {
    for (int i = 0; i < 9; i++) {
        m[i] = 0.0f;
    }
    m[2] = 1.0f;
    m[4] = 1.0f;
    m[6] = 1.0f;
}

static void SetRotation(float *m, float fAngle) {
    float c = static_cast<float>(cos(fAngle));
    float s = static_cast<float>(sin(fAngle));
    float aRows[9] = { c, s, 0.0f, -s, c, 0.0f, 0.0f, 0.0f, 1.0f };
    for (int i = 0; i < 9; i++) {
        m[i] = aRows[i];
    }
}

static void TestVectorBasics() {
    double vExpected[3];
    V3 v;
    CheckNear(vlen2(s_vA), 1.5 * 1.5 + 2.0 * 2.0 + 0.75 * 0.75, 1e-6, "vlen2");
    CheckNear(vlen(s_vA), sqrt(1.5 * 1.5 + 2.0 * 2.0 + 0.75 * 0.75), 1e-6, "vlen");
    CheckNear(vdist2(s_vA, s_vB), 4.0 + 25.0 + 2.25, 1e-6, "vdist2");
    CheckNear(vdist(s_vA, s_vB), sqrt(31.25), 1e-6, "vdist");
    vcross(v, s_vA, s_vB);
    vExpected[0] = -2.0 * 2.25 - 0.75 * 3.0;
    vExpected[1] = 0.75 * -0.5 - 1.5 * 2.25;
    vExpected[2] = 1.5 * 3.0 - -2.0 * -0.5;
    CheckVector(v, vExpected, 3, 1e-6, "vcross");
    vneg(v, s_vA);
    vExpected[0] = -1.5;
    vExpected[1] = 2.0;
    vExpected[2] = -0.75;
    CheckVector(v, vExpected, 3, 0.0, "vneg");
    vabs(v, s_vA);
    vExpected[0] = 1.5;
    vExpected[1] = 2.0;
    vExpected[2] = 0.75;
    CheckVector(v, vExpected, 3, 0.0, "vabs");
    v3copy(v, s_vA);
    vmax(v, s_vB);
    vExpected[0] = 1.5;
    vExpected[1] = 3.0;
    vExpected[2] = 2.25;
    CheckVector(v, vExpected, 3, 0.0, "vmax");
    v3copy(v, s_vA);
    vmin(v, s_vB);
    vExpected[0] = -0.5;
    vExpected[1] = -2.0;
    vExpected[2] = 0.75;
    CheckVector(v, vExpected, 3, 0.0, "vmin");
    vmul(v, s_vA, s_vB);
    vExpected[0] = -0.75;
    vExpected[1] = -6.0;
    vExpected[2] = 1.6875;
    CheckVector(v, vExpected, 3, 1e-6, "vmul");
    vscalar(v, s_vA, 2.0f);
    vExpected[0] = 3.0;
    vExpected[1] = -4.0;
    vExpected[2] = 1.5;
    CheckVector(v, vExpected, 3, 0.0, "vscalar");
    vaddscalar(v, s_vA, s_vB, 2.0f);
    vExpected[0] = 0.5;
    vExpected[1] = 4.0;
    vExpected[2] = 5.25;
    CheckVector(v, vExpected, 3, 1e-6, "vaddscalar");
    v3copy(v, s_vA);
    vaddscalar(v, s_vB, -1.0f);
    vExpected[0] = 2.0;
    vExpected[1] = -5.0;
    vExpected[2] = -1.5;
    CheckVector(v, vExpected, 3, 1e-6, "vaddscalar in place");
    v3copy(v, s_vA);
    vsetlen(v, 10.0f);
    CheckNear(sqrt(static_cast<double>(v[0]) * v[0] + v[1] * v[1] + v[2] * v[2]), 10.0, 1e-5, "vsetlen length");
    CheckNear(v[0] / v[1], 1.5 / -2.0, 1e-6, "vsetlen direction");
    V3 vZero = { 0.0f, 0.0f, 0.0f };
    vsetlen(vZero, 10.0f);
    Check(vZero[0] == 0.0f && vZero[1] == 0.0f && vZero[2] == 0.0f, "vsetlen zero");
    float fLength = vnorm(v, s_vA);
    CheckNear(fLength, vlen(s_vA), 1e-6, "vnorm length");
    CheckNear(vlen(v), 1.0, 1e-6, "vnorm unit");
    Check(vnorm(vZero) == 0.0f && vZero[0] == 0.0f, "vnorm zero");
    float v2[2] = { 1.0f, 2.0f };
    const float v2b[2] = { 0.5f, -3.0f };
    v2add(v2, v2b);
    Check(v2[0] == 1.5f && v2[1] == -1.0f, "v2add");
    const float m2[4] = { 2.0f, 3.0f, 5.0f, 7.0f };
    v2mmul(v2, m2);
    Check(v2[0] == 1.5f * 2.0f + -1.0f * 5.0f && v2[1] == 1.5f * 3.0f + -1.0f * 7.0f, "v2mmul");
}

static void TestMatrices() {
    double vExpected[3];
    double mExpected[9];
    V3 v;
    M33 m;
    vmmul(v, s_vA, s_mA);
    ReferenceRowTimesMatrix(vExpected, s_vA, s_mA);
    CheckVector(v, vExpected, 3, 1e-5, "vmmul");
    v3copy(v, s_vA);
    vmmul(v, s_mA);
    CheckVector(v, vExpected, 3, 1e-5, "vmmul in place");
    Animation_vmmul(v, s_vA, s_mA);
    CheckVector(v, vExpected, 3, 1e-5, "Animation_vmmul");
    vmtmul(v, s_vA, s_mA);
    ReferenceRowTimesTranspose(vExpected, s_vA, s_mA);
    CheckVector(v, vExpected, 3, 1e-5, "vmtmul");
    v3copy(v, s_vA);
    vmtmul(v, s_mA);
    CheckVector(v, vExpected, 3, 1e-5, "vmtmul in place");
    mmmul(m, s_mA, s_mB);
    for (int r = 0; r < 3; r++) {
        ReferenceRowTimesMatrix(&mExpected[r * 3], &s_mA[r * 3], s_mB);
    }
    CheckVector(m, mExpected, 9, 1e-5, "mmmul");
    mcpy(m, s_mA);
    mmmul(m, s_mB);
    CheckVector(m, mExpected, 9, 1e-5, "mmmul in place");
    mmtmul(m, s_mA, s_mB);
    for (int r = 0; r < 3; r++) {
        ReferenceRowTimesTranspose(&mExpected[r * 3], &s_mA[r * 3], s_mB);
    }
    CheckVector(m, mExpected, 9, 1e-5, "mmtmul");
    mcpy(m, s_mA);
    mmtmul(m, s_mB);
    CheckVector(m, mExpected, 9, 1e-5, "mmtmul in place");
    tmat(m, s_mA);
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            mExpected[3 * (2 - i) + j] = s_mA[3 * (2 - j) + i];
        }
    }
    CheckVector(m, mExpected, 9, 0.0, "tmat");
    M33 mIdentity;
    SetIdentity(mIdentity);
    vmmul(v, s_vA, mIdentity);
    Check(v[0] == s_vA[0] && v[1] == s_vA[1] && v[2] == s_vA[2], "vmmul identity");
    M33 mRotation;
    SetRotation(mRotation, 0.7f);
    vmmul(v, s_vA, mRotation);
    vmtmul(v, mRotation);
    for (int i = 0; i < 3; i++) {
        vExpected[i] = s_vA[i];
    }
    CheckVector(v, vExpected, 3, 1e-5, "vmtmul inverts vmmul");
    mmtmul(m, mRotation, mRotation);
    for (int i = 0; i < 9; i++) {
        mExpected[i] = mIdentity[i];
    }
    CheckVector(m, mExpected, 9, 1e-6, "mmtmul orthonormal");
    float m44[16];
    float m44t[16];
    for (int i = 0; i < 16; i++) {
        m44[i] = static_cast<float>(i * 3 - 7);
    }
    tmat44(m44t, m44);
    bool bTransposed = true;
    for (int r = 0; r < 4; r++) {
        for (int c = 0; c < 4; c++) {
            bTransposed = bTransposed && m44t[c * 4 + r] == m44[r * 4 + c];
        }
    }
    Check(bTransposed, "tmat44");
    float q0[4] = { 0.1f, -0.7f, 0.3f, 0.6f };
    float q1[4] = { -0.4f, 0.2f, 0.8f, 0.4f };
    float q[4];
    qmul(q, q0, q1);
    double qExpected[4];
    double x0 = q0[0], y0 = q0[1], z0 = q0[2], w0 = q0[3];
    double x1 = q1[0], y1 = q1[1], z1 = q1[2], w1 = q1[3];
    qExpected[0] = w0 * x1 + x0 * w1 + y0 * z1 - z0 * y1;
    qExpected[1] = w0 * y1 - x0 * z1 + y0 * w1 + z0 * x1;
    qExpected[2] = w0 * z1 + x0 * y1 - y0 * x1 + z0 * w1;
    qExpected[3] = w0 * w1 - x0 * x1 - y0 * y1 - z0 * z1;
    CheckVector(q, qExpected, 4, 1e-6, "qmul");
}

static void TestSeries() {
    for (int i = -400; i <= 400; i++) {
        float x = static_cast<float>(i) * 0.125f;
        CheckNear(fast_atanf(x), atan(static_cast<double>(x)), 2e-5, "fast_atanf");
    }
    for (int i = -200; i <= 200; i++) {
        float a = static_cast<float>(i) * 0.0625f;
        float b = a * 0.5f + 0.3f;
        float afResult[8];
        CosSin2_Asm(afResult, a, b);
        CheckNear(afResult[0], cos(static_cast<double>(a)), 1e-4, "CosSin2 cos");
        CheckNear(afResult[1], sin(static_cast<double>(a)), 1e-4, "CosSin2 sin");
        CheckNear(afResult[2], cos(static_cast<double>(b)), 1e-4, "CosSin2 cos");
        CheckNear(afResult[3], sin(static_cast<double>(b)), 1e-4, "CosSin2 sin");
        CosSin4_Asm(afResult, b, a, -a, -b);
        CheckNear(afResult[2], cos(static_cast<double>(a)), 1e-4, "CosSin4 cos");
        CheckNear(afResult[5], sin(static_cast<double>(-a)), 1e-4, "CosSin4 sin");
        CheckNear(afResult[7], sin(static_cast<double>(-b)), 1e-4, "CosSin4 sin");
    }
}

static void TestTransforms() {
    float aMatrix[12];
    for (int i = 0; i < 9; i++) {
        aMatrix[i] = s_mA[i];
    }
    aMatrix[9] = 4.0f;
    aMatrix[10] = -1.0f;
    aMatrix[11] = 2.5f;
    const float vReceiver[3] = { 0.25f, 0.5f, -0.75f };
    float aVerts[12];
    double aExpected[12];
    for (int i = 0; i < 12; i++) {
        aVerts[i] = static_cast<float>(i) * 0.5f - 2.0f;
    }
    for (int k = 0; k < 4; k++) {
        float vOffset[3];
        for (int i = 0; i < 3; i++) {
            vOffset[i] = aVerts[k * 3 + i] - aMatrix[9 + i];
        }
        ReferenceRowTimesTranspose(&aExpected[k * 3], vOffset, aMatrix);
        for (int i = 0; i < 3; i++) {
            aExpected[k * 3 + i] -= vReceiver[i];
        }
    }
    Shadow_Calc(aVerts, aMatrix, vReceiver);
    CheckVector(aVerts, aExpected, 12, 1e-5, "Shadow_Calc");

    ZBone tBone;
    ZBone tParent;
    for (int i = 0; i < 9; i++) {
        tBone._Mat[i] = s_mA[i];
        tParent._Mat[i] = s_mB[i];
    }
    v3copy(tBone._Pos, s_vA);
    v3copy(tParent._Pos, s_vB);
    double mExpected[9];
    double vExpected[3];
    for (int r = 0; r < 3; r++) {
        ReferenceRowTimesMatrix(&mExpected[r * 3], &s_mA[r * 3], s_mB);
    }
    ReferenceRowTimesMatrix(vExpected, s_vA, s_mB);
    for (int i = 0; i < 3; i++) {
        vExpected[i] += s_vB[i];
    }
    Animation_Transform(&tBone, &tParent);
    CheckVector(tBone._Mat, mExpected, 9, 1e-5, "Animation_Transform matrix");
    CheckVector(tBone._Pos, vExpected, 3, 1e-5, "Animation_Transform position");

    V3 v = { 3.0f, 4.0f, 0.0f };
    Animation_vnorm(v, false);
    vExpected[0] = 0.6;
    vExpected[1] = 0.8;
    vExpected[2] = 0.0;
    CheckVector(v, vExpected, 3, 1e-6, "Animation_vnorm");
    Animation_vnorm(v, true);
    vExpected[0] = -0.6;
    vExpected[1] = -0.8;
    CheckVector(v, vExpected, 3, 1e-6, "Animation_vnorm flip");
}

static void TestUnpack() {
    char aPacked8[0x20 + 5 * 4];
    char aPacked16[0x20 + 5 * 8];
    int32 aBase[3] = { 10, -20, 30 };
    int aDeltas[15] = { 1, 2, 3, -4, 5, -6, 7, -8, 9, 10, 11, -12, -13, 14, 15 };
    memset(aPacked8, 0, sizeof(aPacked8));
    memset(aPacked16, 0, sizeof(aPacked16));
    memcpy(aPacked8, aBase, sizeof(aBase));
    memcpy(aPacked16, aBase, sizeof(aBase));
    for (int i = 0; i < 5; i++) {
        for (int k = 0; k < 3; k++) {
            int8 iDelta8 = static_cast<int8>(aDeltas[i * 3 + k]);
            int16 iDelta16 = static_cast<int16>(aDeltas[i * 3 + k] * 300);
            memcpy(&aPacked8[0x20 + i * 4 + k], &iDelta8, 1);
            memcpy(&aPacked16[0x20 + i * 8 + k * 2], &iDelta16, 2);
        }
    }
    float aOut8[12];
    float aOut16[12];
    UnpackVerticesFromStrip8Asm(aPacked8, aOut8, 2, 3, 0.5f);
    UnpackVerticesFromStrip16Asm(aPacked16, aOut16, 2, 3, 0.25f);
    for (int k = 0; k < 3; k++) {
        double fSum8 = aBase[k];
        double fSum16 = aBase[k];
        for (int i = 0; i < 5; i++) {
            fSum8 += aDeltas[i * 3 + k];
            fSum16 += aDeltas[i * 3 + k] * 300;
            if (i >= 2) {
                CheckNear(aOut8[(i - 2) * 4 + k], fSum8 * 0.5, 0.0, "UnpackVerticesFromStrip8Asm");
                CheckNear(aOut16[(i - 2) * 4 + k], fSum16 * 0.25, 0.0, "UnpackVerticesFromStrip16Asm");
            }
        }
    }
}

static void ReferenceTriangleNormal(double *vNormal, const float *a, const float *b, const float *c) {
    double e1[3];
    double e2[3];
    for (int i = 0; i < 3; i++) {
        e1[i] = static_cast<double>(a[i]) - b[i];
        e2[i] = static_cast<double>(b[i]) - c[i];
    }
    vNormal[0] = -(e1[1] * e2[2] - e1[2] * e2[1]);
    vNormal[1] = -(e1[2] * e2[0] - e1[0] * e2[2]);
    vNormal[2] = -(e1[0] * e2[1] - e1[1] * e2[0]);
}

static void TestCloth() {
    float aPositions[12] = { 1.0f, 2.0f, 3.0f, -1.0f, 0.5f, 0.25f, 0.5f, 1.0f, 2.0f, -2.0f, 0.0f, 1.0f };
    float aInvMass[2] = { 1.0f, 0.0f };
    float vGravity[3] = { 0.0f, -1.0f, 0.5f };
    double aExpected[12];
    for (int i = 0; i < 3; i++) {
        aExpected[i] = aPositions[i] + vGravity[i] + (aPositions[i] - aPositions[6 + i]) * 0.5;
        aExpected[3 + i] = aPositions[3 + i];
        aExpected[6 + i] = aPositions[i];
        aExpected[9 + i] = aPositions[9 + i];
    }
    Cloth_ApplyGravity(aPositions, aInvMass, vGravity, (6 << 16) | 2, 0.5f);
    CheckVector(aPositions, aExpected, 12, 1e-6, "Cloth_ApplyGravity");

    float aWindPositions[9] = { 0.0f, 0.0f, 0.0f, 2.0f, 0.5f, 0.0f, 0.25f, 1.0f, 1.0f };
    float aWindInvMass[3] = { 1.0f, 1.0f, 0.0f };
    uint16 aTriangle[3] = { 0, 1, 2 };
    const float vWind[3] = { 0.5f, -1.0f, 2.0f };
    double vNormal[3];
    ReferenceTriangleNormal(vNormal, &aWindPositions[0], &aWindPositions[3], &aWindPositions[6]);
    double fLength = sqrt(vNormal[0] * vNormal[0] + vNormal[1] * vNormal[1] + vNormal[2] * vNormal[2]);
    double fForce = 0.0;
    for (int i = 0; i < 3; i++) {
        vNormal[i] /= fLength;
        fForce += vNormal[i] * vWind[i];
    }
    for (int k = 0; k < 3; k++) {
        for (int i = 0; i < 3; i++) {
            aExpected[k * 3 + i] = aWindPositions[k * 3 + i] - (aWindInvMass[k] != 0.0f ? vNormal[i] * 2.0 * fForce : 0.0);
        }
    }
    SApplyWind tArgs;
    tArgs.pTriangles = aTriangle;
    tArgs.pPositions = aWindPositions;
    tArgs.pParticlesInvMass = aWindInvMass;
    Cloth_ApplyWind(&tArgs, 1, vWind);
    CheckVector(aWindPositions, aExpected, 9, 1e-5, "Cloth_ApplyWind");
}

static void TestParticles() {
    SSpriteArrayElementBox aSprites[3];
    ZParticle aParticles[3];
    memset(aSprites, 0, sizeof(aSprites));
    memset(aParticles, 0, sizeof(aParticles));
    float aStart[9] = { 0.95f, 0.5f, 0.5f, 0.5f, 0.02f, 0.5f, 0.3f, 0.3f, 0.3f };
    float aSpeed[9] = { 0.1f, 0.0f, 0.0f, 0.0f, -0.05f, 0.0f, 0.1f, 0.1f, 0.1f };
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k < 3; k++) {
            aSprites[i].p[k] = aStart[i * 3 + k];
            aParticles[i].m_vSpeed[k] = aSpeed[i * 3 + k];
        }
        aSprites[i].lMask1 = 0xdead;
        aSprites[i].lMask2 = 0xbeef;
    }
    ZParticleBox_UpdateParticlePositions(aSprites, aParticles, 3, 1.0f);
    CheckNear(aSprites[0].p[0], 0.05, 1e-6, "particle wraps high");
    Check(aParticles[0].m_lHistory == 1, "particle history high");
    Check(aSprites[0].lMask1 == 0x7000 && aSprites[0].lMask2 == 0, "particle mask high");
    CheckNear(aSprites[1].p[1], 0.97, 1e-6, "particle wraps low");
    Check(aParticles[1].m_lHistory == 2, "particle history low");
    Check(aSprites[1].lMask1 == 0x30000 && aSprites[1].lMask2 == 3, "particle mask low");
    CheckNear(aSprites[2].p[2], 0.4, 1e-6, "particle moves");
    Check(aSprites[2].lMask1 == 0xdead && aSprites[2].lMask2 == 0xbeef, "particle mask untouched");

    SSpriteArrayElementBoxDirection aDirSprites[1];
    memset(aDirSprites, 0, sizeof(aDirSprites));
    aDirSprites[0].p[0] = 0.5f;
    aDirSprites[0].p[1] = 0.5f;
    aDirSprites[0].p[2] = 0.5f;
    ZParticle tParticle;
    memset(&tParticle, 0, sizeof(tParticle));
    tParticle.m_vSpeed[0] = 0.25f;
    tParticle.m_vSpeed[1] = -0.5f;
    tParticle.m_vSpeed[2] = 0.125f;
    ZParticleBox_UpdateParticlePositionsDirScale(aDirSprites, &tParticle, 1, 2.0f, 3.0f);
    Check(aDirSprites[0].vDirection[0] == 0.75f && aDirSprites[0].vDirection[1] == -1.5f && aDirSprites[0].vDirection[2] == 0.375f,
        "particle direction scale");
    Check(aDirSprites[0].p[0] == 1.0f, "particle at upper bound does not wrap");
    CheckNear(aDirSprites[0].p[1], 0.5, 1e-6, "particle direction wraps low");
    CheckNear(aDirSprites[0].p[2], 0.75, 1e-6, "particle direction moves");
}

static void TestBounds() {
    M33 mIdentity;
    SetIdentity(mIdentity);
    const float vPos[3] = { 0.0f, 0.0f, 0.0f };
    const float vSize[3] = { 1.0f, 1.0f, 1.0f };
    float aPlane[4] = { 1.0f, 0.0f, 0.0f, -5.0f };
    Check(RainRoomVisi(aPlane, vPos, mIdentity, vSize, 1, 2.0f), "RainRoomVisi far side");
    aPlane[3] = 3.0f;
    Check(!RainRoomVisi(aPlane, vPos, mIdentity, vSize, 1, 2.0f), "RainRoomVisi outside radius");
    aPlane[3] = 1.5f;
    Check(!RainRoomVisi(aPlane, vPos, mIdentity, vSize, 1, 2.0f), "RainRoomVisi outside box");
    aPlane[3] = 0.5f;
    Check(RainRoomVisi(aPlane, vPos, mIdentity, vSize, 1, 2.0f), "RainRoomVisi crossing box");

    ZBone aBones[2];
    SBoneDefinition aDefinitions[2];
    memset(aDefinitions, 0, sizeof(aDefinitions));
    for (int b = 0; b < 2; b++) {
        mcpy(aBones[b]._Mat, mIdentity);
        aDefinitions[b].Center[0] = 1.0f;
        aDefinitions[b].Center[1] = 2.0f;
        aDefinitions[b].Center[2] = 3.0f;
        v3copy(aDefinitions[b].Size, vSize);
    }
    aBones[0]._Pos[0] = 10.0f;
    aBones[0]._Pos[1] = 0.0f;
    aBones[0]._Pos[2] = 0.0f;
    aBones[1]._Pos[0] = 0.0f;
    aBones[1]._Pos[1] = 10.0f;
    aBones[1]._Pos[2] = 0.0f;
    float aCenSize[6];
    ZBoneModifyBase_CalcCenSize(aBones, aDefinitions, aCenSize, 2);
    double aExpected[6] = { 6.0, 6.0, 1.0, 6.0, 7.0, 3.0 };
    CheckVector(aCenSize, aExpected, 6, 1e-6, "ZBoneModifyBase_CalcCenSize");
}

struct STestOctree {
    ZNodeCompiled aNodes[3];
    CObjectInfo aObjects[3];
};

static uint32 s_aFound[16];
static uint32 s_lNrFound = 0;

static bool RecordObject(uint32 lID, SOctreeChk *) {
    s_aFound[s_lNrFound++] = lID;
    return true;
}

static bool WasFound(uint32 lID) {
    for (uint32 i = 0; i < s_lNrFound; i++) {
        if (s_aFound[i] == lID) {
            return true;
        }
    }
    return false;
}

static void SetObject(CObjectInfo *pObject, uint32 lID, uint16 iMin, uint16 iMax) {
    pObject->iID = lID;
    pObject->iMinX = iMin;
    pObject->iMinY = iMin;
    pObject->iMinZ = iMin;
    pObject->iMaxX = iMax;
    pObject->iMaxY = iMax;
    pObject->iMaxZ = iMax;
}

static void SetNode(ZNodeCompiled *pNode, int iNumObjects, int iChildIndex, bool bLast, uint16 iFirstChild, uint16 iFirstObject) {
    pNode->m_iInfo = static_cast<uint16>((iNumObjects << 3) | iChildIndex | (bLast ? 0x8000 : 0));
    pNode->m_iFirstChild = iFirstChild;
    pNode->m_iFirstObject = iFirstObject;
}

static void BuildTestOctree(STestOctree *pTree) {
    SetNode(&pTree->aNodes[0], 1, 0, true, 1, 0);
    SetNode(&pTree->aNodes[1], 1, 0, false, 0, 1);
    SetNode(&pTree->aNodes[2], 1, 7, true, 0, 2);
    SetObject(&pTree->aObjects[0], 100, 30000, 35000);
    SetObject(&pTree->aObjects[1], 101, 5000, 10000);
    SetObject(&pTree->aObjects[2], 102, 50000, 60000);
}

static SRecurseInfoCompiled *TestQuery(double *aStorage, STestOctree *pTree) {
    memset(aStorage, 0, sizeof(SRecurseInfoCompiled));
    SRecurseInfoCompiled *pInfo = reinterpret_cast<SRecurseInfoCompiled *>(aStorage);
    pInfo->fResT = 1.0f;
    pInfo->pChkFunc = RecordObject;
    pInfo->pxBasePtrNodes = pTree->aNodes;
    pInfo->pxBasePtrObjects = pTree->aObjects;
    s_lNrFound = 0;
    return pInfo;
}

static void CheckCubeQuery(STestOctree *pTree, int iMin, int iMax, const char *pName) {
    double aStorage[32];
    SRecurseInfoCompiled *pInfo = TestQuery(aStorage, pTree);
    CheckCubeAsm tCube;
    memset(&tCube, 0, sizeof(tCube));
    tCube.iMinXu = tCube.iMinYu = tCube.iMinZu = static_cast<uint16>(iMin);
    tCube.iMaxXu = tCube.iMaxYu = tCube.iMaxZu = static_cast<uint16>(iMax);
    tCube.iMinX = tCube.iMinY = tCube.iMinZ = static_cast<uint16>(iMin - 0x8000);
    tCube.iMaxX = tCube.iMaxY = tCube.iMaxZ = static_cast<uint16>(iMax - 0x8000);
    tCube.iOr1 = 0xff;
    tCube.iOr2 = 0xff000000;
    OctreeCompiled_CheckCube(pInfo, &tCube);
    uint32 lExpected = 0;
    for (int i = 0; i < 3; i++) {
        const CObjectInfo *pObject = &pTree->aObjects[i];
        if (pObject->iMinX < iMax && pObject->iMaxX > iMin) {
            Check(WasFound(pObject->iID), pName);
            lExpected++;
        }
    }
    Check(s_lNrFound == lExpected, pName);
}

static bool ReferenceSegmentHitsBox(const float *pA, const float *pB, const CObjectInfo *pObject) {
    double t0 = 0.0;
    double t1 = 1.0;
    double aMin[3] = { static_cast<double>(pObject->iMinX), static_cast<double>(pObject->iMinY), static_cast<double>(pObject->iMinZ) };
    double aMax[3] = { static_cast<double>(pObject->iMaxX), static_cast<double>(pObject->iMaxY), static_cast<double>(pObject->iMaxZ) };
    for (int i = 0; i < 3; i++) {
        double d = static_cast<double>(pB[i]) - pA[i];
        if (d == 0.0) {
            if (pA[i] < aMin[i] || pA[i] > aMax[i]) {
                return false;
            }
            continue;
        }
        double tNear = (aMin[i] - pA[i]) / d;
        double tFar = (aMax[i] - pA[i]) / d;
        if (tNear > tFar) {
            double tSwap = tNear;
            tNear = tFar;
            tFar = tSwap;
        }
        t0 = tNear > t0 ? tNear : t0;
        t1 = tFar < t1 ? tFar : t1;
    }
    return t0 < t1;
}

static void CheckLineQuery(STestOctree *pTree, const float *pA, const float *pB, const char *pName) {
    double aStorage[32];
    SRecurseInfoCompiled *pInfo = TestQuery(aStorage, pTree);
    int aBox[6];
    for (int i = 0; i < 3; i++) {
        float fMin = pA[i] < pB[i] ? pA[i] : pB[i];
        float fMax = pA[i] < pB[i] ? pB[i] : pA[i];
        int iMax = static_cast<int>(fMax);
        iMax += fMax != static_cast<float>(iMax);
        aBox[i] = static_cast<int>(fMin) - 0x8000;
        aBox[i + 3] = iMax - 0x8000;
    }
    bool bHit = CheckLineOct(pInfo, pA, pB, aBox);
    uint32 lExpected = 0;
    for (int i = 0; i < 3; i++) {
        const CObjectInfo *pObject = &pTree->aObjects[i];
        if (ReferenceSegmentHitsBox(pA, pB, pObject)) {
            Check(WasFound(pObject->iID), pName);
            lExpected++;
        }
    }
    Check(s_lNrFound == lExpected, pName);
    Check(bHit == (lExpected != 0), pName);
}

static void TestOctree() {
    STestOctree tTree;
    BuildTestOctree(&tTree);
    CheckCubeQuery(&tTree, 4000, 12000, "OctreeCompiled_CheckCube small");
    CheckCubeQuery(&tTree, 0, 0xffff, "OctreeCompiled_CheckCube all");
    CheckCubeQuery(&tTree, 36000, 49000, "OctreeCompiled_CheckCube empty");
    const float vDiagonalA[3] = { 1000.0f, 1000.0f, 1000.0f };
    const float vDiagonalB[3] = { 64000.0f, 64000.0f, 64000.0f };
    CheckLineQuery(&tTree, vDiagonalA, vDiagonalB, "CheckLineOct diagonal");
    const float vMissA[3] = { 1000.0f, 60000.0f, 1000.0f };
    const float vMissB[3] = { 2000.0f, 61000.0f, 1500.0f };
    CheckLineQuery(&tTree, vMissA, vMissB, "CheckLineOct miss");
    const float vColumnA[3] = { 7000.0f, 7000.0f, 0.0f };
    const float vColumnB[3] = { 7000.0f, 7000.0f, 65000.0f };
    CheckLineQuery(&tTree, vColumnA, vColumnB, "CheckLineOct column");
    const float vInsideA[3] = { 52000.0f, 55000.0f, 58000.0f };
    const float vInsideB[3] = { 40000.0f, 41000.0f, 42000.0f };
    CheckLineQuery(&tTree, vInsideA, vInsideB, "CheckLineOct starts inside");
}

static void TestClothNormals() {
    float aPositions[12] = { 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.25f, 0.0f, 1.0f, 0.5f, 1.0f, 1.0f, 0.0f };
    uint16 aTriangles[6] = { 0, 1, 2, 1, 3, 2 };
    uint16 aCopyList[2] = { 0, 3 };
    double vFirst[3];
    double vSecond[3];
    double vMerged[3];
    ReferenceTriangleNormal(vFirst, &aPositions[0], &aPositions[3], &aPositions[6]);
    ReferenceTriangleNormal(vSecond, &aPositions[3], &aPositions[9], &aPositions[6]);
    double fLength = 0.0;
    for (int i = 0; i < 3; i++) {
        vMerged[i] = vFirst[i] + vSecond[i];
        fLength += vMerged[i] * vMerged[i];
    }
    fLength = sqrt(fLength);
    for (int i = 0; i < 3; i++) {
        vMerged[i] /= fLength;
    }
    Cloth_UpdatePrims(aPositions, aTriangles, 2, 4, aCopyList, 2);
    const float *pNormals = reinterpret_cast<const float *>(SPR_CLOTH_NORMALS);
    CheckVector(&pNormals[3], vMerged, 3, 1e-5, "Cloth_UpdatePrims shared vertex");
    CheckVector(&pNormals[6], vMerged, 3, 1e-5, "Cloth_UpdatePrims shared vertex");
    CheckVector(&pNormals[0], vMerged, 3, 1e-5, "Cloth_UpdatePrims copy list");
    CheckVector(&pNormals[9], vMerged, 3, 1e-5, "Cloth_UpdatePrims copy list");
}

static void SetPlane(float *pPlane, float x, float y, float z, float d) {
    pPlane[0] = x;
    pPlane[1] = y;
    pPlane[2] = z;
    pPlane[3] = d;
}

static void SetBox(ZParticleSubBox *pBox, float x, float fRadius) {
    pBox->m_vCenter[0] = x;
    pBox->m_vCenter[1] = 0.0f;
    pBox->m_vCenter[2] = 0.0f;
    pBox->m_fRadius = fRadius;
    for (int i = 0; i < 8; i++) {
        pBox->m_vCorners[i * 3 + 0] = static_cast<int16>((i & 1) ? 1 : -1);
        pBox->m_vCorners[i * 3 + 1] = static_cast<int16>((i & 2) ? 1 : -1);
        pBox->m_vCorners[i * 3 + 2] = static_cast<int16>((i & 4) ? 1 : -1);
    }
}

static void TestParticleVisibility() {
    float aPlanes[24];
    SetPlane(&aPlanes[0], 1.0f, 0.0f, 0.0f, -10.0f);
    SetPlane(&aPlanes[4], -1.0f, 0.0f, 0.0f, -10.0f);
    SetPlane(&aPlanes[8], 0.0f, 1.0f, 0.0f, -10.0f);
    SetPlane(&aPlanes[12], 0.0f, -1.0f, 0.0f, -10.0f);
    SetPlane(&aPlanes[16], 0.0f, 0.0f, 1.0f, -10.0f);
    SetPlane(&aPlanes[20], 0.0f, 0.0f, -1.0f, -10.0f);
    ZParticleSubBox aBoxes[4];
    SetBox(&aBoxes[0], 0.0f, 1.0f);
    SetBox(&aBoxes[1], 50.0f, 1.0f);
    SetBox(&aBoxes[2], 10.5f, 2.0f);
    SetBox(&aBoxes[3], 11.5f, 2.0f);
    uint32 lNrVisible = ZParticleBox_CalcVisi(aBoxes, aPlanes, 4);
    const uint32 *pVisible = reinterpret_cast<const uint32 *>(SPR_VISIBLE_BOX_INDICES);
    Check(lNrVisible == 2 && pVisible[0] == 0 && pVisible[1] == 2, "ZParticleBox_CalcVisi");
}

static void TestShadowProjectPlane() {
    M33 mIdentity;
    SetIdentity(mIdentity);
    ZBone tBone;
    mcpy(tBone._Mat, mIdentity);
    tBone._Pos[0] = 0.0f;
    tBone._Pos[1] = 0.0f;
    tBone._Pos[2] = 0.0f;
    SBoneDefinition tDefinition;
    memset(&tDefinition, 0, sizeof(tDefinition));
    tDefinition.Size[0] = 1.0f;
    tDefinition.Size[1] = 1.0f;
    tDefinition.Size[2] = 1.0f;
    uint8 aBoundIds[10] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
    uint8 aLookup[1] = { 0 };
    const float vObjectToLight[3] = { 0.0f, 0.0f, 10.0f };
    SBoneShadowProjectArgs tArgs;
    tArgs.pBoundBoneIds = aBoundIds;
    tArgs.pBoneIdToIndexLookup = aLookup;
    tArgs.pBoneDefinitions = &tDefinition;
    tArgs.pBones = &tBone;
    tArgs.mObjectToLight = mIdentity;
    tArgs.pObjectToLight = vObjectToLight;
    ZBoneModifyBase_CalcShadowProjectPlane(&tArgs);
    const float *pPlane = reinterpret_cast<const float *>(SPR_BONE_SHADOW_PROJECT_PLANE);
    double aExpected[4] = { -1.0 / 9.0, 1.0 / 9.0, -1.0 / 9.0, 1.0 / 9.0 };
    CheckVector(pPlane, aExpected, 4, 1e-6, "ZBoneModifyBase_CalcShadowProjectPlane");
}

static uint32 FloatWord(const void *pData, uint32 lIndex) {
    uint32 lWord;
    memcpy(&lWord, static_cast<const char *>(pData) + lIndex * 4, sizeof(lWord));
    return lWord;
}

static void TestParticleCalc() {
    SSpriteArrayElementParticle aSprites[3];
    memset(aSprites, 0, sizeof(aSprites));
    const float aStart[3] = { 1.0f, 2.0f, 10.25f };
    const float aEnd[3] = { 2.7f, 4.5f, 13.0f };
    const float aAngle[3] = { -1.0f, 7.0f, 0.5f };
    for (int i = 0; i < 3; i++) {
        for (int c = 0; c < 3; c++) {
            aSprites[i].vC1[c] = static_cast<float>(i * 10 + c);
            aSprites[i].vC2[c] = static_cast<float>(-i * 10 - c) * 0.5f;
        }
        aSprites[i].fStartTime = aStart[i];
        aSprites[i].fEndTime = aEnd[i];
        aSprites[i].fStartAngle = aAngle[i];
        aSprites[i].fStartScale = 3.0f;
    }
    static char aBuffer[256] __attribute__((aligned(16)));
    memset(aBuffer, 0xaa, sizeof(aBuffer));
    const uint64 lExtraUnpack = 0x6103800401000103ull;
    const SSpriteArrayElementParticle *pNext = ParticleCalc(aSprites, aBuffer, 3, lExtraUnpack);
    Check(pNext == &aSprites[3], "ParticleCalc next sprite");
    const uint32 aRate[3] = { 0x3a83c3c3, 0x3a333333, 0x3a22e8ba };
    for (int i = 0; i < 3; i++) {
        const char *pRecord = &aBuffer[i * 32];
        float aWords[8];
        memcpy(aWords, pRecord, sizeof(aWords));
        double aExpected[3] = { i * 10.0, i * 10.0 + 1.0, i * 10.0 + 2.0 };
        CheckVector(&aWords[0], aExpected, 3, 0.0, "ParticleCalc vC1");
        CheckNear(aWords[3], aStart[i], 0.0, "ParticleCalc start time");
        double aExpected2[3] = { -i * 5.0, -i * 5.0 - 0.5, -i * 5.0 - 1.0 };
        CheckVector(&aWords[4], aExpected2, 3, 0.0, "ParticleCalc vC2");
        Check(FloatWord(pRecord, 7) == aRate[i], "ParticleCalc colour rate rounds toward zero");
    }
    uint64 lUnpack;
    memcpy(&lUnpack, &aBuffer[96], sizeof(lUnpack));
    Check(lUnpack == lExtraUnpack, "ParticleCalc extra unpack code");
    int16 aAngles[4];
    memcpy(aAngles, &aBuffer[104], sizeof(aAngles));
    Check(aAngles[0] == 3445 && aAngles[1] == 467 && aAngles[2] == 325, "ParticleCalc start angles");
    Check(aAngles[3] == 0, "ParticleCalc angle padding");
    Check(static_cast<uint8>(aBuffer[112]) == 0xaa, "ParticleCalc stops at the quadword boundary");
}

static void TestBoneMatrices() {
    ZBone bones[3] = {};
    float identity[] = { 0, 0, 1, 0, 1, 0, 1, 0, 0 };
    memcpy(bones[0]._Mat, identity, sizeof(identity));
    bones[0]._Pos[0] = 10;
    bones[1]._Mat[2] = 2;
    bones[1]._Mat[3] = 2;
    bones[1]._Mat[4] = 3;
    bones[2]._Mat[3] = 1;
    bones[2]._Mat[4] = 4;
    uint32 parents[] = { 0, sizeof(ZBone) };
    VU0ExecParentBoneMatsSafe(bones, parents, 2);
    Check(bones[1]._Pos[0] == 13 && bones[2]._Pos[1] == 4, "child position uses the updated parent rotation");

    float inverse[24] = {};
    memcpy(inverse, identity, sizeof(identity));
    memcpy(inverse + 12, identity, sizeof(identity));
    inverse[9] = 2;
    inverse[21] = 5;
    ZMatrix deform[2];
    VU0ExecBoneMats(bones + 1, inverse, deform, 2);
    Check(deform[0].m0[0][1] == 1 && deform[0].m0[1][0] == -1, "deform axes in VU order");
    Check(deform[0].p0[0] == 13 && deform[0].p0[1] == 2 && deform[1].p0[1] == 9, "inverse bind offsets");
    memset(&bones[1], 0, sizeof(ZBone));
    VU0ExecParentBoneMatsSafe(bones, parents, 1);
    Check(memcmp(bones, bones + 1, sizeof(ZBone)) == 0, "zero quaternion keeps the parent transform");
    VU0ExecParentBoneMatsSafe(0, 0, 0);
    VU0ExecBoneMats(0, 0, 0, 0);
}

static void TestDot3Lights() {
    float vertices[2][16] = {};
    vertices[0][6] = 1;
    vertices[1][6] = -1;
    Vec3 light(0, 0, 2), color(1, 0.5f, 0.25f), axis(0, 0, -1);
    ApplyOmniLighting(vertices[0], 2, light, color, -0.25f, 1, 1);
    CheckNear(vertices[0][12], 0.5, 1e-6, "omni distance attenuation");
    CheckNear(vertices[1][10], 0.0001, 1e-8, "back-facing vertex direction floor");
    Check(vertices[1][12] == 0, "back-facing vertex receives no diffuse color");
    ApplyCircSpotLighting(vertices[0], 1, light, color, axis, 0, 1, 1, -0.5f, 1);
    CheckNear(vertices[0][12], 1, 1e-6, "half-intensity circular spot accumulates");

    M33 projection = { 0, 0, -1, 0, 1, 0, 1, 0, 0 };
    light.x = 1;
    light.y = 1;
    ApplySquareSpotLighting(vertices[0], 1, light, color, projection, 0, 1, -1, 1);
    CheckNear(vertices[0][12], 1 + 0.15625 * 2 / sqrt(6.0), 1e-6, "square spot softens the product of both edges");
    Check(vertices[1][12] == 0, "single-vertex light leaves the next vertex alone");
    float ambient[] = { 1, 1, 1 }, direct[] = { 1, 1, 1 }, normal[] = { 0.6f, 0, 0.8f };
    float direction[3], rgb[3], forward[] = { 0, 0, 1 };
    SetDot3Environment(false, forward, ambient, direct, normal, direction, rgb);
    CheckNear(vlen(direction), 1, 1e-6, "environment direction weighted by luminance after normalization");
    SetDot3Environment(true, forward, ambient, direct, normal, direction, rgb);
    CheckNear(direction[2], 1.6, 1e-6, "directional light adds ambient and facing terms");
}

static void TestPackedWords() {
    uint32 words[32] __attribute__((aligned(16))) = {};
    memsetuint32(words + 1, 0x12345678, 20);
    Check(words[0] == 0 && words[21] == 0, "unaligned word fill bounds");
    Check(words[1] == 0x12345678 && words[3] == 0x12345678 && words[20] == 0x12345678, "scalar fill uses all 32 bits");
    Check(words[4] == 0x56785678 && words[19] == 0x56785678, "quadword fill broadcasts the low halfword");
    memsetuint32(words + 1, 0, 1);
    Check(words[1] == 0 && words[2] == 0x12345678, "short unaligned fill");
    Check(static_cast<uint32>(GenQuadruple(-200, 256, -10, 1.9f)) == 0x80ff0001u, "signed high byte and saturated unsigned channels");
}

int main() {
    TestBoneMatrices();
    TestDot3Lights();
    TestPackedWords();
    TestVectorBasics();
    TestMatrices();
    TestSeries();
    TestTransforms();
    TestUnpack();
    TestCloth();
    TestParticles();
    TestBounds();
    TestOctree();
    TestClothNormals();
    TestParticleVisibility();
    TestShadowProjectPlane();
    TestParticleCalc();
    printf("%d checks, %d failures\n", g_iChecks, g_iFailures);
    return g_iFailures == 0 ? 0 : 1;
}
