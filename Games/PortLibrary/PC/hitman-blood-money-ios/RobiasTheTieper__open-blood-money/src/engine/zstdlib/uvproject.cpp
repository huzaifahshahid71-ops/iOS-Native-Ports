#include "engine/system/abs.h"
#include "engine/zstdlib/uvproject.h"

// 0x0011a4a0: ZUVProject::CalcST (468 bytes)
void ZUVProject::CalcST(const float *p0, const float *p1, const float *p2, const float *n, const float *t) {
    int x, y;

    if (ZAbs(n[0]) > ZAbs(n[1])) {
        x = 1;
        if (ZAbs(n[2]) < ZAbs(n[0]))
            y = 2;
        else {
            x = 0;
            y = 1;
        }
    } else if (ZAbs(n[2]) < ZAbs(n[1])) {
        x = 0;
        y = 2;
    } else {
        x = 0;
        y = 1;
    }

    float fDet = p0[x] * (p1[y] - p2[y]) + p1[x] * (p2[y] - p0[y]) + p2[x] * (p0[y] - p1[y]);
    if (ZAbs(fDet) < 0.0001220703125f)
        m_Div = 1e38f;
    else
        m_Div = 1.0f / fDet;

    m_Sa = p2[y] - p0[y];
    m_Sb = p0[x] - p2[x];
    m_Sc = p2[x] * p0[y] - p0[x] * p2[y];
    m_Ta = p0[y] - p1[y];
    m_Tb = p1[x] - p0[x];
    m_Tc = p0[x] * p1[y] - p1[x] * p0[y];

    m_STX = x;
    m_STY = y;

    m_Texv0[0] = t[2];
    m_Texv0[1] = t[3];
    m_TexvS[0] = t[0] - t[2];
    m_TexvS[1] = t[1] - t[3];
    m_TexvT[0] = t[4] - t[2];
    m_TexvT[1] = t[5] - t[3];
}

// 0x0011a674: ZUVProject::CalcUV (152 bytes)
void ZUVProject::CalcUV(float *tx, const float *p) const {
    float s = (p[m_STX] * m_Sa + p[m_STY] * m_Sb + m_Sc) * m_Div;
    float t = (p[m_STX] * m_Ta + p[m_STY] * m_Tb + m_Tc) * m_Div;

    tx[0] = m_Texv0[0] + s * m_TexvS[0] + t * m_TexvT[0];
    tx[1] = m_Texv0[1] + s * m_TexvS[1] + t * m_TexvT[1];
}

