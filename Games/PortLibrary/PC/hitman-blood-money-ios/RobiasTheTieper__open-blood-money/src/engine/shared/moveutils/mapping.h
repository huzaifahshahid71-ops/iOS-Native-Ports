#ifndef OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_MAPPING_H
#define OPENBLOOD_INCLUDE_ENGINE_SHARED_MOVEUTILS_MAPPING_H

#include "openblood/engine_types.h"

class ZMapping {
public:
    ZMapping();
    bool FrameUpdate();
    void SetCurVal(float fCurVal);
    void SetTimeInterval(const TIMETYPE TimeInterval) { m_TimeInterval = TimeInterval; }
    TIMETYPE GetTimeInterval() const { return m_TimeInterval; }
    void SetMirror(bool bMirror) { m_bMirror = bMirror; }
    void SetRunWhenPaused(bool bRunWhenPause) { m_bRunWhenPause = bRunWhenPause; }
    void SetDstVal(const float fDstVal) { m_fDstVal = fDstVal; }
    float GetCurVal() const { return m_fCurVal; }
protected:
    virtual float MapFunction(float fIn);
private:
    bool m_bFlip;
    bool m_bMirror;
    bool m_bRunWhenPause;
    float m_fCurVal;
    float m_fDstVal;
    float m_fStartVal;
    TIMETYPE m_StartTime;
    TIMETYPE m_TimeInterval;
};

typedef char check_zmapping_size[(sizeof(void *) != 4 || (sizeof(ZMapping) == 0x1c)) ? 1 : -1];

#endif
