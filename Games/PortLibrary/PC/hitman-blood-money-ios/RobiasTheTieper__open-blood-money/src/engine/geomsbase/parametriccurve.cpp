#include "engine/geomsbase/parametriccurve.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/system/sqrt.h"
#include "engine/system/_ps2/dot.h"
#include "engine/zstdlib/zmath.h"

// 0x001750a0: ParametricCurve::LoadSave (144 bytes)
void ParametricCurve::LoadSave(ISerializerStream &stream) {
    stream.Exchange("m_vA", m_vA);
    stream.Exchange("m_vB", m_vB);
    stream.Exchange("m_vC", m_vC);
    stream.Exchange("m_vD", m_vD);
    stream.Exchange("m_fLen", m_fLen);
}

// 0x00175130: ParametricCurve::DefineBezier (260 bytes)
void ParametricCurve::DefineBezier(const float (&p0)[3], const float (&p1)[3], const float (&p2)[3], const float (&p3)[3], float fCalcLenStepSize) {
    float startTangent[3];
    vsub(startTangent, p1, p0);
    vscalar(startTangent, 3.0f);
    float endTangent[3];
    vsub(endTangent, p3, p2);
    vscalar(endTangent, 3.0f);
    DefineHermite(p0, p3, startTangent, endTangent, fCalcLenStepSize);
}

// 0x00175234: ParametricCurve::DefineHermite (328 bytes)
void ParametricCurve::DefineHermite(const float (&p0)[3], const float (&p1)[3], const float (&t0)[3], const float (&t1)[3], float fCalcLenStepSize) {
    m_vA[0] = (p0[0] - p1[0]) * 2.0f + t0[0] + t1[0];
    m_vA[1] = (p0[1] - p1[1]) * 2.0f + t0[1] + t1[1];
    m_vA[2] = (p0[2] - p1[2]) * 2.0f + t0[2] + t1[2];
    m_vB[0] = (p0[0] - p1[0]) * -3.0f - t0[0] * 2.0f - t1[0];
    m_vB[1] = (p0[1] - p1[1]) * -3.0f - t0[1] * 2.0f - t1[1];
    m_vB[2] = (p0[2] - p1[2]) * -3.0f - t0[2] * 2.0f - t1[2];
    m_vC[0] = t0[0];
    m_vC[1] = t0[1];
    m_vC[2] = t0[2];
    m_vD[0] = p0[0];
    m_vD[1] = p0[1];
    m_vD[2] = p0[2];
    m_fLen = CalcLen(fCalcLenStepSize);
}

// 0x0017537c: ParametricCurve::CalcLen (404 bytes)
float ParametricCurve::CalcLen(float fStepSize) {
    float initialSpeedSquared = m_vC[0] * m_vC[0] + m_vC[1] * m_vC[1] + m_vC[2] * m_vC[2];
    m_fLen = 0.0f;
    float t = m_fLen;
    float fa = ZSqrt(initialSpeedSquared);
    float fb;
    while (t <= 1.0f - fStepSize) {
        t += fStepSize;
        fb = GetSplineSpeed(t);
        m_fLen += (fa + fb) * fStepSize * 0.5f;
        fa = fb;
    }
    fb = GetSplineSpeed(1.0f);
    m_fLen += (fa + fb) * (1.0f - t) * 0.5f;
    return m_fLen;
}

// 0x00175510: ParametricCurve::GetSplinePos (136 bytes)
void ParametricCurve::GetSplinePos(float (&vPos)[3], float t) const {
    vPos[0] = ((m_vA[0] * t + m_vB[0]) * t + m_vC[0]) * t + m_vD[0];
    vPos[1] = ((m_vA[1] * t + m_vB[1]) * t + m_vC[1]) * t + m_vD[1];
    vPos[2] = ((m_vA[2] * t + m_vB[2]) * t + m_vC[2]) * t + m_vD[2];
}

// 0x00175598: ParametricCurve::GetSplineVelocity (112 bytes)
void ParametricCurve::GetSplineVelocity(float (&vVelocity)[3], float t) const {
    const float ta = t * t * 3.0f;
    const float tb = t + t;
    vVelocity[0] = m_vA[0] * ta + m_vB[0] * tb + m_vC[0];
    vVelocity[1] = m_vA[1] * ta + m_vB[1] * tb + m_vC[1];
    vVelocity[2] = m_vA[2] * ta + m_vB[2] * tb + m_vC[2];
}

// 0x00175608: ParametricCurve::GetSplineAccel (92 bytes)
void ParametricCurve::GetSplineAccel(float (&vAccel)[3], float t) const {
    const float ta = t * 6.0f;
    vAccel[0] = m_vA[0] * ta + (m_vB[0] + m_vB[0]);
    vAccel[1] = m_vA[1] * ta + (m_vB[1] + m_vB[1]);
    vAccel[2] = m_vA[2] * ta + (m_vB[2] + m_vB[2]);
}

