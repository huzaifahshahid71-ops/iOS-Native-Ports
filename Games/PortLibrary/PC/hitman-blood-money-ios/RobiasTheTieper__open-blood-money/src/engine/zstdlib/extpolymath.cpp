#include "engine/zstdlib/extpolymath.h"
#include "engine/eventsbase/coli.h"
#include "engine/zstdlib/zmath.h"
#include "engine/system/_ps2/dot.h"
#include "engine/system/_ps2/cross.h"
#include "engine/fysix/fysix_vector.h"
#include "engine/system/abs.h"
#include "engine/system/sqrt.h"
#include "engine/fysix/fysix_geometry.h"

static inline int32 IsShorterThan(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) < *reinterpret_cast<const int32 *>(&fLimit);
}

static inline int32 IsSameMagnitude(float fValue, float fLimit) {
    return *reinterpret_cast<const int32 *>(&fValue) == *reinterpret_cast<const int32 *>(&fLimit);
}

// 0x00110f0c: ioiFpuViewScreenMatrix (148 bytes)
void ioiFpuViewScreenMatrix(float *m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz) {
    float az = farz * nearz;
    float cz = -zmax * nearz + zmin * farz;
    float dz = farz - nearz;
    m[0] = ax * scrz;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = ay * scrz;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = cx;
    m[9] = cy;
    m[10] = cz / dz;
    m[11] = 1.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = az * (zmax - zmin) / dz;
    m[15] = 0.0f;
}

// 0x00110fa0: COLI::COLI (32 bytes)
COLI::COLI() {
    m_bBothSides = true;
    ColiRef = 0;
    t = 1.0f;
}

// 0x00110fc0: LineVS_AABB (612 bytes)
bool LineVS_AABB(float fMinX, float fMinY, float fMinZ, float fMaxX, float fMaxY, float fMaxZ, float fLinePosX, float fLinePosY, float fLinePosZ, float fLineVecX, float fLineVecY, float fLineVecZ, float *pT) {
    float fTx = -1.0f, fTy = -1.0f, fTz = -1.0f;
    float fT;
    fLinePosX -= fMinX;
    fLinePosY -= fMinY;
    fLinePosZ -= fMinZ;
    fMaxX -= fMinX;
    fMaxY -= fMinY;
    fMaxZ -= fMinZ;
    fMinX = 0.0f;
    if (!IsShorterThan(fLinePosX, 0.0f) && !IsShorterThan(fMaxX, fLinePosX)
        && !IsShorterThan(fLinePosY, 0.0f) && !IsShorterThan(fMaxY, fLinePosY)
        && !IsShorterThan(fLinePosZ, 0.0f) && !IsShorterThan(fMaxZ, fLinePosZ)) {
        *pT = fMinX;
        return true;
    }
    if (!IsSameMagnitude(fLineVecX, 0.0f)) {
        fTx = (IsShorterThan(fLineVecX, 0.0f) ? fMaxX - fLinePosX : -fLinePosX) / fLineVecX;
    }
    if (!IsSameMagnitude(fLineVecY, 0.0f)) {
        fTy = (IsShorterThan(fLineVecY, 0.0f) ? fMaxY - fLinePosY : -fLinePosY) / fLineVecY;
    }
    if (!IsSameMagnitude(fLineVecZ, 0.0f)) {
        fTz = (IsShorterThan(fLineVecZ, 0.0f) ? fMaxZ - fLinePosZ : -fLinePosZ) / fLineVecZ;
    }
    if (fTy <= fTx && fTz <= fTx) {
        fT = fTx;
        float fYres = fT * fLineVecY + fLinePosY;
        float fZres = fT * fLineVecZ + fLinePosZ;
        if (IsShorterThan(fYres, 0.0f) || IsShorterThan(fMaxY, fYres)
            || IsShorterThan(fZres, 0.0f) || IsShorterThan(fMaxZ, fZres)) {
            return false;
        }
    } else if (fTz <= fTy) {
        fT = fTy;
        float fZres = fT * fLineVecZ + fLinePosZ;
        float fXres = fT * fLineVecX + fLinePosX;
        if (IsShorterThan(fZres, 0.0f) || IsShorterThan(fMaxZ, fZres)
            || IsShorterThan(fXres, 0.0f) || IsShorterThan(fMaxX, fXres)) {
            return false;
        }
    } else {
        fT = fTz;
        float fXres = fT * fLineVecX + fLinePosX;
        float fYres = fT * fLineVecY + fLinePosY;
        if (IsShorterThan(fXres, 0.0f) || IsShorterThan(fMaxX, fXres)
            || IsShorterThan(fYres, 0.0f) || IsShorterThan(fMaxY, fYres)) {
            return false;
        }
    }
    *pT = fT;
    if (IsShorterThan(fT, 0.0f)) {
        return false;
    }
    return !IsShorterThan(1.0f, fT);
}

