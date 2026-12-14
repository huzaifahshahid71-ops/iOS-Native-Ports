#ifndef OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_PARAMETRICCURVE_H
#define OPENBLOOD_INCLUDE_ENGINE_GEOMSBASE_PARAMETRICCURVE_H

#include "openblood/engine_types.h"
#include "engine/system/sqrt.h"

class ISerializerStream;

// Cubic segment of a spline: position(t) = ((A * t + B) * t + C) * t + D,
// stored as one coefficient vector per power of t plus the cached arc length.
class ParametricCurve {
public:
    ParametricCurve() : m_fLen(-1.0f) {}
    virtual void LoadSave(ISerializerStream &stream);
    virtual int RecSub(float *list, float *p1, float *p2, float *p3, float *p4, float epsilon, int iMax, int iMaxRecursion) const;
    void DefineBezier(const float (&vP1)[3], const float (&vP2)[3], const float (&vP3)[3], const float (&vP4)[3], float fCalcLenStepSize);
    void DefineHermite(const float (&p0)[3], const float (&t0)[3], const float (&p1)[3], const float (&t1)[3], float fLen);
    float CalcLen(float fStepSize);
    void GetSplinePos(float (&vPos)[3], float t) const;
    void GetSplineVelocity(float (&vVelocity)[3], float t) const;
    void GetSplineAccel(float (&vAccel)[3], float t) const;
    float ToSplineTimeFrom(float fPct, float fPct0, float t0, float &fLen, float fStepSize) const;
    float GetLen() const { return m_fLen; }
    float GetClosestPoint(const float (&v)[3], float t, float (&cp)[3], int iIters) const;

    float GetSplineSpeed(float t) const {
        const float ta = t * t * 3.0f;
        const float tb = t + t;
        const float fx = m_vA[0] * ta + m_vB[0] * tb + m_vC[0];
        const float fy = m_vA[1] * ta + m_vB[1] * tb + m_vC[1];
        const float fz = m_vA[2] * ta + m_vB[2] * tb + m_vC[2];
        return ZSqrt(fx * fx + fy * fy + fz * fz);
    }

private:
    bool isStraightAngle(float *p1, float *p2, float *p3, float *p4, float fast_cos) const;
    void RecSub(float *&list, int &i, float *p1, float *p2, float *p3, float *p4, float epsilon, int iMax, int iMaxRecursion) const;

    float m_vA[3];                    // 0x04
    float m_vB[3];                    // 0x10
    float m_vC[3];                    // 0x1c
    float m_vD[3];                    // 0x28
    float m_fLen;                     // 0x34
};

typedef char check_parametriccurve_size[(sizeof(void *) != 4 || (sizeof(ParametricCurve) == 0x38)) ? 1 : -1];

#endif
