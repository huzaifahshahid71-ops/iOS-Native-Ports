#ifndef OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINPUTHAPTICS_H
#define OPENBLOOD_INCLUDE_ENGINE_SYSTEM_SYSINPUTHAPTICS_H

#include "openblood/engine_types.h"

class ADSREnvelope {
public:
    ADSREnvelope() : m_bEnabled(false) {}
    ADSREnvelope(const ADSREnvelope &src) { *this = src; }
    ADSREnvelope(float fAttackTime, float fDecayTime, float fSustainTime, float fReleaseTime,
        float fAttackAmplitude, float fSustainAmplitude, float fGroundLevel);
    float GetAmplitude(float fTime) const;
    float GetDuration() const;

private:
    float m_fAttackTime;         // 0x00
    float m_fDecayTime;          // 0x04
    float m_fSustainTime;        // 0x08
    float m_fReleaseTime;        // 0x0c
    float m_fAttackAmplitude;    // 0x10
    float m_fSustainAmplitude;   // 0x14
    float m_fGroundLevel;        // 0x18
    bool m_bEnabled;             // 0x1c
};

typedef char check_adsrenvelope_size[(sizeof(ADSREnvelope) == 0x20) ? 1 : -1];

class ADSRRumbler {
public:
    ADSRRumbler() {}
    ADSRRumbler(const ADSREnvelope &leftM, const ADSREnvelope &rightM);
    float GetDuration() const;
    float GetLeftAmplitude(float fTime) const { return m_MotorLeft.GetAmplitude(fTime); }
    float GetRightAmplitude(float fTime) const { return m_MotorRight.GetAmplitude(fTime); }

private:
    ADSREnvelope m_MotorLeft;    // 0x00
    ADSREnvelope m_MotorRight;   // 0x20
};

typedef char check_adsrrumbler_size[(sizeof(ADSRRumbler) == 0x40) ? 1 : -1];

namespace SysInput {
class ZDevice;
}

enum EHAPTICSEFFECT {
    HE_NONE = 0,
    HE_FIRESHOT = 1,
    HE_FIRESHOT_REVOLVER = 2,
    HE_FIRESHOT_PUMPGUN = 3,
    HE_PROJECTILEHIT_SMALL = 4,
    HE_PROJECTILEHIT_LARGE = 5,
    HE_EXPLOSION_SMALL = 6,
    HE_EXPLOSION_LARGE = 7,
    HE_CLOSECOMBATHIT = 8,
    HE_BUMP_EXTRASMALL = 9,
    HE_BUMP_SMALL = 10,
    HE_BUMP_MEDIUM = 11,
    HE_BUMP_LARGE = 12,
    HE_LAST = 13
};

struct SEffectInfo {
    SEffectInfo() : fStartTime(0) {}
    EHAPTICSEFFECT eEffect;
    TIMETYPE fStartTime;
    float fDuration;
    float fScale;
    float fForce[2];
    bool bRunAlways;
};

typedef char check_seffectinfo_size[(sizeof(SEffectInfo) == 0x1c) ? 1 : -1];

class ZHapticsBase {
public:
    ZHapticsBase(SysInput::ZDevice *pDevice);
    ~ZHapticsBase();
    virtual void Init(void *pData);
    virtual void Update(void *pData);
    virtual bool StartEffect(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways);
    virtual void StopEffects();
    virtual void EvaluateEffectInfo();
    virtual void CalcEffectResult();
    virtual void DisableEffects();
    virtual void SetBGPitch(float fLeft, float fRight);
    virtual uint32 GetEffectID(const char *pEffectName);

protected:
    virtual bool HapticsEnabled();

private:
    void SetDeviceRumblePitch(float fLeft, float fRight);
    void Cleanup();
    SysInput::ZDevice *m_pDevice;                // 0x004
    SEffectInfo m_EffectInfo[5];                 // 0x008
    int32 m_iNumberEffects;                      // 0x094
    int32 m_iNumberEffectsAlwaysRun;             // 0x098
    TIMETYPE m_fEndTime;                         // 0x09c
    float m_fForceResult[2];                     // 0x0a0
    float m_fBGForce[2];                         // 0x0a8
    float m_fHWValues[2];                        // 0x0b0
    bool m_bAllowRumbleAtPause;                  // 0x0b8
    ADSRRumbler m_pRumblers[13];                 // 0x0bc
    bool m_bDisable;                             // 0x3fc
};

typedef char check_zhapticsbase_size[(sizeof(void *) != 4 || (sizeof(ZHapticsBase) == 0x400)) ? 1 : -1];

#endif
