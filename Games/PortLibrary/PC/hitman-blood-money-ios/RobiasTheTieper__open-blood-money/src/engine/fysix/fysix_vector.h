#ifndef OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_VECTOR_H
#define OPENBLOOD_INCLUDE_ENGINE_FYSIX_FYSIX_VECTOR_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/zmath.h"

inline void vcopy(float *dst, const float *src) {
    const float x = src[0];
    const float y = src[1];
    const float z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

inline void vset(float *dst, float x, float y, float z) {
    dst[2] = z;
    dst[1] = y;
    dst[0] = x;
}

float vlen(const float *v);
float vlen2(const float *v);
void vscalar(float *v, float scale);
void vneg(float *v);
void vaddscalar(float *dst, const float *a, const float *b, float scale);
void vaddscalar(float *dst, const float *direction, float scale);
float vdist(const float *a, const float *b);
void mcpy(float *dst, const float *src);

#endif
