#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_algebra.h"
#include "engine/geomsbase/zgeom.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/sysinterface.h"
#include "engine/globals/globals.h"
#include "engine/system/sqrt.h"
#include "engine/system/abs.h"
#include "openblood/crt.h"

static const float MIN_CONTACT_NORMAL_LENGTH = 0.000001f;
static const float MIN_SEGMENT_DENOMINATOR = 0.000001f;

// 0x0025cddc: DistPointLineVar (408 bytes)
bool DistPointLineVar(const float *pPoint, const float *pSegmentStart, const float *pSegmentEnd, float &fSegmentFraction, float &fDistanceLimit, float &fDistance, float *pDirection) {
    V3 vPointOffset;
    V3 vSegment;
    V3 vNearestPoint;
    float fDistSq;
    vsub(vPointOffset, pPoint, pSegmentStart);
    vsub(vSegment, pSegmentEnd, pSegmentStart);
    fSegmentFraction = ZDot(vPointOffset, vSegment);
    float fSegmentLengthSq = ZDot(vSegment, vSegment);
    if (fSegmentFraction < 0.0f || fSegmentFraction > fSegmentLengthSq) {
        return false;
    }
    fSegmentFraction = fSegmentFraction / fSegmentLengthSq;
    vaddscalar(vNearestPoint, pSegmentStart, vSegment, fSegmentFraction);
    vsub(pDirection, vNearestPoint, pPoint);
    fDistSq = vlen2(pDirection);
    if (fDistanceLimit * fDistanceLimit < fDistSq) {
        return false;
    }
    fDistance = ZSqrt(fDistSq);
    if (fDistance > MIN_CONTACT_NORMAL_LENGTH) {
        vscalar(pDirection, 1.0f / fDistance);
    } else {
        RandomUnitVector(pDirection);
    }
    return true;
}

// 0x0025cf74: DistPointLineVar2 (504 bytes)
bool DistPointLineVar2(const float *pPoint, const float *pSegmentStart, const float *pSegmentEnd, float &fSegmentFraction, float &fDistanceLimit, float &fDistance, float *pDirection) {
    V3 vPointOffset;
    V3 vSegment;
    float fDistSq;
    vsub(vPointOffset, pPoint, pSegmentStart);
    vsub(vSegment, pSegmentEnd, pSegmentStart);
    float fSegmentLengthSq = ZDot(vSegment, vSegment);
    fSegmentFraction = ZDot(vPointOffset, vSegment);
    if (fSegmentFraction < 0.0f) {
        fSegmentFraction = 0.0f;
        vsub(pDirection, pPoint, pSegmentStart);
    } else if (fSegmentFraction > fSegmentLengthSq) {
        fSegmentFraction = 1.0f;
        vsub(pDirection, pPoint, pSegmentEnd);
    } else {
        fSegmentFraction = fSegmentFraction / fSegmentLengthSq;
        V3 vNearestPoint;
        vaddscalar(vNearestPoint, pSegmentStart, vSegment, fSegmentFraction);
        vsub(pDirection, pPoint, vNearestPoint);
    }
    fDistSq = vlen2(pDirection);
    if (fDistanceLimit * fDistanceLimit < fDistSq) {
        return false;
    }
    fDistance = ZSqrt(fDistSq);
    if (fDistance > MIN_CONTACT_NORMAL_LENGTH) {
        vscalar(pDirection, 1.0f / fDistance);
    } else {
        RandomUnitVector(pDirection);
    }
    return true;
}

// 0x0025d16c: DistLineLineVar (676 bytes)
bool DistLineLineVar(const float *pStartA, const float *pEndA, const float *pStartB, const float *pEndB, float &fFractionA, float &fFractionB, float &fDistanceLimit, float &fDistance, float *pDirection) {
    V3 vStartOffset;
    V3 vSegmentA;
    V3 vReverseSegmentB;
    vsub(vStartOffset, pStartA, pStartB);
    vsub(vSegmentA, pEndA, pStartA);
    vsub(vReverseSegmentB, pStartB, pEndB);
    float fMinDistSq = fDistanceLimit * fDistanceLimit;
    float fDeterminant;
    V3 vNearestA;
    V3 vNearestB;
    float fDistSq;
    float fSegmentDot = ZDot(vSegmentA, vReverseSegmentB);
    float fLengthSqB = ZDot(vReverseSegmentB, vReverseSegmentB);
    float fStartProjectionA = ZDot(vStartOffset, vSegmentA);
    float fLengthSqA = ZDot(vSegmentA, vSegmentA);
    float fStartProjectionB = ZDot(vStartOffset, vReverseSegmentB);
    fDeterminant = fLengthSqA * fLengthSqB - fSegmentDot * fSegmentDot;
    if (ZAbs(fDeterminant) < MIN_SEGMENT_DENOMINATOR) {
        return false;
    }
    fFractionB = (fStartProjectionA * fSegmentDot - fStartProjectionB * fLengthSqA) / fDeterminant;
    if (ZAbs(fLengthSqA) < MIN_SEGMENT_DENOMINATOR) {
        return false;
    }
    fFractionA = -(fSegmentDot * fFractionB + fStartProjectionA) / fLengthSqA;
    if (fFractionA < 0.0f || fFractionA > 1.0f) {
        return false;
    }
    if (fFractionB < 0.0f) {
        fFractionB = 0.0f;
        return DistPointLineVar(pStartB, pStartA, pEndA, fFractionA, fDistanceLimit, fDistance, pDirection);
    }
    if (fFractionB > 1.0f) {
        fFractionB = 1.0f;
        return DistPointLineVar(pEndB, pStartA, pEndA, fFractionA, fDistanceLimit, fDistance, pDirection);
    }
    vaddscalar(vNearestA, pStartA, vSegmentA, fFractionA);
    vaddscalar(vNearestB, pStartB, vReverseSegmentB, -fFractionB);
    vsub(pDirection, vNearestA, vNearestB);
    fDistSq = vlen2(pDirection);
    if (fMinDistSq < fDistSq) {
        return false;
    }
    fDistance = ZSqrt(fDistSq);
    if (fDistance > MIN_CONTACT_NORMAL_LENGTH) {
        vscalar(pDirection, 1.0f / fDistance);
    } else {
        RandomUnitVector(pDirection);
    }
    return true;
}

