#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_COLLISION_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_COLLISION_H

#include "openblood/engine_types.h"

void ShortestDistancePointLineSegment(V3 &x, const V3 &p, const V3 &p0, const V3 &p1);
bool CapsuleSphereCollision(V3 &dir, const V3 &cp0, const V3 &cp1, const float &cr, const V3 &sc, const float &sr);
bool IntersectTriangleAndSphere(const float (*triverts)[3], const float (&spherepos)[3], float fRadius, V3 &vDir0, float &fScaledDist);
bool IntersectTriangleAndLine3(float *coli_x, const float *orig, const float *dir, const float *vert0, const float *inv, float &t, bool bBothSides);
struct SFastBoxColiTri;
struct SCapsuleColiInfo;
bool CollideCapsuleAndTriangle(const float (&vCap0)[3], const float (&vCap1)[3], float fRadius, const SFastBoxColiTri *pTriangle, SCapsuleColiInfo &rResult);

#endif
