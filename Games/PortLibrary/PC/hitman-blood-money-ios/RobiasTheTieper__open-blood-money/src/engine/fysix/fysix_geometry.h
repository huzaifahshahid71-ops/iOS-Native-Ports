#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_GEOMETRY_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_GEOMETRY_H

#include "engine/fysix/particle.h"
#include "engine/zstdlib/zmath.h"

inline void vzero(float *v) {
    v[0] = v[1] = v[2] = 0.0f;
}

void vcross(float *vres, const float *v0, const float *v1);
void ZeroOutPoints2(float *x1, float *x2, float m1, float m2, const float *proj_global_norm);
void AdjustPlane2(int ix1, int ix2, const float *base, Particle *pParticles);
void mrotaxis2(float c, float s, const float *n, float *mat);
class ZGEOM;
void GetRootCenter(V3 &c0, const ZGEOM *geom);
bool DistPointLineVar(const float *pPoint, const float *pSegmentStart, const float *pSegmentEnd, float &fSegmentFraction, float &fDistanceLimit, float &fDistance, float *pDirection);
bool DistPointLineVar2(const float *pPoint, const float *pSegmentStart, const float *pSegmentEnd, float &fSegmentFraction, float &fDistanceLimit, float &fDistance, float *pDirection);
bool DistLineLineVar(const float *pStartA, const float *pEndA, const float *pStartB, const float *pEndB, float &fFractionA, float &fFractionB, float &fDistanceLimit, float &fDistance, float *pDirection);
void RandomUnitVector(float *v);
void MakeBaseTransformation(float *pBasis, float &fXSlope, float &fYSlope, float fMinXDegrees, float fMaxXDegrees, float fMinYDegrees, float fMaxYDegrees);
void AdjustPart2(float *x1, float *x2, float m1, float m2, float dist);
void AdjustPart2rigid(float *x1, float *x2, float m1, float m2, float dist);
void ProjectSphereOutFromPlane(float *newx, const float *x, float *newv, const float *v, const float *n, float fRadius);
void PullTriangleCyl2(float *pCapsuleStart, float *pCapsuleEnd, float *pStartVelocity, float *pEndVelocity, SCapsuleColiInfo &rCapsule);
void AdjustSpecialConstraint(float *x1, float *x2, float m1, float m2, float dist);
void AdjustCone4(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles);
void AdjustCone5(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles);
void AdjustCone6(int iFirstAnchor, int iSecondAnchor, int iThirdAnchor, int iConstrainedParticle, const float *pConeBasis, float fXSlope, float fYSlope, Particle *pParticles);

#endif