// 0x0025d410: PullTriangleCyl2 (684 bytes)
void PullTriangleCyl2(float *pCapsuleStart, float *pCapsuleEnd, float *pStartVelocity, float *pEndVelocity, SCapsuleColiInfo &rCapsule) {
    float fWeightSumSq = (1.0f - rCapsule.fCapsuleFraction) * (1.0f - rCapsule.fCapsuleFraction) + rCapsule.fCapsuleFraction * rCapsule.fCapsuleFraction;
    if (ZAbs(fWeightSumSq) < 0.001f) {
        return;
    }
    float fInverseWeightSumSq = 1.0f / fWeightSumSq;
    float fDepenetration = rCapsule.fPenetrationDepth * fInverseWeightSumSq;
    vaddscalar(pCapsuleStart, rCapsule.vTowardSurface, -fDepenetration * (1.0f - rCapsule.fCapsuleFraction));
    vaddscalar(pCapsuleEnd, rCapsule.vTowardSurface, -fDepenetration * rCapsule.fCapsuleFraction);
    V3 vContactVelocity;
    vscalar(vContactVelocity, pStartVelocity, 1.0f - rCapsule.fCapsuleFraction);
    vaddscalar(vContactVelocity, pEndVelocity, rCapsule.fCapsuleFraction);
    vnorm(rCapsule.vTowardSurface);
    float fNormalSpeed = ZDot(rCapsule.vTowardSurface, vContactVelocity);
    if (fNormalSpeed > 0.0f) {
        if (fNormalSpeed > 1.0f) {
            V3 vContactPoint;
            vscalar(vContactPoint, pCapsuleStart, 1.0f - rCapsule.fCapsuleFraction);
            vaddscalar(vContactPoint, pCapsuleEnd, rCapsule.fCapsuleFraction);
        }
        float fNormalCorrection = fNormalSpeed * fInverseWeightSumSq;
        vaddscalar(pStartVelocity, rCapsule.vTowardSurface, -fNormalCorrection * (1.0f - rCapsule.fCapsuleFraction));
        vaddscalar(pEndVelocity, rCapsule.vTowardSurface, -fNormalCorrection * rCapsule.fCapsuleFraction);
        float fFriction = 2.0f * fNormalSpeed;
        V3 vTangent;
        vaddscalar(vTangent, vContactVelocity, rCapsule.vTowardSurface, -fNormalSpeed);
        float fTangentSpeed = vnorm(vTangent);
        if (fTangentSpeed > 1.0f && fFriction < fTangentSpeed) {
            V3 vContactPoint;
            vaddscalar(pStartVelocity, vTangent, -fFriction * (1.0f - rCapsule.fCapsuleFraction) * fInverseWeightSumSq);
            vaddscalar(pEndVelocity, vTangent, -fFriction * rCapsule.fCapsuleFraction * fInverseWeightSumSq);
            vscalar(vContactPoint, pCapsuleStart, 1.0f - rCapsule.fCapsuleFraction);
            vaddscalar(vContactPoint, pCapsuleEnd, rCapsule.fCapsuleFraction);
        } else {
            vaddscalar(pStartVelocity, vTangent, -fTangentSpeed * (1.0f - rCapsule.fCapsuleFraction) * fInverseWeightSumSq);
            vaddscalar(pEndVelocity, vTangent, -fTangentSpeed * rCapsule.fCapsuleFraction * fInverseWeightSumSq);
        }
    }
}

