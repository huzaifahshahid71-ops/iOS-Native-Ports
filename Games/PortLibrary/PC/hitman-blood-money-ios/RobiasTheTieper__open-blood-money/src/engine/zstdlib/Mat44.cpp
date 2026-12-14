#include "engine/zstdlib/Mat44.h"

// 0x00116644: operator* (236 bytes)
const Mat44 operator*(const Mat44 &m1, const Mat44 &m2) {
    Mat44 result;
    for (int column = 0; column < 4; ++column) {
        result.m_fMat[0][column] = m1.m_fMat[0][0] * m2.m_fMat[0][column]
            + m1.m_fMat[0][1] * m2.m_fMat[1][column]
            + m1.m_fMat[0][2] * m2.m_fMat[2][column]
            + m1.m_fMat[0][3] * m2.m_fMat[3][column];
        result.m_fMat[1][column] = m1.m_fMat[1][0] * m2.m_fMat[0][column]
            + m1.m_fMat[1][1] * m2.m_fMat[1][column]
            + m1.m_fMat[1][2] * m2.m_fMat[2][column]
            + m1.m_fMat[1][3] * m2.m_fMat[3][column];
        result.m_fMat[2][column] = m1.m_fMat[2][0] * m2.m_fMat[0][column]
            + m1.m_fMat[2][1] * m2.m_fMat[1][column]
            + m1.m_fMat[2][2] * m2.m_fMat[2][column]
            + m1.m_fMat[2][3] * m2.m_fMat[3][column];
        result.m_fMat[3][column] = m1.m_fMat[3][0] * m2.m_fMat[0][column]
            + m1.m_fMat[3][1] * m2.m_fMat[1][column]
            + m1.m_fMat[3][2] * m2.m_fMat[2][column]
            + m1.m_fMat[3][3] * m2.m_fMat[3][column];
    }
    return result;
}

// 0x00116730: Transpose (176 bytes)
const Mat44 Transpose(const Mat44 &m) {
    Mat44 result;
    result.m_fMat[0][0] = m.m_fMat[0][0];
    result.m_fMat[1][0] = m.m_fMat[0][1];
    result.m_fMat[2][0] = m.m_fMat[0][2];
    result.m_fMat[3][0] = m.m_fMat[0][3];
    result.m_fMat[0][1] = m.m_fMat[1][0];
    result.m_fMat[1][1] = m.m_fMat[1][1];
    result.m_fMat[2][1] = m.m_fMat[1][2];
    result.m_fMat[3][1] = m.m_fMat[1][3];
    result.m_fMat[0][2] = m.m_fMat[2][0];
    result.m_fMat[1][2] = m.m_fMat[2][1];
    result.m_fMat[2][2] = m.m_fMat[2][2];
    result.m_fMat[3][2] = m.m_fMat[2][3];
    result.m_fMat[0][3] = m.m_fMat[3][0];
    result.m_fMat[1][3] = m.m_fMat[3][1];
    result.m_fMat[2][3] = m.m_fMat[3][2];
    result.m_fMat[3][3] = m.m_fMat[3][3];
    return result;
}

// 0x001167e0: SetColumn (44 bytes)
void SetColumn(Mat44 *pM, int iColumn, const Vec4 &v) {
    pM->m_fMat[0][iColumn] = v.x;
    pM->m_fMat[1][iColumn] = v.y;
    pM->m_fMat[2][iColumn] = v.z;
    pM->m_fMat[3][iColumn] = v.w;
}

// 0x0011680c: Mat44::Mat44 (132 bytes)
Mat44::Mat44(const Mat44 &m) {
    m_fMat[0][0] = m.m_fMat[0][0];
    m_fMat[1][0] = m.m_fMat[1][0];
    m_fMat[2][0] = m.m_fMat[2][0];
    m_fMat[3][0] = m.m_fMat[3][0];
    m_fMat[0][1] = m.m_fMat[0][1];
    m_fMat[1][1] = m.m_fMat[1][1];
    m_fMat[2][1] = m.m_fMat[2][1];
    m_fMat[3][1] = m.m_fMat[3][1];
    m_fMat[0][2] = m.m_fMat[0][2];
    m_fMat[1][2] = m.m_fMat[1][2];
    m_fMat[2][2] = m.m_fMat[2][2];
    m_fMat[3][2] = m.m_fMat[3][2];
    m_fMat[0][3] = m.m_fMat[0][3];
    m_fMat[1][3] = m.m_fMat[1][3];
    m_fMat[2][3] = m.m_fMat[2][3];
    m_fMat[3][3] = m.m_fMat[3][3];
}

