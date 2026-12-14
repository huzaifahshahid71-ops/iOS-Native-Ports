#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_UVPROJECT_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_UVPROJECT_H

#include "openblood/engine_types.h"

struct ZUVProject {
protected:
    /* 0x00 */ int m_STX;
    /* 0x04 */ int m_STY;
    /* 0x08 */ float m_Sa;
    /* 0x0c */ float m_Sb;
    /* 0x10 */ float m_Sc;
    /* 0x14 */ float m_Ta;
    /* 0x18 */ float m_Tb;
    /* 0x1c */ float m_Tc;
    /* 0x20 */ float m_Div;
    /* 0x24 */ V2 m_Texv0;
    /* 0x2c */ V2 m_TexvS;
    /* 0x34 */ V2 m_TexvT;
    /* 0x3c */ V3 m_invS;
    /* 0x48 */ V3 m_invT;
    /* 0x54 */ float m_v[6];
    /* 0x6c */ V3 m_p0;

public:
    void CalcST(const float *p0, const float *p1, const float *p2, const float *n, const float *t);
    void CalcUV(float *tx, const float *p) const;
};

typedef char check_uvproject_size[(sizeof(ZUVProject) == 0x78) ? 1 : -1];

#endif