// 0x0025d6bc: AdjustPart2 (464 bytes)
void AdjustPart2(float *x1, float *x2, float m1, float m2, float dist) {
    V3 u;
    V3 delta;
    vsub(delta, x2, x1);
    float d = vlen(delta);
    while (d < 0.000001f) {
        const float x = g_pSysInterface->FRand1(0, 0);
        const float y = g_pSysInterface->FRand1(0, 0);
        const float z = g_pSysInterface->FRand1(0, 0);
        delta[0] = x;
        delta[1] = y;
        delta[2] = z;
        d = vlen(delta);
    }
    float invd = 1.0f / d;
    vscalar(u, delta, invd);
    float w = 1.0f / (m1 + m2);
    float newxproj1 = w * m2 * (d - dist);
    float newxproj2 = -w * m1 * (d - dist);
    vaddscalar(x1, u, newxproj1 * 0.6f);
    vaddscalar(x2, u, newxproj2 * 0.6f);
}

// 0x0025d88c: AdjustPart2rigid (388 bytes)
void AdjustPart2rigid(float *x1, float *x2, float m1, float m2, float dist) {
    V3 delta;
    V3 u;
    vsub(delta, x2, x1);
    float d = vlen(delta);
    while (d < 0.000001f) {
        const float x = g_pSysInterface->FRand1(0, 0);
        const float y = g_pSysInterface->FRand1(0, 0);
        const float z = g_pSysInterface->FRand1(0, 0);
        delta[0] = x;
        delta[1] = y;
        delta[2] = z;
        d = vlen(delta);
    }
    float invd = 1.0f / d;
    vscalar(u, delta, invd);
    float w = 1.0f / (m1 + m2);
    float newxproj = w * (m2 * (d - dist));
    vaddscalar(x1, u, newxproj);
    vaddscalar(x2, x1, u, dist);
}

// 0x0025da10: AdjustSpecialConstraint (464 bytes)
void AdjustSpecialConstraint(float *x1, float *x2, float m1, float m2, float dist) {
    V3 delta;
    vsub(delta, x2, x1);
    float d = vlen(delta);
    if (dist > 0.0f) {
        if (dist < d) {
            return;
        }
    }
    if (dist < 0.0f) {
        if (d < -dist) {
            return;
        }
    }
    if (dist < 0.0f) {
        dist = -dist;
    }
    while (d < 0.000001f) {
        const float x = g_pSysInterface->FRand1(0, 0);
        const float y = g_pSysInterface->FRand1(0, 0);
        const float z = g_pSysInterface->FRand1(0, 0);
        delta[0] = x;
        delta[1] = y;
        delta[2] = z;
        d = vlen(delta);
    }
    float newxproj = (d - dist) * 0.85f / (d * (m1 + m2));
    vaddscalar(x1, delta, newxproj * m2 * 0.6f);
    vaddscalar(x2, delta, newxproj * m1 * -0.6f);
}

// 0x0025dbe0: MakeBaseTransformation (372 bytes)
void MakeBaseTransformation(float *pBasis, float &fXSlope, float &fYSlope, float fMinXDegrees, float fMaxXDegrees, float fMinYDegrees, float fMaxYDegrees) {
    static const float DEGREES_TO_HALF_RADIANS = 0.00872664526f;
    float fMidXRadians = (fMinXDegrees + fMaxXDegrees) * DEGREES_TO_HALF_RADIANS;
    float fMidYRadians = (fMinYDegrees + fMaxYDegrees) * DEGREES_TO_HALF_RADIANS;
    enum { VERTICAL_AXIS = sizeof(V3) / sizeof(float),
        HORIZONTAL_AXIS = 2 * VERTICAL_AXIS };
    pBasis[0] = fast_sin(fMidXRadians);
    pBasis[2] = fast_cos(fMidXRadians);
    pBasis[1] = pBasis[2] * tanf(fMidYRadians);
    vnorm(pBasis);
    pBasis[HORIZONTAL_AXIS] = pBasis[2];
    pBasis[HORIZONTAL_AXIS + 2] = -pBasis[0];
    pBasis[HORIZONTAL_AXIS + 1] = 0.0f;
    vnorm(pBasis + HORIZONTAL_AXIS);
    vcross(pBasis + VERTICAL_AXIS, pBasis, pBasis + HORIZONTAL_AXIS);
    vnorm(pBasis + VERTICAL_AXIS);
    float fHalfXRange = (fMaxXDegrees - fMinXDegrees) * DEGREES_TO_HALF_RADIANS;
    float fHalfYRange = (fMaxYDegrees - fMinYDegrees) * DEGREES_TO_HALF_RADIANS;
    fXSlope = 1.0f / tanf(fHalfXRange);
    fYSlope = 1.0f / tanf(fHalfYRange);
}

// 0x0025dd54: ZeroOutPoints2 (220 bytes)
void ZeroOutPoints2(float *x1, float *x2, float m1, float m2, const float *proj_global_norm) {
    V3 diff_x_global;
    vsub(diff_x_global, x2, x1);
    float fDist = ZDot(diff_x_global, proj_global_norm);
    if (fDist > 0.0f) {
        return;
    }
    float newxproj = m2 * fDist / (m1 + m2);
    vaddscalar(x1, proj_global_norm, newxproj * 0.75f);
    vaddscalar(x2, proj_global_norm, (newxproj - fDist) * 0.75f);
}

