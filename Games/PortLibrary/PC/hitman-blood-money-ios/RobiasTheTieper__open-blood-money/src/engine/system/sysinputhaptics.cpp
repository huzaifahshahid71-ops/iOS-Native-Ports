#include "engine/system/sysinputhaptics.h"
#include "engine/system/sysinput.h"
#include "engine/system/sysinterface.h"
#include "engine/system/cconfiguration.h"
#include "engine/system/minmaxoperator.h"
#include "openblood/crt.h"

// 0x0012a148: ADSREnvelope::GetDuration (32 bytes)
float ADSREnvelope::GetDuration() const {
    return m_fAttackTime + m_fDecayTime + m_fSustainTime + m_fReleaseTime;
}

// 0x0012a168: ADSREnvelope::GetAmplitude (228 bytes)
float ADSREnvelope::GetAmplitude(float fTime) const {
    if (!m_bEnabled)
        return 0.0f;
    if (fTime < m_fAttackTime)
        return m_fAttackAmplitude * fTime / m_fAttackTime - m_fGroundLevel;
    fTime -= m_fAttackTime;
    if (fTime < m_fDecayTime) {
        float fraction = fTime / m_fDecayTime;
        return (1.0f - fraction) * m_fAttackAmplitude + fraction * m_fSustainAmplitude - m_fGroundLevel;
    }
    fTime -= m_fDecayTime;
    if (fTime < m_fSustainTime)
        return m_fSustainAmplitude - m_fGroundLevel;
    fTime -= m_fSustainTime;
    if (fTime < m_fReleaseTime)
        return m_fSustainAmplitude * (1.0f - fTime / m_fReleaseTime) - m_fGroundLevel;
    return 0.0f;
}

// 0x0012a24c: ADSREnvelope::ADSREnvelope (40 bytes)
ADSREnvelope::ADSREnvelope(float fAttackTime, float fDecayTime, float fSustainTime, float fReleaseTime,
    float fAttackAmplitude, float fSustainAmplitude, float fGroundLevel) {
    m_fAttackTime = fAttackTime;
    m_fDecayTime = fDecayTime;
    m_fSustainTime = fSustainTime;
    m_fReleaseTime = fReleaseTime;
    m_fAttackAmplitude = fAttackAmplitude;
    m_fSustainAmplitude = fSustainAmplitude;
    m_fGroundLevel = fGroundLevel;
    m_bEnabled = true;
}

// 0x0012a274: ADSRRumbler::GetDuration (64 bytes)
float ADSRRumbler::GetDuration() const {
    float left = m_MotorLeft.GetDuration();
    float right = m_MotorRight.GetDuration();
    return left > right ? left : right;
}

// 0x0012a2b4: ADSRRumbler::ADSRRumbler (136 bytes)
ADSRRumbler::ADSRRumbler(const ADSREnvelope &leftM, const ADSREnvelope &rightM)
    : m_MotorLeft(leftM), m_MotorRight(rightM) {
}

// 0x0012a33c: ZHapticsBase::~ZHapticsBase (16 bytes)
ZHapticsBase::~ZHapticsBase() {}

// 0x0012a34c: ZHapticsBase::ZHapticsBase (172 bytes)
ZHapticsBase::ZHapticsBase(SysInput::ZDevice *pDevice)
    : m_fEndTime(0) {
    m_pDevice = pDevice;
    m_iNumberEffects = 0;
    m_iNumberEffectsAlwaysRun = 0;
    memset(&m_EffectInfo, 0, sizeof(m_EffectInfo));
    m_bDisable = false;
    m_fHWValues[0] = m_fHWValues[1] = m_fForceResult[0] = m_fForceResult[1] = 0.0f;
}

