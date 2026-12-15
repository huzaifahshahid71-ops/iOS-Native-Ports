#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_DYNAMICS1D_DAMPER_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_DYNAMICS1D_DAMPER_H

#include "openblood/engine_types.h"
#include "engine/eventsbase/coli.h"
#include "engine/shared/dynamics1d/particle1d.h"
#include "engine/shared/dynamics1d/spring1d.h"

// Layout recovered from HITMAN3.ELF STABS: the class is polymorphic, has one
// virtual slot (LoadSave) and is 0xf8 bytes. The embedded CSpring1D and COLI
// objects are reconstructed, so the only unknown range left is the padding
// after m_bDamperAtMinLen.
class ISerializerStream;

class CDamper {
public:
    friend class OrgCarMoveModel;
    // The reference mangles these as CDamper::ECarEnd and CDamper::ECarSide.
    enum ECarEnd {
        eCarFront = 0,
        eCarBack = 1
    };
    enum ECarSide {
        eCarLeft = 0,
        eCarRight = 1
    };

    CDamper(uint8 iBoneWheelID, ECarEnd eCarEnd, ECarSide eCarSide, float fDamperLen);
    ~CDamper();
    virtual void LoadSave(ISerializerStream &stream, const bool bSaving);
    float GetUpperYPos();
    void SetParamsHeavyCar(float fDamperLen);
    void SetHorizontalPos(const float *vHorPos);
    void SetGroundAndHorSpeed(float fHorSpd, bool bFindGround);
    void DoBump(float fBumpFac);
    void DynamicsTimeStep(float fTimeStep);
    void SatisfyConstraints();
    float FindGround(float fYStartCheckVal);
    void InitAtGround(const float *vPos);
    bool IsDamperAtMinLen() const { return m_bDamperAtMinLen; }
    uint8 BoneWheelID() const { return m_iBoneWheelID; }

private:
    friend struct CDamperUpperYPosLayoutCheck;
    V3 m_vPos;                                      // 0x04
    float m_fGravityFac;                            // 0x10
    bool m_bDamperAtMinLen;                         // 0x14
    float m_fGravity;                               // 0x18
    float m_fMinLen;                                // 0x1c
    float m_fMaxLen;                                // 0x20
    float m_fMinLenForSound;                        // 0x24
    CSpring1D m_Spring;                             // 0x28
    CParticle1D m_Wy0;                              // 0x4c
    CParticle1D m_Wy1;                              // 0x64
    COLI m_Coli;                                    // 0x80
    unsigned char m_iBoneWheelID;                   // 0xe8
    ECarEnd m_eCarEnd;                              // 0xec
    ECarSide m_eCarSide;                            // 0xf0
};

typedef char check_cdamper_size[(sizeof(void *) != 4 || (sizeof(CDamper) == 0xf8)) ? 1 : -1];
typedef char check_cdamper_align[(__alignof__(CDamper) == 8) ? 1 : -1];

#define OPENBLOOD_MEMBER_OFFSET(type, member) ((unsigned int)&(((type *)0)->member))
#if defined(OPENBLOOD_TARGET_PS2)
struct CDamperUpperYPosLayoutCheck {
    typedef char check_upper_particle_offset[(OPENBLOOD_MEMBER_OFFSET(CDamper, m_Wy1) == 0x64) ? 1 : -1];
    typedef char check_upper_particle_pos_offset[(OPENBLOOD_MEMBER_OFFSET(CParticle1D, m_fPos) == 0x04) ? 1 : -1];
    typedef char check_bone_wheel_offset[(OPENBLOOD_MEMBER_OFFSET(CDamper, m_iBoneWheelID) == 0xe8) ? 1 : -1];
    typedef char check_car_end_offset[(OPENBLOOD_MEMBER_OFFSET(CDamper, m_eCarEnd) == 0xec) ? 1 : -1];
    typedef char check_car_side_offset[(OPENBLOOD_MEMBER_OFFSET(CDamper, m_eCarSide) == 0xf0) ? 1 : -1];
};
#endif
#undef OPENBLOOD_MEMBER_OFFSET

typedef float (CDamper::*CDamperGetUpperYPosMethod)();

#endif
