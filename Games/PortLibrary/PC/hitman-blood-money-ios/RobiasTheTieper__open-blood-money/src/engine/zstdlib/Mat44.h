#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_MAT44_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_MAT44_H

struct Vec4 {
    float x;
    float y;
    float z;
    float w;

    Vec4() {}
    Vec4(const Vec4 &v) {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
    }
    Vec4(float fX, float fY, float fZ, float fW) {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }
};

struct Mat44 {
    float m_fMat[4][4];
    Mat44() {}
    Mat44(const Mat44 &m);
};

const Mat44 operator*(const Mat44 &m1, const Mat44 &m2);
const Mat44 Transpose(const Mat44 &m);
void SetColumn(Mat44 *pM, int iColumn, const Vec4 &v);

typedef char check_mat44_size[sizeof(Mat44) == 0x40 ? 1 : -1];
typedef char check_vec4_size[sizeof(Vec4) == 0x10 ? 1 : -1];

#endif