// 0x0025de30: AdjustPlane2 (60 bytes)
void AdjustPlane2(int ix1, int ix2, const float *base, Particle *pParticles) {
    Particle *pP1 = &pParticles[ix1];
    Particle *pP2 = &pParticles[ix2];
    ZeroOutPoints2(pP1->x, pP2->x, pP1->mass, pP2->mass, base);
}

// 0x0025de6c: AdjustCone4 (1808 bytes)
void AdjustCone4(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles) {
    Particle *pFirstAnchor = &pParticles[iFirstAnchor];
    Particle *pSecondAnchor = &pParticles[iSecondAnchor];
    Particle *pThirdAnchor = &pParticles[iThirdAnchor];
    Particle *pConstrainedParticle = &pParticles[iConstrainedParticle];
    V3 &vFirstAnchor = pFirstAnchor->x;
    V3 &vSecondAnchor = pSecondAnchor->x;
    V3 &vThirdAnchor = pThirdAnchor->x;
    V3 &vConstrainedPosition = pConstrainedParticle->x;
    V3 vParticleOffset;
    V3 vLocalOffset;
    V3 vNormalPoint;
    vsub(vParticleOffset, vConstrainedPosition, vFirstAnchor);
    vmtmul(vLocalOffset, vParticleOffset, pConeBasis);
    V3 vScaledRadialOffset;
    vScaledRadialOffset[0] = fXSlope * vLocalOffset[0];
    vScaledRadialOffset[1] = fYSlope * vLocalOffset[1];
    vScaledRadialOffset[2] = 0.0f;
    float xylen_sq = vScaledRadialOffset[0] * vScaledRadialOffset[0] + vScaledRadialOffset[1] * vScaledRadialOffset[1];
    float z_sq = vLocalOffset[2] * vLocalOffset[2];
    if (xylen_sq <= z_sq && vScaledRadialOffset[2] < vLocalOffset[2]) {
        return;
    }
    V3 vLocalConeRay;
    vnorm(vLocalConeRay, vScaledRadialOffset);
    vLocalConeRay[2] = 1.0f;
    vLocalConeRay[0] = vLocalConeRay[0] / fXSlope;
    vLocalConeRay[1] = vLocalConeRay[1] / fYSlope;
    V3 vWorldConeRay;
    vmmul(vWorldConeRay, vLocalConeRay, pConeBasis);
    V3 vConstrainedOffset;
    V3 vLimitRay;
    vadd(vWorldConeRay, vFirstAnchor);
    vsub(vConstrainedOffset, vConstrainedPosition, vFirstAnchor);
    vsub(vLimitRay, vWorldConeRay, vFirstAnchor);
    float fLimitRayLengthSq = vlen2(vLimitRay);
    if (fLimitRayLengthSq < 0.00000001f) {
        return;
    }
    V3 vLimitPoint;
    float u = ZDot(vConstrainedOffset, vLimitRay) / fLimitRayLengthSq;
    v3copy(vLimitPoint, vFirstAnchor);
    vaddscalar(vLimitPoint, vLimitRay, u);
    V3 vCorrection;
    V3 vCorrectionDirection;
    vsub(vCorrection, vConstrainedPosition, vLimitPoint);
    float fPenetration = vnorm(vCorrectionDirection, vCorrection);
    V3 aAnchorBasis[3];
    vsub(aAnchorBasis[0], vSecondAnchor, vFirstAnchor);
    vsub(aAnchorBasis[1], vThirdAnchor, vFirstAnchor);
    vcross(aAnchorBasis[2], aAnchorBasis[0], aAnchorBasis[1]);
    V3 vCenteredLimitPoint;
    V3 vLimitWeights;
    vadd(vNormalPoint, aAnchorBasis[2], vFirstAnchor);
    vsub(vCenteredLimitPoint, vLimitPoint, vFirstAnchor);
    if (!Solve3x3System(aAnchorBasis[0], vCenteredLimitPoint, vLimitWeights)) {
        return;
    }
    float fSecondWeight = vLimitWeights[0];
    float fThirdWeight = vLimitWeights[1];
    float fNormalWeight = vLimitWeights[2];
    float fFirstWeight = -fSecondWeight - fThirdWeight - fNormalWeight + 1.0f;
    V3 aNormalBasis[3];
    V3 vNormalWeights;
    vsub(aNormalBasis[0], vFirstAnchor, vNormalPoint);
    vsub(aNormalBasis[1], vSecondAnchor, vNormalPoint);
    vsub(aNormalBasis[2], vThirdAnchor, vNormalPoint);
    if (!Solve3x3System(aNormalBasis[0], vCorrectionDirection, vNormalWeights)) {
        return;
    }
    vscalar(aNormalBasis[0], vNormalWeights[0]);
    vscalar(aNormalBasis[1], vNormalWeights[1]);
    vscalar(aNormalBasis[2], vNormalWeights[2]);
    V3 vWeightedResponse;
    V3 vFirstResponse;
    V3 vSecondResponse;
    V3 vThirdResponse;
    V3 vNormalResponse;
    V3 vSecondResponseDelta;
    V3 vThirdResponseDelta;
    V3 vThirdAnchorCross;
    vscalar(vFirstResponse, vCorrectionDirection, fFirstWeight / pFirstAnchor->mass);
    vaddscalar(vFirstResponse, aNormalBasis[0], fNormalWeight / pFirstAnchor->mass);
    vscalar(vSecondResponse, vCorrectionDirection, fSecondWeight / pSecondAnchor->mass);
    vaddscalar(vSecondResponse, aNormalBasis[1], fNormalWeight / pSecondAnchor->mass);
    vscalar(vThirdResponse, vCorrectionDirection, fThirdWeight / pThirdAnchor->mass);
    vaddscalar(vThirdResponse, aNormalBasis[2], fNormalWeight / pThirdAnchor->mass);
    vsub(vSecondResponseDelta, vSecondResponse, vFirstResponse);
    vsub(vThirdResponseDelta, vThirdResponse, vFirstResponse);
    vcross(vNormalResponse, vSecondResponseDelta, aAnchorBasis[1]);
    vcross(vThirdAnchorCross, aAnchorBasis[0], vThirdResponseDelta);
    vadd(vNormalResponse, vThirdAnchorCross);
    vadd(vNormalResponse, vFirstResponse);
    vscalar(vWeightedResponse, vFirstResponse, fFirstWeight);
    vaddscalar(vWeightedResponse, vSecondResponse, fSecondWeight);
    vaddscalar(vWeightedResponse, vThirdResponse, fThirdWeight);
    vaddscalar(vWeightedResponse, vNormalResponse, fNormalWeight);
    float fOppositeResponse = -1.0f / pConstrainedParticle->mass;
    if (ZAbs(ZDot(vWeightedResponse, vCorrectionDirection) - fOppositeResponse) < 0.0001220703125f) {
        return;
    }
    float fCorrectionScale = fPenetration * 0.75f / (ZDot(vWeightedResponse, vCorrectionDirection) - fOppositeResponse);
    vaddscalar(vFirstAnchor, vFirstResponse, fCorrectionScale);
    vaddscalar(vSecondAnchor, vSecondResponse, fCorrectionScale);
    vaddscalar(vThirdAnchor, vThirdResponse, fCorrectionScale);
    vaddscalar(vConstrainedPosition, vCorrectionDirection, -fCorrectionScale / pConstrainedParticle->mass);
}

