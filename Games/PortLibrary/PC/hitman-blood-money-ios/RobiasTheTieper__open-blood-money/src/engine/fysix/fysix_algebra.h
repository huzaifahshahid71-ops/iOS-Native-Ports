#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_ALGEBRA_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_ALGEBRA_H

bool Solve3x3System(const float *base2, const float *target2_global, float *lincomb);
void RandomUnitVector(float *v);

#endif
