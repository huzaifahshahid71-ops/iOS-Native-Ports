#include "engine/zstdlib/Vec3.h"
#include "engine/system/sqrt.h"

// 0x0011a70c: operator* (40 bytes)
const float operator*(const Vec3 &v1, const Vec3 &v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

// 0x0011a734: operator* (52 bytes)
const Vec3 operator*(const float fS, const Vec3 &v) {
    Vec3 result;
    result.x = fS * v.x;
    result.y = fS * v.y;
    result.z = fS * v.z;
    return result;
}

// 0x0011a768: LengthSquared (28 bytes)
float LengthSquared(const Vec3 &v) {
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

// 0x0011a784: Length (36 bytes)
float Length(const Vec3 &v) {
    return ZSqrt(LengthSquared(v));
}

// 0x0011a7a8: Normalize (116 bytes)
const Vec3 Normalize(const Vec3 &v) {
    return (1.0f / Length(v)) * v;
}