// 0x0025e57c: AdjustCone5 (1936 bytes)
void AdjustCone5(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles) {
    Particle *pFirstAnchor = &pParticles[iFirstAnchor];
    Particle *pSecondAnchor = &pParticles[iSecondAnchor];
    Particle *pThirdAnchor = &pParticles[iThirdAnchor];
    Particle *pConstrainedParticle = &pParticles[iConstrainedParticle];
    V3 &vFirstAnchor = pFirstAnchor->x;
    V3 &vSecondAnchor = pSecondAnchor->x;
    V3 &vThirdAnchor = pThirdAnchor->x;
    V3 &vConstrainedPosition = pConstrainedParticle->x;
    float &fFirstMass = pFirstAnchor->mass;
    float &fSecondMass = pSecondAnchor->mass;
    float &fThirdMass = pThirdAnchor->mass;
    float &fConstrainedMass = pConstrainedParticle->mass;
    V3 vParticleOffset;
    V3 vLocalOffset;
    V3 vNormalPoint;
    V3 vLocalLimitPoint;
    float fProjection;
    V3 vLimitPoint;
    V3 vCorrection;
    V3 vCorrectionDirection;
    float fPenetration;
    V3 aAnchorBasis[3];
    V3 vCenteredLimitPoint;
    V3 vLimitWeights;
    float fFirstWeight;
    float fSecondWeight;
    float fThirdWeight;
    float fNormalWeight;
    V3 aNormalBasis[3];
    V3 vNormalWeights;
    V3 vWeightedResponse;
    V3 vFirstResponse;
    V3 vSecondResponse;
    V3 vThirdResponse;
    V3 vNormalResponse;
    V3 vSecondResponseDelta;
    V3 vThirdResponseDelta;
    V3 vThirdAnchorCross;
    float fOppositeResponse;
    float fCorrectionScale;

    vsub(vParticleOffset, vConstrainedPosition, vFirstAnchor);
    vmtmul(vLocalOffset, vParticleOffset, pConeBasis);
    if (ZAbs(fXSlope * vLocalOffset[0]) < vLocalOffset[2] && vLocalOffset[2] > 0.0f) {
        return;
    }
    if (vLocalOffset[2] < 0.0f) {
        return;
    }
    if (vLocalOffset[0] >= 0.0f) {
        fProjection = (fXSlope * vLocalOffset[0] - vLocalOffset[2]) / (fXSlope * fXSlope + 1.0f);
        if (fProjection > 0.0f) {
            vLocalLimitPoint[0] = vLocalOffset[0] - fProjection * fXSlope;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = vLocalOffset[2] + fProjection;
        } else if (vLocalOffset[0] >= 0.0f) {
            vLocalLimitPoint[0] = 1.0e-6f;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = fXSlope * 1.0e-6f;
        } else {
            vLocalLimitPoint[0] = -1.0e-6f;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = -fXSlope * -1.0e-6f;
        }
    } else {
        fProjection = (-fXSlope * vLocalOffset[0] - vLocalOffset[2]) / (fXSlope * fXSlope + 1.0f);
        if (fProjection > 0.0f) {
            vLocalLimitPoint[0] = vLocalOffset[0] + fProjection * fXSlope;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = vLocalOffset[2] + fProjection;
        } else if (vLocalOffset[0] >= 0.0f) {
            vLocalLimitPoint[0] = 1.0e-6f;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = fXSlope * 1.0e-6f;
        } else {
            vLocalLimitPoint[0] = -1.0e-6f;
            vLocalLimitPoint[1] = vLocalOffset[1];
            vLocalLimitPoint[2] = -fXSlope * -1.0e-6f;
        }
    }
    vmmul(vLimitPoint, vLocalLimitPoint, pConeBasis);
    vadd(vLimitPoint, vFirstAnchor);
    vsub(vCorrection, vConstrainedPosition, vLimitPoint);
    if (vlen2(vCorrection) < 0.00000000001f) {
        return;
    }
    fPenetration = vnorm(vCorrectionDirection, vCorrection);
    vsub(aAnchorBasis[0], vSecondAnchor, vFirstAnchor);
    vsub(aAnchorBasis[1], vThirdAnchor, vFirstAnchor);
    vcross(aAnchorBasis[2], aAnchorBasis[0], aAnchorBasis[1]);
    vadd(vNormalPoint, aAnchorBasis[2], vFirstAnchor);
    vsub(vCenteredLimitPoint, vLimitPoint, vFirstAnchor);
    if (!Solve3x3System(aAnchorBasis[0], vCenteredLimitPoint, vLimitWeights)) {
        return;
    }
    fSecondWeight = vLimitWeights[0];
    fThirdWeight = vLimitWeights[1];
    fNormalWeight = vLimitWeights[2];
    fFirstWeight = -fSecondWeight - fThirdWeight - fNormalWeight + 1.0f;
    vsub(aNormalBasis[0], vFirstAnchor, vNormalPoint);
    vsub(aNormalBasis[1], vSecondAnchor, vNormalPoint);
    vsub(aNormalBasis[2], vThirdAnchor, vNormalPoint);
    if (!Solve3x3System(aNormalBasis[0], vCorrectionDirection, vNormalWeights)) {
        return;
    }
    vscalar(aNormalBasis[0], vNormalWeights[0]);
    vscalar(aNormalBasis[1], vNormalWeights[1]);
    vscalar(aNormalBasis[2], vNormalWeights[2]);
    if (fFirstMass == 0.0f || fSecondMass == 0.0f || fThirdMass == 0.0f) {
        return;
    }
    vscalar(vFirstResponse, vCorrectionDirection, fFirstWeight / fFirstMass);
    vaddscalar(vFirstResponse, aNormalBasis[0], fNormalWeight / fFirstMass);
    vscalar(vSecondResponse, vCorrectionDirection, fSecondWeight / fSecondMass);
    vaddscalar(vSecondResponse, aNormalBasis[1], fNormalWeight / fSecondMass);
    vscalar(vThirdResponse, vCorrectionDirection, fThirdWeight / fThirdMass);
    vaddscalar(vThirdResponse, aNormalBasis[2], fNormalWeight / fThirdMass);
    vsub(vSecondResponseDelta, vSecondResponse, vFirstResponse);
    vsub(vThirdResponseDelta, vThirdResponse, vFirstResponse);
    vcross(vNormalResponse, vSecondResponseDelta, aAnchorBasis[1]);
    vcross(vThirdAnchorCross, aAnchorBasis[0], vThirdResponseDelta);
    vadd(vNormalResponse, vThirdAnchorCross);
    vadd(vNormalResponse, vFirstResponse);
    vscalar(vWeightedResponse, vFirstResponse, fFirstWeight);
    vaddscalar(vWeightedResponse, vSecondResponse, fSecondWeight);
    vaddscalar(vWeightedResponse, vThirdResponse, fThirdWeight);
    vaddscalar(vWeightedResponse, vNormalResponse, fNormalWeight);
    float fAnchorResponse = ZDot(vWeightedResponse, vCorrectionDirection);
    if (fConstrainedMass == 0.0f) {
        return;
    }
    fOppositeResponse = -1.0f / fConstrainedMass;
    if (ZAbs(fAnchorResponse - fOppositeResponse) < 0.000001f) {
        return;
    }
    fCorrectionScale = fPenetration * 0.75f / (fAnchorResponse - fOppositeResponse);
    vaddscalar(vFirstAnchor, vFirstResponse, fCorrectionScale);
    vaddscalar(vSecondAnchor, vSecondResponse, fCorrectionScale);
    vaddscalar(vThirdAnchor, vThirdResponse, fCorrectionScale);
    vaddscalar(vConstrainedPosition, vCorrectionDirection, -fCorrectionScale / fConstrainedMass);
}

