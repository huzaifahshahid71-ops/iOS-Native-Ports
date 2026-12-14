#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_DYNAMICS1D_SPRING1D_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_DYNAMICS1D_SPRING1D_H

struct CParticle1D;
class ISerializerStream;

struct CSpring1D {
    CSpring1D();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    void SetParamsHeavyCar(float fDamperLen);
    void Reset();
    void SetParams(float fK, float fDamping, float fRestLen);
    void SetRestLen(float fRestLen);
    float GetLen();
    float ApplyForce(float fTimeStep);
    void SetParticles(CParticle1D *pP1, CParticle1D *pP2);
    float GetK() { return m_fK; }
    float GetRestLen() { return m_fRestLen; }

    float m_fCurLen;       // 0x04
    float m_fPreLen;       // 0x08
    float m_fCurSpd;       // 0x0c
    float m_fK;            // 0x10
    float m_fD;            // 0x14
    float m_fRestLen;      // 0x18
    CParticle1D *m_pP1;    // 0x1c
    CParticle1D *m_pP2;    // 0x20
};

typedef char check_cspring1d_size[(sizeof(void *) != 4 || (sizeof(CSpring1D) == 0x24)) ? 1 : -1];

#endif