// 0x00175664: ParametricCurve::ToSplineTimeFrom (660 bytes)
float ParametricCurve::ToSplineTimeFrom(float fPct, float fPct0, float t0, float &fLen, float fStepSize) const {
    float fa;
    float fWantedLen = fPct * GetLen();
    fa = GetSplineSpeed(fPct0);
    float ts = t0;
    float fSubDivLen = GetLen() * fStepSize * 40.0f;
    if ((fWantedLen - fLen) * 0.5f < fSubDivLen)
        fSubDivLen = (fWantedLen - fLen) * 0.5f;
    float fSign = fPct0 < fPct ? 1.0f : -1.0f;
    for (;;) {
        V3 vAcc;
        GetSplineAccel(vAcc, ts);
        float fDelta = fSubDivLen / (vlen(vAcc) + 0.0001220703125f);
        if (fDelta < fStepSize)
            fDelta = fStepSize;
        if (fDelta > 0.1f)
            fDelta = 0.1f;
        fDelta *= fSign;
        ts += fDelta;
        float fb = GetSplineSpeed(ts);
        float d = (fa + fb) * fDelta * 0.5f;
        fLen += d;
        fa = fb;
        if (fSign > 0.0f) {
            if (fWantedLen <= fLen) {
                float fOver = fLen - fWantedLen;
                fLen = fWantedLen;
                return ts - fDelta * fOver / d;
            }
            if (1.0f <= ts) {
                fLen = GetLen();
                return 1.0f;
            }
        } else {
            if (fLen <= fWantedLen) {
                float fOver = fLen - fWantedLen;
                fLen = fWantedLen;
                return ts - fDelta * fOver / d;
            }
            if (ts <= 0.0f) {
                fLen = 0.0f;
                return 0.0f;
            }
        }
    }
}

// 0x001758f8: ParametricCurve::GetClosestPoint (308 bytes)
float ParametricCurve::GetClosestPoint(const float (&v)[3], float t, float (&cp)[3], int iIters) const {
    float lower = 0.0f;
    float upper = 1.0f;
    for (int i = 0; i < iIters; ++i) {
        float midpoint = (lower + upper) * 0.5f;
        float lowerPoint[3];
        float upperPoint[3];
        GetSplinePos(lowerPoint, lower);
        GetSplinePos(upperPoint, upper);
        if (vdist2(lowerPoint, v) < vdist2(upperPoint, v))
            upper = midpoint;
        else
            lower = midpoint;
    }
    GetSplinePos(cp, (lower + upper) * 0.5f);
    return vdist(cp, v);
}

// 0x00175a2c: ParametricCurve::RecSub (140 bytes)
int ParametricCurve::RecSub(float *list, float *p1, float *p2, float *p3, float *p4, float epsilon, int iMax, int iMaxRecursion) const {
    int count = 0;
    float straightness = 1.0f - epsilon;
    RecSub(list, count, p1, p2, p3, p4, straightness * straightness, iMax, iMaxRecursion);
    vcopy(list, p4);
    return count + 1;
}

// 0x00175ab8: ParametricCurve::isStraightAngle (348 bytes)
bool ParametricCurve::isStraightAngle(float *p1, float *p2, float *p3, float *p4, float fast_cos) const {
    float d12[3];
    float d13[3];
    float d14[3];
    vsub(d12, p2, p1);
    vsub(d13, p3, p1);
    vsub(d14, p4, p1);
    float len14 = ZDot(d14, d14);
    float len13 = ZDot(d13, d13);
    float len12 = ZDot(d12, d12);
    float dot2;
    if (len14 < 0.001f)
        return true;
    if (len12 >= 0.001f) {
        dot2 = ZDot(d12, d14);
        dot2 = dot2 * dot2 / (len12 * len14);
        if (dot2 < fast_cos)
            return false;
    }
    if (len13 >= 0.001f) {
        dot2 = ZDot(d13, d14);
        dot2 = dot2 * dot2 / (len13 * len14);
        if (dot2 < fast_cos)
            return false;
    }
    return true;
}

// 0x00175c14: ParametricCurve::RecSub (716 bytes)
void ParametricCurve::RecSub(float *&list, int &i, float *p1, float *p2, float *p3, float *p4, float epsilon, int iMax, int iMaxRecursion) const {
    if (i >= iMax - 1)
        return;
    if (isStraightAngle(p1, p2, p3, p4, epsilon)) {
        if (list) {
            vcopy(list, p1);
            list += 3;
        }
        ++i;
        return;
    }
    float p12[3];
    float p23[3];
    float p123[3];
    float p34[3];
    float p234[3];
    float midpoint[3];
    vadd(p12, p1, p2);
    vscalar(p12, 0.5f);
    vadd(p23, p2, p3);
    vscalar(p23, 0.5f);
    vadd(p123, p12, p23);
    vscalar(p123, 0.5f);
    vadd(p34, p3, p4);
    vscalar(p34, 0.5f);
    vadd(p234, p23, p34);
    vscalar(p234, 0.5f);
    vadd(midpoint, p123, p234);
    vscalar(midpoint, 0.5f);
    RecSub(list, i, p1, p12, p123, midpoint, epsilon, iMax, iMaxRecursion);
    RecSub(list, i, midpoint, p234, p34, p4, epsilon, iMax, iMaxRecursion);
}