// 0x0025ed0c: AdjustCone6 (1936 bytes)
void AdjustCone6(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles) {
    Particle *pFirstAnchor = &pParticles[iFirstAnchor];
    Particle *pSecondAnchor = &pParticles[iSecondAnchor];
    Particle *pThirdAnchor = &pParticles[iThirdAnchor];
    Particle *pConstrainedParticle = &pParticles[iConstrainedParticle];
    V3 &vFirstAnchor = pFirstAnchor->x;
    V3 &vSecondAnchor = pSecondAnchor->x;
    V3 &vThirdAnchor = pThirdAnchor->x;
    V3 &vConstrainedPosition = pConstrainedParticle->x;
    float &fFirstMass = pFirstAnchor->mass;
    float &fSecondMass = pSecondAnchor->mass;
    float &fThirdMass = pThirdAnchor->mass;
    float &fConstrainedMass = pConstrainedParticle->mass;
    V3 vParticleOffset;
    V3 vLocalOffset;
    V3 vNormalPoint;
    V3 vLocalLimitPoint;
    float fProjection;
    V3 vLimitPoint;
    V3 vCorrection;
    V3 vCorrectionDirection;
    float fPenetration;
    V3 aAnchorBasis[3];
    V3 vCenteredLimitPoint;
    V3 vLimitWeights;
    float fFirstWeight;
    float fSecondWeight;
    float fThirdWeight;
    float fNormalWeight;
    V3 aNormalBasis[3];
    V3 vNormalWeights;
    V3 vWeightedResponse;
    V3 vFirstResponse;
    V3 vSecondResponse;
    V3 vThirdResponse;
    V3 vNormalResponse;
    V3 vSecondResponseDelta;
    V3 vThirdResponseDelta;
    V3 vThirdAnchorCross;
    float fOppositeResponse;
    float fCorrectionScale;

    vsub(vParticleOffset, vConstrainedPosition, vFirstAnchor);
    vmtmul(vLocalOffset, vParticleOffset, pConeBasis);
    if (ZAbs(fYSlope * vLocalOffset[1]) < vLocalOffset[2] && vLocalOffset[2] > 0.0f) {
        return;
    }
    if (vLocalOffset[2] < 0.0f) {
        return;
    }
    if (vLocalOffset[1] >= 0.0f) {
        fProjection = (fYSlope * vLocalOffset[1] - vLocalOffset[2]) / (fYSlope * fYSlope + 1.0f);
        if (fProjection > 0.0f) {
            vLocalLimitPoint[1] = vLocalOffset[1] - fProjection * fYSlope;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = vLocalOffset[2] + fProjection;
        } else if (vLocalOffset[1] >= 0.0f) {
            vLocalLimitPoint[1] = 1.0e-6f;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = fYSlope * 1.0e-6f;
        } else {
            vLocalLimitPoint[1] = -1.0e-6f;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = -fYSlope * -1.0e-6f;
        }
    } else {
        fProjection = (-fYSlope * vLocalOffset[1] - vLocalOffset[2]) / (fYSlope * fYSlope + 1.0f);
        if (fProjection > 0.0f) {
            vLocalLimitPoint[1] = vLocalOffset[1] + fProjection * fYSlope;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = vLocalOffset[2] + fProjection;
        } else if (vLocalOffset[1] >= 0.0f) {
            vLocalLimitPoint[1] = 1.0e-6f;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = fYSlope * 1.0e-6f;
        } else {
            vLocalLimitPoint[1] = -1.0e-6f;
            vLocalLimitPoint[0] = vLocalOffset[0];
            vLocalLimitPoint[2] = -fYSlope * -1.0e-6f;
        }
    }
    vmmul(vLimitPoint, vLocalLimitPoint, pConeBasis);
    vadd(vLimitPoint, vFirstAnchor);
    vsub(vCorrection, vConstrainedPosition, vLimitPoint);
    if (vlen2(vCorrection) < 0.00000000001f) {
        return;
    }
    fPenetration = vnorm(vCorrectionDirection, vCorrection);
    vsub(aAnchorBasis[0], vSecondAnchor, vFirstAnchor);
    vsub(aAnchorBasis[1], vThirdAnchor, vFirstAnchor);
    vcross(aAnchorBasis[2], aAnchorBasis[0], aAnchorBasis[1]);
    vadd(vNormalPoint, aAnchorBasis[2], vFirstAnchor);
    vsub(vCenteredLimitPoint, vLimitPoint, vFirstAnchor);
    if (!Solve3x3System(aAnchorBasis[0], vCenteredLimitPoint, vLimitWeights)) {
        return;
    }
    fSecondWeight = vLimitWeights[0];
    fThirdWeight = vLimitWeights[1];
    fNormalWeight = vLimitWeights[2];
    fFirstWeight = -fSecondWeight - fThirdWeight - fNormalWeight + 1.0f;
    vsub(aNormalBasis[0], vFirstAnchor, vNormalPoint);
    vsub(aNormalBasis[1], vSecondAnchor, vNormalPoint);
    vsub(aNormalBasis[2], vThirdAnchor, vNormalPoint);
    if (!Solve3x3System(aNormalBasis[0], vCorrectionDirection, vNormalWeights)) {
        return;
    }
    vscalar(aNormalBasis[0], vNormalWeights[0]);
    vscalar(aNormalBasis[1], vNormalWeights[1]);
    vscalar(aNormalBasis[2], vNormalWeights[2]);
    if (fFirstMass == 0.0f || fSecondMass == 0.0f || fThirdMass == 0.0f) {
        return;
    }
    vscalar(vFirstResponse, vCorrectionDirection, fFirstWeight / fFirstMass);
    vaddscalar(vFirstResponse, aNormalBasis[0], fNormalWeight / fFirstMass);
    vscalar(vSecondResponse, vCorrectionDirection, fSecondWeight / fSecondMass);
    vaddscalar(vSecondResponse, aNormalBasis[1], fNormalWeight / fSecondMass);
    vscalar(vThirdResponse, vCorrectionDirection, fThirdWeight / fThirdMass);
    vaddscalar(vThirdResponse, aNormalBasis[2], fNormalWeight / fThirdMass);
    vsub(vSecondResponseDelta, vSecondResponse, vFirstResponse);
    vsub(vThirdResponseDelta, vThirdResponse, vFirstResponse);
    vcross(vNormalResponse, vSecondResponseDelta, aAnchorBasis[1]);
    vcross(vThirdAnchorCross, aAnchorBasis[0], vThirdResponseDelta);
    vadd(vNormalResponse, vThirdAnchorCross);
    vadd(vNormalResponse, vFirstResponse);
    vscalar(vWeightedResponse, vFirstResponse, fFirstWeight);
    vaddscalar(vWeightedResponse, vSecondResponse, fSecondWeight);
    vaddscalar(vWeightedResponse, vThirdResponse, fThirdWeight);
    vaddscalar(vWeightedResponse, vNormalResponse, fNormalWeight);
    float fAnchorResponse = ZDot(vWeightedResponse, vCorrectionDirection);
    if (fConstrainedMass == 0.0f) {
        return;
    }
    fOppositeResponse = -1.0f / fConstrainedMass;
    if (ZAbs(fAnchorResponse - fOppositeResponse) < 0.000001f) {
        return;
    }
    fCorrectionScale = fPenetration * 0.75f / (fAnchorResponse - fOppositeResponse);
    vaddscalar(vFirstAnchor, vFirstResponse, fCorrectionScale);
    vaddscalar(vSecondAnchor, vSecondResponse, fCorrectionScale);
    vaddscalar(vThirdAnchor, vThirdResponse, fCorrectionScale);
    vaddscalar(vConstrainedPosition, vCorrectionDirection, -fCorrectionScale / fConstrainedMass);
}

