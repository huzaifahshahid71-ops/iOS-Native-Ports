#include "engine/system/_ps2/dot.h"
#include "engine/fysix/fysix_collision.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/fysix/fysix_geometry.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/abs.h"
#include "engine/system/minmax.h"
#include "engine/fysix/fysix_algebra.h"
#include "engine/zstdlib/fastboxcoli.h"

#define ZMAX(a, b) ((a) >= (b) ? (a) : (b))
#define ZMIN(a, b) ((a) <= (b) ? (a) : (b))

// 0x0025bc4c: CollideCapsuleAndTriangle (2760 bytes)
bool CollideCapsuleAndTriangle(const float (&vCap0)[3], const float (&vCap1)[3], float fRadius, const SFastBoxColiTri *pTriangle, SCapsuleColiInfo &rResult) {
    float fEndpointProjection[2];
    float fPlaneProjection;
    float fOuterPlaneProjection;
    float fStartPlaneTest;
    bool bStartOutsidePlane;
    bool bEndOutsidePlane;
    float fInnerPlaneProjection;
    float fSecondaryPlaneTest;
    bool bStartBelowSlab;
    bool bEndBelowSlab;
    float t;
    float fClipStart;
    float fClipEnd;
    float fProjectionSpan;
    bool bHasProjectionSpan;

    fEndpointProjection[0] = vCap0[0] * pTriangle->m_vTriNorm[0] + vCap0[1] * pTriangle->m_vTriNorm[1] + vCap0[2] * pTriangle->m_vTriNorm[2];
    fEndpointProjection[1] = vCap1[0] * pTriangle->m_vTriNorm[0] + vCap1[1] * pTriangle->m_vTriNorm[1] + vCap1[2] * pTriangle->m_vTriNorm[2];
    fPlaneProjection = pTriangle->m_avVerts[0][0] * pTriangle->m_vTriNorm[0] + pTriangle->m_avVerts[0][1] * pTriangle->m_vTriNorm[1] + pTriangle->m_avVerts[0][2] * pTriangle->m_vTriNorm[2];
    fOuterPlaneProjection = fPlaneProjection + fRadius;
    fStartPlaneTest = fEndpointProjection[0] - fOuterPlaneProjection;
    bStartOutsidePlane = fStartPlaneTest > 0.0f;
    bEndOutsidePlane = fEndpointProjection[1] - fOuterPlaneProjection > 0.0f;
    if (bStartOutsidePlane && bEndOutsidePlane)
        return false;
    fInnerPlaneProjection = fPlaneProjection - fRadius;
    fSecondaryPlaneTest = fEndpointProjection[0] - fInnerPlaneProjection;
    bStartBelowSlab = fSecondaryPlaneTest < 0.0f;
    bEndBelowSlab = fEndpointProjection[1] - fInnerPlaneProjection < 0.0f;
    if (bStartBelowSlab && bEndBelowSlab)
        return false;
    fClipStart = 0.0f;
    fClipEnd = 1.0f;
    fProjectionSpan = fEndpointProjection[1] - fEndpointProjection[0];
    bHasProjectionSpan = ZAbs(fProjectionSpan) > 0.0001f;
    if (bStartOutsidePlane != bEndOutsidePlane && bHasProjectionSpan) {
        t = -fStartPlaneTest / fProjectionSpan;
        if (bStartOutsidePlane)
            fClipStart = ZMAX(t, fClipStart);
        else
            fClipEnd = ZMIN(t, fClipEnd);
    }
    if (bStartBelowSlab != bEndBelowSlab && bHasProjectionSpan) {
        t = -fSecondaryPlaneTest / fProjectionSpan;
        if (bStartBelowSlab)
            fClipStart = ZMAX(t, fClipStart);
        else
            fClipEnd = ZMIN(t, fClipEnd);
    }
    const float (&edgePlane0)[3] = pTriangle->m_avEdgePerps[0];
    const float (&edgePlane1)[3] = pTriangle->m_avEdgePerps[1];
    const float (&edgePlane2)[3] = pTriangle->m_avEdgePerps[2];

    fEndpointProjection[0] = ZDot(vCap0, edgePlane1);
    fEndpointProjection[1] = ZDot(vCap1, edgePlane1);
    fPlaneProjection = ZDot(pTriangle->m_avVerts[0], edgePlane1);
    fOuterPlaneProjection = fPlaneProjection + fRadius;
    fStartPlaneTest = fEndpointProjection[0] - fOuterPlaneProjection;
    bStartOutsidePlane = fStartPlaneTest > 0.0f;
    bEndOutsidePlane = fEndpointProjection[1] - fOuterPlaneProjection > 0.0f;
    if (bStartOutsidePlane && bEndOutsidePlane)
        return false;
    if (bStartOutsidePlane != bEndOutsidePlane) {
        fProjectionSpan = fEndpointProjection[1] - fEndpointProjection[0];
        if (ZAbs(fProjectionSpan) > 0.0001f) {
            t = -fStartPlaneTest / fProjectionSpan;
            if (bStartOutsidePlane)
                ZMaxTo(fClipStart, fClipStart, t);
            else
                ZMinTo(fClipEnd, fClipEnd, t);
        }
    }
    if (fClipStart > fClipEnd)
        return false;

    fEndpointProjection[0] = ZDot(vCap0, edgePlane2);
    fEndpointProjection[1] = ZDot(vCap1, edgePlane2);
    fPlaneProjection = ZDot(pTriangle->m_avVerts[0], edgePlane2);
    fOuterPlaneProjection = fPlaneProjection + fRadius;
    fStartPlaneTest = fEndpointProjection[0] - fOuterPlaneProjection;
    fSecondaryPlaneTest = fEndpointProjection[1] - fOuterPlaneProjection;
    bStartOutsidePlane = fStartPlaneTest > 0.0f;
    bEndOutsidePlane = fSecondaryPlaneTest > 0.0f;
    if (bStartOutsidePlane && bEndOutsidePlane)
        return false;
    if (bStartOutsidePlane != bEndOutsidePlane) {
        fProjectionSpan = fEndpointProjection[1] - fEndpointProjection[0];
        if (ZAbs(fProjectionSpan) > 0.0001f) {
            t = -fStartPlaneTest / fProjectionSpan;
            if (bStartOutsidePlane)
                fClipStart = ZMAX(t, fClipStart);
            else
                fClipEnd = ZMIN(t, fClipEnd);
        }
    }
    if (fClipStart > fClipEnd)
        return false;

    fEndpointProjection[0] = ZDot(vCap0, edgePlane0);
    fEndpointProjection[1] = ZDot(vCap1, edgePlane0);
    fPlaneProjection = ZDot(pTriangle->m_avVerts[1], edgePlane0);
    fOuterPlaneProjection = fPlaneProjection + fRadius;
    fStartPlaneTest = fEndpointProjection[0] - fOuterPlaneProjection;
    fSecondaryPlaneTest = fEndpointProjection[1] - fOuterPlaneProjection;
    bStartOutsidePlane = fStartPlaneTest > 0.0f;
    bEndOutsidePlane = fSecondaryPlaneTest > 0.0f;
    if (bStartOutsidePlane && bEndOutsidePlane)
        return false;
    if (bStartOutsidePlane != bEndOutsidePlane) {
        fProjectionSpan = fEndpointProjection[1] - fEndpointProjection[0];
        if (ZAbs(fProjectionSpan) > 0.0001f) {
            t = -fStartPlaneTest / fProjectionSpan;
            if (bStartOutsidePlane)
                fClipStart = ZMAX(t, fClipStart);
            else
                fClipEnd = ZMIN(t, fClipEnd);
        }
    }
    if (fClipStart > fClipEnd)
        return false;

    V3 basis[3];
    V3 vPlaneOffset;
    V3 basisCoefficients;
    float s;
    float u;
    float v;
    float fDist;
    float fMinCapDist;
    bool bFoundCap;

    vsub(basis[0], vCap1, vCap0);
    vsub(basis[1], pTriangle->m_avVerts[1], pTriangle->m_avVerts[0]);
    vsub(basis[2], pTriangle->m_avVerts[2], pTriangle->m_avVerts[0]);
    vsub(vPlaneOffset, vCap0, pTriangle->m_avVerts[0]);
    if (Solve3x3System(basis[0], vPlaneOffset, basisCoefficients)) {
        t = -basisCoefficients[0];
        u = basisCoefficients[1];
        v = basisCoefficients[2];
        if (u >= 0.0f && u < 1.0f && v >= 0.0f && u + v >= 0.0f && u + v < 1.0f && t >= 0.0f && t <= 1.0f) {
            V3 planeNormal;
            vcross(planeNormal, basis[2], basis[1]);
            vnorm(planeNormal);
            rResult.fCapsuleFraction = 1.0f;
            if (ZDot(vPlaneOffset, planeNormal) > 0.0f)
                vscalar(planeNormal, -1.0f);
            vsub(vPlaneOffset, vCap1, pTriangle->m_avVerts[0]);
            rResult.fPenetrationDepth = ZDot(planeNormal, vPlaneOffset) + fRadius;
            v3copy(rResult.vTowardSurface, planeNormal);
            return true;
        }
    }
    float fMinDist;
    bool bFoundLine;
    V3 vDir;
    bool bCloser;
    bool bFoundPoint;

    fMinCapDist = fRadius;
    bFoundCap = false;
    vcross(basis[0], basis[2], basis[1]);
    vnorm(basis[0]);

    vsub(vPlaneOffset, vCap0, pTriangle->m_avVerts[0]);
    if (Solve3x3System(basis[0], vPlaneOffset, basisCoefficients)) {
        fDist = basisCoefficients[0];
        u = basisCoefficients[1];
        v = basisCoefficients[2];
        if (u >= 0.0f && u < 1.0f && v >= 0.0f && u + v >= 0.0f && u + v < 1.0f) {
            if (fDist >= 0.0f && fDist <= fRadius) {
                rResult.fCapsuleFraction = 0.0f;
                vscalar(rResult.vTowardSurface, basis[0], -1.0f);
                rResult.fPenetrationDepth = fRadius - fDist;
                bFoundCap = true;
                fMinCapDist = fDist;
            } else if (fDist < 0.0f && -fRadius <= fDist) {
                rResult.fCapsuleFraction = 0.0f;
                v3copy(rResult.vTowardSurface, basis[0]);
                rResult.fPenetrationDepth = fRadius + fDist;
                bFoundCap = true;
                fMinCapDist = -fDist;
            }
        }
    }

    vsub(vPlaneOffset, vCap1, pTriangle->m_avVerts[0]);
    if (Solve3x3System(basis[0], vPlaneOffset, basisCoefficients)) {
        fDist = basisCoefficients[0];
        u = basisCoefficients[1];
        v = basisCoefficients[2];
        if (u >= 0.0f && u < 1.0f && v >= 0.0f && u + v >= 0.0f && u + v < 1.0f && ZAbs(fDist) <= fRadius) {
            if (fDist >= 0.0f && fDist <= fMinCapDist) {
                rResult.fCapsuleFraction = 1.0f;
                vscalar(rResult.vTowardSurface, basis[0], -1.0f);
                rResult.fPenetrationDepth = fRadius - fDist;
                bFoundCap = true;
            } else if (fDist < 0.0f && -fMinCapDist <= fDist) {
                rResult.fCapsuleFraction = 1.0f;
                v3copy(rResult.vTowardSurface, basis[0]);
                rResult.fPenetrationDepth = fRadius + fDist;
                bFoundCap = true;
            }
        }
    }
    if (bFoundCap)
        return true;

    fMinDist = fRadius;
    bFoundLine = false;
    bCloser = DistLineLineVar(pTriangle->m_avVerts[1], pTriangle->m_avVerts[2], vCap0, vCap1, s, t, fMinDist, fDist, vDir);
    if (bCloser) {
        fMinDist = fDist;
        rResult.fCapsuleFraction = t;
        rResult.fPenetrationDepth = fRadius - fDist;
        bFoundLine = true;
        v3copy(rResult.vTowardSurface, vDir);
    }
    bCloser = DistLineLineVar(pTriangle->m_avVerts[0], pTriangle->m_avVerts[1], vCap0, vCap1, s, t, fMinDist, fDist, vDir);
    if (bCloser) {
        fMinDist = fDist;
        rResult.fCapsuleFraction = t;
        rResult.fPenetrationDepth = fRadius - fDist;
        bFoundLine = true;
        v3copy(rResult.vTowardSurface, vDir);
    }
    bCloser = DistLineLineVar(pTriangle->m_avVerts[2], pTriangle->m_avVerts[0], vCap0, vCap1, s, t, fMinDist, fDist, vDir);
    if (bCloser) {
        fMinDist = fDist;
        rResult.fCapsuleFraction = t;
        rResult.fPenetrationDepth = fRadius - fDist;
        bFoundLine = true;
        v3copy(rResult.vTowardSurface, vDir);
    }
    if (bFoundLine)
        return true;

    bFoundPoint = false;
    for (int i = 0; i < 3; i++) {
        bCloser = DistPointLineVar2(pTriangle->m_avVerts[i], vCap0, vCap1, t, fMinDist, fDist, vDir);
        if (bCloser) {
            fMinDist = fDist;
            rResult.fCapsuleFraction = t;
            rResult.fPenetrationDepth = fRadius - fDist;
            bFoundPoint = true;
            v3copy(rResult.vTowardSurface, vDir);
        }
    }
    return bFoundPoint;
}