// 0x0012a3f8: ZHapticsBase::Init (2496 bytes)
void ZHapticsBase::Init(void *pData) {
    m_fEndTime = 0;
    m_fBGForce[0] = 0.0f;
    m_fBGForce[1] = 0.0f;
    float fSilentForce = m_fBGForce[0];
    m_pRumblers[HE_FIRESHOT] = ADSRRumbler(
        ADSREnvelope(fSilentForce, fSilentForce, fSilentForce, 0.05f, fSilentForce, fSilentForce, fSilentForce),
        ADSREnvelope(fSilentForce, 0.037f, fSilentForce, fSilentForce, 1.0f, 1.0f, fSilentForce));
    m_pRumblers[HE_FIRESHOT_REVOLVER] = ADSRRumbler(
        ADSREnvelope(0.0f, 0.0f, 0.0f, 0.05f, 0.0f, 0.0f, 0.0f),
        ADSREnvelope(0.0f, 0.04f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f));
    m_pRumblers[HE_FIRESHOT_PUMPGUN] = ADSRRumbler(
        ADSREnvelope(0.0f, 0.015f, 0.025f, 0.35f, 1.0f, 0.5f, 0.0f),
        ADSREnvelope(0.0f, 0.04f, 0.015f, 0.0f, 1.0f, 1.0f, 0.0f));
    m_pRumblers[HE_PROJECTILEHIT_SMALL] = ADSRRumbler(
        ADSREnvelope(0.0f, 0.017f, 0.02f, 0.3f, 1.0f, 1.0f, 0.0f),
        ADSREnvelope(0.0f, 0.04f, 0.025f, 0.0f, 1.0f, 1.0f, 0.0f));
    m_pRumblers[HE_PROJECTILEHIT_LARGE] = ADSRRumbler(
        ADSREnvelope(0.0f, 0.02f, 0.025f, 0.3f, 1.0f, 1.0f, 0.0f),
        ADSREnvelope(0.0f, 0.04f, 0.035f, 0.1f, 1.0f, 1.0f, 0.0f));
    m_pRumblers[HE_EXPLOSION_SMALL] = ADSRRumbler(
        ADSREnvelope(0.09f, 0.1f, 0.5f, 0.23f, 1.0f, 0.25f, 0.0f),
        ADSREnvelope(0.0f, 0.1f, 0.02f, 0.0f, 1.0f, 0.0f, 0.0f));
    m_pRumblers[HE_EXPLOSION_LARGE] = ADSRRumbler(
        ADSREnvelope(0.09f, 0.5f, 0.5f, 0.23f, 1.0f, 0.5f, 0.0f),
        ADSREnvelope(0.0f, 0.1f, 0.02f, 0.0f, 1.0f, 0.0f, 0.0f));
    m_pRumblers[HE_CLOSECOMBATHIT] = ADSRRumbler(
        ADSREnvelope(0.03f, 0.09f, 0.12f, 0.12f, 0.6f, 0.2f, 0.0f),
        ADSREnvelope(0.0f, 0.07f, 0.0f, 0.0f, 0.6f, 0.0f, 0.0f));
    m_pRumblers[HE_BUMP_EXTRASMALL] = ADSRRumbler(
        ADSREnvelope(0.03f, 0.05f, 0.05f, 0.02f, 0.6f, 0.2f, 0.0f),
        ADSREnvelope(0.0f, 0.03f, 0.0f, 0.0f, 0.6f, 0.0f, 0.0f));
    m_pRumblers[HE_BUMP_SMALL] = ADSRRumbler(
        ADSREnvelope(0.03f, 0.09f, 0.12f, 0.02f, 0.8f, 0.2f, 0.0f),
        ADSREnvelope(0.0f, 0.03f, 0.0f, 0.0f, 0.6f, 0.0f, 0.0f));
    m_pRumblers[HE_BUMP_MEDIUM] = ADSRRumbler(
        ADSREnvelope(0.03f, 0.15f, 0.07f, 0.05f, 0.6f, 0.3f, 0.0f),
        ADSREnvelope(0.0f, 0.1f, 0.03f, 0.0f, 0.8f, 0.8f, 0.0f));
    m_pRumblers[HE_BUMP_LARGE] = ADSRRumbler(
        ADSREnvelope(0.03f, 0.15f, 0.13f, 0.05f, 0.8f, 0.4f, 0.0f),
        ADSREnvelope(0.0f, 0.1f, 0.05f, 0.0f, 1.0f, 1.0f, 0.0f));
}

// 0x0012adb8: ZHapticsBase::GetEffectID (8 bytes)
uint32 ZHapticsBase::GetEffectID(const char *pEffectName) {
    return 0;
}

// 0x0012adc0: ZHapticsBase::HapticsEnabled (76 bytes)
bool ZHapticsBase::HapticsEnabled() {
    return g_pSysInterface->GetConfiguration()->GetGenericInt("VibrationMode", 0) != 0;
}

// 0x0012ae0c: ZHapticsBase::Update (236 bytes)
void ZHapticsBase::Update(void *pData) {
    if (m_bDisable || !HapticsEnabled()) {
        SetDeviceRumblePitch(0.0f, 0.0f);
        return;
    }
    if (!m_iNumberEffects || (g_pSysInterface->DeltaFrameTime == 0.0f && !m_iNumberEffectsAlwaysRun)) {
        if (g_pSysInterface->DeltaFrameTime == 0.0f)
            SetDeviceRumblePitch(0.0f, 0.0f);
        else
            SetDeviceRumblePitch(m_fBGForce[0], m_fBGForce[1]);
        return;
    }
    EvaluateEffectInfo();
    CalcEffectResult();
    SetDeviceRumblePitch(m_fForceResult[0], m_fForceResult[1]);
    Cleanup();
}

