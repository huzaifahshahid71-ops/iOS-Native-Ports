#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_VEC3_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_VEC3_H

struct Vec3 {
    float x;
    float y;
    float z;

    Vec3() {}
    Vec3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    Vec3(const Vec3 &v) : x(v.x), y(v.y), z(v.z) {}
};

typedef char check_vec3_size[(sizeof(Vec3) == 0xc) ? 1 : -1];

const float operator*(const Vec3 &v1, const Vec3 &v2);
const Vec3 operator*(const float fS, const Vec3 &v);
float LengthSquared(const Vec3 &v);
float Length(const Vec3 &v);
const Vec3 Normalize(const Vec3 &v);

#endif