// 0x0025c714: IntersectTriangleAndLine3 (448 bytes)
// The triangle carries the inverse of its vertex matrix, so the barycentric
// coordinates of the ray hit are three dot products with that inverse.
bool IntersectTriangleAndLine3(float *hitPoint, const float *orig, const float *dir, const float *vert0, const float *inv, float &t, bool bBothSides) {
    const float directionProjection = dir[0] * inv[2] + dir[1] * inv[5] + dir[2] * inv[8];
    if (!bBothSides && directionProjection > 0.0f)
        return false;
    if (ZAbs(directionProjection) < 0.000001f)
        return false;
    V3 localPoint;
    vsub(localPoint, orig, vert0);
    t = -(localPoint[0] * inv[2] + localPoint[1] * inv[5] + localPoint[2] * inv[8]) / directionProjection;
    if (t <= 0.0f || t >= 1.0f)
        return false;
    vaddscalar(localPoint, dir, t);
    const float u = localPoint[0] * inv[0] + localPoint[1] * inv[3] + localPoint[2] * inv[6];
    if (u < 0.0f || u > 1.0f)
        return false;
    const float v = localPoint[0] * inv[1] + localPoint[1] * inv[4] + localPoint[2] * inv[7];
    if (v < 0.0f || u + v > 1.0f)
        return false;
    vadd(hitPoint, localPoint, vert0);
    return true;
}

