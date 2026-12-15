#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_PARAMPARTICLE_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_PARAMPARTICLE_H

#include "openblood/engine_types.h"

class ISerializerStream;

struct ZParamParticle {
    friend struct ZParamParticleChecks;
private:
    V3 m_vScaledGrav;
    float m_fDrag;
    V3 m_vC1;
    V3 m_vC2;
    float m_fTime0;

public:
    void Init(const float *vPos0, const float *vVel0, const float *vGrav, float fDrag, float fTime0);
    void GetPos(float *vPos, float fTime) const;
    void GetVel(float *vVel, float fTime) const;
    void GetPosVel(float *vPos, float *vVel, float fTime) const;
    float GetStartTime() const { return m_fTime0; }
    void LoadSave(ISerializerStream &stream);
};

typedef char check_paramparticle_size[sizeof(ZParamParticle) == 0x2c ? 1 : -1];

#if defined(OPENBLOOD_TARGET_PS2)
struct ZParamParticleChecks {
    typedef char check_m_vScaledGrav_offset[((char *)&((ZParamParticle *)0)->m_vScaledGrav - (char *)0) == 0 ? 1 : -1];
    typedef char check_m_fDrag_offset[((char *)&((ZParamParticle *)0)->m_fDrag - (char *)0) == 0xc ? 1 : -1];
    typedef char check_m_vC1_offset[((char *)&((ZParamParticle *)0)->m_vC1 - (char *)0) == 0x10 ? 1 : -1];
    typedef char check_m_vC2_offset[((char *)&((ZParamParticle *)0)->m_vC2 - (char *)0) == 0x1c ? 1 : -1];
    typedef char check_m_fTime0_offset[((char *)&((ZParamParticle *)0)->m_fTime0 - (char *)0) == 0x28 ? 1 : -1];
};
#endif

#endif