// 0x00111224: TransformBox (184 bytes)
void TransformBox(const float *Mat, float *Sze) {
    V3 NewSize;
    NewSize[0] = ZAbs(Sze[0] * Mat[6]) + ZAbs(Sze[1] * Mat[3]) + ZAbs(Sze[2] * Mat[0]);
    NewSize[1] = ZAbs(Sze[0] * Mat[7]) + ZAbs(Sze[1] * Mat[4]) + ZAbs(Sze[2] * Mat[1]);
    NewSize[2] = ZAbs(Sze[0] * Mat[8]) + ZAbs(Sze[1] * Mat[5]) + ZAbs(Sze[2] * Mat[2]);
    v3copy(Sze, NewSize);
}

// 0x001112dc: PointLineDist (108 bytes)
V1 PointLineDist(const float *lp, const float *ld, const float *pp) {
    const float x = lp[0] - pp[0];
    const float y = lp[1] - pp[1];
    const float z = lp[2] - pp[2];
    V3 relative = { x, y, z };
    V3 cross;
    vcross(cross, ld, relative);
    return vlen(cross);
}

// 0x00111348: IntersectTriangleAndLine (636 bytes)
bool IntersectTriangleAndLine(const float *orig, const float *dir, const float *vert0, const float *vert1, const float *vert2, float &t, bool bBothSides) {
    V3 edge1;
    V3 edge2;
    V3 tvec;
    V3 pvec;
    V3 qvec;
    float det;
    float u;
    float v;
    float roundoff;
    vsub(edge1, vert1, vert0);
    vsub(edge2, vert2, vert0);
    ZCross(pvec, dir, edge2);
    det = ZDot(edge1, pvec);
    if (!bBothSides && det > 0.0f)
        return false;
    if (det > -1.0e-6f && det < 1.0e-6f)
        return false;
    roundoff = det * 0.0001f;
    vsub(tvec, orig, vert0);
    u = ZDot(tvec, pvec);
    if (det < 0.0f) {
        if (u > -roundoff || u < det + roundoff)
            return false;
        ZCross(qvec, tvec, edge1);
        v = ZDot(dir, qvec);
        if (v > -roundoff || u + v < det + roundoff)
            return false;
    } else {
        if (u < -roundoff || u > det + roundoff)
            return false;
        ZCross(qvec, tvec, edge1);
        v = ZDot(dir, qvec);
        if (v < -roundoff || u + v > det + roundoff)
            return false;
    }
    ZDot(t, edge2, qvec);
    t /= det;
    return true;
}

