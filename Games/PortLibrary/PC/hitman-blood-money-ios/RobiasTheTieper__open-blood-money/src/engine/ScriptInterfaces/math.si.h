#ifndef OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_MATH_SI_H
#define OPENBLOOD_INCLUDE_ENGINE_SCRIPTINTERFACES_MATH_SI_H

#include "engine/ScriptInterfaces/v3.h"

void Math__Vset(v3 &v, float x, float y, float z);
void Math__Vcpy(v3 &dest, v3 src);
void Math__Vscalar(v3 &vRes, v3 v1, float scale);
void Math__Vaddscalar(v3 &vRes, v3 v1, v3 v2, float scale);
float Math__Vdist(v3 p1, v3 p2);
void Math__Vsub(v3 &vRes, v3 p1, v3 p2);
void Math__Vadd(v3 &vRes, v3 p1, v3 p2);
void Math__Vneg(v3 &vRes);
void Math__Vreset(v3 &vRes);
float Math__Vdot(v3 v1, v3 v2);
float Math__Vlen(v3 vect);
float Math__Vnorm(v3 &vect);
void Math__Vpul(v3 &vres, v3 v0, v3 v1, float t);
float Math__Sqrt(float x);
void Math__Vrot(v3 &dir, v3 vAxis);

#endif