// 0x0025c8d4: IntersectTriangleAndSphere (784 bytes)
bool IntersectTriangleAndSphere(const float (*triverts)[3], const float (&spherepos)[3], float fRadius, V3 &vDir0, float &fScaledDist) {
    V3 basis[3];
    V3 vPlaneOffset;
    V3 basisCoefficients;
    float t;
    float fDist;
    float fMinCapDist = fRadius;
    bool bFoundCap = false;
    float fMinDist;
    bool bFoundLine;
    V3 vDir;

    vsub(basis[1], triverts[1], triverts[0]);
    vsub(basis[2], triverts[2], triverts[0]);
    vcross(basis[0], basis[2], basis[1]);
    if (vnorm(basis[0]) < 0.000001f)
        return false;

    vsub(vPlaneOffset, spherepos, triverts[0]);
    if (Solve3x3System(basis[0], vPlaneOffset, basisCoefficients) != 0) {
        const float u = basisCoefficients[1];
        const float v = basisCoefficients[2];
        fDist = basisCoefficients[0];
        if (u >= 0.0f && u < 1.0f && v >= 0.0f && u + v >= 0.0f && u + v < 1.0f) {
            if (basisCoefficients[0] >= 0.0f) {
                if (fDist <= fRadius) {
                    bFoundCap = true;
                    vscalar(vDir0, basis[0], -1.0f);
                    fScaledDist = fRadius - fDist;
                    fMinCapDist = fDist;
                }
            }
            if (fDist < 0.0f && -fMinCapDist <= fDist) {
                bFoundCap = true;
                vcopy(vDir0, basis[0]);
                fScaledDist = fRadius + fDist;
            }
        }
    }
    if (bFoundCap)
        return true;

    fMinDist = fRadius;
    bFoundLine = false;
    if (DistPointLineVar2(spherepos, triverts[1], triverts[2], t, fMinDist, fDist, vDir)) {
        bFoundLine = true;
        fScaledDist = fRadius - fDist;
        fMinDist = fDist;
        vneg(vDir0, vDir);
    }
    if (DistPointLineVar2(spherepos, triverts[0], triverts[1], t, fMinDist, fDist, vDir)) {
        bFoundLine = true;
        fScaledDist = fRadius - fDist;
        fMinDist = fDist;
        vneg(vDir0, vDir);
    }
    if (DistPointLineVar2(spherepos, triverts[2], triverts[0], t, fMinDist, fDist, vDir)) {
        bFoundLine = true;
        fScaledDist = fRadius - fDist;
        fMinDist = fDist;
        vneg(vDir0, vDir);
    }
    return bFoundLine;
}

