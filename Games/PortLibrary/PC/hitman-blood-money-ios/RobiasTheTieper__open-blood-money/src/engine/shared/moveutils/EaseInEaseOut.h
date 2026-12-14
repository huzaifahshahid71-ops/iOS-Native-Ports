#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_EASEINEASEOUT_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_EASEINEASEOUT_H

#include "openblood/engine_types.h"

class EaseInEaseOut {
public:
    EaseInEaseOut();
    EaseInEaseOut(const EaseInEaseOut &other);
    EaseInEaseOut &operator=(const EaseInEaseOut &other);
    bool FrameUpdate();
    bool FrameUpdate(float &fValue);
    bool FrameUpdate(float &fValue, float fDeltaTime);
    bool FrameUpdate(float &fValue, float fDeltaTime, TIMETYPE TimeLimit);
    bool ReachedDstVal();
    void SetEaseTime(TIMETYPE EaseTime);
    void SetDstVal(float fDstVal);
    void SetPolyDegree(unsigned int iPolyDegree);
    bool SetCurVal(float fCurVal);
    unsigned int GetPolyDegree();
    TIMETYPE GetEaseTime();
    float GetDstVal();
    float GetCurVal();
    void ForceReset();
protected:
    float PolyPow(const float ft);
    float Poly(float ft);
    float GetValue(float fTime);
    float GetValue();
    void HandleReset();
    bool NeedToReset();
    void ForceSetDstVal(float fDstVal);
private:
    bool FrmUpd(float &fValue);
    void SetStartVal(float fStartVal);
private:
    /* 0x00 */ float m_fCurVal;
    /* 0x04 */ float m_fDstVal;
    /* 0x08 */ float m_fStartVal;
    /* 0x0c */ bool m_bNeedToReset;
    /* 0x10 */ TIMETYPE m_fStartTime;
    /* 0x14 */ TIMETYPE m_fEaseTime;
    /* 0x18 */ unsigned int m_iPolyDegree;
    /* 0x1c */ float m_fEpsilon;
};

typedef char check_easeineaseout_size[(sizeof(EaseInEaseOut) == 0x20) ? 1 : -1];

#endif