// 0x0012aef8: ZHapticsBase::StartEffect (472 bytes)
bool ZHapticsBase::StartEffect(uint32 iEffect, float fTimeOffset, float fTimeScale, bool bRunAlways) {
    if (!HapticsEnabled())
        return false;
    if (m_iNumberEffects >= 5)
        return false;
    if (iEffect == HE_NONE) {
        m_iNumberEffects = 0;
        m_iNumberEffectsAlwaysRun = 0;
        memset(&m_EffectInfo, 0, sizeof(m_EffectInfo));
    } else {
        m_EffectInfo[m_iNumberEffects].fStartTime = g_pSysInterface->m_fActualTime + fTimeOffset;
        m_EffectInfo[m_iNumberEffects].eEffect = (EHAPTICSEFFECT)iEffect;
        m_EffectInfo[m_iNumberEffects].fScale = fTimeScale;
        m_EffectInfo[m_iNumberEffects].bRunAlways = bRunAlways;
        if (iEffect > HE_NONE && iEffect < HE_LAST)
            m_EffectInfo[m_iNumberEffects].fDuration = m_pRumblers[iEffect].GetDuration();
        m_fEndTime = m_fEndTime > m_EffectInfo[m_iNumberEffects].fStartTime + m_EffectInfo[m_iNumberEffects].fDuration
            ? m_fEndTime
            : m_EffectInfo[m_iNumberEffects].fStartTime + m_EffectInfo[m_iNumberEffects].fDuration;
        m_iNumberEffects++;
        if (bRunAlways)
            m_iNumberEffectsAlwaysRun++;
    }
    return true;
}

// 0x0012b0d0: ZHapticsBase::StopEffects (96 bytes)
void ZHapticsBase::StopEffects() {
    SetDeviceRumblePitch(0.0f, 0.0f);
    m_fBGForce[1] = m_fBGForce[0] = 0.0f;
    m_iNumberEffectsAlwaysRun = m_iNumberEffects = 0;
    SysInput::instance->Update();
}

// 0x0012b130: ZHapticsBase::EvaluateEffectInfo (252 bytes)
void ZHapticsBase::EvaluateEffectInfo() {
    for (int t = 0; t < m_iNumberEffects; ++t) {
        if (m_EffectInfo[t].eEffect > HE_NONE && m_EffectInfo[t].eEffect < HE_LAST) {
            const ADSRRumbler &Rumb = m_pRumblers[m_EffectInfo[t].eEffect];
            float fSeconds = g_pSysInterface->m_fActualTime - m_EffectInfo[t].fStartTime
                - g_pSysInterface->m_fActualTimeDelta;
            SEffectInfo &info = m_EffectInfo[t];
            info.fForce[0] = Rumb.GetLeftAmplitude(fSeconds);
            info.fForce[1] = Rumb.GetRightAmplitude(fSeconds);
            break;
        }
    }
}

// 0x0012b22c: ZHapticsBase::CalcEffectResult (220 bytes)
void ZHapticsBase::CalcEffectResult() {
    m_fForceResult[0] = m_fForceResult[1] = 0.0f;
    for (int i = 0; i < m_iNumberEffects; ++i) {
        if (g_pSysInterface->DeltaFrameTime != 0.0f || m_EffectInfo[i].bRunAlways) {
            if (m_fForceResult[0] < m_EffectInfo[i].fForce[0])
                m_fForceResult[0] = m_EffectInfo[i].fForce[0];
            if (m_fForceResult[1] < m_EffectInfo[i].fForce[1])
                m_fForceResult[1] = m_EffectInfo[i].fForce[1];
        }
    }
    if (g_pSysInterface->DeltaFrameTime != 0.0f) {
        if (m_fBGForce[0] > m_fForceResult[0])
            m_fForceResult[0] = m_fBGForce[0];
        if (m_fBGForce[1] > m_fForceResult[1])
            m_fForceResult[1] = m_fBGForce[1];
    }
}

// 0x0012b308: ZHapticsBase::SetBGPitch (12 bytes)
void ZHapticsBase::SetBGPitch(float fLeft, float fRight) {
    m_fBGForce[0] = fLeft;
    m_fBGForce[1] = fRight;
}

// 0x0012b314: ZHapticsBase::SetDeviceRumblePitch (180 bytes)
void ZHapticsBase::SetDeviceRumblePitch(float fLeft, float fRight) {
    if (fLeft > 0.0f)
        fLeft = ZMAX(fLeft, 0.15f);
    if (fLeft != m_fHWValues[0]) {
        m_pDevice->RumbleSetPitch(0, fLeft);
        m_fHWValues[0] = fLeft;
    }
    if (fRight != m_fHWValues[1]) {
        m_pDevice->RumbleSetPitch(1, fRight);
        m_fHWValues[1] = fRight;
    }
}

// 0x0012b3c8: ZHapticsBase::Cleanup (324 bytes)
void ZHapticsBase::Cleanup() {
    for (int t = 0; t < m_iNumberEffects; ++t) {
        TIMETYPE fSum = m_EffectInfo[t].fStartTime + TIMETYPE(m_EffectInfo[t].fDuration);
        float fEndTime = fSum;
        if (fEndTime < g_pSysInterface->m_fActualTime) {
            for (int i = t; i < m_iNumberEffects - 1; ++i)
                memcpy(&m_EffectInfo[i], &m_EffectInfo[i + 1], sizeof(SEffectInfo));
            m_iNumberEffects--;
            if (m_EffectInfo[t].bRunAlways)
                m_iNumberEffectsAlwaysRun--;
        }
    }
}

// 0x0043a818: ZHapticsBase::DisableEffects (12 bytes)
void ZHapticsBase::DisableEffects() {
    m_bDisable = true;
}

