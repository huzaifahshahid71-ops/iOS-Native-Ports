#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_V3COPY_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_V3COPY_H

#include "openblood/engine_types.h"

inline void CopyV3(float *dst, const float *src) {
    float x = src[0];
    float y = src[1];
    float z = src[2];
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

inline float DotV3(const float *a, const float *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

inline void SetV3(V3 &dst, float x, float y, float z) {
    dst[0] = x;
    dst[1] = y;
    dst[2] = z;
}

#endif