// 0x0025f49c: ProjectSphereOutFromPlane (112 bytes)
void ProjectSphereOutFromPlane(float *newx, const float *x, float *newv, const float *v, const float *n, float fRadius) {
    vcopy(newv, v);
    if (ZDot(n, v) < 0.0f) {
        vzero(newv);
    }
    vaddscalar(newx, x, n, fRadius);
}

// 0x0025f50c: mrotaxis2 (248 bytes)
void mrotaxis2(float c, float s, const float *n, float *mat) {
    float complement = 1.0f - c;
    mat[6] = n[0] * n[0] * complement + c;
    mat[7] = n[0] * n[1] * complement - n[2] * s;
    mat[8] = n[0] * n[2] * complement + n[1] * s;
    mat[3] = n[1] * n[0] * complement + n[2] * s;
    mat[4] = n[1] * n[1] * complement + c;
    mat[5] = n[1] * n[2] * complement - n[0] * s;
    mat[0] = n[2] * n[0] * complement - n[1] * s;
    mat[1] = n[2] * n[1] * complement + n[0] * s;
    mat[2] = n[2] * n[2] * complement + c;
}

// 0x0025f604: GetRootCenter (152 bytes)
void GetRootCenter(V3 &c0, const ZGEOM *geom) {
    M33 matrix;
    V3 position;
    geom->GetRootTM(matrix, position);
    vcopy(c0, geom->m_pBaseGeom->m_vCen);
    vmmul(c0, matrix);
    float x = c0[0] + position[0];
    float y = c0[1] + position[1];
    float z = c0[2] + position[2];
    c0[0] = x;
    c0[1] = y;
    c0[2] = z;
}