// 0x001115c4: DistanceBoxAndPoint (244 bytes)
V1 DistanceBoxAndPoint(const float *p0, const float *s0) {
    V3 v1;
    v1[0] = ZAbs(p0[0]) - s0[0];
    v1[1] = ZAbs(p0[1]) - s0[1];
    v1[2] = ZAbs(p0[2]) - s0[2];
    if (v1[0] < 0) {
        if (v1[2] < 0)
            return v1[1];
        if (v1[1] < 0)
            return v1[2];
        return ZSqrt(v1[1] * v1[1] + v1[2] * v1[2]);
    }
    if (v1[1] < 0) {
        if (v1[2] < 0)
            return v1[0];
        if (v1[0] < 0)
            return v1[2];
        return ZSqrt(v1[0] * v1[0] + v1[2] * v1[2]);
    }
    if (v1[2] < 0) {
        if (v1[0] < 0)
            return v1[1];
        if (v1[1] < 0)
            return v1[0];
        return ZSqrt(v1[0] * v1[0] + v1[1] * v1[1]);
    }
    return vlen(v1);
}

// 0x001116b8: NormalizeMat (120 bytes)
void NormalizeMat(float *m0) {
    vcross(m0, m0 + 6, m0 + 3);
    vnorm(m0);
    vcross(m0 + 6, m0 + 3, m0);
    vnorm(m0 + 6);
    vcross(m0 + 3, m0, m0 + 6);
    vnorm(m0 + 3);
}

// 0x00111730: ClipFace (564 bytes)
int32 ClipFace(float *dst, const float *pos, const float *norm, const float *src, int32 nrcds) {
    float first[3];
    float dv[3];
    int32 newnrcds = 0;
    nrcds *= 3;
    vcopy(first, src);
    vsub(dv, first, pos);
    float d = ZDot(dv, norm);
    int32 nexta;
    for (int32 a = 0; a != nrcds; a = nexta) {
        if (d >= 0) {
            vcopy(dst, src + a);
            dst += 3;
            newnrcds++;
        }
        nexta = a + 3;
        const float *v = nexta == nrcds ? first : src + nexta;
        vsub(dv, v, pos);
        float d2 = ZDot(dv, norm);
        if ((d >= 0 && d2 < 0) || (d < 0 && d2 >= 0)) {
            float t = d2 / (d2 - d);
            vsub(dst, src + a, v);
            vscalar(dst, t);
            vadd(dst, v);
            dst += 3;
            newnrcds++;
        }
        d = d2;
    }
    return newnrcds;
}

// 0x00111964: ClipLinePlane (272 bytes)
float ClipLinePlane(float *v, const float *planepos, const float *planenorm, const float *linepos, const float *linevect) {
    V3 vD;
    vsub(vD, linepos, planepos);
    float denom = ZDot(planenorm, linevect);
    if (denom == 0.0f) {
        zmath::vset(v, 1e38f, 1e38f, 1e38f);
        return 1e38f;
    }
    float s = -ZDot(planenorm, vD) / denom;
    vscalar(v, linevect, s);
    vadd(v, linepos);
    return s;
}

// 0x00111a74: MakeInclusivePolygon (388 bytes)
int32 MakeInclusivePolygon(float *dst, const float *src1, int32 nrcds1, const float *src2, int32 nrcds2, const float *planenorm) {
    if (nrcds1 == 0)
        return 0;
    if (nrcds2 == 0)
        return 0;
    const float *first = src1;
    float facenorm[3];
    float v[3];
    dst += 3 * (nrcds1 - 1);
    vsub(v, first, first + 3);
    vcross(facenorm, planenorm, v);
    nrcds2 = ClipFace(dst, first, facenorm, src2, nrcds2);
    src1 += 3;
    for (int32 a = 1; a != nrcds1; a++, src1 += 3) {
        if (nrcds2 == 0)
            break;
        const float *next = src1 + 3;
        if (a == nrcds1 - 1)
            next = first;
        float facenorm[3];
        float v[3];
        vsub(v, src1, next);
        vcross(facenorm, planenorm, v);
        nrcds2 = ClipFace(dst - 3, src1, facenorm, dst, nrcds2);
        dst -= 3;
    }
    return nrcds2;
}