// 0x0025cbe4: ShortestDistancePointLineSegment (288 bytes)
// Projects p onto the segment p0-p1 and returns that closest point in x.
void ShortestDistancePointLineSegment(V3 &closestPoint, const V3 &point, const V3 &segmentStart, const V3 &segmentEnd) {
    V3 startOffset;
    V3 segment;
    vsub(startOffset, segmentStart, point);
    vsub(segment, segmentEnd, segmentStart);
    const float lengthSquared = vlen2(segment);
    const float fraction = lengthSquared > 0.0f ? ZMIN(ZMAX(-ZDot(startOffset, segment) / lengthSquared, 0.0f), 1.0f) : 0.0f;
    vaddscalar(closestPoint, segmentStart, segment, fraction);
}

// 0x0025cd04: CapsuleSphereCollision (216 bytes)
bool CapsuleSphereCollision(V3 &dir, const V3 &cp0, const V3 &cp1, const float &cr, const V3 &sc, const float &sr) {
    V3 x;
    ShortestDistancePointLineSegment(x, sc, cp0, cp1);
    vsub(dir, sc, x);
    const float r = cr + sr;
    const float l = vlen2(dir);
    if (r * r <= l)
        return false;
    const float length = vnorm(dir);
    vscalar(dir, r - length);
    return true;
}
