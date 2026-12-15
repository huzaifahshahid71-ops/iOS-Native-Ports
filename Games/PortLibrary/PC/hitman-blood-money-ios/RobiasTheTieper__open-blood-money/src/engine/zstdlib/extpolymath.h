#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_EXTPOLYMATH_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_EXTPOLYMATH_H

#include "openblood/engine_types.h"

bool IntersectTriangleAndLine(const float *orig, const float *dir, const float *vert0, const float *vert1, const float *vert2, float &t, bool bBothSides);
V1 PointLineDist(const float *lp, const float *ld, const float *pp);
int32 ClipFace(float *dst, const float *pos, const float *norm, const float *src, int32 nrcds);
void NormalizeMat(float *m0);
void ioiFpuViewScreenMatrix(float *m, float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
bool LineVS_AABB(float fMinX, float fMinY, float fMinZ, float fMaxX, float fMaxY, float fMaxZ, float fLinePosX, float fLinePosY, float fLinePosZ, float fLineVecX, float fLineVecY, float fLineVecZ, float *pT);

inline bool LineVS_AABB(const float *vSize, const float *vLinePos, const float *vLineVec, float *pT) {
    return LineVS_AABB(-vSize[0], -vSize[1], -vSize[2], vSize[0], vSize[1], vSize[2], vLinePos[0], vLinePos[1], vLinePos[2], vLineVec[0], vLineVec[1], vLineVec[2], pT);
}

float ClipLinePlane(float *v, const float *planepos, const float *planenorm, const float *linepos, const float *linevect);
int32 MakeInclusivePolygon(float *dst, const float *src1, int32 nrcds1, const float *src2, int32 nrcds2, const float *planenorm);

#endif
